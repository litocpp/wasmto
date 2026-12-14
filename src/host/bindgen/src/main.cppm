export module wasmto.bindgen;

import std;
import wasmto.bindgen.wasm;
import wasmto.metadata;
import :codecs;
import :objects;

namespace metadata = wasmto::metadata;
namespace bindgen  = wasmto::bindgen;

struct Options {
    std::filesystem::path input;
    std::filesystem::path output;
    std::filesystem::path response;
    std::string           target;
    std::string           profile;
    std::string           package;
    std::string           kind;
    std::string           name;
};

auto argument_value(int argc, char** argv, std::string_view name) -> std::string_view {
    for (auto index = 1; index + 1 < argc; ++index) {
        if (std::string_view(argv[index]) == name) return argv[index + 1];
    }
    return {};
}

auto parse_options(int argc, char** argv) -> std::expected<Options, std::string> {
    if (argument_value(argc, argv, "--lito-artifact-processor") != "1") {
        return std::unexpected("unsupported artifact processor protocol");
    }
    auto input    = argument_value(argc, argv, "--input");
    auto output   = argument_value(argc, argv, "--output");
    auto response = argument_value(argc, argv, "--response");
    auto target   = argument_value(argc, argv, "--target");
    auto profile  = argument_value(argc, argv, "--profile");
    auto package  = argument_value(argc, argv, "--package");
    auto kind     = argument_value(argc, argv, "--kind");
    auto name     = argument_value(argc, argv, "--name");
    if (input.empty() || output.empty() || response.empty() || target.empty() || profile.empty() ||
        package.empty() || kind.empty() || name.empty()) {
        return std::unexpected("artifact processor invocation is missing a required argument");
    }
    if (! target.starts_with("wasm32-unknown-unknown")) {
        return std::unexpected("wasmto-bindgen only supports wasm32-unknown-unknown");
    }
    return Options {
        .input    = std::filesystem::path(input),
        .output   = std::filesystem::path(output),
        .response = std::filesystem::path(response),
        .target   = std::string(target),
        .profile  = std::string(profile),
        .package  = std::string(package),
        .kind     = std::string(kind),
        .name     = std::string(name),
    };
}

auto read_binary(const std::filesystem::path& path)
    -> std::expected<std::vector<std::uint8_t>, std::string> {
    auto input = std::ifstream(path, std::ios::binary | std::ios::ate);
    if (! input) return std::unexpected("cannot open input Wasm module");
    auto end = input.tellg();
    if (end < 0) return std::unexpected("cannot determine input Wasm size");
    auto bytes = std::vector<std::uint8_t>(static_cast<std::size_t>(end));
    input.seekg(0);
    if (! bytes.empty()) {
        input.read(reinterpret_cast<char*>(bytes.data()),
                   static_cast<std::streamsize>(bytes.size()));
    }
    if (! input) return std::unexpected("cannot read input Wasm module");
    return bytes;
}

auto write_binary(const std::filesystem::path& path, std::span<const std::uint8_t> bytes)
    -> std::expected<void, std::string> {
    auto output = std::ofstream(path, std::ios::binary | std::ios::trunc);
    if (! output) return std::unexpected("cannot create output Wasm module");
    if (! bytes.empty()) {
        output.write(reinterpret_cast<const char*>(bytes.data()),
                     static_cast<std::streamsize>(bytes.size()));
    }
    if (! output) return std::unexpected("cannot write output Wasm module");
    return {};
}

auto write_text(const std::filesystem::path& path, std::string_view value)
    -> std::expected<void, std::string> {
    auto output = std::ofstream(path, std::ios::binary | std::ios::trunc);
    if (! output) return std::unexpected("cannot create generated text output");
    output.write(value.data(), static_cast<std::streamsize>(value.size()));
    if (! output) return std::unexpected("cannot write generated text output");
    return {};
}

auto js_quote(std::string_view value) -> std::string {
    constexpr char digits[] = "0123456789abcdef";
    auto           result   = std::string { "\"" };
    for (auto byte : value) {
        auto value_byte = static_cast<unsigned char>(byte);
        if (byte == '"' || byte == '\\') {
            result += '\\';
            result += byte;
        } else if (byte == '\n') {
            result += "\\n";
        } else if (byte == '\r') {
            result += "\\r";
        } else if (byte == '\t') {
            result += "\\t";
        } else if (value_byte < 0x20) {
            result += "\\u00";
            result += digits[value_byte >> 4];
            result += digits[value_byte & 0x0f];
        } else {
            result += byte;
        }
    }
    result += '"';
    return result;
}

auto js_identifier(std::string_view value) noexcept -> bool {
    if (value.empty()) return false;
    auto first = static_cast<unsigned char>(value[0]);
    if (! std::isalpha(first) && value[0] != '_' && value[0] != '$') return false;
    for (auto index = std::size_t { 1 }; index < value.size(); ++index) {
        auto byte = static_cast<unsigned char>(value[index]);
        if (! std::isalnum(byte) && value[index] != '_' && value[index] != '$') return false;
    }
    return true;
}

