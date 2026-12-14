export module wasmto.webidl.core;

import std;

export namespace wasmto::webidl
{

struct SourceLocation {
    std::string source;
    std::size_t offset {};
};

struct Error {
    std::size_t offset {};
    std::string message;
    std::string source;
};

struct Type {
    std::string              name;
    std::vector<Type>        arguments;
    bool                     nullable {};
    std::vector<std::string> attributes;
    SourceLocation           location;

    auto canonical() const -> std::string {
        if (name == "union") {
            auto result = std::string("(");
            for (std::size_t i = 0; i < arguments.size(); ++i) {
                if (i) result += " or ";
                result += arguments[i].canonical();
            }
            return result + ")" + (nullable ? "?" : "");
        }
        auto result = name;
        if (! arguments.empty()) {
            result += '<';
            for (auto index = std::size_t {}; index < arguments.size(); ++index) {
                if (index != 0) result += ',';
                result += arguments[index].canonical();
            }
            result += '>';
        }
        if (nullable) result += '?';
        return result;
    }
};

struct Argument {
    Type           type;
    std::string    name;
    bool           optional {};
    std::string    default_value;
    SourceLocation location;
};

struct Operation {
    Type                     result;
    std::string              name;
    std::vector<Argument>    arguments;
    std::vector<std::string> exposures;
    SourceLocation           location;
    std::vector<std::string> extended_attributes;
};

struct Attribute {
    Type                     type;
    std::string              name;
    bool                     readonly {};
    std::vector<std::string> exposures;
    SourceLocation           location;
    std::vector<std::string> extended_attributes;
};

struct Iterable {
    bool                     asynchronous {};
    std::vector<Type>        types;
    std::vector<std::string> exposures;
    SourceLocation           location;
    std::vector<std::string> extended_attributes;
};

struct Constant {
    Type           type;
    std::string    name;
    std::string    value;
    SourceLocation location;
};
struct Typedef {
    std::string    name;
    Type           type;
    SourceLocation location;
};
struct Includes {
    std::string    owner;
    std::string    mixin;
    SourceLocation location;
};
struct Interface {
    std::string                name;
    std::optional<std::string> parent;
    bool                       secure_context {};
    std::vector<std::string>   exposures;
    std::vector<Attribute>     attributes;
    std::vector<Operation>     operations;
    std::optional<Iterable>    iterable;
    bool                       mixin {};
    std::vector<Constant>      constants;
    SourceLocation             location;
    std::vector<std::string>   extended_attributes;
    std::optional<Type>        setlike;
    bool                       namespace_ {};
};

struct DictionaryMember {
    Type           type;
    std::string    name;
    bool           required {};
    std::string    default_value;
    SourceLocation location;
};

struct Dictionary {
    std::optional<std::string>    parent;
    std::string                   name;
    std::vector<DictionaryMember> members;
    SourceLocation                location;
};

struct Enumeration {
    std::string              name;
    std::vector<std::string> values;
    SourceLocation           location;
};

struct Document {
    std::vector<Interface>   interfaces;
    std::vector<Dictionary>  dictionaries;
    std::vector<Enumeration> enumerations;
    std::vector<Typedef>     typedefs;
    std::vector<Includes>    includes;

    auto interface(std::string_view name) const noexcept -> const Interface* {
        auto found = std::ranges::find_if(interfaces, [name](const auto& value) {
            return value.name == name;
        });
        return found == interfaces.end() ? nullptr : &*found;
    }
    auto dictionary(std::string_view name) const noexcept -> const Dictionary* {
        auto found = std::ranges::find_if(dictionaries, [name](const auto& value) {
            return value.name == name;
        });
        return found == dictionaries.end() ? nullptr : &*found;
    }
    auto enumeration(std::string_view name) const noexcept -> const Enumeration* {
        auto found = std::ranges::find_if(enumerations, [name](const auto& value) {
            return value.name == name;
        });
        return found == enumerations.end() ? nullptr : &*found;
    }
};

struct GeneratedSources {
    std::string filesystem;
    std::string metadata;
};

struct MemberSelection {
    std::string                        owner;
    std::string                        signature;
    std::string                        cpp_name;
    std::map<std::string, std::string> arguments;
    std::string                        result;
};
struct GenerationRequest {
    std::string                                      module;
    std::string                                      partition;
    std::string                                      cpp_namespace;
    std::string                                      source;
    std::string                                      metadata_partition;
    bool                                             fallible {};
    bool                                             legacy_numbers {};
    std::vector<std::string>                         interfaces;
    std::vector<MemberSelection>                     members;
    std::vector<std::pair<std::string, std::string>> constants;
    std::map<std::string, std::string>               dictionary_aliases;
    std::map<std::string, std::string>               getters;
    std::string                                      compatibility_source;
    std::vector<std::string>                         opaque_dependencies;
    std::vector<std::string>                         external_interfaces;
    std::map<std::string, std::string>               shared_types;
};
enum class BindingType
{
    Void,
    Scalar,
    IntegerNumber,
    String,
    Object,
    Promise,
    Enumeration,
    Dictionary,
    Buffer,
    Sequence,
    Record,
    Union,
    Undefined,
    Optional
};
struct ResolvedType {
    BindingType               kind { BindingType::Scalar };
    std::string               cpp;
    std::string               raw;
    bool                      nullable {};
    std::vector<ResolvedType> children;
    std::string               name;
    bool                      enforce_range {};
};
struct ResolvedArgument {
    std::string  name;
    ResolvedType type;
    std::string  default_value;
    std::string  projected_field;
};
struct ResolvedMember {
    std::string                   owner;
    std::string                   name;
    std::string                   cpp_name;
    std::string                   identity;
    ResolvedType                  result;
    std::vector<ResolvedArgument> arguments;
    std::vector<std::string>      exposures;
    bool                          getter {};
};
struct ResolvedInterface {
    std::string                 name;
    bool                        namespace_ {};
    std::vector<ResolvedMember> members;
    std::vector<Constant>       constants;
};
struct ResolvedDictionary {
    std::string name;
    struct Member {
        ResolvedType   type;
        std::string    name;
        bool           required {};
        std::string    default_value;
        SourceLocation location;
    };
    std::vector<Member> members;
};
struct SourceOperation {
    std::string              owner, name, result;
    std::vector<std::string> exposures;
};
struct ResolvedBindings {
    GenerationRequest               request;
    std::vector<ResolvedInterface>  interfaces;
    std::vector<ResolvedDictionary> dictionaries;
    std::vector<Enumeration>        enumerations;
    std::vector<std::string>        opaque_types;
    std::vector<std::string>        source_interfaces, source_dictionaries, source_enumerations,
        dedicated_worker_interfaces;
    std::vector<SourceOperation> source_operations;
};
enum class GeneratedFileKind
{
    Bindings,
    Metadata
};
struct GeneratedFile {
    std::string       name;
    std::string       content;
    GeneratedFileKind kind {};
};
auto parse_request(std::string_view source) -> std::expected<GenerationRequest, Error>;
auto merge(Document& document, Document input) -> std::expected<void, Error>;
auto resolve(const Document& document, GenerationRequest request)
    -> std::expected<ResolvedBindings, Error>;
auto generate(const ResolvedBindings& bindings) -> std::expected<std::vector<GeneratedFile>, Error>;

auto parse(std::string_view source, std::string_view source_name = {})
    -> std::expected<Document, Error>;
auto dependency_closure(const Document& document, std::vector<std::string> roots)
    -> std::expected<std::vector<std::string>, Error>;
auto generate(const Document& document) -> std::expected<GeneratedSources, Error>;

} // namespace wasmto::webidl

namespace
{

using wasmto::webidl::Argument;
using wasmto::webidl::Attribute;
using wasmto::webidl::Dictionary;
using wasmto::webidl::DictionaryMember;
using wasmto::webidl::Document;
using wasmto::webidl::Enumeration;
using wasmto::webidl::Error;
using wasmto::webidl::Interface;
using wasmto::webidl::Iterable;
using wasmto::webidl::Operation;
using wasmto::webidl::Type;
using wasmto::webidl::Typedef;
using wasmto::webidl::Includes;
using wasmto::webidl::Constant;

enum class TokenKind
{
    Identifier,
    Number,
    String,
    Punctuation,
    End
};

struct Token {
    TokenKind   kind { TokenKind::End };
    std::string text;
    std::size_t offset {};
};

auto lex(std::string_view source) -> std::expected<std::vector<Token>, Error> {
    auto result = std::vector<Token> {};
    for (auto index = std::size_t {}; index < source.size();) {
        auto character = static_cast<unsigned char>(source[index]);
        if (std::isspace(character)) {
            ++index;
            continue;
        }
        if (index + 1 < source.size() && source[index] == '/' && source[index + 1] == '/') {
            auto end = source.find('\n', index + 2);
            index    = end == std::string_view::npos ? source.size() : end + 1;
            continue;
        }
        if (index + 1 < source.size() && source[index] == '/' && source[index + 1] == '*') {
            auto end = source.find("*/", index + 2);
            if (end == std::string_view::npos)
                return std::unexpected(Error { index, "unterminated WebIDL comment" });
            index = end + 2;
            continue;
        }
        if (std::isalpha(character) || source[index] == '_') {
            auto end = index + 1;
            while (end < source.size()) {
                auto value = static_cast<unsigned char>(source[end]);
                if (! std::isalnum(value) && source[end] != '_' && source[end] != '-') break;
                ++end;
            }
            result.push_back(Token {
                TokenKind::Identifier,
                std::string(source.substr(index, end - index)),
                index,
            });
            index = end;
            continue;
        }
        if (std::isdigit(character) || source[index] == '-') {
            auto end = index + 1;
            while (end < source.size() &&
                   (std::isalnum(static_cast<unsigned char>(source[end])) || source[end] == '.' ||
                    source[end] == '+' || source[end] == '-'))
                ++end;
            result.push_back(
                Token { TokenKind::Number, std::string(source.substr(index, end - index)), index });
            index = end;
            continue;
        }
        if (source[index] == '"') {
            auto end = index + 1;
            while (end < source.size() && source[end] != '"') {
                if (source[end] == '\\') ++end;
                ++end;
            }
            if (end == source.size())
                return std::unexpected(Error { index, "unterminated WebIDL string" });
            result.push_back(Token {
                TokenKind::String,
                std::string(source.substr(index + 1, end - index - 1)),
                index,
            });
            index = end + 1;
            continue;
        }
        if (std::string_view("[](){},;:=<>?").find(source[index]) != std::string_view::npos) {
            result.push_back(Token {
                TokenKind::Punctuation,
                std::string(1, source[index]),
                index,
            });
            ++index;
            continue;
        }
        return std::unexpected(Error { index, "unsupported character in WebIDL input" });
    }
    result.push_back(Token { TokenKind::End, {}, source.size() });
    return result;
}

struct ExtendedAttributes {
    bool                     secure_context {};
    std::vector<std::string> exposures;
    std::vector<std::string> names;
};

class Parser {
public:
    explicit Parser(std::vector<Token> tokens, std::string_view source)
        : tokens_(std::move(tokens)), source_(source) {}

