export module wasmto.metadata:types;
import std;
import wasmto.protocol;
export namespace wasmto::metadata
{
inline constexpr std::string_view TYPE_SECTION_NAME = protocol::TYPE_SECTION_NAME;
using TypeKind                                      = protocol::TypeKind;
struct FieldShape {
    std::string              name;
    bool                     defaulted {};
    std::vector<std::string> aliases;
    bool                     operator==(const FieldShape&) const = default;
};
struct TypeShape {
    TypeKind                 kind {};
    unsigned                 bits {};
    std::string              name;
    bool                     ignore_unknown {};
    std::vector<FieldShape>  fields;
    std::vector<std::string> variants;
    std::vector<TypeShape>   children;
    bool                     operator==(const TypeShape&) const = default;
};
struct FunctionShape {
    std::string            identity;
    TypeShape              result;
    std::vector<TypeShape> arguments;
};
auto decode_types(std::span<const std::uint8_t> bytes)
    -> std::expected<std::vector<FunctionShape>, std::string>;
} // namespace wasmto::metadata
namespace wasmto::metadata
{
auto valid_utf8(std::string_view value) noexcept -> bool;
class TypeReader {
    std::span<const std::uint8_t> data_;
    std::size_t                   offset_ {};
    std::size_t                   nodes_ {};
    std::string                   error_;

public:
    explicit TypeReader(std::span<const std::uint8_t> data): data_(data) {}
    auto good() const -> bool { return error_.empty(); }
    auto remaining() const -> std::size_t { return data_.size() - offset_; }
    auto error() const -> const std::string& { return error_; }
    void fail(std::string message) {
        if (good()) error_ = std::move(message);
    }
    auto bytes(std::size_t length) -> std::span<const std::uint8_t> {
        if (! good() || length > remaining()) {
            fail("truncated wasmto type description");
            return {};
        }
        auto value = data_.subspan(offset_, length);
        offset_ += length;
        return value;
    }
    auto number(unsigned length) -> std::uint32_t {
        auto          input = bytes(length);
        std::uint32_t value {};
        for (unsigned i = 0; i < input.size(); ++i) value |= std::uint32_t(input[i]) << (i * 8);
        return value;
    }
    auto text() -> std::string {
        auto input = bytes(number(2));
        auto value = std::string(input.begin(), input.end());
        if (value.empty() || ! valid_utf8(value) || value.find('\0') != std::string::npos)
            fail("invalid type description name");
        return value;
    }
    auto type(unsigned depth = 0) -> TypeShape {
        TypeShape shape;
        if (! good()) return shape;
        if (depth >= protocol::MAX_TYPE_DEPTH || ++nodes_ > protocol::MAX_TYPE_NODES) {
            fail("type description exceeds nesting or node limit");
            return shape;
        }
        shape.kind = static_cast<TypeKind>(number(1));
        switch (shape.kind) {
        case TypeKind::Boolean:
        case TypeKind::String: break;
        case TypeKind::Signed:
        case TypeKind::Unsigned:
        case TypeKind::Float:
            shape.bits = number(1);
            if (shape.kind == TypeKind::Float
                    ? (shape.bits != 32 && shape.bits != 64)
                    : (shape.bits != 8 && shape.bits != 16 && shape.bits != 32 && shape.bits != 64))
                fail("invalid numeric type width");
            break;
        case TypeKind::Optional:
        case TypeKind::Sequence:
            shape.children.push_back(type(depth + 1));
            if (shape.kind == TypeKind::Optional && shape.children[0].kind == TypeKind::Optional)
                fail("nested nullable types are unsupported");
            break;
        case TypeKind::Record: {
            shape.name  = text();
            auto policy = number(1);
            if (policy > 1) fail("invalid unknown-field policy");
            shape.ignore_unknown        = policy;
            auto                  count = number(2);
            std::set<std::string> names;
            for (unsigned i = 0; i < count && good(); ++i) {
                FieldShape field;
                field.name  = text();
                auto policy = number(1);
                if (policy > 1) fail("invalid field policy");
                field.defaulted = policy;
                if (! names.insert(field.name).second) fail("overlapping field names");
                auto aliases = number(2);
                for (unsigned j = 0; j < aliases && good(); ++j) {
                    auto name = text();
                    if (! names.insert(name).second) fail("overlapping field aliases");
                    field.aliases.push_back(std::move(name));
                }
                shape.fields.push_back(std::move(field));
                shape.children.push_back(type(depth + 1));
            }
            break;
        }
        case TypeKind::Enum: {
            shape.name                  = text();
            auto                  count = number(2);
            std::set<std::string> names;
            if (count == 0) fail("empty enums are unsupported");
            for (unsigned i = 0; i < count && good(); ++i) {
                auto name = text();
                if (! names.insert(name).second) fail("duplicate enum variant");
                shape.variants.push_back(std::move(name));
            }
            break;
        }
        default: fail("unknown type description kind");
        }
        return shape;
    }
};
auto decode_types(std::span<const std::uint8_t> bytes)
    -> std::expected<std::vector<FunctionShape>, std::string> {
    TypeReader                       reader(bytes);
    std::vector<FunctionShape>       functions;
    std::set<std::string>            identities;
    std::map<std::string, TypeShape> definitions;
    auto                             check = [&](auto&& self, const TypeShape& type) -> bool {
        if (! type.name.empty()) {
            auto [entry, inserted] = definitions.emplace(type.name, type);
            if (! inserted && entry->second != type) return false;
        }
        for (const auto& child : type.children)
            if (! self(self, child)) return false;
        return true;
    };
    while (reader.remaining() && reader.good()) {
        if (functions.size() == protocol::MAX_TYPE_RECORDS)
            return std::unexpected("too many typed bindings");
        auto magic = reader.number(4);
        if (magic != protocol::TYPE_MAGIC)
            return std::unexpected("unsupported type description magic/version");
        auto length = reader.number(4);
        if (length > protocol::MAX_TYPE_RECORD_SIZE)
            return std::unexpected("oversize type description");
        TypeReader item(reader.bytes(length));
        if (! reader.good()) break;
        FunctionShape function;
        function.identity = item.text();
        auto count        = item.number(2);
        function.result   = item.type();
        for (unsigned i = 0; i < count && item.good(); ++i)
            function.arguments.push_back(item.type());
        if (! item.good()) return std::unexpected(item.error());
        if (item.remaining()) return std::unexpected("trailing type description bytes");
        if (! identities.insert(function.identity).second)
            return std::unexpected("duplicate typed binding identity");
        if (! check(check, function.result))
            return std::unexpected("conflicting named type descriptions");
        for (const auto& argument : function.arguments)
            if (! check(check, argument))
                return std::unexpected("conflicting named type descriptions");
        functions.push_back(std::move(function));
    }
    if (! reader.good()) return std::unexpected(reader.error());
    return functions;
}
} // namespace wasmto::metadata