auto write_import_result(const metadata::BindingRecord& record, std::string_view pointer)
    -> std::string {
    const auto type = record.result;
    auto       view = "new DataView(wasm.memory.buffer)";
    switch (type) {
    case metadata::AbiType::Bool:
        return std::string(view) + ".setUint32(" + std::string(pointer) +
               ", result ? 1 : 0, true);";
    case metadata::AbiType::I32:
        return std::string(view) + ".setInt32(" + std::string(pointer) + ", result, true);";
    case metadata::AbiType::U32:
        return std::string(view) + ".setUint32(" + std::string(pointer) + ", result, true);";
    case metadata::AbiType::F32:
        return std::string(view) + ".setFloat32(" + std::string(pointer) + ", result, true);";
    case metadata::AbiType::F64:
        return std::string(view) + ".setFloat64(" + std::string(pointer) + ", result, true);";
    case metadata::AbiType::String:
        return std::string(view) + ".setBigUint64(" + std::string(pointer) +
               ", packString(String(result)), true);";
    case metadata::AbiType::Bytes:
        return std::string(view) + ".setBigUint64(" + std::string(pointer) +
               ", packBytes(result), true);";
    case metadata::AbiType::JsValue:
        return std::string(view) + ".setUint32(" + std::string(pointer) + ", " +
               std::string((record.flags & metadata::BindingFlag::Optional)
                               ? "result == null ? 0 : addObject(result)"
                               : "addObject(result)") +
               ", true);";
    case metadata::AbiType::Promise:
        return std::string(view) + ".setUint32(" + std::string(pointer) +
               ", promise(result), true);";
    case metadata::AbiType::NullableString:
        return std::string(view) + ".setBigUint64(" + std::string(pointer) +
               ", result == null ? 0n : packString(result), true);";
    case metadata::AbiType::Void: return "void result;";
    default: break;
    }
    return {};
}

