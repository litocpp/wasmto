export module wasmto.examples.noise;

import rstd;
import linoise;
import wasmto;

using namespace rstd::prelude;
using namespace rstd::literals;

namespace wasmto::examples::noise
{

[[pmacro::attr("wasmto::bindgen", export_name("wasmto_noise_sample"), js_name("sampleNoise"))]]
auto sample(u32 algorithm,
            u32 seed,
            u32 dimensions,
            u32 octaves,
            f64 lacunarity,
            f64 gain,
            f64 x,
            f64 y,
            f64 z) -> f64 {
    if (algorithm > 1_u32 || (dimensions != 2_u32 && dimensions != 3_u32)) return f64::NAN_;
    auto source = linoise::Fbm::make(linoise::Noise(seed),
                                     static_cast<linoise::Algorithm>(algorithm.to_primitive()),
                                     { octaves, lacunarity, gain });
    if (source.is_err()) return f64::NAN_;
    return dimensions == 2_u32 ? source->sample2(x, y) : source->sample3(x, y, z);
}

[[pmacro::attr("wasmto::bindgen", export_name("wasmto_noise_render"), js_name("renderNoise"))]]
auto render(u32 algorithm,
            u32 seed,
            u32 dimensions,
            u32 octaves,
            f64 lacunarity,
            f64 gain,
            f64 span,
            f64 z,
            u32 size,
            u32 palette) -> Vec<byte> {
    if (algorithm > 1_u32 || (dimensions != 2_u32 && dimensions != 3_u32) || size < 16_u32 ||
        size > 1024_u32 || palette > 1_u32 || ! span.is_finite() || span <= 0.0_f64 ||
        ! z.is_finite())
        return {};
    auto source = linoise::Fbm::make(linoise::Noise(seed),
                                     static_cast<linoise::Algorithm>(algorithm.to_primitive()),
                                     { octaves, lacunarity, gain });
    if (source.is_err() || span / 2.0_f64 > source->coordinate_limit() ||
        (dimensions == 3_u32 && z.abs() > source->coordinate_limit()))
        return {};
    const auto side   = as_cast<usize>(size);
    auto       output = Vec<byte>::with_capacity(side * side * usize(4));
    for (usize row {}; row < side; ++row) {
        const auto y = ((as_cast<f64>(row) + 0.5_f64) / as_cast<f64>(size) - 0.5_f64) * span;
        for (usize column {}; column < side; ++column) {
            const auto x = ((as_cast<f64>(column) + 0.5_f64) / as_cast<f64>(size) - 0.5_f64) * span;
            const auto value =
                dimensions == 2_u32 ? source->sample2(x, y) : source->sample3(x, y, z);
            if (! value.is_finite()) return {};
            const auto gray = as_cast<u32>(
                (((value + 1.0_f64) * 127.5_f64).clamp(0.0_f64, 255.0_f64) + 0.5_f64).floor());
            if (palette == 0_u32) {
                output.push(as_cast<byte>(gray));
                output.push(as_cast<byte>(gray));
                output.push(as_cast<byte>(gray));
            } else {
                output.push(as_cast<byte>(27_u32 + gray * 192_u32 / 255_u32));
                output.push(as_cast<byte>(45_u32 + gray * 187_u32 / 255_u32));
                output.push(as_cast<byte>(83_u32 + gray * 162_u32 / 255_u32));
            }
            output.push(as_cast<byte>(255_u32));
        }
    }
    return output;
}

} // namespace wasmto::examples::noise
