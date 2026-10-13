export module wasmto.examples.image_filter;

import rstd;
import wasmto;

using namespace rstd::prelude;
using namespace rstd::literals;

namespace wasmto::examples::image_filter
{

[[pmacro::attr("wasmto::bindgen", export_name("wasmto_image_grayscale"), js_name("grayscale"))]]
auto grayscale(slice<byte> rgba, u32 width, u32 height) -> Vec<byte> {
    const auto pixels = uint64_t(width.to_primitive()) * height.to_primitive();
    if (width == u32 {} || height == u32 {} || pixels > 16000000 ||
        pixels * 4 != rgba.len().to_primitive())
        rstd::panic { "Expected RGBA pixels for an image of at most 16 million pixels" };

    auto output = Vec<byte>::from(rgba);
    for (usize index {}; index < output.len(); index += usize(4)) {
        const auto red   = as_cast<u32>(output[index]);
        const auto green = as_cast<u32>(output[index + usize(1)]);
        const auto blue  = as_cast<u32>(output[index + usize(2)]);
        const auto gray =
            as_cast<byte>((77_u32 * red + 150_u32 * green + 29_u32 * blue + 128_u32) >> 8_u64);
        output[index]            = gray;
        output[index + usize(1)] = gray;
        output[index + usize(2)] = gray;
    }
    return output;
}

} // namespace wasmto::examples::image_filter
