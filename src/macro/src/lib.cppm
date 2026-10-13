module;

#include <cctype>
#include <cstdint>
#include <expected>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

export module wasmto.macro;

import pmacro;
import wasmto.metadata;

namespace metadata = wasmto::metadata;

auto delimiter_open(pmacro::Delimiter delimiter) noexcept -> char {
    switch (delimiter) {
    case pmacro::Delimiter::Parenthesis: return '(';
    case pmacro::Delimiter::Brace: return '{';
    case pmacro::Delimiter::Bracket: return '[';
    case pmacro::Delimiter::None: return '\0';
    }
    return '\0';
}

auto delimiter_close(pmacro::Delimiter delimiter) noexcept -> char {
    switch (delimiter) {
    case pmacro::Delimiter::Parenthesis: return ')';
    case pmacro::Delimiter::Brace: return '}';
    case pmacro::Delimiter::Bracket: return ']';
    case pmacro::Delimiter::None: return '\0';
    }
    return '\0';
}

void render_stream(pmacro::TokenStream stream, std::string& output) {
    auto previous_word = false;
    auto joint         = false;
    for (auto token : stream) {
        const auto word =
            token.kind() == pmacro::TokenKind::Ident || token.kind() == pmacro::TokenKind::Literal;
        if (! output.empty() && ! joint && previous_word && word) output += ' ';
        if (token.kind() == pmacro::TokenKind::Group) {
            auto open = delimiter_open(token.delimiter());
            if (open != '\0') output += open;
            render_stream(token.children(), output);
            auto close = delimiter_close(token.delimiter());
            if (close != '\0') output += close;
        } else {
            output.append(token.spelling());
        }
        previous_word = word;
        joint =
            token.kind() == pmacro::TokenKind::Punct && token.spacing() == pmacro::Spacing::Joint;
    }
}

auto rendered(pmacro::TokenStream stream) -> std::string {
    auto result = std::string {};
    render_stream(stream, result);
    return result;
}

auto quoted_call(std::string_view source, std::string_view name) -> std::optional<std::string> {
    auto position = source.find(name);
    while (position != std::string_view::npos) {
        const auto before =
            position == 0 || (! std::isalnum(static_cast<unsigned char>(source[position - 1])) &&
                              source[position - 1] != '_');
        auto opening = position + name.size();
        while (opening < source.size() && std::isspace(static_cast<unsigned char>(source[opening])))
            ++opening;
        if (before && opening < source.size() && source[opening] == '(') {
            position = opening;
            break;
        }
        position = source.find(name, position + 1);
    }
    if (position == std::string_view::npos) return std::nullopt;
    position = source.find('"', position + 1);
    if (position == std::string_view::npos) return std::nullopt;
    auto end = source.find('"', position + 1);
    if (end == std::string_view::npos) return std::nullopt;
    return std::string(source.substr(position + 1, end - position - 1));
}

auto has_word(std::string_view source, std::string_view word) noexcept -> bool {
    auto position = source.find(word);
    while (position != std::string_view::npos) {
        const auto left =
            position == 0 || (! std::isalnum(static_cast<unsigned char>(source[position - 1])) &&
                              source[position - 1] != '_');
        const auto end = position + word.size();
        const auto right =
            end == source.size() ||
            (! std::isalnum(static_cast<unsigned char>(source[end])) && source[end] != '_');
        if (left && right) return true;
        position = source.find(word, position + 1);
    }
    return false;
}

