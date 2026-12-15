module;
#include <rstd/macro.hpp>

export module wasmto.core:value;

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
WASMTO_VALUE_IMPORT("__wasmto_runtime_string")
auto string(rstd::uint32_t ptr, rstd::uint32_t len) -> rstd::uint32_t;
WASMTO_VALUE_IMPORT("__wasmto_runtime_parse_json")
auto parse_json(rstd::uint32_t ptr, rstd::uint32_t len) -> rstd::uint64_t;
WASMTO_VALUE_IMPORT("__wasmto_runtime_array") auto array() -> rstd::uint32_t;
WASMTO_VALUE_IMPORT("__wasmto_runtime_record") auto record() -> rstd::uint32_t;
WASMTO_VALUE_IMPORT("__wasmto_runtime_promise_reject")
auto promise_reject(rstd::uint32_t error) -> rstd::uint32_t;
WASMTO_VALUE_IMPORT("__wasmto_runtime_array_push")
void array_push(rstd::uint32_t array, rstd::uint32_t value);
WASMTO_VALUE_IMPORT("__wasmto_runtime_array_length")
auto array_length(rstd::uint32_t value) -> rstd::uint32_t;
WASMTO_VALUE_IMPORT("__wasmto_runtime_array_at")
auto array_at(rstd::uint32_t value, rstd::uint32_t index) -> rstd::uint32_t;
WASMTO_VALUE_IMPORT("__wasmto_runtime_value_kind")
auto value_kind(rstd::uint32_t value) -> rstd::uint32_t;
WASMTO_VALUE_IMPORT("__wasmto_runtime_same_value")
auto same_value(rstd::uint32_t left, rstd::uint32_t right) -> rstd::uint32_t;
WASMTO_VALUE_IMPORT("__wasmto_runtime_as_number") auto as_number(rstd::uint32_t value) -> double;
WASMTO_VALUE_IMPORT("__wasmto_runtime_array_buffer_copy")
auto array_buffer_copy(rstd::uint32_t value, double offset, rstd::uint32_t ptr, rstd::uint32_t len)
    -> rstd::uint32_t;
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
WASMTO_VALUE_IMPORT("__wasmto_runtime_is_well_formed_string")
auto is_well_formed_string(rstd::uint32_t handle) -> rstd::uint32_t;
WASMTO_VALUE_IMPORT("__wasmto_runtime_as_string")
auto as_string(rstd::uint32_t handle, rstd::uint32_t max_bytes) -> rstd::uint64_t;
WASMTO_VALUE_IMPORT("__wasmto_runtime_try_keys")
auto try_keys(rstd::uint32_t handle) -> rstd::uint64_t;
WASMTO_VALUE_IMPORT("__wasmto_runtime_try_is_array")
auto try_is_array(rstd::uint32_t handle) -> rstd::uint64_t;
WASMTO_VALUE_IMPORT("__wasmto_runtime_try_length")
auto try_length(rstd::uint32_t handle) -> rstd::uint64_t;
WASMTO_VALUE_IMPORT("__wasmto_runtime_try_at")
auto try_at(rstd::uint32_t handle, rstd::uint32_t index) -> rstd::uint64_t;
WASMTO_VALUE_IMPORT("__wasmto_runtime_try_property")
auto try_property(rstd::uint32_t handle, rstd::uint32_t ptr, rstd::uint32_t len) -> rstd::uint64_t;
WASMTO_VALUE_IMPORT("__wasmto_runtime_try_set")
auto try_set(rstd::uint32_t handle, rstd::uint32_t ptr, rstd::uint32_t len, rstd::uint32_t value)
    -> rstd::uint64_t;
#undef WASMTO_VALUE_IMPORT
}

} // namespace wasmto::abi

