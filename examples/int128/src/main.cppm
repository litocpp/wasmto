export module wasmto.examples.int128;

import rstd;
import wasmto;

using namespace rstd::prelude;
using namespace rstd::literals;

namespace wasmto::examples::int128
{

auto failure(ref<str> message) -> Result<String, JsError> {
    return Err(JsError(JsValue::error(message)));
}

// Decimal strings preserve all 128 bits across the JavaScript boundary.
auto unsigned_result(ref<str> left, ref<str> right, ref<str> operation) -> Result<String, JsError> {
    auto lhs = rstd::from_str<u128>(left);
    auto rhs = rstd::from_str<u128>(right);
    if (lhs.is_err() || rhs.is_err())
        return failure("Expected unsigned 128-bit decimal integers"_str);
    const auto      a = lhs->to_primitive();
    const auto      b = rhs->to_primitive();
    rstd::uint128_t result;
    if (operation == "add"_str)
        result = a + b;
    else if (operation == "multiply"_str)
        result = a * b;
    else if (operation == "divide"_str || operation == "remainder"_str) {
        if (b == 0) return failure("Division by zero"_str);
        result = operation == "divide"_str ? a / b : a % b;
    } else if (operation == "shift-left"_str || operation == "shift-right"_str) {
        if (b >= 128) return failure("Shift must be less than 128"_str);
        result = operation == "shift-left"_str ? a << static_cast<unsigned>(b)
                                               : a >> static_cast<unsigned>(b);
    } else
        return failure("Unknown unsigned operation"_str);
    return Ok(rstd::format("{}", result));
}

auto signed_result(ref<str> left, ref<str> right, ref<str> operation) -> Result<String, JsError> {
    auto lhs = rstd::from_str<i128>(left);
    auto rhs = rstd::from_str<i128>(right);
    if (lhs.is_err() || rhs.is_err())
        return failure("Expected signed 128-bit decimal integers"_str);
    if (operation != "divide"_str && operation != "remainder"_str)
        return failure("Unknown signed operation"_str);
    if (*rhs == i128()) return failure("Division by zero"_str);
    if (*lhs == i128::MIN && *rhs == i128(-1)) return failure("Signed division overflow"_str);
    const auto a = lhs->to_primitive();
    const auto b = rhs->to_primitive();
    return Ok(rstd::format("{}", operation == "divide"_str ? a / b : a % b));
}

auto format_result(ref<str> text) -> Result<String, JsError> {
    auto value = rstd::from_str<i128>(text);
    if (value.is_err()) return failure("Expected a signed 128-bit decimal integer"_str);
    return Ok(rstd::format("{}|{:#x}|{:#o}", *value, *value, *value));
}

auto into_js(Result<String, JsError> result) -> JsValue {
    if (result.is_err()) return rstd::move(result).unwrap_err().into_value();
    return JsValue::string(result->as_str());
}

[[pmacro::attr("wasmto::bindgen", export_name("u128_calculate"), js_name("unsigned"))]]
auto calculate_unsigned(ref<str> left, ref<str> right, ref<str> operation) -> JsValue {
    return into_js(unsigned_result(left, right, operation));
}

[[pmacro::attr("wasmto::bindgen", export_name("i128_calculate"), js_name("signed"))]]
auto calculate_signed(ref<str> left, ref<str> right, ref<str> operation) -> JsValue {
    return into_js(signed_result(left, right, operation));
}

[[pmacro::attr("wasmto::bindgen", export_name("i128_format"), js_name("format"))]]
auto format_signed(ref<str> text) -> JsValue {
    return into_js(format_result(text));
}

} // namespace wasmto::examples::int128