auto classify_type(std::string value) -> std::optional<metadata::AbiType> {
    auto compact = std::string {};
    for (auto byte : value) {
        if (! std::isspace(static_cast<unsigned char>(byte))) compact += byte;
    }
    for (auto scope : { std::string_view("rstd::"), std::string_view("wasmto::") }) {
        for (auto position = compact.find(scope); position != std::string::npos;
             position      = compact.find(scope))
            compact.erase(position, scope.size());
    }
    if (compact.starts_with("const")) compact.erase(0, 5);
    while (compact.ends_with('&')) compact.pop_back();
    if (compact == "BorrowedBytes") return metadata::AbiType::BorrowedBytes;
    if (compact == "mut_ref<byte[]>" || compact == "mut_ref<u8[]>")
        return metadata::AbiType::MutableBytes;
    if (compact == "slice<f32>") return metadata::AbiType::F32Slice;
    if (compact == "slice<u32>") return metadata::AbiType::U32Slice;
    if (compact == "void" || compact == "empty") return metadata::AbiType::Void;
    if (compact.starts_with("Promise<")) return metadata::AbiType::Promise;
    if (compact == "JsValue") return metadata::AbiType::JsValue;
    if (compact == "String" || compact == "ref<str>") return metadata::AbiType::String;
    if (compact == "Vec<byte>" || compact == "Vec<u8>" || compact == "slice<byte>" ||
        compact == "slice<u8>")
        return metadata::AbiType::Bytes;
    if (compact == "double" || compact == "f64") return metadata::AbiType::F64;
    if (compact == "float" || compact == "f32") return metadata::AbiType::F32;
    if (compact == "bool") return metadata::AbiType::Bool;
    if (compact == "uint32_t" || compact == "u32" || compact == "unsignedint")
        return metadata::AbiType::U32;
    if (compact == "int32_t" || compact == "i32" || compact == "int") return metadata::AbiType::I32;
    return std::nullopt;
}

auto compact_type(std::string_view value) -> std::string {
    auto compact = std::string {};
    for (auto byte : value) {
        if (! std::isspace(static_cast<unsigned char>(byte))) compact += byte;
    }
    return compact;
}

auto wrapped_argument(std::string_view value, std::string_view wrapper)
    -> std::optional<std::string> {
    auto compact  = compact_type(value);
    auto position = compact.find('<');
    if (position == std::string::npos) return std::nullopt;
    auto outer = compact.substr(0, position);
    auto scope = outer.rfind("::");
    if ((scope == std::string::npos ? outer : outer.substr(scope + 2)) != wrapper)
        return std::nullopt;
    if (position == compact.size() || compact[position] != '<') return std::nullopt;
    auto start = ++position;
    auto depth = std::size_t {};
    for (; position < compact.size(); ++position) {
        if (compact[position] == '<') {
            ++depth;
        } else if (compact[position] == '>') {
            if (depth == 0) return compact.substr(start, position - start);
            --depth;
        } else if (compact[position] == ',' && depth == 0) {
            return compact.substr(start, position - start);
        }
    }
    return std::nullopt;
}

struct Declaration {
    struct Parameter {
        std::string       type;
        std::string       name;
        metadata::AbiType abi { metadata::AbiType::Void };
    };

    std::string            source;
    std::string            name;
    std::string            result_type;
    std::string            result_value_type;
    metadata::AbiType      result { metadata::AbiType::Void };
    bool                   result_optional {};
    bool                   result_fallible {};
    std::vector<Parameter> parameters;
};

auto parse_parameter(std::string source, std::size_t index)
    -> std::optional<Declaration::Parameter> {
    while (! source.empty() && std::isspace(static_cast<unsigned char>(source.back())))
        source.pop_back();
    auto end = source.size();
    while (end != 0 &&
           (std::isalnum(static_cast<unsigned char>(source[end - 1])) || source[end - 1] == '_'))
        --end;
    auto name = source.substr(end);
    if (name.empty()) name = "arg" + std::to_string(index);
    auto type = source.substr(0, end);
    while (! type.empty() && std::isspace(static_cast<unsigned char>(type.back()))) type.pop_back();
    if (wrapped_argument(type, "Option") || wrapped_argument(type, "Result")) return std::nullopt;
    auto abi = classify_type(type);
    if (! abi || *abi == metadata::AbiType::Void) return std::nullopt;
    return Declaration::Parameter {
        .type = std::move(type),
        .name = std::move(name),
        .abi  = *abi,
    };
}

