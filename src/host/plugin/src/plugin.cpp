module wasmto.plugin;

import std;
import lito.plugin;

namespace wasmto::plugin
{
namespace
{
enum class Attribute
{
    Bindgen,
    Object,
    Method
};

auto parse_options(clang::Sema& sema, const clang::ParsedAttr& attribute, Attribute kind)
    -> std::optional<Options> {
    auto error = [&](clang::SourceLocation location,
                     std::string_view      message) -> std::optional<Options> {
        lito::plugin::report_error(sema.getDiagnostics(), location, llvm::StringRef(message));
        return {};
    };
    auto& pp   = sema.getPreprocessor();
    auto  name = sema.getSourceManager().getSpellingLoc(attribute.getRange().getEnd());
    llvm::SmallVector<clang::Token> tokens;
    if (! lito::plugin::lex_attribute_arguments(pp, name, tokens))
        return error(attribute.getLoc(), "invalid wasmto attribute arguments");
    Options options { .location = attribute.getLoc() };
    if (tokens.empty()) return options;
    auto args = llvm::ArrayRef<clang::Token>(tokens).drop_front().drop_back();
    while (! args.empty()) {
        const auto location = args.front().getLocation();
        if (! args.front().is(clang::tok::raw_identifier))
            return error(location, "expected a wasmto option");
        const auto key                    = args.front().getRawIdentifier();
        args                              = args.drop_front();
        bool*                       flag  = nullptr;
        std::optional<std::string>* value = nullptr;
        if (key == "serde")
            flag = &options.serde;
        else if (key == "js_name")
            value = &options.js_name;
        else if (key == "type_domain")
            value = &options.type_domain;
        else if (kind != Attribute::Bindgen) {
            if (key == "factory")
                flag = &options.factory;
            else
                return error(location, "unsupported object option: " + key.str());
        } else if (key == "import")
            flag = &options.importing;
        else if (key == "method")
            flag = &options.method;
        else if (key == "getter")
            flag = &options.getter;
        else if (key == "async")
            flag = &options.async;
        else if (key == "object")
            flag = &options.object;
        else if (key == "export_name")
            value = &options.export_name;
        else if (key == "js_namespace")
            value = &options.js_namespace;
        else if (key == "js_class")
            value = &options.js_class;
        else if (key == "js_module")
            value = &options.js_module;
        else
            return error(location, "unsupported bindgen option: " + key.str());

        if (flag ? *flag : value->has_value())
            return error(location, "duplicate " + key.str() + " option");
        if (flag) {
            *flag = true;
        } else {
            if (args.size() < 3 || ! args[0].is(clang::tok::l_paren) ||
                ! args[2].is(clang::tok::r_paren))
                return error(location, key.str() + " requires one string literal");
            auto decoded = lito::plugin::string_literal(pp, args[1]);
            if (! decoded) return error(location, key.str() + " requires one string literal");
            if (decoded->empty() || std::ranges::any_of(*decoded, [](unsigned char c) {
                    return c < 32;
                }))
                return error(location,
                             key.str() + " requires a nonempty string without control characters");
            *value = std::move(decoded);
            args   = args.drop_front(3);
        }
        if (args.empty()) break;
        if (! args.front().is(clang::tok::comma))
            return error(args.front().getLocation(), "expected ',' between wasmto options");
        args = args.drop_front();
    }
    return options;
}

auto function_end(clang::Preprocessor& pp, const clang::Token& current) -> clang::SourceLocation {
    if (current.is(clang::tok::semi)) return current.getLocation();
    // Look ahead through the active preprocessor branch, including nested bodies.
    unsigned depth = 1;
    for (unsigned i = 0;; ++i) {
        const auto& token = pp.LookAhead(i);
        if (token.is(clang::tok::eof)) return {};
        if (token.is(clang::tok::l_brace)) ++depth;
        if (token.is(clang::tok::r_brace) && --depth == 0) return token.getLocation();
    }
}

class Compilation;
thread_local std::unordered_map<clang::Sema*, Compilation*> compilations;

class Compilation final : public clang::SemaConsumer {
public:
    explicit Compilation(clang::CompilerInstance& compiler)
        : compiler_(compiler),
          wasm32_(compiler.getTarget().getTriple().str().starts_with("wasm32-unknown-unknown")) {}
    auto InitializeSema(clang::Sema& sema) -> void override {
        sema_ = &sema;
        compilations.emplace(sema_, this);
    }
    auto ForgetSema() -> void override {
        compilations.erase(sema_);
        sema_ = nullptr;
    }