    auto document() -> std::expected<Document, Error> {
        auto result = Document {};
        while (! at_end()) {
            auto declaration_location = location();
            auto attributes           = extended_attributes();
            if (! attributes) return std::unexpected(attributes.error());
            auto partial = take("partial");
            if (take("typedef")) {
                auto value = type();
                if (! value) return std::unexpected(value.error());
                auto name = identifier();
                if (! name) return std::unexpected(name.error());
                if (! take(";")) return fail("expected typedef terminator");
                if (std::ranges::any_of(result.typedefs, [&](auto& old) {
                        return old.name == *name;
                    }))
                    return fail("duplicate typedef");
                result.typedefs.push_back(
                    Typedef { std::move(*name), std::move(*value), declaration_location });
                continue;
            }
            auto namespace_ = take("namespace");
            if (namespace_ || take("interface")) {
                auto mixin = take("mixin");
                auto value = parse_interface(*attributes);
                if (value) value->mixin = mixin;
                if (value) value->namespace_ = namespace_;
                if (! value) return std::unexpected(value.error());
                auto merged = merge_interface(result, std::move(*value), partial);
                if (! merged) return std::unexpected(merged.error());
                continue;
            }
            if (partial) return fail("partial is only supported for interfaces");
            if (take("dictionary")) {
                auto value = parse_dictionary();
                if (! value) return std::unexpected(value.error());
                if (result.dictionary(value->name) != nullptr)
                    return fail("duplicate WebIDL dictionary");
                result.dictionaries.push_back(std::move(*value));
                continue;
            }
            if (take("enum")) {
                auto value = parse_enumeration();
                if (! value) return std::unexpected(value.error());
                if (result.enumeration(value->name) != nullptr)
                    return fail("duplicate WebIDL enum");
                result.enumerations.push_back(std::move(*value));
                continue;
            }
            if (token().kind == TokenKind::Identifier && tokens_[index_ + 1].text == "includes") {
                auto owner = identifier();
                take("includes");
                auto mixin = identifier();
                if (! mixin) return std::unexpected(mixin.error());
                if (! take(";")) return fail("expected includes terminator");
                result.includes.push_back(
                    Includes { std::move(*owner), std::move(*mixin), declaration_location });
                continue;
            }
            return fail("unsupported WebIDL declaration");
        }
        if (result.interfaces.empty() && result.typedefs.empty() && result.dictionaries.empty() &&
            result.enumerations.empty())
            return fail("WebIDL input contains no declarations");
        return result;
    }

private:
    std::vector<Token> tokens_;
    std::size_t        index_ {};
    std::string        source_;
    auto location() const -> wasmto::webidl::SourceLocation { return { source_, token().offset }; }