auto parse_declaration(pmacro::TokenStream item) -> std::optional<Declaration> {
    auto tokens = std::vector<pmacro::TokenTree> {};
    for (auto token : item) tokens.push_back(token);
    auto parameter_group = std::optional<std::size_t> {};
    for (auto index = std::size_t {}; index < tokens.size(); ++index) {
        if (tokens[index].kind() == pmacro::TokenKind::Group &&
            tokens[index].delimiter() == pmacro::Delimiter::Parenthesis) {
            parameter_group = index;
            break;
        }
    }
    if (! parameter_group || *parameter_group == 0) return std::nullopt;
    auto name_index = *parameter_group;
    while (name_index != 0) {
        --name_index;
        if (tokens[name_index].kind() == pmacro::TokenKind::Ident) break;
    }
    if (tokens[name_index].kind() != pmacro::TokenKind::Ident) return std::nullopt;

    auto result_text = std::string {};
    auto arrow       = std::optional<std::size_t> {};
    for (auto index = *parameter_group + 1; index < tokens.size(); ++index) {
        if (tokens[index].spelling() == "->") {
            arrow = index;
            break;
        }
        if (tokens[index].spelling() == "-" && index + 1 < tokens.size() &&
            tokens[index + 1].spelling() == ">") {
            arrow = index + 1;
            break;
        }
    }
    if (arrow) {
        for (auto index = *arrow + 1; index < tokens.size(); ++index) {
            if (tokens[index].kind() == pmacro::TokenKind::Group &&
                tokens[index].delimiter() == pmacro::Delimiter::Brace)
                break;
            auto spelling = tokens[index].spelling();
            if (spelling == ";" || spelling == "noexcept") break;
            result_text.append(spelling);
        }
    } else {
        for (auto index = std::size_t {}; index < name_index; ++index) {
            auto spelling = tokens[index].spelling();
            if (spelling == "extern" || spelling == "\"C\"" || spelling == "static" ||
                spelling == "inline" || spelling == "constexpr")
                continue;
            result_text.append(spelling);
        }
    }
    auto result_value_type = result_text;
    auto result_optional   = false;
    auto result_fallible   = false;
    if (auto inner = wrapped_argument(result_text, "Option")) {
        result_value_type = std::move(*inner);
        result_optional   = true;
    } else if (auto inner = wrapped_argument(result_text, "Result")) {
        auto compact = compact_type(result_text);
        if (compact.find(",JsError>") == std::string::npos &&
            compact.find(",wasmto::JsError>") == std::string::npos) {
            return std::nullopt;
        }
        result_value_type = std::move(*inner);
        result_fallible   = true;
        if (auto optional = wrapped_argument(result_value_type, "Option")) {
            result_value_type = std::move(*optional);
            result_optional   = true;
        }
    }
    auto result = classify_type(result_value_type);
    if (! result) return std::nullopt;
    if (result_optional && *result == metadata::AbiType::String)
        *result = metadata::AbiType::NullableString;

    auto parameters    = std::vector<Declaration::Parameter> {};
    auto segment       = std::string {};
    auto previous_word = false;
    auto joint         = false;
    for (auto token : tokens[*parameter_group].children()) {
        if (token.kind() == pmacro::TokenKind::Punct && token.spelling() == ",") {
            auto parameter = parse_parameter(std::move(segment), parameters.size());
            if (! parameter) return std::nullopt;
            parameters.push_back(std::move(*parameter));
            segment.clear();
            previous_word = false;
            joint         = false;
            continue;
        }
        const auto word =
            token.kind() == pmacro::TokenKind::Ident || token.kind() == pmacro::TokenKind::Literal;
        if (! segment.empty() && ! joint && previous_word && word) segment += ' ';
        if (token.kind() == pmacro::TokenKind::Group) {
            auto open  = delimiter_open(token.delimiter());
            auto close = delimiter_close(token.delimiter());
            if (open != '\0') segment += open;
            render_stream(token.children(), segment);
            if (close != '\0') segment += close;
        } else {
            segment.append(token.spelling());
        }
        previous_word = word;
        joint =
            token.kind() == pmacro::TokenKind::Punct && token.spacing() == pmacro::Spacing::Joint;
    }
    if (! segment.empty() && segment != "void") {
        auto parameter = parse_parameter(std::move(segment), parameters.size());
        if (! parameter) return std::nullopt;
        parameters.push_back(std::move(*parameter));
    }
    return Declaration {
        .source            = rendered(item),
        .name              = std::string(tokens[name_index].spelling()),
        .result_type       = std::move(result_text),
        .result_value_type = std::move(result_value_type),
        .result            = *result,
        .result_optional   = result_optional,
        .result_fallible   = result_fallible,
        .parameters        = std::move(parameters),
    };
}

