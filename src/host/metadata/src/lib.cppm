export module wasmto.metadata;
export import :types;

import std;
export import wasmto.protocol;

export namespace wasmto::metadata
{

inline constexpr std::string_view BINDING_SECTION_NAME = "wasmto_bindings";
inline constexpr std::uint16_t    SCHEMA_MAJOR         = protocol::SCHEMA_MAJOR;
inline constexpr std::uint16_t    SCHEMA_MINOR         = protocol::SCHEMA_MINOR;
inline constexpr std::size_t      MAX_RECORD_SIZE      = 1024 * 1024;
inline constexpr std::size_t      MAX_STRING_SIZE      = 64 * 1024;
inline constexpr std::size_t      MAX_RECORDS          = 4096;

enum class RecordKind : std::uint8_t
{
    Import             = 1,
    Export             = 2,
    RuntimeRequirement = 3,
};

using ObjectOperation = protocol::ObjectOperation;
using AbiType         = protocol::AbiType;
using BindingFlag     = protocol::BindingFlag;
using enum protocol::BindingFlag;

struct BindingRecord {
    RecordKind           kind { RecordKind::Export };
    std::uint8_t         flags {};
    ObjectOperation      operation {};
    std::string          producer;
    std::string          identity;
    std::string          js_module;
    std::string          js_namespace;
    std::string          js_class;
    std::string          js_name;
    std::string          wasm_symbol;
    AbiType              result { AbiType::Void };
    std::vector<AbiType> arguments;
};

auto validate_types(std::span<const BindingRecord> records, const TypeGraph& graph)
    -> std::expected<void, std::string> {
    auto compatible = [&](TypeRef ref, AbiType abi, bool optional) -> bool {
        if (ref >= graph.types.size()) return false;
        const auto* type = &graph.types[ref];
        if (optional) {
            if (type->kind != TypeKind::UndefinedOptional || type->children.size() != 1 ||
                type->children[0] >= graph.types.size())
                return false;
            type = &graph.types[type->children[0]];
        }
        switch (abi) {
        case AbiType::Void: return type->kind == TypeKind::Void;
        case AbiType::Bool: return type->kind == TypeKind::Boolean;
        case AbiType::I32: return type->kind == TypeKind::Signed && type->bits == 32;
        case AbiType::U32: return type->kind == TypeKind::Unsigned && type->bits == 32;
        case AbiType::F32: return type->kind == TypeKind::Float && type->bits == 32;
        case AbiType::F64: return type->kind == TypeKind::Float && type->bits == 64;
        case AbiType::String:
        case AbiType::NullableString: return type->kind == TypeKind::String;
        case AbiType::JsValue: return type->kind == TypeKind::Unknown;
        case AbiType::Promise: return type->kind == TypeKind::Promise;
        case AbiType::F32Slice: return type->kind == TypeKind::F32Array;
        case AbiType::U32Slice: return type->kind == TypeKind::U32Array;
        default: return type->kind == TypeKind::Bytes;
        }
    };
    for (const auto& record : records) {
        if (record.kind == RecordKind::RuntimeRequirement) continue;
        auto function =
            std::ranges::find(graph.functions, record.identity, &FunctionType::identity);
        if (function == graph.functions.end())
            return std::unexpected("missing function type: " + record.identity);
        if (record.arguments.size() != function->arguments.size())
            return std::unexpected("logical and wire argument counts differ: " + record.identity);
        if (! (record.flags & Object)) {
            std::set<TypeRef> seen;
            auto              contains_object = [&](auto&& self, TypeRef ref) -> bool {
                if (! seen.insert(ref).second) return false;
                if (ref >= graph.types.size()) return true;
                const auto& type = graph.types[ref];
                if (type.kind == TypeKind::OwnedObject || type.kind == TypeKind::BorrowedObject)
                    return true;
                return std::ranges::any_of(type.children, [&](auto child) {
                    return self(self, child);
                });
            };
            if (contains_object(contains_object, function->result) ||
                std::ranges::any_of(function->arguments, [&](auto ref) {
                    return contains_object(contains_object, ref);
                }))
                return std::unexpected("object types require an object binding");
        }
        if (record.flags & (Serde | Object)) {
            if (! function->described ||
                (record.flags != Serde && record.flags != Object &&
                 record.flags != (Object | Serde)) ||
                record.result != AbiType::JsValue ||
                ! std::ranges::all_of(record.arguments, [](auto arg) {
                    return arg == AbiType::JsValue;
                }))
                return std::unexpected("serde description does not match binding ABI: " +
                                       record.identity);
        } else {
            if (! compatible(function->result, record.result, record.flags & Optional))
                return std::unexpected("logical return does not match wire ABI: " +
                                       record.identity);
            for (std::size_t i = 0; i < record.arguments.size(); ++i)
                if (! compatible(function->arguments[i], record.arguments[i], false))
                    return std::unexpected("logical argument does not match wire ABI: " +
                                           record.identity);
        }
    }
    for (const auto& function : graph.functions) {
        auto record = std::ranges::find(records, function.identity, &BindingRecord::identity);
        if (record == records.end() || record->kind == RecordKind::RuntimeRequirement)
            return std::unexpected("type description has no function binding: " +
                                   function.identity);
    }
    return {};
}
auto collect_types(std::span<const BindingRecord> records, std::span<const std::uint8_t> bytes)
    -> std::expected<TypeGraph, std::string> {
    std::vector<DirectFunction> direct;
    for (const auto& record : records)
        if (record.kind != RecordKind::RuntimeRequirement && ! (record.flags & (Serde | Object)))
            direct.push_back({ record.identity, record.result, record.arguments, record.flags });
    auto graph = decode_types(bytes, direct);
    if (! graph) return std::unexpected(graph.error());
    auto valid = validate_types(records, *graph);
    if (! valid) return std::unexpected(valid.error());
    return graph;
}

struct ClassBinding {
    std::string              name;
    std::vector<std::size_t> members;
};
auto collect_classes(std::span<const BindingRecord> records, const TypeGraph& types)
    -> std::expected<std::vector<ClassBinding>, std::string> {
    std::map<std::string, ClassBinding>          classes;
    std::map<std::string, std::set<std::string>> names;
    std::set<std::string>                        releases;
    for (std::size_t i = 0; i < records.size(); ++i) {
        const auto& record = records[i];
        if (! (record.flags & Object)) {
            if (record.operation != ObjectOperation::None)
                return std::unexpected("object operation on non-object binding");
            continue;
        }
        bool free_function = record.operation == ObjectOperation::Function;
        if (record.kind != RecordKind::Export ||
            (record.flags != Object && record.flags != (Object | Serde)) ||
            (free_function ? ! record.js_class.empty() : record.js_class.empty()) ||
            record.operation == ObjectOperation::None ||
            record.operation > ObjectOperation::Function || ! record.js_namespace.empty())
            return std::unexpected("invalid object binding");
        if (! free_function && ! names[record.js_class].insert(record.js_name).second)
            return std::unexpected("duplicate object member: " + record.js_class + "." +
                                   record.js_name);
        auto shape = std::ranges::find(types.functions, record.identity, &FunctionType::identity);
        if (shape == types.functions.end()) return std::unexpected("missing object function type");
        auto supported = [&](TypeRef ref) {
            std::set<TypeRef> seen;
            auto              visit = [&](auto&& self, TypeRef current, bool root) -> bool {
                if (current >= types.types.size()) return false;
                const auto& type = types.types[current];
                auto        kind = type.kind;
                if (kind == TypeKind::OwnedObject || kind == TypeKind::BorrowedObject) return root;
                if (! seen.insert(current).second) return true;
                bool direct = kind == TypeKind::Void || kind == TypeKind::Boolean ||
                              kind == TypeKind::Signed || kind == TypeKind::Unsigned ||
                              kind == TypeKind::Float || kind == TypeKind::String ||
                              kind == TypeKind::Unknown;
                if (! (record.flags & Serde)) return direct;
                bool value = direct || kind == TypeKind::Unit || kind == TypeKind::Optional ||
                             kind == TypeKind::Sequence || kind == TypeKind::Map ||
                             kind == TypeKind::Record || kind == TypeKind::Enum ||
                             kind == TypeKind::Variant || kind == TypeKind::ResultValue ||
                             kind == TypeKind::TaggedOption;
                return value && std::ranges::all_of(type.children, [&](auto child) {
                           return self(self, child, false);
                       });
            };
            return visit(visit, ref, true);
        };
        if (! supported(shape->result) || ! std::ranges::all_of(shape->arguments, supported))
            return std::unexpected("unsupported object value type");
        const auto& result   = types.types[shape->result];
        auto        op       = record.operation;
        bool        receiver = op == ObjectOperation::Method || op == ObjectOperation::Consume ||
                               op == ObjectOperation::Release;
        if (receiver) {
            if (shape->arguments.empty()) return std::unexpected("missing object receiver");
            const auto& arg = types.types[shape->arguments[0]];
            if (arg.name != record.js_class ||
                arg.kind != (op == ObjectOperation::Method ? TypeKind::BorrowedObject
                                                           : TypeKind::OwnedObject))
                return std::unexpected("object receiver type mismatch");
        }
        if ((op == ObjectOperation::Constructor || op == ObjectOperation::Factory) &&
            (result.kind != TypeKind::OwnedObject || result.name != record.js_class))
            return std::unexpected("object constructor/factory must return its owned class");
        if (op == ObjectOperation::Constructor && record.js_name != "constructor")
            return std::unexpected("invalid constructor name");
        if (op == ObjectOperation::Release &&
            (record.js_name != "free" || shape->arguments.size() != 1 ||
             result.kind != TypeKind::Void))
            return std::unexpected("invalid object release signature");
        if (op == ObjectOperation::Release) releases.insert(record.js_class);
        if (! free_function &&
            ((record.js_name == "constructor" && op != ObjectOperation::Constructor) ||
             (record.js_name == "free" && op != ObjectOperation::Release)))
            return std::unexpected("reserved object member operation");
        for (std::size_t a = 0; a < shape->arguments.size(); ++a)
            if (types.types[shape->arguments[a]].kind == TypeKind::BorrowedObject &&
                (! receiver || a != 0))
                return std::unexpected("borrowed object parameters are unsupported");
        if (result.kind == TypeKind::BorrowedObject)
            return std::unexpected("borrowed object results are unsupported");
        if (free_function) continue;
        auto& group = classes[record.js_class];
        group.name  = record.js_class;
        group.members.push_back(i);
    }
    for (const auto& type : types.types)
        if ((type.kind == TypeKind::OwnedObject || type.kind == TypeKind::BorrowedObject) &&
            ! classes.contains(type.name))
            return std::unexpected("missing object class binding: " + type.name);
    std::vector<ClassBinding> result;
    for (auto& [name, group] : classes) {
        if (! releases.contains(name))
            return std::unexpected("missing object release binding: " + name);
        result.push_back(std::move(group));
    }
    return result;
}
struct BindingGraph {
    std::vector<BindingRecord> bindings;
    TypeGraph                  types;
    std::vector<ClassBinding>  classes;
    auto                       uses_objects() const -> bool {
        return std::ranges::any_of(bindings, [](const auto& binding) {
            return (binding.flags & Object) != 0;
        });
    }
};
auto collect_bindings(std::vector<BindingRecord> records, std::span<const std::uint8_t> bytes)
    -> std::expected<BindingGraph, std::string> {
    auto types = collect_types(records, bytes);
    if (! types) return std::unexpected(types.error());
    auto classes = collect_classes(records, *types);
    if (! classes) return std::unexpected(classes.error());
    return BindingGraph { std::move(records), std::move(*types), std::move(*classes) };
}

enum class ErrorCode
{
    Truncated,
    InvalidMagic,
    UnsupportedVersion,
    InvalidKind,
    InvalidFlags,
    InvalidAbiType,
    InvalidUtf8,
    Oversize,
    TooManyRecords,
    TrailingData,
};

struct Error {
    ErrorCode   code { ErrorCode::Truncated };
    std::size_t offset {};
    std::string message;
};

auto encode(const BindingRecord& record) -> std::expected<std::vector<std::uint8_t>, Error>;
auto decode(std::span<const std::uint8_t> bytes)
    -> std::expected<std::vector<BindingRecord>, Error>;
auto           assembly_bytes(std::span<const std::uint8_t> bytes) -> std::string;
auto           abi_name(AbiType type) noexcept -> std::string_view;
constexpr auto borrowed_buffer(AbiType type) noexcept -> bool {
    return type == AbiType::BorrowedBytes || type == AbiType::F32Slice ||
           type == AbiType::U32Slice || type == AbiType::MutableBytes;
}
constexpr auto buffer_argument(AbiType type) noexcept -> bool {
    return type == AbiType::Bytes || borrowed_buffer(type);
}
constexpr auto buffer_element_size(AbiType type) noexcept -> std::uint32_t {
    return type == AbiType::F32Slice || type == AbiType::U32Slice ? 4 : 1;
}

} // namespace wasmto::metadata

