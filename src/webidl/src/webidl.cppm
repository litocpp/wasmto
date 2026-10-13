module;

#include <algorithm>
#include <array>
#include <cctype>
#include <expected>
#include <iterator>
#include <optional>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

export module wasmto.webidl.core;

export namespace wasmto::webidl
{

struct Error {
    std::size_t offset {};
    std::string message;
};

struct Type {
    std::string       name;
    std::vector<Type> arguments;
    bool              nullable {};

    auto canonical() const -> std::string {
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
    Type        type;
    std::string name;
    bool        optional {};
    std::string default_value;
};

struct Operation {
    Type                     result;
    std::string              name;
    std::vector<Argument>    arguments;
    std::vector<std::string> exposures;
};

struct Attribute {
    Type                     type;
    std::string              name;
    bool                     readonly {};
    std::vector<std::string> exposures;
};

struct Iterable {
    bool                     asynchronous {};
    std::vector<Type>        types;
    std::vector<std::string> exposures;
};

struct Interface {
    std::string                name;
    std::optional<std::string> parent;
    bool                       secure_context {};
    std::vector<std::string>   exposures;
    std::vector<Attribute>     attributes;
    std::vector<Operation>     operations;
    std::optional<Iterable>    iterable;
};

struct DictionaryMember {
    Type        type;
    std::string name;
    bool        required {};
    std::string default_value;
};

struct Dictionary {
    std::string                   name;
    std::vector<DictionaryMember> members;
};

struct Enumeration {
    std::string              name;
    std::vector<std::string> values;
};

struct Document {
    std::vector<Interface>   interfaces;
    std::vector<Dictionary>  dictionaries;
    std::vector<Enumeration> enumerations;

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

auto parse(std::string_view source) -> std::expected<Document, Error>;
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

enum class TokenKind
{
    Identifier,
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
};

class Parser {
public:
    explicit Parser(std::vector<Token> tokens): tokens_(std::move(tokens)) {}

