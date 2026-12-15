export module wasmto.serde:description;
export import rstd.serde;
import wasmto.core;
import rstd;
import wasmto.protocol;
using namespace rstd::prelude;
export namespace wasmto::serde
{
template<typename T>
struct BindingReturn {
    using type                     = T;
    static constexpr bool fallible = false;
};
template<typename T>
struct BindingReturn<Result<T, JsError>> {
    using type                     = T;
    static constexpr bool fallible = true;
};

template<typename T>
inline constexpr bool nullable = false;
template<typename T>
inline constexpr bool nullable<Option<T>> = true;
template<>
inline constexpr bool nullable<empty> = true;
template<typename T>
inline constexpr char description_identity {};
template<bool Input>
struct DescriptionBytes : protocol::Bytes {
    unsigned    depth {};
    const void* seen[protocol::MAX_TYPE_NODES] {};
    size_t      seen_count {};
    template<typename T>
    constexpr auto reference() -> bool {
        for (size_t i = 0; i < seen_count; ++i)
            if (seen[i] == &description_identity<T>) {
                byte(protocol::TypeKind::Reference);
                text(T::name);
                return true;
            }
        if (seen_count == protocol::MAX_TYPE_NODES) __builtin_abort();
        seen[seen_count++] = &description_identity<T>;
        return false;
    }
    template<typename T>
    constexpr void type() {
        if (++depth > protocol::MAX_TYPE_DEPTH) __builtin_abort();
        rstd::serde::describe<T>(*this);
        --depth;
    }
    constexpr void unit() { byte(protocol::TypeKind::Unit); }
    template<typename T, typename E>
    constexpr void result() {
        byte(protocol::TypeKind::ResultValue);
        type<T>();
        type<E>();
    }
    template<typename T>
    constexpr void tagged_option() {
        byte(protocol::TypeKind::TaggedOption);
        type<T>();
    }
    template<typename Definition>
    constexpr void variants() {
        static_assert(Input ? Definition::deserializable : Definition::serializable,
                      "serde type does not support this binding direction");
        if (reference<Definition>()) return;
        byte(protocol::TypeKind::Variant);
        text(Definition::name);
        unsigned count {};
        Definition::variants([&]<typename>() {
            ++count;
        });
        word(count);
        Definition::variants([&]<typename V>() {
            text(rstd::serde::Text(V::name));
            if constexpr (__is_void(typename V::payload_type))
                byte(protocol::TypeKind::Void);
            else
                type<typename V::payload_type>();
        });
    }
    template<typename K, typename V>
    constexpr void map() {
        static_assert(__is_same(K, String), "JavaScript record keys must be String");
        byte(protocol::TypeKind::Map);
        type<V>();
    }
    constexpr void boolean() { byte(protocol::TypeKind::Boolean); }
    constexpr void signed_integer(size_t bits) {
        byte(protocol::TypeKind::Signed);
        byte(bits);
    }
    constexpr void unsigned_integer(size_t bits) {
        byte(protocol::TypeKind::Unsigned);
        byte(bits);
    }
    constexpr void floating(size_t bits) {
        byte(protocol::TypeKind::Float);
        byte(bits);
    }
    constexpr void string() { byte(protocol::TypeKind::String); }
    template<typename T>
    constexpr void optional() {
        static_assert(! nullable<T>, "Nested nullable values require a tagged representation");
        byte(protocol::TypeKind::Optional);
        auto start = length;
        type<T>();
        if (bytes[start] == static_cast<unsigned>(protocol::TypeKind::Optional) ||
            bytes[start] == static_cast<unsigned>(protocol::TypeKind::Unit))
            __builtin_abort();
    }
    template<typename T>
    constexpr void sequence() {
        byte(protocol::TypeKind::Sequence);
        type<T>();
    }
    template<typename Definition>
    constexpr void record() {
        static_assert(Input ? Definition::deserializable : Definition::serializable,
                      "serde type does not support this binding direction");
        if (reference<Definition>()) return;
        byte(protocol::TypeKind::Record);
        text(Definition::name);
        byte(Definition::unknown_fields == rstd::serde::UnknownFieldPolicy::Ignore);
        unsigned count {};
        Definition::fields([&]<typename Field>() {
            if constexpr (Field::policy != rstd::serde::FieldPolicy::Skip) ++count;
        });
        word(count);
        Definition::fields([&]<typename Field>() {
            if constexpr (Field::policy != rstd::serde::FieldPolicy::Skip) {
                text(Field::name);
                byte(Field::policy == rstd::serde::FieldPolicy::Defaulted);
                unsigned aliases {};
                Field::aliases([&](auto) {
                    ++aliases;
                });
                word(aliases);
                Field::aliases([&](auto alias) {
                    text(alias);
                });
                type<typename Field::type>();
            }
        });
    }
    template<typename Definition>
    constexpr void enumeration() {
        static_assert(Input ? Definition::deserializable : Definition::serializable,
                      "serde type does not support this binding direction");
        if (reference<Definition>()) return;
        byte(protocol::TypeKind::Enum);
        text(Definition::name);
        unsigned count {};
        Definition::variants([&]<typename>() {
            ++count;
        });
        word(count);
        Definition::variants([&]<typename Variant>() {
            text(Variant::name);
        });
    }
};
template<rstd::serde::Text Identity,
         rstd::serde::Text Domain,
         bool              Import,
         typename Return,
         typename... Args>
consteval auto binding_description() {
    static_assert(! __is_reference(Return) && ! __is_void(Return),
                  "serde bindings require a non-void value return");
    static_assert((! __is_reference(Args) && ...), "serde bindings require value parameters");
    static_assert(! Import || BindingReturn<Return>::fallible,
                  "serde imports must return Result<T, JsError>");
    auto bytes = DescriptionBytes<Import> {};
    bytes.text(Identity);
    bytes.text(Domain);
    bytes.word(sizeof...(Args));
    bytes.template type<typename BindingReturn<Return>::type>();
    auto arguments = DescriptionBytes<! Import> {};
    (arguments.template type<Args>(), ...);
    for (size_t i = 0; i < arguments.length; ++i) bytes.byte(arguments.bytes[i]);
    auto output = protocol::Assembly {};
    output.append(".section .custom_section.");
    output.append(protocol::TYPE_SECTION_NAME);
    output.append(",\"\",@\n");
    for (unsigned i = 0; i < 4; ++i) output.byte(protocol::TYPE_MAGIC >> (i * 8));
    for (unsigned i = 0; i < 4; ++i) output.byte(bytes.length >> (i * 8));
    for (size_t i = 0; i < bytes.length; ++i) output.byte(bytes.bytes[i]);
    output.append(".text\n");
    return output;
}
} // namespace wasmto::serde
