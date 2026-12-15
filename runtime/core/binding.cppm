export module wasmto.core:binding;
export import :value;
export import wasmto.protocol;
import rstd;
using namespace rstd::prelude;

export namespace wasmto
{
struct Abi final {};
namespace abi
{
using Kind = protocol::AbiType;
template<typename... T>
struct Types {};
template<typename... Lists>
struct Join;
template<>
struct Join<> {
    using type = Types<>;
};
template<typename... T>
struct Join<Types<T...>> {
    using type = Types<T...>;
};
template<typename... A, typename... B, typename... Rest>
struct Join<Types<A...>, Types<B...>, Rest...> : Join<Types<A..., B...>, Rest...> {};
template<bool B, typename T, typename U>
struct Select {
    using type = T;
};
template<typename T, typename U>
struct Select<false, T, U> {
    using type = U;
};
template<typename T>
using Clean = __remove_cvref(T);
template<typename T>
using Codec = rstd::Impl<Abi, Clean<T>>;
template<typename T>
concept Bound = requires {
    typename Codec<T>::Parameters;
    typename Codec<T>::Return;
};
template<typename T, typename Raw, Kind K>
struct Scalar {
    using Parameters              = Types<Raw>;
    using Return                  = Raw;
    static constexpr auto   kind  = K;
    static constexpr size_t count = 1;
    static auto             lift(Raw value) -> T { return T(value); }
    template<size_t I>
    static auto lower(const T& value) -> Raw {
        static_assert(I == 0);
        if constexpr (requires { value.to_primitive(); })
            return value.to_primitive();
        else
            return value;
    }
    static auto encode(T value) -> Raw { return lower<0>(value); }
    static auto decode(Raw value) -> T { return lift(value); }
};
struct Unit {
    using Parameters              = Types<>;
    using Return                  = void;
    static constexpr auto   kind  = Kind::Void;
    static constexpr size_t count = 0;
};
template<typename T, Kind K>
struct Handle {
    using Parameters              = Types<rstd::uint32_t>;
    using Return                  = rstd::uint32_t;
    static constexpr auto   kind  = K;
    static constexpr size_t count = 1;
    static auto             lift(Return value) -> T { return T::from_raw(u32(value)); }
    template<size_t I>
    static auto lower(const T& value) -> Return {
        static_assert(I == 0);
        return value.raw().to_primitive();
    }
    static auto encode(T value) -> Return {
        if constexpr (__is_same(T, JsValue))
            return value.into_raw().to_primitive();
        else
            return value.into_value().into_raw().to_primitive();
    }
    static auto decode(Return value) -> T { return lift(value); }
};
template<typename T, Kind K>
struct Buffer {
    using Parameters              = Types<rstd::uint32_t, rstd::uint32_t>;
    using Return                  = rstd::uint64_t;
    static constexpr auto   kind  = K;
    static constexpr size_t count = 2;
    static auto             view(const T& value) {
        if constexpr (__is_same(T, String))
            return value.as_str();
        else if constexpr (__is_same(T, Vec<byte>))
            return value.as_slice();
        else
            return value;
    }
    template<size_t I>
    static auto lower(const T& value) -> rstd::uint32_t {
        auto span = view(value);
        if constexpr (I == 1)
            return span.len().to_primitive();
        else {
            static_assert(I == 0);
            if constexpr (K == Kind::String)
                return static_cast<rstd::uint32_t>(
                    reinterpret_cast<rstd::uintptr_t>(span.as_bytes().as_raw_ptr()));
            else
                return static_cast<rstd::uint32_t>(
                    reinterpret_cast<rstd::uintptr_t>(span.as_raw_ptr()));
        }
    }
    static auto lift(rstd::uint32_t pointer, rstd::uint32_t length) -> T {
        if constexpr (K == Kind::String) {
            auto value = require_utf8(u32(pointer), u32(length));
            if constexpr (__is_same(T, String))
                return String::make(value);
            else
                return value;
        } else {
            auto value = slice<byte>::from_raw_parts(
                reinterpret_cast<const byte*>(static_cast<rstd::uintptr_t>(pointer)),
                usize(length));
            if constexpr (__is_same(T, Vec<byte>))
                return Vec<byte>::from(value);
            else
                return value;
        }
    }
    static auto encode(const T& value) -> Return {
        if constexpr (K == Kind::String)
            return pack_utf8(view(value));
        else
            return pack_bytes(view(value));
    }
    static auto decode(Return value) -> T {
        static_assert(__is_same(T, String) || __is_same(T, Vec<byte>),
                      "borrowed return values cannot own imported data");
        if constexpr (K == Kind::String)
            return take_utf8(value);
        else
            return take_bytes(value);
    }
};
template<typename T>
struct ResultInfo {
    using type                     = T;
    static constexpr bool fallible = false;
};
template<typename T>
struct ResultInfo<Result<T, JsError>> {
    using type                     = T;
    static constexpr bool fallible = true;
};
template<typename T>
struct OptionalInfo {
    using type                     = T;
    static constexpr bool optional = false;
};
template<typename T>
struct OptionalInfo<Option<T>> {
    using type                     = T;
    static constexpr bool optional = true;
};
} // namespace abi
} // namespace wasmto

