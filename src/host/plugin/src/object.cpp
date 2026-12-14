module wasmto.plugin;

import std;
import lito.plugin;
import wasmto.metadata;

namespace wasmto::plugin
{
namespace
{
auto supported_method(const clang::CXXMethodDecl& method, bool constructor, bool factory) -> bool {
    const auto* prototype = method.getType()->getAs<clang::FunctionProtoType>();
    if (! prototype || prototype->getCallConv() != clang::CC_C) return false;
    if (method.getAccess() == clang::AS_private || method.getAccess() == clang::AS_protected ||
        method.isImplicit() || method.isVirtual() || method.isVolatile() || method.isDeleted() ||
        method.isExplicitObjectMemberFunction() || (! constructor && ! method.getIdentifier()) ||
        method.getTemplatedKind() != clang::FunctionDecl::TK_NonTemplate ||
        method.isDependentContext() || method.getType()->isDependentType() || method.isVariadic() ||
        method.isConsteval())
        return false;
    return ! factory || method.isStatic();
}

auto object_prefix(std::string_view qualified_name) -> std::string {
    constexpr char hex[]  = "0123456789abcdef";
    std::string    prefix = "__wasmto_object_";
    for (unsigned char c : qualified_name) {
        prefix += hex[c >> 4];
        prefix += hex[c & 15];
    }
    return prefix;
}
} // namespace

auto object_bindings(const clang::CXXRecordDecl&                                     record,
                     const Options&                                                  options,
                     const std::unordered_map<const clang::CXXMethodDecl*, Options>& methods)
    -> std::string {
    if (! record.getIdentifier())
        return fail(record, options.location, "wasmto object requires a named class");
    if (record.isDependentContext() || llvm::isa<clang::ClassTemplateSpecializationDecl>(record) ||
        record.getNumBases() != 0 || record.isUnion())
        return fail(
            record, options.location, "wasmto object requires a non-template class without bases");
    if (options.factory || options.serde || options.type_domain)
        return fail(record, options.location, "factory/serde/type_domain apply only to methods");

    const auto class_name     = options.js_name.value_or(record.getNameAsString());
    const auto qualified_name = record.getQualifiedNameAsString();
    const auto qualified      = "::" + qualified_name;
    const auto prefix         = object_prefix(qualified_name);
    const auto owned          = "wasmto::Owned<" + qualified + ">";
    auto       source         = "constexpr auto wasmto_object_name(" + qualified +
                                "*) { return wasmto::protocol::Text(" + quote(class_name) + "); }";
    auto       alias          = [&](const std::string& name, clang::QualType type) {
        const auto id = lito::plugin::type_id(type, record.getASTContext());
        if (id.empty()) return false;
        source += "using " + name + " = " + id + ";";
        return true;
    };

    using Operation          = metadata::ObjectOperation;
    std::size_t index        = 0;
    auto        emit_binding = [&](Operation                       operation,
                                   const std::string&              name,
                                   const std::string&              result,
                                   const std::vector<std::string>& args,
                                   const std::string&              expression,
                                   const Options&                  settings) -> bool {
        const auto                    symbol   = prefix + "_" + std::to_string(index++);
        const auto                    identity = "wasmto::object::" + qualified_name + "::" + name;
        const metadata::BindingRecord binding {
            .kind        = metadata::RecordKind::Export,
            .flags       = static_cast<std::uint8_t>(metadata::Object |
                                                     (settings.serde ? metadata::Serde : 0)),
            .operation   = operation,
            .producer    = protocol::BINDING_PRODUCER,
            .identity    = identity,
            .js_class    = class_name,
            .js_name     = name,
            .wasm_symbol = symbol,
            .result      = metadata::AbiType::JsValue,
            .arguments   = std::vector<metadata::AbiType>(args.size(), metadata::AbiType::JsValue)
        };
        auto assembly = binding_assembly(binding);
        if (! assembly) {
            fail(record, settings.location, assembly.error());
            return false;
        }
        source += *assembly;
        std::string types, parameters, raw, raw_names;
        for (std::size_t i = 0; i < args.size(); ++i) {
            const auto number = std::to_string(i);
            if (i) {
                parameters += ',';
                raw += ',';
            }
            types += ',' + args[i];
            parameters += args[i] + " a" + number;
            raw += "rstd::uint32_t r" + number;
            raw_names += ",r" + number;
        }
        const std::string policy =
            settings.serde ? "wasmto::serde::ObjectValues" : "wasmto::objects::DirectValues";
        source += "asm((wasmto::objects::description<" + policy + ',' + quote(identity) + ',' +
                  quote(settings.type_domain.value_or("wasmto")) + ',' + result + types + ">()));";
        source += "extern \"C\" [[clang::export_name(" + quote(symbol) + ")]] auto " + symbol +
                  "(" + raw + ") noexcept -> rstd::uint64_t { return ";
        if (operation == Operation::Release)
            source += "wasmto::objects::release<" + qualified + ">(r0);}";
        else
            source += "wasmto::objects::PolicyCall<" + policy + types + ">::call([](" + parameters +
                      ")->" + result + " { return " + expression + "; }" + raw_names + ");}";
        return true;
    };

    std::unordered_set<std::string> names;
    for (const auto* child : record.decls()) {
        const auto* method = llvm::dyn_cast_or_null<clang::CXXMethodDecl>(child->getAsFunction());
        if (! method) continue;
        const auto found = methods.find(method);
        if (found == methods.end()) continue;
        const auto& settings = found->second;
        if (settings.type_domain && ! settings.serde)
            return fail(*method, settings.location, "type_domain requires serde");
        const bool constructor = llvm::isa<clang::CXXConstructorDecl>(method);
        if (! supported_method(*method, constructor, settings.factory))
            return fail(*method, method->getLocation(), "unsupported wasmto object method");
        if (constructor && settings.js_name)
            return fail(*method, settings.location, "constructor cannot be renamed");
        const auto method_name = method->getNameAsString();
        const auto name = constructor ? "constructor" : settings.js_name.value_or(method_name);
        if (name == "free" || (! constructor && name == "constructor") ||
            ! names.insert(name).second)
            return fail(*method, settings.location, "duplicate or reserved object method name");

        const auto key    = prefix + "_type" + std::to_string(index);
        const auto result = constructor ? owned : key + "_result";
        if (! constructor && ! alias(result, method->getReturnType()))
            return fail(*method,
                        method->getLocation(),
                        "object method requires a representable return type");
        const bool receiver  = ! constructor && ! method->isStatic();
        const bool consuming = receiver && method->getRefQualifier() == clang::RQ_RValue;
        std::vector<std::string> args;
        if (receiver)
            args.push_back(consuming ? owned : "wasmto::objects::Receiver<" + qualified + ">");
        std::string method_args, forward;
        for (unsigned i = 0; i < method->getNumParams(); ++i) {
            const auto* parameter = method->getParamDecl(i);
            const auto  type      = key + "_arg" + std::to_string(i);
            if (parameter->isParameterPack() || ! alias(type, parameter->getType()))
                return fail(*method,
                            parameter->getLocation(),
                            "object method requires representable value parameters");
            if (i) {
                method_args += ',';
                forward += ',';
            }
            method_args += type;
            forward += "static_cast<" + type + "&&>(a" + std::to_string(args.size()) + ")";
            args.push_back(type);
        }
        std::string expression;
        if (constructor)
            expression = result + "::make(" + forward + ")";
        else {
            auto pointer =
                result + "(" + (receiver ? qualified + "::*" : "*") + ")(" + method_args + ")";
            if (receiver) {
                if (method->isConst()) pointer += " const";
                if (method->getRefQualifier() == clang::RQ_LValue) pointer += " &";
                if (consuming) pointer += " &&";
            }
            source += "inline constexpr auto " + key + "_method = static_cast<" + pointer + ">(&" +
                      qualified + "::" + method_name + ");";
            if (receiver) {
                const auto self =
                    consuming ? "static_cast<" + qualified + "&&>(a0.get())" : "a0.get()";
                expression = "(" + self + ".*" + key + "_method)(" + forward + ")";
            } else
                expression = key + "_method(" + forward + ")";
        }
        const auto operation = constructor        ? Operation::Constructor
                               : settings.factory ? Operation::Factory
                               : consuming        ? Operation::Consume
                               : receiver         ? Operation::Method
                                                  : Operation::Static;
        if (! emit_binding(operation, name, result, args, expression, settings)) return {};
    }
    if (! emit_binding(Operation::Release, "free", "void", { owned }, "", options)) return {};
    return source;
}
} // namespace wasmto::plugin