auto bare_type(std::string value) -> std::string {
    auto erase_all = [&value](std::string_view part) {
        auto position = value.find(part);
        while (position != std::string::npos) {
            value.erase(position, part.size());
            position = value.find(part);
        }
    };
    erase_all("const");
    erase_all("&");
    while (! value.empty() && std::isspace(static_cast<unsigned char>(value.front())))
        value.erase(value.begin());
    while (! value.empty() && std::isspace(static_cast<unsigned char>(value.back())))
        value.pop_back();
    return value;
}

auto rstd_number(std::string_view value_type) -> bool {
    const auto type = compact_type(bare_type(std::string(value_type)));
    for (auto name : { "u32", "i32", "f32", "f64" }) {
        if (type == name || type == std::string("rstd::") + name ||
            type == std::string("rstd::prelude::") + name)
            return true;
    }
    return false;
}

auto raw_value_type(metadata::AbiType abi, std::string_view value_type) -> std::string {
    if (abi == metadata::AbiType::Void) return "void";
    if (abi == metadata::AbiType::String || abi == metadata::AbiType::NullableString ||
        abi == metadata::AbiType::Bytes)
        return "rstd::uint64_t";
    if (abi == metadata::AbiType::JsValue || abi == metadata::AbiType::Promise)
        return "rstd::uint32_t";
    if (rstd_number(value_type)) {
        switch (abi) {
        case metadata::AbiType::I32: return "rstd::int32_t";
        case metadata::AbiType::U32: return "rstd::uint32_t";
        case metadata::AbiType::F32: return "float";
        case metadata::AbiType::F64: return "double";
        default: break;
        }
    }
    return std::string(value_type);
}

auto raw_result_type(const Declaration& declaration) -> std::string {
    if (declaration.result_fallible) return "rstd::uint32_t";
    return raw_value_type(declaration.result, declaration.result_value_type);
}

void append_raw_parameters(std::string& output, const Declaration& declaration) {
    auto first = true;
    for (auto index = std::size_t {}; index < declaration.parameters.size(); ++index) {
        const auto& parameter        = declaration.parameters[index];
        const auto  append_separator = [&] {
            if (! first) output += ',';
            first = false;
        };
        if (parameter.abi == metadata::AbiType::String ||
            metadata::buffer_argument(parameter.abi)) {
            append_separator();
            output += "rstd::uint32_t __arg" + std::to_string(index) + "_ptr";
            append_separator();
            output += "rstd::uint32_t __arg" + std::to_string(index) + "_len";
        } else if (parameter.abi == metadata::AbiType::JsValue ||
                   parameter.abi == metadata::AbiType::Promise) {
            append_separator();
            output += "rstd::uint32_t __arg" + std::to_string(index);
        } else {
            append_separator();
            output +=
                raw_value_type(parameter.abi, parameter.type) + " __arg" + std::to_string(index);
        }
    }
    if (declaration.result_fallible) {
        if (! first) output += ',';
        output += "rstd::uint32_t __result_ptr";
    }
}

auto import_argument(const Declaration::Parameter& parameter, std::size_t index) -> std::string {
    if (parameter.abi == metadata::AbiType::String) {
        auto view = parameter.type.find("String") != std::string::npos
                        ? parameter.name + ".as_str()"
                        : parameter.name;
        return "static_cast<rstd::uint32_t>(reinterpret_cast<rstd::uintptr_t>(" + view +
               ".as_bytes().as_raw_ptr()))," + view + ".len().to_primitive()";
    }
    if (metadata::buffer_argument(parameter.abi)) {
        auto view = parameter.type.find("Vec<") != std::string::npos
                        ? parameter.name + ".as_slice()"
                        : parameter.name;
        return "static_cast<rstd::uint32_t>(reinterpret_cast<rstd::uintptr_t>(" + view +
               ".as_raw_ptr()))," + view + ".len().to_primitive()";
    }
    if (parameter.abi == metadata::AbiType::JsValue ||
        parameter.abi == metadata::AbiType::Promise) {
        return parameter.name + ".raw().to_primitive()";
    }
    if (rstd_number(parameter.type)) return parameter.name + ".to_primitive()";
    return parameter.name;
}

