export module wasmto;
export import :value;
export import :binding;
export import :object;
import rstd;
using namespace rstd::prelude;
export namespace wasmto
{
[[pmacro::attr("wasmto::bindgen", import, js_namespace("performance"), js_name("now"))]]
auto performance_now() noexcept -> double;

[[pmacro::attr("wasmto::bindgen", export_name("wasmto_runtime_clock"), js_name("runtimeClock"))]]
inline auto runtime_clock() noexcept -> double {
    return performance_now();
}

[[pmacro::attr("wasmto::bindgen", import, js_namespace("text"), js_name("upper"))]]
auto imported_upper(ref<str> value) -> String;

[[pmacro::attr("wasmto::bindgen",
               export_name("wasmto_string_roundtrip"),
               js_name("stringRoundtrip"))]]
inline auto string_roundtrip(ref<str> value) -> String {
    return imported_upper(value);
}

[[pmacro::attr("wasmto::bindgen", import, js_namespace("bytes"), js_name("reverse"))]]
auto imported_reverse(slice<byte> value) -> Vec<byte>;

[[pmacro::attr("wasmto::bindgen",
               export_name("wasmto_bytes_roundtrip"),
               js_name("bytesRoundtrip"))]]
inline auto bytes_roundtrip(slice<byte> value) -> Vec<byte> {
    return imported_reverse(value);
}

[[pmacro::attr("wasmto::bindgen", import, js_namespace("values"), js_name("current"))]]
auto imported_value() -> JsValue;

[[pmacro::attr("wasmto::bindgen",
               export_name("wasmto_value_roundtrip"),
               js_name("valueRoundtrip"))]]
inline auto value_roundtrip(JsValue value) -> JsValue {
    return rstd::move(value);
}

[[pmacro::attr("wasmto::bindgen", import, js_namespace("values"), js_name("optional"))]]
auto imported_optional() -> Option<JsValue>;

[[pmacro::attr("wasmto::bindgen",
               export_name("wasmto_optional_present"),
               js_name("optionalPresent"))]]
inline auto optional_present() -> bool {
    return imported_optional().is_some();
}

[[pmacro::attr("wasmto::bindgen", import, js_namespace("values"), js_name("throwing"))]]
auto imported_fallible() -> Result<JsValue, wasmto::JsError>;

[[pmacro::attr("wasmto::bindgen", export_name("wasmto_catches_import"), js_name("catchesImport"))]]
inline auto catches_import() -> bool {
    return imported_fallible().is_err();
}

[[pmacro::attr("wasmto::bindgen", import, js_namespace("values"), js_name("promise"))]]
auto imported_promise() -> Promise<JsValue>;

[[pmacro::attr("wasmto::bindgen",
               export_name("wasmto_promise_roundtrip"),
               js_name("promiseRoundtrip"))]]
inline auto promise_roundtrip() -> Promise<JsValue> {
    return imported_promise();
}

[[pmacro::attr("wasmto::bindgen", import, js_namespace("values"), js_name("rejected"))]]
auto imported_rejected_promise() -> Promise<JsValue>;

[[pmacro::attr("wasmto::bindgen",
               export_name("wasmto_rejected_promise"),
               js_name("rejectedPromise"))]]
inline auto rejected_promise() -> Promise<JsValue> {
    return imported_rejected_promise();
}

} // namespace wasmto