    auto apply(clang::Decl& declaration, Attribute kind, Options options) -> bool {
        const auto location = options.location;
        if (! wasm32_)
            return error(location,
                         kind == Attribute::Bindgen
                             ? "wasmto bindgen requires wasm32-unknown-unknown"
                             : "wasmto object requires wasm32-unknown-unknown");
        if (kind == Attribute::Object) {
            auto* record = llvm::dyn_cast<clang::CXXRecordDecl>(&declaration);
            if (! record || ! record->getIdentifier())
                return error(location, "wasmto object requires a named class");
            const auto* context = lito::plugin::lexical_context(declaration);
            if (! context || ! context->isFileContext() || record->isInAnonymousNamespace())
                return error(
                    location,
                    "wasmto object requires a class in a named namespace or at global scope");
            if (! objects_.try_emplace(record, PendingObject { .options = std::move(options) })
                      .second)
                return error(location, "duplicate wasmto::object attribute");
            return true;
        }
        auto* function = declaration.getAsFunction();
        if (kind == Attribute::Method) {
            if (llvm::isa<clang::FieldDecl>(declaration))
                return error(location, "wasmto::method cannot export fields");
            auto* method = llvm::dyn_cast_or_null<clang::CXXMethodDecl>(function);
            auto  parent = method ? objects_.find(method->getParent()) : objects_.end();
            if (parent == objects_.end())
                return error(location, "wasmto::method requires a wasmto::object class");
            if (! parent->second.methods.try_emplace(method, std::move(options)).second)
                return error(location, "duplicate wasmto::method attribute");
            return true;
        }
        if (! function || llvm::isa<clang::CXXMethodDecl>(function))
            return error(location, "wasmto requires an available free-function signature");
        if (! functions_.insert(function).second)
            return error(location, "duplicate wasmto::bindgen attribute");
        auto&       pp      = compiler_.getPreprocessor();
        const auto* current = lito::plugin::current_token(pp);
        if (! current || ! current->isOneOf(clang::tok::semi, clang::tok::l_brace))
            return error(location, "wasmto bindgen requires a function declaration or definition");
        auto source = function_binding(*function, options, current->is(clang::tok::l_brace));
        if (source.empty()) return false;
        return insert(location, function_end(pp, *current), source);
    }