auto generated_javascript(const metadata::BindingGraph& model)
    -> std::expected<std::string, std::string> {
    const auto&                                                        records = model.bindings;
    const auto&                                                        graph   = model.types;
    const std::set<std::string_view>                                   reserved { "wasm",
                                                                                  "slab",
                                                                                  "slabNext",
                                                                                  "addObject",
                                                                                  "getObject",
                                                                                  "dropObject",
                                                                                  "CodecError",
                                                                                  "BindingImports",
                                                                                  "CodecLimits",
                                                                                  "codecs",
                                                                                  "valueSchemas",
                                                                                  "valueKinds",
                                                                                  "valueDecoder",
                                                                                  "utf8",
                                                                                  "bytes",
                                                                                  "typedView",
                                                                                  "promise",
                                                                                  "lowerString",
                                                                                  "lowerBytes",
                                                                                  "packString",
                                                                                  "packBytes",
                                                                                  "takeString",
                                                                                  "takeBytes",
                                                                                  "takeObject",
                                                                                  "caughtValue",
                                                                                  "makeImports",
                                                                                  "init",
                                                                                  "JSON",
                                                                                  "Object",
                                                                                  "Array",
                                                                                  "Number",
                                                                                  "BigInt",
                                                                                  "Promise",
                                                                                  "WebAssembly",
                                                                                  "TextDecoder",
                                                                                  "TextEncoder",
                                                                                  "Uint8Array",
                                                                                  "Float32Array",
                                                                                  "Uint32Array",
                                                                                  "DataView",
                                                                                  "ArrayBuffer",
                                                                                  "String",
                                                                                  "Boolean",
                                                                                  "queueMicrotask",
                                                                                  "navigator",
                                                                                  "URL",
                                                                                  "Response",
                                                                                  "fetch",
                                                                                  "Error",
                                                                                  "TypeError",
                                                                                  "RangeError",
                                                                                  "Math",
                                                                                  "class",
                                                                                  "function",
                                                                                  "return",
                                                                                  "default",
                                                                                  "export",
                                                                                  "import",
                                                                                  "const",
                                                                                  "let",
                                                                                  "var",
                                                                                  "new",
                                                                                  "this",
                                                                                  "super",
                                                                                  "extends",
                                                                                  "await",
                                                                                  "yield",
                                                                                  "delete",
                                                                                  "void",
                                                                                  "typeof",
                                                                                  "instanceof",
                                                                                  "in",
                                                                                  "of",
                                                                                  "enum",
                                                                                  "implements",
                                                                                  "interface",
                                                                                  "package",
                                                                                  "private",
                                                                                  "protected",
                                                                                  "public",
                                                                                  "static",
                                                                                  "null",
                                                                                  "true",
                                                                                  "false",
                                                                                  "break",
                                                                                  "case",
                                                                                  "catch",
                                                                                  "continue",
                                                                                  "debugger",
                                                                                  "do",
                                                                                  "else",
                                                                                  "finally",
                                                                                  "for",
                                                                                  "if",
                                                                                  "switch",
                                                                                  "throw",
                                                                                  "try",
                                                                                  "while",
                                                                                  "with",
                                                                                  "Set",
                                                                                  "WeakMap",
                                                                                  "objectStates",
                                                                                  "objectClasses",
                                                                                  "objectLive",
                                                                                  "objectPending",
                                                                                  "objectActive",
                                                                                  "objectCall",
                                                                                  "objectState",
                                                                                  "objectWrap",
                                                                                  "objectToken",
                                                                                  "undefined",
                                                                                  "NaN",
                                                                                  "Infinity" };
    std::set<std::string>                                              exports;
    std::map<std::vector<std::string>, const metadata::BindingRecord*> paths;
    for (const auto& record : records) {
        if (record.kind == metadata::RecordKind::Export &&
            (! (record.flags & metadata::Object) ||
             record.operation == metadata::ObjectOperation::Function)) {
            if (reserved.contains(record.js_name))
                return std::unexpected("JS export conflicts with generated symbol: " +
                                       record.js_name);
            if (! exports.insert(record.js_name).second)
                return std::unexpected("duplicate JS export: " + record.js_name);
        } else if (record.kind == metadata::RecordKind::Import &&
                   ! (record.flags & metadata::Method)) {
            std::vector<std::string> path;
            if (! record.js_namespace.empty()) path.push_back(record.js_namespace);
            if (! record.js_class.empty()) path.push_back(record.js_class);
            path.push_back(record.js_name);
            for (const auto& [previous, other] : paths) {
                if (previous == path) {
                    const auto& left = *std::ranges::find(
                        graph.functions, record.identity, &metadata::FunctionType::identity);
                    const auto& right = *std::ranges::find(
                        graph.functions, other->identity, &metadata::FunctionType::identity);
                    if (left.result == right.result && left.arguments == right.arguments &&
                        record.flags == other->flags)
                        continue;
                }
                auto size = std::min(path.size(), previous.size());
                if (std::equal(path.begin(), path.begin() + size, previous.begin()))
                    return std::unexpected("conflicting JS import path: " + record.js_name);
            }
            paths.emplace(std::move(path), &record);
        }
    }
    for (const auto& cls : model.classes) {
        if (! js_identifier(cls.name) || reserved.contains(cls.name) ||
            ! exports.insert(cls.name).second)
            return std::unexpected("invalid or conflicting JS class name: " + cls.name);
        for (auto i : cls.members) {
            const auto& member = records[i];
            if (! js_identifier(member.js_name) || member.js_name == "prototype" ||
                member.js_name == "then" || member.js_name == "__wasmtoBrand")
                return std::unexpected("invalid or reserved JS method name: " + member.js_name);
        }
    }
    auto output = std::string {
        "let wasm;\n"
        "const slab = [undefined, null, true, false];\n"
        "let slabNext = slab.length;\n"
        "function addObject(value) { if (value === undefined) return 0; if (value === null) return "
        "1; "
        "if (value === true) return 2; if (value === false) return 3; if (slabNext === "
        "slab.length) { "
        "slab.push(value); "
        "slabNext = slab.length; return slab.length - 1; } const index = "
        "slabNext; slabNext = "
        "slab[index]; slab[index] = value; return index; }\n"
        "function getObject(index) { return slab[index]; }\n"
        "function dropObject(index) { if (index < 4) return; slab[index] = "
        "slabNext; slabNext = "
        "index; }\n"
        "function utf8(ptr, len) { return new TextDecoder('utf-8', { ignoreBOM: true }).decode(new "
        "Uint8Array(wasm.memory.buffer, ptr, len)); }\n"
        "function bytes(ptr, len) { return new Uint8Array(wasm.memory.buffer, "
        "ptr, len); }\n"
        "function typedView(Type, ptr, count) { ptr >>>= 0; count >>>= 0; const size = count * "
        "Type.BYTES_PER_ELEMENT; const buffer = wasm.memory.buffer; if (ptr % "
        "Type.BYTES_PER_ELEMENT || ptr > buffer.byteLength || size > buffer.byteLength - ptr) "
        "throw new RangeError('Invalid borrowed buffer'); return new Type(buffer, ptr, count); }\n"
        "function promise(value) { return addObject(Promise.resolve(value)); }\n"
        "function lowerString(value) { const data = new "
        "TextEncoder().encode(value); const ptr = "
        "wasm.__rstd_alloc(data.length, 1); bytes(ptr, data.length).set(data); "
        "return [ptr, "
        "data.length]; }\n"
        "function lowerBytes(value) { const data = new Uint8Array(value); const "
        "ptr = "
        "wasm.__rstd_alloc(data.length, 1); bytes(ptr, data.length).set(data); "
        "return [ptr, "
        "data.length]; }\n"
        "function packString(value) { const [ptr, len] = lowerString(value); "
        "return "
        "(BigInt(len) << 32n) | BigInt(ptr); }\n"
        "function packBytes(value) { const [ptr, len] = lowerBytes(value); "
        "return "
        "(BigInt(len) << 32n) | BigInt(ptr); }\n"
        "function takeString(value) { const packed = BigInt.asUintN(64, value); "
        "const ptr = "
        "Number(packed & 0xffffffffn); const len = Number(packed >> 32n); const "
        "result = "
        "utf8(ptr, len); wasm.__rstd_dealloc(ptr, len, 1); return result; }\n"
        "function takeBytes(value) { const packed = BigInt.asUintN(64, value); "
        "const ptr = "
        "Number(packed & 0xffffffffn); const len = Number(packed >> 32n); const "
        "result = "
        "bytes(ptr, len).slice(); wasm.__rstd_dealloc(ptr, len, 1); return "
        "result; }\n"
        "function takeObject(handle) { const value = getObject(handle); "
        "dropObject(handle); return "
        "value; }\n"
        "function caughtValue(action) { try { return BigInt(addObject(action())); } catch(error) { "
        "return (BigInt(addObject(error)) + 1n) << 32n; } }\n"
        "function makeImports(bindings) {\n"
        "  const imports = { __proto__: null, rstd: { panic(ptr, len) { throw new Error(utf8(ptr, "
        "len)); } }, "
        "wasmto: {\n"
        "    __wasmto_runtime_clone(handle) { return "
        "addObject(getObject(handle)); },\n"
        "    __wasmto_runtime_drop(handle) { dropObject(handle); },\n"
        "    __wasmto_runtime_try_keys(handle) { return caughtValue(() => { const "
        "value=getObject(handle); if (value === null || typeof value !== 'object' || "
        "Array.isArray(value)) throw new TypeError('Expected an object'); return "
        "Object.keys(value); }); },\n"
        "    __wasmto_runtime_try_is_array(handle) { return caughtValue(() => "
        "Array.isArray(getObject(handle))); },\n"
        "    __wasmto_runtime_try_length(handle) { return caughtValue(() => { const "
        "value=getObject(handle); if (!Array.isArray(value)) throw new TypeError('Expected an "
        "array'); const length=value.length; if (!Number.isInteger(length) || length < 0 || length "
        "> 0xffffffff) throw new TypeError('Invalid array length'); return length; }); },\n"
        "    __wasmto_runtime_try_at(handle,index) { return caughtValue(() => "
        "getObject(handle)[index]); },\n"
        "    __wasmto_runtime_try_property(handle,ptr,len) { return caughtValue(() => "
        "getObject(handle)[utf8(ptr,len)]); },\n"
        "    __wasmto_runtime_try_set(handle,ptr,len,value) { return caughtValue(() => { "
        "Object.defineProperty(getObject(handle),utf8(ptr,len),{value:getObject(value),enumerable:"
        "true,writable:true,configurable:true}); }); },\n"
        "    __wasmto_runtime_object() { return addObject({}); },\n"
        "    __wasmto_runtime_number(value) { return addObject(value); },\n"
        "    __wasmto_runtime_string(ptr,len) { return addObject(utf8(ptr,len)); },\n"
        "    __wasmto_runtime_parse_json(ptr,len) { return caughtValue(() => "
        "JSON.parse(utf8(ptr,len))); },\n"
        "    __wasmto_runtime_array() { return addObject([]); },\n"
        "    __wasmto_runtime_record() { return addObject(Object.create(null)); },\n"
        "    __wasmto_runtime_promise_reject(error) { return "
        "addObject(Promise.reject(getObject(error))); },\n"
        "    __wasmto_runtime_array_push(array,value) { getObject(array).push(getObject(value)); "
        "},\n"
        "    __wasmto_runtime_array_length(value) { return getObject(value).length; },\n"
        "    __wasmto_runtime_array_at(value,index) { return addObject(getObject(value)[index]); "
        "},\n"
        "    __wasmto_runtime_value_kind(handle) { const value=getObject(handle); try { "
        "return typeof value === 'number' ? 1 : typeof value === 'string' ? 2 : "
        "typeof value === 'boolean' ? 3 : Array.isArray(value) ? 5 : "
        "value !== null && (typeof value === 'object' || typeof value === 'function') ? 4 : 0; } "
        "catch { return 4; } },\n"
        "    __wasmto_runtime_same_value(left,right) { return "
        "+Object.is(getObject(left),getObject(right)); },\n"
        "    __wasmto_runtime_as_number(value) { return getObject(value); },\n"
        "    __wasmto_runtime_array_buffer_copy(handle,offset,ptr,len) { try { "
        "const value=getObject(handle); Object.getOwnPropertyDescriptor(ArrayBuffer.prototype, "
        "'byteLength').get.call(value); if ("
        "!Number.isSafeInteger(offset) || offset < 0) throw new TypeError('Invalid ArrayBuffer'); "
        "const source=new Uint8Array(value); ptr >>>= 0; len >>>= 0; "
        "if (offset > source.length || len > source.length-offset) throw new RangeError('Invalid "
        "ArrayBuffer range'); "
        "typedView(Uint8Array,ptr,len).set(source.subarray(offset,offset+len)); return 0; "
        "} catch(error) { return addObject(error); } },\n"
        "    __wasmto_runtime_error(ptr,len) { return addObject(new RangeError(utf8(ptr,len))); "
        "},\n"
        "    __wasmto_runtime_property(handle,ptr,len) { return "
        "addObject(getObject(handle)[utf8(ptr,len)]); },\n"
        "    __wasmto_runtime_set_property(handle,ptr,len,value) { "
        "getObject(handle)[utf8(ptr,len)] = getObject(value); },\n"
        "    __wasmto_runtime_as_bool(handle) { const value=getObject(handle); return typeof value "
        "=== 'boolean' ? (value ? 2 : 1) : 0; },\n"
        "    __wasmto_runtime_is_well_formed_string(handle) { const value=getObject(handle); "
        "return +(typeof value === 'string' && !/[\\uD800-\\uDFFF]/u.test(value)); },\n"
        "    __wasmto_runtime_as_string(handle,maxBytes) { const value=getObject(handle); "
        "maxBytes >>>= 0; if (typeof value !== 'string' || value.length > maxBytes) return -1n; "
        "if (maxBytes !== 0xffffffff) { let bytes=0; for (let i=0;i<value.length;++i) { "
        "const cp=value.codePointAt(i); bytes += cp<128 ? 1 : cp<2048 ? 2 : cp<65536 ? 3 : 4; "
        "if (bytes>maxBytes) return -1n; if (cp>65535) ++i; } } "
        "return packString(value); },\n"
        "    __wasmto_runtime_promise_subscribe(handle, state) {\n"
        "      const entry = { active: true }; const token = addObject(entry);\n"
        "      Promise.resolve(getObject(handle)).then(\n"
        "        value => { if (entry.active) { "
        "entry.active = "
        "false; dropObject(token); wasm.__wasmto_runtime_future_resolve(state, "
        "addObject(value)); } },\n"
        "        error => { if (entry.active) { "
        "entry.active = "
        "false; dropObject(token); wasm.__wasmto_runtime_future_reject(state, "
        "addObject(error)); } });\n"
        "      return token;\n"
        "    },\n"
        "    __wasmto_runtime_promise_cancel(token) { const entry = "
        "getObject(token); if "
        "(entry) entry.active "
        "= false; dropObject(token); },\n"
        "    __wasmto_runtime_queue_microtask(task) { queueMicrotask(() => "
        "wasm.__wasmto_runtime_poll_task(task)); },\n"
        "    __wasmto_runtime_storage_manager() { return "
        "addObject(navigator.storage); },\n"
        "    __wasmto_runtime_storage_get_directory(storage) { return "
        "promise(getObject(storage).getDirectory()); },\n"
        "    __wasmto_runtime_handle_kind(handle) { return "
        "getObject(handle).kind === "
        "'directory' ? 1 : 0; },\n"
        "    __wasmto_runtime_handle_name(handle) { return "
        "packString(String(getObject(handle).name)); },\n"
        "    __wasmto_runtime_directory_get_directory_handle(directory, ptr, "
        "len, create) { "
        "return "
        "promise(getObject(directory).getDirectoryHandle(utf8(ptr, len), { "
        "create: Boolean(create) "
        "})); },\n"
        "    __wasmto_runtime_directory_get_file_handle(directory, ptr, len, "
        "create) { "
        "return "
        "promise(getObject(directory).getFileHandle(utf8(ptr, len), { create: "
        "Boolean(create) })); "
        "},\n"
        "    __wasmto_runtime_directory_remove_entry(directory, ptr, len, "
        "recursive) { "
        "return "
        "promise(getObject(directory).removeEntry(utf8(ptr, len), { recursive: "
        "Boolean(recursive) })); },\n"
        "    __wasmto_runtime_directory_entries(directory) { return "
        "addObject(getObject(directory).entries()); },\n"
        "    __wasmto_runtime_file_get_file(file) { return "
        "promise(getObject(file).getFile()); },\n"
        "    __wasmto_runtime_file_create_writable(file, keep) { return "
        "promise(getObject(file).createWritable({ keepExistingData: "
        "Boolean(keep) })); },\n"
        "    __wasmto_runtime_file_create_sync_access_handle(file) { const value "
        "= "
        "getObject(file); return "
        "promise(typeof value.createSyncAccessHandle === 'function' ? "
        "value.createSyncAccessHandle() : Promise.reject(new "
        "TypeError('FileSystemSyncAccessHandle "
        "requires a Dedicated Worker'))); },\n"
        "    __wasmto_runtime_writable_write(stream, ptr, len) { return "
        "promise(getObject(stream).write(bytes(ptr, len).slice())); },\n"
        "    __wasmto_runtime_writable_seek(stream, position) { return "
        "promise(getObject(stream).seek(position)); },\n"
        "    __wasmto_runtime_writable_truncate(stream, size) { return "
        "promise(getObject(stream).truncate(size)); },\n"
        "    __wasmto_runtime_writable_close(stream) { return "
        "promise(getObject(stream).close()); },\n"
        "    __wasmto_runtime_file_array_buffer(file) { return "
        "promise(getObject(file).arrayBuffer()); },\n"
        "    __wasmto_runtime_sync_get_size(handle) { return "
        "getObject(handle).getSize(); "
        "},\n"
        "    __wasmto_runtime_sync_read(handle, ptr, len, at) { return "
        "getObject(handle).read(bytes(ptr, len), { at }); },\n"
        "    __wasmto_runtime_sync_write(handle, ptr, len, at) { return "
        "getObject(handle).write(bytes(ptr, len), { at }); },\n"
        "    __wasmto_runtime_sync_truncate(handle, size) { "
        "getObject(handle).truncate(size); },\n"
        "    __wasmto_runtime_sync_flush(handle) { getObject(handle).flush(); "
        "},\n"
        "    __wasmto_runtime_sync_close(handle) { getObject(handle).close(); }\n"
        "  } };\n"
    };
    for (const auto& record : records) {
        if (record.kind != metadata::RecordKind::Import) continue;
        if (! js_identifier(record.js_name)) {
            return std::unexpected("binding JS name is not a valid identifier");
        }
        output += "  imports[" + js_quote(record.js_module) + "] ??= Object.create(null);\n";
        output += "  imports[" + js_quote(record.js_module) + "][" + js_quote(record.wasm_symbol) +
                  "] = (";
        auto raw_index = std::size_t {};
        for (auto type : record.arguments) {
            if (raw_index != 0) output += ", ";
            output += "raw" + std::to_string(raw_index++);
            if (type == metadata::AbiType::String || metadata::buffer_argument(type)) {
                output += ", raw" + std::to_string(raw_index++);
            }
        }
        const auto fallible = (record.flags & metadata::BindingFlag::Result) != 0;
        if (fallible) {
            if (raw_index != 0) output += ", ";
            output += "rawResult";
        }
        output += ") => {\n";
        const auto serde = (record.flags & metadata::BindingFlag::Serde) != 0;
        if (serde) output += "    return caughtValue(() => {\n";
        if (fallible) output += "    try {\n";
        auto method = (record.flags & metadata::BindingFlag::Method) != 0;
        if (method) {
            if (record.arguments.empty() || record.arguments[0] != metadata::AbiType::JsValue) {
                return std::unexpected("method binding requires a JsValue receiver");
            }
            output += "    let owner = getObject(raw0);\n";
        } else {
            output += "    let owner = bindings;\n";
            if (! record.js_namespace.empty()) {
                output += "    owner = owner[" + js_quote(record.js_namespace) + "];\n";
            }
            if (! record.js_class.empty()) {
                output += "    owner = owner[" + js_quote(record.js_class) + "];\n";
            }
        }
        const auto getter = (record.flags & metadata::BindingFlag::Getter) != 0;
        output +=
            "    const result = owner[" + js_quote(record.js_name) + "]" + (getter ? "" : "(");
        raw_index = 0;
        for (auto index = std::size_t {}; index < record.arguments.size(); ++index) {
            auto type = record.arguments[index];
            if (method && index == 0) {
                ++raw_index;
                continue;
            }
            if ((method ? index > 1 : index != 0)) output += ", ";
            if (type == metadata::AbiType::String) {
                output += "utf8(raw" + std::to_string(raw_index) + ", raw" +
                          std::to_string(raw_index + 1) + ")";
                raw_index += 2;
            } else if (metadata::borrowed_buffer(type)) {
                const auto ctor = type == metadata::AbiType::F32Slice   ? "Float32Array"
                                  : type == metadata::AbiType::U32Slice ? "Uint32Array"
                                                                        : "Uint8Array";
                output += "typedView(" + std::string(ctor) + ", raw" + std::to_string(raw_index) +
                          ", raw" + std::to_string(raw_index + 1) + ")";
                raw_index += 2;
            } else if (type == metadata::AbiType::Bytes) {
                output += "bytes(raw" + std::to_string(raw_index) + ", raw" +
                          std::to_string(raw_index + 1) + ").slice()";
                raw_index += 2;
            } else if (type == metadata::AbiType::JsValue || type == metadata::AbiType::Promise) {
                output += "getObject(raw" + std::to_string(raw_index++) + ")";
            } else if (type == metadata::AbiType::Bool) {
                output += "Boolean(raw" + std::to_string(raw_index++) + ")";
            } else if (type == metadata::AbiType::U32) {
                output += "(raw" + std::to_string(raw_index++) + " >>> 0)";
            } else {
                output += "raw" + std::to_string(raw_index++);
            }
        }
        output += getter ? ";\n" : ");\n";
        if (serde)
            output += "    return result; });\n";
        else if (fallible) {
            auto write = write_import_result(record, "rawResult");
            if (write.empty()) return std::unexpected("fallible void imports are unsupported");
            output += "      " + write +
                      "\n      return 0;\n"
                      "    } catch (error) {\n      return addObject(error) + 1;\n    }\n";
        } else if (record.result == metadata::AbiType::Void)
            output += "    return;\n";
        else if (record.result == metadata::AbiType::Bool)
            output += "    return result ? 1 : 0;\n";
        else if (record.result == metadata::AbiType::JsValue) {
            if ((record.flags & metadata::BindingFlag::Optional) != 0)
                output += "    return result == null ? 0 : addObject(result);\n";
            else
                output += "    return addObject(result);\n";
        } else if (record.result == metadata::AbiType::Promise)
            output += "    return promise(result);\n";
        else if (record.result == metadata::AbiType::String)
            output += "    return packString(String(result));\n";
        else if (record.result == metadata::AbiType::Bytes)
            output += "    return packBytes(result);\n";
        else if (record.result == metadata::AbiType::NullableString)
            output += "    return result == null ? 0n : packString(result);\n";
        else
            output += "    return result;\n";
        output += "  };\n";
    }
    output += "  return imports;\n}\nexport async function init(input, bindings = {}) {\n";
    if (model.uses_objects())
        output += "  if (objectLive || objectPending || objectActive) throw new Error('Cannot "
                  "replace a Wasm instance while objects are live or initializing');\n"
                  "  objectPending = true; try {\n";
    output += "  if (input instanceof Response) input = await input.arrayBuffer();\n"
              "  if (typeof input === 'string' || input instanceof URL) input = await (await "
              "fetch(input)).arrayBuffer();\n"
              "  const result = await WebAssembly.instantiate(input, makeImports(bindings));\n"
              "  wasm = result.instance ? result.instance.exports : result.exports;\n"
              "  if (wasm.__wasm_call_ctors) wasm.__wasm_call_ctors();\n"
              "  return wasm;\n";
    if (model.uses_objects()) output += "  } finally { objectPending = false; }\n";
    output += "}\n";
    output += bindgen::generated_objects(model);
    for (const auto& record : records) {
        if (record.kind != metadata::RecordKind::Export || (record.flags & metadata::Object))
            continue;
        if (! js_identifier(record.js_name)) {
            return std::unexpected("binding export name is not a valid JavaScript identifier");
        }
        output += "export function " + record.js_name + "(";
        for (auto index = std::size_t {}; index < record.arguments.size(); ++index) {
            if (index != 0) output += ", ";
            output += "arg" + std::to_string(index);
        }
        output += ") {\n  let entered = false;\n";
        for (std::size_t i = 0; i < record.arguments.size(); ++i)
            output += "  let raw" + std::to_string(i) + ";\n";
        output += "  try {\n";
        for (auto index = std::size_t {}; index < record.arguments.size(); ++index) {
            auto type = record.arguments[index];
            if (type == metadata::AbiType::String || metadata::buffer_argument(type)) {
                output += "    raw" + std::to_string(index) + " = " +
                          (type == metadata::AbiType::String ? "lowerString" : "lowerBytes") +
                          "(arg" + std::to_string(index) + ");\n";
            } else if (type == metadata::AbiType::JsValue || type == metadata::AbiType::Promise) {
                output += "    raw" + std::to_string(index) + " = addObject(arg" +
                          std::to_string(index) + ");\n";
            } else {
                output +=
                    "    raw" + std::to_string(index) + " = +arg" + std::to_string(index) + ";\n";
            }
        }
        output +=
            "    entered = true;\n    const result = wasm[" + js_quote(record.wasm_symbol) + "](";
        for (auto index = std::size_t {}; index < record.arguments.size(); ++index) {
            if (index != 0) output += ", ";
            auto type = record.arguments[index];
            if (type == metadata::AbiType::String || metadata::buffer_argument(type)) {
                output +=
                    "raw" + std::to_string(index) + "[0], raw" + std::to_string(index) + "[1]";
            } else if (type == metadata::AbiType::JsValue || type == metadata::AbiType::Promise) {
                output += "raw" + std::to_string(index);
            } else {
                output += "raw" + std::to_string(index);
            }
        }
        output += ");\n";
        if (record.flags & metadata::BindingFlag::Serde)
            output +=
                "    const error = Number(BigInt.asUintN(64, result) >> 32n); if (error) throw "
                "takeObject(error - 1); return takeObject(Number(result & 0xffffffffn));\n";
        else if (record.result == metadata::AbiType::Void)
            output += "    return;\n";
        else if (record.result == metadata::AbiType::Bool)
            output += "    return Boolean(result);\n";
        else if (record.result == metadata::AbiType::U32)
            output += "    return result >>> 0;\n";
        else if (record.result == metadata::AbiType::String)
            output += "    return takeString(result);\n";
        else if (record.result == metadata::AbiType::Bytes)
            output += "    return takeBytes(result);\n";
        else if (record.result == metadata::AbiType::JsValue ||
                 record.result == metadata::AbiType::Promise) {
            if ((record.flags & metadata::BindingFlag::Optional) != 0)
                output += "    return result === 0 ? undefined : takeObject(result);\n";
            else
                output += "    return takeObject(result);\n";
        } else
            output += "    return result;\n";
        output += "  } finally {\n";
        for (auto index = std::size_t {}; index < record.arguments.size(); ++index) {
            auto type = record.arguments[index];
            if (type == metadata::AbiType::String || metadata::buffer_argument(type)) {
                output += "    if (raw" + std::to_string(index) +
                          " !== undefined) wasm.__rstd_dealloc(raw" + std::to_string(index) +
                          "[0], raw" + std::to_string(index) + "[1], 1);\n";
            } else if (type == metadata::AbiType::JsValue || type == metadata::AbiType::Promise) {
                output += "    if (!entered && raw" + std::to_string(index) +
                          " !== undefined) dropObject(raw" + std::to_string(index) + ");\n";
            }
        }
        output += "  }\n}\n";
    }
    return output;
}