auto export_argument(const Declaration::Parameter& parameter, std::size_t index) -> std::string {
    auto position = std::to_string(index);
    if (parameter.abi == metadata::AbiType::String) {
        auto borrowed = "wasmto::abi::require_utf8(rstd::u32(__arg" + position +
                        "_ptr),rstd::u32(__arg" + position + "_len))";
        return parameter.type.find("String") != std::string::npos
                   ? "rstd::String::make(" + borrowed + ")"
                   : borrowed;
    }
    if (metadata::buffer_argument(parameter.abi)) {
        auto borrowed = "rstd::slice<byte>::from_raw_parts(reinterpret_cast<const byte*>("
                        "static_cast<rstd::uintptr_t>(__arg" +
                        position + "_ptr)),rstd::usize(__arg" + position + "_len))";
        return parameter.type.find("Vec<") != std::string::npos
                   ? bare_type(parameter.type) + "::from(" + borrowed + ")"
                   : borrowed;
    }
    if (parameter.abi == metadata::AbiType::JsValue ||
        parameter.abi == metadata::AbiType::Promise) {
        return bare_type(parameter.type) + "::from_raw(rstd::u32(__arg" + position + "))";
    }
    if (rstd_number(parameter.type)) return bare_type(parameter.type) + "(__arg" + position + ")";
    return "__arg" + position;
}

auto raw_call(std::string_view   name,
              const Declaration& declaration,
              bool               importing,
              std::string_view   result_pointer = {}) -> std::string {
    auto call = std::string(name) + '(';
    for (auto index = std::size_t {}; index < declaration.parameters.size(); ++index) {
        if (index != 0) call += ',';
        call += importing ? import_argument(declaration.parameters[index], index)
                          : export_argument(declaration.parameters[index], index);
    }
    if (! result_pointer.empty()) {
        if (! declaration.parameters.empty()) call += ',';
        call += result_pointer;
    }
    call += ')';
    return call;
}

auto lifted_result(const Declaration& declaration, std::string_view value) -> std::string {
    if ((declaration.result == metadata::AbiType::String ||
         declaration.result == metadata::AbiType::NullableString))
        return "wasmto::abi::take_utf8(" + std::string(value) + ")";
    if (declaration.result == metadata::AbiType::Bytes)
        return "wasmto::abi::take_bytes(" + std::string(value) + ")";
    if (declaration.result == metadata::AbiType::JsValue ||
        declaration.result == metadata::AbiType::Promise) {
        return declaration.result_value_type + "::from_raw(rstd::u32(" + std::string(value) + "))";
    }
    if (rstd_number(declaration.result_value_type))
        return bare_type(declaration.result_value_type) + "(" + std::string(value) + ")";
    return std::string(value);
}

