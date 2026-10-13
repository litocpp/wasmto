module;
#include <rstd/macro.hpp>

export module wasmto;

import rstd;

using namespace rstd::prelude;
using namespace rstd::literals;

namespace wasmto::abi
{

extern "C" {
#if RSTD_ARCH_WASM32 && RSTD_OS_UNKNOWN
[[clang::import_module("wasmto"), clang::import_name("__wasmto_runtime_clone")]]
#endif
auto clone_handle(rstd::uint32_t handle) noexcept -> rstd::uint32_t;

#if RSTD_ARCH_WASM32 && RSTD_OS_UNKNOWN
[[clang::import_module("wasmto"), clang::import_name("__wasmto_runtime_drop")]]
#endif
void drop_handle(rstd::uint32_t handle) noexcept;

auto __rstd_alloc(rstd::size_t size, rstd::size_t alignment) -> void*;
void __rstd_dealloc(void* pointer, rstd::size_t size, rstd::size_t alignment);

#if RSTD_ARCH_WASM32 && RSTD_OS_UNKNOWN
#define WASMTO_VALUE_IMPORT(name) [[clang::import_module("wasmto"), clang::import_name(name)]]
#else
#define WASMTO_VALUE_IMPORT(name)
#endif
WASMTO_VALUE_IMPORT("__wasmto_runtime_object") auto object() -> rstd::uint32_t;
WASMTO_VALUE_IMPORT("__wasmto_runtime_number") auto number(double value) -> rstd::uint32_t;
WASMTO_VALUE_IMPORT("__wasmto_runtime_error")
auto error(rstd::uint32_t ptr, rstd::uint32_t len) -> rstd::uint32_t;
WASMTO_VALUE_IMPORT("__wasmto_runtime_property")
auto property(rstd::uint32_t handle, rstd::uint32_t ptr, rstd::uint32_t len) -> rstd::uint32_t;
WASMTO_VALUE_IMPORT("__wasmto_runtime_set_property")
void set_property(rstd::uint32_t handle,
                  rstd::uint32_t ptr,
                  rstd::uint32_t len,
                  rstd::uint32_t value);
WASMTO_VALUE_IMPORT("__wasmto_runtime_as_bool")
auto as_bool(rstd::uint32_t handle) -> rstd::uint32_t;
WASMTO_VALUE_IMPORT("__wasmto_runtime_as_string")
auto as_string(rstd::uint32_t handle) -> rstd::uint64_t;
#undef WASMTO_VALUE_IMPORT
}

} // namespace wasmto::abi

export namespace wasmto
{

static_assert(sizeof(f32) == 4 && alignof(f32) == 4);
static_assert(sizeof(u32) == 4 && alignof(u32) == 4);
static_assert(rstd::bit_cast<float>(1.0_f32) == 1.0f);
static_assert(rstd::bit_cast<rstd::uint32_t>(0x80000000_u32) == 0x80000000u);

class JsValue {
public:
    static auto object() -> JsValue { return from_raw(u32(abi::object())); }
    static auto number(f64 value) -> JsValue {
        return from_raw(u32(abi::number(value.to_primitive())));
    }
    static auto error(ref<str> message) -> JsValue;
    auto        property(ref<str> name) const -> JsValue;
    void        set_property(ref<str> name, const JsValue& value) const;
    auto        as_bool() const -> Option<bool> {
        auto value = abi::as_bool(raw().to_primitive());
        return value == 0 ? Option<bool> {} : Some(value == 2);
    }
    auto                  as_string() const -> Option<String>;
    static constexpr auto undefined() noexcept -> JsValue { return JsValue(u32 {}); }
    static constexpr auto null() noexcept -> JsValue { return JsValue(u32(1)); }
    static constexpr auto boolean(bool value) noexcept -> JsValue {
        return JsValue(value ? u32(2) : u32(3));
    }
    static constexpr auto from_raw(u32 handle) noexcept -> JsValue { return JsValue(handle); }