class TypeScript {
    std::map<std::string, std::string> declarations_;
    const metadata::TypeGraph&         graph_;

public:
    explicit TypeScript(const metadata::TypeGraph& graph): graph_(graph) {}
    auto type(metadata::TypeRef ref, bool input) -> std::string {
        const auto& shape = graph_.types.at(ref);
        using K           = metadata::TypeKind;
        switch (shape.kind) {
        case K::OwnedObject:
        case K::BorrowedObject: return shape.name;
        case K::Boolean: return "boolean";
        case K::Signed:
        case K::Unsigned:
        case K::Float: return "number";
        case K::String: return "string";
        case K::Unit: return "null";
        case K::Unknown: return "unknown";
        case K::Void: return "void";
        case K::Bytes: return "Uint8Array";
        case K::F32Array: return "Float32Array";
        case K::U32Array: return "Uint32Array";
        case K::UndefinedOptional: return "(" + type(shape.children[0], input) + " | undefined)";
        case K::Promise: return "Promise<" + type(shape.children[0], input) + ">";
        case K::Map: return "Record<string, " + type(shape.children[0], input) + ">";
        case K::Optional: return "(" + type(shape.children[0], input) + " | null)";
        case K::Sequence: return "Array<" + type(shape.children[0], input) + ">";
        case K::ResultValue:
            return "({ tag: \"Ok\"; value: " + type(shape.children[0], input) +
                   " } | { tag: \"Err\"; value: " + type(shape.children[1], input) + " })";
        case K::TaggedOption:
            return "(\"None\" | { tag: \"Some\"; value: " + type(shape.children[0], input) + " })";
        default: break;
        }
        auto           name  = std::string("T_");
        constexpr char hex[] = "0123456789abcdef";
        for (unsigned char c : shape.domain + "::" + shape.name) {
            if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9'))
                name += c;
            else {
                name += '_';
                name += hex[c >> 4];
                name += hex[c & 15];
            }
        }
        name += input ? "Input" : "Output";
        if (declarations_.contains(name)) return name;
        declarations_[name] = "";
        std::string body;
        if (shape.kind == K::Enum) {
            for (const auto& variant : shape.variants) {
                if (! body.empty()) body += " | ";
                body += js_quote(variant);
            }
        } else if (shape.kind == K::Variant) {
            for (std::size_t i = 0; i < shape.variants.size(); ++i) {
                if (i) body += " | ";
                if (graph_.types.at(shape.children[i]).kind == K::Void)
                    body += js_quote(shape.variants[i]);
                else
                    body += "{ tag: " + js_quote(shape.variants[i]) +
                            "; value: " + type(shape.children[i], input) + " }";
            }
        } else {
            body = "{ ";
            std::string aliases;
            if (input && shape.ignore_unknown) body += "[key: string]: unknown; ";
            for (std::size_t i = 0; i < shape.fields.size(); ++i) {
                const auto& field = shape.fields[i];
                auto        value = type(shape.children[i], input);
                if (! input || field.aliases.empty()) {
                    body += js_quote(field.name) + (input && field.defaulted ? "?: " : ": ") +
                            value + "; ";
                } else {
                    std::vector<std::string> names { field.name };
                    names.insert(names.end(), field.aliases.begin(), field.aliases.end());
                    aliases += " & (";
                    for (std::size_t selected = 0; selected < names.size() + field.defaulted;
                         ++selected) {
                        if (selected) aliases += " | ";
                        aliases += "{ ";
                        for (std::size_t j = 0; j < names.size(); ++j)
                            aliases += js_quote(names[j]) +
                                       (j == selected ? ": " + value : "?: never") + "; ";
                        aliases += "}";
                    }
                    aliases += ")";
                }
            }
            body += "}" + aliases;
        }
        declarations_[name] = "export type " + name + " = " + body + ";\n";
        return name;
    }
    auto declares(const std::string& name) const -> bool { return declarations_.contains(name); }
    auto declarations() const -> std::string {
        std::string result;
        for (const auto& [_, value] : declarations_) result += value;
        return result;
    }
};
struct ImportTypes {
    std::map<std::string, ImportTypes> children;
    std::string                        callable;
    bool                               required {};
    auto                               render() const -> std::string {
        if (! callable.empty()) return callable;
        std::string result = "{ [key: string]: unknown; ";
        for (const auto& [name, child] : children)
            result += js_quote(name) + (child.required ? ": " : "?: ") + child.render() + "; ";
        return result + '}';
    }
};
auto generated_typescript(const metadata::BindingGraph& model)
    -> std::expected<std::string, std::string> {
    const auto& records = model.bindings;
    const auto& graph   = model.types;
    TypeScript  types(graph);
    ImportTypes imports;
    bool        required_imports = false;
    std::string functions, codecs;
    for (const auto& record : records) {
        auto shape =
            std::ranges::find(graph.functions, record.identity, &metadata::FunctionType::identity);
        bool imported = record.kind == metadata::RecordKind::Import;
        if (((record.flags & metadata::Object) &&
             record.operation != metadata::ObjectOperation::Function) ||
            (record.kind != metadata::RecordKind::Export && ! imported))
            continue;
        if (imported && (record.flags & metadata::Method)) continue;
        auto signature = std::string("(");
        for (std::size_t i = 0; i < record.arguments.size(); ++i) {
            if (i) signature += ", ";
            signature +=
                "arg" + std::to_string(i) + ": " + types.type(shape->arguments[i], ! imported);
        }
        signature += imported ? ") => " : "): ";
        signature += types.type(shape->result, imported);
        if (imported) {
            const bool required = (record.flags & metadata::Serde) != 0;
            required_imports |= required;
            auto* owner = &imports;
            if (! record.js_namespace.empty()) {
                owner = &owner->children[record.js_namespace];
                owner->required |= required;
            }
            if (! record.js_class.empty()) {
                owner = &owner->children[record.js_class];
                owner->required |= required;
            }
            owner->children[record.js_name].callable = signature;
            owner->children[record.js_name].required |= required;
        } else {
            functions += "export declare function " + record.js_name + signature + ";\n";
            if ((record.flags & metadata::Serde) && ! (record.flags & metadata::Object))
                codecs +=
                    js_quote(record.js_name) +
                    ": { result(value: unknown, limits?: CodecLimits): ReturnType<typeof " +
                    record.js_name +
                    ">; arguments(values: unknown, limits?: CodecLimits): Parameters<typeof " +
                    record.js_name + ">; };\n";
        }
    }
    for (const auto& cls : model.classes) {
        if (types.declares(cls.name))
            return std::unexpected("JS class conflicts with generated type: " + cls.name);
        functions +=
            "export declare class " + cls.name + " { private readonly __wasmtoBrand: void;\n";
        bool constructor = false;
        for (auto index : cls.members) {
            const auto& record = records[index];
            const auto& shape  = *std::ranges::find(
                graph.functions, record.identity, &metadata::FunctionType::identity);
            auto op       = record.operation;
            bool receiver = op == metadata::ObjectOperation::Method ||
                            op == metadata::ObjectOperation::Consume ||
                            op == metadata::ObjectOperation::Release;
            constructor |= op == metadata::ObjectOperation::Constructor;
            if (op == metadata::ObjectOperation::Static || op == metadata::ObjectOperation::Factory)
                functions += "static ";
            functions += record.js_name + "(";
            for (std::size_t i = receiver ? 1 : 0; i < shape.arguments.size(); ++i) {
                if (i > (receiver ? 1 : 0)) functions += ", ";
                functions +=
                    "arg" + std::to_string(i) + ": " + types.type(shape.arguments[i], true);
            }
            functions += ")";
            if (op != metadata::ObjectOperation::Constructor)
                functions += ": " + types.type(shape.result, false);
            functions += ";\n";
        }
        if (! constructor) functions += "private constructor();\n";
        functions += "}\n";
    }
    return types.declarations() + "export type BindingImports = " + imports.render() +
           ";\n"
           "export declare function init(input: Response | URL | string | BufferSource | "
           "WebAssembly.Module, bindings" +
           (required_imports ? ": " : "?: ") + "BindingImports): Promise<WebAssembly.Exports>;\n" +
           functions +
           (codecs.empty()
                ? ""
                : "export declare class CodecError extends TypeError { readonly code: 'type' | "
                  "'range' | 'limit' | 'cycle'; readonly path: string; constructor(code: 'type' | "
                  "'range' | 'limit' | 'cycle', path: string, message: string); }\nexport "
                  "interface CodecLimits { maxDepth?: number; maxNodes?: number "
                  "}\nexport declare const codecs: {\n" +
                      codecs + "};\n");
}