namespace wasmto::metadata
{

auto failure(ErrorCode code, std::size_t offset, std::string message) -> std::unexpected<Error> {
    return std::unexpected(Error { code, offset, std::move(message) });
}

auto valid_utf8(std::string_view value) noexcept -> bool {
    auto index = std::size_t {};
    while (index < value.size()) {
        auto lead   = static_cast<std::uint8_t>(value[index]);
        auto count  = std::size_t {};
        auto scalar = std::uint32_t {};
        if (lead <= 0x7f) {
            ++index;
            continue;
        }
        if ((lead & 0xe0) == 0xc0) {
            count  = 1;
            scalar = lead & 0x1f;
        } else if ((lead & 0xf0) == 0xe0) {
            count  = 2;
            scalar = lead & 0x0f;
        } else if ((lead & 0xf8) == 0xf0) {
            count  = 3;
            scalar = lead & 0x07;
        } else {
            return false;
        }
        if (index + count >= value.size()) return false;
        for (auto part = std::size_t {}; part < count; ++part) {
            auto byte = static_cast<std::uint8_t>(value[index + part + 1]);
            if ((byte & 0xc0) != 0x80) return false;
            scalar = (scalar << 6) | (byte & 0x3f);
        }
        if ((count == 1 && scalar < 0x80) || (count == 2 && scalar < 0x800) ||
            (count == 3 && scalar < 0x10000) || scalar > 0x10ffff ||
            (scalar >= 0xd800 && scalar <= 0xdfff)) {
            return false;
        }
        index += count + 1;
    }
    return true;
}

void push_u16(std::vector<std::uint8_t>& output, std::uint16_t value) {
    output.push_back(static_cast<std::uint8_t>(value));
    output.push_back(static_cast<std::uint8_t>(value >> 8));
}

void push_u32(std::vector<std::uint8_t>& output, std::uint32_t value) {
    for (auto shift = 0; shift != 32; shift += 8) {
        output.push_back(static_cast<std::uint8_t>(value >> shift));
    }
}

auto push_string(std::vector<std::uint8_t>& output, std::string_view value, std::size_t offset)
    -> std::expected<void, Error> {
    if (value.size() > MAX_STRING_SIZE) {
        return failure(ErrorCode::Oversize, offset, "metadata string exceeds the size limit");
    }
    if (! valid_utf8(value)) {
        return failure(ErrorCode::InvalidUtf8, offset, "metadata string is not valid UTF-8");
    }
    push_u32(output, static_cast<std::uint32_t>(value.size()));
    output.insert(output.end(), value.begin(), value.end());
    return {};
}

auto valid_kind(RecordKind kind) noexcept -> bool {
    return kind == RecordKind::Import || kind == RecordKind::Export ||
           kind == RecordKind::RuntimeRequirement;
}

auto valid_flags(std::uint8_t flags) noexcept -> bool {
    constexpr auto known = BindingFlag::Method | BindingFlag::Optional | BindingFlag::Result |
                           BindingFlag::Async | BindingFlag::Getter | BindingFlag::Serde |
                           BindingFlag::Object;
    return (flags & ~known) == 0;
}

auto valid_abi(AbiType type) noexcept -> bool {
    return static_cast<std::uint8_t>(type) <= static_cast<std::uint8_t>(AbiType::NullableString);
}

auto encode(const BindingRecord& record) -> std::expected<std::vector<std::uint8_t>, Error> {
    if (! valid_kind(record.kind)) {
        return failure(ErrorCode::InvalidKind, 0, "metadata record kind is invalid");
    }
    if (! valid_flags(record.flags) || static_cast<unsigned>(record.operation) >
                                           static_cast<unsigned>(ObjectOperation::Function)) {
        return failure(ErrorCode::InvalidFlags, 0, "metadata binding flags are invalid");
    }
    if (! valid_abi(record.result)) {
        return failure(ErrorCode::InvalidAbiType, 0, "metadata result ABI type is invalid");
    }
    if (record.arguments.size() > 255) {
        return failure(ErrorCode::Oversize, 0, "metadata argument count exceeds 255");
    }
    auto payload = std::vector<std::uint8_t> {};
    payload.reserve(128);
    payload.push_back(static_cast<std::uint8_t>(record.kind));
    payload.push_back(record.flags);
    payload.push_back(static_cast<std::uint8_t>(record.operation));
    push_u16(payload, static_cast<std::uint16_t>(record.arguments.size()));
    const std::string_view strings[] = { record.producer,     record.identity, record.js_module,
                                         record.js_namespace, record.js_class, record.js_name,
                                         record.wasm_symbol };
    for (auto value : strings) {
        auto appended = push_string(payload, value, payload.size());
        if (! appended) return std::unexpected(std::move(appended.error()));
    }
    payload.push_back(static_cast<std::uint8_t>(record.result));
    for (auto type : record.arguments) {
        if (! valid_abi(type)) {
            return failure(
                ErrorCode::InvalidAbiType, payload.size(), "metadata argument ABI type is invalid");
        }
        payload.push_back(static_cast<std::uint8_t>(type));
    }
    if (payload.size() > MAX_RECORD_SIZE) {
        return failure(ErrorCode::Oversize, 0, "metadata record exceeds the size limit");
    }
    auto output = std::vector<std::uint8_t> { 'W', 'J', 'S', 'B' };
    push_u16(output, SCHEMA_MAJOR);
    push_u16(output, SCHEMA_MINOR);
    push_u32(output, static_cast<std::uint32_t>(payload.size()));
    output.insert(output.end(), payload.begin(), payload.end());
    return output;
}

class Reader {
public:
    explicit Reader(std::span<const std::uint8_t> bytes, std::size_t base = 0) noexcept
        : bytes_(bytes), base_(base) {}

