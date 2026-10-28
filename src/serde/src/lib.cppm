export module wasmto.serde;
export import wasmto;
export import rstd.serde;
export import :description;
import rstd;
using namespace rstd::prelude;
using namespace rstd::literals;

export namespace wasmto::serde
{
using Error    = rstd::serde::Error;
using DataPath = rstd::serde::DataPath;
class JsSequenceSerializer;
class JsMapSerializer;
class JsSequenceAccess;
class JsMapAccess;
class JsEnumAccess;

class JsSerializer {
    DataPath path_;

public:
    using value_type    = JsValue;
    using error_type    = Error;
    using result_type   = Result<JsValue, Error>;
    using sequence_type = JsSequenceSerializer;
    using map_type      = JsMapSerializer;
    JsSerializer()      = default;
    explicit JsSerializer(DataPath path): path_(rstd::move(path)) {}
    auto invalid_value(ref<str> message) const -> Error {
        return Error::invalid_value(path_.clone(), message);
    }
    auto unsupported(ref<str> message) const -> Error {
        return Error::unsupported(path_.clone(), message);
    }
    auto serialize_none() -> result_type { return Ok(JsValue::null()); }
    auto serialize_unit() -> result_type { return Ok(JsValue::null()); }
    auto serialize_bool(bool value) -> result_type { return Ok(JsValue::boolean(value)); }
    template<typename T>
    auto number(T value) -> result_type {
        auto result = encode_js_value(value);
        if (result.is_err())
            return Err(invalid_value("Number is outside the JavaScript range"_str));
        return Ok(rstd::move(result).unwrap_unchecked());
    }
    auto serialize_i64(i64 value) -> result_type { return number(value); }
    auto serialize_u64(u64 value) -> result_type { return number(value); }
    auto serialize_f64(f64 value) -> result_type {
        if (! value.is_finite()) return Err(invalid_value("Expected a finite number"_str));
        return number(value);
    }
    auto serialize_string(ref<str> value) -> result_type { return Ok(JsValue::string(value)); }
    auto serialize_unit_variant(ref<str> value) -> result_type { return serialize_string(value); }
    template<typename T>
    auto serialize_some(const T& value) -> result_type {
        static_assert(! nullable<T>, "Nested nullable values require a tagged representation");
        auto encoded = rstd::serde::serialize(*this, value);
        if (encoded.is_ok() && (encoded->is_null() || encoded->is_undefined()))
            return Err(unsupported("Nested nullable values require a tagged representation"_str));
        return encoded;
    }
    template<typename T>
    auto serialize_newtype(ref<str>, const T& value) -> result_type {
        return rstd::serde::serialize(*this, value);
    }
    template<typename T>
    auto serialize_newtype_variant(ref<str>, const T&) -> result_type {
        return Err(unsupported("Payload enums are unsupported"_str));
    }
    auto serialize_bytes(slice<u8> values) -> result_type;
    auto begin_sequence(usize) -> Result<JsSequenceSerializer, Error>;
    auto begin_map(usize) -> Result<JsMapSerializer, Error>;
};

class JsSequenceSerializer {
    JsValue  value_ = JsValue::array();
    DataPath path_;
    usize    index_ {};
    bool     ended_ {};

public:
    using error_type = Error;
    explicit JsSequenceSerializer(DataPath path): path_(rstd::move(path)) {}
    template<typename T>
    auto element(const T& value) -> Result<empty, Error> {
        if (ended_) return Err(Error::invariant(path_.clone(), "Sequence already ended"_str));
        auto serializer = JsSerializer(path_.with_index(index_));
        auto encoded    = rstd::serde::serialize(serializer, value);
        if (encoded.is_err()) return Err(rstd::move(encoded).unwrap_err_unchecked());
        auto key    = rstd::format("{}", index_);
        auto result = value_.try_set(key.as_str(), *encoded);
        if (result.is_err())
            return Err(serializer.invalid_value("JavaScript array write failed"_str));
        ++index_;
        return Ok(empty {});
    }
    auto end() -> Result<JsValue, Error> {
        if (ended_) return Err(Error::invariant(path_.clone(), "Sequence already ended"_str));
        ended_ = true;
        return Ok(rstd::move(value_));
    }
};
class JsMapSerializer {
    JsValue        value_ = JsValue::record();
    DataPath       path_;
    Option<String> key_;
    bool           ended_ {};

public:
    using error_type = Error;
    explicit JsMapSerializer(DataPath path): path_(rstd::move(path)) {}
    template<typename T>
    auto key(const T& value) -> Result<empty, Error> {
        if (ended_ || key_.is_some())
            return Err(Error::invariant(path_.clone(), "Invalid map key state"_str));
        auto serializer = JsSerializer(path_.clone());
        auto encoded    = rstd::serde::serialize(serializer, value);
        if (encoded.is_err()) return Err(rstd::move(encoded).unwrap_err_unchecked());
        key_ = encoded->as_string();
        if (key_.is_none())
            return Err(serializer.unsupported("JavaScript record keys must be strings"_str));
        return Ok(empty {});
    }
    template<typename T>
    auto value(const T& value) -> Result<empty, Error> {
        if (ended_ || key_.is_none())
            return Err(Error::invariant(path_.clone(), "Invalid map value state"_str));
        auto serializer = JsSerializer(path_.with_field(key_->as_str()));
        auto encoded    = rstd::serde::serialize(serializer, value);
        if (encoded.is_err()) return Err(rstd::move(encoded).unwrap_err_unchecked());
        auto written = value_.try_set(key_->as_str(), *encoded);
        if (written.is_err())
            return Err(serializer.invalid_value("JavaScript property write failed"_str));
        key_ = None();
        return Ok(empty {});
    }
    auto end() -> Result<JsValue, Error> {
        if (ended_ || key_.is_some())
            return Err(Error::invariant(path_.clone(), "Invalid map end state"_str));
        ended_ = true;
        return Ok(rstd::move(value_));
    }
};
inline auto JsSerializer::begin_sequence(usize) -> Result<JsSequenceSerializer, Error> {
    return Ok(JsSequenceSerializer(path_.clone()));
}
inline auto JsSerializer::begin_map(usize) -> Result<JsMapSerializer, Error> {
    return Ok(JsMapSerializer(path_.clone()));
}
inline auto JsSerializer::serialize_bytes(slice<u8> values) -> result_type {
    auto sequence = JsSequenceSerializer(path_.clone());
    for (auto value : values) {
        auto result = sequence.element(value);
        if (result.is_err()) return Err(rstd::move(result).unwrap_err_unchecked());
    }
    return sequence.end();
}

class JsDeserializer {
    JsValue  value_;
    DataPath path_;

public:
    using error_type    = Error;
    using sequence_type = JsSequenceAccess;
    using map_type      = JsMapAccess;
    using enum_type     = JsEnumAccess;
    explicit JsDeserializer(JsValue value, DataPath path = {})
        : value_(rstd::move(value)), path_(rstd::move(path)) {}
    auto invalid_value(ref<str> message) const -> Error {
        return Error::invalid_value(path_.clone(), message);
    }
    auto missing_field(ref<str> name) const -> Error {
        return Error::missing_field(path_.clone(), name);
    }
    auto unknown_field(ref<str> name) const -> Error {
        return Error::unknown_field(path_.clone(), name);
    }
    auto unknown_variant(ref<str> name) const -> Error {
        return Error::unknown_variant(path_.clone(), name);
    }
    auto duplicate_field(ref<str> name) const -> Error {
        return Error::duplicate_field(path_.clone(), name);
    }
    auto invariant(ref<str> name) const -> Error { return Error::invariant(path_.clone(), name); }
    auto unsupported(ref<str> name) const -> Error {
        return Error::unsupported(path_.clone(), name);
    }
    auto ignore_value() -> Result<empty, Error> { return Ok(empty {}); }
    auto deserialize_unit() -> Result<empty, Error> {
        if (! value_.is_null()) return Err(invalid_value("Expected null"_str));
        return Ok(empty {});
    }
    template<typename T>
    auto scalar() -> Result<T, Error> {
        auto result = decode_js_value<T>(value_);
        if (result.is_err())
            return Err(invalid_value("Unexpected JavaScript value or numeric range"_str));
        return Ok(rstd::move(result).unwrap_unchecked());
    }
    auto deserialize_bool() -> Result<bool, Error> { return scalar<bool>(); }
    auto deserialize_i64() -> Result<i64, Error> { return scalar<i64>(); }
    auto deserialize_u64() -> Result<u64, Error> { return scalar<u64>(); }
    auto deserialize_f64() -> Result<f64, Error> { return scalar<f64>(); }
    auto deserialize_string() -> Result<String, Error> { return scalar<String>(); }
    auto deserialize_bytes() -> Result<Vec<u8>, Error> {
        return rstd::serde::deserialize<Vec<u8>>(*this);
    }
    template<typename T>
    auto deserialize_option() -> Result<Option<T>, Error> {
        static_assert(! nullable<T>, "Nested nullable values require a tagged representation");
        if (value_.is_null()) return Ok(None<T>());
        auto decoded = rstd::serde::deserialize<T>(*this);
        if (decoded.is_err()) return Err(rstd::move(decoded).unwrap_err_unchecked());
        return Ok(Some(rstd::move(decoded).unwrap_unchecked()));
    }
    template<typename T>
    auto deserialize_newtype(ref<str>) -> Result<T, Error> {
        return rstd::serde::deserialize<T>(*this);
    }
    auto begin_sequence() -> Result<JsSequenceAccess, Error>;
    auto begin_map() -> Result<JsMapAccess, Error>;
    auto begin_enum() -> Result<JsEnumAccess, Error>;
};

class JsSequenceAccess {
    JsValue  value_;
    DataPath path_;
    usize    length_, index_ {};
    bool     ended_ {};

public:
    using error_type = Error;
    JsSequenceAccess(JsValue value, DataPath path, usize length)
        : value_(rstd::move(value)), path_(rstd::move(path)), length_(length) {}
    template<typename T>
    auto next() -> Result<Option<T>, Error> {
        if (ended_) return Err(Error::invariant(path_.clone(), "Sequence already ended"_str));
        if (index_ == length_) return Ok(None<T>());
        auto item = value_.try_at(index_);
        if (item.is_err())
            return Err(Error::invalid_value(path_.with_index(index_),
                                            "JavaScript element read failed"_str));
        auto child = JsDeserializer(rstd::move(item).unwrap_unchecked(), path_.with_index(index_));
        auto decoded = rstd::serde::deserialize<T>(child);
        if (decoded.is_err()) return Err(rstd::move(decoded).unwrap_err_unchecked());
        ++index_;
        return Ok(Some(rstd::move(decoded).unwrap_unchecked()));
    }
    auto end() -> Result<empty, Error> {
        if (ended_ || index_ != length_)
            return Err(Error::invariant(path_.clone(), "Invalid sequence end state"_str));
        ended_ = true;
        return Ok(empty {});
    }
};
class JsMapAccess {
    JsValue        value_, keys_;
    DataPath       path_;
    usize          length_, index_ {};
    Option<String> key_;
    bool           ended_ {};

public:
    using error_type = Error;
    JsMapAccess(JsValue value, JsValue keys, DataPath path)
        : value_(rstd::move(value)),
          keys_(rstd::move(keys)),
          path_(rstd::move(path)),
          length_(*keys_.array_length()) {}
    template<typename T>
    auto next_key() -> Result<Option<T>, Error> {
        if (ended_ || key_.is_some())
            return Err(Error::invariant(path_.clone(), "Invalid map key state"_str));
        if (index_ == length_) return Ok(None<T>());
        auto value   = keys_.at(index_++);
        key_         = value.as_string();
        auto child   = JsDeserializer(rstd::move(value), path_.clone());
        auto decoded = rstd::serde::deserialize<T>(child);
        if (decoded.is_err()) return Err(rstd::move(decoded).unwrap_err_unchecked());
        return Ok(Some(rstd::move(decoded).unwrap_unchecked()));
    }
    template<typename T>
    auto next_value() -> Result<T, Error> {
        if (ended_ || key_.is_none())
            return Err(Error::invariant(path_.clone(), "Invalid map value state"_str));
        auto path  = path_.with_field(key_->as_str());
        auto value = value_.try_property(key_->as_str());
        if (value.is_err())
            return Err(
                Error::invalid_value(rstd::move(path), "JavaScript property read failed"_str));
        key_       = None();
        auto child = JsDeserializer(rstd::move(value).unwrap_unchecked(), rstd::move(path));
        return rstd::serde::deserialize<T>(child);
    }
    auto ignore_value() -> Result<empty, Error> {
        if (ended_ || key_.is_none())
            return Err(Error::invariant(path_.clone(), "Invalid map value state"_str));
        key_ = None();
        return Ok(empty {});
    }
    auto end() -> Result<empty, Error> {
        if (ended_ || key_.is_some() || index_ != length_)
            return Err(Error::invariant(path_.clone(), "Invalid map end state"_str));
        ended_ = true;
        return Ok(empty {});
    }
};
class JsEnumAccess {
    String   variant_;
    DataPath path_;
    bool     consumed_ {};

public:
    using error_type = Error;
    JsEnumAccess(String variant, DataPath path)
        : variant_(rstd::move(variant)), path_(rstd::move(path)) {}
    auto variant() const -> ref<str> { return variant_.as_str(); }
    auto unit() -> Result<empty, Error> {
        if (consumed_) return Err(Error::invariant(path_.clone(), "Enum already consumed"_str));
        consumed_ = true;
        return Ok(empty {});
    }
    template<typename T>
    auto value() -> Result<T, Error> {
        return Err(Error::unsupported(path_.clone(), "Payload enums are unsupported"_str));
    }
};
inline auto JsDeserializer::begin_sequence() -> Result<JsSequenceAccess, Error> {
    auto length = value_.try_length();
    if (length.is_err()) return Err(invalid_value("Expected an accessible JavaScript array"_str));
    return Ok(JsSequenceAccess(value_, path_.clone(), usize(length->as_number()->to_primitive())));
}
inline auto JsDeserializer::begin_map() -> Result<JsMapAccess, Error> {
    auto keys = value_.try_keys();
    if (keys.is_err()) return Err(invalid_value("Expected an accessible JavaScript object"_str));
    return Ok(JsMapAccess(value_, rstd::move(keys).unwrap_unchecked(), path_.clone()));
}
inline auto JsDeserializer::begin_enum() -> Result<JsEnumAccess, Error> {
    auto name = value_.as_string();
    if (name.is_none()) return Err(invalid_value("Expected an enum string"_str));
    return Ok(JsEnumAccess(rstd::move(name).unwrap_unchecked(), path_.clone()));
}
static_assert(rstd::serde::Serializer<JsSerializer>);
static_assert(rstd::serde::Deserializer<JsDeserializer>);
template<typename T>
auto to_value(const T& value) -> Result<JsValue, Error> {
    auto serializer = JsSerializer {};
    return rstd::serde::serialize(serializer, value);
}
template<typename T>
auto from_value(JsValue value) -> Result<T, Error> {
    auto deserializer = JsDeserializer(rstd::move(value));
    return rstd::serde::deserialize<T>(deserializer);
}
inline auto js_error(Error error) -> JsError {
    auto text = rstd::format("{}", error);
    return JsError(JsValue::error(text.as_str()));
}
} // namespace wasmto::serde