    auto HandleTagDeclDefinition(clang::TagDecl* tag) -> void override {
        if (objects_.empty()) return;
        const auto* record = llvm::dyn_cast<clang::CXXRecordDecl>(tag);
        if (! record) return;
        auto entry = objects_.extract(record);
        if (! entry || compiler_.getDiagnostics().hasErrorOccurred()) return;
        const auto& [options, methods] = entry.mapped();
        auto source                    = object_bindings(*record, options, methods);
        if (source.empty()) return;
        auto&       pp      = compiler_.getPreprocessor();
        const auto* current = lito::plugin::current_token(pp);
        if (current && current->is(clang::tok::r_brace)) current = &pp.LookAhead(0);
        if (! current || ! current->is(clang::tok::semi)) {
            error(options.location, "wasmto object requires a class definition followed by ';'");
            return;
        }
        insert(options.location, current->getLocation(), source);
    }
    auto HandleTranslationUnit(clang::ASTContext&) -> void override {
        if (compiler_.getDiagnostics().hasErrorOccurred()) return;
        for (const auto& [_, pending] : objects_)
            error(pending.options.location, "wasmto object requires a complete class definition");
    }

private:
    auto insert(clang::SourceLocation location,
                clang::SourceLocation anchor,
                const std::string&    source) -> bool {
        auto& pp      = compiler_.getPreprocessor();
        auto& manager = compiler_.getSourceManager();
        auto  file =
            manager.createFileID(llvm::MemoryBuffer::getMemBufferCopy(source, "<wasmto-output>"));
        auto tokens = lito::plugin::lex_file(pp, file);
        // Preserve generated spelling while pointing instantiation diagnostics at the attribute.
        const auto expansion = manager.createExpansionLoc(
            manager.getLocForStartOfFile(file), location, location, source.size());
        for (auto& token : tokens)
            token.setLocation(
                expansion.getLocWithOffset(manager.getFileOffset(token.getLocation())));
        if (tokens.empty() || ! lito::plugin::insert_after(pp, anchor, tokens))
            return error(location, "cannot insert wasmto bindings after this declaration");
        return true;
    }
    auto error(clang::SourceLocation location, llvm::StringRef message) -> bool {
        lito::plugin::report_error(compiler_.getDiagnostics(), location, message);
        return false;
    }
    struct PendingObject {
        Options                                                  options;
        std::unordered_map<const clang::CXXMethodDecl*, Options> methods;
    };
    clang::CompilerInstance&                                       compiler_;
    bool                                                           wasm32_;
    clang::Sema*                                                   sema_ {};
    std::unordered_map<const clang::CXXRecordDecl*, PendingObject> objects_;
    std::unordered_set<const clang::FunctionDecl*>                 functions_;
};

template<Attribute Kind>
class BindingAttribute final : public clang::ParsedAttrInfo {
public:
    BindingAttribute() {
        OptArgs = 15;
        static constexpr Spelling spellings[] { { clang::ParsedAttr::AS_CXX11,
                                                  Kind == Attribute::Bindgen ? "wasmto::bindgen"
                                                  : Kind == Attribute::Object
                                                      ? "wasmto::object"
                                                      : "wasmto::method" } };
        Spellings = spellings;
    }
    auto handleDeclAttribute(clang::Sema&             sema,
                             clang::Decl*             declaration,
                             const clang::ParsedAttr& attribute) const -> AttrHandling override {
        auto active = compilations.find(&sema);
        if (active == compilations.end()) {
            lito::plugin::report_error(sema.getDiagnostics(),
                                       attribute.getLoc(),
                                       "wasmto attribute requires an active wasmto plugin");
            return AttributeNotApplied;
        }
        auto options = parse_options(sema, attribute, Kind);
        if (! options || ! active->second->apply(*declaration, Kind, std::move(*options)))
            return AttributeNotApplied;
        return AttributeApplied;
    }
};

class Plugin final : public clang::PluginASTAction {
    auto CreateASTConsumer(clang::CompilerInstance& compiler, llvm::StringRef)
        -> std::unique_ptr<clang::ASTConsumer> override {
        return std::make_unique<Compilation>(compiler);
    }
    auto ParseArgs(const clang::CompilerInstance&, const std::vector<std::string>& args)
        -> bool override {
        return args.empty();
    }
    auto getActionType() -> ActionType override { return AddBeforeMainAction; }
};

clang::ParsedAttrInfoRegistry::Add<BindingAttribute<Attribute::Bindgen>>
    bindgen("wasmto::bindgen", "binds a free function to JavaScript");
clang::ParsedAttrInfoRegistry::Add<BindingAttribute<Attribute::Object>>
    object("wasmto::object", "exposes an owned class to JavaScript");
clang::ParsedAttrInfoRegistry::Add<BindingAttribute<Attribute::Method>>
    method("wasmto::method", "exposes a constructor or method to JavaScript");
clang::FrontendPluginRegistry::Add<Plugin> plugin("wasmto-plugin", "generates wasmto bindings");
} // namespace
} // namespace wasmto::plugin
