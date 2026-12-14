export module wasmto.serde.json;
export import wasmto.serde;
import rstd.json;
import rstd;
using namespace rstd::prelude;
using namespace rstd::literals;

export namespace wasmto::serde
{
template<typename T>
struct Batch {
    T      value;
    Limits limits {};
    usize  max_bytes { 32 * 1024 * 1024 };
};
struct BatchState {
    Limits limits;
    size_t depth {}, nodes {};
};
struct BatchPath {
    const BatchPath* parent {};
    ref<str>         field;
    usize            index {};
    bool             sequence {};
};
inline auto batch_path(const BatchPath* path) -> DataPath {
    if (! path) return {};
    auto parent = batch_path(path->parent);
    return path->sequence ? parent.with_index(path->index) : parent.with_field(path->field);
}
template<typename T>
struct JsonProjection {
    const T&         value;
    BatchState&      state;
    const BatchPath* path {};
};
template<typename S>
class JsonSerializer;
template<typename S>
class JsonSequence {
    S                sink_;
    BatchState&      state_;
    const BatchPath* path_;
    usize            index_ {};

public:
    using error_type = Error;
    JsonSequence(S sink, BatchState& state, const BatchPath* path)
        : sink_(rstd::move(sink)), state_(state), path_(path) {}
    template<typename T>
    auto element(const T& value) -> Result<empty, Error> {
        const auto path = BatchPath { path_, {}, index_++, true };
        return sink_.element(JsonProjection<T> { value, state_, &path });
    }
    auto end() { return sink_.end(); }
};
template<typename S>
class JsonMap {
    S                sink_;
    BatchState&      state_;
    const BatchPath* path_;
    String           owned_key_;
    byte             key_buffer_[64] {};
    usize            key_length_ {};
    bool             pending_ {};

public:
    using error_type = Error;
    JsonMap(S sink, BatchState& state, const BatchPath* path)
        : sink_(rstd::move(sink)), state_(state), path_(path) {}
    template<typename T>
    auto key(const T& value) -> Result<empty, Error> {
        if (state_.nodes >= state_.limits.max_nodes)
            return Err(
                Error::invalid_value(batch_path(path_), "Conversion node limit exceeded"_str));
        ++state_.nodes;
        ref<str> text;
        if constexpr (__is_same(T, String))
            text = value.as_str();
        else if constexpr (__is_same(T, ref<str>))
            text = value;
        else
            return Err(Error::unsupported(batch_path(path_),
                                          "JavaScript record keys must be strings"_str));
        key_length_ = text.len();
        if (key_length_ <= usize(sizeof(key_buffer_))) {
            for (usize i {}; i < key_length_; ++i)
                key_buffer_[i.to_primitive()] =
                    static_cast<byte>(text.as_bytes()[i].to_primitive());
        } else
            owned_key_ = String::make(text);
        pending_ = true;
        return sink_.key(value);
    }
    template<typename T>
    auto value(const T& value) -> Result<empty, Error> {
        if (! pending_) return Err(Error::invariant(batch_path(path_), "Missing map key"_str));
        auto       key    = key_length_ <= usize(sizeof(key_buffer_))
                                ? ref<str>::from_raw_parts_unchecked(key_buffer_, key_length_)
                                : owned_key_.as_str();
        const auto path   = BatchPath { path_, key };
        auto       result = sink_.value(JsonProjection<T> { value, state_, &path });
        pending_          = false;
        return result;
    }
    auto end() { return sink_.end(); }
};
template<typename S>
class JsonSerializer {
    S&               sink_;
    BatchState&      state_;
    const BatchPath* path_;
    bool             null_output_ {};

public:
    using value_type    = empty;
    using error_type    = Error;
    using result_type   = Result<empty, Error>;
    using sequence_type = JsonSequence<typename S::sequence_type>;
    using map_type      = JsonMap<typename S::map_type>;
    JsonSerializer(S& sink, BatchState& state, const BatchPath* path)
        : sink_(sink), state_(state), path_(path) {}
    auto invalid_value(ref<str> message) const -> Error {
        return Error::invalid_value(batch_path(path_), message);
    }
    auto unsupported(ref<str> message) const -> Error {
        return Error::unsupported(batch_path(path_), message);
    }
    auto serialize_none() {
        null_output_ = true;
        return sink_.serialize_none();
    }
    auto serialize_unit() {
        null_output_ = true;
        return sink_.serialize_unit();
    }
    auto serialize_bool(bool value) { return sink_.serialize_bool(value); }
    auto serialize_i64(i64 value) -> result_type {
        if (value < i64(-9007199254740991LL) || value > i64(9007199254740991LL))
            return Err(invalid_value("Number is outside the JavaScript range"_str));
        return sink_.serialize_i64(value);
    }
    auto serialize_u64(u64 value) -> result_type {
        if (value > u64(9007199254740991ULL))
            return Err(invalid_value("Number is outside the JavaScript range"_str));
        return sink_.serialize_u64(value);
    }
    auto serialize_f64(f64 value) -> result_type {
        if (! value.is_finite()) return Err(invalid_value("Expected a finite number"_str));
        return sink_.serialize_f64(value);
    }
    auto serialize_string(ref<str> value) { return sink_.serialize_string(value); }
    auto serialize_unit_variant(ref<str> value) { return serialize_string(value); }
    template<typename T>
    auto serialize_some(const T& value) -> result_type {
        static_assert(! nullable<T>, "Nested nullable values require a tagged representation");
        auto result = rstd::serde::serialize(*this, value);
        if (result.is_ok() && null_output_)
            return Err(unsupported("Nested nullable values require a tagged representation"_str));
        return result;
    }
    template<typename T>
    auto serialize_newtype(ref<str>, const T& value) -> result_type {
        return rstd::serde::serialize(*this, value);
    }
    template<typename T>
    auto serialize_newtype_variant(ref<str> name, const T& value) -> result_type {
        auto started = sink_.begin_map(usize(2));
        if (started.is_err()) return Err(rstd::move(started).unwrap_err_unchecked());
        auto map = rstd::move(started).unwrap_unchecked();
        auto tag = rstd::serde::field(map, "tag"_str, name);
        if (tag.is_err()) return tag;
        const auto path = BatchPath { path_, "value"_str };
        auto       payload =
            rstd::serde::field(map, "value"_str, JsonProjection<T> { value, state_, &path });
        if (payload.is_err()) return payload;
        return map.end();
    }
    auto begin_sequence(usize size) -> Result<sequence_type, Error> {
        auto result = sink_.begin_sequence(size);
        if (result.is_err()) return Err(rstd::move(result).unwrap_err_unchecked());
        return Ok(sequence_type(rstd::move(result).unwrap_unchecked(), state_, path_));
    }
    auto begin_map(usize size) -> Result<map_type, Error> {
        auto result = sink_.begin_map(size);
        if (result.is_err()) return Err(rstd::move(result).unwrap_err_unchecked());
        return Ok(map_type(rstd::move(result).unwrap_unchecked(), state_, path_));
    }
    auto serialize_bytes(slice<u8> values) -> result_type {
        auto result = begin_sequence(values.len());
        if (result.is_err()) return Err(rstd::move(result).unwrap_err_unchecked());
        for (auto value : values) {
            auto entry = result->element(value);
            if (entry.is_err()) return entry;
        }
        return result->end();
    }
    template<typename T>
    auto serialize_extension(ref<str>, const T&) -> result_type {
        return Err(unsupported("Unsupported JavaScript extension"_str));
    }
};
} // namespace wasmto::serde
export namespace rstd
{
template<typename T>
struct Impl<serde::Serialize, wasmto::serde::JsonProjection<T>> {
    template<typename S>
    static auto serialize(S& sink, const wasmto::serde::JsonProjection<T>& input) ->
        typename S::result_type {
        auto& state = input.state;
        if (state.depth >= state.limits.max_depth ||
            state.depth >= wasmto::serde::Limits::depth_capacity ||
            state.nodes >= state.limits.max_nodes)
            return Err(serde::Error::invalid_value(wasmto::serde::batch_path(input.path),
                                                   "Conversion limit exceeded"_str));
        ++state.depth;
        ++state.nodes;
        auto adapted = wasmto::serde::JsonSerializer<S>(sink, state, input.path);
        auto result  = serde::serialize(adapted, input.value);
        --state.depth;
        return result;
    }
};
} // namespace rstd
export namespace wasmto::serde
{
template<typename T>
auto to_value_batched(const T& value, Limits limits = {}, usize max_bytes = usize(32 * 1024 * 1024))
    -> Result<JsValue, Error> {
    struct Buffer {
        String text;
        usize  max;
        bool   exhausted {};
    } output { {}, max_bytes };
    rstd::fmt::Formatter formatter(
        &output, [](void* pointer, const rstd::uint8_t* bytes, rstd::size_t length) -> bool {
            auto& buffer = *static_cast<Buffer*>(pointer);
            if (usize(length) > buffer.max - buffer.text.len()) {
                buffer.exhausted = true;
                return false;
            }
            buffer.text.push_str(ref<str>::from_raw_parts_unchecked(
                reinterpret_cast<const byte*>(bytes), usize(length)));
            return true;
        });
    BatchState state { limits };
    auto       encoded = rstd::json::encode_into(formatter, JsonProjection<T> { value, state, {} });
    if (output.exhausted)
        return Err(Error::invalid_value({}, "Conversion byte limit exceeded"_str));
    if (encoded.is_err()) return Err(rstd::move(encoded).unwrap_err_unchecked());
    auto parsed = JsValue::parse_json(output.text.as_str());
    if (parsed.is_err()) return Err(Error::invalid_value({}, "JavaScript JSON parse failed"_str));
    return Ok(rstd::move(parsed).unwrap_unchecked());
}
} // namespace wasmto::serde
export namespace rstd
{
template<typename T>
struct Impl<serde::Describe, wasmto::serde::Batch<T>> : Impl<serde::Describe, T> {};
template<typename T>
struct Impl<serde::Serialize, wasmto::serde::Batch<T>> {
    template<typename S>
    static auto serialize(S& sink, const wasmto::serde::Batch<T>& value) ->
        typename S::result_type {
        if constexpr (__is_same(S, wasmto::serde::JsSerializer))
            return wasmto::serde::to_value_batched(value.value, value.limits, value.max_bytes);
        else
            return serde::serialize(sink, value.value);
    }
};
} // namespace rstd