    auto token() const noexcept -> const Token& { return tokens_[index_]; }
    auto at_end() const noexcept -> bool { return token().kind == TokenKind::End; }
    auto fail(std::string message) const -> std::unexpected<Error> {
        return std::unexpected(Error { token().offset, std::move(message), source_ });
    }
    auto take(std::string_view value) -> bool {
        if (token().text != value) return false;
        ++index_;
        return true;
    }
    auto require(std::string_view value) -> std::expected<void, Error> {
        if (! take(value))
            return std::unexpected(Error {
                token().offset,
                "expected '" + std::string(value) + "'",
            });
        return {};
    }
    auto identifier() -> std::expected<std::string, Error> {
        if (token().kind != TokenKind::Identifier) return fail("expected a WebIDL identifier");
        return tokens_[index_++].text;
    }
    auto extended_attributes() -> std::expected<ExtendedAttributes, Error> {
        auto result = ExtendedAttributes {};
        if (! take("[")) return result;
        while (! take("]")) {
            auto name = identifier();
            if (! name) return std::unexpected(name.error());
            result.names.push_back(*name);
            if (*name == "SecureContext") result.secure_context = true;
            if (take("=")) {
                auto parenthesized = take("(");
                do {
                    auto value = identifier();
                    if (! value) return std::unexpected(value.error());
                    if (*name == "Exposed") result.exposures.push_back(std::move(*value));
                } while (take(","));
                if (parenthesized) {
                    auto close = require(")");
                    if (! close) return std::unexpected(close.error());
                }
            }
            if (! take(",") && token().text != "]")
                return fail("unsupported WebIDL extended attribute");
        }
        return result;
    }
    auto type() -> std::expected<Type, Error> {
        auto type_location = location();
        auto attrs         = extended_attributes();
        if (! attrs) return std::unexpected(attrs.error());
        auto result     = Type {};
        result.location = type_location;
        if (take("(")) {
            result.name = "union";
            do {
                auto value = type();
                if (! value) return std::unexpected(value.error());
                result.arguments.push_back(std::move(*value));
            } while (take("or"));
            if (! take(")")) return fail("unterminated union type");
        } else {
            auto name = identifier();
            if (! name) return std::unexpected(name.error());
            result.name = std::move(*name);
            if (result.name == "unsigned" || result.name == "unrestricted") {
                auto next = identifier();
                if (! next) return std::unexpected(next.error());
                result.name += " " + *next;
            }
            if ((result.name == "long" || result.name == "unsigned long") && take("long"))
                result.name += " long";
            if (take("<")) {
                do {
                    auto argument = type();
                    if (! argument) return std::unexpected(argument.error());
                    result.arguments.push_back(std::move(*argument));
                } while (take(","));
                if (! take(">")) return fail("unterminated generic type");
            }
        }
        result.nullable   = take("?");
        result.attributes = std::move(attrs->names);
        return result;
    }
    auto default_value(std::string_view terminator) -> std::string {
        auto result = std::string {};
        auto depth  = std::size_t {};
        while (! at_end()) {
            if (depth == 0 && (token().text == terminator || token().text == ",")) break;
            if (token().text == "{" || token().text == "(" || token().text == "[") ++depth;
            if (token().text == "}" || token().text == ")" || token().text == "]") {
                if (depth == 0) break;
                --depth;
            }
            if (token().kind == TokenKind::String) result += '"';
            result += token().text;
            if (token().kind == TokenKind::String) result += '"';
            ++index_;
        }
        return result;
    }
    auto arguments() -> std::expected<std::vector<Argument>, Error> {
        auto result = std::vector<Argument> {};
        auto open   = require("(");
        if (! open) return std::unexpected(open.error());
        if (take(")")) return result;
        do {
            auto optional   = take("optional");
            auto value_type = type();
            if (! value_type) return std::unexpected(value_type.error());
            auto name = identifier();
            if (! name) return std::unexpected(name.error());
            auto value = std::string {};
            if (take("=")) value = default_value(")");
            result.push_back(Argument {
                .type          = std::move(*value_type),
                .name          = std::move(*name),
                .optional      = optional,
                .default_value = std::move(value),
                .location      = value_type->location,
            });
        } while (take(","));
        auto close = require(")");
        if (! close) return std::unexpected(close.error());
        return result;
    }
    auto parse_interface(const ExtendedAttributes& extended) -> std::expected<Interface, Error> {
        auto declaration_location = location();
        auto name                 = identifier();
        if (! name) return std::unexpected(name.error());
        auto value = Interface {
            .name                = std::move(*name),
            .secure_context      = extended.secure_context,
            .exposures           = extended.exposures,
            .location            = declaration_location,
            .extended_attributes = extended.names,
        };
        if (take(":")) {
            auto parent = identifier();
            if (! parent) return std::unexpected(parent.error());
            value.parent = std::move(*parent);
        }
        auto open = require("{");
        if (! open) return std::unexpected(open.error());
        while (! take("}")) {
            auto member_location   = location();
            auto member_attributes = extended_attributes();
            if (! member_attributes) return std::unexpected(member_attributes.error());
            auto exposures = member_attributes->exposures.empty() ? extended.exposures
                                                                  : member_attributes->exposures;
            if (take("const")) {
                auto type_value = type();
                if (! type_value) return std::unexpected(type_value.error());
                auto name_value = identifier();
                if (! name_value) return std::unexpected(name_value.error());
                if (! take("=")) return fail("constant requires a value");
                auto literal = default_value(";");
                if (literal.empty() || ! take(";")) return fail("invalid constant");
                value.constants.push_back(Constant { std::move(*type_value),
                                                     std::move(*name_value),
                                                     std::move(literal),
                                                     member_location });
                continue;
            }
            if (take("constructor")) {
                auto args = arguments();
                if (! args) return std::unexpected(args.error());
                if (! take(";")) return fail("invalid constructor");
                value.operations.push_back(Operation { Type { value.name },
                                                       "constructor",
                                                       std::move(*args),
                                                       std::move(exposures),
                                                       member_location,
                                                       member_attributes->names });
                continue;
            }
            auto readonly = take("readonly");
            if (take("setlike")) {
                if (! readonly || value.setlike) return fail("unsupported or duplicate setlike");
                if (! take("<")) return fail("expected setlike type");
                auto item = type();
                if (! item) return std::unexpected(item.error());
                if (! take(">") || ! take(";")) return fail("invalid setlike declaration");
                value.setlike = std::move(*item);
                continue;
            }
            if (take("attribute")) {
                auto value_type = type();
                if (! value_type) return std::unexpected(value_type.error());
                auto attribute_name = identifier();
                if (! attribute_name) return std::unexpected(attribute_name.error());
                auto end = require(";");
                if (! end) return std::unexpected(end.error());
                value.attributes.push_back(Attribute {
                    .type                = std::move(*value_type),
                    .name                = std::move(*attribute_name),
                    .readonly            = readonly,
                    .exposures           = std::move(exposures),
                    .location            = member_location,
                    .extended_attributes = member_attributes->names,
                });
                continue;
            }
            if (readonly) return fail("readonly is only supported on attributes");
            auto asynchronous = take("async");
            if (take("iterable")) {
                if (value.iterable) return fail("duplicate WebIDL iterable");
                auto iterable = Iterable {
                    .asynchronous        = asynchronous,
                    .exposures           = std::move(exposures),
                    .location            = member_location,
                    .extended_attributes = member_attributes->names,
                };
                auto begin = require("<");
                if (! begin) return std::unexpected(begin.error());
                do {
                    auto iterable_type = type();
                    if (! iterable_type) return std::unexpected(iterable_type.error());
                    iterable.types.push_back(std::move(*iterable_type));
                } while (take(","));
                auto close = require(">");
                if (! close) return std::unexpected(close.error());
                auto end = require(";");
                if (! end) return std::unexpected(end.error());
                value.iterable = std::move(iterable);
                continue;
            }
            if (asynchronous) return fail("async is only supported for iterable");
            auto result_type = type();
            if (! result_type) return std::unexpected(result_type.error());
            auto operation_name = identifier();
            if (! operation_name) return std::unexpected(operation_name.error());
            auto operation_arguments = arguments();
            if (! operation_arguments) return std::unexpected(operation_arguments.error());
            auto end = require(";");
            if (! end) return std::unexpected(end.error());
            value.operations.push_back(Operation {
                .result              = std::move(*result_type),
                .name                = std::move(*operation_name),
                .arguments           = std::move(*operation_arguments),
                .exposures           = std::move(exposures),
                .location            = member_location,
                .extended_attributes = member_attributes->names,
            });
        }
        auto end = require(";");
        if (! end) return std::unexpected(end.error());
        return value;
    }
    auto merge_interface(Document& document, Interface value, bool partial)
        -> std::expected<void, Error> {
        auto* existing = const_cast<Interface*>(document.interface(value.name));
        if (existing == nullptr) {
            if (partial) return fail("partial interface has no primary declaration");
            document.interfaces.push_back(std::move(value));
            return {};
        }
        if (! partial) return fail("duplicate WebIDL interface");
        if (value.parent && value.parent != existing->parent)
            return fail("partial interface changes inheritance");
        existing->secure_context = existing->secure_context || value.secure_context;
        for (auto& exposure : value.exposures) {
            if (std::ranges::find(existing->exposures, exposure) == existing->exposures.end())
                existing->exposures.push_back(std::move(exposure));
        }
        existing->constants.insert(existing->constants.end(),
                                   std::make_move_iterator(value.constants.begin()),
                                   std::make_move_iterator(value.constants.end()));
        existing->attributes.insert(existing->attributes.end(),
                                    std::make_move_iterator(value.attributes.begin()),
                                    std::make_move_iterator(value.attributes.end()));
        existing->operations.insert(existing->operations.end(),
                                    std::make_move_iterator(value.operations.begin()),
                                    std::make_move_iterator(value.operations.end()));
        if (value.iterable) {
            if (existing->iterable) return fail("duplicate WebIDL iterable");
            existing->iterable = std::move(value.iterable);
        }
        return {};
    }
    auto parse_dictionary() -> std::expected<Dictionary, Error> {
        auto name = identifier();
        if (! name) return std::unexpected(name.error());
        auto value = Dictionary { .name = std::move(*name), .location = location() };
        if (take(":")) {
            auto parent = identifier();
            if (! parent) return std::unexpected(parent.error());
            value.parent = std::move(*parent);
        }
        auto open = require("{");
        if (! open) return std::unexpected(open.error());
        while (! take("}")) {
            auto member_attrs = extended_attributes();
            if (! member_attrs) return std::unexpected(member_attrs.error());
            auto required    = take("required");
            auto member_type = type();
            if (! member_type) return std::unexpected(member_type.error());
            auto member_name = identifier();
            if (! member_name) return std::unexpected(member_name.error());
            auto defaulted = std::string {};
            if (take("=")) defaulted = default_value(";");
            auto end = require(";");
            if (! end) return std::unexpected(end.error());
            value.members.push_back(DictionaryMember {
                .type          = std::move(*member_type),
                .name          = std::move(*member_name),
                .required      = required,
                .default_value = std::move(defaulted),
                .location      = member_type->location,
            });
        }
        auto end = require(";");
        if (! end) return std::unexpected(end.error());
        return value;
    }
    auto parse_enumeration() -> std::expected<Enumeration, Error> {
        auto name = identifier();
        if (! name) return std::unexpected(name.error());
        auto value = Enumeration { .name = std::move(*name), .location = location() };
        auto open  = require("{");
        if (! open) return std::unexpected(open.error());
        if (! take("}")) {
            while (true) {
                if (token().kind != TokenKind::String)
                    return fail("WebIDL enum values must be strings");
                value.values.push_back(tokens_[index_++].text);
                if (! take(",") || token().text == "}") break;
            }
            auto close = require("}");
            if (! close) return std::unexpected(close.error());
        }
        auto end = require(";");
        if (! end) return std::unexpected(end.error());
        return value;
    }
};

auto builtin_type(std::string_view name) noexcept -> bool {
    constexpr auto names = std::array {
        std::string_view("undefined"),
        std::string_view("boolean"),
        std::string_view("unsigned long long"),
        std::string_view("DOMString"),
        std::string_view("USVString"),
        std::string_view("BufferSource"),
        std::string_view("Promise"),
        std::string_view("sequence"),
        std::string_view("File"),
        std::string_view("ArrayBuffer"),
    };
    return std::ranges::find(names, name) != names.end();
}

void referenced_names(const Type& type, std::vector<std::string>& output) {
    if (! builtin_type(type.name)) output.push_back(type.name);
    for (const auto& argument : type.arguments) referenced_names(argument, output);
}

auto cpp_string(std::string_view value) -> std::string {
    auto output = std::string { "\"" };
    for (auto character : value) {
        if (character == '\\' || character == '"') output += '\\';
        output += character;
    }
    output += '"';
    return output;
}

auto contains(const std::vector<std::string>& values, std::string_view value) noexcept -> bool {
    return std::ranges::find(values, value) != values.end();
}

auto operation(const Document& document, std::string_view owner, std::string_view name)
    -> const Operation* {
    auto* interface = document.interface(owner);
    if (interface == nullptr) return nullptr;
    auto found = std::ranges::find_if(interface->operations, [name](const auto& value) {
        return value.name == name;
    });
    return found == interface->operations.end() ? nullptr : &*found;
}

auto validate_filesystem_contract(const Document& document) -> std::expected<void, Error> {
    constexpr auto interfaces = std::array {
        std::string_view("StorageManager"),
        std::string_view("FileSystemHandle"),
        std::string_view("FileSystemFileHandle"),
        std::string_view("FileSystemDirectoryHandle"),
        std::string_view("FileSystemWritableFileStream"),
        std::string_view("FileSystemSyncAccessHandle"),
    };
    for (auto name : interfaces) {
        if (document.interface(name) == nullptr)
            return std::unexpected(Error {
                0,
                "missing required WebIDL interface " + std::string(name),
            });
    }
    constexpr auto operations = std::array {
        std::pair { std::string_view("StorageManager"), std::string_view("getDirectory") },
        std::pair { std::string_view("FileSystemFileHandle"), std::string_view("getFile") },
        std::pair { std::string_view("FileSystemFileHandle"), std::string_view("createWritable") },
        std::pair { std::string_view("FileSystemFileHandle"),
                    std::string_view("createSyncAccessHandle") },
        std::pair { std::string_view("FileSystemDirectoryHandle"),
                    std::string_view("getFileHandle") },
        std::pair { std::string_view("FileSystemDirectoryHandle"),
                    std::string_view("getDirectoryHandle") },
        std::pair { std::string_view("FileSystemDirectoryHandle"),
                    std::string_view("removeEntry") },
        std::pair { std::string_view("FileSystemWritableFileStream"), std::string_view("write") },
        std::pair { std::string_view("FileSystemWritableFileStream"), std::string_view("seek") },
        std::pair { std::string_view("FileSystemWritableFileStream"),
                    std::string_view("truncate") },
        std::pair { std::string_view("FileSystemWritableFileStream"), std::string_view("close") },
        std::pair { std::string_view("FileSystemSyncAccessHandle"), std::string_view("read") },
        std::pair { std::string_view("FileSystemSyncAccessHandle"), std::string_view("write") },
        std::pair { std::string_view("FileSystemSyncAccessHandle"), std::string_view("getSize") },
        std::pair { std::string_view("FileSystemSyncAccessHandle"), std::string_view("truncate") },
        std::pair { std::string_view("FileSystemSyncAccessHandle"), std::string_view("flush") },
        std::pair { std::string_view("FileSystemSyncAccessHandle"), std::string_view("close") },
    };
    for (const auto& [owner, name] : operations) {
        if (operation(document, owner, name) == nullptr)
            return std::unexpected(Error {
                0,
                "missing required WebIDL operation " + std::string(owner) + '.' + std::string(name),
            });
    }
    auto* directory = document.interface("FileSystemDirectoryHandle");
    if (! directory->iterable || ! directory->iterable->asynchronous)
        return std::unexpected(Error { 0, "FileSystemDirectoryHandle requires async iterable" });
    auto* sync = document.interface("FileSystemSyncAccessHandle");
    if (! contains(sync->exposures, "DedicatedWorker"))
        return std::unexpected(Error {
            0,
            "FileSystemSyncAccessHandle must be exposed in DedicatedWorker",
        });
    auto* create_sync = operation(document, "FileSystemFileHandle", "createSyncAccessHandle");
    if (! contains(create_sync->exposures, "DedicatedWorker"))
        return std::unexpected(Error {
            0,
            "createSyncAccessHandle must be exposed in DedicatedWorker",
        });
    return {};
}

} // namespace

