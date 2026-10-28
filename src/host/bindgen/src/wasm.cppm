export module wasmto.bindgen.wasm;

import std;
import wasmto.metadata;

export namespace wasmto::bindgen
{

enum class ValueType : std::uint8_t
{
    I32 = 0x7f,
    I64 = 0x7e,
    F32 = 0x7d,
    F64 = 0x7c,
};

struct FunctionType {
    std::vector<ValueType> parameters;
    std::vector<ValueType> results;
};

struct ImportedFunction {
    std::string   module;
    std::string   name;
    std::uint32_t type_index {};
};

struct ExportedFunction {
    std::string   name;
    std::uint32_t function_index {};
};

struct Module {
    std::vector<FunctionType>     types;
    std::vector<ImportedFunction> imports;
    std::vector<std::uint32_t>    defined_function_types;
    std::vector<ExportedFunction> exports;
    std::vector<std::uint8_t>     metadata;
    std::vector<std::uint8_t>     type_metadata;
    bool                          has_memory {};
};

struct Error {
    std::size_t offset {};
    std::string message;
};

auto parse_module(std::span<const std::uint8_t> bytes) -> std::expected<Module, Error>;
auto strip_binding_metadata(std::span<const std::uint8_t> bytes)
    -> std::expected<std::vector<std::uint8_t>, Error>;
auto validate_bindings(const Module& module, std::vector<wasmto::metadata::BindingRecord> records)
    -> std::expected<std::vector<wasmto::metadata::BindingRecord>, Error>;

} // namespace wasmto::bindgen

namespace wasmto::bindgen
{

auto fail(std::size_t offset, std::string message) -> std::unexpected<Error> {
    return std::unexpected(Error { offset, std::move(message) });
}

class Reader {
public:
    explicit Reader(std::span<const std::uint8_t> bytes, std::size_t base = 0) noexcept
        : bytes_(bytes), base_(base) {}

    auto offset() const noexcept -> std::size_t { return base_ + position_; }
    auto empty() const noexcept -> bool { return position_ == bytes_.size(); }
    auto remaining() const noexcept -> std::size_t { return bytes_.size() - position_; }

    auto u8() -> std::expected<std::uint8_t, Error> {
        if (empty()) return fail(offset(), "Wasm input is truncated");
        return bytes_[position_++];
    }

    auto u32() -> std::expected<std::uint32_t, Error> {
        auto result = std::uint32_t {};
        for (auto shift = 0; shift < 35; shift += 7) {
            auto byte = u8();
            if (! byte) return std::unexpected(std::move(byte.error()));
            if (shift == 28 && (*byte & 0xf0) != 0) return fail(offset() - 1, "ULEB32 overflows");
            result |= static_cast<std::uint32_t>(*byte & 0x7f) << shift;
            if ((*byte & 0x80) == 0) return result;
        }
        return fail(offset(), "ULEB32 is too long");
    }

    auto take(std::size_t size) -> std::expected<std::span<const std::uint8_t>, Error> {
        if (size > remaining()) return fail(offset(), "Wasm section is truncated");
        auto result = bytes_.subspan(position_, size);
        position_ += size;
        return result;
    }

