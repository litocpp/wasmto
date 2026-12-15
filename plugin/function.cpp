module wasmto.plugin;

import std;
import lito.plugin;
import wasmto.metadata;

namespace wasmto::plugin
{
static auto supported_signature(const clang::FunctionDecl&      function,
                                const clang::FunctionProtoType& prototype) -> bool {
    if (function.isDependentContext() || function.getType()->isDependentType() ||
        function.getTemplatedKind() != clang::FunctionDecl::TK_NonTemplate ||
        function.isVariadic() || function.isConsteval() || prototype.getCallConv() != clang::CC_C)
        return false;
    switch (prototype.getExceptionSpecType()) {
    case clang::EST_DependentNoexcept:
    case clang::EST_Unevaluated:
    case clang::EST_Uninstantiated:
    case clang::EST_Unparsed: return false;
    default: return true;
    }
}

auto function_binding(const clang::FunctionDecl& function, const Options& options, bool definition)
    -> std::string {
    const auto  location = function.getLocation();
    const auto* lexical  = lito::plugin::lexical_context(function);
    if (! function.getIdentifier() || llvm::isa<clang::CXXMethodDecl>(function) || ! lexical ||
        ! lexical->isFileContext())
        return fail(function, location, "wasmto requires an available free-function signature");
    const auto* prototype = function.getType()->getAs<clang::FunctionProtoType>();
    if (! prototype || ! supported_signature(function, *prototype))
        return fail(function, location, "wasmto does not support this function signature");

    const bool importing = options.importing;
    if (importing == options.export_name.has_value())
        return fail(
            function, options.location, "wasmto bindgen requires either import or export_name");
    if (importing == definition)
        return fail(function,
                    location,
                    "wasmto import requires a declaration and export requires a definition");
    const unsigned flags = (options.method ? metadata::Method : 0) |
                           (options.getter ? metadata::Getter : 0) |
                           (options.async ? metadata::Async : 0);
    if (options.serde && (flags || function.isConstexpr()))
        return fail(
            function, options.location, "serde bindings do not support method/getter/async flags");
    if (options.object &&
        (importing || flags || function.isConstexpr() || options.js_class || options.js_namespace))
        return fail(function,
                    options.location,
                    "object functions require a synchronous unqualified export");

    const auto& context     = function.getASTContext();
    const auto  name        = function.getNameAsString();
    const auto  prefix      = "__wasmto_type_" + name;
    const auto  result      = prefix + "_result";
    const auto  return_type = lito::plugin::type_id(function.getReturnType(), context);
    if (return_type.empty()) {
        auto begin = function.getReturnTypeSourceRange().getBegin();
        return fail(function,
                    begin.isValid() ? begin : location,
                    "wasmto requires a representable explicit return type");
    }
    std::string source = "using " + result + " = " + return_type + ";";
    std::string args, names, parameters, raw_parameters, forwarding;
    for (unsigned i = 0; i < function.getNumParams(); ++i) {
        const auto* parameter = function.getParamDecl(i);
        const auto  spelling  = lito::plugin::type_id(parameter->getType(), context);
        if (parameter->isParameterPack() || spelling.empty())
            return fail(function,
                        parameter->getLocation(),
                        "wasmto requires a representable parameter type");
        const auto type     = prefix + "_arg" + std::to_string(i);
        const auto argument = "__arg" + std::to_string(i);
        source += "using " + type + " = " + spelling + ";";
        if (i) {
            args += ',';
            names += ',';
            parameters += ',';
            raw_parameters += ',';
            forwarding += ',';
        }
        args += type;
        names += argument;
        parameters += type + ' ' + argument;
        raw_parameters += "rstd::uint32_t " + argument;
        forwarding += "static_cast<" + type + "&&>(" + argument + ')';
    }
    const auto  types     = result + (args.empty() ? "" : ',' + args);
    const auto  module    = options.js_module.value_or(importing ? "wasmto" : "");
    const auto  ns        = options.js_namespace.value_or("");
    const auto  cls       = options.js_class.value_or("");
    const auto  js        = options.js_name.value_or(name);
    const auto  symbol    = importing ? "__wasmto_bindgen_" + name : *options.export_name;
    const auto  identity  = "wasmto::bindgen::" + function.getQualifiedNameAsString() +
                            (importing ? ":import" : ":export");
    const auto  attribute = importing ? "[[clang::import_module(" + quote(module) +
                                            "),clang::import_name(" + quote(symbol) + ")]] "
                                      : "[[clang::export_name(" + quote(symbol) + ")]] ";
    std::string lambda;
    if (! importing) {
        source += "inline constexpr auto " + prefix + "_function=static_cast<" + result + "(*)(" +
                  args + ")>(&" + name + ");";
        lambda = "[](" + parameters + ")->" + result + "{return " + prefix + "_function(" +
                 forwarding + ");}";
    }
    auto raw = "__wasmto_raw_" + name;
    if (! options.serde && ! options.object) {
        const auto sig = prefix + "_signature";
        const auto signature =
            std::string(importing ? "true" : "false") + ',' + std::to_string(flags) + ',' + types;
        source += "using " + sig + "=wasmto::abi::Signature<" + signature + ">;";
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
                  signature + ">()));";
    } else {
        const metadata::BindingRecord record {
            .kind         = importing ? metadata::RecordKind::Import : metadata::RecordKind::Export,
            .flags        = static_cast<std::uint8_t>((options.serde ? metadata::Serde : 0) |
                                                      (options.object ? metadata::Object : 0)),
            .operation    = options.object ? metadata::ObjectOperation::Function
                                           : metadata::ObjectOperation::None,
            .producer     = protocol::BINDING_PRODUCER,
            .identity     = identity,
            .js_module    = module,
            .js_namespace = ns,
            .js_class     = cls,
            .js_name      = js,
            .wasm_symbol  = symbol,
            .result       = metadata::AbiType::JsValue,
            .arguments =
                std::vector<metadata::AbiType>(function.getNumParams(), metadata::AbiType::JsValue)
        };
        auto assembly = binding_assembly(record);
        if (! assembly) return fail(function, options.location, assembly.error());
        source += *assembly;
        const auto policy =
            options.serde ? "wasmto::serde::ObjectValues" : "wasmto::objects::DirectValues";
        const auto domain = quote(options.type_domain.value_or("wasmto"));
        if (options.object)
            source += "asm((wasmto::objects::description<" + std::string(policy) + ',' +
                      quote(identity) + ',' + domain + ',' + types + ">()));";
        else
            source += "asm((wasmto::serde::binding_description<" + quote(identity) + ',' + domain +
                      ',' + (importing ? "true" : "false") + ',' + types + ">()));";
        source += "extern \"C\" " + attribute + "auto " + raw + '(' + raw_parameters +
                  ")noexcept->rstd::uint64_t";
        if (importing)
            source += ";";
        else {
            auto call = options.object ? "wasmto::objects::PolicyCall<" + std::string(policy) +
                                             (args.empty() ? "" : "," + args)
                                       : "wasmto::serde::ExportCall<" + args;
            source += "{return " + call + ">::call(" + lambda + (names.empty() ? "" : ',' + names) +
                      ");}";
        }
    }
    if (importing) {
        if (function.getLanguageLinkage() == clang::CLanguageLinkage) source += "extern \"C\" ";
        source += "[[gnu::used]] ";
        if (function.getStorageClass() == clang::SC_Static) source += "static ";
        if (function.isInlineSpecified()) source += "inline ";
        source += "auto " + name + '(' + parameters + ')';
        if (prototype->isNothrow()) source += "noexcept";
        source += "->" + result + "{return " +
                  (options.serde ? "wasmto::serde::ImportCall<" + result + ">::call"
                                 : prefix + "_signature::import_call") +
                  '(' + raw + (names.empty() ? "" : ',' + names) + ");}";
    }
    return source;
}
} // namespace wasmto::plugin