auto wasmto::webidl::parse(std::string_view source, std::string_view source_name)
    -> std::expected<Document, Error> {
    auto input = lex(source);
    if (! input) {
        auto error   = input.error();
        error.source = source_name;
        return std::unexpected(std::move(error));
    }
    return Parser(std::move(*input), source_name).document();
}

auto wasmto::webidl::dependency_closure(const Document& document, std::vector<std::string> roots)
    -> std::expected<std::vector<std::string>, Error> {
    auto result  = std::vector<std::string> {};
    auto pending = std::move(roots);
    while (! pending.empty()) {
        auto name = std::move(pending.back());
        pending.pop_back();
        if (std::ranges::find(result, name) != result.end()) continue;
        auto references = std::vector<std::string> {};
        if (auto* value = document.interface(name)) {
            if (value->parent) references.push_back(*value->parent);
            for (const auto& attribute : value->attributes)
                referenced_names(attribute.type, references);
            for (const auto& operation : value->operations) {
                referenced_names(operation.result, references);
                for (const auto& argument : operation.arguments)
                    referenced_names(argument.type, references);
            }
            if (value->iterable) {
                for (const auto& type : value->iterable->types) referenced_names(type, references);
            }
        } else if (auto* value = document.dictionary(name)) {
            for (const auto& member : value->members) referenced_names(member.type, references);
        } else if (document.enumeration(name) == nullptr) {
            return std::unexpected(Error { 0, "unknown WebIDL dependency " + name });
        }
        result.push_back(std::move(name));
        for (auto& reference : references) pending.push_back(std::move(reference));
    }
    std::ranges::sort(result);
    return result;
}

using namespace wasmto::webidl;

auto snake(std::string_view name) -> std::string {
    std::string out;
    for (std::size_t i = 0; i < name.size(); ++i) {
        auto c = static_cast<unsigned char>(name[i]);
        if (std::isupper(c) && i &&
            (std::islower(static_cast<unsigned char>(name[i - 1])) ||
             (i + 1 < name.size() && std::islower(static_cast<unsigned char>(name[i + 1])))))
            out += '_';
        out += static_cast<char>(std::tolower(c));
    }
    return out;
}
auto signature(const Operation& operation) -> std::string {
    auto out = operation.name + "(";
    for (std::size_t i = 0; i < operation.arguments.size(); ++i) {
        if (i) out += ",";
        out += operation.arguments[i].type.canonical();
    }
    return out + ")";
}
auto split(std::string_view value, char delimiter) -> std::vector<std::string> {
    std::vector<std::string> result;
    for (std::size_t start = 0;;) {
        auto end  = value.find(delimiter, start);
        auto part = value.substr(start, end == value.npos ? value.size() - start : end - start);
        while (! part.empty() && std::isspace(static_cast<unsigned char>(part.front())))
            part.remove_prefix(1);
        while (! part.empty() && std::isspace(static_cast<unsigned char>(part.back())))
            part.remove_suffix(1);
        result.emplace_back(part);
        if (end == value.npos) break;
        start = end + 1;
    }
    return result;
}
auto identifier_path(std::string_view value, char separator) -> bool {
    auto identifier = [](std::string_view name) {
        if (name.empty() ||
            ! std::isalpha(static_cast<unsigned char>(name.front())) && name.front() != '_')
            return false;
        return std::ranges::all_of(name, [](auto c) {
            return std::isalnum(static_cast<unsigned char>(c)) || c == '_';
        });
    };
    if (separator == '_') return identifier(value);
    if (value.empty()) return false;
    auto delimiter = separator == ':' ? std::string_view("::") : std::string_view(".");
    for (std::size_t start = 0;;) {
        auto end = value.find(delimiter, start);
        if (! identifier(
                value.substr(start, end == value.npos ? value.size() - start : end - start)))
            return false;
        if (end == value.npos) return true;
        start = end + delimiter.size();
    }
}
namespace wasmto::webidl
{
auto parse_request(std::string_view source) -> std::expected<GenerationRequest, Error> {
    GenerationRequest  r;
    std::istringstream lines { std::string(source) };
    std::string        line;
    std::size_t        number = 0;
    while (std::getline(lines, line)) {
        ++number;
        auto parts = split(line, '|');
        if (parts[0].empty() || parts[0].starts_with('#')) continue;
        auto bad = [&] {
            return std::unexpected(Error { number, "invalid binding request: " + line });
        };
        if (parts[0] == "interface" && parts.size() == 2)
            r.interfaces.push_back(parts[1]);
        else if (parts[0] == "constant" && parts.size() == 3)
            r.constants.emplace_back(parts[1], parts[2]);
        else if (parts[0] == "member" && parts.size() >= 3) {
            MemberSelection m { parts[1], parts[2], parts.size() > 3 ? parts[3] : "" };
            for (std::size_t i = 4; i < parts.size(); ++i) {
                auto pair = split(parts[i], '=');
                if (pair.size() != 2) return bad();
                if (pair[0] == "result")
                    m.result = pair[1];
                else if (! m.arguments.emplace(pair[0], pair[1]).second)
                    return bad();
            }
            r.members.push_back(std::move(m));
        } else if (parts.size() == 2) {
            if (parts[0] == "module")
                r.module = parts[1];
            else if (parts[0] == "partition")
                r.partition = parts[1];
            else if (parts[0] == "namespace")
                r.cpp_namespace = parts[1];
            else if (parts[0] == "source")
                r.source = parts[1];
            else if (parts[0] == "external-interface")
                r.external_interfaces.push_back(parts[1]);
            else if (parts[0] == "fallible" && (parts[1] == "true" || parts[1] == "false"))
                r.fallible = parts[1] == "true";
            else
                return bad();
        } else if (parts[0] == "shared-type" && parts.size() == 3) {
            if (! r.shared_types.emplace(parts[1], parts[2]).second) return bad();
        } else
            return bad();
    }
    if (! identifier_path(r.module, '.') || ! identifier_path(r.partition, '_') ||
        ! identifier_path(r.cpp_namespace, ':') || r.interfaces.empty())
        return std::unexpected(
            Error { 0, "binding request requires module, partition, namespace and interfaces" });
    r.metadata_partition = r.partition + "_metadata";
    return r;
}
auto merge(Document& document, Document input) -> std::expected<void, Error> {
    for (auto& value : input.interfaces) {
        if (document.interface(value.name))
            return std::unexpected(Error { 0, "duplicate interface " + value.name });
        document.interfaces.push_back(std::move(value));
    }
    for (auto& value : input.typedefs) {
        if (std::ranges::any_of(document.typedefs, [&](auto& old) {
                return old.name == value.name;
            }))
            return std::unexpected(Error { 0, "duplicate typedef " + value.name });
        document.typedefs.push_back(std::move(value));
    }
    for (auto& value : input.dictionaries) {
        if (document.dictionary(value.name))
            return std::unexpected(Error { 0, "duplicate dictionary " + value.name });
        document.dictionaries.push_back(std::move(value));
    }
    for (auto& value : input.enumerations) {
        if (document.enumeration(value.name))
            return std::unexpected(Error { 0, "duplicate enum " + value.name });
        document.enumerations.push_back(std::move(value));
    }
    for (auto& value : input.includes) document.includes.push_back(std::move(value));
    return {};
}
} // namespace wasmto::webidl
auto expand_type(const Document& document, Type type, std::set<std::string> seen = {})
    -> std::expected<Type, Error> {
    auto alias = std::ranges::find_if(document.typedefs, [&](auto& value) {
        return value.name == type.name;
    });
    if (alias != document.typedefs.end()) {
        if (! seen.insert(alias->name).second)
            return std::unexpected(Error {
                alias->location.offset, "cyclic typedef " + alias->name, alias->location.source });
        auto value = expand_type(document, alias->type, std::move(seen));
        if (! value) return value;
        value->nullable = value->nullable || type.nullable;
        value->attributes.insert(
            value->attributes.end(), type.attributes.begin(), type.attributes.end());
        return value;
    }
    for (auto& item : type.arguments) {
        auto value = expand_type(document, item, seen);
        if (! value) return value;
        item = std::move(*value);
    }
    return type;
}
auto expanded_interface(const Document&                 document,
                        std::string_view                name,
                        std::set<std::string>           seen     = {},
                        const std::vector<std::string>& external = {})
    -> std::expected<Interface, Error> {
    auto* found = document.interface(name);
    if (! found && std::ranges::find(external, name) != external.end())
        return Interface { .name = std::string(name) };
    if (! found) return std::unexpected(Error { 0, "unknown interface " + std::string(name) });
    if (! seen.insert(std::string(name)).second)
        return std::unexpected(Error { 0, "cyclic interface composition " + std::string(name) });
    auto                  result = *found;
    std::set<std::string> own_members, own_constants, own_attributes;
    for (auto& op : result.operations)
        if (! own_members.insert(signature(op)).second)
            return std::unexpected(Error {
                op.location.offset, "duplicate operation " + signature(op), op.location.source });
    for (auto& c : result.constants)
        if (! own_constants.insert(c.name).second)
            return std::unexpected(
                Error { c.location.offset, "duplicate constant " + c.name, c.location.source });
    for (auto& a : result.attributes)
        if (! own_attributes.insert(a.name).second)
            return std::unexpected(
                Error { a.location.offset, "duplicate attribute " + a.name, a.location.source });
    auto append = [&](Interface input) -> std::expected<void, Error> {
        for (auto& op : input.operations) {
            auto previous = std::ranges::find_if(result.operations, [&](auto& old) {
                return signature(old) == signature(op);
            });
            if (previous != result.operations.end())
                return std::unexpected(Error { 0, "duplicate operation " + signature(op) });
            result.operations.push_back(std::move(op));
        }
        for (auto& constant : input.constants) {
            if (std::ranges::any_of(result.constants, [&](auto& old) {
                    return old.name == constant.name;
                }))
                return std::unexpected(Error { 0, "duplicate constant " + constant.name });
            result.constants.push_back(std::move(constant));
        }
        for (auto& attribute : input.attributes) {
            if (std::ranges::any_of(result.attributes, [&](auto& old) {
                    return old.name == attribute.name;
                }))
                return std::unexpected(Error { 0, "duplicate attribute " + attribute.name });
            result.attributes.push_back(std::move(attribute));
        }
        return {};
    };
    if (found->parent) {
        auto base = expanded_interface(document, *found->parent, seen, external);
        if (! base) return base;
        auto value = append(std::move(*base));
        if (! value) return std::unexpected(value.error());
    }
    for (auto& include : document.includes)
        if (include.owner == name) {
            auto* mixin = document.interface(include.mixin);
            if (! mixin || ! mixin->mixin)
                return std::unexpected(Error { 0, "unknown mixin " + include.mixin });
            auto base = expanded_interface(document, include.mixin, seen, external);
            if (! base) return base;
            auto value = append(std::move(*base));
            if (! value) return std::unexpected(value.error());
        }
    return result;
}
auto enum_identifier(std::string value) -> std::string {
    for (auto& character : value)
        if (! std::isalnum(static_cast<unsigned char>(character)) && character != '_')
            character = '_';
    value = snake(value);
    if (! value.empty() && std::isdigit(static_cast<unsigned char>(value[0])))
        value = "Value_" + value;
    if (! value.empty())
        value[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(value[0])));
    return value;
}

