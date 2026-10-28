export module wasmto.bindgen:codecs;
import std;
import wasmto.metadata;

namespace wasmto::bindgen
{
auto codec_quote(std::string_view text) -> std::string {
    std::string    result = "\"";
    constexpr char hex[]  = "0123456789abcdef";
    for (unsigned char c : text) {
        if (c == '"' || c == '\\') {
            result += '\\';
            result += c;
        } else if (c < 32) {
            result += "\\u00";
            result += hex[c >> 4];
            result += hex[c & 15];
        } else
            result += c;
    }
    return result + '"';
}
export auto generated_codecs(const metadata::BindingGraph& model) -> std::string {
    if (std::ranges::none_of(model.bindings, [](const auto& r) {
            return r.kind == metadata::RecordKind::Export && (r.flags & metadata::Serde) &&
                   ! (r.flags & metadata::Object);
        }))
        return {};
    std::string output = "\nconst valueSchemas = [\n";
    for (const auto& type : model.types.types) {
        output += "{kind:" + std::to_string(static_cast<unsigned>(type.kind)) +
                  ",bits:" + std::to_string(type.bits) +
                  ",ignore:" + (type.ignore_unknown ? "true" : "false") + ",children:[";
        for (auto child : type.children) output += std::to_string(child) + ',';
        output += "],variants:[";
        for (const auto& variant : type.variants) output += codec_quote(variant) + ',';
        output += "],fields:[";
        for (const auto& field : type.fields) {
            output += "{name:" + codec_quote(field.name) +
                      ",defaulted:" + (field.defaulted ? "true" : "false") + ",aliases:[";
            for (const auto& alias : field.aliases) output += codec_quote(alias) + ',';
            output += "]},";
        }
        output += "]},\n";
    }
    output += "];\nconst valueKinds = {";
    using K                                      = metadata::TypeKind;
    const std::pair<std::string_view, K> kinds[] = { { "bool", K::Boolean },
                                                     { "signed", K::Signed },
                                                     { "unsigned", K::Unsigned },
                                                     { "float", K::Float },
                                                     { "string", K::String },
                                                     { "optional", K::Optional },
                                                     { "sequence", K::Sequence },
                                                     { "record", K::Record },
                                                     { "enum", K::Enum },
                                                     { "unit", K::Unit },
                                                     { "map", K::Map },
                                                     { "variant", K::Variant },
                                                     { "result", K::ResultValue },
                                                     { "tagged", K::TaggedOption },
                                                     { "void", K::Void } };
    for (auto [name, kind] : kinds)
        output += std::string(name) + ':' + std::to_string(static_cast<unsigned>(kind)) + ',';
    output += R"js(};
export class CodecError extends TypeError {
  constructor(code, path, message) { super(`${path}: ${message}`); this.name = 'CodecError'; this.code = code; this.path = path; }
}
function valueDecoder(limits) {
  const maxDepth = limits?.maxDepth ?? 16, maxNodes = limits?.maxNodes ?? 100000;
  if (!Number.isSafeInteger(maxDepth) || maxDepth < 1 || maxDepth > 16 || !Number.isSafeInteger(maxNodes) || maxNodes < 1) throw new RangeError('Invalid codec limits');
  let nodes = 0;
  const active = new Set();
  function read(ref, value, input, path = '$', depth = 0) {
    const fail = (message, code = 'type') => { throw new CodecError(code, path, message); };
    if (depth >= maxDepth || ++nodes > maxNodes) fail('Conversion limit exceeded', 'limit');
    const s = valueSchemas[ref], k = valueKinds;
    const child = (id, v, key) => read(id, v, input, `${path}.${key}`, depth + 1);
    const object = value !== null && typeof value === 'object';
    if (object && active.has(value)) fail('Cyclic JavaScript value', 'cycle');
    if (object) active.add(value);
    try {
      switch (s.kind) {
      case k.bool: if (typeof value !== 'boolean') fail('Expected a boolean'); return value;
      case k.string: if (typeof value !== 'string') fail('Expected a string'); return value;
      case k.signed: case k.unsigned: {
        const min = s.kind === k.unsigned ? 0 : -Math.min(2 ** (s.bits - 1), Number.MAX_SAFE_INTEGER);
        const max = Math.min(2 ** (s.bits - (s.kind === k.signed ? 1 : 0)) - 1, Number.MAX_SAFE_INTEGER);
        if (!Number.isSafeInteger(value) || value < min || value > max) fail('Integer out of range', 'range'); return value;
      }
      case k.float: if (typeof value !== 'number' || !Number.isFinite(value) || (s.bits === 32 && !Number.isFinite(Math.fround(value)))) fail('Expected a finite number'); return value;
      case k.unit: if (value !== null) fail('Expected null'); return null;
      case k.optional:
        if (value === null) return null;
        if (object) active.delete(value);
        return child(s.children[0], value, 'some');
      case k.enum: if (!s.variants.includes(value)) fail('Unknown variant'); return value;
      case k.sequence: {
        if (!Array.isArray(value)) fail('Expected an array');
        const length = value.length;
        if (length > maxNodes - nodes) fail('Conversion limit exceeded', 'limit');
        const output = [];
        for (let i = 0; i < length; ++i) output.push(child(s.children[0], value[i], i));
        return output;
      }
      case k.record: case k.map: {
        if (!object || Array.isArray(value)) fail('Expected an object');
        const keys = Object.keys(value), output = Object.create(null);
        if (keys.length > maxNodes - nodes) fail('Conversion limit exceeded', 'limit');
        if (s.kind === k.map) {
          for (const key of keys) { if (++nodes > maxNodes) fail('Conversion limit exceeded', 'limit'); output[key] = child(s.children[0], value[key], key); }
        } else {
          const consumed = new Set();
          for (let i = 0; i < s.fields.length; ++i) {
            const f = s.fields[i], names = input ? [f.name, ...f.aliases] : [f.name];
            const found = names.filter(name => keys.includes(name));
            if (found.length > 1) fail(`Duplicate field ${f.name}`);
            if (!found.length) { if (input && f.defaulted) continue; fail(`Missing field ${f.name}`); }
            const name = found[0]; consumed.add(name);
            output[name] = child(s.children[i], value[name], name);
          }
          if (input && !s.ignore && keys.some(key => !consumed.has(key))) fail('Unknown field');
        }
        return output;
      }
      case k.variant: case k.result: case k.tagged: {
        const names = s.kind === k.result ? ['Ok', 'Err'] : s.kind === k.tagged ? ['None', 'Some'] : s.variants;
        if (typeof value === 'string') {
          const index = names.indexOf(value);
          if (index < 0 || (s.kind === k.tagged ? index !== 0 : s.kind !== k.variant || valueSchemas[s.children[index]].kind !== k.void)) fail('Expected a payload');
          return value;
        }
        if (!object || Array.isArray(value)) fail('Expected a variant');
        const keys = Object.keys(value);
        if (keys.length !== 2 || !keys.includes('tag') || !keys.includes('value')) fail('Expected tag and value');
        const tag = value.tag, index = names.indexOf(tag);
        if (index < 0 || (s.kind === k.tagged && index === 0)) fail('Unknown variant');
        const id = s.children[s.kind === k.tagged ? 0 : index];
        if (valueSchemas[id].kind === k.void) fail('Expected a unit variant');
        const result = Object.create(null); result.tag = tag; result.value = child(id, value.value, 'value'); return result;
      }
      default: fail('Unsupported value codec type');
      }
    } finally { if (object) active.delete(value); }
  }
  return read;
}
export const codecs = Object.freeze({
)js";
    for (const auto& binding : model.bindings) {
        if (binding.kind != metadata::RecordKind::Export || ! (binding.flags & metadata::Serde) ||
            (binding.flags & metadata::Object))
            continue;
        const auto& fn = *std::ranges::find(
            model.types.functions, binding.identity, &metadata::FunctionType::identity);
        output += '[' + codec_quote(binding.js_name) +
                  "]: Object.freeze({result(value, limits) { return valueDecoder(limits)(" +
                  std::to_string(fn.result) +
                  ", value, false); }, arguments(values, limits) { if (!Array.isArray(values) || "
                  "values.length !== " +
                  std::to_string(fn.arguments.size()) +
                  ") throw new TypeError('Invalid argument count'); const read = "
                  "valueDecoder(limits); return [";
        for (std::size_t i = 0; i < fn.arguments.size(); ++i)
            output += "read(" + std::to_string(fn.arguments[i]) + ",values[" + std::to_string(i) +
                      "],true,'$[" + std::to_string(i) + "]'),";
        output += "]; }}),\n";
    }
    return output + "});\n";
}
} // namespace wasmto::bindgen
