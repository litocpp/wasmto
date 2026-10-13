export module wasmto.examples.webgpu_triangle;

import rstd;
import wasmto;
import wasmto.web;

using namespace rstd::prelude;
using namespace rstd::literals;
using namespace wasmto;
using namespace wasmto::web;

namespace wasmto::examples::webgpu_triangle
{

struct Renderer {
    Option<GPU>               gpu;
    Option<GPUAdapter>        adapter;
    Option<GPUDevice>         device;
    Option<GPUCanvasContext>  context;
    Option<GPURenderPipeline> pipeline;
    Option<GPUBindGroup>      group;
    Option<GPUBuffer>         vertices;
    Option<GPUBuffer>         uniform;
    String                    message;
    u32                       maximum_dimension { 8192 };

    void error(JsError value) {
        message = value.value()
                      .property("message"_str)
                      .as_string()
                      .unwrap_or(String::make("WebGPU call failed"_str));
    }
    template<typename T>
    auto accept(Result<T, JsError> value) -> Option<T> {
        if (value.is_err()) {
            error(rstd::move(value).unwrap_err());
            return None();
        }
        return Some(rstd::move(value).unwrap());
    }
    void release(bool lost) {
        if (context.is_some()) context->unconfigure();
        if (! lost) {
            if (vertices.is_some()) vertices->destroy();
            if (uniform.is_some()) uniform->destroy();
            if (device.is_some()) device->destroy();
        }
        group    = None();
        pipeline = None();
        vertices = None();
        uniform  = None();
        context  = None();
        device   = None();
        adapter  = None();
    }
    auto buffer(u64 size, u32 usage) -> Option<GPUBuffer> {
        GPUBufferDescriptor descriptor;
        descriptor.size(size).usage(usage);
        return accept(device->create_buffer(descriptor));
    }
    auto initialize(JsValue device_value, JsValue context_value) -> bool {
        device      = Some(GPUDevice(rstd::move(device_value)));
        context     = Some(GPUCanvasContext(rstd::move(context_value)));
        message     = String::make();
        auto format = accept(gpu->get_preferred_canvas_format());
        if (format.is_none()) return false;
        GPUCanvasConfiguration configuration;
        configuration.device(GPUDevice(device->value()))
            .format(*format)
            .alpha_mode(GPUCanvasAlphaMode::Opaque);
        if (accept(context->configure(configuration)).is_none()) return false;
        static constexpr auto     code = R"wgsl(
struct Uniforms { angle: f32, padding: f32, scale: vec2f };
@group(0) @binding(0) var<uniform> uniforms: Uniforms;
struct VertexOutput { @builtin(position) position: vec4f, @location(0) color: vec3f };
@vertex fn vs_main(@location(0) position: vec2f, @location(1) color: vec3f) -> VertexOutput {
    let rotation = vec2f(cos(uniforms.angle), sin(uniforms.angle));
    let rotated = vec2f(position.x * rotation.x - position.y * rotation.y,
                        position.x * rotation.y + position.y * rotation.x);
    var output: VertexOutput;
    output.position = vec4f(rotated * uniforms.scale, 0.0, 1.0);
    output.color = color;
    return output;
}
@fragment fn fs_main(input: VertexOutput) -> @location(0) vec4f { return vec4f(input.color, 1.0); }
)wgsl"_str;
        GPUShaderModuleDescriptor shader_descriptor;
        shader_descriptor.code(code);
        auto shader = accept(device->create_shader_module(shader_descriptor));
        if (shader.is_none()) return false;
        GPUVertexAttribute position;
        position.shader_location(0_u32).offset(u64 {}).format(GPUVertexFormat::Float32x2);
        GPUVertexAttribute color;
        color.shader_location(1_u32).offset(u64(8)).format(GPUVertexFormat::Float32x3);
        auto attributes = Vec<GPUVertexAttribute>::make();
        attributes.push(rstd::move(position));
        attributes.push(rstd::move(color));
        GPUVertexBufferLayout vertex_layout;
        vertex_layout.array_stride(u64(20)).attributes(rstd::move(attributes));
        auto buffers = Vec<Option<GPUVertexBufferLayout>>::make();
        buffers.push(Some(rstd::move(vertex_layout)));
        GPUVertexState vertex;
        vertex.module(GPUShaderModule(shader->value()))
            .entry_point("vs_main"_str)
            .buffers(rstd::move(buffers));
        GPUColorTargetState target;
        target.format(*format);
        auto targets = Vec<Option<GPUColorTargetState>>::make();
        targets.push(Some(rstd::move(target)));
        GPUFragmentState fragment;
        fragment.module(GPUShaderModule(shader->value()))
            .entry_point("fs_main"_str)
            .targets(rstd::move(targets));
        GPURenderPipelineDescriptor pipeline_descriptor;
        pipeline_descriptor.layout(GPURenderPipelineDescriptor::Layout(GPUAutoLayoutMode::Auto))
            .vertex(rstd::move(vertex))
            .fragment(rstd::move(fragment));
        pipeline = accept(device->create_render_pipeline(pipeline_descriptor));
        if (pipeline.is_none()) return false;
        vertices = buffer(u64(60), GPUBufferUsage::VERTEX | GPUBufferUsage::COPY_DST);
        uniform  = buffer(u64(16), GPUBufferUsage::UNIFORM | GPUBufferUsage::COPY_DST);
        if (vertices.is_none() || uniform.is_none()) return false;
        auto queue = accept(device->queue());
        if (queue.is_none()) return false;
        const f32 data[] = {
            -0.65_f32, -0.48_f32, 0.20_f32, 0.36_f32, 0.72_f32, 0.65_f32, -0.48_f32, 0.79_f32,
            0.34_f32,  0.29_f32,  0.0_f32,  0.70_f32, 0.29_f32, 0.63_f32, 0.54_f32,
        };
        if (accept(queue->write_buffer_f32(
                       *vertices, u64 {}, slice<f32>::from_raw_parts(data, usize(15))))
                .is_none())
            return false;
        auto layout = accept(pipeline->get_bind_group_layout(0_u32));
        if (layout.is_none()) return false;
        GPUBufferBinding binding;
        binding.buffer(GPUBuffer(uniform->value())).size(u64(16));
        GPUBindGroupEntry entry;
        entry.binding(0_u32).resource(GPUBindGroupEntry::Resource(rstd::move(binding)));
        auto entries = Vec<GPUBindGroupEntry>::make();
        entries.push(rstd::move(entry));
        GPUBindGroupDescriptor descriptor;
        descriptor.layout(rstd::move(*layout)).entries(rstd::move(entries));
        group = accept(device->create_bind_group(descriptor));
        return group.is_some();
    }
    auto draw(f64 time, u32 width, u32 height) -> bool {
        if (device.is_none() || context.is_none() || pipeline.is_none() || group.is_none())
            return false;
        if (! time.is_finite() || width == u32 {} || height == u32 {} ||
            width > maximum_dimension || height > maximum_dimension)
            return false;
        auto angle = time / 1600.0_f64;
        angle -= (angle / f64::consts::TAU).floor() * f64::consts::TAU;
        auto      aspect   = as_cast<f32>(height) / as_cast<f32>(width);
        const f32 values[] = { as_cast<f32>(angle),
                               0.0_f32,
                               aspect < 1.0_f32 ? aspect : 1.0_f32,
                               aspect > 1.0_f32 ? 1.0_f32 / aspect : 1.0_f32 };
        auto      queue    = accept(device->queue());
        if (queue.is_none() ||
            accept(queue->write_buffer_f32(
                       *uniform, u64 {}, slice<f32>::from_raw_parts(values, usize(4))))
                .is_none())
            return false;
        auto encoder = accept(device->create_command_encoder());
        auto texture = accept(context->get_current_texture());
        if (encoder.is_none() || texture.is_none()) return false;
        auto view = accept(texture->create_view());
        if (view.is_none()) return false;
        GPUColorDict clear;
        clear.r(0.95_f64).g(0.97_f64).b(0.99_f64).a(1.0_f64);
        GPURenderPassColorAttachment attachment;
        attachment.view(GPURenderPassColorAttachment::View(rstd::move(*view)))
            .clear_value(GPURenderPassColorAttachment::ClearValue(rstd::move(clear)))
            .load_op(GPULoadOp::Clear)
            .store_op(GPUStoreOp::Store);
        auto attachments = Vec<Option<GPURenderPassColorAttachment>>::make();
        attachments.push(Some(rstd::move(attachment)));
        GPURenderPassDescriptor descriptor;
        descriptor.color_attachments(rstd::move(attachments));
        auto pass           = accept(encoder->begin_render_pass(descriptor));
        auto bound_group    = Some(GPUBindGroup(group->value()));
        auto bound_vertices = Some(GPUBuffer(vertices->value()));
        if (pass.is_none() || accept(pass->set_pipeline(*pipeline)).is_none() ||
            accept(pass->set_bind_group(0_u32, bound_group)).is_none() ||
            accept(pass->set_vertex_buffer(0_u32, bound_vertices)).is_none() ||
            accept(pass->draw(3_u32)).is_none() || accept(pass->end()).is_none())
            return false;
        auto command = accept(encoder->finish());
        if (command.is_none()) return false;
        const GPUCommandBuffer commands[] = { rstd::move(*command) };
        return accept(queue->submit(slice<GPUCommandBuffer>::from_raw_parts(commands, usize(1))))
            .is_some();
    }
};

