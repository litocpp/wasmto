export module wasmto.core:object;
export import :binding;
import rstd;
using namespace rstd::prelude;
using namespace rstd::literals;

export namespace wasmto
{
template<typename T>
class Owned {
    Box<T> value_;

public:
    explicit Owned(Box<T> value): value_(rstd::move(value)) {}
    Owned(Owned&&)                    = default;
    auto operator=(Owned&&) -> Owned& = default;
    Owned(const Owned&)               = delete;
    template<typename... Args>
    static auto make(Args&&... args) -> Owned {
        return Owned(Box<T>::make(rstd::forward<Args>(args)...));
    }
    auto get() -> T& { return *value_.get(); }
    auto into_box() && -> Box<T> { return rstd::move(value_); }
};
} // namespace wasmto
namespace wasmto::objects
{
struct Entry {
    void*       pointer {};
    const void* type {};
    unsigned    generation = 1;
    bool        busy       = false;
};
// The Wasm instance owns the table storage; live objects require explicit release.
[[clang::no_destroy]]
inline Vec<Entry> entries;
template<typename T>
inline const char type_identity {};
inline auto       error(ref<str> message) -> JsError {
    return JsError(JsValue::error(message));
}
export auto live_count() -> usize {
    usize count {};
    for (auto& entry : entries)
        if (entry.pointer) ++count;
    return count;
}
template<typename T>
auto lookup(u32 id) -> Result<Entry*, JsError> {
    auto raw   = id.to_primitive();
    auto index = (raw & 65535u);
    if (! index || usize(index) > entries.len()) return Err(error("Invalid object handle"_str));
    auto& entry = entries[usize(index - 1)];
    if (! entry.pointer || entry.generation != (raw >> 16))
        return Err(error("Object is moved or released"_str));
    if (entry.type != &type_identity<T>) return Err(error("Object type mismatch"_str));
    if (entry.busy) return Err(error("Object is busy"_str));
    return Ok(&entry);
}
inline void invalidate(Entry& entry) {
    entry.busy    = false;
    entry.pointer = nullptr;
    entry.type    = nullptr;
    ++entry.generation;
}
} // namespace wasmto::objects
namespace wasmto::objects
{
template<typename T>
auto insert(Owned<T> value) -> Result<JsValue, JsError> {
    usize index {};
    while (index < entries.len() && (entries[index].pointer || entries[index].generation > 65535))
        ++index;
    if (index == entries.len()) {
        if (index == usize(65535)) return Err(error("Object handle limit exceeded"_str));
        entries.push(Entry {});
    }
    auto& entry   = entries[index];
    entry.pointer = rstd::move(rstd::move(value).into_box()).into_raw().as_raw_ptr();
    entry.type    = &type_identity<T>;
    auto id       = u32((entry.generation << 16) | (index.to_primitive() + 1));
    return encode_js_value(id);
}
template<typename T>
auto take(u32 id) -> Owned<T> {
    auto& entry   = entries[usize((id.to_primitive() & 65535u) - 1)];
    auto  pointer = static_cast<T*>(entry.pointer);
    invalidate(entry);
    return Owned<T>(Box<T>::from_raw(mut_ptr<T>::from_raw_parts(pointer)));
}
export struct DirectValueDescription : abi::DirectDescription {
    template<typename T>
    constexpr void type() {
        static_assert(! __is_reference(T), "object reference types are unsupported");
        static_assert(abi::Bound<T>, "object values require an explicit ABI description");
        static_assert(abi::Codec<T>::kind != abi::Kind::Promise,
                      "async object bindings are unsupported");
        static_assert(
            abi::Codec<T>::kind == abi::Kind::Void || abi::Codec<T>::kind == abi::Kind::Bool ||
                abi::Codec<T>::kind == abi::Kind::I32 || abi::Codec<T>::kind == abi::Kind::U32 ||
                abi::Codec<T>::kind == abi::Kind::F32 || abi::Codec<T>::kind == abi::Kind::F64 ||
                abi::Codec<T>::kind == abi::Kind::String ||
                abi::Codec<T>::kind == abi::Kind::JsValue,
            "unsupported object value conversion");
        abi::DirectDescription::type<T>();
    }
};
export struct DirectValues {
    template<bool>
    using Description = DirectValueDescription;
    template<typename T>
    static auto decode(JsValue value) -> Result<T, JsError> {
        return decode_js_value<T>(rstd::move(value));
    }
    template<typename T>
    static auto encode(T value) -> Result<JsValue, JsError> {
        return encode_js_value(value);
    }
};
export template<typename T, bool, typename>
struct Prepared;
export template<typename T>
class Receiver {
    T* pointer_ {};
    template<typename, bool, typename>
    friend struct Prepared;
    explicit Receiver(u32 id)
        : pointer_(static_cast<T*>(entries[usize((id.to_primitive() & 65535u) - 1)].pointer)) {}

public:
    Receiver(Receiver&&)      = default;
    Receiver(const Receiver&) = delete;
    auto get() -> T& { return *pointer_; }
};
template<typename T>
struct ObjectInfo {
    static constexpr bool object = false;
};
template<typename T>
struct ObjectInfo<Owned<T>> {
    static constexpr bool object = true, owned = true;
    using Type = T;
};
template<typename T>
struct ObjectInfo<Receiver<T>> {
    static constexpr bool object = true, owned = false;
    using Type = T;
};
export template<typename Policy, typename... Args>
struct PolicyCall;
export template<typename T, bool = ObjectInfo<T>::object, typename Policy = DirectValues>
struct Prepared {
    T           value;
    static auto read(JsValue value) -> Result<Prepared, JsError> {
        auto decoded = Policy::template decode<T>(rstd::move(value));
        if (decoded.is_err()) return Err(rstd::move(decoded).unwrap_err_unchecked());
        return Ok(Prepared { rstd::move(decoded).unwrap_unchecked() });
    }
    auto commit() -> T { return rstd::move(value); }
};
export template<typename T, typename Policy>
struct Prepared<T, true, Policy> {
private:
    u32 value;
    explicit Prepared(u32 id): value(id) {}
    template<typename, typename...>
    friend struct PolicyCall;

public:
    static auto read(JsValue value) -> Result<Prepared, JsError> {
        auto id = decode_js_value<u32>(rstd::move(value));
        if (id.is_err()) return Err(rstd::move(id).unwrap_err_unchecked());
        auto entry = lookup<typename ObjectInfo<T>::Type>(*id);
        if (entry.is_err()) return Err(rstd::move(entry).unwrap_err_unchecked());
        return Ok(Prepared { *id });
    }
    auto id() const -> u32 { return value; }

private:
    auto commit() -> T {
        if constexpr (ObjectInfo<T>::owned)
            return take<typename ObjectInfo<T>::Type>(value);
        else
            return T(value);
    }
};
inline auto error_status(JsError value) -> rstd::uint64_t {
    return (rstd::uint64_t(value.into_value().into_raw().to_primitive()) + 1) << 32;
}
template<typename Policy, typename T>
auto encode(T value) -> rstd::uint64_t {
    if constexpr (abi::ResultInfo<T>::fallible) {
        if (value.is_err()) return error_status(rstd::move(value).unwrap_err_unchecked());
        return encode<Policy>(rstd::move(value).unwrap_unchecked());
    } else {
        auto encoded = [&] {
            if constexpr (ObjectInfo<T>::object) {
                static_assert(ObjectInfo<T>::owned, "borrowed object returns are unsupported");
                return insert(rstd::move(value));
            } else
                return Policy::template encode<T>(rstd::move(value));
        }();
        if (encoded.is_err()) return error_status(rstd::move(encoded).unwrap_err_unchecked());
        return rstd::move(encoded).unwrap_unchecked().into_raw().to_primitive();
    }
}
template<size_t N>
struct Reservations {
    u32 ids[N + 1] {};
    ~Reservations() {
        for (auto id : ids)
            if (id != u32 {}) {
                auto& entry = entries[usize((id.to_primitive() & 65535u) - 1)];
                // A consumed slot may already have been reused by a reentrant call.
                if (entry.generation == (id.to_primitive() >> 16)) entry.busy = false;
            }
    }
};
inline constexpr rstd::uint64_t committed = rstd::uint64_t(1) << 63;
export template<typename Policy, typename... Args>
struct PolicyCall {
    static_assert(((! __is_reference(Args)) && ...),
                  "object bindings require owning value parameters");

private:
    template<size_t I, typename Function, typename... Values>
    static auto prepare(Function& function, JsValue* owners, u32* ids, Values&... values)
        -> rstd::uint64_t {
        if constexpr (I == sizeof...(Args)) {
            using R = decltype(function(values.commit()...));
            static_assert(! __is_reference(R), "object reference types are unsupported");
            if constexpr (__is_void(R)) {
                function(values.commit()...);
                return committed;
            } else
                return committed | encode<Policy>(function(values.commit()...));
        } else {
            using T = __type_pack_element<I, Args...>;
            if constexpr (ObjectInfo<T>::object) {
                auto value = Prepared<T, true, Policy>(ids[I]);
                return prepare<I + 1>(function, owners, ids, values..., value);
            } else {
                auto value = Prepared<T, false, Policy>::read(rstd::move(owners[I]));
                if (value.is_err()) return error_status(rstd::move(value).unwrap_err_unchecked());
                return prepare<I + 1>(function, owners, ids, values..., *value);
            }
        }
    }
    template<size_t I, typename Function>
    static auto reserve(Function& function, JsValue* owners, u32* ids) -> rstd::uint64_t {
        if constexpr (I == sizeof...(Args))
            return prepare<0>(function, owners, ids);
        else {
            using T = __type_pack_element<I, Args...>;
            if constexpr (ObjectInfo<T>::object) {
                auto id = decode_js_value<u32>(rstd::move(owners[I]));
                if (id.is_err()) return error_status(rstd::move(id).unwrap_err_unchecked());
                for (size_t j = 0; j < I; ++j)
                    if (ids[j] == *id) return error_status(error("Duplicate object argument"_str));
                auto entry = lookup<typename ObjectInfo<T>::Type>(*id);
                if (entry.is_err()) return error_status(rstd::move(entry).unwrap_err_unchecked());
                (*entry)->busy = true;
                ids[I]         = *id;
            }
            return reserve<I + 1>(function, owners, ids);
        }
    }

public:
    template<typename Function, typename... Raw>
    static auto call(Function function, Raw... raw) -> rstd::uint64_t {
        static_assert(sizeof...(Raw) == sizeof...(Args));
        JsValue owners[] = { JsValue::from_raw(u32(raw))..., JsValue::undefined() };
        Reservations<sizeof...(Args)> reservations;
        return reserve<0>(function, owners, reservations.ids);
    }
};
export template<typename... Args>
using Call = PolicyCall<DirectValues, Args...>;
export template<typename T>
auto release(rstd::uint32_t raw) -> rstd::uint64_t {
    return Call<Owned<T>>::call(
        [](Owned<T>) {
        },
        raw);
}
export template<typename Policy, bool Input>
struct Description : Policy::template Description<Input> {
    template<typename T>
    constexpr void type() {
        static_assert(! __is_reference(T), "object reference types are unsupported");
        if constexpr (ObjectInfo<T>::object) {
            this->byte(ObjectInfo<T>::owned ? protocol::TypeKind::OwnedObject
                                            : protocol::TypeKind::BorrowedObject);
            this->text(wasmto_object_name(static_cast<typename ObjectInfo<T>::Type*>(nullptr)));
        } else
            Policy::template Description<Input>::template type<T>();
    }
};
export template<typename Policy,
                protocol::Text Identity,
                protocol::Text Domain,
                typename R,
                typename... Args>
consteval auto description() {
    Description<Policy, false> bytes;
    bytes.text(Identity);
    bytes.text(Domain);
    bytes.word(sizeof...(Args));
    bytes.template type<typename abi::ResultInfo<R>::type>();
    Description<Policy, true> arguments;
    (arguments.template type<Args>(), ...);
    for (size_t i = 0; i < arguments.length; ++i) bytes.byte(arguments.bytes[i]);
    protocol::Assembly out;
    out.section(protocol::TYPE_SECTION_NAME);
    out.dword(protocol::TYPE_MAGIC);
    out.dword(bytes.length);
    out.payload(bytes);
    return out;
}
} // namespace wasmto::objects
