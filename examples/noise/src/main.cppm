export module wasmto.examples.noise;

import rstd;
import linoise;
import wasmto;

using namespace rstd::prelude;
using namespace rstd::literals;

namespace wasmto::examples::noise
{
class Sampler {
    Option<linoise::Fractal>  fractal_;
    Option<linoise::Cellular> cellular_;
    u32                       field_ {};

    auto select(linoise::CellularSample sample) const -> f64 {
        switch (field_.to_primitive()) {
        case 0: return sample.value;
        case 1: return sample.f1;
        case 2: return sample.f2;
        case 3: return sample.f2 - sample.f1;
        }
        return f64::NAN_;
    }

public:
    static auto make(u32 algorithm,
                     u32 seed,
                     u32 mode,
                     u32 octaves,
                     f64 lacunarity,
                     f64 gain,
                     u32 metric,
                     u32 field,
                     f64 jitter) -> Option<Sampler> {
        if (algorithm > 3_u32 || mode > 3_u32 || metric > 1_u32 || field > 3_u32) return {};
        Sampler result;
        if (algorithm == 3_u32) {
            auto source = linoise::Cellular::make(
                seed, { static_cast<linoise::CellularMetric>(metric.to_primitive()), jitter });
            if (source.is_err()) return {};
            result.cellular_ = Some(rstd::move(*source));
            result.field_    = field;
        } else {
            const auto combination =
                mode == 0_u32 ? linoise::FractalMode::Fbm
                              : static_cast<linoise::FractalMode>((mode - 1_u32).to_primitive());
            const auto settings = mode == 0_u32
                                      ? linoise::FractalSettings { 1_u32, 2.0_f64, 0.5_f64 }
                                      : linoise::FractalSettings { octaves, lacunarity, gain };
            auto       source =
                linoise::Fractal::make(linoise::Noise(seed),
                                       static_cast<linoise::Algorithm>(algorithm.to_primitive()),
                                       combination,
                                       settings);
            if (source.is_err()) return {};
            result.fractal_ = Some(rstd::move(*source));
        }
        return Some(rstd::move(result));
    }