    auto name() -> std::expected<std::string, Error> {
        auto size = u32();
        if (! size) return std::unexpected(std::move(size.error()));
        auto value = take(*size);
        if (! value) return std::unexpected(std::move(value.error()));
        return std::string(reinterpret_cast<const char*>(value->data()), value->size());
    }

private:
    std::span<const std::uint8_t> bytes_;
    std::size_t                   base_ {};
    std::size_t                   position_ {};
};

auto value_type(Reader& reader) -> std::expected<ValueType, Error> {
    auto value = reader.u8();
    if (! value) return std::unexpected(std::move(value.error()));
    if (*value != static_cast<std::uint8_t>(ValueType::I32) &&
        *value != static_cast<std::uint8_t>(ValueType::I64) &&
        *value != static_cast<std::uint8_t>(ValueType::F32) &&
        *value != static_cast<std::uint8_t>(ValueType::F64)) {
        return fail(reader.offset() - 1, "unsupported Wasm value type");
    }
    return static_cast<ValueType>(*value);
}

auto limits(Reader& reader) -> std::expected<void, Error> {
    auto flags = reader.u8();
    if (! flags) return std::unexpected(std::move(flags.error()));
    if ((*flags & 0xfc) != 0) return fail(reader.offset() - 1, "unsupported Wasm limits flags");
    auto minimum = reader.u32();
    if (! minimum) return std::unexpected(std::move(minimum.error()));
    if ((*flags & 1) != 0) {
        auto maximum = reader.u32();
        if (! maximum) return std::unexpected(std::move(maximum.error()));
    }
    return {};
}

auto parse_type_section(Reader& reader, Module& module) -> std::expected<void, Error> {
    auto count = reader.u32();
    if (! count) return std::unexpected(std::move(count.error()));
    module.types.reserve(*count);
    for (auto index = std::uint32_t {}; index < *count; ++index) {
        auto tag = reader.u8();
        if (! tag) return std::unexpected(std::move(tag.error()));
        if (*tag != 0x60) return fail(reader.offset() - 1, "unsupported Wasm type form");
        auto type       = FunctionType {};
        auto parameters = reader.u32();
        if (! parameters) return std::unexpected(std::move(parameters.error()));
        type.parameters.reserve(*parameters);
        for (auto parameter = std::uint32_t {}; parameter < *parameters; ++parameter) {
            auto value = value_type(reader);
            if (! value) return std::unexpected(std::move(value.error()));
            type.parameters.push_back(*value);
        }
        auto results = reader.u32();
        if (! results) return std::unexpected(std::move(results.error()));
        if (*results > 1) return fail(reader.offset(), "multi-value Wasm results are unsupported");
        for (auto result = std::uint32_t {}; result < *results; ++result) {
            auto value = value_type(reader);
            if (! value) return std::unexpected(std::move(value.error()));
            type.results.push_back(*value);
        }
        module.types.push_back(std::move(type));
    }
    return {};
}

auto parse_import_section(Reader& reader, Module& module) -> std::expected<void, Error> {
    auto count = reader.u32();
    if (! count) return std::unexpected(std::move(count.error()));
    for (auto index = std::uint32_t {}; index < *count; ++index) {
        auto owner = reader.name();
        auto name  = reader.name();
        auto kind  = reader.u8();
        if (! owner) return std::unexpected(std::move(owner.error()));
        if (! name) return std::unexpected(std::move(name.error()));
        if (! kind) return std::unexpected(std::move(kind.error()));
        if (*kind == 0) {
            auto type = reader.u32();
            if (! type) return std::unexpected(std::move(type.error()));
            module.imports.push_back(ImportedFunction {
                .module = std::move(*owner), .name = std::move(*name), .type_index = *type });
        } else if (*kind == 1) {
            auto element = reader.u8();
            if (! element) return std::unexpected(std::move(element.error()));
            auto parsed = limits(reader);
            if (! parsed) return parsed;
        } else if (*kind == 2) {
            auto parsed = limits(reader);
            if (! parsed) return parsed;
            module.has_memory = true;
        } else if (*kind == 3) {
            auto type       = value_type(reader);
            auto mutability = reader.u8();
            if (! type) return std::unexpected(std::move(type.error()));
            if (! mutability) return std::unexpected(std::move(mutability.error()));
        } else {
            return fail(reader.offset() - 1, "unsupported Wasm import kind");
        }
    }
    return {};
}

auto parse_function_section(Reader& reader, Module& module) -> std::expected<void, Error> {
    auto count = reader.u32();
    if (! count) return std::unexpected(std::move(count.error()));
    module.defined_function_types.reserve(*count);
    for (auto index = std::uint32_t {}; index < *count; ++index) {
        auto type = reader.u32();
        if (! type) return std::unexpected(std::move(type.error()));
        module.defined_function_types.push_back(*type);
    }
    return {};
}

auto parse_export_section(Reader& reader, Module& module) -> std::expected<void, Error> {
    auto count = reader.u32();
    if (! count) return std::unexpected(std::move(count.error()));
    for (auto index = std::uint32_t {}; index < *count; ++index) {
        auto name = reader.name();
        auto kind = reader.u8();
        auto item = reader.u32();
        if (! name) return std::unexpected(std::move(name.error()));
        if (! kind) return std::unexpected(std::move(kind.error()));
        if (! item) return std::unexpected(std::move(item.error()));
        if (*kind == 0) {
            module.exports.push_back(
                ExportedFunction { .name = std::move(*name), .function_index = *item });
        } else if (*kind == 2) {
            module.has_memory = true;
        }
    }
    return {};
}

auto parse_module(std::span<const std::uint8_t> bytes) -> std::expected<Module, Error> {
    if (bytes.size() < 8 || bytes[0] != 0x00 || bytes[1] != 0x61 || bytes[2] != 0x73 ||
        bytes[3] != 0x6d || bytes[4] != 0x01 || bytes[5] != 0x00 || bytes[6] != 0x00 ||
        bytes[7] != 0x00) {
        return fail(0, "input is not a WebAssembly 1.0 module");
    }
    auto module = Module {};
    auto reader = Reader(bytes.subspan(8), 8);
    while (! reader.empty()) {
        auto id   = reader.u8();
        auto size = reader.u32();
        if (! id) return std::unexpected(std::move(id.error()));
        if (! size) return std::unexpected(std::move(size.error()));
        auto payload = reader.take(*size);
        if (! payload) return std::unexpected(std::move(payload.error()));
        auto section = Reader(*payload, reader.offset() - payload->size());
        auto parsed  = std::expected<void, Error> {};
        if (*id == 0) {
            auto name = section.name();
            if (! name) return std::unexpected(std::move(name.error()));
            auto contents = section.take(section.remaining());
            if (! contents) return std::unexpected(std::move(contents.error()));
            if (*name == wasmto::metadata::TYPE_SECTION_NAME)
                module.type_metadata.insert(
                    module.type_metadata.end(), contents->begin(), contents->end());
            if (*name == wasmto::metadata::BINDING_SECTION_NAME) {
                module.metadata.insert(module.metadata.end(), contents->begin(), contents->end());
            }
        } else if (*id == 1) {
            parsed = parse_type_section(section, module);
        } else if (*id == 2) {
            parsed = parse_import_section(section, module);
        } else if (*id == 3) {
            parsed = parse_function_section(section, module);
        } else if (*id == 5) {
            auto count = section.u32();
            if (! count) return std::unexpected(std::move(count.error()));
            for (auto index = std::uint32_t {}; index < *count; ++index) {
                parsed = limits(section);
                if (! parsed) break;
            }
            if (*count != 0) module.has_memory = true;
        } else if (*id == 7) {
            parsed = parse_export_section(section, module);
        } else {
            auto ignored = section.take(section.remaining());
            if (! ignored) return std::unexpected(std::move(ignored.error()));
        }
        if (! parsed) return std::unexpected(std::move(parsed.error()));
        if (! section.empty()) return fail(section.offset(), "Wasm section has trailing data");
    }
    return module;
}

auto strip_binding_metadata(std::span<const std::uint8_t> bytes)
    -> std::expected<std::vector<std::uint8_t>, Error> {
    if (bytes.size() < 8) return fail(0, "input is not a WebAssembly module");
    auto output = std::vector<std::uint8_t>(bytes.begin(), bytes.begin() + 8);
    auto reader = Reader(bytes.subspan(8), 8);
    while (! reader.empty()) {
        const auto start = reader.offset();
        auto       id    = reader.u8();
        auto       size  = reader.u32();
        if (! id) return std::unexpected(std::move(id.error()));
        if (! size) return std::unexpected(std::move(size.error()));
        auto payload = reader.take(*size);
        if (! payload) return std::unexpected(std::move(payload.error()));
        auto remove = false;
        if (*id == 0) {
            auto section = Reader(*payload, reader.offset() - payload->size());
            auto name    = section.name();
            if (! name) return std::unexpected(std::move(name.error()));
            remove = *name == wasmto::metadata::BINDING_SECTION_NAME ||
                     *name == wasmto::metadata::TYPE_SECTION_NAME;
        }
        if (! remove) {
            output.insert(output.end(), bytes.begin() + start, bytes.begin() + reader.offset());
        }
    }
    return output;
}

auto wasm_type(wasmto::metadata::AbiType type, bool result = false) -> std::vector<ValueType> {
    using AbiType = wasmto::metadata::AbiType;
    switch (type) {
    case AbiType::Void: return {};
    case AbiType::F32: return { ValueType::F32 };
    case AbiType::F64: return { ValueType::F64 };
    case AbiType::String:
    case AbiType::NullableString:
    case AbiType::Bytes:
        return result ? std::vector<ValueType> { ValueType::I64 }
                      : std::vector<ValueType> { ValueType::I32, ValueType::I32 };
    case AbiType::BorrowedBytes:
    case AbiType::F32Slice:
    case AbiType::U32Slice:
    case AbiType::MutableBytes: return { ValueType::I32, ValueType::I32 };
    case AbiType::Bool:
    case AbiType::I32:
    case AbiType::U32:
    case AbiType::JsValue:
    case AbiType::Promise: return { ValueType::I32 };
    }
    return {};
}

auto function_type(const Module& module, std::uint32_t function_index) -> const FunctionType* {
    auto type_index = std::uint32_t {};
    if (function_index < module.imports.size()) {
        type_index = module.imports[function_index].type_index;
    } else {
        auto defined = function_index - static_cast<std::uint32_t>(module.imports.size());
        if (defined >= module.defined_function_types.size()) return nullptr;
        type_index = module.defined_function_types[defined];
    }
    return type_index < module.types.size() ? &module.types[type_index] : nullptr;
}

auto signature_matches(const FunctionType& type, const wasmto::metadata::BindingRecord& record)
    -> bool {
    auto expected_parameters = std::vector<ValueType> {};
    for (auto argument : record.arguments) {
        auto lowered = wasm_type(argument);
        expected_parameters.insert(expected_parameters.end(), lowered.begin(), lowered.end());
    }
    if ((record.flags & wasmto::metadata::BindingFlag::Result) != 0) {
        expected_parameters.push_back(ValueType::I32);
        return expected_parameters == type.parameters &&
               std::vector<ValueType> { ValueType::I32 } == type.results;
    }
    auto results = (record.flags & (wasmto::metadata::Serde | wasmto::metadata::Object))
                       ? std::vector { ValueType::I64 }
                       : wasm_type(record.result, true);
    return expected_parameters == type.parameters && results == type.results;
}

auto validate_bindings(const Module& module, std::vector<wasmto::metadata::BindingRecord> records)
    -> std::expected<std::vector<wasmto::metadata::BindingRecord>, Error> {
    if (! module.has_memory) return fail(0, "Wasm module has no memory");
    if (records.empty()) return fail(0, "Wasm module has no wasmto_bindings metadata");
    std::sort(records.begin(), records.end(), [](const auto& left, const auto& right) {
        return left.identity < right.identity;
    });
    for (auto index = std::size_t {}; index < records.size(); ++index) {
        const auto& record = records[index];
        if (record.identity.empty() || record.wasm_symbol.empty() || record.js_name.empty()) {
            return fail(0, "binding metadata contains an empty identity or symbol");
        }
        if (index != 0 && records[index - 1].identity == record.identity) {
            return fail(0, "binding metadata contains a duplicate identity: " + record.identity);
        }
        if (wasmto::metadata::borrowed_buffer(record.result))
            return fail(0, "borrowed buffer results are unsupported");
        if (record.result == wasmto::metadata::AbiType::NullableString &&
            (record.kind != wasmto::metadata::RecordKind::Import ||
             ! (record.flags & wasmto::metadata::BindingFlag::Optional)))
            return fail(0, "nullable strings require optional import results");
        for (auto argument : record.arguments) {
            if (argument == wasmto::metadata::AbiType::NullableString)
                return fail(0, "nullable string arguments are unsupported");
            if (wasmto::metadata::borrowed_buffer(argument) &&
                (record.kind != wasmto::metadata::RecordKind::Import ||
                 record.result == wasmto::metadata::AbiType::Promise ||
                 (record.flags & wasmto::metadata::BindingFlag::Async)))
                return fail(0, "borrowed buffers require synchronous imports");
        }
        if ((record.flags & wasmto::metadata::BindingFlag::Getter) &&
            (! (record.flags & wasmto::metadata::BindingFlag::Method) ||
             record.arguments.size() != 1 ||
             record.arguments[0] != wasmto::metadata::AbiType::JsValue))
            return fail(0, "getter requires a JsValue receiver");
        const FunctionType* type = nullptr;
        if (record.kind == wasmto::metadata::RecordKind::Import) {
            for (auto function = std::size_t {}; function < module.imports.size(); ++function) {
                if (module.imports[function].module == record.js_module &&
                    module.imports[function].name == record.wasm_symbol) {
                    type = function_type(module, static_cast<std::uint32_t>(function));
                    break;
                }
            }
        } else if (record.kind == wasmto::metadata::RecordKind::Export) {
            for (const auto& function : module.exports) {
                if (function.name == record.wasm_symbol) {
                    type = function_type(module, function.function_index);
                    break;
                }
            }
        } else {
            continue;
        }
        if (type == nullptr) return fail(0, "binding metadata refers to a missing Wasm symbol");
        if (! signature_matches(*type, record)) {
            return fail(0, "binding metadata does not match the Wasm function signature");
        }
    }
    return records;
}

} // namespace wasmto::bindgen
