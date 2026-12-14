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
using TypeRef = std::uint32_t;
struct TypeDescriptor {
    TypeKind                 kind {};
    unsigned                 bits {};
    std::string              domain, name;
    bool                     ignore_unknown {};
    std::vector<FieldShape>  fields;
    std::vector<std::string> variants;
    std::vector<TypeRef>     children;
};
struct FunctionType {
    std::string          identity;
    TypeRef              result {};
    std::vector<TypeRef> arguments;
    bool                 described {};
};
struct TypeGraph {
    std::vector<TypeDescriptor> types;
    std::vector<FunctionType>   functions;
};
struct DirectFunction {
    std::string                    identity;
    protocol::AbiType              result {};
    std::vector<protocol::AbiType> arguments;
    unsigned                       flags {};
};
auto decode_types(std::span<const std::uint8_t> bytes, std::span<const DirectFunction> direct = {})
    -> std::expected<TypeGraph, std::string>;
} // namespace wasmto::metadata
namespace wasmto::metadata
{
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
    std::string            identity, domain;
    TypeShape              result;
    std::vector<TypeShape> arguments;
};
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
        case TypeKind::String:
        case TypeKind::Unit:
        case TypeKind::Unknown:
        case TypeKind::Void:
        case TypeKind::Bytes:
        case TypeKind::F32Array:
        case TypeKind::U32Array: break;
        case TypeKind::OwnedObject:
        case TypeKind::BorrowedObject:
        case TypeKind::Reference: shape.name = text(); break;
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
        case TypeKind::Map:
        case TypeKind::Promise:
        case TypeKind::UndefinedOptional:
        case TypeKind::TaggedOption:
            shape.children.push_back(type(depth + 1));
            if (shape.kind == TypeKind::Optional && (shape.children[0].kind == TypeKind::Optional ||
                                                     shape.children[0].kind == TypeKind::Unit))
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
        case TypeKind::ResultValue:
            shape.children.push_back(type(depth + 1));
            shape.children.push_back(type(depth + 1));
            break;
        case TypeKind::Variant:
        case TypeKind::Enum: {
            shape.name                  = text();
            auto                  count = number(2);
            std::set<std::string> names;
            if (count == 0) fail("empty enums are unsupported");
            for (unsigned i = 0; i < count && good(); ++i) {
                auto name = text();
                if (! names.insert(name).second) fail("duplicate enum variant");
                shape.variants.push_back(std::move(name));
                if (shape.kind == TypeKind::Variant) shape.children.push_back(type(depth + 1));
            }
            break;
        }
        default: fail("unknown type description kind");
        }
        return shape;
    }
};
auto direct_type(protocol::AbiType abi) -> TypeShape {
    using A = protocol::AbiType;
    TypeShape result;
    switch (abi) {
    case A::Void: result.kind = TypeKind::Void; break;
    case A::Bool: result.kind = TypeKind::Boolean; break;
    case A::I32:
        result.kind = TypeKind::Signed;
        result.bits = 32;
        break;
    case A::U32:
        result.kind = TypeKind::Unsigned;
        result.bits = 32;
        break;
    case A::F32:
        result.kind = TypeKind::Float;
        result.bits = 32;
        break;
    case A::F64:
        result.kind = TypeKind::Float;
        result.bits = 64;
        break;
    case A::String: result.kind = TypeKind::String; break;
    case A::NullableString:
        result.kind = TypeKind::UndefinedOptional;
        result.children.push_back(direct_type(A::String));
        break;
    case A::JsValue: result.kind = TypeKind::Unknown; break;
    case A::Promise:
        result.kind = TypeKind::Promise;
        result.children.push_back(direct_type(A::JsValue));
        break;
    case A::F32Slice: result.kind = TypeKind::F32Array; break;
    case A::U32Slice: result.kind = TypeKind::U32Array; break;
    default: result.kind = TypeKind::Bytes; break;
    }
    return result;
}
struct NodeSpec {
    TypeShape                shape;
    std::string              domain;
    std::vector<std::string> children;
    bool                     operator==(const NodeSpec&) const = default;
};
auto decode_types(std::span<const std::uint8_t> bytes, std::span<const DirectFunction> direct)
    -> std::expected<TypeGraph, std::string> {
    TypeReader                 reader(bytes);
    std::vector<FunctionShape> functions;
    std::set<std::string>      described;
    while (reader.remaining() && reader.good()) {
        if (functions.size() == protocol::MAX_TYPE_RECORDS)
            return std::unexpected("too many typed bindings");
        if (reader.number(4) != protocol::TYPE_MAGIC)
            return std::unexpected("unsupported type description magic/version");
        auto length = reader.number(4);
        if (length > protocol::MAX_TYPE_RECORD_SIZE)
            return std::unexpected("oversize type description");
        TypeReader item(reader.bytes(length));
        if (! reader.good()) break;
        FunctionShape function;
        function.identity = item.text();
        function.domain   = item.text();
        auto count        = item.number(2);
        function.result   = item.type();
        for (unsigned i = 0; i < count && item.good(); ++i)
            function.arguments.push_back(item.type());
        if (! item.good()) return std::unexpected(item.error());
        if (item.remaining()) return std::unexpected("trailing type description bytes");
        if (! described.insert(function.identity).second)
            return std::unexpected("duplicate typed binding identity: " + function.identity);
        functions.push_back(std::move(function));
    }
    if (! reader.good()) return std::unexpected(reader.error());
    for (const auto& value : direct) {
        if (described.contains(value.identity)) continue;
        FunctionShape function { .identity = value.identity,
                                 .domain   = "wasmto",
                                 .result   = direct_type(value.result) };
        if ((value.flags & protocol::Optional) &&
            value.result != protocol::AbiType::NullableString) {
            TypeShape outer { .kind = TypeKind::UndefinedOptional };
            outer.children.push_back(std::move(function.result));
            function.result = std::move(outer);
        }
        for (auto arg : value.arguments) function.arguments.push_back(direct_type(arg));
        functions.push_back(std::move(function));
    }
    std::ranges::sort(functions, {}, &FunctionShape::identity);
    for (std::size_t i = 1; i < functions.size(); ++i)
        if (functions[i - 1].identity == functions[i].identity)
            return std::unexpected("duplicate function root");
    std::map<std::string, NodeSpec> nodes;
    std::string                     error;
    auto                            piece = [](std::string_view text) {
        return std::to_string(text.size()) + ":" + std::string(text);
    };
    auto insert =
        [&](auto&& self, const TypeShape& shape, const std::string& domain) -> std::string {
        if (! error.empty()) return {};
        bool named = shape.kind == TypeKind::Record || shape.kind == TypeKind::Enum ||
                     shape.kind == TypeKind::Variant || shape.kind == TypeKind::Reference;
        auto key   = named ? "N" + piece(domain) + piece(shape.name)
                           : "S" + std::to_string(static_cast<unsigned>(shape.kind)) + ":" +
                                 std::to_string(shape.bits) + piece(shape.name);
        if (shape.kind == TypeKind::Reference) return key;
        NodeSpec node { .shape = shape, .domain = named ? domain : "" };
        node.shape.children.clear();
        for (const auto& child : shape.children) node.children.push_back(self(self, child, domain));
        if (! named)
            for (const auto& child : node.children) key += piece(child);
        if (nodes.size() >= protocol::MAX_TYPE_NODES && ! nodes.contains(key)) {
            error = "type graph exceeds node limit";
            return {};
        }
        auto [it, added] = nodes.emplace(key, node);
        if (! added && it->second != node)
            error = "conflicting type definition: " + domain + "::" + shape.name;
        return key;
    };
    struct Roots {
        std::string              result;
        std::vector<std::string> args;
    };
    std::vector<Roots> roots;
    for (const auto& function : functions) {
        Roots value { .result = insert(insert, function.result, function.domain) };
        for (const auto& arg : function.arguments)
            value.args.push_back(insert(insert, arg, function.domain));
        roots.push_back(std::move(value));
    }
    if (! error.empty()) return std::unexpected(error);
    for (const auto& root : roots) {
        if (! nodes.contains(root.result))
            return std::unexpected("missing type reference: " + root.result);
        for (const auto& arg : root.args)
            if (! nodes.contains(arg)) return std::unexpected("missing type reference: " + arg);
    }
    for (const auto& [_, node] : nodes)
        for (const auto& child : node.children)
            if (! nodes.contains(child)) return std::unexpected("missing type reference: " + child);
    auto guarded = [](TypeKind kind) {
        return kind == TypeKind::Sequence || kind == TypeKind::Map || kind == TypeKind::Optional ||
               kind == TypeKind::TaggedOption;
    };
    std::map<std::string, unsigned> state, height;
    auto visit = [&](auto&& self, const std::string& key, unsigned depth) -> bool {
        auto node = nodes.find(key);
        if (node == nodes.end()) {
            error = "missing type reference: " + key;
            return false;
        }
        if (state[key] == 1) {
            error = "unguarded recursive type reference: " + node->second.domain +
                    "::" + node->second.shape.name;
            return false;
        }
        if (state[key] == 2) {
            if (depth + height[key] >= protocol::MAX_TYPE_DEPTH) {
                error = "type graph exceeds reference depth limit";
                return false;
            }
            return true;
        }
        if (depth >= protocol::MAX_TYPE_DEPTH) {
            error = "type graph exceeds reference depth limit";
            return false;
        }
        state[key] = 1;
        if (! guarded(node->second.shape.kind)) {
            for (const auto& child : node->second.children)
                if (! self(self, child, depth + 1)) return false;
            for (const auto& child : node->second.children)
                height[key] = std::max(height[key], 1 + height[child]);
        }
        state[key] = 2;
        return true;
    };
    for (const auto& [key, _] : nodes)
        if (! visit(visit, key, 0)) return std::unexpected(error);
    TypeGraph                      graph;
    std::map<std::string, TypeRef> refs;
    for (const auto& [key, node] : nodes)
        if (state[key] == 2) refs[key] = refs.size();
    for (const auto& [key, ref] : refs) {
        const auto&    node  = nodes.at(key);
        const auto&    shape = node.shape;
        TypeDescriptor type { .kind           = shape.kind,
                              .bits           = shape.bits,
                              .domain         = node.domain,
                              .name           = shape.name,
                              .ignore_unknown = shape.ignore_unknown,
                              .fields         = shape.fields,
                              .variants       = shape.variants };
        for (const auto& child : node.children) type.children.push_back(refs.at(child));
        graph.types.push_back(std::move(type));
    }
    for (std::size_t i = 0; i < functions.size(); ++i) {
        FunctionType function { .identity  = functions[i].identity,
                                .result    = refs.at(roots[i].result),
                                .described = described.contains(functions[i].identity) };
        for (const auto& arg : roots[i].args) function.arguments.push_back(refs.at(arg));
        graph.functions.push_back(std::move(function));
    }
    return graph;
}
} // namespace wasmto::metadata