auto response_json(std::string_view wasm_name,
                   std::string_view js_name,
                   std::string_view types_name) -> std::string {
    return "{\n  \"protocol\": 1,\n  \"files\": [\n"
           "    { \"path\": " +
           js_quote(wasm_name) +
           ", \"role\": \"runtime\", \"content-type\": \"application/wasm\", "
           "\"primary\": true, \"publish\": true },\n"
           "    { \"path\": " +
           js_quote(js_name) +
           ", \"role\": \"javascript-module\", \"content-type\": "
           "\"text/javascript\", \"primary\": false, \"publish\": true },\n"
           "    { \"path\": " +
           js_quote(types_name) +
           ", \"role\": \"typescript-declaration\", \"content-type\": "
           "\"text/typescript\", \"primary\": false, \"publish\": true }\n"
           "  ]\n}\n";
}

auto run(const Options& options) -> std::expected<void, std::string> {
    auto bytes = read_binary(options.input);
    if (! bytes) return std::unexpected(std::move(bytes.error()));
    auto module = bindgen::parse_module(*bytes);
    if (! module) {
        return std::unexpected("cannot parse Wasm at byte " +
                               std::to_string(module.error().offset) + ": " +
                               module.error().message);
    }
    auto records = metadata::decode(module->metadata);
    if (! records) {
        return std::unexpected("cannot decode wasmto metadata at byte " +
                               std::to_string(records.error().offset) + ": " +
                               records.error().message);
    }
    auto validated = bindgen::validate_bindings(*module, std::move(*records));
    if (! validated) return std::unexpected(std::move(validated.error().message));
    auto shapes = metadata::collect_bindings(std::move(*validated), module->type_metadata);
    if (! shapes) return std::unexpected(shapes.error());
    auto final_wasm = bindgen::strip_binding_metadata(*bytes);
    if (! final_wasm) {
        return std::unexpected("cannot remove wasmto metadata at byte " +
                               std::to_string(final_wasm.error().offset) + ": " +
                               final_wasm.error().message);
    }
    auto javascript = generated_javascript(*shapes);
    if (! javascript) return std::unexpected(std::move(javascript.error()));
    *javascript += bindgen::generated_codecs(*shapes);
    auto typescript = generated_typescript(*shapes);
    if (! typescript) return std::unexpected(typescript.error());

    auto wasm_name  = options.name + ".wasm";
    auto js_name    = options.name + ".js";
    auto types_name = options.name + ".d.ts";
    auto written    = write_binary(options.output / wasm_name, *final_wasm);
    if (! written) return written;
    written = write_text(options.output / js_name, *javascript);
    if (! written) return written;
    written = write_text(options.output / types_name, *typescript);
    if (! written) return written;
    return write_text(options.response, response_json(wasm_name, js_name, types_name));
}

auto main(int argc, char** argv) -> int {
    auto options = parse_options(argc, argv);
    if (! options) {
        std::println(std::cerr, "wasmto-bindgen: {}", options.error());
        return 2;
    }
    auto result = run(*options);
    if (! result) {
        std::println(std::cerr, "wasmto-bindgen: {}", result.error());
        return 1;
    }
    return 0;
}