    auto coordinate_limit() const -> f64 {
        return fractal_.is_some() ? fractal_->coordinate_limit()
                                  : linoise::Cellular::coordinate_limit;
    }
    auto sample2(f64 x, f64 y) const -> f64 {
        return fractal_.is_some() ? fractal_->sample2(x, y) : select(cellular_->sample2(x, y));
    }
    auto sample3(f64 x, f64 y, f64 z) const -> f64 {
        return fractal_.is_some() ? fractal_->sample3(x, y, z)
                                  : select(cellular_->sample3(x, y, z));
    }
    auto shade(f64 value, u32 dimensions) const -> f64 {
        if (cellular_.is_none() || field_ == 0_u32) return value;
        const auto bound = cellular_->settings().metric == linoise::CellularMetric::Euclidean
                               ? as_cast<f64>(dimensions).sqrt()
                               : as_cast<f64>(dimensions);
        return 2.0_f64 * value / bound - 1.0_f64;
    }
};

[[pmacro::attr("wasmto::bindgen",
               export_name("wasmto_noise_sample_field"),
               js_name("sampleField"))]]
auto sample_field(u32 algorithm,
                  u32 seed,
                  u32 dimensions,
                  u32 mode,
                  u32 octaves,
                  f64 lacunarity,
                  f64 gain,
                  u32 metric,
                  u32 field,
                  f64 jitter,
                  f64 x,
                  f64 y,
                  f64 z) -> f64 {
    if (dimensions != 2_u32 && dimensions != 3_u32) return f64::NAN_;
    auto source =
        Sampler::make(algorithm, seed, mode, octaves, lacunarity, gain, metric, field, jitter);
    if (source.is_none()) return f64::NAN_;
    return dimensions == 2_u32 ? source->sample2(x, y) : source->sample3(x, y, z);
}

[[pmacro::attr("wasmto::bindgen",
               export_name("wasmto_noise_render_field"),
               js_name("renderField"))]]
auto render_field(u32 algorithm,
                  u32 seed,
                  u32 dimensions,
                  u32 mode,
                  u32 octaves,
                  f64 lacunarity,
                  f64 gain,
                  u32 metric,
                  u32 field,
                  f64 jitter,
                  f64 span,
                  f64 offset_x,
                  f64 offset_y,
                  f64 z,
                  u32 size,
                  u32 palette) -> Vec<byte> {
    if ((dimensions != 2_u32 && dimensions != 3_u32) || size < 16_u32 || size > 1024_u32 ||
        palette > 2_u32 || ! span.is_finite() || span <= 0.0_f64 || ! offset_x.is_finite() ||
        ! offset_y.is_finite() || ! z.is_finite())
        return {};
    auto source =
        Sampler::make(algorithm, seed, mode, octaves, lacunarity, gain, metric, field, jitter);
    if (source.is_none() || offset_x.abs() + span / 2.0_f64 > source->coordinate_limit() ||
        offset_y.abs() + span / 2.0_f64 > source->coordinate_limit() ||
        (dimensions == 3_u32 && z.abs() > source->coordinate_limit()))
        return {};
    const auto                        side   = as_cast<usize>(size);
    auto                              output = Vec<byte>::with_capacity(side * side * usize(4));
    constexpr array<array<f64, 3>, 5> terrain { array<f64, 3> { 22.0_f64, 63.0_f64, 82.0_f64 },
                                                array<f64, 3> { 58.0_f64, 119.0_f64, 132.0_f64 },
                                                array<f64, 3> { 94.0_f64, 129.0_f64, 80.0_f64 },
                                                array<f64, 3> { 151.0_f64, 135.0_f64, 110.0_f64 },
                                                array<f64, 3> { 237.0_f64, 239.0_f64, 227.0_f64 } };
    for (usize row {}; row < side; ++row) {
        const auto y =
            offset_y + ((as_cast<f64>(row) + 0.5_f64) / as_cast<f64>(size) - 0.5_f64) * span;
        for (usize column {}; column < side; ++column) {
            const auto x =
                offset_x + ((as_cast<f64>(column) + 0.5_f64) / as_cast<f64>(size) - 0.5_f64) * span;
            const auto value =
                dimensions == 2_u32 ? source->sample2(x, y) : source->sample3(x, y, z);
            if (! value.is_finite()) return {};
            const auto shade =
                ((source->shade(value, dimensions) + 1.0_f64) / 2.0_f64).clamp(0.0_f64, 1.0_f64);
            const auto gray = as_cast<u32>((shade * 255.0_f64 + 0.5_f64).floor());
            if (palette == 0_u32) {
                output.push(as_cast<byte>(gray));
                output.push(as_cast<byte>(gray));
                output.push(as_cast<byte>(gray));
            } else if (palette == 1_u32) {
                output.push(as_cast<byte>(27_u32 + gray * 192_u32 / 255_u32));
                output.push(as_cast<byte>(45_u32 + gray * 187_u32 / 255_u32));
                output.push(as_cast<byte>(83_u32 + gray * 162_u32 / 255_u32));
            } else {
                const auto position = shade * 4.0_f64;
                const auto lower    = as_cast<usize>(position.floor());
                const auto upper    = lower < usize(4) ? lower + usize(1) : lower;
                const auto t        = position - as_cast<f64>(lower);
                for (usize channel {}; channel < usize(3); ++channel)
                    output.push(as_cast<byte>(
                        (terrain[lower][channel] +
                         t * (terrain[upper][channel] - terrain[lower][channel]) + 0.5_f64)
                            .floor()));
            }
            output.push(as_cast<byte>(255_u32));
        }
    }
    return output;
}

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
    if (algorithm > 1_u32) return f64::NAN_;
    return sample_field(algorithm,
                        seed,
                        dimensions,
                        1_u32,
                        octaves,
                        lacunarity,
                        gain,
                        0_u32,
                        0_u32,
                        1.0_f64,
                        x,
                        y,
                        z);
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
    if (algorithm > 1_u32 || palette > 1_u32) return {};
    return render_field(algorithm,
                        seed,
                        dimensions,
                        1_u32,
                        octaves,
                        lacunarity,
                        gain,
                        0_u32,
                        0_u32,
                        1.0_f64,
                        span,
                        0.0_f64,
                        0.0_f64,
                        z,
                        size,
                        palette);
}
} // namespace wasmto::examples::noise