    auto offset() const noexcept -> std::size_t { return base_ + position_; }
    auto empty() const noexcept -> bool { return position_ == bytes_.size(); }

    auto u8() -> std::expected<std::uint8_t, Error> {
        if (position_ == bytes_.size()) {
            return failure(ErrorCode::Truncated, offset(), "metadata is truncated");
        }
        return bytes_[position_++];
    }

    auto u16() -> std::expected<std::uint16_t, Error> {
        auto low = u8();
        if (! low) return std::unexpected(std::move(low.error()));
        auto high = u8();
        if (! high) return std::unexpected(std::move(high.error()));
        return static_cast<std::uint16_t>(*low | (static_cast<std::uint16_t>(*high) << 8));
    }

    auto u32() -> std::expected<std::uint32_t, Error> {
        auto result = std::uint32_t {};
        for (auto shift = 0; shift != 32; shift += 8) {
            auto part = u8();
            if (! part) return std::unexpected(std::move(part.error()));
            result |= static_cast<std::uint32_t>(*part) << shift;
        }
        return result;
    }

    auto take(std::size_t size) -> std::expected<std::span<const std::uint8_t>, Error> {
        if (size > bytes_.size() - position_) {
            return failure(ErrorCode::Truncated, offset(), "metadata is truncated");
        }
        auto result = bytes_.subspan(position_, size);
        position_ += size;
        return result;
    }

