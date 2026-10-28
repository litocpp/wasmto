export module wasmto.serde:description;
export import rstd.serde;
import wasmto;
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
template<bool Input>
struct DescriptionBytes {
    unsigned char bytes[protocol::MAX_TYPE_RECORD_SIZE] {};
    size_t        length {};
    unsigned      depth {};

    constexpr void byte(unsigned value) {
        if (length == sizeof(bytes)) __builtin_abort();
        bytes[length++] = value;
    }
    constexpr void byte(protocol::TypeKind value) { byte(static_cast<unsigned>(value)); }
    constexpr void word(unsigned value) {
        byte(value);
        byte(value >> 8);
    }
    constexpr void dword(unsigned value) {
        word(value);
        word(value >> 16);
    }
    template<size_t N>
    constexpr void text(rstd::serde::Text<N> value) {
        word(value.size());
        for (size_t i = 0; i < value.size(); ++i) byte(value.value[i]);
    }
    template<typename T>
    constexpr void type() {
        if (++depth > protocol::MAX_TYPE_DEPTH) __builtin_abort();
        rstd::serde::describe<T>(*this);
        --depth;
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
        if (bytes[start] == static_cast<unsigned>(protocol::TypeKind::Optional)) __builtin_abort();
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
struct DescriptionAssembly {
    char           value[200000] {};
    size_t         length {};
    constexpr auto size() const -> size_t { return length; }
    constexpr auto data() const -> const char* { return value; }
    constexpr void append(const char* text) {
        while (*text) value[length++] = *text++;
    }
    constexpr void byte(unsigned char value) {
        append(".byte ");
        if (value >= 100) this->value[length++] = '0' + value / 100;
        if (value >= 10) this->value[length++] = '0' + value / 10 % 10;
        this->value[length++] = '0' + value % 10;
        append("\n");
    }
};
template<rstd::serde::Text Identity, bool Import, typename Return, typename... Args>
consteval auto binding_description() {
    static_assert(! __is_reference(Return) && ! __is_void(Return),
                  "serde bindings require a non-void value return");
    static_assert((! __is_reference(Args) && ...), "serde bindings require value parameters");
    static_assert(! Import || BindingReturn<Return>::fallible,
                  "serde imports must return Result<T, JsError>");
    auto bytes = DescriptionBytes<Import> {};
    bytes.text(Identity);
    bytes.word(sizeof...(Args));
    bytes.template type<typename BindingReturn<Return>::type>();
    auto arguments = DescriptionBytes<! Import> {};
    (arguments.template type<Args>(), ...);
    for (size_t i = 0; i < arguments.length; ++i) bytes.byte(arguments.bytes[i]);
    auto output = DescriptionAssembly {};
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