export namespace wasmto
{

static_assert(sizeof(f32) == 4 && alignof(f32) == 4);
static_assert(sizeof(u32) == 4 && alignof(u32) == 4);
static_assert(rstd::bit_cast<float>(1.0_f32) == 1.0f);
static_assert(rstd::bit_cast<rstd::uint32_t>(0x80000000_u32) == 0x80000000u);

class JsError;

class JsValue {
public:
    static auto object() -> JsValue { return from_raw(u32(abi::object())); }
    static auto number(f64 value) -> JsValue {
        return from_raw(u32(abi::number(value.to_primitive())));
    }
    static auto error(ref<str> message) -> JsValue;
    static auto string(ref<str> value) -> JsValue;
    static auto parse_json(ref<str> value) -> Result<JsValue, JsError>;
    static auto array() -> JsValue { return from_raw(u32(abi::array())); }
    static auto record() -> JsValue { return from_raw(u32(abi::record())); }
    void        push(const JsValue& value) const {
        abi::array_push(raw().to_primitive(), value.raw().to_primitive());
    }
    auto array_length() const -> Option<usize> {
        if (abi::value_kind(raw().to_primitive()) != 5) return None();
        return Some(usize(abi::array_length(raw().to_primitive())));
    }
    auto at(usize index) const -> JsValue {
        return from_raw(u32(abi::array_at(raw().to_primitive(), index.to_primitive())));
    }
    auto is_null() const noexcept -> bool { return handle_ == u32(1); }
    auto is_undefined() const noexcept -> bool { return handle_ == u32 {}; }
    auto is_object() const -> bool { return abi::value_kind(raw().to_primitive()) >= 4; }
    auto same_value(const JsValue& other) const -> bool {
        return abi::same_value(raw().to_primitive(), other.raw().to_primitive()) != 0;
    }
    auto as_number() const -> Option<f64> {
        if (abi::value_kind(raw().to_primitive()) != 1) return None();
        return Some(f64(abi::as_number(raw().to_primitive())));
    }
    auto try_keys() const -> Result<JsValue, JsError>;
    auto try_is_array() const -> Result<JsValue, JsError>;
    auto try_length() const -> Result<JsValue, JsError>;
    auto try_at(usize index) const -> Result<JsValue, JsError>;
    auto try_property(ref<str> name) const -> Result<JsValue, JsError>;
    auto try_set(ref<str> name, const JsValue& value) const -> Result<JsValue, JsError>;
    auto property(ref<str> name) const -> JsValue;
    void set_property(ref<str> name, const JsValue& value) const;
    auto as_bool() const -> Option<bool> {
        auto value = abi::as_bool(raw().to_primitive());
        return value == 0 ? Option<bool> {} : Some(value == 2);
    }
    auto is_well_formed_string() const -> bool {
        return abi::is_well_formed_string(raw().to_primitive()) != 0;
    }
    auto                  as_string(usize max_bytes = usize(usize::MAX)) const -> Option<String>;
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

class JsString {
    JsValue value_;
    explicit JsString(JsValue value): value_(rstd::move(value)) {}

public:
    static auto from_value(JsValue value) -> Result<JsString, JsError> {
        if (abi::value_kind(value.raw().to_primitive()) != 2)
            return Err(JsError(JsValue::error("Expected a JS string"_str)));
        return Ok(JsString(rstd::move(value)));
    }
    auto value() const -> const JsValue& { return value_; }
    // Check the UTF-8 budget before encoding or allocating in Wasm.
    auto to_string(usize max_bytes = usize(usize::MAX)) const -> Option<String> {
        return value_.as_string(max_bytes);
    }
};

// The low word owns a success handle; the high word stores an owned error handle plus one.
inline auto unpack_result(rstd::uint64_t status) -> Result<JsValue, JsError> {
    if (status >> 32) return Err(JsError(JsValue::from_raw(u32((status >> 32) - 1))));
    return Ok(JsValue::from_raw(u32(status)));
}
inline auto JsValue::try_keys() const -> Result<JsValue, JsError> {
    return unpack_result(abi::try_keys(raw().to_primitive()));
}
inline auto JsValue::try_is_array() const -> Result<JsValue, JsError> {
    return unpack_result(abi::try_is_array(raw().to_primitive()));
}
inline auto JsValue::try_length() const -> Result<JsValue, JsError> {
    return unpack_result(abi::try_length(raw().to_primitive()));
}
inline auto JsValue::try_at(usize index) const -> Result<JsValue, JsError> {
    return unpack_result(abi::try_at(raw().to_primitive(), index.to_primitive()));
}
inline auto JsValue::try_property(ref<str> name) const -> Result<JsValue, JsError> {
    return unpack_result(
        abi::try_property(raw().to_primitive(),
                          static_cast<rstd::uint32_t>(
                              reinterpret_cast<rstd::uintptr_t>(name.as_bytes().as_raw_ptr())),
                          name.len().to_primitive()));
}
inline auto JsValue::try_set(ref<str> name, const JsValue& value) const
    -> Result<JsValue, JsError> {
    return unpack_result(abi::try_set(raw().to_primitive(),
                                      static_cast<rstd::uint32_t>(reinterpret_cast<rstd::uintptr_t>(
                                          name.as_bytes().as_raw_ptr())),
                                      name.len().to_primitive(),
                                      value.raw().to_primitive()));
}

class ArrayBuffer {
public:
    explicit ArrayBuffer(JsValue value): value_(rstd::move(value)) {}
    static auto from_raw(u32 handle) -> ArrayBuffer {
        return ArrayBuffer(JsValue::from_raw(handle));
    }
    auto value() const -> const JsValue& { return value_; }
    auto raw() const -> u32 { return value_.raw(); }
    auto into_value() -> JsValue { return rstd::move(value_); }
    auto copy_to(mut_ref<byte[]> destination, u64 offset = u64 {}) const -> Result<empty, JsError>;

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
    static auto rejected(JsError error) -> Promise {
        return from_raw(u32(abi::promise_reject(error.value().raw().to_primitive())));
    }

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
inline auto JsValue::parse_json(ref<str> value) -> Result<JsValue, JsError> {
    auto pointer = static_cast<rstd::uint32_t>(
        reinterpret_cast<rstd::uintptr_t>(value.as_bytes().as_raw_ptr()));
    return unpack_result(abi::parse_json(pointer, value.len().to_primitive()));
}
inline auto JsValue::string(ref<str> value) -> JsValue {
    auto pointer = static_cast<rstd::uint32_t>(
        reinterpret_cast<rstd::uintptr_t>(value.as_bytes().as_raw_ptr()));
    return from_raw(u32(abi::string(pointer, value.len().to_primitive())));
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
inline auto JsValue::as_string(usize max_bytes) const -> Option<String> {
    if (abi::value_kind(raw().to_primitive()) != 2) return None();
    auto value = abi::as_string(raw().to_primitive(), max_bytes.to_primitive());
    if (value == rstd::uint64_t(-1)) return None();
    return Some(abi::take_utf8(value));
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

inline auto ArrayBuffer::copy_to(mut_ref<byte[]> destination, u64 offset) const
    -> Result<empty, JsError> {
    auto number = abi::safe_number(offset);
    if (number.is_err()) return Err(rstd::move(number).unwrap_err());
    auto pointer =
        static_cast<rstd::uint32_t>(reinterpret_cast<rstd::uintptr_t>(destination.as_raw_ptr()));
    auto error = u32(abi::array_buffer_copy(
        raw().to_primitive(), number->to_primitive(), pointer, destination.len().to_primitive()));
    if (error != u32 {}) return Err(JsError(JsValue::from_raw(error)));
    return Ok(empty {});
}

template<typename T>
concept NumberValue =
    ((rstd::num::SignedInteger<T> || rstd::num::UnsignedInteger<T> || rstd::num::Float<T>) ||
     (__is_same(T, int) || __is_same(T, unsigned int) || __is_same(T, float) ||
      __is_same(T, double))) &&
    sizeof(T) <= 8;
template<typename T>
struct ValueCodec {
    static auto encode(const T& value) -> Result<JsValue, JsError>
        requires(
            NumberValue<T> || requires { value.try_to_value(); } || requires { value.value(); })
    {
        if constexpr (requires { value.try_to_value(); })
            return value.try_to_value();
        else if constexpr (requires { value.value(); })
            return Ok(JsValue(value.value()));
        else {
            auto number = as_cast<f64>(value);
            if (! number.is_finite())
                return Err(JsError(JsValue::error("Expected a finite JS number"_str)));
            return Ok(JsValue::number(number));
        }
    }
    static auto decode(JsValue value) -> Result<T, JsError>
        requires(NumberValue<T> || requires { T::from_raw(u32 {}); })
    {
        if constexpr (requires { T::from_raw(u32 {}); }) {
            if (! value.is_object())
                return Err(JsError(JsValue::error("Expected a JS object"_str)));
            return Ok(T::from_raw(value.into_raw()));
        } else {
            auto number = value.as_number();
            if (number.is_none() || ! __builtin_isfinite(number->to_primitive()))
                return Err(JsError(JsValue::error("Expected a finite JS number"_str)));
            if constexpr (requires {
                              T::MIN;
                              T::MAX;
                          } && ! rstd::mtp::same_as<T, f32> && ! rstd::mtp::same_as<T, f64>) {
                if (*number < as_cast<f64>(T::MIN) || *number > as_cast<f64>(T::MAX) ||
                    __builtin_trunc(number->to_primitive()) != number->to_primitive())
                    return Err(JsError(JsValue::error("JS number cannot be represented"_str)));
            }
            if constexpr (__is_same(T, int) || __is_same(T, unsigned int)) {
                constexpr double lower = __is_same(T, int) ? -2147483648.0 : 0.0;
                constexpr double upper = __is_same(T, int) ? 2147483647.0 : 4294967295.0;
                if (number->to_primitive() < lower || number->to_primitive() > upper ||
                    __builtin_trunc(number->to_primitive()) != number->to_primitive())
                    return Err(JsError(JsValue::error("JS number cannot be represented"_str)));
            }
            if constexpr (__is_same(T, float) || __is_same(T, f32)) {
                if (__builtin_fabs(number->to_primitive()) > 3.4028234663852886e38)
                    return Err(JsError(JsValue::error("JS number cannot be represented"_str)));
            }
            auto decoded = as_cast<T>(*number);
            return Ok(rstd::move(decoded));
        }
    }
};

template<>
struct ValueCodec<JsValue> {
    static auto encode(const JsValue& value) -> Result<JsValue, JsError> {
        return Ok(JsValue(value));
    }
    static auto decode(JsValue value) -> Result<JsValue, JsError> { return Ok(rstd::move(value)); }
};
template<>
struct ValueCodec<JsString> {
    static auto encode(const JsString& value) -> Result<JsValue, JsError> {
        return Ok(JsValue(value.value()));
    }
    static auto decode(JsValue value) -> Result<JsString, JsError> {
        return JsString::from_value(rstd::move(value));
    }
};
template<>
struct ValueCodec<String> {
    static auto encode(const String& value) -> Result<JsValue, JsError> {
        return Ok(JsValue::string(value.as_str()));
    }
    static auto decode(JsValue value) -> Result<String, JsError> {
        auto text = value.as_string();
        if (text.is_none()) return Err(JsError(JsValue::error("Expected a JS string"_str)));
        return Ok(rstd::move(*text));
    }
};
template<>
struct ValueCodec<ref<str>> {
    static auto encode(ref<str> value) -> Result<JsValue, JsError> {
        return Ok(JsValue::string(value));
    }
};
template<>
struct ValueCodec<bool> {
    static auto encode(bool value) -> Result<JsValue, JsError> {
        return Ok(JsValue::boolean(value));
    }
    static auto decode(JsValue value) -> Result<bool, JsError> {
        auto boolean = value.as_bool();
        if (boolean.is_none()) return Err(JsError(JsValue::error("Expected a JS boolean"_str)));
        return Ok(*boolean);
    }
};
template<>
struct ValueCodec<empty> {
    static auto encode(empty) -> Result<JsValue, JsError> { return Ok(JsValue::undefined()); }
    static auto decode(JsValue value) -> Result<empty, JsError> {
        if (! value.is_undefined()) return Err(JsError(JsValue::error("Expected undefined"_str)));
        return Ok(empty {});
    }
};

template<typename T>
struct ExactNumberCodec {
    static auto encode(T value) -> Result<JsValue, JsError> {
        auto number = abi::safe_number(value);
        if (number.is_err()) return Err(rstd::move(number).unwrap_err());
        return Ok(JsValue::number(*number));
    }
    static auto decode(JsValue value) -> Result<T, JsError> {
        auto number = value.as_number();
        if (number.is_none() || ! __builtin_isfinite(number->to_primitive()) ||
            __builtin_trunc(number->to_primitive()) != number->to_primitive() ||
            *number > 9007199254740991.0_f64 ||
            *number < (rstd::mtp::same_as<T, u64> ? 0.0_f64 : -9007199254740991.0_f64))
            return Err(JsError(JsValue::error("Expected an exact integer Number"_str)));
        return Ok(as_cast<T>(*number));
    }
};
template<>
struct ValueCodec<u64> : ExactNumberCodec<u64> {};
template<>
struct ValueCodec<i64> : ExactNumberCodec<i64> {};

template<typename T>
struct ValueCodec<Option<T>> {
    static auto encode(const Option<T>& value) -> Result<JsValue, JsError> {
        if (value.is_none()) return Ok(JsValue::null());
        return ValueCodec<T>::encode(*value);
    }
    static auto decode(JsValue value) -> Result<Option<T>, JsError> {
        if (value.is_null()) return Ok(Option<T> {});
        auto decoded = ValueCodec<T>::decode(rstd::move(value));
        if (decoded.is_err()) return Err(rstd::move(decoded).unwrap_err());
        return Ok(Some(rstd::move(decoded).unwrap()));
    }
};

template<typename T>
auto encode_js_value(const T& value) -> Result<JsValue, JsError> {
    return ValueCodec<T>::encode(value);
}
template<typename T>
auto decode_js_value(JsValue value) -> Result<T, JsError> {
    return ValueCodec<T>::decode(rstd::move(value));
}
template<typename T>
auto encode_js_sequence(slice<T> values) -> Result<JsValue, JsError> {
    auto output = JsValue::array();
    for (const auto& value : values) {
        auto encoded = encode_js_value(value);
        if (encoded.is_err()) return Err(rstd::move(encoded).unwrap_err());
        output.push(*encoded);
    }
    return Ok(rstd::move(output));
}
template<typename T>
struct ValueCodec<Vec<T>> {
    static auto encode(const Vec<T>& value) -> Result<JsValue, JsError> {
        return encode_js_sequence(value.as_slice());
    }
    static auto decode(JsValue value) -> Result<Vec<T>, JsError> {
        auto length = value.array_length();
        if (length.is_none()) return Err(JsError(JsValue::error("Expected a JS array"_str)));
        auto output = Vec<T>::with_capacity(*length);
        for (auto index = usize {}; index < *length; ++index) {
            auto decoded = decode_js_value<T>(value.at(index));
            if (decoded.is_err()) return Err(rstd::move(decoded).unwrap_err());
            output.push(rstd::move(decoded).unwrap());
        }
        return Ok(rstd::move(output));
    }
};

template<typename T>
class Record {
public:
    struct Entry {
        String key;
        T      value;
    };
    auto insert(ref<str> key, T value) -> Record& {
        for (auto index = usize {}; index < entries_.len(); ++index) {
            auto& entry = entries_[index];
            if (entry.key.as_str() == key) {
                entry.value = rstd::move(value);
                return *this;
            }
        }
        entries_.push(Entry { String::make(key), rstd::move(value) });
        return *this;
    }
    auto try_to_value() const -> Result<JsValue, JsError> {
        auto output = JsValue::record();
        for (const auto& entry : entries_.as_slice()) {
            auto encoded = encode_js_value(entry.value);
            if (encoded.is_err()) return Err(rstd::move(encoded).unwrap_err());
            output.set_property(entry.key.as_str(), *encoded);
        }
        return Ok(rstd::move(output));
    }

private:
    Vec<Entry> entries_;
};

template<typename... Ts>
class Union {
public:
    template<typename T>
    explicit Union(T&& value)
        requires((rstd::mtp::same_as<rstd::mtp::rm_cvf<T>, Ts>) || ...)
    {
        auto encoded = encode_js_value(value);
        if (encoded.is_err())
            error_ = Some(rstd::move(encoded).unwrap_err());
        else
            value_ = Some(rstd::move(encoded).unwrap());
    }
    auto try_to_value() const -> Result<JsValue, JsError> {
        if (error_.is_some()) return Err(JsError(error_->value()));
        return Ok(JsValue(*value_));
    }

private:
    Option<JsValue> value_;
    Option<JsError> error_;
};

} // namespace wasmto