    auto document() -> std::expected<Document, Error> {
        auto result = Document {};
        while (! at_end()) {
            auto attributes = extended_attributes();
            if (! attributes) return std::unexpected(attributes.error());
            auto partial = take("partial");
            if (take("interface")) {
                auto value = parse_interface(*attributes);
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
            return fail("unsupported WebIDL declaration");
        }
        if (result.interfaces.empty()) return fail("WebIDL input contains no interfaces");
        return result;
    }

private:
    std::vector<Token> tokens_;
    std::size_t        index_ {};

    auto token() const noexcept -> const Token& { return tokens_[index_]; }
    auto at_end() const noexcept -> bool { return token().kind == TokenKind::End; }
    auto fail(std::string message) const -> std::unexpected<Error> {
        return std::unexpected(Error { token().offset, std::move(message) });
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
        auto name = identifier();
        if (! name) return std::unexpected(name.error());
        if (*name == "unsigned") {
            auto first = require("long");
            if (! first) return std::unexpected(first.error());
            auto second = require("long");
            if (! second) return std::unexpected(second.error());
            *name = "unsigned long long";
        }
        auto result = Type { .name = std::move(*name) };
        if (take("<")) {
            do {
                auto argument = type();
                if (! argument) return std::unexpected(argument.error());
                result.arguments.push_back(std::move(*argument));
            } while (take(","));
            auto close = require(">");
            if (! close) return std::unexpected(close.error());
        }
        result.nullable = take("?");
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
            });
        } while (take(","));
        auto close = require(")");
        if (! close) return std::unexpected(close.error());
        return result;
    }
    auto parse_interface(const ExtendedAttributes& extended) -> std::expected<Interface, Error> {
        auto name = identifier();
        if (! name) return std::unexpected(name.error());
        auto value = Interface {
            .name           = std::move(*name),
            .secure_context = extended.secure_context,
            .exposures      = extended.exposures,
        };
        if (take(":")) {
            auto parent = identifier();
            if (! parent) return std::unexpected(parent.error());
            value.parent = std::move(*parent);
        }
        auto open = require("{");
        if (! open) return std::unexpected(open.error());
        while (! take("}")) {
            auto member_attributes = extended_attributes();
            if (! member_attributes) return std::unexpected(member_attributes.error());
            auto exposures = member_attributes->exposures.empty() ? extended.exposures
                                                                  : member_attributes->exposures;
            auto readonly  = take("readonly");
            if (take("attribute")) {
                auto value_type = type();
                if (! value_type) return std::unexpected(value_type.error());
                auto attribute_name = identifier();
                if (! attribute_name) return std::unexpected(attribute_name.error());
                auto end = require(";");
                if (! end) return std::unexpected(end.error());
                value.attributes.push_back(Attribute {
                    .type      = std::move(*value_type),
                    .name      = std::move(*attribute_name),
                    .readonly  = readonly,
                    .exposures = std::move(exposures),
                });
                continue;
            }
            if (readonly) return fail("readonly is only supported on attributes");
            auto asynchronous = take("async");
            if (take("iterable")) {
                if (value.iterable) return fail("duplicate WebIDL iterable");
                auto iterable = Iterable {
                    .asynchronous = asynchronous,
                    .exposures    = std::move(exposures),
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
                .result    = std::move(*result_type),
                .name      = std::move(*operation_name),
                .arguments = std::move(*operation_arguments),
                .exposures = std::move(exposures),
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
        auto value = Dictionary { .name = std::move(*name) };
        auto open  = require("{");
        if (! open) return std::unexpected(open.error());
        while (! take("}")) {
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
            });
        }
        auto end = require(";");
        if (! end) return std::unexpected(end.error());
        return value;
    }
    auto parse_enumeration() -> std::expected<Enumeration, Error> {
        auto name = identifier();
        if (! name) return std::unexpected(name.error());
        auto value = Enumeration { .name = std::move(*name) };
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

auto generate_metadata(const Document& document) -> std::string {
    auto output = std::ostringstream {};
    output << "// clang-format off\nmodule;\n\n#include <array>\n#include "
              "<string_view>\n\n"
              "export module wasmto.web:webidl;\n\n"
              "export namespace wasmto::web::webidl\n{\n\n"
              "struct Operation {\n"
              "    std::string_view owner;\n"
              "    std::string_view name;\n"
              "    std::string_view result;\n"
              "    std::string_view exposure;\n"
              "};\n\n"
              "inline constexpr auto source = "
              "std::string_view(\"https://fs.spec.whatwg.org/\");\n\n";
    const auto emit_names = [&output](std::string_view name, const auto& values) {
        output << "inline constexpr auto " << name << " = std::array {\n";
        for (const auto& value : values)
            output << "    std::string_view(" << cpp_string(value.name) << "),\n";
        output << "};\n\n";
    };
    emit_names("interfaces", document.interfaces);
    emit_names("dictionaries", document.dictionaries);
    emit_names("enumerations", document.enumerations);
    output << "inline constexpr auto operations = std::array {\n";
    for (const auto& interface : document.interfaces) {
        for (const auto& value : interface.operations) {
            auto exposure = std::string {};
            for (auto index = std::size_t {}; index < value.exposures.size(); ++index) {
                if (index != 0) exposure += ',';
                exposure += value.exposures[index];
            }
            output << "    Operation { " << cpp_string(interface.name) << ", "
                   << cpp_string(value.name) << ", " << cpp_string(value.result.canonical()) << ", "
                   << cpp_string(exposure) << " },\n";
        }
    }
    output << "};\n\ninline constexpr auto dedicated_worker_interfaces = "
              "std::array {\n";
    for (const auto& interface : document.interfaces) {
        if (contains(interface.exposures, "DedicatedWorker"))
            output << "    std::string_view(" << cpp_string(interface.name) << "),\n";
    }
    output << "};\n\n} // namespace wasmto::web::webidl\n// clang-format on\n";
    return output.str();
}

auto generate_filesystem(const Document& document) -> std::expected<std::string, Error> {
    auto valid = validate_filesystem_contract(document);
    if (! valid) return std::unexpected(valid.error());
    auto output = std::ostringstream {};
    output << R"cpp(// clang-format off
module;
#include <rstd/macro.hpp>

export module wasmto.web:filesystem;

import rstd;
import wasmto;

using namespace rstd::prelude;

namespace wasmto::web::abi
{

extern "C" {
#if RSTD_ARCH_WASM32 && RSTD_OS_UNKNOWN
#define WASMTO_WEB_IMPORT(name) [[clang::import_module("wasmto"), clang::import_name(name)]]
#else
#define WASMTO_WEB_IMPORT(name)
#endif
WASMTO_WEB_IMPORT("__wasmto_runtime_storage_manager")
auto storage_manager() noexcept -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_storage_get_directory")
auto storage_get_directory(rstd::uint32_t storage) noexcept -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_handle_kind")
auto handle_kind(rstd::uint32_t handle) noexcept -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_handle_name")
auto handle_name(rstd::uint32_t handle) noexcept -> rstd::uint64_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_directory_get_directory_handle")
auto directory_get_directory_handle(rstd::uint32_t directory,
                                    rstd::uint32_t pointer,
                                    rstd::uint32_t length,
                                    rstd::uint32_t create) noexcept -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_directory_get_file_handle")
auto directory_get_file_handle(rstd::uint32_t directory,
                               rstd::uint32_t pointer,
                               rstd::uint32_t length,
                               rstd::uint32_t create) noexcept -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_directory_remove_entry")
auto directory_remove_entry(rstd::uint32_t directory,
                            rstd::uint32_t pointer,
                            rstd::uint32_t length,
                            rstd::uint32_t recursive) noexcept -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_directory_entries")
auto directory_entries(rstd::uint32_t directory) noexcept -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_file_get_file")
auto file_get_file(rstd::uint32_t file) noexcept -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_file_create_writable")
auto file_create_writable(rstd::uint32_t file, rstd::uint32_t keep_existing_data) noexcept
    -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_file_create_sync_access_handle")
auto file_create_sync_access_handle(rstd::uint32_t file) noexcept -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_writable_write")
auto writable_write(rstd::uint32_t stream,
                    rstd::uint32_t pointer,
                    rstd::uint32_t length) noexcept -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_writable_seek")
auto writable_seek(rstd::uint32_t stream, double position) noexcept -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_writable_truncate")
auto writable_truncate(rstd::uint32_t stream, double size) noexcept -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_writable_close")
auto writable_close(rstd::uint32_t stream) noexcept -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_file_array_buffer")
auto file_array_buffer(rstd::uint32_t file) noexcept -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_sync_get_size")
auto sync_get_size(rstd::uint32_t handle) noexcept -> double;
WASMTO_WEB_IMPORT("__wasmto_runtime_sync_read")
auto sync_read(rstd::uint32_t handle,
               rstd::uint32_t pointer,
               rstd::uint32_t length,
               double         at) noexcept -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_sync_write")
auto sync_write(rstd::uint32_t handle,
                rstd::uint32_t pointer,
                rstd::uint32_t length,
                double         at) noexcept -> rstd::uint32_t;
WASMTO_WEB_IMPORT("__wasmto_runtime_sync_truncate")
void sync_truncate(rstd::uint32_t handle, double size) noexcept;
WASMTO_WEB_IMPORT("__wasmto_runtime_sync_flush")
void sync_flush(rstd::uint32_t handle) noexcept;
WASMTO_WEB_IMPORT("__wasmto_runtime_sync_close")
void sync_close(rstd::uint32_t handle) noexcept;
#undef WASMTO_WEB_IMPORT
}

} // namespace wasmto::web::abi

export namespace wasmto::web
{

enum class FileSystemHandleKind { File, Directory };

struct StorageManagerTag;
struct FileSystemDirectoryHandleTag;
struct FileSystemFileHandleTag;
struct FileSystemWritableFileStreamTag;
struct FileSystemSyncAccessHandleTag;
struct FileTag;
struct ArrayBufferTag;
struct AsyncIteratorTag;

using StorageManager = Handle<StorageManagerTag>;
using File = Handle<FileTag>;
using ArrayBuffer = Handle<ArrayBufferTag>;
using AsyncIterator = Handle<AsyncIteratorTag>;

class FileSystemDirectoryHandle;
class FileSystemFileHandle;
class FileSystemWritableFileStream;
class FileSystemSyncAccessHandle;

class FileSystemGetHandleOptions {
public:
    constexpr auto create(bool value) noexcept -> FileSystemGetHandleOptions& {
        create_ = value;
        return *this;
    }
    constexpr auto creates() const noexcept -> bool { return create_; }

private:
    bool create_ { false };
};

using FileSystemGetFileOptions = FileSystemGetHandleOptions;
using FileSystemGetDirectoryOptions = FileSystemGetHandleOptions;

class FileSystemRemoveOptions {
public:
    constexpr auto recursive(bool value) noexcept -> FileSystemRemoveOptions& {
        recursive_ = value;
        return *this;
    }
    constexpr auto recurses() const noexcept -> bool { return recursive_; }

private:
    bool recursive_ { false };
};

class FileSystemCreateWritableOptions {
public:
    constexpr auto keep_existing_data(bool value) noexcept -> FileSystemCreateWritableOptions& {
        keep_existing_data_ = value;
        return *this;
    }
    constexpr auto keeps_existing_data() const noexcept -> bool { return keep_existing_data_; }

private:
    bool keep_existing_data_ { false };
};

auto string_pointer(ref<str> value) noexcept -> u32 {
    return u32(static_cast<rstd::uint32_t>(
        reinterpret_cast<rstd::uintptr_t>(value.as_bytes().as_raw_ptr())));
}

class FileSystemHandle {
public:
    explicit FileSystemHandle(JsValue value) noexcept: value_(rstd::move(value)) {}
    auto kind() const noexcept -> FileSystemHandleKind {
        return abi::handle_kind(value_.raw().to_primitive()) == 0 ? FileSystemHandleKind::File
                                                                  : FileSystemHandleKind::Directory;
    }
    auto name() const -> String {
        return wasmto::abi::take_utf8(abi::handle_name(value_.raw().to_primitive()));
    }

private:
    JsValue value_;
};

class FileSystemDirectoryHandle {
public:
    explicit FileSystemDirectoryHandle(Handle<FileSystemDirectoryHandleTag> handle) noexcept
        : handle_(rstd::move(handle)) {}
    static auto from_raw(u32 value) noexcept -> FileSystemDirectoryHandle {
        return FileSystemDirectoryHandle(Handle<FileSystemDirectoryHandleTag>::from_raw(value));
    }
    auto raw() const noexcept -> u32 { return handle_.raw(); }
    auto get_directory_handle(ref<str> name,
                              const FileSystemGetDirectoryOptions& options = {}) const
        -> Promise<FileSystemDirectoryHandle> {
        return Promise<FileSystemDirectoryHandle>::from_raw(u32(abi::directory_get_directory_handle(
            raw().to_primitive(),
            string_pointer(name).to_primitive(),
            name.len().to_primitive(),
            options.creates() ? 1U : 0U)));
    }
    auto get_file_handle(ref<str> name, const FileSystemGetFileOptions& options = {}) const
        -> Promise<FileSystemFileHandle>;
    auto remove_entry(ref<str> name, const FileSystemRemoveOptions& options = {}) const
        -> Promise<JsValue> {
        return Promise<JsValue>::from_raw(u32(abi::directory_remove_entry(
            raw().to_primitive(),
            string_pointer(name).to_primitive(),
            name.len().to_primitive(),
            options.recurses() ? 1U : 0U)));
    }
    auto entries() const -> AsyncIterator {
        return AsyncIterator::from_raw(u32(abi::directory_entries(raw().to_primitive())));
    }

private:
    Handle<FileSystemDirectoryHandleTag> handle_;
};

class FileSystemFileHandle {
public:
    explicit FileSystemFileHandle(Handle<FileSystemFileHandleTag> handle) noexcept
        : handle_(rstd::move(handle)) {}
    static auto from_raw(u32 value) noexcept -> FileSystemFileHandle {
        return FileSystemFileHandle(Handle<FileSystemFileHandleTag>::from_raw(value));
    }
    auto raw() const noexcept -> u32 { return handle_.raw(); }
    auto get_file() const -> Promise<File> {
        return Promise<File>::from_raw(u32(abi::file_get_file(raw().to_primitive())));
    }
    auto create_writable(const FileSystemCreateWritableOptions& options = {}) const
        -> Promise<FileSystemWritableFileStream>;
    auto create_sync_access_handle() const -> Promise<FileSystemSyncAccessHandle>;

private:
    Handle<FileSystemFileHandleTag> handle_;
};

inline auto FileSystemDirectoryHandle::get_file_handle(
    ref<str> name, const FileSystemGetFileOptions& options) const -> Promise<FileSystemFileHandle> {
    return Promise<FileSystemFileHandle>::from_raw(u32(abi::directory_get_file_handle(
        raw().to_primitive(),
        string_pointer(name).to_primitive(),
        name.len().to_primitive(),
        options.creates() ? 1U : 0U)));
}

class FileSystemWritableFileStream {
public:
    explicit FileSystemWritableFileStream(Handle<FileSystemWritableFileStreamTag> handle) noexcept
        : handle_(rstd::move(handle)) {}
    static auto from_raw(u32 value) noexcept -> FileSystemWritableFileStream {
        return FileSystemWritableFileStream(
            Handle<FileSystemWritableFileStreamTag>::from_raw(value));
    }
    auto raw() const noexcept -> u32 { return handle_.raw(); }
    auto write(slice<byte> bytes) const -> Promise<JsValue> {
        auto pointer = u32(static_cast<rstd::uint32_t>(
            reinterpret_cast<rstd::uintptr_t>(bytes.as_raw_ptr())));
        return Promise<JsValue>::from_raw(u32(abi::writable_write(
            raw().to_primitive(), pointer.to_primitive(), bytes.len().to_primitive())));
    }
    auto seek(double position) const -> Promise<JsValue> {
        return Promise<JsValue>::from_raw(
            u32(abi::writable_seek(raw().to_primitive(), position)));
    }
    auto truncate(double size) const -> Promise<JsValue> {
        return Promise<JsValue>::from_raw(
            u32(abi::writable_truncate(raw().to_primitive(), size)));
    }
    auto close() const -> Promise<JsValue> {
        return Promise<JsValue>::from_raw(u32(abi::writable_close(raw().to_primitive())));
    }

private:
    Handle<FileSystemWritableFileStreamTag> handle_;
};

inline auto FileSystemFileHandle::create_writable(
    const FileSystemCreateWritableOptions& options) const
    -> Promise<FileSystemWritableFileStream> {
    return Promise<FileSystemWritableFileStream>::from_raw(u32(abi::file_create_writable(
        raw().to_primitive(), options.keeps_existing_data() ? 1U : 0U)));
}

class FileSystemSyncAccessHandle {
public:
    explicit FileSystemSyncAccessHandle(Handle<FileSystemSyncAccessHandleTag> handle) noexcept
        : handle_(rstd::move(handle)) {}
    static auto from_raw(u32 value) noexcept -> FileSystemSyncAccessHandle {
        return FileSystemSyncAccessHandle(Handle<FileSystemSyncAccessHandleTag>::from_raw(value));
    }
    auto raw() const noexcept -> u32 { return handle_.raw(); }
    auto get_size() const noexcept -> double { return abi::sync_get_size(raw().to_primitive()); }
    auto read(mut_ref<byte[]> output, double at = 0) const noexcept -> usize {
        auto pointer = static_cast<rstd::uint32_t>(
            reinterpret_cast<rstd::uintptr_t>(output.as_raw_ptr()));
        return usize(abi::sync_read(
            raw().to_primitive(), pointer, output.len().to_primitive(), at));
    }
    auto write(slice<byte> input, double at = 0) const noexcept -> usize {
        auto pointer = static_cast<rstd::uint32_t>(
            reinterpret_cast<rstd::uintptr_t>(input.as_raw_ptr()));
        return usize(abi::sync_write(
            raw().to_primitive(), pointer, input.len().to_primitive(), at));
    }
    void truncate(double size) const noexcept { abi::sync_truncate(raw().to_primitive(), size); }
    void flush() const noexcept { abi::sync_flush(raw().to_primitive()); }
    void close() const noexcept { abi::sync_close(raw().to_primitive()); }

private:
    Handle<FileSystemSyncAccessHandleTag> handle_;
};

inline auto FileSystemFileHandle::create_sync_access_handle() const
    -> Promise<FileSystemSyncAccessHandle> {
    return Promise<FileSystemSyncAccessHandle>::from_raw(
        u32(abi::file_create_sync_access_handle(raw().to_primitive())));
}

inline auto storage_manager() -> StorageManager {
    return StorageManager::from_raw(u32(abi::storage_manager()));
}

inline auto get_directory(const StorageManager& storage) -> Promise<FileSystemDirectoryHandle> {
    return Promise<FileSystemDirectoryHandle>::from_raw(
        u32(abi::storage_get_directory(storage.raw().to_primitive())));
}

inline auto array_buffer(const File& file) -> Promise<ArrayBuffer> {
    return Promise<ArrayBuffer>::from_raw(u32(abi::file_array_buffer(file.raw().to_primitive())));
}

} // namespace wasmto::web
// clang-format on
)cpp";
    return output.str();
}

} // namespace

auto wasmto::webidl::parse(std::string_view source) -> std::expected<Document, Error> {
    auto input = lex(source);
    if (! input) return std::unexpected(input.error());
    return Parser(std::move(*input)).document();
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

auto wasmto::webidl::generate(const Document& document) -> std::expected<GeneratedSources, Error> {
    auto filesystem = generate_filesystem(document);
    if (! filesystem) return std::unexpected(filesystem.error());
    return GeneratedSources {
        .filesystem = std::move(*filesystem),
        .metadata   = generate_metadata(document),
    };
}
