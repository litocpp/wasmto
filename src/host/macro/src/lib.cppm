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

auto has_option(pmacro::TokenStream options, std::string_view name) -> bool {
    for (auto token : options)
        if (token.kind() == pmacro::TokenKind::Ident && token.spelling() == name) return true;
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
    bool        serde     = has_option(input.arguments, "serde"),
                importing = has_option(input.arguments, "import");
    bool        object    = has_option(input.arguments, "object");
    auto        exported  = quoted_call(arguments, "export_name");
    if (importing == exported.has_value())
        return emit_error(
            context, input.attribute_span, "wasmto bindgen requires either import or export_name");
    if ((importing && function.form != pmacro::FunctionForm::Declaration) ||
        (! importing && function.form != pmacro::FunctionForm::Definition))
        return emit_error(context,
                          input.item_span,
                          "wasmto import requires a declaration and export requires a definition");
    unsigned flags = (has_option(input.arguments, "method") ? metadata::Method : 0) |
                     (has_option(input.arguments, "getter") ? metadata::Getter : 0) |
                     (has_option(input.arguments, "async") ? metadata::Async : 0);
    if (serde && (flags || function.constexpr_))
        return emit_error(context,
                          input.attribute_span,
                          "serde bindings do not support method/getter/async flags");
    auto module = quoted_call(arguments, "js_module").value_or(importing ? "wasmto" : "");
    auto ns     = quoted_call(arguments, "js_namespace").value_or("");
    auto cls    = quoted_call(arguments, "js_class").value_or("");
    auto js     = quoted_call(arguments, "js_name").value_or(name);
    if (object && (importing || flags || function.constexpr_ || ! cls.empty() || ! ns.empty()))
        return emit_error(context,
                          input.attribute_span,
                          "object functions require a synchronous unqualified export");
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
    if (! serde && ! object) {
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
        auto record = metadata::BindingRecord {
            .kind  = importing ? metadata::RecordKind::Import : metadata::RecordKind::Export,
            .flags = static_cast<std::uint8_t>((serde ? metadata::Serde : 0) |
                                               (object ? metadata::Object : 0)),
            .operation =
                object ? metadata::ObjectOperation::Function : metadata::ObjectOperation::None,
            .producer     = "wasmto-macro@0.1.0",
            .identity     = identity,
            .js_module    = module,
            .js_namespace = ns,
            .js_class     = cls,
            .js_name      = js,
            .wasm_symbol  = symbol,
            .result       = metadata::AbiType::JsValue,
            .arguments    = std::vector<metadata::AbiType>(function.parameters.size(),
                                                           metadata::AbiType::JsValue)
        };
        auto encoded = metadata::encode(record);
        if (! encoded) return emit_error(context, input.attribute_span, encoded.error().message);
        source += "asm(R\"wasmto(.section .custom_section." +
                  std::string(metadata::BINDING_SECTION_NAME) + ",\"\",@\n" +
                  metadata::assembly_bytes(*encoded) + ".text\n)wasmto\");";
        auto policy = serde ? "wasmto::serde::ObjectValues" : "wasmto::objects::DirectValues";
        auto domain = quote(quoted_call(arguments, "type_domain").value_or("wasmto"));
        if (object)
            source += "asm((wasmto::objects::description<" + std::string(policy) + ',' +
                      quote(identity) + ',' + domain + ',' + types + ">()));";
        else
            source += "asm((wasmto::serde::binding_description<" + quote(identity) + ',' + domain +
                      ',' + (importing ? "true" : "false") + ',' + types + ">()));";
        source += "extern \"C\" " + attribute + "auto " + raw + '(' + raw_parameters +
                  ")noexcept->rstd::uint64_t";
        auto call = object ? "wasmto::objects::PolicyCall<" + std::string(policy) +
                                 (args.empty() ? "" : "," + args)
                           : "wasmto::serde::ExportCall<" + args;
        source += importing ? ";"
                            : "{return " + call + ">::call(" + lambda +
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

struct ObjectOptions {
    std::optional<std::string> name;
    bool                       factory = false;
    bool                       serde   = false;
    std::optional<std::string> domain;
};
auto object_options(pmacro::Context& context, const std::vector<pmacro::HelperInfo>& helpers)
    -> std::expected<std::optional<ObjectOptions>, std::string> {
    std::optional<ObjectOptions> result;
    for (const auto& helper : helpers) {
        if (helper.owner != "wasmto::object") continue;
        if (result || ! helper.arguments)
            return std::unexpected("invalid or duplicate object helper");
        auto tokens = context.tokens(*helper.arguments);
        if (! tokens) return std::unexpected("unavailable object helper");
        result.emplace();
        for (std::size_t i = 0; i < tokens->size(); ++i) {
            auto token = (*tokens)[i];
            if (token.kind() == pmacro::TokenKind::Punct && token.spelling() == ",") continue;
            if (token.kind() != pmacro::TokenKind::Ident)
                return std::unexpected("expected an object helper option");
            if (token.spelling() == "factory") {
                if (result->factory) return std::unexpected("duplicate factory option");
                result->factory = true;
            } else if (token.spelling() == "serde") {
                if (result->serde) return std::unexpected("duplicate serde option");
                result->serde = true;
            } else if (token.spelling() == "js_name" || token.spelling() == "type_domain") {
                auto  option  = std::string(token.spelling());
                auto& setting = option == "js_name" ? result->name : result->domain;
                if (setting || ++i == tokens->size())
                    return std::unexpected("invalid object " + option);
                auto group = (*tokens)[i];
                if (group.kind() != pmacro::TokenKind::Group ||
                    group.delimiter() != pmacro::Delimiter::Parenthesis)
                    return std::unexpected("object " + option + " requires parentheses");
                auto args = group.children();
                if (args.size() != 1 || args[0].kind() != pmacro::TokenKind::Literal)
                    return std::unexpected("object " + option + " requires one string literal");
                auto value = std::string(args[0].spelling());
                if (value.size() < 3 || value.front() != '"' || value.back() != '"' ||
                    value.find('\\') != std::string::npos)
                    return std::unexpected("object " + option +
                                           " requires an unescaped nonempty string");
                setting = value.substr(1, value.size() - 2);
            } else
                return std::unexpected("unsupported object option: " +
                                       std::string(token.spelling()));
        }
    }
    return result;
}
[[pmacro::define("wasmto")]]
auto object(pmacro::DeriveInput input, pmacro::Context& context) noexcept
    -> std::expected<pmacro::TokenStream, pmacro::Error> {
    auto snapshot = context.declaration();
    if (! snapshot || ! (*snapshot)->qualified_name || ! (*snapshot)->name)
        return emit_error(context, input.item_span, "wasmto object requires a named class");
    auto record = std::get_if<pmacro::RecordInfo>(&(*snapshot)->data);
    if (! record || record->dependent || record->has_bases ||
        record->kind == pmacro::RecordKind::Union)
        return emit_error(
            context, input.item_span, "wasmto object requires a non-template class without bases");
    if (! context.target_triple().starts_with("wasm32-unknown-unknown"))
        return emit_error(
            context, input.item_span, "wasmto object requires wasm32-unknown-unknown");
    auto options = object_options(context, (*snapshot)->helpers);
    if (! options) return emit_error(context, input.item_span, options.error());
    if (*options && ((*options)->factory || (*options)->serde || (*options)->domain))
        return emit_error(
            context, input.item_span, "factory/serde/type_domain apply only to methods");
    auto class_name = options->value_or(ObjectOptions {}).name.value_or(*(*snapshot)->name);
    for (const auto& field : record->fields) {
        auto settings = object_options(context, field.helpers);
        if (! settings || *settings)
            return emit_error(context, input.item_span, "object helpers cannot export fields");
    }
    auto qualified = "::" + *(*snapshot)->qualified_name;
    auto quote     = [](std::string_view value) {
        std::ostringstream out;
        out << std::quoted(std::string(value));
        return out.str();
    };
    std::string    prefix = "__wasmto_object_";
    constexpr char hex[]  = "0123456789abcdef";
    for (unsigned char c : *(*snapshot)->qualified_name) {
        prefix += hex[c >> 4];
        prefix += hex[c & 15];
    }
    auto output = context.stream();
    if (! output) return std::unexpected(pmacro::Error::Failure);
    auto append = [&](const std::string& text) {
        auto tokens = context.parse(text);
        return tokens && output->append(*tokens);
    };
    auto alias = [&](const std::string& name, const pmacro::TypeInfo& type) {
        if (! type.type_id) return false;
        auto tokens = context.tokens(*type.type_id);
        return append("using " + name + " = ") && tokens && output->append(*tokens) && append(";");
    };
    if (! append("constexpr auto wasmto_object_name(" + qualified +
                 "*) { return wasmto::protocol::Text(" + quote(class_name) + "); }"))
        return std::unexpected(pmacro::Error::Failure);
    std::set<std::string> names;
    std::size_t           index        = 0;
    auto                  emit_binding = [&](metadata::ObjectOperation operation,
                                             std::string               name,
                                             std::string               result,
                                             std::vector<std::string>  args,
                                             std::string               expression,
                                             const ObjectOptions&      settings = {}) -> bool {
        auto symbol   = prefix + "_" + std::to_string(index++);
        auto identity = "wasmto::object::" + *(*snapshot)->qualified_name + "::" + name;
        metadata::BindingRecord binding {
            .kind        = metadata::RecordKind::Export,
            .flags       = static_cast<std::uint8_t>(metadata::Object |
                                                     (settings.serde ? metadata::Serde : 0)),
            .operation   = operation,
            .producer    = "wasmto-macro@0.1.0",
            .identity    = identity,
            .js_class    = class_name,
            .js_name     = name,
            .wasm_symbol = symbol,
            .result      = metadata::AbiType::JsValue,
            .arguments   = std::vector<metadata::AbiType>(args.size(), metadata::AbiType::JsValue)
        };
        auto encoded = metadata::encode(binding);
        if (! encoded) return false;
        std::string types, parameters, raw, raw_names;
        for (std::size_t i = 0; i < args.size(); ++i) {
            if (i) {
                types += ',';
                parameters += ',';
                raw += ',';
                raw_names += ',';
            }
            types += args[i];
            parameters += args[i] + " a" + std::to_string(i);
            raw += "rstd::uint32_t r" + std::to_string(i);
            raw_names += "r" + std::to_string(i);
        }
        auto source = "asm(R\"wasmto(.section .custom_section." +
                      std::string(metadata::BINDING_SECTION_NAME) + ",\"\",@\n" +
                      metadata::assembly_bytes(*encoded) + ".text\n)wasmto\");";
        auto policy =
            settings.serde ? "wasmto::serde::ObjectValues" : "wasmto::objects::DirectValues";
        source += "asm((wasmto::objects::description<" + std::string(policy) + ',' +
                  quote(identity) + ',' + quote(settings.domain.value_or("wasmto")) + "," + result +
                  (types.empty() ? "" : "," + types) + ">()));";
        source += "extern \"C\" [[clang::export_name(" + quote(symbol) + ")]] auto " + symbol +
                  "(" + raw + ") noexcept -> rstd::uint64_t { return ";
        if (operation == metadata::ObjectOperation::Release)
            source += "wasmto::objects::release<" + qualified + ">(r0);}";
        else
            source += "wasmto::objects::PolicyCall<" + std::string(policy) +
                      (types.empty() ? "" : "," + types) + ">::call([](" + parameters + ")->" +
                      result + " { return " + expression + "; }" +
                      (raw_names.empty() ? "" : "," + raw_names) + ");}";
        return append(source);
    };
    for (const auto& method : record->methods) {
        auto settings = object_options(context, method.helpers);
        if (! settings) return emit_error(context, input.item_span, settings.error());
        if (! *settings) continue;
        if ((*settings)->domain && ! (*settings)->serde)
            return emit_error(context, input.item_span, "type_domain requires serde");
        const auto& f           = method.function;
        bool        constructor = method.kind == pmacro::MethodKind::Constructor;
        bool        factory     = (*settings)->factory;
        if (method.access != pmacro::Access::Public || method.implicit || method.virtual_ ||
            method.volatile_ || (! constructor && method.kind != pmacro::MethodKind::Ordinary) ||
            f.template_ || f.dependent || f.variadic || f.consteval_ ||
            ! f.default_calling_convention || f.form == pmacro::FunctionForm::Deleted ||
            (factory && (! f.static_ || constructor)))
            return emit_error(context,
                              method.source.diagnostic.value_or(input.item_span),
                              "unsupported wasmto object method");
        if (constructor && (*settings)->name)
            return emit_error(context, input.item_span, "constructor cannot be renamed");
        auto name = constructor ? "constructor" : (*settings)->name.value_or(method.name);
        if (name == "free" || (! constructor && name == "constructor") ||
            ! names.insert(name).second)
            return emit_error(context, input.item_span, "duplicate or reserved object method name");
        auto key    = prefix + "_type" + std::to_string(index);
        auto result = constructor ? "wasmto::Owned<" + qualified + ">" : key + "_result";
        if (! constructor && ! alias(result, f.return_type))
            return emit_error(
                context, input.item_span, "object method requires a representable return type");
        bool receiver  = ! constructor && ! f.static_;
        bool consuming = receiver && method.ref_qualifier == pmacro::RefQualifier::RValue;
        std::vector<std::string> args;
        if (receiver)
            args.push_back((consuming ? "wasmto::Owned<" : "wasmto::objects::Receiver<") +
                           qualified + ">");
        std::string method_args, forward;
        for (std::size_t i = 0; i < f.parameters.size(); ++i) {
            auto type = key + "_arg" + std::to_string(i);
            if (f.parameters[i].parameter_pack || ! alias(type, f.parameters[i].type))
                return emit_error(context,
                                  input.item_span,
                                  "object method requires representable value parameters");
            args.push_back(type);
            if (i) {
                method_args += ',';
                forward += ',';
            }
            method_args += type;
            forward +=
                "static_cast<" + type + "&&>(a" + std::to_string(i + (receiver ? 1 : 0)) + ")";
        }
        std::string expression;
        if (constructor)
            expression = result + "::make(" + forward + ")";
        else {
            std::string pointer =
                result + "(" + (receiver ? qualified + "::*" : "*") + ")(" + method_args + ")";
            if (receiver) {
                if (method.const_) pointer += " const";
                if (method.ref_qualifier == pmacro::RefQualifier::LValue) pointer += " &";
                if (consuming) pointer += " &&";
            }
            if (! append("inline constexpr auto " + key + "_method = static_cast<" + pointer +
                         ">(&" + qualified + "::" + method.name + ");"))
                return std::unexpected(pmacro::Error::Failure);
            expression =
                receiver ? "(" +
                               std::string(consuming ? "static_cast<" + qualified + "&&>(a0.get())"
                                                     : "a0.get()") +
                               ".*" + key + "_method)(" + forward + ")"
                         : key + "_method(" + forward + ")";
        }
        auto operation = constructor ? metadata::ObjectOperation::Constructor
                         : factory   ? metadata::ObjectOperation::Factory
                         : consuming ? metadata::ObjectOperation::Consume
                         : receiver  ? metadata::ObjectOperation::Method
                                     : metadata::ObjectOperation::Static;
        if (! emit_binding(operation, name, result, args, expression, **settings))
            return std::unexpected(pmacro::Error::Failure);
    }
    if (! emit_binding(metadata::ObjectOperation::Release,
                       "free",
                       "void",
                       { "wasmto::Owned<" + qualified + ">" },
                       ""))
        return std::unexpected(pmacro::Error::Failure);
    return *output;
}