auto import_body(const Declaration& declaration, std::string_view raw_name) -> std::string {
    if (declaration.result_fallible) {
        if (declaration.result == metadata::AbiType::Void) {
            auto pointer = "static_cast<rstd::uint32_t>(reinterpret_cast<rstd::uintptr_t>(rstd::"
                           "addressof(__result)))";
            return "{rstd::uint32_t __result{};auto __error=" +
                   raw_call(raw_name, declaration, true, pointer) +
                   ";if(__error!=0)return "
                   "Err(wasmto::JsError(wasmto::JsValue::from_raw(rstd::u32(__error))));return "
                   "Ok(rstd::empty{});}";
        }
        auto storage = raw_value_type(declaration.result, declaration.result_value_type);
        auto pointer = "static_cast<rstd::uint32_t>(reinterpret_cast<rstd::uintptr_t>("
                       "rstd::addressof(__result)))";
        auto call    = raw_call(raw_name, declaration, true, pointer);
        return "{" + storage + " __result{};auto __error=" + call +
               ";if(__error!=0)return "
               "Err(wasmto::JsError(wasmto::JsValue::from_raw(rstd::u32(__error))));" +
               (declaration.result_optional
                    ? "if(__result==0)return Ok(rstd::Option<" + declaration.result_value_type +
                          ">{});return Ok(Some("
                    : "return Ok(") +
               lifted_result(declaration, "__result") +
               (declaration.result_optional ? "));}" : ");}");
    }
    auto call = raw_call(raw_name, declaration, true);
    if (declaration.result_optional) {
        return "{auto __result=" + call + ";if(__result==0)return None();return Some(" +
               lifted_result(declaration, "__result") + ");}";
    }
    if (declaration.result == metadata::AbiType::Void) return "{" + call + ";}";
    if ((declaration.result == metadata::AbiType::String ||
         declaration.result == metadata::AbiType::NullableString))
        return "{return wasmto::abi::take_utf8(" + call + ");}";
    if (declaration.result == metadata::AbiType::Bytes)
        return "{return wasmto::abi::take_bytes(" + call + ");}";
    if (declaration.result == metadata::AbiType::JsValue ||
        declaration.result == metadata::AbiType::Promise) {
        return "{return " + bare_type(declaration.result_type) + "::from_raw(rstd::u32(" + call +
               "));}";
    }
    return "{return " + lifted_result(declaration, call) + ";}";
}

auto export_body(const Declaration& declaration) -> std::string {
    auto call = raw_call(declaration.name, declaration, false);
    if (declaration.result == metadata::AbiType::Void) return "{" + call + ";}";
    if (declaration.result_optional) {
        return "{auto __result=" + call +
               ";if(__result.is_none())return 0;return "
               "rstd::move(*__result).into_raw().to_primitive();}";
    }
    if ((declaration.result == metadata::AbiType::String ||
         declaration.result == metadata::AbiType::NullableString)) {
        auto view = declaration.result_type.find("String") != std::string::npos
                        ? "__result.as_str()"
                        : "__result";
        return "{auto __result=" + call + ";return wasmto::abi::pack_utf8(" + view + ");}";
    }
    if (declaration.result == metadata::AbiType::Bytes) {
        return "{auto __result=" + call + ";return wasmto::abi::pack_bytes(__result.as_slice());}";
    }
    if (declaration.result == metadata::AbiType::Promise)
        return "{auto __result=" + call +
               ";return __result.into_value().into_raw().to_primitive();}";
    if (declaration.result == metadata::AbiType::JsValue) {
        auto conversion = declaration.result_type.find("JsValue") != std::string::npos
                              ? "__result.into_raw().to_primitive()"
                              : "__result.into_value().into_raw().to_primitive()";
        return "{auto __result=" + call + ";return " + conversion + ";}";
    }
    if (rstd_number(declaration.result_value_type)) return "{return " + call + ".to_primitive();}";
    return "{return " + call + ";}";
}

auto emit_error(pmacro::Context& context, pmacro::Span span, std::string_view message)
    -> std::expected<pmacro::TokenStream, pmacro::Error> {
    context.diagnostic(pmacro::DiagnosticLevel::Error, span, message);
    return std::unexpected(pmacro::Error::Failure);
}

