export module wasmto.examples.noise;

import rstd;
import linoise;
import wasmto;

using namespace rstd::prelude;
using namespace rstd::literals;

namespace wasmto::examples::noise
{
struct SourceSettings {
    u32 algorithm, seed, mode, octaves;
    f64 lacunarity, gain;
    u32 metric, field;
    f64 jitter;
    u32 kind {};
    f64 step = 0.001_f64;
};

class Sampler {
    Option<linoise::Fractal>      fractal_;
    Option<linoise::Cellular>     cellular_;
    Option<linoise::VectorNoise3> vector_;
    Option<linoise::CurlNoise3<>> curl_;
    u32                           field_ {};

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
    static auto make(SourceSettings config) -> Option<Sampler> {
        if (config.kind > 2_u32 || config.algorithm > 3_u32 || config.mode > 3_u32 ||
            config.metric > 1_u32 || config.field > 3_u32 ||
            (config.kind != 0_u32 && config.algorithm == 3_u32))
            return {};
        Sampler result;
        if (config.algorithm == 3_u32) {
            auto source = linoise::Cellular::make(
                config.seed,
                { static_cast<linoise::CellularMetric>(config.metric.to_primitive()),
                  config.jitter });
            if (source.is_err()) return {};
            result.cellular_ = Some(rstd::move(*source));
            result.field_    = config.field;
        } else {
            const auto combination =
                config.mode == 0_u32
                    ? linoise::FractalMode::Fbm
                    : static_cast<linoise::FractalMode>((config.mode - 1_u32).to_primitive());
            const auto settings =
                config.mode == 0_u32
                    ? linoise::FractalSettings { 1_u32, 2.0_f64, 0.5_f64 }
                    : linoise::FractalSettings { config.octaves, config.lacunarity, config.gain };
            auto source = linoise::Fractal::make(
                linoise::Noise(config.seed),
                static_cast<linoise::Algorithm>(config.algorithm.to_primitive()),
                combination,
                settings);
            if (source.is_err()) return {};
            if (config.kind == 0_u32)
                result.fractal_ = Some(rstd::move(*source));
            else {
                auto vector = linoise::VectorNoise3::make(rstd::move(*source));
                if (vector.is_err()) return {};
                if (config.kind == 1_u32)
                    result.vector_ = Some(rstd::move(*vector));
                else {
                    auto curl = linoise::CurlNoise3<>::make(rstd::move(*vector), { config.step });
                    if (curl.is_err()) return {};
                    result.curl_ = Some(rstd::move(*curl));
                }
            }
        }
        return Some(rstd::move(result));
    }

