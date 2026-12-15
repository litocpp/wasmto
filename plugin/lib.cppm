export module wasmto.plugin;

import std;
import lito.plugin;
import wasmto.metadata;

namespace wasmto::plugin
{
struct Options {
    clang::SourceLocation      location;
    bool                       importing {};
    bool                       method {};
    bool                       getter {};
    bool                       async {};
    bool                       serde {};
    bool                       object {};
    bool                       factory {};
    std::optional<std::string> export_name;
    std::optional<std::string> js_name;
    std::optional<std::string> js_module;
    std::optional<std::string> js_class;
    std::optional<std::string> js_namespace;
    std::optional<std::string> type_domain;
};

auto fail(const clang::Decl& declaration, clang::SourceLocation location, std::string_view message)
    -> std::string {
    lito::plugin::report_error(
        declaration.getASTContext().getDiagnostics(), location, llvm::StringRef(message));
    return {};
}

auto quote(std::string_view text) -> std::string {
    std::ostringstream out;
    out << std::quoted(text);
    return out.str();
}

auto binding_assembly(const metadata::BindingRecord& binding)
    -> std::expected<std::string, std::string> {
    auto encoded = metadata::encode(binding);
    if (! encoded) return std::unexpected(encoded.error().message);
    return "asm(R\"wasmto(.section .custom_section." + std::string(metadata::BINDING_SECTION_NAME) +
           ",\"\",@\n" + metadata::assembly_bytes(*encoded) + ".text\n)wasmto\");";
}

auto function_binding(const clang::FunctionDecl& function, const Options& options, bool definition)
    -> std::string;
auto object_bindings(const clang::CXXRecordDecl&                                     record,
                     const Options&                                                  options,
                     const std::unordered_map<const clang::CXXMethodDecl*, Options>& methods)
    -> std::string;
} // namespace wasmto::plugin
