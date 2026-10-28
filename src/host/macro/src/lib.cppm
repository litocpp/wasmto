export module wasmto.macro;

import std;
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

auto abi_spelling(std::string_view value) -> std::string {
    std::string result;
    for (std::size_t i = 0; i < value.size();) {
        if (std::isspace(static_cast<unsigned char>(value[i]))) {
            ++i;
            continue;
        }
        if (! std::isalnum(static_cast<unsigned char>(value[i])) && value[i] != '_' &&
            value[i] != ':') {
            result += value[i++];
            continue;
        }
        const auto start = i++;
        while (i < value.size() && (std::isalnum(static_cast<unsigned char>(value[i])) ||
                                    value[i] == '_' || value[i] == ':'))
            ++i;
        auto token = value.substr(start, i - start);
        for (auto name : { "u32",
                           "i32",
                           "f32",
                           "f64",
                           "byte",
                           "u8",
                           "uint32_t",
                           "int32_t",
                           "empty",
                           "String",
                           "str",
                           "ref",
                           "mut_ref",
                           "slice",
                           "Vec",
                           "Option",
                           "Result" }) {
            if (token == std::string("rstd::") + name ||
                token == std::string("rstd::prelude::") + name) {
                token = name;
                break;
            }
        }
        for (auto name : { "JsValue", "JsError", "Promise", "BorrowedBytes" })
            if (token == std::string("wasmto::") + name) {
                token = name;
                break;
            }
        if (token == "alloc::vec::Vec" || token == "rstd_alloc::vec::Vec" ||
            token == "rstd::vec::Vec")
            token = "Vec";
        if (token == "alloc::string::String" || token == "rstd_alloc::string::String" ||
            token == "rstd::string::String")
            token = "String";
        if (token == "rstd::option::Option") token = "Option";
        if (token == "rstd::result::Result") token = "Result";
        result += token;
    }
    return result;
}