export namespace rstd
{
template<>
struct Impl<wasmto::Abi, void> : wasmto::abi::Unit {};
template<>
struct Impl<wasmto::Abi, empty> : wasmto::abi::Unit {};
template<>
struct Impl<wasmto::Abi, bool> : wasmto::abi::Scalar<bool, bool, wasmto::abi::Kind::Bool> {};
template<>
struct Impl<wasmto::Abi, int> : wasmto::abi::Scalar<int, int, wasmto::abi::Kind::I32> {};
template<>
struct Impl<wasmto::Abi, unsigned int>
    : wasmto::abi::Scalar<unsigned int, unsigned int, wasmto::abi::Kind::U32> {};
template<>
struct Impl<wasmto::Abi, float> : wasmto::abi::Scalar<float, float, wasmto::abi::Kind::F32> {};
template<>
struct Impl<wasmto::Abi, double> : wasmto::abi::Scalar<double, double, wasmto::abi::Kind::F64> {};
template<>
struct Impl<wasmto::Abi, i32> : wasmto::abi::Scalar<i32, int, wasmto::abi::Kind::I32> {};
template<>
struct Impl<wasmto::Abi, u32> : wasmto::abi::Scalar<u32, unsigned int, wasmto::abi::Kind::U32> {};
template<>
struct Impl<wasmto::Abi, f32> : wasmto::abi::Scalar<f32, float, wasmto::abi::Kind::F32> {};
template<>
struct Impl<wasmto::Abi, f64> : wasmto::abi::Scalar<f64, double, wasmto::abi::Kind::F64> {};
template<>
struct Impl<wasmto::Abi, String> : wasmto::abi::Buffer<String, wasmto::abi::Kind::String> {};
template<>
struct Impl<wasmto::Abi, ref<str>> : wasmto::abi::Buffer<ref<str>, wasmto::abi::Kind::String> {};
template<>
struct Impl<wasmto::Abi, Vec<byte>> : wasmto::abi::Buffer<Vec<byte>, wasmto::abi::Kind::Bytes> {};
template<>
struct Impl<wasmto::Abi, slice<byte>> : wasmto::abi::Buffer<slice<byte>, wasmto::abi::Kind::Bytes> {
};
template<>
struct Impl<wasmto::Abi, wasmto::BorrowedBytes>
    : wasmto::abi::Buffer<wasmto::BorrowedBytes, wasmto::abi::Kind::BorrowedBytes> {};
template<>
struct Impl<wasmto::Abi, slice<f32>>
    : wasmto::abi::Buffer<slice<f32>, wasmto::abi::Kind::F32Slice> {};
template<>
struct Impl<wasmto::Abi, slice<u32>>
    : wasmto::abi::Buffer<slice<u32>, wasmto::abi::Kind::U32Slice> {};
template<>
struct Impl<wasmto::Abi, mut_ref<byte[]>>
    : wasmto::abi::Buffer<mut_ref<byte[]>, wasmto::abi::Kind::MutableBytes> {};
template<>
struct Impl<wasmto::Abi, wasmto::JsValue>
    : wasmto::abi::Handle<wasmto::JsValue, wasmto::abi::Kind::JsValue> {};
template<>
struct Impl<wasmto::Abi, wasmto::ArrayBuffer>
    : wasmto::abi::Handle<wasmto::ArrayBuffer, wasmto::abi::Kind::JsValue> {};
template<typename Tag>
struct Impl<wasmto::Abi, wasmto::Handle<Tag>>
    : wasmto::abi::Handle<wasmto::Handle<Tag>, wasmto::abi::Kind::JsValue> {};
template<typename T>
struct Impl<wasmto::Abi, wasmto::Promise<T>>
    : wasmto::abi::Handle<wasmto::Promise<T>, wasmto::abi::Kind::Promise> {
    using Value = T;
};
} // namespace rstd
export namespace wasmto::abi
{
template<bool Import, unsigned Flags, typename R, typename... Args>
struct Signature {
    static_assert(sizeof...(Args) <= 255, "wasmto supports at most 255 parameters");
    using Value                    = typename ResultInfo<R>::type;
    using Inner                    = typename OptionalInfo<Value>::type;
    static constexpr bool fallible = ResultInfo<R>::fallible;
    static constexpr bool optional = OptionalInfo<Value>::optional;
    static_assert(Bound<Inner> && (Bound<Args> && ...),
                  "wasmto type requires an explicit Impl<Abi,T>");
    using Output = Codec<Inner>;
    static constexpr Kind result =
        optional && Output::kind == Kind::String ? Kind::NullableString : Output::kind;
    static constexpr unsigned flags =
        Flags | (fallible ? protocol::Result : 0) | (optional ? protocol::Optional : 0);
    static constexpr bool borrowed(Kind k) {
        return k == Kind::BorrowedBytes || k == Kind::F32Slice || k == Kind::U32Slice ||
               k == Kind::MutableBytes;
    }
    static_assert(! __is_reference(R), "wasmto reference returns are unsupported");
    static_assert(! fallible || Import, "wasmto direct Result lowering requires an import");
    static_assert(! optional || Output::kind == Kind::JsValue ||
                      (Import && __is_same(Inner, String)),
                  "wasmto optional result requires JsValue or imported String");
    static_assert(! borrowed(result), "wasmto borrowed buffer results are unsupported");
    static_assert(((Codec<Args>::count != 0) && ...), "wasmto void parameters are unsupported");
    static_assert(((! borrowed(Codec<Args>::kind) ||
                    (Import && result != Kind::Promise && ! (Flags & protocol::Async))) &&
                   ...),
                  "borrowed buffers require synchronous imports");
    using Extra      = typename Select<fallible, Types<rstd::uint32_t>, Types<>>::type;
    using Parameters = typename Join<typename Codec<Args>::Parameters..., Extra>::type;
    using Return     = typename Select<fallible, rstd::uint32_t, typename Output::Return>::type;
    using Storage    = typename Select<__is_void(typename Output::Return),
                                       rstd::uint32_t,
                                       typename Output::Return>::type;
    static constexpr size_t count = (size_t {} + ... + Codec<Args>::count);
    template<size_t I>
    static consteval auto offset() -> size_t {
        constexpr size_t counts[] = { Codec<Args>::count..., 0 };
        size_t           value {};
        for (size_t i = 0; i < I; ++i) value += counts[i];
        return value;
    }
    template<size_t I, typename Raw, size_t... S>
    static auto argument(Raw& raw, rstd::mtp::index_sequence<S...>) {
        using T = __type_pack_element<I, Args...>;
        return Codec<T>::lift(rstd::get<offset<I>() + S>(raw)...);
    }
    template<typename Function, typename... Raw>
    static auto export_call(Function function, Raw... raw) -> Return {
        auto values = rstd::tuple<Raw...>(raw...);
        return [&]<size_t... I>(rstd::mtp::index_sequence<I...>) -> Return {
            auto arguments = rstd::tuple<Clean<Args>...>(
                argument<I>(values, rstd::mtp::make_index_sequence<Codec<Args>::count> {})...);
            if constexpr (result == Kind::Void) {
                function(static_cast<Args&&>(rstd::get<I>(arguments))...);
                return;
            } else {
                auto value = function(static_cast<Args&&>(rstd::get<I>(arguments))...);
                if constexpr (optional) {
                    if (value.is_none()) return 0;
                    return Output::encode(rstd::move(*value));
                } else
                    return Output::encode(rstd::move(value));
            }
        }(rstd::mtp::make_index_sequence<sizeof...(Args)> {});
    }
    template<size_t I, typename Function, typename Values, typename... Raw>
    static auto invoke(Function function, Values& values, Raw... raw) -> R {
        if constexpr (I < sizeof...(Args)) {
            using T = __type_pack_element<I, Args...>;
            return [&]<size_t... S>(rstd::mtp::index_sequence<S...>) -> R {
                return invoke<I + 1>(
                    function, values, raw..., Codec<T>::template lower<S>(rstd::get<I>(values))...);
            }(rstd::mtp::make_index_sequence<Codec<T>::count> {});
        } else if constexpr (fallible) {
            Storage storage {};
            auto    error = function(
                raw..., static_cast<rstd::uint32_t>(reinterpret_cast<rstd::uintptr_t>(&storage)));
            if (error) return Err(JsError(JsValue::from_raw(u32(error - 1))));
            if constexpr (result == Kind::Void)
                return Ok(empty {});
            else if constexpr (optional) {
                if (! storage) return Ok(Value {});
                return Ok(Some(Output::decode(storage)));
            } else
                return Ok(Output::decode(storage));
        } else if constexpr (result == Kind::Void) {
            function(raw...);
            if constexpr (! __is_void(R)) return empty {};
        } else {
            auto value = function(raw...);
            if constexpr (optional) {
                if (! value) return None<Inner>();
                return Some(Output::decode(value));
            } else
                return Output::decode(value);
        }
    }
    template<typename Function>
    static auto import_call(Function function, Args&... args) -> R {
        auto values = rstd::tuple<Args&...>(args...);
        return invoke<0>(function, values);
    }
};
struct DirectDescription : protocol::Bytes {
    template<typename T>
    constexpr void type() {
        using V = Clean<T>;
        if constexpr (OptionalInfo<V>::optional) {
            byte(protocol::TypeKind::UndefinedOptional);
            type<typename OptionalInfo<V>::type>();
        } else {
            static_assert(Bound<V>, "Promise values require an explicit wasmto ABI description");
            constexpr auto kind = Codec<V>::kind;
            using K             = protocol::TypeKind;
            if constexpr (kind == Kind::Void)
                byte(K::Void);
            else if constexpr (kind == Kind::Bool)
                byte(K::Boolean);
            else if constexpr (kind == Kind::I32) {
                byte(K::Signed);
                byte(32);
            } else if constexpr (kind == Kind::U32) {
                byte(K::Unsigned);
                byte(32);
            } else if constexpr (kind == Kind::F32 || kind == Kind::F64) {
                byte(K::Float);
                byte(kind == Kind::F32 ? 32 : 64);
            } else if constexpr (kind == Kind::String)
                byte(K::String);
            else if constexpr (kind == Kind::JsValue)
                byte(K::Unknown);
            else if constexpr (kind == Kind::Promise) {
                byte(K::Promise);
                type<typename Codec<V>::Value>();
            } else if constexpr (kind == Kind::F32Slice)
                byte(K::F32Array);
            else if constexpr (kind == Kind::U32Slice)
                byte(K::U32Array);
            else
                byte(K::Bytes);
        }
    }
};
template<protocol::Text Identity,
         protocol::Text Module,
         protocol::Text Namespace,
         protocol::Text Class,
         protocol::Text Name,
         protocol::Text Symbol,
         bool           Import,
         unsigned       Flags,
         typename R,
         typename... Args>
consteval auto binding_description() {
    using S = Signature<Import, Flags, R, Args...>;
    protocol::Bytes bytes;
    bytes.byte(Import ? 1 : 2);
    bytes.byte(S::flags);
    bytes.byte(0);
    bytes.word(sizeof...(Args));
    bytes.long_text(protocol::Text(protocol::BINDING_PRODUCER));
    bytes.long_text(Identity);
    bytes.long_text(Module);
    bytes.long_text(Namespace);
    bytes.long_text(Class);
    bytes.long_text(Name);
    bytes.long_text(Symbol);
    bytes.byte(static_cast<unsigned>(S::result));
    (bytes.byte(static_cast<unsigned>(Codec<Args>::kind)), ...);
    protocol::Assembly output;
    output.section(protocol::BINDING_SECTION_NAME);
    output.append(".byte 87,74,83,66\n");
    output.byte(protocol::SCHEMA_MAJOR);
    output.byte(0);
    output.byte(protocol::SCHEMA_MINOR);
    output.byte(0);
    output.dword(bytes.length);
    output.payload(bytes);
    DirectDescription logical;
    logical.text(Identity);
    logical.text(protocol::Text("wasmto"));
    logical.word(sizeof...(Args));
    logical.template type<typename S::Value>();
    (logical.template type<Args>(), ...);
    output.section(protocol::TYPE_SECTION_NAME);
    output.dword(protocol::TYPE_MAGIC);
    output.dword(logical.length);
    output.payload(logical);
    return output;
}
} // namespace wasmto::abi
