export module wasmto.protocol;

export namespace wasmto::protocol
{
inline constexpr char     TYPE_SECTION_NAME[]  = "wasmto_types";
inline constexpr unsigned TYPE_MAGIC           = 0x01595457;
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
    Enum
};
} // namespace wasmto::protocol