[[pmacro::define("wasmto")]]
auto bindgen(pmacro::AttributeInput input, pmacro::Context& context) noexcept
    -> std::expected<pmacro::TokenStream, pmacro::Error> {
    if (! context.target_triple().starts_with("wasm32-unknown-unknown")) {
        return emit_error(
            context, input.item_span, "wasmto bindgen requires wasm32-unknown-unknown");
    }
    auto declaration = parse_declaration(input.item);
    if (! declaration) {
        return emit_error(context,
                          input.item_span,
                          "wasmto bindgen requires a non-overloaded free function "
                          "with supported ABI types");
    }
    auto arguments   = rendered(input.arguments);
    auto is_import   = has_word(arguments, "import");
    auto export_name = quoted_call(arguments, "export_name");
    if (! is_import && ! export_name) {
        return emit_error(context,
                          input.attribute_span,
                          "wasmto bindgen requires import or export_name(\"...\")");
    }
    if (is_import && export_name) {
        return emit_error(context,
                          input.attribute_span,
                          "wasmto bindgen import and export_name are mutually exclusive");
    }
    if (declaration->result_fallible && ! is_import) {
        return emit_error(context,
                          input.item_span,
                          "wasmto Result lowering is currently supported only for imports");
    }
    if (declaration->result_optional && declaration->result != metadata::AbiType::JsValue &&
        declaration->result != metadata::AbiType::NullableString) {
        return emit_error(
            context, input.item_span, "wasmto Option lowering currently requires Option<JsValue>");
    }
    for (const auto& parameter : declaration->parameters) {
        if (metadata::borrowed_buffer(parameter.abi) &&
            (! is_import || has_word(arguments, "async") ||
             declaration->result == metadata::AbiType::Promise))
            return emit_error(
                context, input.item_span, "borrowed buffers require synchronous imports");
    }
    if (metadata::borrowed_buffer(declaration->result) ||
        (! is_import && declaration->result == metadata::AbiType::NullableString))
        return emit_error(context, input.item_span, "unsupported borrowed or nullable result ABI");
    auto js_name      = quoted_call(arguments, "js_name");
    auto module       = quoted_call(arguments, "js_module");
    auto js_class     = quoted_call(arguments, "js_class");
    auto js_namespace = quoted_call(arguments, "js_namespace");
    if (! js_name) js_name = declaration->name;
    if (! module) module = is_import ? "wasmto" : "";
    auto symbol = std::string("__wasmto_bindgen_") + declaration->name;
    if (! is_import) symbol = *export_name;

    auto binding_arguments = std::vector<metadata::AbiType> {};
    binding_arguments.reserve(declaration->parameters.size());
    for (const auto& parameter : declaration->parameters)
        binding_arguments.push_back(parameter.abi);

    auto record = metadata::BindingRecord {
        .kind  = is_import ? metadata::RecordKind::Import : metadata::RecordKind::Export,
        .flags = static_cast<std::uint8_t>(
            (has_word(arguments, "method") ? metadata::BindingFlag::Method : 0) |
            (has_word(arguments, "getter") ? metadata::BindingFlag::Getter : 0) |
            (declaration->result_optional ? metadata::BindingFlag::Optional : 0) |
            (declaration->result_fallible ? metadata::BindingFlag::Result : 0)),
        .producer     = "wasmto-macro@0.1.0",
        .identity     = std::string(context.macro_identity()) + "::" + declaration->name +
                        (is_import ? ":import" : ":export"),
        .js_module    = *module,
        .js_namespace = js_namespace.value_or(""),
        .js_class     = js_class.value_or(""),
        .js_name      = *js_name,
        .wasm_symbol  = symbol,
        .result       = declaration->result,
        .arguments    = std::move(binding_arguments),
    };
    auto encoded = metadata::encode(record);
    if (! encoded) {
        return emit_error(context, input.attribute_span, encoded.error().message);
    }

    auto source   = std::string {};
    auto raw_name = std::string("__wasmto_raw_") + declaration->name;
    if (is_import) {
        source += "extern \"C\" [[clang::import_module(\"" + *module + "\"),clang::import_name(\"" +
                  symbol + "\")]] auto " + raw_name + '(';
        append_raw_parameters(source, *declaration);
        source += ")noexcept->" + raw_result_type(*declaration) + ";\n";
        auto wrapper = declaration->source;
        while (! wrapper.empty() && std::isspace(static_cast<unsigned char>(wrapper.back())))
            wrapper.pop_back();
        if (! wrapper.empty() && wrapper.back() == ';') wrapper.pop_back();
        source += "[[gnu::used]]" + wrapper;
        source += import_body(*declaration, raw_name);
    } else {
        source += declaration->source;
        source += "\nextern \"C\" [[clang::export_name(\"" + *export_name + "\")]] auto " +
                  raw_name + '(';
        append_raw_parameters(source, *declaration);
        source += ")noexcept->" + raw_result_type(*declaration);
        source += export_body(*declaration);
    }
    source += "\nasm(R\"wasmto(.section .custom_section." +
              std::string(metadata::BINDING_SECTION_NAME) + ",\"\",@\n";
    source += metadata::assembly_bytes(*encoded);
    source += ".text\n)wasmto\");\n";
    return context.parse(source);
}