    JsValue() noexcept = default;
    JsValue(const JsValue& other) noexcept
        : handle_(other.owned() ? u32(abi::clone_handle(other.handle_.to_primitive()))
                                : other.handle_) {}
    auto operator=(const JsValue& other) noexcept -> JsValue& {
        if (this == rstd::addressof(other)) return *this;
        reset();
        handle_ =
            other.owned() ? u32(abi::clone_handle(other.handle_.to_primitive())) : other.handle_;
        return *this;
    }
    JsValue(JsValue&& other) noexcept: handle_(other.handle_) { other.handle_ = u32 {}; }
    auto operator=(JsValue&& other) noexcept -> JsValue& {
        if (this == rstd::addressof(other)) return *this;
        reset();
        handle_       = other.handle_;
        other.handle_ = u32 {};
        return *this;
    }
    ~JsValue() { reset(); }

    auto raw() const noexcept -> u32 { return handle_; }
    auto into_raw() noexcept -> u32 {
        auto result = handle_;
        handle_     = u32 {};
        return result;
    }

    friend auto operator==(const JsValue&, const JsValue&) noexcept -> bool = default;

private:
    u32 handle_ {};

    explicit constexpr JsValue(u32 handle) noexcept: handle_(handle) {}
    auto owned() const noexcept -> bool { return handle_ >= u32(4); }
    void reset() noexcept {
        if (owned()) abi::drop_handle(handle_.to_primitive());
        handle_ = u32 {};
    }
};

template<typename Tag>
class Handle {
public:
    Handle() noexcept = default;
    explicit Handle(JsValue value) noexcept: value_(rstd::move(value)) {}

    static auto from_raw(u32 handle) noexcept -> Handle {
        return Handle(JsValue::from_raw(handle));
    }
    auto value() const noexcept -> const JsValue& { return value_; }
    auto into_value() noexcept -> JsValue { return rstd::move(value_); }
    auto raw() const noexcept -> u32 { return value_.raw(); }

private:
    JsValue value_;
};

class JsError {
public:
    explicit JsError(JsValue value) noexcept: value_(rstd::move(value)) {}
    auto value() const noexcept -> const JsValue& { return value_; }
    auto into_value() noexcept -> JsValue { return rstd::move(value_); }

private:
    JsValue value_;
};

class BorrowedBytes {
public:
    explicit BorrowedBytes(slice<byte> value) noexcept: value_(value) {}
    auto as_raw_ptr() const noexcept { return value_.as_raw_ptr(); }
    auto len() const noexcept { return value_.len(); }

private:
    slice<byte> value_;
};

template<typename T>
class Promise {
public:
    Promise() noexcept = default;
    explicit Promise(JsValue value) noexcept: value_(rstd::move(value)) {}

