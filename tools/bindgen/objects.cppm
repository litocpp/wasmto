export module wasmto.bindgen:objects;
import std;
import wasmto.metadata;

export namespace wasmto::bindgen
{
auto generated_objects(const metadata::BindingGraph& model) -> std::string {
    if (! model.uses_objects()) return {};
    auto quote = [](const std::string& value) {
        std::ostringstream out;
        out << std::quoted(value);
        return out.str();
    };
    std::string output = R"JS(
const objectStates = new WeakMap();
const objectClasses = Object.create(null);
let objectLive = 0;
let objectActive = 0;
let objectPending = false;
function objectState(value, type) {
  const state = objectStates.get(value);
  if (!state || state.type !== type) throw new TypeError('Object type or instance mismatch');
  if (state.owner !== wasm) throw new TypeError('Object belongs to another Wasm instance');
  if (state.status !== 'live') throw new Error('Object is ' + state.status);
  if (state.busy) throw new Error('Object is busy');
  return state;
}
function objectWrap(type, id) {
  const value = Object.create(objectClasses[type].prototype);
  objectStates.set(value, {type, id, owner: wasm, status: 'live', busy: false});
  ++objectLive;
  return value;
}
function objectCall(symbol, operation, specs, resultType, args) {
  if (!wasm || objectPending) throw new Error('Wasm is not initialized');
  const states = args.map((value, index) => specs[index][0] ? objectState(value, specs[index][1]) : null);
  const seen = new Set();
  for (const state of states) if (state) {
    if (seen.has(state)) throw new Error('Duplicate object argument');
    seen.add(state);
  }
  ++objectActive;
  const handles = [];
  let entered = false, consumed = false;
  for (const state of states) if (state) state.busy = true;
  try {
    for (let i = 0; i < args.length; ++i) handles.push(addObject(states[i] ? states[i].id : args[i]));
    entered = true;
    const bits = BigInt.asUintN(64, wasm[symbol](...handles));
    consumed = (bits >> 63n) !== 0n;
    const error = Number((bits >> 32n) & 0x7fffffffn);
    if (error) throw takeObject(error - 1);
    const result = takeObject(Number(bits & 0xffffffffn));
    return resultType ? objectWrap(resultType, result) : result;
  } catch (error) {
    if (error instanceof WebAssembly.RuntimeError) consumed = entered;
    throw error;
  } finally {
    --objectActive;
    if (!entered) for (const handle of handles) dropObject(handle);
    for (let i = 0; i < states.length; ++i) if (states[i]) {
      states[i].busy = false;
      if (consumed && specs[i][0] === 1) {
        states[i].status = operation === 'free' ? 'released' : 'moved';
        --objectLive;
      }
    }
  }
}
)JS";
    auto        emit   = [&](const metadata::BindingRecord& record) {
        bool        free_function = record.operation == metadata::ObjectOperation::Function;
        const auto& function      = *std::ranges::find(
            model.types.functions, record.identity, &metadata::FunctionType::identity);
        auto op       = record.operation;
        bool receiver = op == metadata::ObjectOperation::Method ||
                        op == metadata::ObjectOperation::Consume ||
                        op == metadata::ObjectOperation::Release;
        if (free_function) output += "export function ";
        if (op == metadata::ObjectOperation::Static || op == metadata::ObjectOperation::Factory)
            output += "static ";
        output += record.js_name + "(";
        std::string args = receiver ? "this" : "", specs = "[";
        for (std::size_t i = 0; i < function.arguments.size(); ++i) {
            if (i) specs += ',';
            const auto& type = model.types.types[function.arguments[i]];
            specs += "[" +
                     std::to_string(type.kind == metadata::TypeKind::OwnedObject      ? 1
                                    : type.kind == metadata::TypeKind::BorrowedObject ? 2
                                                                                      : 0) +
                     "," + quote(type.name) + "]";
            if (receiver && i == 0) continue;
            if (i > (receiver ? 1 : 0)) output += ',';
            output += "arg" + std::to_string(i);
            if (! args.empty()) args += ',';
            args += "arg" + std::to_string(i);
        }
        output += ") {\n";
        if (op == metadata::ObjectOperation::Constructor)
            output += "if (new.target !== " + record.js_class +
                      ") throw new TypeError('Object subclassing is unsupported');\n";
        if (op == metadata::ObjectOperation::Release)
            output += "const state = objectStates.get(this); if (state?.type === " +
                      quote(record.js_class) + " && state.status === 'released') return;\n";
        const auto& result = model.types.types[function.result];
        output += "return objectCall(" + quote(record.wasm_symbol) + "," +
                  quote(op == metadata::ObjectOperation::Release ? "free" : "call") + "," + specs +
                  "]," +
                  (result.kind == metadata::TypeKind::OwnedObject ? quote(result.name) : "null") +
                  ",[" + args + "]);\n}\n";
    };
    for (const auto& record : model.bindings)
        if (record.operation == metadata::ObjectOperation::Function) emit(record);
    for (const auto& cls : model.classes) {
        output += "export class " + cls.name + " {\n";
        bool constructor = false;
        for (auto index : cls.members) {
            const auto& record = model.bindings[index];
            constructor |= record.operation == metadata::ObjectOperation::Constructor;
            emit(record);
        }
        if (! constructor)
            output += "constructor() { throw new TypeError('Use an object factory'); }\n";
        output += "}\nobjectClasses[" + quote(cls.name) + "] = " + cls.name + ";\n";
    }
    return output;
}
} // namespace wasmto::bindgen
