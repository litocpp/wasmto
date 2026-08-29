module;
#include <rstd/macro.hpp>

export module wasm.js;

import rstd;

using namespace rstd::prelude;

namespace wasm_js::abi {

extern "C" {
#if RSTD_ARCH_WASM32 && RSTD_OS_UNKNOWN
[[clang::import_module("wasm_js"), clang::import_name("__wjs_clone")]]
#endif
auto clone_handle(rstd::uint32_t handle) noexcept -> rstd::uint32_t;

#if RSTD_ARCH_WASM32 && RSTD_OS_UNKNOWN
[[clang::import_module("wasm_js"), clang::import_name("__wjs_drop")]]
#endif
void drop_handle(rstd::uint32_t handle) noexcept;

auto __rstd_alloc(rstd::size_t size, rstd::size_t alignment) -> void *;
void __rstd_dealloc(void *pointer, rstd::size_t size, rstd::size_t alignment);
}

} // namespace wasm_js::abi

export namespace wasm_js {

class JsValue {
public:
  static constexpr auto undefined() noexcept -> JsValue {
    return JsValue(u32{});
  }
  static constexpr auto null() noexcept -> JsValue { return JsValue(u32(1)); }
  static constexpr auto boolean(bool value) noexcept -> JsValue {
    return JsValue(value ? u32(2) : u32(3));
  }
  static constexpr auto from_raw(u32 handle) noexcept -> JsValue {
    return JsValue(handle);
  }

  JsValue() noexcept = default;
  JsValue(const JsValue &other) noexcept
      : handle_(other.owned()
                    ? u32(abi::clone_handle(other.handle_.to_primitive()))
                    : other.handle_) {}
  auto operator=(const JsValue &other) noexcept -> JsValue & {
    if (this == rstd::addressof(other))
      return *this;
    reset();
    handle_ = other.owned()
                  ? u32(abi::clone_handle(other.handle_.to_primitive()))
                  : other.handle_;
    return *this;
  }
  JsValue(JsValue &&other) noexcept : handle_(other.handle_) {
    other.handle_ = u32{};
  }
  auto operator=(JsValue &&other) noexcept -> JsValue & {
    if (this == rstd::addressof(other))
      return *this;
    reset();
    handle_ = other.handle_;
    other.handle_ = u32{};
    return *this;
  }
  ~JsValue() { reset(); }

  auto raw() const noexcept -> u32 { return handle_; }
  auto into_raw() noexcept -> u32 {
    auto result = handle_;
    handle_ = u32{};
    return result;
  }

  friend auto operator==(const JsValue &, const JsValue &) noexcept
      -> bool = default;

private:
  u32 handle_{};

