export module wasmto.protocol;

export namespace wasmto::protocol
{
inline constexpr unsigned SCHEMA_MAJOR           = 2;
inline constexpr unsigned SCHEMA_MINOR           = 0;
inline constexpr char     BINDING_SECTION_NAME[] = "wasmto_bindings";
inline constexpr char     BINDING_PRODUCER[]     = "wasmto-plugin@0.1.0";
enum class AbiType : unsigned char
{
    Void,
    Bool,
    I32,
    U32,
    F32,
    F64,
    String,
    Bytes,
    JsValue,
    Promise,
    BorrowedBytes,
    F32Slice,
    U32Slice,
    MutableBytes,
    NullableString
};
enum BindingFlag : unsigned char
{
    Method   = 1 << 0,
    Optional = 1 << 1,
    Result   = 1 << 2,
    Async    = 1 << 3,
    Getter   = 1 << 4,
    Serde    = 1 << 5,
    Object   = 1 << 6
};
enum class ObjectOperation : unsigned char
{
    None,
    Constructor,
    Method,
    Static,
    Factory,
    Consume,
    Release,
    Function
};
inline constexpr char     TYPE_SECTION_NAME[]  = "wasmto_types";
inline constexpr unsigned TYPE_MAGIC           = 0x03595457;
inline constexpr unsigned MAX_TYPE_RECORD_SIZE = 16384;
inline constexpr unsigned MAX_TYPE_RECORDS     = 4096;
inline constexpr unsigned MAX_TYPE_NODES       = 4096;
inline constexpr unsigned MAX_TYPE_DEPTH       = 48;

enum class TypeKind : unsigned char
{
    Boolean = 1,
    Signed,
    Unsigned,
    Float,
    String,
    Optional,
    Sequence,
    Record,
    Enum,
    Reference,
    Unit,
    Map,
    Unknown,
    Void,
    Bytes,
    F32Array,
    U32Array,
    Promise,
    UndefinedOptional,
    Variant,
    ResultValue,
    TaggedOption,
    OwnedObject,
    BorrowedObject
};
template<__SIZE_TYPE__ N>
struct Text {
    char value[N];
    constexpr Text(const char (&text)[N]) {
        for (__SIZE_TYPE__ i = 0; i < N; ++i) value[i] = text[i];
    }
    constexpr auto size() const { return N - 1; }
    constexpr auto data() const { return value; }
};
struct Bytes {
    unsigned char  bytes[MAX_TYPE_RECORD_SIZE] {};
    __SIZE_TYPE__  length {};
    constexpr void byte(unsigned value) {
        if (length == sizeof(bytes)) __builtin_abort();
        bytes[length++] = value;
    }
    constexpr void byte(TypeKind value) { byte(static_cast<unsigned>(value)); }
    constexpr void word(unsigned value) {
        byte(value);
        byte(value >> 8);
    }
    constexpr void dword(unsigned value) {
        word(value);
        word(value >> 16);
    }
    template<typename T>
    constexpr void text(T value) {
        if (value.size() > 65535) __builtin_abort();
        word(value.size());
        for (__SIZE_TYPE__ i = 0; i < value.size(); ++i) byte(value.data()[i]);
    }
    template<typename T>
    constexpr void long_text(T value) {
        dword(value.size());
        for (__SIZE_TYPE__ i = 0; i < value.size(); ++i) byte(value.data()[i]);
    }
};
struct Assembly {
    char           value[200000] {};
    __SIZE_TYPE__  length {};
    constexpr auto size() const { return length; }
    constexpr auto data() const { return value; }
    constexpr void append(const char* text) {
        while (*text) {
            if (length == sizeof(value)) __builtin_abort();
            value[length++] = *text++;
        }
    }
    constexpr void byte(unsigned char input) {
        if (length + 10 > sizeof(value)) __builtin_abort();
        append(".byte ");
        if (input >= 100) value[length++] = '0' + input / 100;
        if (input >= 10) value[length++] = '0' + input / 10 % 10;
        value[length++] = '0' + input % 10;
        append("\n");
    }
    constexpr void dword(unsigned input) {
        for (unsigned i = 0; i < 4; ++i) byte(input >> (i * 8));
    }
    constexpr void section(const char* name) {
        append(".section .custom_section.");
        append(name);
        append(",\"\",@\n");
    }
    constexpr void payload(const Bytes& input) {
        for (__SIZE_TYPE__ i = 0; i < input.length; ++i) byte(input.bytes[i]);
        append(".text\n");
    }
};
} // namespace wasmto::protocol