    auto string() -> std::expected<std::string, Error> {
        auto size = u32();
        if (! size) return std::unexpected(std::move(size.error()));
        if (*size > MAX_STRING_SIZE) {
            return failure(ErrorCode::Oversize, offset(), "metadata string exceeds the size limit");
        }
        auto bytes = take(*size);
        if (! bytes) return std::unexpected(std::move(bytes.error()));
        auto value = std::string(reinterpret_cast<const char*>(bytes->data()), bytes->size());
        if (! valid_utf8(value)) {
            return failure(ErrorCode::InvalidUtf8, offset() - value.size(), "invalid UTF-8");
        }
        return value;
    }

private:
    std::span<const std::uint8_t> bytes_;
    std::size_t                   base_ {};
    std::size_t                   position_ {};
};

auto decode(std::span<const std::uint8_t> bytes)
    -> std::expected<std::vector<BindingRecord>, Error> {
    auto records = std::vector<BindingRecord> {};
    auto reader  = Reader(bytes);
    while (! reader.empty()) {
        if (records.size() == MAX_RECORDS) {
            return failure(ErrorCode::TooManyRecords, reader.offset(), "too many metadata records");
        }
        auto record_offset = reader.offset();
        auto magic         = reader.take(4);
        if (! magic) return std::unexpected(std::move(magic.error()));
        if ((*magic)[0] != 'W' || (*magic)[1] != 'J' || (*magic)[2] != 'S' || (*magic)[3] != 'B') {
            return failure(ErrorCode::InvalidMagic, record_offset, "invalid metadata magic");
        }
        auto major = reader.u16();
        auto minor = reader.u16();
        if (! major) return std::unexpected(std::move(major.error()));
        if (! minor) return std::unexpected(std::move(minor.error()));
        if (*major != SCHEMA_MAJOR || *minor > SCHEMA_MINOR) {
            return failure(ErrorCode::UnsupportedVersion,
                           record_offset + 4,
                           "unsupported metadata schema version");
        }
        auto payload_size = reader.u32();
        if (! payload_size) return std::unexpected(std::move(payload_size.error()));
        if (*payload_size > MAX_RECORD_SIZE) {
            return failure(ErrorCode::Oversize, reader.offset(), "metadata record is too large");
        }
        auto payload = reader.take(*payload_size);
        if (! payload) return std::unexpected(std::move(payload.error()));
        auto item           = Reader(*payload, reader.offset() - payload->size());
        auto kind           = item.u8();
        auto flags          = item.u8();
        auto operation      = item.u8();
        auto argument_count = item.u16();
        if (! kind) return std::unexpected(std::move(kind.error()));
        if (! flags) return std::unexpected(std::move(flags.error()));
        if (! operation) return std::unexpected(std::move(operation.error()));
        if (*operation > static_cast<unsigned>(ObjectOperation::Function))
            return failure(ErrorCode::InvalidFlags, item.offset(), "invalid object operation");
        if (! argument_count) return std::unexpected(std::move(argument_count.error()));
        auto record_kind = static_cast<RecordKind>(*kind);
        if (! valid_kind(record_kind)) {
            return failure(ErrorCode::InvalidKind, item.offset() - 1, "invalid metadata kind");
        }
        if (! valid_flags(*flags)) {
            return failure(ErrorCode::InvalidFlags, item.offset() - 3, "invalid binding flags");
        }
        auto record = BindingRecord { .kind      = record_kind,
                                      .flags     = *flags,
                                      .operation = static_cast<ObjectOperation>(*operation) };
        std::string* strings[] = { &record.producer,     &record.identity, &record.js_module,
                                   &record.js_namespace, &record.js_class, &record.js_name,
                                   &record.wasm_symbol };
        for (auto* target : strings) {
            auto value = item.string();
            if (! value) return std::unexpected(std::move(value.error()));
            *target = std::move(*value);
        }
        auto result = item.u8();
        if (! result) return std::unexpected(std::move(result.error()));
        record.result = static_cast<AbiType>(*result);
        if (! valid_abi(record.result)) {
            return failure(ErrorCode::InvalidAbiType, item.offset() - 1, "invalid result ABI type");
        }
        record.arguments.reserve(*argument_count);
        for (auto index = std::uint16_t {}; index < *argument_count; ++index) {
            auto type = item.u8();
            if (! type) return std::unexpected(std::move(type.error()));
            auto abi = static_cast<AbiType>(*type);
            if (! valid_abi(abi)) {
                return failure(
                    ErrorCode::InvalidAbiType, item.offset() - 1, "invalid argument ABI type");
            }
            record.arguments.push_back(abi);
        }
        if (! item.empty()) {
            return failure(
                ErrorCode::TrailingData, item.offset(), "metadata record has trailing data");
        }
        records.push_back(std::move(record));
    }
    return records;
}

auto assembly_bytes(std::span<const std::uint8_t> bytes) -> std::string {
    constexpr char digits[] = "0123456789abcdef";
    auto           result   = std::string {};
    for (auto byte : bytes) {
        result += ".int8 0x";
        result += digits[byte >> 4];
        result += digits[byte & 0x0f];
        result += '\n';
    }
    return result;
}

auto abi_name(AbiType type) noexcept -> std::string_view {
    switch (type) {
    case AbiType::Void: return "void";
    case AbiType::Bool: return "bool";
    case AbiType::I32: return "i32";
    case AbiType::U32: return "u32";
    case AbiType::F32: return "f32";
    case AbiType::F64: return "f64";
    case AbiType::String: return "string";
    case AbiType::Bytes: return "bytes";
    case AbiType::JsValue: return "js-value";
    case AbiType::Promise: return "promise";
    case AbiType::BorrowedBytes: return "borrowed-bytes";
    case AbiType::F32Slice: return "f32-slice";
    case AbiType::U32Slice: return "u32-slice";
    case AbiType::MutableBytes: return "mutable-bytes";
    case AbiType::NullableString: return "nullable-string";
    }
    return "unknown";
}

} // namespace wasmto::metadata
