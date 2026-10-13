export module wasmto.examples.webgl_triangle;

import rstd;
import wasmto;
import wasmto.web;

using namespace rstd::prelude;
using namespace rstd::literals;
using namespace wasmto;
using namespace wasmto::web;

namespace wasmto::examples::webgl_triangle
{
using Gl = WebGL2RenderingContext;

struct Renderer {
    Option<Gl>                     context;
    Option<WebGLProgram>           program;
    Option<WebGLBuffer>            vertices;
    Option<WebGLBuffer>            indices;
    Option<WebGLVertexArrayObject> vertex_array;
    Option<WebGLUniformLocation>   transform;
    String                         error_message;
    u32                            width;
    u32                            height;

    inline static constexpr auto vertex_source   = R"glsl(#version 300 es
in vec2 position;
in vec3 color;
uniform mat4 transform;
out vec3 vertex_color;
void main() {
    gl_Position = transform * vec4(position, 0.0, 1.0);
    vertex_color = color;
}
)glsl"_str;
    inline static constexpr auto fragment_source = R"glsl(#version 300 es
precision mediump float;
in vec3 vertex_color;
out vec4 pixel;
void main() { pixel = vec4(vertex_color, 1.0); }
)glsl"_str;

    void message(ref<str> value) { error_message = String::make(value); }
    void js_error(JsError error) {
        auto text     = error.value().property("message"_str).as_string();
        error_message = text.is_some() ? rstd::move(*text) : String::make("WebGL call failed"_str);
    }
    template<typename T>
    auto accepted(Result<T, JsError> result) -> bool {
        if (result.is_ok()) return true;
        js_error(rstd::move(result).unwrap_err());
        return false;
    }

    void release(bool lost) {
        if (context.is_some() && ! lost) {
            if (vertex_array.is_some()) context->delete_vertex_array(vertex_array);
            if (indices.is_some()) context->delete_buffer(indices);
            if (vertices.is_some()) context->delete_buffer(vertices);
            if (program.is_some()) context->delete_program(program);
        }
        transform    = None();
        vertex_array = None();
        indices      = None();
        vertices     = None();
        program      = None();
    }

    auto shader(u32 type, ref<str> source) -> Option<WebGLShader> {
        auto created = context->create_shader(type);
        if (created.is_err()) {
            js_error(rstd::move(created).unwrap_err());
            return None();
        }
        auto result = rstd::move(created).unwrap();
        if (result.is_none()) {
            message("Could not create shader"_str);
            return None();
        }
        if (! accepted(context->shader_source(*result, source)) ||
            ! accepted(context->compile_shader(*result))) {
            context->delete_shader(result);
            return None();
        }
        auto status = context->get_shader_parameter(*result, Gl::COMPILE_STATUS);
        if (status.is_err()) {
            js_error(rstd::move(status).unwrap_err());
            context->delete_shader(result);
            return None();
        }
        if (! status->as_bool().unwrap_or(false)) {
            auto log = context->get_shader_info_log(*result);
            if (log.is_ok() && log->is_some())
                error_message = rstd::move(**log);
            else
                message("Shader compilation failed"_str);
            context->delete_shader(result);
            return None();
        }
        return rstd::move(result);
    }

    auto initialize(JsValue value, ref<str> source) -> bool {
        release(false);
        context       = Some(Gl(rstd::move(value)));
        error_message = String::make();
        auto lost     = context->is_context_lost();
        if (lost.is_err()) {
            js_error(rstd::move(lost).unwrap_err());
            return false;
        }
        if (*lost) {
            message("WebGL context is lost"_str);
            return false;
        }
        auto vertex = shader(Gl::VERTEX_SHADER, source.is_empty() ? vertex_source : source);
        if (vertex.is_none()) return false;
        auto fragment = shader(Gl::FRAGMENT_SHADER, fragment_source);
        if (fragment.is_none()) {
            context->delete_shader(vertex);
            return false;
        }
        auto created_program = context->create_program();
        if (created_program.is_err()) {
            js_error(rstd::move(created_program).unwrap_err());
            context->delete_shader(vertex);
            context->delete_shader(fragment);
            return false;
        }
        program = rstd::move(created_program).unwrap();
        if (program.is_none()) {
            message("Could not create program"_str);
            context->delete_shader(vertex);
            context->delete_shader(fragment);
            return false;
        }
        bool linked = accepted(context->attach_shader(*program, *vertex)) &&
                      accepted(context->attach_shader(*program, *fragment)) &&
                      accepted(context->link_program(*program));
        context->delete_shader(vertex);
        context->delete_shader(fragment);
        if (! linked) {
            release(false);
            return false;
        }
        auto status = context->get_program_parameter(*program, Gl::LINK_STATUS);
        if (status.is_err()) {
            js_error(rstd::move(status).unwrap_err());
            release(false);
            return false;
        }
        if (! status->as_bool().unwrap_or(false)) {
            auto log = context->get_program_info_log(*program);
            if (log.is_ok() && log->is_some())
                error_message = rstd::move(**log);
            else
                message("Program linking failed"_str);
            release(false);
            return false;
        }
        auto array = context->create_vertex_array();
        auto vbo   = context->create_buffer();
        auto ebo   = context->create_buffer();
        if (array.is_ok()) vertex_array = rstd::move(array).unwrap();
        if (vbo.is_ok()) vertices = rstd::move(vbo).unwrap();
        if (ebo.is_ok()) indices = rstd::move(ebo).unwrap();
        if (vertex_array.is_none() || vertices.is_none() || indices.is_none()) {
            message("Could not create vertex buffers"_str);
            release(false);
            return false;
        }
        const f32 data[] = {
            -0.65_f32, -0.48_f32, 0.20_f32, 0.36_f32, 0.72_f32, 0.65_f32, -0.48_f32, 0.79_f32,
            0.34_f32,  0.29_f32,  0.0_f32,  0.70_f32, 0.29_f32, 0.63_f32, 0.54_f32,
        };
        const u32 elements[] = { 0_u32, 1_u32, 2_u32 };
        auto      position   = context->get_attrib_location(*program, "position"_str);
        auto      color      = context->get_attrib_location(*program, "color"_str);
        if (position.is_err() || color.is_err() || *position < i32 {} || *color < i32 {}) {
            message("Missing vertex attribute"_str);
            release(false);
            return false;
        }
        bool uploaded =
            accepted(context->bind_vertex_array(vertex_array)) &&
            accepted(context->bind_buffer(Gl::ARRAY_BUFFER, vertices)) &&
            accepted(context->buffer_data_f32(
                Gl::ARRAY_BUFFER, slice<f32>::from_raw_parts(data, usize(15)), Gl::STATIC_DRAW)) &&
            accepted(context->bind_buffer(Gl::ELEMENT_ARRAY_BUFFER, indices)) &&
            accepted(context->buffer_data_u32(Gl::ELEMENT_ARRAY_BUFFER,
                                              slice<u32>::from_raw_parts(elements, usize(3)),
                                              Gl::STATIC_DRAW)) &&
            accepted(context->enable_vertex_attrib_array(as_cast<u32>(*position))) &&
            accepted(context->vertex_attrib_pointer(
                as_cast<u32>(*position), i32(2), Gl::FLOAT, false, i32(20), i64 {})) &&
            accepted(context->enable_vertex_attrib_array(as_cast<u32>(*color))) &&
            accepted(context->vertex_attrib_pointer(
                as_cast<u32>(*color), i32(3), Gl::FLOAT, false, i32(20), i64(8)));
        auto uniform = context->get_uniform_location(*program, "transform"_str);
        if (uniform.is_ok()) transform = rstd::move(uniform).unwrap();
        if (! uploaded || transform.is_none()) {
            if (error_message.is_empty()) message("Missing transform uniform"_str);
            release(false);
            return false;
        }
        width  = u32 {};
        height = u32 {};
        return true;
    }

    auto draw(f64 milliseconds, u32 pixels_wide, u32 pixels_high) -> bool {
        if (program.is_none() || ! milliseconds.is_finite() || pixels_wide == u32 {} ||
            pixels_high == u32 {} || pixels_wide > 4096_u32 || pixels_high > 4096_u32)
            return false;
        width      = pixels_wide;
        height     = pixels_high;
        auto angle = milliseconds * 0.00065_f64;
        angle -= (angle / f64::consts::TAU).floor() * f64::consts::TAU;
        if (angle > f64::consts::PI) angle -= f64::consts::TAU;
        auto cosine = 1.0_f64;
        auto sine   = angle;
        auto c      = 1.0_f64;
        auto s      = angle;
        for (i32 n(1); n < i32(11); n += 1_i32) {
            auto twice = as_cast<f64>(n) * 2.0_f64;
            c *= -angle * angle / ((twice - 1.0_f64) * twice);
            s *= -angle * angle / (twice * (twice + 1.0_f64));
            cosine += c;
            sine += s;
        }
        auto aspect = as_cast<f64>(height) / as_cast<f64>(width);
        if (aspect > 1.0_f64) aspect = 1.0_f64;
        const f32 matrix[] = { as_cast<f32>(cosine * aspect),
                               as_cast<f32>(sine),
                               0.0_f32,
                               0.0_f32,
                               as_cast<f32>(-sine * aspect),
                               as_cast<f32>(cosine),
                               0.0_f32,
                               0.0_f32,
                               0.0_f32,
                               0.0_f32,
                               1.0_f32,
                               0.0_f32,
                               0.0_f32,
                               0.0_f32,
                               0.0_f32,
                               1.0_f32 };
        bool      rendered =
            accepted(
                context->viewport(i32 {}, i32 {}, as_cast<i32>(width), as_cast<i32>(height))) &&
            accepted(context->clear_color(0.976_f32, 0.984_f32, 0.992_f32, 1.0_f32)) &&
            accepted(context->clear(Gl::COLOR_BUFFER_BIT)) &&
            accepted(context->use_program(program)) &&
            accepted(context->bind_vertex_array(vertex_array)) &&
            accepted(context->uniform_matrix4fv(
                transform, false, slice<f32>::from_raw_parts(matrix, usize(16)))) &&
            accepted(context->draw_elements(Gl::TRIANGLES, i32(3), Gl::UNSIGNED_INT, i64 {}));
        auto error = context->get_error();
        if (error.is_err() || *error != Gl::NO_ERROR) {
            message("WebGL reported a rendering error"_str);
            return false;
        }
        return rendered;
    }

    auto pixels() -> Vec<byte> {
        if (context.is_none() || width == u32 {} || height == u32 {}) return {};
        auto output = Vec<byte>::make();
        output.resize(as_cast<usize>(width) * as_cast<usize>(height) * usize(4), byte {});
        if (! accepted(context->read_pixels(i32 {},
                                            i32 {},
                                            as_cast<i32>(width),
                                            as_cast<i32>(height),
                                            Gl::RGBA,
                                            Gl::UNSIGNED_BYTE,
                                            output.as_mut_slice().as_mut_ref())))
            return {};
        return output;
    }

    auto error() -> String { return String::make(error_message.as_str()); }

    void destroy(bool lost) {
        release(lost);
        context = None();
        width   = u32 {};
        height  = u32 {};
    }
};
// The page owns renderer cleanup; bare Wasm has no process exit callbacks.
auto renderer = rstd::mem::ManuallyDrop<Renderer>::make(Renderer {});
[[pmacro::attr("wasmto::bindgen",
               export_name("wasmto_triangle_initialize"),
               js_name("initialize"))]]
auto initialize(JsValue context, ref<str> source) -> bool {
    return renderer->initialize(rstd::move(context), source);
}
[[pmacro::attr("wasmto::bindgen", export_name("wasmto_triangle_draw"), js_name("draw"))]]
auto draw(f64 time, u32 width, u32 height) -> bool {
    return renderer->draw(time, width, height);
}
[[pmacro::attr("wasmto::bindgen", export_name("wasmto_triangle_pixels"), js_name("pixels"))]]
auto pixels() -> Vec<byte> {
    return renderer->pixels();
}
[[pmacro::attr("wasmto::bindgen", export_name("wasmto_triangle_error"), js_name("errorMessage"))]]
auto error() -> String {
    return renderer->error();
}
[[pmacro::attr("wasmto::bindgen", export_name("wasmto_triangle_destroy"), js_name("destroy"))]]
void destroy(bool lost) {
    renderer->destroy(lost);
}

} // namespace wasmto::examples::webgl_triangle