export namespace wasmto::serde
{
inline auto error_status(JsError error) -> rstd::uint64_t {
    return (rstd::uint64_t(error.into_value().into_raw().to_primitive()) + 1) << 32;
}
template<typename T>
auto encode_status(T value) -> rstd::uint64_t {
    if constexpr (BindingReturn<T>::fallible) {
        if (value.is_err()) return error_status(rstd::move(value).unwrap_err_unchecked());
        return encode_status(rstd::move(value).unwrap_unchecked());
    } else {
        auto encoded = to_value(value);
        if (encoded.is_err())
            return error_status(js_error(rstd::move(encoded).unwrap_err_unchecked()));
        return rstd::move(encoded).unwrap_unchecked().into_raw().to_primitive();
    }
}
template<typename... Args>
struct ExportCall {
    template<size_t I, typename Function, typename... Values>
    static auto decode(Function& function, JsValue* owners, Values&... values) -> rstd::uint64_t {
        if constexpr (I == sizeof...(Args))
            return encode_status(function(rstd::move(values)...));
        else {
            using T    = rstd::mtp::tuple_element<I, rstd::tuple<Args...>>;
            auto value = from_value<T>(rstd::move(owners[I]));
            if (value.is_err())
                return error_status(js_error(rstd::move(value).unwrap_err_unchecked()));
            return decode<I + 1>(function, owners, values..., *value);
        }
    }
    template<typename Function, typename... Raw>
    static auto call(Function function, Raw... raw) -> rstd::uint64_t {
        static_assert(sizeof...(Raw) == sizeof...(Args));
        JsValue owners[] = { JsValue::from_raw(u32(raw))..., JsValue::undefined() };
        return decode<0>(function, owners);
    }
};
template<typename Return>
struct ImportCall {
    static_assert(BindingReturn<Return>::fallible, "serde imports require Result<T, JsError>");
    template<size_t I, typename Function, typename... Values>
    static auto invoke(Function function, JsValue* owners, Values&... values) -> Return {
        if constexpr (I == sizeof...(Values)) {
            auto raw = [&]<size_t... Indices>(rstd::mtp::index_sequence<Indices...>) {
                return function(owners[Indices].raw().to_primitive()...);
            };
            auto result = unpack_result(raw(rstd::mtp::make_index_sequence<sizeof...(Values)> {}));
            if (result.is_err()) return Err(rstd::move(result).unwrap_err_unchecked());
            auto value = from_value<typename BindingReturn<Return>::type>(
                rstd::move(result).unwrap_unchecked());
            if (value.is_err()) return Err(js_error(rstd::move(value).unwrap_err_unchecked()));
            return Ok(rstd::move(value).unwrap_unchecked());
        } else {
            auto refs  = rstd::tuple<Values&...>(values...);
            auto value = to_value(rstd::get<I>(refs));
            if (value.is_err()) return Err(js_error(rstd::move(value).unwrap_err_unchecked()));
            owners[I] = rstd::move(value).unwrap_unchecked();
            return invoke<I + 1>(function, owners, values...);
        }
    }
    template<typename Function, typename... Values>
    static auto call(Function function, Values&... values) -> Return {
        JsValue owners[sizeof...(Values) + 1];
        return invoke<0>(function, owners, values...);
    }
};
} // namespace wasmto::serde