    static auto from_raw(u32 handle) noexcept -> Promise {
        return Promise(JsValue::from_raw(handle));
    }
    auto raw() const noexcept -> u32 { return value_.raw(); }
    auto into_value() noexcept -> JsValue { return rstd::move(value_); }

private:
    JsValue value_;
};

namespace abi
{

struct OwnedBuffer {
    u32 pointer {};
    u32 length {};
};

auto borrowed_utf8(u32 pointer, u32 length) noexcept -> Result<ref<str>, rstd::str_::Utf8Error> {
    auto bytes = slice<u8>::from_raw_parts(
        reinterpret_cast<const byte*>(static_cast<rstd::uintptr_t>(pointer.to_primitive())),
        usize(length.to_primitive()));
    return rstd::str_::from_utf8(bytes);
}

auto require_utf8(u32 pointer, u32 length) -> ref<str> {
    auto text = borrowed_utf8(pointer, length);
    if (text.is_err()) rstd::panic { "wasmto received invalid UTF-8" };
    return text.unwrap();
}

auto copy_utf8(ref<str> value) noexcept -> Option<OwnedBuffer> {
    if (value.is_empty()) return Some(OwnedBuffer {});
    auto  length = value.len().to_primitive();
    auto* data   = static_cast<u8*>(__rstd_alloc(length, alignof(u8)));
    if (data == nullptr) return None();
    __builtin_memcpy(data, value.as_bytes().as_raw_ptr(), length);
    return Some(OwnedBuffer {
        .pointer = u32(static_cast<rstd::uint32_t>(reinterpret_cast<rstd::uintptr_t>(data))),
        .length  = u32(static_cast<rstd::uint32_t>(length)),
    });
}

auto copy_bytes(slice<byte> value) noexcept -> Option<OwnedBuffer> {
    if (value.is_empty()) return Some(OwnedBuffer {});
    auto  length = value.len().to_primitive();
    auto* data   = static_cast<byte*>(__rstd_alloc(length, alignof(byte)));
    if (data == nullptr) return None();
    __builtin_memcpy(data, value.as_raw_ptr(), length);
    return Some(OwnedBuffer {
        .pointer = u32(static_cast<rstd::uint32_t>(reinterpret_cast<rstd::uintptr_t>(data))),
        .length  = u32(static_cast<rstd::uint32_t>(length)),
    });
}

void free_buffer(OwnedBuffer buffer) noexcept;

auto pack_utf8(ref<str> value) noexcept -> rstd::uint64_t {
    auto buffer = copy_utf8(value);
    if (buffer.is_none()) return 0;
    return (static_cast<rstd::uint64_t>(buffer->length.to_primitive()) << 32) |
           buffer->pointer.to_primitive();
}

auto pack_bytes(slice<byte> value) noexcept -> rstd::uint64_t {
    auto buffer = copy_bytes(value);
    if (buffer.is_none()) return 0;
    return (static_cast<rstd::uint64_t>(buffer->length.to_primitive()) << 32) |
           buffer->pointer.to_primitive();
}

auto take_utf8(rstd::uint64_t packed) -> String {
    auto buffer = OwnedBuffer {
        .pointer = u32(static_cast<rstd::uint32_t>(packed)),
        .length  = u32(static_cast<rstd::uint32_t>(packed >> 32)),
    };
    auto result = String::make(require_utf8(buffer.pointer, buffer.length));
    free_buffer(buffer);
    return result;
}

auto take_bytes(rstd::uint64_t packed) -> Vec<byte> {
    auto buffer = OwnedBuffer {
        .pointer = u32(static_cast<rstd::uint32_t>(packed)),
        .length  = u32(static_cast<rstd::uint32_t>(packed >> 32)),
    };
    auto bytes = slice<byte>::from_raw_parts(
        reinterpret_cast<const byte*>(static_cast<rstd::uintptr_t>(buffer.pointer.to_primitive())),
        usize(buffer.length.to_primitive()));
    auto result = Vec<byte>::from(bytes);
    free_buffer(buffer);
    return result;
}

void free_buffer(OwnedBuffer buffer) noexcept {
    if (buffer.pointer == u32 {}) return;
    auto* data =
        reinterpret_cast<void*>(static_cast<rstd::uintptr_t>(buffer.pointer.to_primitive()));
    __rstd_dealloc(data, buffer.length.to_primitive(), alignof(u8));
}

} // namespace abi

inline auto JsValue::error(ref<str> message) -> JsValue {
    auto pointer = static_cast<rstd::uint32_t>(
        reinterpret_cast<rstd::uintptr_t>(message.as_bytes().as_raw_ptr()));
    return from_raw(u32(abi::error(pointer, message.len().to_primitive())));
}
inline auto JsValue::property(ref<str> name) const -> JsValue {
    auto pointer = static_cast<rstd::uint32_t>(
        reinterpret_cast<rstd::uintptr_t>(name.as_bytes().as_raw_ptr()));
    return from_raw(u32(abi::property(raw().to_primitive(), pointer, name.len().to_primitive())));
}
inline void JsValue::set_property(ref<str> name, const JsValue& value) const {
    auto pointer = static_cast<rstd::uint32_t>(
        reinterpret_cast<rstd::uintptr_t>(name.as_bytes().as_raw_ptr()));
    abi::set_property(
        raw().to_primitive(), pointer, name.len().to_primitive(), value.raw().to_primitive());
}
inline auto JsValue::as_string() const -> Option<String> {
    auto value = abi::as_string(raw().to_primitive());
    return value == 0 ? Option<String> {} : Some(abi::take_utf8(value));
}

namespace abi
{
template<typename T>
auto safe_number(T value) -> Result<f64, JsError> {
    auto number = as_cast<f64>(value);
    if (number > 9007199254740991.0_f64 || number < -9007199254740991.0_f64)
        return Err(JsError(JsValue::error("Integer exceeds JavaScript's exact range"_str)));
    return Ok(number);
}
} // namespace abi

[[pmacro::attr("wasmto::bindgen", import, js_namespace("performance"), js_name("now"))]]
auto performance_now() noexcept -> double;

[[pmacro::attr("wasmto::bindgen", export_name("wasmto_runtime_clock"), js_name("runtimeClock"))]]
inline auto runtime_clock() noexcept -> double {
    return performance_now();
}

[[pmacro::attr("wasmto::bindgen", import, js_namespace("text"), js_name("upper"))]]
auto imported_upper(ref<str> value) -> String;

[[pmacro::attr("wasmto::bindgen",
               export_name("wasmto_string_roundtrip"),
               js_name("stringRoundtrip"))]]
inline auto string_roundtrip(ref<str> value) -> String {
    return imported_upper(value);
}

[[pmacro::attr("wasmto::bindgen", import, js_namespace("bytes"), js_name("reverse"))]]
auto imported_reverse(slice<byte> value) -> Vec<byte>;

[[pmacro::attr("wasmto::bindgen",
               export_name("wasmto_bytes_roundtrip"),
               js_name("bytesRoundtrip"))]]
inline auto bytes_roundtrip(slice<byte> value) -> Vec<byte> {
    return imported_reverse(value);
}

[[pmacro::attr("wasmto::bindgen", import, js_namespace("values"), js_name("current"))]]
auto imported_value() -> JsValue;

[[pmacro::attr("wasmto::bindgen",
               export_name("wasmto_value_roundtrip"),
               js_name("valueRoundtrip"))]]
inline auto value_roundtrip(JsValue value) -> JsValue {
    return rstd::move(value);
}

[[pmacro::attr("wasmto::bindgen", import, js_namespace("values"), js_name("optional"))]]
auto imported_optional() -> Option<JsValue>;

[[pmacro::attr("wasmto::bindgen",
               export_name("wasmto_optional_present"),
               js_name("optionalPresent"))]]
inline auto optional_present() -> bool {
    return imported_optional().is_some();
}

[[pmacro::attr("wasmto::bindgen", import, js_namespace("values"), js_name("throwing"))]]
auto imported_fallible() -> Result<JsValue, wasmto::JsError>;

[[pmacro::attr("wasmto::bindgen", export_name("wasmto_catches_import"), js_name("catchesImport"))]]
inline auto catches_import() -> bool {
    return imported_fallible().is_err();
}

[[pmacro::attr("wasmto::bindgen", import, js_namespace("values"), js_name("promise"))]]
auto imported_promise() -> Promise<JsValue>;

[[pmacro::attr("wasmto::bindgen",
               export_name("wasmto_promise_roundtrip"),
               js_name("promiseRoundtrip"))]]
inline auto promise_roundtrip() -> Promise<JsValue> {
    return imported_promise();
}

[[pmacro::attr("wasmto::bindgen", import, js_namespace("values"), js_name("rejected"))]]
auto imported_rejected_promise() -> Promise<JsValue>;

[[pmacro::attr("wasmto::bindgen",
               export_name("wasmto_rejected_promise"),
               js_name("rejectedPromise"))]]
inline auto rejected_promise() -> Promise<JsValue> {
    return imported_rejected_promise();
}

} // namespace wasmto