auto classify_type(std::string value) -> std::optional<metadata::AbiType> {
    auto compact = abi_spelling(value);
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

struct BindingSignature {
    struct Parameter {
        std::string       type;
        std::string       name;
        metadata::AbiType abi { metadata::AbiType::Void };
    };
    std::shared_ptr<const pmacro::Declaration> snapshot;
    std::string                                name;
    std::string                                result_type;
    std::string                                result_value_type;
    metadata::AbiType                          result { metadata::AbiType::Void };
    bool                                       result_optional {};
    bool                                       result_fallible {};
    std::vector<Parameter>                     parameters;
};

auto read_signature(pmacro::Context& context, pmacro::Span fallback, bool serde = false)
    -> std::optional<BindingSignature> {
    auto fail = [&](const pmacro::SourceInfo& source,
                    std::string               message) -> std::optional<BindingSignature> {
        context.diagnostic(
            pmacro::DiagnosticLevel::Error, source.diagnostic.value_or(fallback), message);
        return std::nullopt;
    };
    auto snapshot = context.declaration();
    if (! snapshot) return fail({}, "wasmto requires an available free-function signature");
    const auto* function = std::get_if<pmacro::FunctionInfo>(&(*snapshot)->data);
    if (! function || ! (*snapshot)->name)
        return fail((*snapshot)->source, "wasmto requires a named free function");
    if (function->dependent || function->template_ || function->variadic || function->consteval_ ||
        ! function->default_calling_convention ||
        (function->exception.state != pmacro::ExceptionState::NonThrowing &&
         function->exception.state != pmacro::ExceptionState::PotentiallyThrowing))
        return fail((*snapshot)->source, "wasmto does not support this function signature");
    if (! function->return_type.type_id)
        return fail(function->return_type.source,
                    "wasmto requires a representable explicit return type");
    auto result_text       = function->return_type.type_id->text;
    auto result_value_type = result_text;
    bool result_optional = false, result_fallible = false;
    if (! serde) {
        if (auto inner = wrapped_argument(result_text, "Option")) {
            result_value_type = std::move(*inner);
            result_optional   = true;
        } else if (auto inner = wrapped_argument(result_text, "Result")) {
            auto compact = abi_spelling(result_text);
            if (compact.find(",JsError>") == std::string::npos &&
                compact.find(",wasmto::JsError>") == std::string::npos)
                return fail(function->return_type.source, "wasmto Result requires JsError");
            result_value_type = std::move(*inner);
            result_fallible   = true;
            if (auto optional = wrapped_argument(result_value_type, "Option")) {
                result_value_type = std::move(*optional);
                result_optional   = true;
            }
        }
    }
    auto result =
        serde ? std::optional(metadata::AbiType::JsValue) : classify_type(result_value_type);
    if (! result)
        return fail(function->return_type.source, "unsupported wasmto return type: " + result_text);
    if (result_optional && *result == metadata::AbiType::String)
        *result = metadata::AbiType::NullableString;
    std::vector<BindingSignature::Parameter> parameters;
    for (const auto& parameter : function->parameters) {
        if (! parameter.type.type_id || parameter.parameter_pack)
            return fail(parameter.source, "wasmto requires a representable parameter type");
        const auto& type = parameter.type.type_id->text;
        auto        abi  = serde ? std::optional(metadata::AbiType::JsValue) : classify_type(type);
        if (! serde && (! abi || *abi == metadata::AbiType::Void ||
                        wrapped_argument(type, "Option") || wrapped_argument(type, "Result")))
            return fail(parameter.source, "unsupported wasmto parameter type: " + type);
        parameters.push_back(
            { type, "__wasmto_argument_" + std::to_string(parameters.size()), *abi });
    }
    return BindingSignature {
        .snapshot          = *snapshot,
        .name              = *(*snapshot)->name,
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
    const auto type = abi_spelling(bare_type(std::string(value_type)));
    for (auto name : { "u32", "i32", "f32", "f64" }) {
        if (type == name || type == std::string("rstd::") + name ||
            type == std::string("rstd::prelude::") + name)
            return true;
    }
    return false;
}

auto expected_value_type(metadata::AbiType abi, const std::string& type) -> std::string {
    switch (abi) {
    case metadata::AbiType::Void: return abi_spelling(type) == "void" ? "void" : "rstd::empty";
    case metadata::AbiType::Bool: return "bool";
    case metadata::AbiType::I32: return rstd_number(type) ? "rstd::i32" : "int";
    case metadata::AbiType::U32: return rstd_number(type) ? "rstd::u32" : "unsigned int";
    case metadata::AbiType::F32: return rstd_number(type) ? "rstd::f32" : "float";
    case metadata::AbiType::F64: return rstd_number(type) ? "rstd::f64" : "double";
    case metadata::AbiType::JsValue: return "wasmto::JsValue";
    case metadata::AbiType::String:
    case metadata::AbiType::NullableString:
        return type.find("String") != std::string::npos ? "rstd::prelude::String"
                                                        : "rstd::ref<rstd::str>";
    case metadata::AbiType::Bytes:
        return type.find("Vec<") != std::string::npos ? "rstd::prelude::Vec<rstd::byte>"
                                                      : "rstd::slice<rstd::byte>";
    case metadata::AbiType::Promise:
        return "wasmto::Promise<" + wrapped_argument(type, "Promise").value_or("void") + ">";
    case metadata::AbiType::BorrowedBytes: return "wasmto::BorrowedBytes";
    case metadata::AbiType::F32Slice: return "rstd::slice<rstd::f32>";
    case metadata::AbiType::U32Slice: return "rstd::slice<rstd::u32>";
    case metadata::AbiType::MutableBytes: return "rstd::mut_ref<rstd::byte[]>";
    }
    return "void";
}

auto type_assertion(const std::string& type, const std::string& expected, bool parameter = false)
    -> std::string {
    return "static_assert(__is_same(" +
           std::string(parameter ? "__remove_cvref(" : "__remove_cv(") + type + ")," + expected +
           "),\"wasmto ABI type mismatch\");\n";
}

auto raw_value_type(metadata::AbiType abi, std::string_view value_type) -> std::string {
    if (abi == metadata::AbiType::Void) return "void";
    if (abi == metadata::AbiType::String || abi == metadata::AbiType::NullableString ||
        abi == metadata::AbiType::Bytes)
        return "rstd::uint64_t";
    if (abi == metadata::AbiType::JsValue || abi == metadata::AbiType::Promise)
        return "rstd::uint32_t";
    switch (abi) {
    case metadata::AbiType::I32: return "int";
    case metadata::AbiType::U32: return "unsigned int";
    case metadata::AbiType::F32: return "float";
    case metadata::AbiType::F64: return "double";
    case metadata::AbiType::Bool: return "bool";
    default: break;
    }
    return std::string(value_type);
}

auto raw_result_type(const BindingSignature& declaration) -> std::string {
    if (declaration.result_fallible) return "rstd::uint32_t";
    return raw_value_type(declaration.result, declaration.result_value_type);
}

void append_raw_parameters(std::string& output, const BindingSignature& declaration) {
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

auto import_argument(const BindingSignature::Parameter& parameter, std::size_t index)
    -> std::string {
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

auto export_argument(const BindingSignature::Parameter& parameter, std::size_t index)
    -> std::string {
    auto position = std::to_string(index);
    if (parameter.abi == metadata::AbiType::String) {
        auto borrowed = "wasmto::abi::require_utf8(rstd::u32(__arg" + position +
                        "_ptr),rstd::u32(__arg" + position + "_len))";
        return parameter.type.find("String") != std::string::npos
                   ? "rstd::prelude::String::make(" + borrowed + ")"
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

auto raw_call(std::string_view        name,
              const BindingSignature& declaration,
              bool                    importing,
              std::string_view        result_pointer = {}) -> std::string {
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

auto lifted_result(const BindingSignature& declaration, std::string_view value) -> std::string {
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

auto import_body(const BindingSignature& declaration, std::string_view raw_name) -> std::string {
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

auto export_body(const BindingSignature& declaration) -> std::string {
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
    auto arguments   = rendered(input.arguments);
    auto serde       = has_word(arguments, "serde");
    auto declaration = read_signature(context, input.item_span, serde);
    if (! declaration) return std::unexpected(pmacro::Error::Failure);
    const auto& function = std::get<pmacro::FunctionInfo>(declaration->snapshot->data);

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
    if ((is_import && function.form != pmacro::FunctionForm::Declaration) ||
        (! is_import && function.form != pmacro::FunctionForm::Definition))
        return emit_error(context,
                          input.item_span,
                          "wasmto import requires a declaration and export requires a definition");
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
            (serde ? metadata::BindingFlag::Serde : 0) |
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

    auto source = std::string {};
    auto output = context.stream();
    if (! output) return std::unexpected(pmacro::Error::Failure);
    const auto prefix = "__wasmto_type_" + declaration->name;
    auto       alias  = [&](std::string name, const pmacro::TypeInfo& type) {
        auto start  = context.parse("using " + name + " = ");
        auto tokens = context.tokens(*type.type_id);
        auto end    = context.parse(";");
        return start && tokens && end && output->append(*start) && output->append(*tokens) &&
               output->append(*end);
    };
    if (! alias(prefix + "_result", function.return_type))
        return std::unexpected(pmacro::Error::Failure);
    for (std::size_t i = 0; i < function.parameters.size(); ++i)
        if (! alias(prefix + "_arg" + std::to_string(i), function.parameters[i].type))
            return std::unexpected(pmacro::Error::Failure);
    if (! serde) {
        auto expected_result =
            expected_value_type(declaration->result, declaration->result_value_type);
        if (declaration->result_optional) expected_result = "rstd::Option<" + expected_result + ">";
        if (declaration->result_fallible)
            expected_result = "rstd::Result<" + expected_result + ",wasmto::JsError>";
        source += type_assertion(prefix + "_result", expected_result);
        for (std::size_t i = 0; i < declaration->parameters.size(); ++i)
            source += type_assertion(prefix + "_arg" + std::to_string(i),
                                     expected_value_type(declaration->parameters[i].abi,
                                                         declaration->parameters[i].type),
                                     true);
        auto raw_name = std::string("__wasmto_raw_") + declaration->name;
        if (is_import) {
            source += "extern \"C\" [[clang::import_module(\"" + *module +
                      "\"),clang::import_name(\"" + symbol + "\")]] auto " + raw_name + '(';
            append_raw_parameters(source, *declaration);
            source += ")noexcept->" + raw_result_type(*declaration) + ";\n";
            if (function.language_linkage == pmacro::LanguageLinkage::C) source += "extern \"C\" ";
            source += "[[gnu::used]] ";
            if (function.static_) source += "static ";
            if (function.inline_) source += "inline ";
            if (function.constexpr_) source += "constexpr ";
            source += "auto " + declaration->name + '(';
            for (std::size_t i = 0; i < declaration->parameters.size(); ++i) {
                if (i) source += ',';
                source +=
                    prefix + "_arg" + std::to_string(i) + ' ' + declaration->parameters[i].name;
            }
            source += ')';
            if (function.exception.state == pmacro::ExceptionState::NonThrowing)
                source += "noexcept";
            source += "->" + prefix + "_result";
            source += import_body(*declaration, raw_name);
        } else {
            source += "\nextern \"C\" [[clang::export_name(\"" + *export_name + "\")]] auto " +
                      raw_name + '(';
            append_raw_parameters(source, *declaration);
            source += ")noexcept->" + raw_result_type(*declaration);
            source += export_body(*declaration);
        }
    } else {
        if (record.flags != metadata::BindingFlag::Serde || has_word(arguments, "async") ||
            function.constexpr_)
            return emit_error(context,
                              input.attribute_span,
                              "serde bindings do not support method/getter/async flags");
        auto raw_name = "__wasmto_raw_" + declaration->name;
        auto types    = prefix + "_result";
        auto args     = std::string {};
        auto names    = std::string {};
        for (std::size_t i = 0; i < declaration->parameters.size(); ++i) {
            types += ',' + prefix + "_arg" + std::to_string(i);
            if (i) {
                args += ',';
                names += ',';
            }
            args += prefix + "_arg" + std::to_string(i);
            names += is_import ? declaration->parameters[i].name : "__arg" + std::to_string(i);
        }
        source += "asm((wasmto::serde::binding_description<\"" + record.identity + "\"," +
                  (is_import ? "true" : "false") + ',' + types + ">()));";
        source += "extern \"C\" ";
        if (is_import)
            source += "[[clang::import_module(\"" + *module + "\"),clang::import_name(\"" + symbol +
                      "\")]] ";
        else
            source += "[[clang::export_name(\"" + symbol + "\")]] ";
        source += "auto " + raw_name + '(';
        append_raw_parameters(source, *declaration);
        source += ")noexcept->rstd::uint64_t";
        if (is_import) {
            source += ";";
            if (function.language_linkage == pmacro::LanguageLinkage::C) source += "extern \"C\" ";
            if (function.static_) source += "static ";
            if (function.inline_) source += "inline ";
            source += "auto " + declaration->name + '(';
            for (std::size_t i = 0; i < declaration->parameters.size(); ++i) {
                if (i) source += ',';
                source +=
                    prefix + "_arg" + std::to_string(i) + ' ' + declaration->parameters[i].name;
            }
            source += ')';
            if (function.exception.state == pmacro::ExceptionState::NonThrowing)
                source += "noexcept";
            source += "->" + prefix + "_result{return wasmto::serde::ImportCall<" + prefix +
                      "_result>::call(" + raw_name;
        } else {
            source += "{return wasmto::serde::ExportCall<" + args + ">::call([](";
            for (std::size_t i = 0; i < declaration->parameters.size(); ++i) {
                if (i) source += ',';
                source +=
                    prefix + "_arg" + std::to_string(i) + ' ' + declaration->parameters[i].name;
            }
            source += "){return " + declaration->name + '(';
            for (std::size_t i = 0; i < declaration->parameters.size(); ++i) {
                if (i) source += ',';
                source += "rstd::move(" + declaration->parameters[i].name + ')';
            }
            source += ");}";
        }
        if (! names.empty()) source += ',' + names;
        source += ");}";
    }
    source += "\nasm(R\"wasmto(.section .custom_section." +
              std::string(metadata::BINDING_SECTION_NAME) + ",\"\",@\n";
    source += metadata::assembly_bytes(*encoded);
    source += ".text\n)wasmto\");\n";
    auto generated = context.parse(source);
    if (! generated || ! output->append(*generated) ||
        ! context.emit(pmacro::OutputLocation::AfterItem, *output))
        return std::unexpected(pmacro::Error::Failure);
    return input.item;
}