[[clang::no_destroy]]
Renderer renderer;

[[pmacro::attr("wasmto::bindgen",
               export_name("webgpu_request_adapter"),
               js_name("requestAdapter"))]]
auto request_adapter(JsValue value) -> Promise<Option<GPUAdapter>> {
    renderer.gpu = Some(GPU(rstd::move(value)));
    auto result  = renderer.gpu->request_adapter();
    if (result.is_err())
        return Promise<Option<GPUAdapter>>::rejected(rstd::move(result).unwrap_err());
    return rstd::move(result).unwrap();
}
[[pmacro::attr("wasmto::bindgen", export_name("webgpu_request_device"), js_name("requestDevice"))]]
auto request_device(JsValue value) -> Promise<GPUDevice> {
    renderer.adapter = Some(GPUAdapter(rstd::move(value)));
    auto limits      = renderer.adapter->limits();
    if (limits.is_ok()) {
        auto maximum = limits->max_texture_dimension2d();
        if (maximum.is_ok()) renderer.maximum_dimension = *maximum;
    }
    auto result = renderer.adapter->request_device();
    if (result.is_err()) return Promise<GPUDevice>::rejected(rstd::move(result).unwrap_err());
    return rstd::move(result).unwrap();
}
[[pmacro::attr("wasmto::bindgen", export_name("webgpu_open_scope"), js_name("openScope"))]]
auto open_scope(JsValue value) -> bool {
    return GPUDevice(rstd::move(value)).push_error_scope(GPUErrorFilter::Validation).is_ok();
}
[[pmacro::attr("wasmto::bindgen", export_name("webgpu_close_scope"), js_name("closeScope"))]]
auto close_scope(JsValue value) -> Promise<Option<GPUError>> {
    auto result = GPUDevice(rstd::move(value)).pop_error_scope();
    if (result.is_err())
        return Promise<Option<GPUError>>::rejected(rstd::move(result).unwrap_err());
    return rstd::move(result).unwrap();
}
[[pmacro::attr("wasmto::bindgen", export_name("webgpu_device_lost"), js_name("deviceLost"))]]
auto device_lost(JsValue value) -> Promise<GPUDeviceLostInfo> {
    auto result = GPUDevice(rstd::move(value)).lost();
    if (result.is_err())
        return Promise<GPUDeviceLostInfo>::rejected(rstd::move(result).unwrap_err());
    return rstd::move(result).unwrap();
}
[[pmacro::attr("wasmto::bindgen", export_name("webgpu_initialize"), js_name("initialize"))]]
auto initialize(JsValue device, JsValue context) -> bool {
    return renderer.initialize(rstd::move(device), rstd::move(context));
}
[[pmacro::attr("wasmto::bindgen", export_name("webgpu_draw"), js_name("draw"))]]
auto draw(f64 time, u32 width, u32 height) -> bool {
    return renderer.draw(time, width, height);
}
[[pmacro::attr("wasmto::bindgen", export_name("webgpu_destroy"), js_name("destroy"))]]
void destroy(bool lost) {
    renderer.release(lost);
}
[[pmacro::attr("wasmto::bindgen", export_name("webgpu_destroy_device"), js_name("destroyDevice"))]]
void destroy_device(JsValue value) {
    GPUDevice(rstd::move(value)).destroy();
}
[[pmacro::attr("wasmto::bindgen", export_name("webgpu_error_message"), js_name("errorMessage"))]]
auto error_message() -> String {
    return String::make(renderer.message.as_str());
}
[[pmacro::attr("wasmto::bindgen",
               export_name("webgpu_maximum_dimension"),
               js_name("maximumDimension"))]]
auto maximum_dimension() -> u32 {
    return renderer.maximum_dimension;
}

} // namespace wasmto::examples::webgpu_triangle