    auto coordinate_limit() const -> f64 {
        if (vector_.is_some()) return vector_->coordinate_limit();
        if (curl_.is_some()) return curl_->coordinate_limit();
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
    auto sample_vector(f64 x, f64 y, f64 z) const -> array<f64, 3> {
        return vector_.is_some() ? vector_->sample3(x, y, z) : curl_->sample3(x, y, z);
    }
    auto shade(f64 value, u32 dimensions) const -> f64 {
        if (cellular_.is_none() || field_ == 0_u32) return value;
        const auto bound = cellular_->settings().metric == linoise::CellularMetric::Euclidean
                               ? as_cast<f64>(dimensions).sqrt()
                               : as_cast<f64>(dimensions);
        return 2.0_f64 * value / bound - 1.0_f64;
    }
};

struct RenderSettings {
    SourceSettings source;
    u32            dimensions;
    f64            span, offset_x, offset_y, z;
    u32            size, palette;
    u32            output = 4_u32;
    f64            range  = 1.0_f64;
};

auto colorize(f64 shade, u32 palette) -> array<byte, 3> {
    const auto gray = as_cast<u32>((shade * 255.0_f64 + 0.5_f64).floor());
    if (palette == 0_u32) return { as_cast<byte>(gray), as_cast<byte>(gray), as_cast<byte>(gray) };
    if (palette == 1_u32)
        return { as_cast<byte>(27_u32 + gray * 192_u32 / 255_u32),
                 as_cast<byte>(45_u32 + gray * 187_u32 / 255_u32),
                 as_cast<byte>(83_u32 + gray * 162_u32 / 255_u32) };
    constexpr array<array<f64, 3>, 5> terrain { array<f64, 3> { 22.0_f64, 63.0_f64, 82.0_f64 },
                                                array<f64, 3> { 58.0_f64, 119.0_f64, 132.0_f64 },
                                                array<f64, 3> { 94.0_f64, 129.0_f64, 80.0_f64 },
                                                array<f64, 3> { 151.0_f64, 135.0_f64, 110.0_f64 },
                                                array<f64, 3> { 237.0_f64, 239.0_f64, 227.0_f64 } };
    const auto                        position = shade * 4.0_f64;
    const auto                        lower    = as_cast<usize>(position.floor());
    const auto                        upper    = lower < usize(4) ? lower + usize(1) : lower;
    const auto                        t        = position - as_cast<f64>(lower);
    array<byte, 3>                    color;
    for (usize channel {}; channel < usize(3); ++channel)
        color[channel] =
            as_cast<byte>((terrain[lower][channel] +
                           t * (terrain[upper][channel] - terrain[lower][channel]) + 0.5_f64)
                              .floor());
    return color;
}

auto render_image(RenderSettings config) -> Vec<byte> {
    const bool vector  = config.source.kind != 0_u32;
    const auto maximum = config.source.kind == 2_u32 ? 256_u32 : vector ? 512_u32 : 1024_u32;
    if ((config.dimensions != 2_u32 && config.dimensions != 3_u32) ||
        (vector && config.dimensions != 3_u32) || config.size < 16_u32 || config.size > maximum ||
        config.palette > 2_u32 || ! config.span.is_finite() || config.span <= 0.0_f64 ||
        ! config.offset_x.is_finite() || ! config.offset_y.is_finite() || ! config.z.is_finite() ||
        (vector &&
         (config.output > 4_u32 || ! config.range.is_finite() || config.range <= 0.0_f64)))
        return {};
    auto source = Sampler::make(config.source);
    if (source.is_none() ||
        config.offset_x.abs() + config.span / 2.0_f64 > source->coordinate_limit() ||
        config.offset_y.abs() + config.span / 2.0_f64 > source->coordinate_limit() ||
        (config.dimensions == 3_u32 && config.z.abs() > source->coordinate_limit()))
        return {};
    const auto side   = as_cast<usize>(config.size);
    auto       result = Vec<byte>::with_capacity(side * side * usize(4));
    for (usize row {}; row < side; ++row) {
        const auto y =
            config.offset_y +
            ((as_cast<f64>(row) + 0.5_f64) / as_cast<f64>(config.size) - 0.5_f64) * config.span;
        for (usize column {}; column < side; ++column) {
            const auto x =
                config.offset_x +
                ((as_cast<f64>(column) + 0.5_f64) / as_cast<f64>(config.size) - 0.5_f64) *
                    config.span;
            array<byte, 3> color;
            if (vector) {
                const auto value = source->sample_vector(x, y, config.z);
                for (auto component : value)
                    if (! component.is_finite()) return {};
                if (config.output == 4_u32) {
                    for (usize channel {}; channel < usize(3); ++channel) {
                        const auto shade = (0.5_f64 + value[channel] / (2.0_f64 * config.range))
                                               .clamp(0.0_f64, 1.0_f64);
                        color[channel]   = as_cast<byte>((shade * 255.0_f64 + 0.5_f64).floor());
                    }
                } else {
                    const auto shade = config.output == 3_u32
                                           ? ((value[usize(0)] * value[usize(0)] +
                                               value[usize(1)] * value[usize(1)] +
                                               value[usize(2)] * value[usize(2)])
                                                  .sqrt() /
                                              config.range)
                                                 .clamp(0.0_f64, 1.0_f64)
                                           : (0.5_f64 + value[as_cast<usize>(config.output)] /
                                                            (2.0_f64 * config.range))
                                                 .clamp(0.0_f64, 1.0_f64);
                    color            = colorize(shade, config.palette);
                }
            } else {
                const auto value = config.dimensions == 2_u32 ? source->sample2(x, y)
                                                              : source->sample3(x, y, config.z);
                if (! value.is_finite()) return {};
                color = colorize(((source->shade(value, config.dimensions) + 1.0_f64) / 2.0_f64)
                                     .clamp(0.0_f64, 1.0_f64),
                                 config.palette);
            }
            for (auto channel : color) result.push(rstd::move(channel));
            result.push(byte(255));
        }
    }
    return result;
}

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
        Sampler::make({ algorithm, seed, mode, octaves, lacunarity, gain, metric, field, jitter });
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
    return render_image(
        { { algorithm, seed, mode, octaves, lacunarity, gain, metric, field, jitter },
          dimensions,
          span,
          offset_x,
          offset_y,
          z,
          size,
          palette });
}

[[pmacro::attr("wasmto::bindgen",
               export_name("wasmto_noise_sample_vector_field"),
               js_name("sampleVectorField"))]]
auto sample_vector_field(u32 kind,
                         u32 algorithm,
                         u32 seed,
                         u32 mode,
                         u32 octaves,
                         f64 lacunarity,
                         f64 gain,
                         f64 step,
                         f64 x,
                         f64 y,
                         f64 z) -> wasmto::JsValue {
    array<f64, 3> value { f64::NAN_, f64::NAN_, f64::NAN_ };
    if (kind == 1_u32 || kind == 2_u32) {
        auto source = Sampler::make({ algorithm,
                                      seed,
                                      mode,
                                      octaves,
                                      lacunarity,
                                      gain,
                                      0_u32,
                                      0_u32,
                                      1.0_f64,
                                      kind,
                                      step });
        if (source.is_some()) value = source->sample_vector(x, y, z);
    }
    return wasmto::encode_js_sequence(slice<f64>::from_raw_parts(&value[usize(0)], usize(3)))
        .unwrap();
}

[[pmacro::attr("wasmto::bindgen",
               export_name("wasmto_noise_render_vector_field"),
               js_name("renderVectorField"))]]
auto render_vector_field(u32 kind,
                         u32 algorithm,
                         u32 seed,
                         u32 mode,
                         u32 octaves,
                         f64 lacunarity,
                         f64 gain,
                         f64 step,
                         u32 output,
                         f64 range,
                         f64 span,
                         f64 offset_x,
                         f64 offset_y,
                         f64 z,
                         u32 size,
                         u32 palette) -> Vec<byte> {
    if (kind != 1_u32 && kind != 2_u32) return {};
    return render_image(
        { { algorithm, seed, mode, octaves, lacunarity, gain, 0_u32, 0_u32, 1.0_f64, kind, step },
          3_u32,
          span,
          offset_x,
          offset_y,
          z,
          size,
          palette,
          output,
          range });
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