class BindingResolver {
    const Document&       document_;
    ResolvedBindings      output_;
    std::set<std::string> objects_;
    std::set<std::string> dictionary_active_;
    std::set<std::string> dictionary_done_;

public:
    BindingResolver(const Document& document, GenerationRequest request): document_(document) {
        output_.request = std::move(request);
    }
    auto dictionary_members(std::string_view name, std::set<std::string> seen = {})
        -> std::expected<std::vector<DictionaryMember>, Error> {
        auto* dictionary = document_.dictionary(name);
        if (! dictionary)
            return std::unexpected(Error { 0, "unknown dictionary " + std::string(name) });
        if (! seen.insert(std::string(name)).second)
            return std::unexpected(Error { dictionary->location.offset,
                                           "cyclic dictionary " + std::string(name),
                                           dictionary->location.source });
        std::vector<DictionaryMember> members;
        if (dictionary->parent) {
            auto inherited = dictionary_members(*dictionary->parent, seen);
            if (! inherited) return std::unexpected(inherited.error());
            members = std::move(*inherited);
        }
        for (const auto& member : dictionary->members) {
            if (std::ranges::any_of(members, [&](auto& old) {
                    return old.name == member.name;
                }))
                return std::unexpected(Error { member.location.offset,
                                               "duplicate dictionary member " + member.name,
                                               member.location.source });
            members.push_back(member);
        }
        return members;
    }
    auto resolve_dictionary(const Dictionary& dictionary, const std::string& name)
        -> std::expected<void, Error> {
        if (dictionary_done_.contains(name)) return {};
        if (! dictionary_active_.insert(name).second)
            return std::unexpected(Error { dictionary.location.offset,
                                           "cyclic dictionary dependency " + name,
                                           dictionary.location.source });
        auto members = dictionary_members(dictionary.name);
        if (! members) return std::unexpected(members.error());
        ResolvedDictionary resolved { name };
        for (const auto& member : *members) {
            auto value = type(member.type, {}, true);
            if (! value) return std::unexpected(value.error());
            if (output_.request.legacy_numbers && value->kind == BindingType::IntegerNumber) {
                value->kind = BindingType::Scalar;
                value->cpp = value->raw = "double";
            }
            resolved.members.push_back({ std::move(*value),
                                         member.name,
                                         member.required,
                                         member.default_value,
                                         member.location });
        }
        dictionary_active_.erase(name);
        dictionary_done_.insert(name);
        output_.dictionaries.push_back(std::move(resolved));
        return {};
    }
    auto type(Type input, std::string_view override_type = {}, bool result = false)
        -> std::expected<ResolvedType, Error> {
        auto expanded = expand_type(document_, input);
        if (! expanded) return std::unexpected(expanded.error());
        auto         type = *expanded;
        ResolvedType value;
        value.nullable = type.nullable;
        value.name     = type.name;
        value.enforce_range =
            std::ranges::find(type.attributes, "EnforceRange") != type.attributes.end();
        auto buffer = [&](std::string cpp, std::string raw) {
            value.kind     = BindingType::Buffer;
            value.cpp      = std::move(cpp);
            value.raw      = std::move(raw);
            value.nullable = false;
        };
        auto buffer_type = [&](const auto& self, const Type& candidate) -> bool {
            if (candidate.name == "union")
                return std::ranges::all_of(candidate.arguments, [&](auto& item) {
                    return self(self, item);
                });
            return candidate.name == "ArrayBuffer" || candidate.name == "ArrayBufferView" ||
                   candidate.name == "BufferSource" ||
                   candidate.name == "AllowSharedBufferSource" ||
                   candidate.name == "Float32Array" || candidate.name == "Uint32Array" ||
                   candidate.name == "sequence" && candidate.arguments.size() == 1 &&
                       (candidate.arguments[0].name == "float" ||
                        candidate.arguments[0].name == "unrestricted float" ||
                        candidate.arguments[0].name == "unsigned long");
        };
        if (override_type == "f32" || override_type == "u32" || override_type == "bytes" ||
            override_type == "mutable-bytes") {
            if (result || ! buffer_type(buffer_type, type))
                return std::unexpected(Error {
                    input.location.offset,
                    "borrowed buffer override requires an input buffer type: " + type.canonical(),
                    input.location.source });
        }
        if (override_type == "nullable-object") {
            if (! result || ! document_.interface(type.name))
                return std::unexpected(Error { input.location.offset,
                                               "nullable-object requires an object result",
                                               input.location.source });
            type.nullable  = true;
            value.nullable = true;
            override_type  = {};
        }
        if (override_type == "f32")
            buffer("slice<f32>", "slice<f32>");
        else if (override_type == "u32")
            buffer("slice<u32>", "slice<u32>");
        else if (override_type == "bytes")
            buffer("slice<byte>", "wasmto::BorrowedBytes");
        else if (override_type == "mutable-bytes")
            buffer("mut_ref<byte[]>", "mut_ref<byte[]>");
        else if (override_type == "usize") {
            value.cpp = "usize";
            value.raw = "u32";
        } else if (! override_type.empty())
            return std::unexpected(
                Error { 0, "unknown type override " + std::string(override_type) });
        else if (type.name == "undefined" || type.name == "void") {
            value.kind = BindingType::Void;
            value.cpp  = "void";
            value.raw  = "empty";
        } else if (type.name == "boolean") {
            value.cpp = value.raw = "bool";
        } else if (type.name == "long" || type.name == "short" || type.name == "byte") {
            value.cpp = value.raw = "i32";
        } else if (type.name == "unsigned long" || type.name == "unsigned short" ||
                   type.name == "octet") {
            value.cpp = value.raw = "u32";
        } else if (type.name == "float" || type.name == "unrestricted float") {
            value.cpp = value.raw = "f32";
        } else if (type.name == "double" || type.name == "unrestricted double") {
            value.cpp = value.raw = "f64";
        } else if (type.name == "long long" || type.name == "unsigned long long") {
            if (output_.request.legacy_numbers)
                value.cpp = value.raw = "double";
            else {
                if (! output_.request.fallible)
                    return std::unexpected(Error { input.location.offset,
                                                   "64-bit Number inputs require fallible bindings",
                                                   input.location.source });
                value.kind = BindingType::IntegerNumber;
                value.cpp  = type.name == "long long" ? "i64" : "u64";
                value.raw  = "f64";
            }
        } else if (type.name == "DOMString" || type.name == "USVString") {
            value.kind = BindingType::String;
            value.cpp  = result ? "String" : "ref<str>";
            value.raw  = value.cpp;
        } else if (type.name == "any" || type.name == "object") {
            value.kind = BindingType::Object;
            value.cpp = value.raw = "JsValue";
        } else if (type.name == "Promise" && type.arguments.size() == 1) {
            auto inner = this->type(type.arguments[0], {}, true);
            if (! inner) return inner;
            value.kind = BindingType::Promise;
            value.children.push_back(*inner);
            value.cpp = "Promise<" +
                        (inner->kind == BindingType::Void
                             ? std::string(output_.request.legacy_numbers ? "JsValue" : "empty")
                             : inner->cpp) +
                        ">";
            value.raw = "Promise<JsValue>";
        } else if (type.name == "sequence" || type.name == "FrozenArray") {
            if (type.arguments.size() != 1)
                return std::unexpected(Error { 0, "sequence requires one type" });
            auto inner = this->type(type.arguments[0], {}, true);
            if (! inner) return inner;
            value.kind = BindingType::Sequence;
            value.children.push_back(*inner);
            value.cpp = "Vec<" + inner->cpp + ">";
            value.raw = "JsValue";
        } else if (type.name == "record") {
            if (type.arguments.size() != 2 ||
                (type.arguments[0].name != "DOMString" && type.arguments[0].name != "USVString"))
                return std::unexpected(Error { 0, "record requires string keys" });
            auto inner = this->type(type.arguments[1], {}, true);
            if (! inner) return inner;
            value.kind = BindingType::Record;
            value.children.push_back(*inner);
            value.cpp = "wasmto::Record<" + inner->cpp + ">";
            value.raw = "JsValue";
        } else if (type.name == "union") {
            value.kind = BindingType::Union;
            value.cpp  = "wasmto::Union<";
            for (const auto& alternative : type.arguments) {
                auto inner = this->type(alternative, {}, true);
                if (! inner) return inner;
                if (inner->kind == BindingType::Void) {
                    inner->kind = BindingType::Undefined;
                    inner->cpp  = "empty";
                    inner->raw  = "JsValue";
                }
                if (! value.children.empty()) value.cpp += ',';
                value.cpp += inner->cpp;
                value.children.push_back(std::move(*inner));
            }
            value.cpp += '>';
            value.raw = "JsValue";
        } else if (type.name == "BufferSource")
            buffer("slice<byte>", "slice<byte>");
        else if (auto* dictionary = document_.dictionary(type.name)) {
            value.kind = BindingType::Dictionary;
            value.cpp  = dictionary->name;
            value.raw  = "JsValue";
            auto alias = output_.request.dictionary_aliases.find(value.cpp);
            if (alias != output_.request.dictionary_aliases.end()) value.cpp = alias->second;
            auto resolved = resolve_dictionary(*dictionary, value.cpp);
            if (! resolved) return std::unexpected(resolved.error());
        } else if (auto* enumeration = document_.enumeration(type.name)) {
            std::set<std::string> names;
            for (const auto& item : enumeration->values)
                if (! names.insert(enum_identifier(item)).second)
                    return std::unexpected(
                        Error { enumeration->location.offset,
                                "conflicting generated enum value in " + enumeration->name,
                                enumeration->location.source });
            value.kind = BindingType::Enumeration;
            value.cpp  = enumeration->name;
            value.raw  = output_.request.legacy_numbers ? "String" : "JsValue";
            if (! std::ranges::any_of(output_.enumerations, [&](auto& old) {
                    return old.name == type.name;
                }))
                output_.enumerations.push_back(*enumeration);
        } else if (document_.interface(type.name) || type.name == "File" ||
                   type.name == "ArrayBuffer" || type.name == "AsyncIterator") {
            value.kind  = BindingType::Object;
            value.cpp   = type.name;
            value.raw   = "JsValue";
            auto shared = output_.request.shared_types.find(type.name);
            if (shared != output_.request.shared_types.end())
                value.cpp = shared->second;
            else
                objects_.insert(type.name);
        } else
            return std::unexpected(Error { input.location.offset,
                                           "unsupported selected WebIDL type " + type.canonical(),
                                           input.location.source });
        if (value.nullable) {
            if (value.kind == BindingType::Buffer || value.kind == BindingType::Void)
                return std::unexpected(
                    Error { 0, "unsupported nullable type " + type.canonical() });
            value.cpp = "Option<" + value.cpp + ">";
            if (result && (value.kind == BindingType::Object || value.kind == BindingType::String))
                value.raw = "Option<" + value.raw + ">";
            else if (result)
                value.raw = "JsValue";
        }
        return value;
    }
    auto run() -> std::expected<ResolvedBindings, Error> {
        for (auto& name : output_.request.opaque_dependencies) {
            auto dependency = type(Type { name });
            if (! dependency || dependency->kind != BindingType::Object)
                return std::unexpected(Error { 0, "invalid opaque dependency " + name });
        }
        for (auto& i : document_.interfaces) {
            output_.source_interfaces.push_back(i.name);
            bool dedicated = false;
            for (auto& op : i.operations) {
                if (output_.request.legacy_numbers)
                    output_.source_operations.push_back(
                        { i.name, op.name, op.result.canonical(), op.exposures });
                dedicated = dedicated || std::ranges::find(op.exposures, "DedicatedWorker") !=
                                             op.exposures.end();
            }
            if (dedicated) output_.dedicated_worker_interfaces.push_back(i.name);
        }
        for (auto& d : document_.dictionaries) output_.source_dictionaries.push_back(d.name);
        for (auto& e : document_.enumerations) output_.source_enumerations.push_back(e.name);
        std::set<std::string> identities, roots;

        for (auto& root : output_.request.interfaces) {
            if (! roots.insert(root).second)
                return std::unexpected(Error { 0, "duplicate selected interface " + root });
            auto expanded =
                expanded_interface(document_, root, {}, output_.request.external_interfaces);
            if (! expanded) return std::unexpected(expanded.error());
            if (expanded->setlike) {
                expanded->operations.push_back(
                    Operation { Type { "boolean" },
                                "has",
                                { Argument { *expanded->setlike, "value" } },
                                expanded->exposures });
                expanded->attributes.push_back(
                    Attribute { Type { "unsigned long" }, "size", true, expanded->exposures });
            }
            ResolvedInterface iface { root };
            iface.namespace_ = expanded->namespace_;
            for (auto& selected : output_.request.members)
                if (selected.owner == root) {
                    Operation op;
                    bool      getter  = false;
                    auto      matches = std::vector<const Operation*> {};
                    for (auto& candidate : expanded->operations)
                        if (signature(candidate) == selected.signature ||
                            candidate.name == selected.signature)
                            matches.push_back(&candidate);
                    if (matches.size() > 1)
                        return std::unexpected(
                            Error { 0, "ambiguous selected overload " + selected.signature });
                    if (matches.size() == 1)
                        op = *matches[0];
                    else {
                        auto attr = std::ranges::find_if(expanded->attributes, [&](auto& item) {
                            return item.name == selected.signature;
                        });
                        if (attr == expanded->attributes.end()) {
                            if (selected.signature == "entries()" && expanded->iterable)
                                op = Operation { Type { "AsyncIterator" },
                                                 "entries",
                                                 {},
                                                 expanded->iterable->exposures };
                            else
                                return std::unexpected(Error { 0,
                                                               "missing selected member " + root +
                                                                   "." + selected.signature });
                        } else {
                            op     = Operation { attr->type, attr->name, {}, attr->exposures };
                            getter = true;
                        }
                    }
                    auto cpp_name = selected.cpp_name.empty() ? snake(op.name) : selected.cpp_name;
                    if (op.name == "constructor" || expanded->namespace_)
                        return std::unexpected(
                            Error { op.location.offset,
                                    "unsupported selected constructor or namespace operation",
                                    op.location.source });
                    if (! identifier_path(cpp_name, '_'))
                        return std::unexpected(Error { 0, "invalid C++ member name" });
                    auto result = type(op.result, selected.result, true);
                    if (! result) return std::unexpected(result.error());
                    auto decodable = [&](const auto& self, const ResolvedType& value) -> bool {
                        if (value.kind == BindingType::Dictionary ||
                            value.kind == BindingType::Record || value.kind == BindingType::Union ||
                            value.kind == BindingType::Optional)
                            return false;
                        return std::ranges::all_of(value.children, [&](const auto& child) {
                            return self(self, child);
                        });
                    };
                    if (! decodable(decodable, *result))
                        return std::unexpected(Error { op.result.location.offset,
                                                       "unsupported selected result conversion " +
                                                           op.result.canonical(),
                                                       op.result.location.source });
                    ResolvedMember method { root,
                                            op.name,
                                            cpp_name,
                                            output_.request.partition + "_" + snake(root) + "_" +
                                                cpp_name,
                                            std::move(*result),
                                            {},
                                            op.exposures,
                                            getter };
                    if (! identities.insert(method.identity).second)
                        return std::unexpected(
                            Error { 0, "duplicate generated member " + method.identity });
                    for (auto& arg : op.arguments) {
                        auto        override   = selected.arguments.find(arg.name);
                        auto        projection = std::string {};
                        auto        input      = arg.type;
                        auto        name       = arg.name;
                        auto        defaulted  = arg.optional ? arg.default_value : std::string {};
                        std::string mapping =
                            override == selected.arguments.end() ? "" : override->second;
                        if (mapping.starts_with("flatten:")) {
                            projection       = mapping.substr(8);
                            auto* dictionary = document_.dictionary(input.name);
                            if (! dictionary)
                                return std::unexpected(
                                    Error { 0, "flatten requires a dictionary" });
                            auto field = std::ranges::find_if(dictionary->members, [&](auto& m) {
                                return m.name == projection;
                            });
                            if (field == dictionary->members.end())
                                return std::unexpected(
                                    Error { 0, "missing dictionary projection" });
                            input     = field->type;
                            name      = projection;
                            defaulted = "0";
                            mapping.clear();
                        }
                        auto resolved = type(input, mapping, false);
                        if (! resolved) return std::unexpected(resolved.error());
                        if (arg.optional && defaulted.empty()) {
                            if (output_.request.legacy_numbers || resolved->nullable)
                                defaulted =
                                    resolved->nullable || resolved->kind == BindingType::Dictionary
                                        ? "{}"
                                        : "0";
                            else {
                                ResolvedType optional { BindingType::Optional,
                                                        "Option<" + resolved->cpp + ">",
                                                        "JsValue" };
                                optional.children.push_back(std::move(*resolved));
                                resolved  = std::move(optional);
                                defaulted = "{}";
                            }
                        }
                        if (defaulted == "[]") defaulted = "{}";
                        method.arguments.push_back(
                            ResolvedArgument { name, std::move(*resolved), defaulted, projection });
                    }
                    for (auto& [arg, override] : selected.arguments)
                        if (! std::ranges::any_of(op.arguments, [&](auto& value) {
                                return value.name == arg;
                            }))
                            return std::unexpected(
                                Error { 0, "unknown overridden argument " + arg });
                    if (! output_.request.legacy_numbers)
                        output_.source_operations.push_back(
                            { root, op.name, op.result.canonical(), op.exposures });
                    if (method.result.kind == BindingType::Promise &&
                        std::ranges::any_of(method.arguments, [](auto& a) {
                            return a.type.kind == BindingType::Buffer &&
                                   a.type.raw != "slice<byte>";
                        }))
                        return std::unexpected(
                            Error { op.location.offset,
                                    "borrowed buffers require synchronous operations",
                                    op.location.source });
                    iface.members.push_back(std::move(method));
                }
            for (auto& [owner, name] : output_.request.constants)
                if (owner == root) {
                    auto found = std::ranges::find_if(expanded->constants, [&](auto& c) {
                        return c.name == name;
                    });
                    if (found == expanded->constants.end())
                        return std::unexpected(Error { 0, "missing selected constant " + name });
                    auto ct = type(found->type);
                    if (! ct || ct->raw != "u32")
                        return std::unexpected(Error { 0, "unsupported selected constant type" });
                    iface.constants.push_back(*found);
                }
            output_.interfaces.push_back(std::move(iface));
        }
        for (auto& member : output_.request.members)
            if (! std::ranges::any_of(output_.interfaces, [&](auto& i) {
                    return i.name == member.owner;
                }))
                return std::unexpected(Error { 0, "member owner is not selected" });
        for (auto& [owner, name] : output_.request.constants)
            if (! roots.contains(owner))
                return std::unexpected(Error { 0, "constant owner is not selected" });
        for (auto& name : objects_)
            if (! std::ranges::any_of(output_.interfaces, [&](auto& i) {
                    return i.name == name;
                }))
                output_.opaque_types.push_back(name);
        return std::move(output_);
    }
};
namespace wasmto::webidl
{
auto resolve(const Document& document, GenerationRequest request)
    -> std::expected<ResolvedBindings, Error> {
    return BindingResolver(document, std::move(request)).run();
}
} // namespace wasmto::webidl
auto cpp_result(const ResolvedType& type, bool fallible) -> std::string {
    auto value = type.kind == BindingType::Void ? std::string("empty") : type.cpp;
    return fallible ? "Result<" + value + ",JsError>" : type.cpp;
}
auto cpp_parameter(const ResolvedType& type) -> std::string {
    if (type.kind == BindingType::Sequence) return "slice<" + type.children[0].cpp + ">";
    return type.kind == BindingType::Object || type.kind == BindingType::Dictionary ||
                   type.kind == BindingType::Record || type.kind == BindingType::Union ||
                   type.kind == BindingType::Optional
               ? "const " + type.cpp + "&"
               : type.cpp;
}
auto base_cpp(std::string value) -> std::string {
    return value.starts_with("Option<") ? value.substr(7, value.size() - 8) : value;
}
auto lifted(const ResolvedType& type, std::string value) -> std::string {
    if (type.kind == BindingType::Object && base_cpp(type.cpp) != "JsValue")
        return base_cpp(type.cpp) + "::from_raw(" + value + ".into_raw())";
    if (type.kind == BindingType::Promise)
        return type.cpp + "::from_raw(" + value + ".into_value().into_raw())";
    if (type.kind == BindingType::Enumeration)
        return "convert_" + snake(type.cpp) + "(" + value + ".as_str())";
    if (type.cpp == "usize") return "usize(" + value + ".to_primitive())";
    return value;
}
auto type_alias_identifier(std::string value) -> std::string {
    value = enum_identifier(std::move(value));
    std::string output;
    bool        upper = false;
    for (auto character : value) {
        if (character == '_') {
            upper = true;
            continue;
        }
        output += upper ? static_cast<char>(std::toupper(static_cast<unsigned char>(character)))
                        : character;
        upper = false;
    }
    return output;
}
auto parameter_default(const ResolvedArgument& argument) -> std::string {
    const auto& type  = argument.type;
    const auto& value = argument.default_value;
    if (value.empty()) return {};
    if (value == "{}" || value == "null" || value == "[]") return "{}";
    if (type.kind == BindingType::Enumeration && value.starts_with('"'))
        return type.cpp + "::" + enum_identifier(value.substr(1, value.size() - 2));
    if (type.kind == BindingType::String) return value + "_str";
    return type.cpp + "(" + value + ")";
}
auto generate_module(const ResolvedBindings& bindings) -> std::string {
    const auto&        r = bindings.request;
    std::ostringstream out;
    out << "// clang-format off\nmodule;\n#include <rstd/macro.hpp>\n\nexport module " << r.module
        << ":" << r.partition
        << ";\nimport rstd;\nimport wasmto;\nusing namespace rstd::prelude;\nusing namespace "
           "rstd::literals;\n\nexport namespace "
        << r.cpp_namespace << " {\n";
    for (auto& name : bindings.opaque_types)
        out << "struct " << name << "Tag;\nusing " << name << " = wasmto::Handle<" << name
            << "Tag>;\n";
    for (auto& e : bindings.enumerations) {
        out << "enum class " << e.name << " {";
        for (auto& value : e.values) out << enum_identifier(value) << ',';
        out << "};\n";
    }
    out << "}\nexport namespace wasmto {\n";
    for (auto& e : bindings.enumerations) {
        auto cpp = r.cpp_namespace + "::" + e.name;
        out << "template<> struct ValueCodec<" << cpp << "> {\nstatic auto encode(" << cpp
            << " value)->Result<JsValue,JsError>{\nswitch(value){\n";
        for (auto& value : e.values)
            out << "case " << cpp << "::" << enum_identifier(value) << ":return Ok(JsValue::string("
                << cpp_string(value) << "_str));\n";
        out << "}return Err(JsError(JsValue::error(\"Unknown WebIDL enum value\"_str)));}\nstatic "
               "auto decode(JsValue value)->Result<"
            << cpp << ",JsError>{auto text=value.as_string();\nif(text.is_some()){\n";
        for (auto& value : e.values)
            out << "if(text->as_str()==" << cpp_string(value) << "_str)return Ok(" << cpp
                << "::" << enum_identifier(value) << ");\n";
        out << "}return Err(JsError(JsValue::error(\"Unknown WebIDL enum value\"_str)));}\n};\n";
    }
    out << "}\nexport namespace " << r.cpp_namespace << " {\n";
    for (auto& e : bindings.enumerations)
        out << "inline auto convert_" << snake(e.name) << "(ref<str> value)->" << e.name
            << " {return wasmto::decode_js_value<" << e.name
            << ">(JsValue::string(value)).unwrap();}\n";
    for (auto& d : bindings.dictionaries) out << "class " << d.name << ";\n";
    for (auto& [alias, name] : r.dictionary_aliases)
        out << "using " << alias << "=" << name << ";\n";
    for (auto& i : bindings.interfaces)
        out << "class " << i.name << ";\nstruct " << i.name << "Tag;\n";
    out << "namespace " << r.partition << "_abi {\n#if RSTD_ARCH_WASM32 && RSTD_OS_UNKNOWN\n";
    for (auto& i : bindings.interfaces)
        for (auto& m : i.members) {
            out << "[[pmacro::attr(\"wasmto::bindgen\", import, method, "
                << (m.getter ? "getter, " : "") << "js_name(" << cpp_string(m.name) << "))]]\nauto "
                << m.identity << "(JsValue receiver";
            for (auto& a : m.arguments)
                out << "," << (a.projected_field.empty() ? a.type.raw : "JsValue") << " " << a.name;
            out << ")->"
                << (r.fallible ? "Result<" + m.result.raw + ",JsError>"
                               : (m.result.kind == BindingType::Void ? "void" : m.result.raw))
                << ";\n";
        }
    out << "#endif\n}\n";
    for (auto& i : bindings.interfaces) {
        out << "class " << i.name << " {\npublic:\n";
        if (! i.namespace_)
            out << "explicit " << i.name << "(JsValue value):value_(rstd::move(value)){}\nexplicit "
                << i.name << "(wasmto::Handle<" << i.name
                << "Tag> value):value_(value.into_value()){}\nstatic auto from_raw(u32 value)->"
                << i.name << " {return " << i.name
                << "(JsValue::from_raw(value));}\nauto raw()const->u32{return value_.raw();}\nauto "
                   "value()const->const JsValue&{return value_;}\nauto "
                   "into_value()->JsValue{return rstd::move(value_);}\n";
        for (auto& c : i.constants)
            out << "inline static constexpr u32 " << c.name << "=u32(" << c.value << ");\n";
        for (auto& m : i.members) {
            out << "auto " << m.cpp_name << "(";
            for (std::size_t j = 0; j < m.arguments.size(); ++j) {
                if (j) out << ',';
                out << cpp_parameter(m.arguments[j].type) << " " << m.arguments[j].name;
            }
            out << ")const->" << cpp_result(m.result, r.fallible) << ";\n";
        }
        if (! i.namespace_) out << "private:\nJsValue value_;\n";
        out << "};\n";
    }
    for (auto& d : bindings.dictionaries) {
        out << "class " << d.name << " {\npublic:\n";
        for (auto& m : d.members) {
            auto name = snake(m.name);
            if (m.type.kind == BindingType::Union || m.type.kind == BindingType::Record ||
                m.type.kind == BindingType::Sequence)
                out << "using " << type_alias_identifier(m.name) << "=" << m.type.cpp << ";\n";
            auto getter      = r.getters.find(m.name);
            auto getter_name = getter == r.getters.end() ? name + "_value" : getter->second;
            out << (r.legacy_numbers ? "constexpr " : "") << "auto " << name << "(" << m.type.cpp
                << " value)->" << d.name << "& {" << name
                << "_=" << (r.legacy_numbers ? "rstd::move(value)" : "Some(rstd::move(value))")
                << ";return *this;}\n";
            if (m.type.kind == BindingType::String)
                out << "auto " << name << "(ref<str> value)->" << d.name << "& {return " << name
                    << "(String::make(value));}\n";
            out << (r.legacy_numbers ? "constexpr " : "") << "auto " << getter_name << "()const->"
                << (r.legacy_numbers ? m.type.cpp : "const Option<" + m.type.cpp + ">&")
                << " {return " << name << "_;}\n";
        }
        out << "auto try_to_value()const->Result<JsValue,JsError> {auto "
               "output=JsValue::object();\n";
        for (auto& m : d.members) {
            auto name = snake(m.name);
            if (! r.legacy_numbers) {
                if (m.required)
                    out << "if(" << name << "_.is_none())return Err(JsError(JsValue::error("
                        << cpp_string("Missing required field " + d.name + "." + m.name)
                        << "_str)));\n";
                out << "if(" << name << "_.is_some()){\n";
            }
            out << "auto encoded_" << name << "=wasmto::encode_js_value("
                << (r.legacy_numbers ? "" : "*") << name << "_);\nif(encoded_" << name
                << ".is_err())return Err(rstd::move(encoded_" << name
                << ").unwrap_err());\noutput.set_property(" << cpp_string(m.name)
                << "_str,*encoded_" << name << ");\n";
            if (! r.legacy_numbers) out << "}\n";
        }
        out << "return Ok(rstd::move(output));}\n";
        if (r.legacy_numbers)
            out << "auto to_value()const->JsValue {return try_to_value().unwrap();}\n";
        out << "private:\n";
        for (auto& m : d.members) {
            out << (r.legacy_numbers ? m.type.cpp : "Option<" + m.type.cpp + ">") << " "
                << snake(m.name) << "_{";
            if (r.legacy_numbers) out << (m.default_value.empty() ? "0" : m.default_value);
            out << "};\n";
        }
        out << "};\n";
    }
    out << "#if RSTD_ARCH_WASM32 && RSTD_OS_UNKNOWN\n";
    for (auto& i : bindings.interfaces)
        for (auto& m : i.members) {
            out << "inline auto " << i.name << "::" << m.cpp_name << "(";
            for (std::size_t j = 0; j < m.arguments.size(); ++j) {
                if (j) out << ',';
                const auto& a = m.arguments[j];
                out << cpp_parameter(a.type) << " " << a.name;
                if (! a.default_value.empty()) out << '=' << parameter_default(a);
            }
            out << ")const->" << cpp_result(m.result, r.fallible) << " {\n";
            for (auto& a : m.arguments) {
                if (! a.projected_field.empty())
                    out << "auto arg_" << a.name << "=JsValue::object();arg_" << a.name
                        << ".set_property(" << cpp_string(a.projected_field)
                        << "_str,JsValue::number(f64(" << a.name << ")));\n";
                else if (a.type.kind == BindingType::IntegerNumber)
                    out << "auto arg_" << a.name << "=wasmto::abi::safe_number(" << a.name
                        << ");if(arg_" << a.name << ".is_err())return Err(rstd::move(arg_" << a.name
                        << ").unwrap_err());\n";
                else if (a.type.kind == BindingType::Dictionary ||
                         a.type.kind == BindingType::Enumeration ||
                         a.type.kind == BindingType::Sequence ||
                         a.type.kind == BindingType::Record || a.type.kind == BindingType::Union ||
                         a.type.kind == BindingType::Optional) {
                    out << "auto arg_" << a.name << "=";
                    if (a.type.kind == BindingType::Sequence)
                        out << "wasmto::encode_js_sequence(" << a.name << ")";
                    else if (a.type.kind == BindingType::Optional)
                        out << a.name
                            << ".is_none()?Result<JsValue,JsError>(Ok(JsValue::undefined())):"
                               "wasmto::encode_js_value(*"
                            << a.name << ")";
                    else
                        out << "wasmto::encode_js_value(" << a.name << ")";
                    out << ";if(arg_" << a.name << ".is_err())"
                        << (r.fallible ? "return Err(rstd::move(arg_" + a.name + ").unwrap_err());"
                                       : "rstd::panic{\"WebIDL value conversion failed\"};")
                        << "\n";
                }
            }
            out << (m.result.kind == BindingType::Void && ! r.fallible ? "" : "auto result=")
                << r.partition << "_abi::" << m.identity << "(value_";
            for (auto& a : m.arguments) {
                out << ',';
                if (! a.projected_field.empty())
                    out << "arg_" << a.name;
                else if (a.type.kind == BindingType::IntegerNumber ||
                         a.type.kind == BindingType::Dictionary ||
                         a.type.kind == BindingType::Enumeration ||
                         a.type.kind == BindingType::Sequence ||
                         a.type.kind == BindingType::Record || a.type.kind == BindingType::Union ||
                         a.type.kind == BindingType::Optional)
                    out << "*arg_" << a.name;
                else if (a.type.kind == BindingType::Object) {
                    if (a.type.nullable)
                        out << a.name << ".is_some()?" << a.name << "->value():JsValue::null()";
                    else
                        out << a.name << (a.type.cpp == "JsValue" ? "" : ".value()");
                } else if (a.type.raw == "wasmto::BorrowedBytes")
                    out << "wasmto::BorrowedBytes(" << a.name << ")";
                else
                    out << a.name;
            }
            out << ");\n";
            if (r.fallible)
                out << "if(result.is_err())return Err(rstd::move(result).unwrap_err());\n";
            auto value = r.fallible ? std::string("rstd::move(result).unwrap()")
                                    : std::string("rstd::move(result)");
            if (m.result.kind == BindingType::Void) {
                if (r.fallible) out << "return Ok(empty{});\n";
            } else if (m.result.raw == "JsValue" && m.result.kind != BindingType::Promise) {
                out << "return wasmto::decode_js_value<" << m.result.cpp << ">(" << value << ")"
                    << (r.fallible ? ";\n" : ".unwrap();\n");
            } else if (m.result.kind == BindingType::IntegerNumber) {
                out << "return wasmto::decode_js_value<" << m.result.cpp << ">(JsValue::number("
                    << value << "));\n";
            } else if (m.result.nullable) {
                out << "auto value=" << value << ";\n";
                if (r.fallible)
                    out << "if(value.is_none())return Ok(" << m.result.cpp << "{});return Ok(Some("
                        << lifted(m.result, "rstd::move(*value)") << "));\n";
                else
                    out << "if(value.is_none())return None();return Some("
                        << lifted(m.result, "rstd::move(*value)") << ");\n";
            } else {
                out << "return " << (r.fallible ? "Ok(" : "") << lifted(m.result, value)
                    << (r.fallible ? ")" : "") << ";\n";
            }
            out << "}\n";
        }
    out << r.compatibility_source << "\n#endif\n}\n";
    out << "export namespace rstd {\n";
    for (const auto& interface : bindings.interfaces) {
        if (interface.namespace_) continue;
        auto type = "::" + r.cpp_namespace + "::" + interface.name;
        out << "template<> struct Impl<wasmto::Abi," << type << ">:wasmto::abi::Handle<" << type
            << ",wasmto::abi::Kind::JsValue>{};\n";
    }
    out << "}\n// clang-format on\n";
    return out.str();
}
auto module_metadata(const ResolvedBindings& b) -> std::string {
    std::ostringstream out;
    auto&              r = b.request;
    out << "// clang-format off\nexport module " << r.module << ":" << r.metadata_partition
        << ";\nimport rstd.core;\nusing namespace rstd::literals;\nexport namespace "
        << r.cpp_namespace << "::" << r.metadata_partition
        << " {\ninline constexpr auto source=" << cpp_string(r.source)
        << "_str;\nstruct Operation{rstd::ref<rstd::str> owner,name,result,exposure;};\n";
    auto names = [&](std::string_view name, const auto& values) {
        out << "inline constexpr auto " << name << "=rstd::array<rstd::ref<rstd::str>,"
            << values.size() << ">{\n";
        for (auto& value : values) out << cpp_string(value) << "_str,\n";
        out << "};\n";
    };
    names("interfaces", b.source_interfaces);
    names("dictionaries", b.source_dictionaries);
    names("enumerations", b.source_enumerations);
    names("dedicated_worker_interfaces", b.dedicated_worker_interfaces);
    out << "inline constexpr auto operations=rstd::array<Operation," << b.source_operations.size()
        << ">{\n";
    for (auto& m : b.source_operations) {
        std::string exposures;
        for (auto& e : m.exposures) {
            if (! exposures.empty()) exposures += ",";
            exposures += e;
        }
        out << "Operation{" << cpp_string(m.owner) << "_str," << cpp_string(m.name) << "_str,"
            << cpp_string(m.result) << "_str," << cpp_string(exposures) << "_str},\n";
    }
    out << "};\n}\n// clang-format on\n";
    return out.str();
}
namespace wasmto::webidl
{
auto generate(const ResolvedBindings& bindings)
    -> std::expected<std::vector<GeneratedFile>, Error> {
    if (bindings.request.partition.empty())
        return std::unexpected(Error { 0, "missing module partition" });
    return std::vector<GeneratedFile> { { bindings.request.partition + ".cppm",
                                          generate_module(bindings),
                                          GeneratedFileKind::Bindings },
                                        { bindings.request.metadata_partition + ".cppm",
                                          module_metadata(bindings),
                                          GeneratedFileKind::Metadata } };
}
} // namespace wasmto::webidl
auto filesystem_request(const Document& document) -> GenerationRequest {
    GenerationRequest r;
    r.module             = "wasmto.web";
    r.partition          = "filesystem";
    r.cpp_namespace      = "wasmto::web";
    r.source             = "https://fs.spec.whatwg.org/";
    r.metadata_partition = "webidl";
    r.legacy_numbers     = true;
    r.dictionary_aliases = { { "FileSystemGetFileOptions", "FileSystemGetHandleOptions" },
                             { "FileSystemGetDirectoryOptions", "FileSystemGetHandleOptions" } };
    r.getters            = { { "create", "creates" },
                             { "recursive", "recurses" },
                             { "keepExistingData", "keeps_existing_data" } };
    for (auto& i : document.interfaces) {
        r.interfaces.push_back(i.name);
        for (auto& op : i.operations) {
            MemberSelection m { i.name, signature(op) };
            if (i.name == "FileSystemSyncAccessHandle" &&
                (op.name == "read" || op.name == "write")) {
                m.arguments["options"] = "flatten:at";
                m.result               = "usize";
                if (op.name == "read") m.arguments["buffer"] = "mutable-bytes";
            }
            r.members.push_back(std::move(m));
        }
        for (auto& a : i.attributes) r.members.push_back(MemberSelection { i.name, a.name });
        if (i.iterable) r.members.push_back(MemberSelection { i.name, "entries()" });
    }
    r.shared_types["ArrayBuffer"] = "wasmto::ArrayBuffer";
    r.opaque_dependencies         = { "ArrayBuffer" };
    r.compatibility_source        = R"cpp(
namespace filesystem_abi {
extern "C" [[clang::import_module("wasmto"),clang::import_name("__wasmto_runtime_storage_manager")]] auto storage_manager()->rstd::uint32_t;
extern "C" [[clang::import_module("wasmto"),clang::import_name("__wasmto_runtime_file_array_buffer")]] auto file_array_buffer(rstd::uint32_t)->rstd::uint32_t;
}
inline auto storage_manager()->StorageManager{return StorageManager::from_raw(u32(filesystem_abi::storage_manager()));}
inline auto get_directory(const StorageManager& storage)->Promise<FileSystemDirectoryHandle>{return storage.get_directory();}
inline auto array_buffer(const File& file)->Promise<ArrayBuffer>{return Promise<ArrayBuffer>::from_raw(u32(filesystem_abi::file_array_buffer(file.raw().to_primitive())));}
)cpp";
    return r;
}
auto wasmto::webidl::generate(const Document& document) -> std::expected<GeneratedSources, Error> {
    auto valid = validate_filesystem_contract(document);
    if (! valid) return std::unexpected(valid.error());
    auto resolved = resolve(document, filesystem_request(document));
    if (! resolved) return std::unexpected(resolved.error());
    auto files = generate(*resolved);
    if (! files) return std::unexpected(files.error());
    return GeneratedSources { std::move((*files)[0].content), std::move((*files)[1].content) };
}
