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

auto emit_error(pmacro::Context& context, pmacro::Span span, std::string_view message)
    -> std::expected<pmacro::TokenStream, pmacro::Error> {
    context.diagnostic(pmacro::DiagnosticLevel::Error, span, message);
    return std::unexpected(pmacro::Error::Failure);
}
auto signature(pmacro::Context& context, pmacro::Span fallback)
    -> std::optional<std::shared_ptr<const pmacro::Declaration>> {
    auto fail =
        [&](const pmacro::SourceInfo& source,
            std::string message) -> std::optional<std::shared_ptr<const pmacro::Declaration>> {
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
    for (const auto& parameter : function->parameters)
        if (! parameter.type.type_id || parameter.parameter_pack)
            return fail(parameter.source, "wasmto requires a representable parameter type");
    return *snapshot;
}
[[pmacro::define("wasmto")]]
auto bindgen(pmacro::AttributeInput input, pmacro::Context& context) noexcept
    -> std::expected<pmacro::TokenStream, pmacro::Error> {
    if (! context.target_triple().starts_with("wasm32-unknown-unknown"))
        return emit_error(
            context, input.item_span, "wasmto bindgen requires wasm32-unknown-unknown");
    auto snapshot = signature(context, input.item_span);
    if (! snapshot) return std::unexpected(pmacro::Error::Failure);
    const auto& function  = std::get<pmacro::FunctionInfo>((*snapshot)->data);
    const auto  name      = *(*snapshot)->name;
    auto        arguments = rendered(input.arguments);
    bool        serde = has_word(arguments, "serde"), importing = has_word(arguments, "import");
    auto        exported = quoted_call(arguments, "export_name");
    if (importing == exported.has_value())
        return emit_error(
            context, input.attribute_span, "wasmto bindgen requires either import or export_name");
    if ((importing && function.form != pmacro::FunctionForm::Declaration) ||
        (! importing && function.form != pmacro::FunctionForm::Definition))
        return emit_error(context,
                          input.item_span,
                          "wasmto import requires a declaration and export requires a definition");
    unsigned flags = (has_word(arguments, "method") ? metadata::Method : 0) |
                     (has_word(arguments, "getter") ? metadata::Getter : 0) |
                     (has_word(arguments, "async") ? metadata::Async : 0);
    if (serde && (flags || function.constexpr_))
        return emit_error(context,
                          input.attribute_span,
                          "serde bindings do not support method/getter/async flags");
    auto module   = quoted_call(arguments, "js_module").value_or(importing ? "wasmto" : "");
    auto ns       = quoted_call(arguments, "js_namespace").value_or("");
    auto cls      = quoted_call(arguments, "js_class").value_or("");
    auto js       = quoted_call(arguments, "js_name").value_or(name);
    auto symbol   = importing ? "__wasmto_bindgen_" + name : *exported;
    auto identity = std::string(context.macro_identity()) +
                    "::" + (*snapshot)->qualified_name.value_or(name) +
                    (importing ? ":import" : ":export");
    auto prefix   = "__wasmto_type_" + name;
    auto output   = context.stream();
    if (! output) return std::unexpected(pmacro::Error::Failure);
    auto alias = [&](std::string key, const pmacro::TypeInfo& type) {
        auto start  = context.parse("using " + key + " = ");
        auto tokens = context.tokens(*type.type_id);
        auto end    = context.parse(";");
        return start && tokens && end && output->append(*start) && output->append(*tokens) &&
               output->append(*end);
    };
    if (! alias(prefix + "_result", function.return_type))
        return std::unexpected(pmacro::Error::Failure);
    std::string types = prefix + "_result", args, names, parameters, raw_parameters, raw_names;
    for (std::size_t i = 0; i < function.parameters.size(); ++i) {
        auto type = prefix + "_arg" + std::to_string(i), parameter = "__arg" + std::to_string(i);
        if (! alias(type, function.parameters[i].type))
            return std::unexpected(pmacro::Error::Failure);
        types += ',' + type;
        if (i) {
            args += ',';
            names += ',';
            parameters += ',';
            raw_parameters += ',';
            raw_names += ',';
        }
        args += type;
        names += parameter;
        parameters += type + ' ' + parameter;
        raw_parameters += "rstd::uint32_t " + parameter;
        raw_names += parameter;
    }
    auto quote = [](const std::string& text) {
        std::ostringstream out;
        out << std::quoted(text);
        return out.str();
    };
    std::string source, raw = "__wasmto_raw_" + name;
    auto        attribute = importing ? "[[clang::import_module(" + quote(module) +
                                            "),clang::import_name(" + quote(symbol) + ")]] "
                                      : "[[clang::export_name(" + quote(symbol) + ")]] ";
    std::string forwarding;
    for (std::size_t i = 0; i < function.parameters.size(); ++i) {
        if (i) forwarding += ',';
        forwarding += "static_cast<" + prefix + "_arg" + std::to_string(i) + "&&>(__arg" +
                      std::to_string(i) + ')';
    }
    if (! importing)
        source += "inline constexpr auto " + prefix + "_function=static_cast<" + prefix +
                  "_result(*)(" + args + ")>(&" + name + ");";
    auto lambda = "[](" + parameters + ")->" + prefix + "_result{return " + prefix + "_function" +
                  '(' + forwarding + ");}";
    if (! serde) {
        auto sig = prefix + "_signature";
        source += "using " + sig + "=wasmto::abi::Signature<" + (importing ? "true" : "false") +
                  ',' + std::to_string(flags) + ',' + types + ">;";
        source += "template<typename>struct " + raw + ";template<typename... Raw>struct " + raw +
                  "<wasmto::abi::Types<Raw...>>{" + attribute +
                  "static auto call(Raw... __wasmto_slots)noexcept->" + sig + "::Return";
        source += importing
                      ? ";};"
                      : "{return " + sig + "::export_call(" + lambda + ",__wasmto_slots...);}};";
        if (! importing)
            source += "[[gnu::used]]inline constexpr auto " + raw + "_keep=&" + raw + "<" + sig +
                      "::Parameters>::call;";
        raw += "<" + sig + "::Parameters>::call";
        source += "asm((wasmto::abi::binding_description<" + quote(identity) + ',' + quote(module) +
                  ',' + quote(ns) + ',' + quote(cls) + ',' + quote(js) + ',' + quote(symbol) + ',' +
                  (importing ? "true" : "false") + ',' + std::to_string(flags) + ',' + types +
                  ">()));";
    } else {
        auto record =
            metadata::BindingRecord { .kind         = importing ? metadata::RecordKind::Import
                                                                : metadata::RecordKind::Export,
                                      .flags        = metadata::Serde,
                                      .producer     = "wasmto-macro@0.1.0",
                                      .identity     = identity,
                                      .js_module    = module,
                                      .js_namespace = ns,
                                      .js_class     = cls,
                                      .js_name      = js,
                                      .wasm_symbol  = symbol,
                                      .result       = metadata::AbiType::JsValue,
                                      .arguments    = std::vector<metadata::AbiType>(
                                          function.parameters.size(), metadata::AbiType::JsValue) };
        auto encoded = metadata::encode(record);
        if (! encoded) return emit_error(context, input.attribute_span, encoded.error().message);
        source += "asm(R\"wasmto(.section .custom_section." +
                  std::string(metadata::BINDING_SECTION_NAME) + ",\"\",@\n" +
                  metadata::assembly_bytes(*encoded) + ".text\n)wasmto\");";
        source += "asm((wasmto::serde::binding_description<" + quote(identity) + ',' +
                  quote(quoted_call(arguments, "type_domain").value_or("wasmto")) + ',' +
                  (importing ? "true" : "false") + ',' + types + ">()));";
        source += "extern \"C\" " + attribute + "auto " + raw + '(' + raw_parameters +
                  ")noexcept->rstd::uint64_t";
        source += importing ? ";"
                            : "{return wasmto::serde::ExportCall<" + args + ">::call(" + lambda +
                                  (names.empty() ? "" : ',' + names) + ");}";
    }
    if (importing) {
        if (function.language_linkage == pmacro::LanguageLinkage::C) source += "extern \"C\" ";
        source += "[[gnu::used]] ";
        if (function.static_) source += "static ";
        if (function.inline_) source += "inline ";
        source += "auto " + name + '(' + parameters + ')';
        if (function.exception.state == pmacro::ExceptionState::NonThrowing) source += "noexcept";
        source += "->" + prefix + "_result{return " +
                  (serde ? "wasmto::serde::ImportCall<" + prefix + "_result>::call"
                         : prefix + "_signature::import_call") +
                  '(' + raw + (names.empty() ? "" : ',' + names) + ");}";
    }
    auto generated = context.parse(source);
    if (! generated || ! output->append(*generated) ||
        ! context.emit(pmacro::OutputLocation::AfterItem, *output))
        return std::unexpected(pmacro::Error::Failure);
    return input.item;
}