  explicit constexpr JsValue(u32 handle) noexcept : handle_(handle) {}
  auto owned() const noexcept -> bool { return handle_ >= u32(4); }
  void reset() noexcept {
    if (owned())
      abi::drop_handle(handle_.to_primitive());
    handle_ = u32{};
  }
};

template <typename Tag> class Handle {
public:
  Handle() noexcept = default;
  explicit Handle(JsValue value) noexcept : value_(rstd::move(value)) {}

  static auto from_raw(u32 handle) noexcept -> Handle {
    return Handle(JsValue::from_raw(handle));
  }
  auto value() const noexcept -> const JsValue & { return value_; }
  auto into_value() noexcept -> JsValue { return rstd::move(value_); }
  auto raw() const noexcept -> u32 { return value_.raw(); }

private:
  JsValue value_;
};

class JsError {
public:
  explicit JsError(JsValue value) noexcept : value_(rstd::move(value)) {}
  auto value() const noexcept -> const JsValue & { return value_; }
  auto into_value() noexcept -> JsValue { return rstd::move(value_); }

private:
  JsValue value_;
};

template <typename T> class Promise {
public:
  Promise() noexcept = default;
  explicit Promise(JsValue value) noexcept : value_(rstd::move(value)) {}

  static auto from_raw(u32 handle) noexcept -> Promise {
    return Promise(JsValue::from_raw(handle));
  }
  auto raw() const noexcept -> u32 { return value_.raw(); }
  auto into_value() noexcept -> JsValue { return rstd::move(value_); }

private:
  JsValue value_;
};

namespace abi {

struct OwnedBuffer {
  u32 pointer{};
  u32 length{};
};

auto borrowed_utf8(u32 pointer, u32 length) noexcept
    -> Result<ref<str>, rstd::str_::Utf8Error> {
  auto bytes = slice<u8>::from_raw_parts(
      reinterpret_cast<const byte *>(
          static_cast<rstd::uintptr_t>(pointer.to_primitive())),
      usize(length.to_primitive()));
  return rstd::str_::from_utf8(bytes);
}

auto require_utf8(u32 pointer, u32 length) -> ref<str> {
  auto text = borrowed_utf8(pointer, length);
  if (text.is_err())
    rstd::panic{"wasm-js received invalid UTF-8"};
  return text.unwrap();
}

auto copy_utf8(ref<str> value) noexcept -> Option<OwnedBuffer> {
  if (value.is_empty())
    return Some(OwnedBuffer{});
  auto length = value.len().to_primitive();
  auto *data = static_cast<u8 *>(__rstd_alloc(length, alignof(u8)));
  if (data == nullptr)
    return None();
  __builtin_memcpy(data, value.as_bytes().as_raw_ptr(), length);
  return Some(OwnedBuffer{
      .pointer = u32(
          static_cast<rstd::uint32_t>(reinterpret_cast<rstd::uintptr_t>(data))),
      .length = u32(static_cast<rstd::uint32_t>(length)),
  });
}

auto copy_bytes(slice<byte> value) noexcept -> Option<OwnedBuffer> {
  if (value.is_empty())
    return Some(OwnedBuffer{});
  auto length = value.len().to_primitive();
  auto *data = static_cast<byte *>(__rstd_alloc(length, alignof(byte)));
  if (data == nullptr)
    return None();
  __builtin_memcpy(data, value.as_raw_ptr(), length);
  return Some(OwnedBuffer{
      .pointer = u32(
          static_cast<rstd::uint32_t>(reinterpret_cast<rstd::uintptr_t>(data))),
      .length = u32(static_cast<rstd::uint32_t>(length)),
  });
}

void free_buffer(OwnedBuffer buffer) noexcept;

auto pack_utf8(ref<str> value) noexcept -> rstd::uint64_t {
  auto buffer = copy_utf8(value);
  if (buffer.is_none())
    return 0;
  return (static_cast<rstd::uint64_t>(buffer->length.to_primitive()) << 32) |
         buffer->pointer.to_primitive();
}

auto pack_bytes(slice<byte> value) noexcept -> rstd::uint64_t {
  auto buffer = copy_bytes(value);
  if (buffer.is_none())
    return 0;
  return (static_cast<rstd::uint64_t>(buffer->length.to_primitive()) << 32) |
         buffer->pointer.to_primitive();
}

auto take_utf8(rstd::uint64_t packed) -> String {
  auto buffer = OwnedBuffer{
      .pointer = u32(static_cast<rstd::uint32_t>(packed)),
      .length = u32(static_cast<rstd::uint32_t>(packed >> 32)),
  };
  auto result = String::make(require_utf8(buffer.pointer, buffer.length));
  free_buffer(buffer);
  return result;
}

auto take_bytes(rstd::uint64_t packed) -> Vec<byte> {
  auto buffer = OwnedBuffer{
      .pointer = u32(static_cast<rstd::uint32_t>(packed)),
      .length = u32(static_cast<rstd::uint32_t>(packed >> 32)),
  };
  auto bytes = slice<byte>::from_raw_parts(
      reinterpret_cast<const byte *>(
          static_cast<rstd::uintptr_t>(buffer.pointer.to_primitive())),
      usize(buffer.length.to_primitive()));
  auto result = Vec<byte>::from(bytes);
  free_buffer(buffer);
  return result;
}

void free_buffer(OwnedBuffer buffer) noexcept {
  if (buffer.pointer == u32{})
    return;
  auto *data = reinterpret_cast<void *>(
      static_cast<rstd::uintptr_t>(buffer.pointer.to_primitive()));
  __rstd_dealloc(data, buffer.length.to_primitive(), alignof(u8));
}

} // namespace abi

[[pmacro::attr("wasm-js-macro::bindgen", import, js_namespace("performance"),
               js_name("now"))]]
auto performance_now() noexcept -> double;

[[pmacro::attr("wasm-js-macro::bindgen", export_name("wasm_js_runtime_clock"),
               js_name("runtimeClock"))]]
inline auto runtime_clock() noexcept -> double {
  return performance_now();
}

[[pmacro::attr("wasm-js-macro::bindgen", import, js_namespace("text"),
               js_name("upper"))]]
auto imported_upper(ref<str> value) -> String;

[[pmacro::attr("wasm-js-macro::bindgen",
               export_name("wasm_js_string_roundtrip"),
               js_name("stringRoundtrip"))]]
inline auto string_roundtrip(ref<str> value) -> String {
  return imported_upper(value);
}

[[pmacro::attr("wasm-js-macro::bindgen", import, js_namespace("bytes"),
               js_name("reverse"))]]
auto imported_reverse(slice<byte> value) -> Vec<byte>;

[[pmacro::attr("wasm-js-macro::bindgen", export_name("wasm_js_bytes_roundtrip"),
               js_name("bytesRoundtrip"))]]
inline auto bytes_roundtrip(slice<byte> value) -> Vec<byte> {
  return imported_reverse(value);
}

[[pmacro::attr("wasm-js-macro::bindgen", import, js_namespace("values"),
               js_name("current"))]]
auto imported_value() -> JsValue;

[[pmacro::attr("wasm-js-macro::bindgen", export_name("wasm_js_value_roundtrip"),
               js_name("valueRoundtrip"))]]
inline auto value_roundtrip(JsValue value) -> JsValue {
  return rstd::move(value);
}

[[pmacro::attr("wasm-js-macro::bindgen", import, js_namespace("values"),
               js_name("optional"))]]
auto imported_optional() -> Option<JsValue>;

[[pmacro::attr("wasm-js-macro::bindgen",
               export_name("wasm_js_optional_present"),
               js_name("optionalPresent"))]]
inline auto optional_present() -> bool {
  return imported_optional().is_some();
}

[[pmacro::attr("wasm-js-macro::bindgen", import, js_namespace("values"),
               js_name("throwing"))]]
auto imported_fallible() -> Result<JsValue, JsError>;

[[pmacro::attr("wasm-js-macro::bindgen", export_name("wasm_js_catches_import"),
               js_name("catchesImport"))]]
inline auto catches_import() -> bool {
  return imported_fallible().is_err();
}

[[pmacro::attr("wasm-js-macro::bindgen", import, js_namespace("values"),
               js_name("promise"))]]
auto imported_promise() -> Promise<JsValue>;

[[pmacro::attr("wasm-js-macro::bindgen",
               export_name("wasm_js_promise_roundtrip"),
               js_name("promiseRoundtrip"))]]
inline auto promise_roundtrip() -> Promise<JsValue> {
  return imported_promise();
}

[[pmacro::attr("wasm-js-macro::bindgen", import, js_namespace("values"),
               js_name("rejected"))]]
auto imported_rejected_promise() -> Promise<JsValue>;

[[pmacro::attr("wasm-js-macro::bindgen",
               export_name("wasm_js_rejected_promise"),
               js_name("rejectedPromise"))]]
inline auto rejected_promise() -> Promise<JsValue> {
  return imported_rejected_promise();
}

} // namespace wasm_js
