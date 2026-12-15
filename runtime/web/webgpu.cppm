// clang-format off
module;
#include <rstd/macro.hpp>

export module wasmto.web:webgpu;
import rstd;
import wasmto.core;
using namespace rstd::prelude;
using namespace rstd::literals;

export namespace wasmto::web {
struct GPUBindGroupTag;
using GPUBindGroup = wasmto::Handle<GPUBindGroupTag>;
struct GPUBindGroupLayoutTag;
using GPUBindGroupLayout = wasmto::Handle<GPUBindGroupLayoutTag>;
struct GPUCommandBufferTag;
using GPUCommandBuffer = wasmto::Handle<GPUCommandBufferTag>;
struct GPUExternalTextureTag;
using GPUExternalTexture = wasmto::Handle<GPUExternalTextureTag>;
struct GPUPipelineLayoutTag;
using GPUPipelineLayout = wasmto::Handle<GPUPipelineLayoutTag>;
struct GPUQuerySetTag;
using GPUQuerySet = wasmto::Handle<GPUQuerySetTag>;
struct GPUSamplerTag;
using GPUSampler = wasmto::Handle<GPUSamplerTag>;
struct GPUTextureViewTag;
using GPUTextureView = wasmto::Handle<GPUTextureViewTag>;
enum class GPUPowerPreference {Low_power,High_performance,};
enum class GPUTextureFormat {R8unorm,R8snorm,R8uint,R8sint,R16unorm,R16snorm,R16uint,R16sint,R16float,Rg8unorm,Rg8snorm,Rg8uint,Rg8sint,R32uint,R32sint,R32float,Rg16unorm,Rg16snorm,Rg16uint,Rg16sint,Rg16float,Rgba8unorm,Rgba8unorm_srgb,Rgba8snorm,Rgba8uint,Rgba8sint,Bgra8unorm,Bgra8unorm_srgb,Rgb9e5ufloat,Rgb10a2uint,Rgb10a2unorm,Rg11b10ufloat,Rg32uint,Rg32sint,Rg32float,Rgba16unorm,Rgba16snorm,Rgba16uint,Rgba16sint,Rgba16float,Rgba32uint,Rgba32sint,Rgba32float,Stencil8,Depth16unorm,Depth24plus,Depth24plus_stencil8,Depth32float,Depth32float_stencil8,Bc1_rgba_unorm,Bc1_rgba_unorm_srgb,Bc2_rgba_unorm,Bc2_rgba_unorm_srgb,Bc3_rgba_unorm,Bc3_rgba_unorm_srgb,Bc4_r_unorm,Bc4_r_snorm,Bc5_rg_unorm,Bc5_rg_snorm,Bc6h_rgb_ufloat,Bc6h_rgb_float,Bc7_rgba_unorm,Bc7_rgba_unorm_srgb,Etc2_rgb8unorm,Etc2_rgb8unorm_srgb,Etc2_rgb8a1unorm,Etc2_rgb8a1unorm_srgb,Etc2_rgba8unorm,Etc2_rgba8unorm_srgb,Eac_r11unorm,Eac_r11snorm,Eac_rg11unorm,Eac_rg11snorm,Astc_4x4_unorm,Astc_4x4_unorm_srgb,Astc_5x4_unorm,Astc_5x4_unorm_srgb,Astc_5x5_unorm,Astc_5x5_unorm_srgb,Astc_6x5_unorm,Astc_6x5_unorm_srgb,Astc_6x6_unorm,Astc_6x6_unorm_srgb,Astc_8x5_unorm,Astc_8x5_unorm_srgb,Astc_8x6_unorm,Astc_8x6_unorm_srgb,Astc_8x8_unorm,Astc_8x8_unorm_srgb,Astc_10x5_unorm,Astc_10x5_unorm_srgb,Astc_10x6_unorm,Astc_10x6_unorm_srgb,Astc_10x8_unorm,Astc_10x8_unorm_srgb,Astc_10x10_unorm,Astc_10x10_unorm_srgb,Astc_12x10_unorm,Astc_12x10_unorm_srgb,Astc_12x12_unorm,Astc_12x12_unorm_srgb,};
enum class GPUFeatureName {Atomic_vec2u_min_max,Core_features_and_limits,Depth_clip_control,Depth32float_stencil8,Texture_compression_bc,Texture_compression_bc_sliced_3d,Texture_compression_etc2,Texture_compression_astc,Texture_compression_astc_sliced_3d,Timestamp_query,Indirect_first_instance,Shader_f16,Rg11b10ufloat_renderable,Bgra8unorm_storage,Float32_filterable,Float32_blendable,Clip_distances,Dual_source_blending,Subgroups,Texture_formats_tier1,Texture_formats_tier2,Primitive_index,Texture_component_swizzle,Subgroup_size_control,Texture_compression_unaligned,};
enum class GPUTextureDimension {Value_1d,Value_2d,Value_3d,};
enum class GPUTextureViewDimension {Value_1d,Value_2d,Value_2d_array,Cube,Cube_array,Value_3d,};
enum class GPUAddressMode {Clamp_to_edge,Repeat,Mirror_repeat,};
enum class GPUFilterMode {Nearest,Linear,};
enum class GPUMipmapFilterMode {Nearest,Linear,};
enum class GPUCompareFunction {Never,Less,Equal,Less_equal,Greater,Not_equal,Greater_equal,Always,};
enum class GPUBufferBindingType {Uniform,Storage,Read_only_storage,};
enum class GPUSamplerBindingType {Filtering,Non_filtering,Comparison,};
enum class GPUTextureSampleType {Float,Unfilterable_float,Depth,Sint,Uint,};
enum class GPUStorageTextureAccess {Write_only,Read_only,Read_write,};
enum class GPUAutoLayoutMode {Auto,};
enum class GPUVertexStepMode {Vertex,Instance,};
enum class GPUVertexFormat {Uint8,Uint8x2,Uint8x4,Sint8,Sint8x2,Sint8x4,Unorm8,Unorm8x2,Unorm8x4,Snorm8,Snorm8x2,Snorm8x4,Uint16,Uint16x2,Uint16x4,Sint16,Sint16x2,Sint16x4,Unorm16,Unorm16x2,Unorm16x4,Snorm16,Snorm16x2,Snorm16x4,Float16,Float16x2,Float16x4,Float32,Float32x2,Float32x3,Float32x4,Uint32,Uint32x2,Uint32x3,Uint32x4,Sint32,Sint32x2,Sint32x3,Sint32x4,Unorm10_10_10_2,Unorm8x4_bgra,Snorm10_10_10_2,};
enum class GPUPrimitiveTopology {Point_list,Line_list,Line_strip,Triangle_list,Triangle_strip,};
enum class GPUIndexFormat {Uint16,Uint32,};
enum class GPUFrontFace {Ccw,Cw,};
enum class GPUCullMode {None,Front,Back,};
enum class GPUStencilOperation {Keep,Zero,Replace,Invert,Increment_clamp,Decrement_clamp,Increment_wrap,Decrement_wrap,};
enum class GPUBlendOperation {Add,Subtract,Reverse_subtract,Min,Max,};
enum class GPUBlendFactor {Zero,One,Src,One_minus_src,Src_alpha,One_minus_src_alpha,Dst,One_minus_dst,Dst_alpha,One_minus_dst_alpha,Src_alpha_saturated,Constant,One_minus_constant,Src1,One_minus_src1,Src1_alpha,One_minus_src1_alpha,};
enum class GPUErrorFilter {Validation,Out_of_memory,Internal,};
enum class GPUCompilationMessageType {Error,Warning,Info,};
enum class PredefinedColorSpace {Srgb,Srgb_linear,Display_p3,Display_p3_linear,};
enum class GPUCanvasToneMappingMode {Standard,Extended,};
enum class GPUCanvasAlphaMode {Opaque,Premultiplied,};
enum class GPUTextureAspect {All,Stencil_only,Depth_only,};
enum class GPUBufferMapState {Unmapped,Pending,Mapped,};
enum class GPULoadOp {Load,Clear,};
enum class GPUStoreOp {Store,Discard,};
enum class GPUDeviceLostReason {Unknown,Destroyed,};
}
export namespace wasmto {
template<> struct ValueCodec<wasmto::web::GPUPowerPreference> {
static auto encode(wasmto::web::GPUPowerPreference value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::GPUPowerPreference::Low_power:return Ok(JsValue::string("low-power"_str));
case wasmto::web::GPUPowerPreference::High_performance:return Ok(JsValue::string("high-performance"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::GPUPowerPreference,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="low-power"_str)return Ok(wasmto::web::GPUPowerPreference::Low_power);
if(text->as_str()=="high-performance"_str)return Ok(wasmto::web::GPUPowerPreference::High_performance);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
template<> struct ValueCodec<wasmto::web::GPUTextureFormat> {
static auto encode(wasmto::web::GPUTextureFormat value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::GPUTextureFormat::R8unorm:return Ok(JsValue::string("r8unorm"_str));
case wasmto::web::GPUTextureFormat::R8snorm:return Ok(JsValue::string("r8snorm"_str));
case wasmto::web::GPUTextureFormat::R8uint:return Ok(JsValue::string("r8uint"_str));
case wasmto::web::GPUTextureFormat::R8sint:return Ok(JsValue::string("r8sint"_str));
case wasmto::web::GPUTextureFormat::R16unorm:return Ok(JsValue::string("r16unorm"_str));
case wasmto::web::GPUTextureFormat::R16snorm:return Ok(JsValue::string("r16snorm"_str));
case wasmto::web::GPUTextureFormat::R16uint:return Ok(JsValue::string("r16uint"_str));
case wasmto::web::GPUTextureFormat::R16sint:return Ok(JsValue::string("r16sint"_str));
case wasmto::web::GPUTextureFormat::R16float:return Ok(JsValue::string("r16float"_str));
case wasmto::web::GPUTextureFormat::Rg8unorm:return Ok(JsValue::string("rg8unorm"_str));
case wasmto::web::GPUTextureFormat::Rg8snorm:return Ok(JsValue::string("rg8snorm"_str));
case wasmto::web::GPUTextureFormat::Rg8uint:return Ok(JsValue::string("rg8uint"_str));
case wasmto::web::GPUTextureFormat::Rg8sint:return Ok(JsValue::string("rg8sint"_str));
case wasmto::web::GPUTextureFormat::R32uint:return Ok(JsValue::string("r32uint"_str));
case wasmto::web::GPUTextureFormat::R32sint:return Ok(JsValue::string("r32sint"_str));
case wasmto::web::GPUTextureFormat::R32float:return Ok(JsValue::string("r32float"_str));
case wasmto::web::GPUTextureFormat::Rg16unorm:return Ok(JsValue::string("rg16unorm"_str));
case wasmto::web::GPUTextureFormat::Rg16snorm:return Ok(JsValue::string("rg16snorm"_str));
case wasmto::web::GPUTextureFormat::Rg16uint:return Ok(JsValue::string("rg16uint"_str));
case wasmto::web::GPUTextureFormat::Rg16sint:return Ok(JsValue::string("rg16sint"_str));
case wasmto::web::GPUTextureFormat::Rg16float:return Ok(JsValue::string("rg16float"_str));
case wasmto::web::GPUTextureFormat::Rgba8unorm:return Ok(JsValue::string("rgba8unorm"_str));
case wasmto::web::GPUTextureFormat::Rgba8unorm_srgb:return Ok(JsValue::string("rgba8unorm-srgb"_str));
case wasmto::web::GPUTextureFormat::Rgba8snorm:return Ok(JsValue::string("rgba8snorm"_str));
case wasmto::web::GPUTextureFormat::Rgba8uint:return Ok(JsValue::string("rgba8uint"_str));
case wasmto::web::GPUTextureFormat::Rgba8sint:return Ok(JsValue::string("rgba8sint"_str));
case wasmto::web::GPUTextureFormat::Bgra8unorm:return Ok(JsValue::string("bgra8unorm"_str));
case wasmto::web::GPUTextureFormat::Bgra8unorm_srgb:return Ok(JsValue::string("bgra8unorm-srgb"_str));
case wasmto::web::GPUTextureFormat::Rgb9e5ufloat:return Ok(JsValue::string("rgb9e5ufloat"_str));
case wasmto::web::GPUTextureFormat::Rgb10a2uint:return Ok(JsValue::string("rgb10a2uint"_str));
case wasmto::web::GPUTextureFormat::Rgb10a2unorm:return Ok(JsValue::string("rgb10a2unorm"_str));
case wasmto::web::GPUTextureFormat::Rg11b10ufloat:return Ok(JsValue::string("rg11b10ufloat"_str));
case wasmto::web::GPUTextureFormat::Rg32uint:return Ok(JsValue::string("rg32uint"_str));
case wasmto::web::GPUTextureFormat::Rg32sint:return Ok(JsValue::string("rg32sint"_str));
case wasmto::web::GPUTextureFormat::Rg32float:return Ok(JsValue::string("rg32float"_str));
case wasmto::web::GPUTextureFormat::Rgba16unorm:return Ok(JsValue::string("rgba16unorm"_str));
case wasmto::web::GPUTextureFormat::Rgba16snorm:return Ok(JsValue::string("rgba16snorm"_str));
case wasmto::web::GPUTextureFormat::Rgba16uint:return Ok(JsValue::string("rgba16uint"_str));
case wasmto::web::GPUTextureFormat::Rgba16sint:return Ok(JsValue::string("rgba16sint"_str));
case wasmto::web::GPUTextureFormat::Rgba16float:return Ok(JsValue::string("rgba16float"_str));
case wasmto::web::GPUTextureFormat::Rgba32uint:return Ok(JsValue::string("rgba32uint"_str));
case wasmto::web::GPUTextureFormat::Rgba32sint:return Ok(JsValue::string("rgba32sint"_str));
case wasmto::web::GPUTextureFormat::Rgba32float:return Ok(JsValue::string("rgba32float"_str));
case wasmto::web::GPUTextureFormat::Stencil8:return Ok(JsValue::string("stencil8"_str));
case wasmto::web::GPUTextureFormat::Depth16unorm:return Ok(JsValue::string("depth16unorm"_str));
case wasmto::web::GPUTextureFormat::Depth24plus:return Ok(JsValue::string("depth24plus"_str));
case wasmto::web::GPUTextureFormat::Depth24plus_stencil8:return Ok(JsValue::string("depth24plus-stencil8"_str));
case wasmto::web::GPUTextureFormat::Depth32float:return Ok(JsValue::string("depth32float"_str));
case wasmto::web::GPUTextureFormat::Depth32float_stencil8:return Ok(JsValue::string("depth32float-stencil8"_str));
case wasmto::web::GPUTextureFormat::Bc1_rgba_unorm:return Ok(JsValue::string("bc1-rgba-unorm"_str));
case wasmto::web::GPUTextureFormat::Bc1_rgba_unorm_srgb:return Ok(JsValue::string("bc1-rgba-unorm-srgb"_str));
case wasmto::web::GPUTextureFormat::Bc2_rgba_unorm:return Ok(JsValue::string("bc2-rgba-unorm"_str));
case wasmto::web::GPUTextureFormat::Bc2_rgba_unorm_srgb:return Ok(JsValue::string("bc2-rgba-unorm-srgb"_str));
case wasmto::web::GPUTextureFormat::Bc3_rgba_unorm:return Ok(JsValue::string("bc3-rgba-unorm"_str));
case wasmto::web::GPUTextureFormat::Bc3_rgba_unorm_srgb:return Ok(JsValue::string("bc3-rgba-unorm-srgb"_str));
case wasmto::web::GPUTextureFormat::Bc4_r_unorm:return Ok(JsValue::string("bc4-r-unorm"_str));
case wasmto::web::GPUTextureFormat::Bc4_r_snorm:return Ok(JsValue::string("bc4-r-snorm"_str));
case wasmto::web::GPUTextureFormat::Bc5_rg_unorm:return Ok(JsValue::string("bc5-rg-unorm"_str));
case wasmto::web::GPUTextureFormat::Bc5_rg_snorm:return Ok(JsValue::string("bc5-rg-snorm"_str));
case wasmto::web::GPUTextureFormat::Bc6h_rgb_ufloat:return Ok(JsValue::string("bc6h-rgb-ufloat"_str));
case wasmto::web::GPUTextureFormat::Bc6h_rgb_float:return Ok(JsValue::string("bc6h-rgb-float"_str));
case wasmto::web::GPUTextureFormat::Bc7_rgba_unorm:return Ok(JsValue::string("bc7-rgba-unorm"_str));
case wasmto::web::GPUTextureFormat::Bc7_rgba_unorm_srgb:return Ok(JsValue::string("bc7-rgba-unorm-srgb"_str));
case wasmto::web::GPUTextureFormat::Etc2_rgb8unorm:return Ok(JsValue::string("etc2-rgb8unorm"_str));
case wasmto::web::GPUTextureFormat::Etc2_rgb8unorm_srgb:return Ok(JsValue::string("etc2-rgb8unorm-srgb"_str));
case wasmto::web::GPUTextureFormat::Etc2_rgb8a1unorm:return Ok(JsValue::string("etc2-rgb8a1unorm"_str));
case wasmto::web::GPUTextureFormat::Etc2_rgb8a1unorm_srgb:return Ok(JsValue::string("etc2-rgb8a1unorm-srgb"_str));
case wasmto::web::GPUTextureFormat::Etc2_rgba8unorm:return Ok(JsValue::string("etc2-rgba8unorm"_str));
case wasmto::web::GPUTextureFormat::Etc2_rgba8unorm_srgb:return Ok(JsValue::string("etc2-rgba8unorm-srgb"_str));
case wasmto::web::GPUTextureFormat::Eac_r11unorm:return Ok(JsValue::string("eac-r11unorm"_str));
case wasmto::web::GPUTextureFormat::Eac_r11snorm:return Ok(JsValue::string("eac-r11snorm"_str));
case wasmto::web::GPUTextureFormat::Eac_rg11unorm:return Ok(JsValue::string("eac-rg11unorm"_str));
case wasmto::web::GPUTextureFormat::Eac_rg11snorm:return Ok(JsValue::string("eac-rg11snorm"_str));
case wasmto::web::GPUTextureFormat::Astc_4x4_unorm:return Ok(JsValue::string("astc-4x4-unorm"_str));
case wasmto::web::GPUTextureFormat::Astc_4x4_unorm_srgb:return Ok(JsValue::string("astc-4x4-unorm-srgb"_str));
case wasmto::web::GPUTextureFormat::Astc_5x4_unorm:return Ok(JsValue::string("astc-5x4-unorm"_str));
case wasmto::web::GPUTextureFormat::Astc_5x4_unorm_srgb:return Ok(JsValue::string("astc-5x4-unorm-srgb"_str));
case wasmto::web::GPUTextureFormat::Astc_5x5_unorm:return Ok(JsValue::string("astc-5x5-unorm"_str));
case wasmto::web::GPUTextureFormat::Astc_5x5_unorm_srgb:return Ok(JsValue::string("astc-5x5-unorm-srgb"_str));
case wasmto::web::GPUTextureFormat::Astc_6x5_unorm:return Ok(JsValue::string("astc-6x5-unorm"_str));
case wasmto::web::GPUTextureFormat::Astc_6x5_unorm_srgb:return Ok(JsValue::string("astc-6x5-unorm-srgb"_str));
case wasmto::web::GPUTextureFormat::Astc_6x6_unorm:return Ok(JsValue::string("astc-6x6-unorm"_str));
case wasmto::web::GPUTextureFormat::Astc_6x6_unorm_srgb:return Ok(JsValue::string("astc-6x6-unorm-srgb"_str));
case wasmto::web::GPUTextureFormat::Astc_8x5_unorm:return Ok(JsValue::string("astc-8x5-unorm"_str));
case wasmto::web::GPUTextureFormat::Astc_8x5_unorm_srgb:return Ok(JsValue::string("astc-8x5-unorm-srgb"_str));
case wasmto::web::GPUTextureFormat::Astc_8x6_unorm:return Ok(JsValue::string("astc-8x6-unorm"_str));
case wasmto::web::GPUTextureFormat::Astc_8x6_unorm_srgb:return Ok(JsValue::string("astc-8x6-unorm-srgb"_str));
case wasmto::web::GPUTextureFormat::Astc_8x8_unorm:return Ok(JsValue::string("astc-8x8-unorm"_str));
case wasmto::web::GPUTextureFormat::Astc_8x8_unorm_srgb:return Ok(JsValue::string("astc-8x8-unorm-srgb"_str));
case wasmto::web::GPUTextureFormat::Astc_10x5_unorm:return Ok(JsValue::string("astc-10x5-unorm"_str));
case wasmto::web::GPUTextureFormat::Astc_10x5_unorm_srgb:return Ok(JsValue::string("astc-10x5-unorm-srgb"_str));
case wasmto::web::GPUTextureFormat::Astc_10x6_unorm:return Ok(JsValue::string("astc-10x6-unorm"_str));
case wasmto::web::GPUTextureFormat::Astc_10x6_unorm_srgb:return Ok(JsValue::string("astc-10x6-unorm-srgb"_str));
case wasmto::web::GPUTextureFormat::Astc_10x8_unorm:return Ok(JsValue::string("astc-10x8-unorm"_str));
case wasmto::web::GPUTextureFormat::Astc_10x8_unorm_srgb:return Ok(JsValue::string("astc-10x8-unorm-srgb"_str));
case wasmto::web::GPUTextureFormat::Astc_10x10_unorm:return Ok(JsValue::string("astc-10x10-unorm"_str));
case wasmto::web::GPUTextureFormat::Astc_10x10_unorm_srgb:return Ok(JsValue::string("astc-10x10-unorm-srgb"_str));
case wasmto::web::GPUTextureFormat::Astc_12x10_unorm:return Ok(JsValue::string("astc-12x10-unorm"_str));
case wasmto::web::GPUTextureFormat::Astc_12x10_unorm_srgb:return Ok(JsValue::string("astc-12x10-unorm-srgb"_str));
case wasmto::web::GPUTextureFormat::Astc_12x12_unorm:return Ok(JsValue::string("astc-12x12-unorm"_str));
case wasmto::web::GPUTextureFormat::Astc_12x12_unorm_srgb:return Ok(JsValue::string("astc-12x12-unorm-srgb"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::GPUTextureFormat,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="r8unorm"_str)return Ok(wasmto::web::GPUTextureFormat::R8unorm);
if(text->as_str()=="r8snorm"_str)return Ok(wasmto::web::GPUTextureFormat::R8snorm);
if(text->as_str()=="r8uint"_str)return Ok(wasmto::web::GPUTextureFormat::R8uint);
if(text->as_str()=="r8sint"_str)return Ok(wasmto::web::GPUTextureFormat::R8sint);
if(text->as_str()=="r16unorm"_str)return Ok(wasmto::web::GPUTextureFormat::R16unorm);
if(text->as_str()=="r16snorm"_str)return Ok(wasmto::web::GPUTextureFormat::R16snorm);
if(text->as_str()=="r16uint"_str)return Ok(wasmto::web::GPUTextureFormat::R16uint);
if(text->as_str()=="r16sint"_str)return Ok(wasmto::web::GPUTextureFormat::R16sint);
if(text->as_str()=="r16float"_str)return Ok(wasmto::web::GPUTextureFormat::R16float);
if(text->as_str()=="rg8unorm"_str)return Ok(wasmto::web::GPUTextureFormat::Rg8unorm);
if(text->as_str()=="rg8snorm"_str)return Ok(wasmto::web::GPUTextureFormat::Rg8snorm);
if(text->as_str()=="rg8uint"_str)return Ok(wasmto::web::GPUTextureFormat::Rg8uint);
if(text->as_str()=="rg8sint"_str)return Ok(wasmto::web::GPUTextureFormat::Rg8sint);
if(text->as_str()=="r32uint"_str)return Ok(wasmto::web::GPUTextureFormat::R32uint);
if(text->as_str()=="r32sint"_str)return Ok(wasmto::web::GPUTextureFormat::R32sint);
if(text->as_str()=="r32float"_str)return Ok(wasmto::web::GPUTextureFormat::R32float);
if(text->as_str()=="rg16unorm"_str)return Ok(wasmto::web::GPUTextureFormat::Rg16unorm);
if(text->as_str()=="rg16snorm"_str)return Ok(wasmto::web::GPUTextureFormat::Rg16snorm);
if(text->as_str()=="rg16uint"_str)return Ok(wasmto::web::GPUTextureFormat::Rg16uint);
if(text->as_str()=="rg16sint"_str)return Ok(wasmto::web::GPUTextureFormat::Rg16sint);
if(text->as_str()=="rg16float"_str)return Ok(wasmto::web::GPUTextureFormat::Rg16float);
if(text->as_str()=="rgba8unorm"_str)return Ok(wasmto::web::GPUTextureFormat::Rgba8unorm);
if(text->as_str()=="rgba8unorm-srgb"_str)return Ok(wasmto::web::GPUTextureFormat::Rgba8unorm_srgb);
if(text->as_str()=="rgba8snorm"_str)return Ok(wasmto::web::GPUTextureFormat::Rgba8snorm);
if(text->as_str()=="rgba8uint"_str)return Ok(wasmto::web::GPUTextureFormat::Rgba8uint);
if(text->as_str()=="rgba8sint"_str)return Ok(wasmto::web::GPUTextureFormat::Rgba8sint);
if(text->as_str()=="bgra8unorm"_str)return Ok(wasmto::web::GPUTextureFormat::Bgra8unorm);
if(text->as_str()=="bgra8unorm-srgb"_str)return Ok(wasmto::web::GPUTextureFormat::Bgra8unorm_srgb);
if(text->as_str()=="rgb9e5ufloat"_str)return Ok(wasmto::web::GPUTextureFormat::Rgb9e5ufloat);
if(text->as_str()=="rgb10a2uint"_str)return Ok(wasmto::web::GPUTextureFormat::Rgb10a2uint);
if(text->as_str()=="rgb10a2unorm"_str)return Ok(wasmto::web::GPUTextureFormat::Rgb10a2unorm);
if(text->as_str()=="rg11b10ufloat"_str)return Ok(wasmto::web::GPUTextureFormat::Rg11b10ufloat);
if(text->as_str()=="rg32uint"_str)return Ok(wasmto::web::GPUTextureFormat::Rg32uint);
if(text->as_str()=="rg32sint"_str)return Ok(wasmto::web::GPUTextureFormat::Rg32sint);
if(text->as_str()=="rg32float"_str)return Ok(wasmto::web::GPUTextureFormat::Rg32float);
if(text->as_str()=="rgba16unorm"_str)return Ok(wasmto::web::GPUTextureFormat::Rgba16unorm);
if(text->as_str()=="rgba16snorm"_str)return Ok(wasmto::web::GPUTextureFormat::Rgba16snorm);
if(text->as_str()=="rgba16uint"_str)return Ok(wasmto::web::GPUTextureFormat::Rgba16uint);
if(text->as_str()=="rgba16sint"_str)return Ok(wasmto::web::GPUTextureFormat::Rgba16sint);
if(text->as_str()=="rgba16float"_str)return Ok(wasmto::web::GPUTextureFormat::Rgba16float);
if(text->as_str()=="rgba32uint"_str)return Ok(wasmto::web::GPUTextureFormat::Rgba32uint);
if(text->as_str()=="rgba32sint"_str)return Ok(wasmto::web::GPUTextureFormat::Rgba32sint);
if(text->as_str()=="rgba32float"_str)return Ok(wasmto::web::GPUTextureFormat::Rgba32float);
if(text->as_str()=="stencil8"_str)return Ok(wasmto::web::GPUTextureFormat::Stencil8);
if(text->as_str()=="depth16unorm"_str)return Ok(wasmto::web::GPUTextureFormat::Depth16unorm);
if(text->as_str()=="depth24plus"_str)return Ok(wasmto::web::GPUTextureFormat::Depth24plus);
if(text->as_str()=="depth24plus-stencil8"_str)return Ok(wasmto::web::GPUTextureFormat::Depth24plus_stencil8);
if(text->as_str()=="depth32float"_str)return Ok(wasmto::web::GPUTextureFormat::Depth32float);
if(text->as_str()=="depth32float-stencil8"_str)return Ok(wasmto::web::GPUTextureFormat::Depth32float_stencil8);
if(text->as_str()=="bc1-rgba-unorm"_str)return Ok(wasmto::web::GPUTextureFormat::Bc1_rgba_unorm);
if(text->as_str()=="bc1-rgba-unorm-srgb"_str)return Ok(wasmto::web::GPUTextureFormat::Bc1_rgba_unorm_srgb);
if(text->as_str()=="bc2-rgba-unorm"_str)return Ok(wasmto::web::GPUTextureFormat::Bc2_rgba_unorm);
if(text->as_str()=="bc2-rgba-unorm-srgb"_str)return Ok(wasmto::web::GPUTextureFormat::Bc2_rgba_unorm_srgb);
if(text->as_str()=="bc3-rgba-unorm"_str)return Ok(wasmto::web::GPUTextureFormat::Bc3_rgba_unorm);
if(text->as_str()=="bc3-rgba-unorm-srgb"_str)return Ok(wasmto::web::GPUTextureFormat::Bc3_rgba_unorm_srgb);
if(text->as_str()=="bc4-r-unorm"_str)return Ok(wasmto::web::GPUTextureFormat::Bc4_r_unorm);
if(text->as_str()=="bc4-r-snorm"_str)return Ok(wasmto::web::GPUTextureFormat::Bc4_r_snorm);
if(text->as_str()=="bc5-rg-unorm"_str)return Ok(wasmto::web::GPUTextureFormat::Bc5_rg_unorm);
if(text->as_str()=="bc5-rg-snorm"_str)return Ok(wasmto::web::GPUTextureFormat::Bc5_rg_snorm);
if(text->as_str()=="bc6h-rgb-ufloat"_str)return Ok(wasmto::web::GPUTextureFormat::Bc6h_rgb_ufloat);
if(text->as_str()=="bc6h-rgb-float"_str)return Ok(wasmto::web::GPUTextureFormat::Bc6h_rgb_float);
if(text->as_str()=="bc7-rgba-unorm"_str)return Ok(wasmto::web::GPUTextureFormat::Bc7_rgba_unorm);
if(text->as_str()=="bc7-rgba-unorm-srgb"_str)return Ok(wasmto::web::GPUTextureFormat::Bc7_rgba_unorm_srgb);
if(text->as_str()=="etc2-rgb8unorm"_str)return Ok(wasmto::web::GPUTextureFormat::Etc2_rgb8unorm);
if(text->as_str()=="etc2-rgb8unorm-srgb"_str)return Ok(wasmto::web::GPUTextureFormat::Etc2_rgb8unorm_srgb);
if(text->as_str()=="etc2-rgb8a1unorm"_str)return Ok(wasmto::web::GPUTextureFormat::Etc2_rgb8a1unorm);
if(text->as_str()=="etc2-rgb8a1unorm-srgb"_str)return Ok(wasmto::web::GPUTextureFormat::Etc2_rgb8a1unorm_srgb);
if(text->as_str()=="etc2-rgba8unorm"_str)return Ok(wasmto::web::GPUTextureFormat::Etc2_rgba8unorm);
if(text->as_str()=="etc2-rgba8unorm-srgb"_str)return Ok(wasmto::web::GPUTextureFormat::Etc2_rgba8unorm_srgb);
if(text->as_str()=="eac-r11unorm"_str)return Ok(wasmto::web::GPUTextureFormat::Eac_r11unorm);
if(text->as_str()=="eac-r11snorm"_str)return Ok(wasmto::web::GPUTextureFormat::Eac_r11snorm);
if(text->as_str()=="eac-rg11unorm"_str)return Ok(wasmto::web::GPUTextureFormat::Eac_rg11unorm);
if(text->as_str()=="eac-rg11snorm"_str)return Ok(wasmto::web::GPUTextureFormat::Eac_rg11snorm);
if(text->as_str()=="astc-4x4-unorm"_str)return Ok(wasmto::web::GPUTextureFormat::Astc_4x4_unorm);
if(text->as_str()=="astc-4x4-unorm-srgb"_str)return Ok(wasmto::web::GPUTextureFormat::Astc_4x4_unorm_srgb);
if(text->as_str()=="astc-5x4-unorm"_str)return Ok(wasmto::web::GPUTextureFormat::Astc_5x4_unorm);
if(text->as_str()=="astc-5x4-unorm-srgb"_str)return Ok(wasmto::web::GPUTextureFormat::Astc_5x4_unorm_srgb);
if(text->as_str()=="astc-5x5-unorm"_str)return Ok(wasmto::web::GPUTextureFormat::Astc_5x5_unorm);
if(text->as_str()=="astc-5x5-unorm-srgb"_str)return Ok(wasmto::web::GPUTextureFormat::Astc_5x5_unorm_srgb);
if(text->as_str()=="astc-6x5-unorm"_str)return Ok(wasmto::web::GPUTextureFormat::Astc_6x5_unorm);
if(text->as_str()=="astc-6x5-unorm-srgb"_str)return Ok(wasmto::web::GPUTextureFormat::Astc_6x5_unorm_srgb);
if(text->as_str()=="astc-6x6-unorm"_str)return Ok(wasmto::web::GPUTextureFormat::Astc_6x6_unorm);
if(text->as_str()=="astc-6x6-unorm-srgb"_str)return Ok(wasmto::web::GPUTextureFormat::Astc_6x6_unorm_srgb);
if(text->as_str()=="astc-8x5-unorm"_str)return Ok(wasmto::web::GPUTextureFormat::Astc_8x5_unorm);
if(text->as_str()=="astc-8x5-unorm-srgb"_str)return Ok(wasmto::web::GPUTextureFormat::Astc_8x5_unorm_srgb);
if(text->as_str()=="astc-8x6-unorm"_str)return Ok(wasmto::web::GPUTextureFormat::Astc_8x6_unorm);
if(text->as_str()=="astc-8x6-unorm-srgb"_str)return Ok(wasmto::web::GPUTextureFormat::Astc_8x6_unorm_srgb);
if(text->as_str()=="astc-8x8-unorm"_str)return Ok(wasmto::web::GPUTextureFormat::Astc_8x8_unorm);
if(text->as_str()=="astc-8x8-unorm-srgb"_str)return Ok(wasmto::web::GPUTextureFormat::Astc_8x8_unorm_srgb);
if(text->as_str()=="astc-10x5-unorm"_str)return Ok(wasmto::web::GPUTextureFormat::Astc_10x5_unorm);
if(text->as_str()=="astc-10x5-unorm-srgb"_str)return Ok(wasmto::web::GPUTextureFormat::Astc_10x5_unorm_srgb);
if(text->as_str()=="astc-10x6-unorm"_str)return Ok(wasmto::web::GPUTextureFormat::Astc_10x6_unorm);
if(text->as_str()=="astc-10x6-unorm-srgb"_str)return Ok(wasmto::web::GPUTextureFormat::Astc_10x6_unorm_srgb);
if(text->as_str()=="astc-10x8-unorm"_str)return Ok(wasmto::web::GPUTextureFormat::Astc_10x8_unorm);
if(text->as_str()=="astc-10x8-unorm-srgb"_str)return Ok(wasmto::web::GPUTextureFormat::Astc_10x8_unorm_srgb);
if(text->as_str()=="astc-10x10-unorm"_str)return Ok(wasmto::web::GPUTextureFormat::Astc_10x10_unorm);
if(text->as_str()=="astc-10x10-unorm-srgb"_str)return Ok(wasmto::web::GPUTextureFormat::Astc_10x10_unorm_srgb);
if(text->as_str()=="astc-12x10-unorm"_str)return Ok(wasmto::web::GPUTextureFormat::Astc_12x10_unorm);
if(text->as_str()=="astc-12x10-unorm-srgb"_str)return Ok(wasmto::web::GPUTextureFormat::Astc_12x10_unorm_srgb);
if(text->as_str()=="astc-12x12-unorm"_str)return Ok(wasmto::web::GPUTextureFormat::Astc_12x12_unorm);
if(text->as_str()=="astc-12x12-unorm-srgb"_str)return Ok(wasmto::web::GPUTextureFormat::Astc_12x12_unorm_srgb);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
template<> struct ValueCodec<wasmto::web::GPUFeatureName> {
static auto encode(wasmto::web::GPUFeatureName value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::GPUFeatureName::Atomic_vec2u_min_max:return Ok(JsValue::string("atomic-vec2u-min-max"_str));
case wasmto::web::GPUFeatureName::Core_features_and_limits:return Ok(JsValue::string("core-features-and-limits"_str));
case wasmto::web::GPUFeatureName::Depth_clip_control:return Ok(JsValue::string("depth-clip-control"_str));
case wasmto::web::GPUFeatureName::Depth32float_stencil8:return Ok(JsValue::string("depth32float-stencil8"_str));
case wasmto::web::GPUFeatureName::Texture_compression_bc:return Ok(JsValue::string("texture-compression-bc"_str));
case wasmto::web::GPUFeatureName::Texture_compression_bc_sliced_3d:return Ok(JsValue::string("texture-compression-bc-sliced-3d"_str));
case wasmto::web::GPUFeatureName::Texture_compression_etc2:return Ok(JsValue::string("texture-compression-etc2"_str));
case wasmto::web::GPUFeatureName::Texture_compression_astc:return Ok(JsValue::string("texture-compression-astc"_str));
case wasmto::web::GPUFeatureName::Texture_compression_astc_sliced_3d:return Ok(JsValue::string("texture-compression-astc-sliced-3d"_str));
case wasmto::web::GPUFeatureName::Timestamp_query:return Ok(JsValue::string("timestamp-query"_str));
case wasmto::web::GPUFeatureName::Indirect_first_instance:return Ok(JsValue::string("indirect-first-instance"_str));
case wasmto::web::GPUFeatureName::Shader_f16:return Ok(JsValue::string("shader-f16"_str));
case wasmto::web::GPUFeatureName::Rg11b10ufloat_renderable:return Ok(JsValue::string("rg11b10ufloat-renderable"_str));
case wasmto::web::GPUFeatureName::Bgra8unorm_storage:return Ok(JsValue::string("bgra8unorm-storage"_str));
case wasmto::web::GPUFeatureName::Float32_filterable:return Ok(JsValue::string("float32-filterable"_str));
case wasmto::web::GPUFeatureName::Float32_blendable:return Ok(JsValue::string("float32-blendable"_str));
case wasmto::web::GPUFeatureName::Clip_distances:return Ok(JsValue::string("clip-distances"_str));
case wasmto::web::GPUFeatureName::Dual_source_blending:return Ok(JsValue::string("dual-source-blending"_str));
case wasmto::web::GPUFeatureName::Subgroups:return Ok(JsValue::string("subgroups"_str));
case wasmto::web::GPUFeatureName::Texture_formats_tier1:return Ok(JsValue::string("texture-formats-tier1"_str));
case wasmto::web::GPUFeatureName::Texture_formats_tier2:return Ok(JsValue::string("texture-formats-tier2"_str));
case wasmto::web::GPUFeatureName::Primitive_index:return Ok(JsValue::string("primitive-index"_str));
case wasmto::web::GPUFeatureName::Texture_component_swizzle:return Ok(JsValue::string("texture-component-swizzle"_str));
case wasmto::web::GPUFeatureName::Subgroup_size_control:return Ok(JsValue::string("subgroup-size-control"_str));
case wasmto::web::GPUFeatureName::Texture_compression_unaligned:return Ok(JsValue::string("texture-compression-unaligned"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::GPUFeatureName,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="atomic-vec2u-min-max"_str)return Ok(wasmto::web::GPUFeatureName::Atomic_vec2u_min_max);
if(text->as_str()=="core-features-and-limits"_str)return Ok(wasmto::web::GPUFeatureName::Core_features_and_limits);
if(text->as_str()=="depth-clip-control"_str)return Ok(wasmto::web::GPUFeatureName::Depth_clip_control);
if(text->as_str()=="depth32float-stencil8"_str)return Ok(wasmto::web::GPUFeatureName::Depth32float_stencil8);
if(text->as_str()=="texture-compression-bc"_str)return Ok(wasmto::web::GPUFeatureName::Texture_compression_bc);
if(text->as_str()=="texture-compression-bc-sliced-3d"_str)return Ok(wasmto::web::GPUFeatureName::Texture_compression_bc_sliced_3d);
if(text->as_str()=="texture-compression-etc2"_str)return Ok(wasmto::web::GPUFeatureName::Texture_compression_etc2);
if(text->as_str()=="texture-compression-astc"_str)return Ok(wasmto::web::GPUFeatureName::Texture_compression_astc);
if(text->as_str()=="texture-compression-astc-sliced-3d"_str)return Ok(wasmto::web::GPUFeatureName::Texture_compression_astc_sliced_3d);
if(text->as_str()=="timestamp-query"_str)return Ok(wasmto::web::GPUFeatureName::Timestamp_query);
if(text->as_str()=="indirect-first-instance"_str)return Ok(wasmto::web::GPUFeatureName::Indirect_first_instance);
if(text->as_str()=="shader-f16"_str)return Ok(wasmto::web::GPUFeatureName::Shader_f16);
if(text->as_str()=="rg11b10ufloat-renderable"_str)return Ok(wasmto::web::GPUFeatureName::Rg11b10ufloat_renderable);
if(text->as_str()=="bgra8unorm-storage"_str)return Ok(wasmto::web::GPUFeatureName::Bgra8unorm_storage);
if(text->as_str()=="float32-filterable"_str)return Ok(wasmto::web::GPUFeatureName::Float32_filterable);
if(text->as_str()=="float32-blendable"_str)return Ok(wasmto::web::GPUFeatureName::Float32_blendable);
if(text->as_str()=="clip-distances"_str)return Ok(wasmto::web::GPUFeatureName::Clip_distances);
if(text->as_str()=="dual-source-blending"_str)return Ok(wasmto::web::GPUFeatureName::Dual_source_blending);
if(text->as_str()=="subgroups"_str)return Ok(wasmto::web::GPUFeatureName::Subgroups);
if(text->as_str()=="texture-formats-tier1"_str)return Ok(wasmto::web::GPUFeatureName::Texture_formats_tier1);
if(text->as_str()=="texture-formats-tier2"_str)return Ok(wasmto::web::GPUFeatureName::Texture_formats_tier2);
if(text->as_str()=="primitive-index"_str)return Ok(wasmto::web::GPUFeatureName::Primitive_index);
if(text->as_str()=="texture-component-swizzle"_str)return Ok(wasmto::web::GPUFeatureName::Texture_component_swizzle);
if(text->as_str()=="subgroup-size-control"_str)return Ok(wasmto::web::GPUFeatureName::Subgroup_size_control);
if(text->as_str()=="texture-compression-unaligned"_str)return Ok(wasmto::web::GPUFeatureName::Texture_compression_unaligned);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
template<> struct ValueCodec<wasmto::web::GPUTextureDimension> {
static auto encode(wasmto::web::GPUTextureDimension value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::GPUTextureDimension::Value_1d:return Ok(JsValue::string("1d"_str));
case wasmto::web::GPUTextureDimension::Value_2d:return Ok(JsValue::string("2d"_str));
case wasmto::web::GPUTextureDimension::Value_3d:return Ok(JsValue::string("3d"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::GPUTextureDimension,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="1d"_str)return Ok(wasmto::web::GPUTextureDimension::Value_1d);
if(text->as_str()=="2d"_str)return Ok(wasmto::web::GPUTextureDimension::Value_2d);
if(text->as_str()=="3d"_str)return Ok(wasmto::web::GPUTextureDimension::Value_3d);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
template<> struct ValueCodec<wasmto::web::GPUTextureViewDimension> {
static auto encode(wasmto::web::GPUTextureViewDimension value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::GPUTextureViewDimension::Value_1d:return Ok(JsValue::string("1d"_str));
case wasmto::web::GPUTextureViewDimension::Value_2d:return Ok(JsValue::string("2d"_str));
case wasmto::web::GPUTextureViewDimension::Value_2d_array:return Ok(JsValue::string("2d-array"_str));
case wasmto::web::GPUTextureViewDimension::Cube:return Ok(JsValue::string("cube"_str));
case wasmto::web::GPUTextureViewDimension::Cube_array:return Ok(JsValue::string("cube-array"_str));
case wasmto::web::GPUTextureViewDimension::Value_3d:return Ok(JsValue::string("3d"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::GPUTextureViewDimension,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="1d"_str)return Ok(wasmto::web::GPUTextureViewDimension::Value_1d);
if(text->as_str()=="2d"_str)return Ok(wasmto::web::GPUTextureViewDimension::Value_2d);
if(text->as_str()=="2d-array"_str)return Ok(wasmto::web::GPUTextureViewDimension::Value_2d_array);
if(text->as_str()=="cube"_str)return Ok(wasmto::web::GPUTextureViewDimension::Cube);
if(text->as_str()=="cube-array"_str)return Ok(wasmto::web::GPUTextureViewDimension::Cube_array);
if(text->as_str()=="3d"_str)return Ok(wasmto::web::GPUTextureViewDimension::Value_3d);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
template<> struct ValueCodec<wasmto::web::GPUAddressMode> {
static auto encode(wasmto::web::GPUAddressMode value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::GPUAddressMode::Clamp_to_edge:return Ok(JsValue::string("clamp-to-edge"_str));
case wasmto::web::GPUAddressMode::Repeat:return Ok(JsValue::string("repeat"_str));
case wasmto::web::GPUAddressMode::Mirror_repeat:return Ok(JsValue::string("mirror-repeat"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::GPUAddressMode,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="clamp-to-edge"_str)return Ok(wasmto::web::GPUAddressMode::Clamp_to_edge);
if(text->as_str()=="repeat"_str)return Ok(wasmto::web::GPUAddressMode::Repeat);
if(text->as_str()=="mirror-repeat"_str)return Ok(wasmto::web::GPUAddressMode::Mirror_repeat);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
template<> struct ValueCodec<wasmto::web::GPUFilterMode> {
static auto encode(wasmto::web::GPUFilterMode value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::GPUFilterMode::Nearest:return Ok(JsValue::string("nearest"_str));
case wasmto::web::GPUFilterMode::Linear:return Ok(JsValue::string("linear"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::GPUFilterMode,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="nearest"_str)return Ok(wasmto::web::GPUFilterMode::Nearest);
if(text->as_str()=="linear"_str)return Ok(wasmto::web::GPUFilterMode::Linear);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
template<> struct ValueCodec<wasmto::web::GPUMipmapFilterMode> {
static auto encode(wasmto::web::GPUMipmapFilterMode value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::GPUMipmapFilterMode::Nearest:return Ok(JsValue::string("nearest"_str));
case wasmto::web::GPUMipmapFilterMode::Linear:return Ok(JsValue::string("linear"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::GPUMipmapFilterMode,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="nearest"_str)return Ok(wasmto::web::GPUMipmapFilterMode::Nearest);
if(text->as_str()=="linear"_str)return Ok(wasmto::web::GPUMipmapFilterMode::Linear);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
template<> struct ValueCodec<wasmto::web::GPUCompareFunction> {
static auto encode(wasmto::web::GPUCompareFunction value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::GPUCompareFunction::Never:return Ok(JsValue::string("never"_str));
case wasmto::web::GPUCompareFunction::Less:return Ok(JsValue::string("less"_str));
case wasmto::web::GPUCompareFunction::Equal:return Ok(JsValue::string("equal"_str));
case wasmto::web::GPUCompareFunction::Less_equal:return Ok(JsValue::string("less-equal"_str));
case wasmto::web::GPUCompareFunction::Greater:return Ok(JsValue::string("greater"_str));
case wasmto::web::GPUCompareFunction::Not_equal:return Ok(JsValue::string("not-equal"_str));
case wasmto::web::GPUCompareFunction::Greater_equal:return Ok(JsValue::string("greater-equal"_str));
case wasmto::web::GPUCompareFunction::Always:return Ok(JsValue::string("always"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::GPUCompareFunction,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="never"_str)return Ok(wasmto::web::GPUCompareFunction::Never);
if(text->as_str()=="less"_str)return Ok(wasmto::web::GPUCompareFunction::Less);
if(text->as_str()=="equal"_str)return Ok(wasmto::web::GPUCompareFunction::Equal);
if(text->as_str()=="less-equal"_str)return Ok(wasmto::web::GPUCompareFunction::Less_equal);
if(text->as_str()=="greater"_str)return Ok(wasmto::web::GPUCompareFunction::Greater);
if(text->as_str()=="not-equal"_str)return Ok(wasmto::web::GPUCompareFunction::Not_equal);
if(text->as_str()=="greater-equal"_str)return Ok(wasmto::web::GPUCompareFunction::Greater_equal);
if(text->as_str()=="always"_str)return Ok(wasmto::web::GPUCompareFunction::Always);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
template<> struct ValueCodec<wasmto::web::GPUBufferBindingType> {
static auto encode(wasmto::web::GPUBufferBindingType value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::GPUBufferBindingType::Uniform:return Ok(JsValue::string("uniform"_str));
case wasmto::web::GPUBufferBindingType::Storage:return Ok(JsValue::string("storage"_str));
case wasmto::web::GPUBufferBindingType::Read_only_storage:return Ok(JsValue::string("read-only-storage"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::GPUBufferBindingType,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="uniform"_str)return Ok(wasmto::web::GPUBufferBindingType::Uniform);
if(text->as_str()=="storage"_str)return Ok(wasmto::web::GPUBufferBindingType::Storage);
if(text->as_str()=="read-only-storage"_str)return Ok(wasmto::web::GPUBufferBindingType::Read_only_storage);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
template<> struct ValueCodec<wasmto::web::GPUSamplerBindingType> {
static auto encode(wasmto::web::GPUSamplerBindingType value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::GPUSamplerBindingType::Filtering:return Ok(JsValue::string("filtering"_str));
case wasmto::web::GPUSamplerBindingType::Non_filtering:return Ok(JsValue::string("non-filtering"_str));
case wasmto::web::GPUSamplerBindingType::Comparison:return Ok(JsValue::string("comparison"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::GPUSamplerBindingType,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="filtering"_str)return Ok(wasmto::web::GPUSamplerBindingType::Filtering);
if(text->as_str()=="non-filtering"_str)return Ok(wasmto::web::GPUSamplerBindingType::Non_filtering);
if(text->as_str()=="comparison"_str)return Ok(wasmto::web::GPUSamplerBindingType::Comparison);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
template<> struct ValueCodec<wasmto::web::GPUTextureSampleType> {
static auto encode(wasmto::web::GPUTextureSampleType value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::GPUTextureSampleType::Float:return Ok(JsValue::string("float"_str));
case wasmto::web::GPUTextureSampleType::Unfilterable_float:return Ok(JsValue::string("unfilterable-float"_str));
case wasmto::web::GPUTextureSampleType::Depth:return Ok(JsValue::string("depth"_str));
case wasmto::web::GPUTextureSampleType::Sint:return Ok(JsValue::string("sint"_str));
case wasmto::web::GPUTextureSampleType::Uint:return Ok(JsValue::string("uint"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::GPUTextureSampleType,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="float"_str)return Ok(wasmto::web::GPUTextureSampleType::Float);
if(text->as_str()=="unfilterable-float"_str)return Ok(wasmto::web::GPUTextureSampleType::Unfilterable_float);
if(text->as_str()=="depth"_str)return Ok(wasmto::web::GPUTextureSampleType::Depth);
if(text->as_str()=="sint"_str)return Ok(wasmto::web::GPUTextureSampleType::Sint);
if(text->as_str()=="uint"_str)return Ok(wasmto::web::GPUTextureSampleType::Uint);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
template<> struct ValueCodec<wasmto::web::GPUStorageTextureAccess> {
static auto encode(wasmto::web::GPUStorageTextureAccess value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::GPUStorageTextureAccess::Write_only:return Ok(JsValue::string("write-only"_str));
case wasmto::web::GPUStorageTextureAccess::Read_only:return Ok(JsValue::string("read-only"_str));
case wasmto::web::GPUStorageTextureAccess::Read_write:return Ok(JsValue::string("read-write"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::GPUStorageTextureAccess,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="write-only"_str)return Ok(wasmto::web::GPUStorageTextureAccess::Write_only);
if(text->as_str()=="read-only"_str)return Ok(wasmto::web::GPUStorageTextureAccess::Read_only);
if(text->as_str()=="read-write"_str)return Ok(wasmto::web::GPUStorageTextureAccess::Read_write);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
template<> struct ValueCodec<wasmto::web::GPUAutoLayoutMode> {
static auto encode(wasmto::web::GPUAutoLayoutMode value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::GPUAutoLayoutMode::Auto:return Ok(JsValue::string("auto"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::GPUAutoLayoutMode,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="auto"_str)return Ok(wasmto::web::GPUAutoLayoutMode::Auto);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
template<> struct ValueCodec<wasmto::web::GPUVertexStepMode> {
static auto encode(wasmto::web::GPUVertexStepMode value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::GPUVertexStepMode::Vertex:return Ok(JsValue::string("vertex"_str));
case wasmto::web::GPUVertexStepMode::Instance:return Ok(JsValue::string("instance"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::GPUVertexStepMode,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="vertex"_str)return Ok(wasmto::web::GPUVertexStepMode::Vertex);
if(text->as_str()=="instance"_str)return Ok(wasmto::web::GPUVertexStepMode::Instance);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
template<> struct ValueCodec<wasmto::web::GPUVertexFormat> {
static auto encode(wasmto::web::GPUVertexFormat value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::GPUVertexFormat::Uint8:return Ok(JsValue::string("uint8"_str));
case wasmto::web::GPUVertexFormat::Uint8x2:return Ok(JsValue::string("uint8x2"_str));
case wasmto::web::GPUVertexFormat::Uint8x4:return Ok(JsValue::string("uint8x4"_str));
case wasmto::web::GPUVertexFormat::Sint8:return Ok(JsValue::string("sint8"_str));
case wasmto::web::GPUVertexFormat::Sint8x2:return Ok(JsValue::string("sint8x2"_str));
case wasmto::web::GPUVertexFormat::Sint8x4:return Ok(JsValue::string("sint8x4"_str));
case wasmto::web::GPUVertexFormat::Unorm8:return Ok(JsValue::string("unorm8"_str));
case wasmto::web::GPUVertexFormat::Unorm8x2:return Ok(JsValue::string("unorm8x2"_str));
case wasmto::web::GPUVertexFormat::Unorm8x4:return Ok(JsValue::string("unorm8x4"_str));
case wasmto::web::GPUVertexFormat::Snorm8:return Ok(JsValue::string("snorm8"_str));
case wasmto::web::GPUVertexFormat::Snorm8x2:return Ok(JsValue::string("snorm8x2"_str));
case wasmto::web::GPUVertexFormat::Snorm8x4:return Ok(JsValue::string("snorm8x4"_str));
case wasmto::web::GPUVertexFormat::Uint16:return Ok(JsValue::string("uint16"_str));
case wasmto::web::GPUVertexFormat::Uint16x2:return Ok(JsValue::string("uint16x2"_str));
case wasmto::web::GPUVertexFormat::Uint16x4:return Ok(JsValue::string("uint16x4"_str));
case wasmto::web::GPUVertexFormat::Sint16:return Ok(JsValue::string("sint16"_str));
case wasmto::web::GPUVertexFormat::Sint16x2:return Ok(JsValue::string("sint16x2"_str));
case wasmto::web::GPUVertexFormat::Sint16x4:return Ok(JsValue::string("sint16x4"_str));
case wasmto::web::GPUVertexFormat::Unorm16:return Ok(JsValue::string("unorm16"_str));
case wasmto::web::GPUVertexFormat::Unorm16x2:return Ok(JsValue::string("unorm16x2"_str));
case wasmto::web::GPUVertexFormat::Unorm16x4:return Ok(JsValue::string("unorm16x4"_str));
case wasmto::web::GPUVertexFormat::Snorm16:return Ok(JsValue::string("snorm16"_str));
case wasmto::web::GPUVertexFormat::Snorm16x2:return Ok(JsValue::string("snorm16x2"_str));
case wasmto::web::GPUVertexFormat::Snorm16x4:return Ok(JsValue::string("snorm16x4"_str));
case wasmto::web::GPUVertexFormat::Float16:return Ok(JsValue::string("float16"_str));
case wasmto::web::GPUVertexFormat::Float16x2:return Ok(JsValue::string("float16x2"_str));
case wasmto::web::GPUVertexFormat::Float16x4:return Ok(JsValue::string("float16x4"_str));
case wasmto::web::GPUVertexFormat::Float32:return Ok(JsValue::string("float32"_str));
case wasmto::web::GPUVertexFormat::Float32x2:return Ok(JsValue::string("float32x2"_str));
case wasmto::web::GPUVertexFormat::Float32x3:return Ok(JsValue::string("float32x3"_str));
case wasmto::web::GPUVertexFormat::Float32x4:return Ok(JsValue::string("float32x4"_str));
case wasmto::web::GPUVertexFormat::Uint32:return Ok(JsValue::string("uint32"_str));
case wasmto::web::GPUVertexFormat::Uint32x2:return Ok(JsValue::string("uint32x2"_str));
case wasmto::web::GPUVertexFormat::Uint32x3:return Ok(JsValue::string("uint32x3"_str));
case wasmto::web::GPUVertexFormat::Uint32x4:return Ok(JsValue::string("uint32x4"_str));
case wasmto::web::GPUVertexFormat::Sint32:return Ok(JsValue::string("sint32"_str));
case wasmto::web::GPUVertexFormat::Sint32x2:return Ok(JsValue::string("sint32x2"_str));
case wasmto::web::GPUVertexFormat::Sint32x3:return Ok(JsValue::string("sint32x3"_str));
case wasmto::web::GPUVertexFormat::Sint32x4:return Ok(JsValue::string("sint32x4"_str));
case wasmto::web::GPUVertexFormat::Unorm10_10_10_2:return Ok(JsValue::string("unorm10-10-10-2"_str));
case wasmto::web::GPUVertexFormat::Unorm8x4_bgra:return Ok(JsValue::string("unorm8x4-bgra"_str));
case wasmto::web::GPUVertexFormat::Snorm10_10_10_2:return Ok(JsValue::string("snorm10-10-10-2"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::GPUVertexFormat,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="uint8"_str)return Ok(wasmto::web::GPUVertexFormat::Uint8);
if(text->as_str()=="uint8x2"_str)return Ok(wasmto::web::GPUVertexFormat::Uint8x2);
if(text->as_str()=="uint8x4"_str)return Ok(wasmto::web::GPUVertexFormat::Uint8x4);
if(text->as_str()=="sint8"_str)return Ok(wasmto::web::GPUVertexFormat::Sint8);
if(text->as_str()=="sint8x2"_str)return Ok(wasmto::web::GPUVertexFormat::Sint8x2);
if(text->as_str()=="sint8x4"_str)return Ok(wasmto::web::GPUVertexFormat::Sint8x4);
if(text->as_str()=="unorm8"_str)return Ok(wasmto::web::GPUVertexFormat::Unorm8);
if(text->as_str()=="unorm8x2"_str)return Ok(wasmto::web::GPUVertexFormat::Unorm8x2);
if(text->as_str()=="unorm8x4"_str)return Ok(wasmto::web::GPUVertexFormat::Unorm8x4);
if(text->as_str()=="snorm8"_str)return Ok(wasmto::web::GPUVertexFormat::Snorm8);
if(text->as_str()=="snorm8x2"_str)return Ok(wasmto::web::GPUVertexFormat::Snorm8x2);
if(text->as_str()=="snorm8x4"_str)return Ok(wasmto::web::GPUVertexFormat::Snorm8x4);
if(text->as_str()=="uint16"_str)return Ok(wasmto::web::GPUVertexFormat::Uint16);
if(text->as_str()=="uint16x2"_str)return Ok(wasmto::web::GPUVertexFormat::Uint16x2);
if(text->as_str()=="uint16x4"_str)return Ok(wasmto::web::GPUVertexFormat::Uint16x4);
if(text->as_str()=="sint16"_str)return Ok(wasmto::web::GPUVertexFormat::Sint16);
if(text->as_str()=="sint16x2"_str)return Ok(wasmto::web::GPUVertexFormat::Sint16x2);
if(text->as_str()=="sint16x4"_str)return Ok(wasmto::web::GPUVertexFormat::Sint16x4);
if(text->as_str()=="unorm16"_str)return Ok(wasmto::web::GPUVertexFormat::Unorm16);
if(text->as_str()=="unorm16x2"_str)return Ok(wasmto::web::GPUVertexFormat::Unorm16x2);
if(text->as_str()=="unorm16x4"_str)return Ok(wasmto::web::GPUVertexFormat::Unorm16x4);
if(text->as_str()=="snorm16"_str)return Ok(wasmto::web::GPUVertexFormat::Snorm16);
if(text->as_str()=="snorm16x2"_str)return Ok(wasmto::web::GPUVertexFormat::Snorm16x2);
if(text->as_str()=="snorm16x4"_str)return Ok(wasmto::web::GPUVertexFormat::Snorm16x4);
if(text->as_str()=="float16"_str)return Ok(wasmto::web::GPUVertexFormat::Float16);
if(text->as_str()=="float16x2"_str)return Ok(wasmto::web::GPUVertexFormat::Float16x2);
if(text->as_str()=="float16x4"_str)return Ok(wasmto::web::GPUVertexFormat::Float16x4);
if(text->as_str()=="float32"_str)return Ok(wasmto::web::GPUVertexFormat::Float32);
if(text->as_str()=="float32x2"_str)return Ok(wasmto::web::GPUVertexFormat::Float32x2);
if(text->as_str()=="float32x3"_str)return Ok(wasmto::web::GPUVertexFormat::Float32x3);
if(text->as_str()=="float32x4"_str)return Ok(wasmto::web::GPUVertexFormat::Float32x4);
if(text->as_str()=="uint32"_str)return Ok(wasmto::web::GPUVertexFormat::Uint32);
if(text->as_str()=="uint32x2"_str)return Ok(wasmto::web::GPUVertexFormat::Uint32x2);
if(text->as_str()=="uint32x3"_str)return Ok(wasmto::web::GPUVertexFormat::Uint32x3);
if(text->as_str()=="uint32x4"_str)return Ok(wasmto::web::GPUVertexFormat::Uint32x4);
if(text->as_str()=="sint32"_str)return Ok(wasmto::web::GPUVertexFormat::Sint32);
if(text->as_str()=="sint32x2"_str)return Ok(wasmto::web::GPUVertexFormat::Sint32x2);
if(text->as_str()=="sint32x3"_str)return Ok(wasmto::web::GPUVertexFormat::Sint32x3);
if(text->as_str()=="sint32x4"_str)return Ok(wasmto::web::GPUVertexFormat::Sint32x4);
if(text->as_str()=="unorm10-10-10-2"_str)return Ok(wasmto::web::GPUVertexFormat::Unorm10_10_10_2);
if(text->as_str()=="unorm8x4-bgra"_str)return Ok(wasmto::web::GPUVertexFormat::Unorm8x4_bgra);
if(text->as_str()=="snorm10-10-10-2"_str)return Ok(wasmto::web::GPUVertexFormat::Snorm10_10_10_2);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
template<> struct ValueCodec<wasmto::web::GPUPrimitiveTopology> {
static auto encode(wasmto::web::GPUPrimitiveTopology value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::GPUPrimitiveTopology::Point_list:return Ok(JsValue::string("point-list"_str));
case wasmto::web::GPUPrimitiveTopology::Line_list:return Ok(JsValue::string("line-list"_str));
case wasmto::web::GPUPrimitiveTopology::Line_strip:return Ok(JsValue::string("line-strip"_str));
case wasmto::web::GPUPrimitiveTopology::Triangle_list:return Ok(JsValue::string("triangle-list"_str));
case wasmto::web::GPUPrimitiveTopology::Triangle_strip:return Ok(JsValue::string("triangle-strip"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::GPUPrimitiveTopology,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="point-list"_str)return Ok(wasmto::web::GPUPrimitiveTopology::Point_list);
if(text->as_str()=="line-list"_str)return Ok(wasmto::web::GPUPrimitiveTopology::Line_list);
if(text->as_str()=="line-strip"_str)return Ok(wasmto::web::GPUPrimitiveTopology::Line_strip);
if(text->as_str()=="triangle-list"_str)return Ok(wasmto::web::GPUPrimitiveTopology::Triangle_list);
if(text->as_str()=="triangle-strip"_str)return Ok(wasmto::web::GPUPrimitiveTopology::Triangle_strip);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
template<> struct ValueCodec<wasmto::web::GPUIndexFormat> {
static auto encode(wasmto::web::GPUIndexFormat value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::GPUIndexFormat::Uint16:return Ok(JsValue::string("uint16"_str));
case wasmto::web::GPUIndexFormat::Uint32:return Ok(JsValue::string("uint32"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::GPUIndexFormat,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="uint16"_str)return Ok(wasmto::web::GPUIndexFormat::Uint16);
if(text->as_str()=="uint32"_str)return Ok(wasmto::web::GPUIndexFormat::Uint32);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
template<> struct ValueCodec<wasmto::web::GPUFrontFace> {
static auto encode(wasmto::web::GPUFrontFace value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::GPUFrontFace::Ccw:return Ok(JsValue::string("ccw"_str));
case wasmto::web::GPUFrontFace::Cw:return Ok(JsValue::string("cw"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::GPUFrontFace,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="ccw"_str)return Ok(wasmto::web::GPUFrontFace::Ccw);
if(text->as_str()=="cw"_str)return Ok(wasmto::web::GPUFrontFace::Cw);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
template<> struct ValueCodec<wasmto::web::GPUCullMode> {
static auto encode(wasmto::web::GPUCullMode value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::GPUCullMode::None:return Ok(JsValue::string("none"_str));
case wasmto::web::GPUCullMode::Front:return Ok(JsValue::string("front"_str));
case wasmto::web::GPUCullMode::Back:return Ok(JsValue::string("back"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::GPUCullMode,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="none"_str)return Ok(wasmto::web::GPUCullMode::None);
if(text->as_str()=="front"_str)return Ok(wasmto::web::GPUCullMode::Front);
if(text->as_str()=="back"_str)return Ok(wasmto::web::GPUCullMode::Back);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
template<> struct ValueCodec<wasmto::web::GPUStencilOperation> {
static auto encode(wasmto::web::GPUStencilOperation value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::GPUStencilOperation::Keep:return Ok(JsValue::string("keep"_str));
case wasmto::web::GPUStencilOperation::Zero:return Ok(JsValue::string("zero"_str));
case wasmto::web::GPUStencilOperation::Replace:return Ok(JsValue::string("replace"_str));
case wasmto::web::GPUStencilOperation::Invert:return Ok(JsValue::string("invert"_str));
case wasmto::web::GPUStencilOperation::Increment_clamp:return Ok(JsValue::string("increment-clamp"_str));
case wasmto::web::GPUStencilOperation::Decrement_clamp:return Ok(JsValue::string("decrement-clamp"_str));
case wasmto::web::GPUStencilOperation::Increment_wrap:return Ok(JsValue::string("increment-wrap"_str));
case wasmto::web::GPUStencilOperation::Decrement_wrap:return Ok(JsValue::string("decrement-wrap"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::GPUStencilOperation,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="keep"_str)return Ok(wasmto::web::GPUStencilOperation::Keep);
if(text->as_str()=="zero"_str)return Ok(wasmto::web::GPUStencilOperation::Zero);
if(text->as_str()=="replace"_str)return Ok(wasmto::web::GPUStencilOperation::Replace);
if(text->as_str()=="invert"_str)return Ok(wasmto::web::GPUStencilOperation::Invert);
if(text->as_str()=="increment-clamp"_str)return Ok(wasmto::web::GPUStencilOperation::Increment_clamp);
if(text->as_str()=="decrement-clamp"_str)return Ok(wasmto::web::GPUStencilOperation::Decrement_clamp);
if(text->as_str()=="increment-wrap"_str)return Ok(wasmto::web::GPUStencilOperation::Increment_wrap);
if(text->as_str()=="decrement-wrap"_str)return Ok(wasmto::web::GPUStencilOperation::Decrement_wrap);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
template<> struct ValueCodec<wasmto::web::GPUBlendOperation> {
static auto encode(wasmto::web::GPUBlendOperation value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::GPUBlendOperation::Add:return Ok(JsValue::string("add"_str));
case wasmto::web::GPUBlendOperation::Subtract:return Ok(JsValue::string("subtract"_str));
case wasmto::web::GPUBlendOperation::Reverse_subtract:return Ok(JsValue::string("reverse-subtract"_str));
case wasmto::web::GPUBlendOperation::Min:return Ok(JsValue::string("min"_str));
case wasmto::web::GPUBlendOperation::Max:return Ok(JsValue::string("max"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::GPUBlendOperation,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="add"_str)return Ok(wasmto::web::GPUBlendOperation::Add);
if(text->as_str()=="subtract"_str)return Ok(wasmto::web::GPUBlendOperation::Subtract);
if(text->as_str()=="reverse-subtract"_str)return Ok(wasmto::web::GPUBlendOperation::Reverse_subtract);
if(text->as_str()=="min"_str)return Ok(wasmto::web::GPUBlendOperation::Min);
if(text->as_str()=="max"_str)return Ok(wasmto::web::GPUBlendOperation::Max);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
template<> struct ValueCodec<wasmto::web::GPUBlendFactor> {
static auto encode(wasmto::web::GPUBlendFactor value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::GPUBlendFactor::Zero:return Ok(JsValue::string("zero"_str));
case wasmto::web::GPUBlendFactor::One:return Ok(JsValue::string("one"_str));
case wasmto::web::GPUBlendFactor::Src:return Ok(JsValue::string("src"_str));
case wasmto::web::GPUBlendFactor::One_minus_src:return Ok(JsValue::string("one-minus-src"_str));
case wasmto::web::GPUBlendFactor::Src_alpha:return Ok(JsValue::string("src-alpha"_str));
case wasmto::web::GPUBlendFactor::One_minus_src_alpha:return Ok(JsValue::string("one-minus-src-alpha"_str));
case wasmto::web::GPUBlendFactor::Dst:return Ok(JsValue::string("dst"_str));
case wasmto::web::GPUBlendFactor::One_minus_dst:return Ok(JsValue::string("one-minus-dst"_str));
case wasmto::web::GPUBlendFactor::Dst_alpha:return Ok(JsValue::string("dst-alpha"_str));
case wasmto::web::GPUBlendFactor::One_minus_dst_alpha:return Ok(JsValue::string("one-minus-dst-alpha"_str));
case wasmto::web::GPUBlendFactor::Src_alpha_saturated:return Ok(JsValue::string("src-alpha-saturated"_str));
case wasmto::web::GPUBlendFactor::Constant:return Ok(JsValue::string("constant"_str));
case wasmto::web::GPUBlendFactor::One_minus_constant:return Ok(JsValue::string("one-minus-constant"_str));
case wasmto::web::GPUBlendFactor::Src1:return Ok(JsValue::string("src1"_str));
case wasmto::web::GPUBlendFactor::One_minus_src1:return Ok(JsValue::string("one-minus-src1"_str));
case wasmto::web::GPUBlendFactor::Src1_alpha:return Ok(JsValue::string("src1-alpha"_str));
case wasmto::web::GPUBlendFactor::One_minus_src1_alpha:return Ok(JsValue::string("one-minus-src1-alpha"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::GPUBlendFactor,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="zero"_str)return Ok(wasmto::web::GPUBlendFactor::Zero);
if(text->as_str()=="one"_str)return Ok(wasmto::web::GPUBlendFactor::One);
if(text->as_str()=="src"_str)return Ok(wasmto::web::GPUBlendFactor::Src);
if(text->as_str()=="one-minus-src"_str)return Ok(wasmto::web::GPUBlendFactor::One_minus_src);
if(text->as_str()=="src-alpha"_str)return Ok(wasmto::web::GPUBlendFactor::Src_alpha);
if(text->as_str()=="one-minus-src-alpha"_str)return Ok(wasmto::web::GPUBlendFactor::One_minus_src_alpha);
if(text->as_str()=="dst"_str)return Ok(wasmto::web::GPUBlendFactor::Dst);
if(text->as_str()=="one-minus-dst"_str)return Ok(wasmto::web::GPUBlendFactor::One_minus_dst);
if(text->as_str()=="dst-alpha"_str)return Ok(wasmto::web::GPUBlendFactor::Dst_alpha);
if(text->as_str()=="one-minus-dst-alpha"_str)return Ok(wasmto::web::GPUBlendFactor::One_minus_dst_alpha);
if(text->as_str()=="src-alpha-saturated"_str)return Ok(wasmto::web::GPUBlendFactor::Src_alpha_saturated);
if(text->as_str()=="constant"_str)return Ok(wasmto::web::GPUBlendFactor::Constant);
if(text->as_str()=="one-minus-constant"_str)return Ok(wasmto::web::GPUBlendFactor::One_minus_constant);
if(text->as_str()=="src1"_str)return Ok(wasmto::web::GPUBlendFactor::Src1);
if(text->as_str()=="one-minus-src1"_str)return Ok(wasmto::web::GPUBlendFactor::One_minus_src1);
if(text->as_str()=="src1-alpha"_str)return Ok(wasmto::web::GPUBlendFactor::Src1_alpha);
if(text->as_str()=="one-minus-src1-alpha"_str)return Ok(wasmto::web::GPUBlendFactor::One_minus_src1_alpha);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
template<> struct ValueCodec<wasmto::web::GPUErrorFilter> {
static auto encode(wasmto::web::GPUErrorFilter value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::GPUErrorFilter::Validation:return Ok(JsValue::string("validation"_str));
case wasmto::web::GPUErrorFilter::Out_of_memory:return Ok(JsValue::string("out-of-memory"_str));
case wasmto::web::GPUErrorFilter::Internal:return Ok(JsValue::string("internal"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::GPUErrorFilter,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="validation"_str)return Ok(wasmto::web::GPUErrorFilter::Validation);
if(text->as_str()=="out-of-memory"_str)return Ok(wasmto::web::GPUErrorFilter::Out_of_memory);
if(text->as_str()=="internal"_str)return Ok(wasmto::web::GPUErrorFilter::Internal);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
template<> struct ValueCodec<wasmto::web::GPUCompilationMessageType> {
static auto encode(wasmto::web::GPUCompilationMessageType value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::GPUCompilationMessageType::Error:return Ok(JsValue::string("error"_str));
case wasmto::web::GPUCompilationMessageType::Warning:return Ok(JsValue::string("warning"_str));
case wasmto::web::GPUCompilationMessageType::Info:return Ok(JsValue::string("info"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::GPUCompilationMessageType,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="error"_str)return Ok(wasmto::web::GPUCompilationMessageType::Error);
if(text->as_str()=="warning"_str)return Ok(wasmto::web::GPUCompilationMessageType::Warning);
if(text->as_str()=="info"_str)return Ok(wasmto::web::GPUCompilationMessageType::Info);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
template<> struct ValueCodec<wasmto::web::PredefinedColorSpace> {
static auto encode(wasmto::web::PredefinedColorSpace value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::PredefinedColorSpace::Srgb:return Ok(JsValue::string("srgb"_str));
case wasmto::web::PredefinedColorSpace::Srgb_linear:return Ok(JsValue::string("srgb-linear"_str));
case wasmto::web::PredefinedColorSpace::Display_p3:return Ok(JsValue::string("display-p3"_str));
case wasmto::web::PredefinedColorSpace::Display_p3_linear:return Ok(JsValue::string("display-p3-linear"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::PredefinedColorSpace,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="srgb"_str)return Ok(wasmto::web::PredefinedColorSpace::Srgb);
if(text->as_str()=="srgb-linear"_str)return Ok(wasmto::web::PredefinedColorSpace::Srgb_linear);
if(text->as_str()=="display-p3"_str)return Ok(wasmto::web::PredefinedColorSpace::Display_p3);
if(text->as_str()=="display-p3-linear"_str)return Ok(wasmto::web::PredefinedColorSpace::Display_p3_linear);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
template<> struct ValueCodec<wasmto::web::GPUCanvasToneMappingMode> {
static auto encode(wasmto::web::GPUCanvasToneMappingMode value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::GPUCanvasToneMappingMode::Standard:return Ok(JsValue::string("standard"_str));
case wasmto::web::GPUCanvasToneMappingMode::Extended:return Ok(JsValue::string("extended"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::GPUCanvasToneMappingMode,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="standard"_str)return Ok(wasmto::web::GPUCanvasToneMappingMode::Standard);
if(text->as_str()=="extended"_str)return Ok(wasmto::web::GPUCanvasToneMappingMode::Extended);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
template<> struct ValueCodec<wasmto::web::GPUCanvasAlphaMode> {
static auto encode(wasmto::web::GPUCanvasAlphaMode value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::GPUCanvasAlphaMode::Opaque:return Ok(JsValue::string("opaque"_str));
case wasmto::web::GPUCanvasAlphaMode::Premultiplied:return Ok(JsValue::string("premultiplied"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::GPUCanvasAlphaMode,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="opaque"_str)return Ok(wasmto::web::GPUCanvasAlphaMode::Opaque);
if(text->as_str()=="premultiplied"_str)return Ok(wasmto::web::GPUCanvasAlphaMode::Premultiplied);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
template<> struct ValueCodec<wasmto::web::GPUTextureAspect> {
static auto encode(wasmto::web::GPUTextureAspect value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::GPUTextureAspect::All:return Ok(JsValue::string("all"_str));
case wasmto::web::GPUTextureAspect::Stencil_only:return Ok(JsValue::string("stencil-only"_str));
case wasmto::web::GPUTextureAspect::Depth_only:return Ok(JsValue::string("depth-only"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::GPUTextureAspect,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="all"_str)return Ok(wasmto::web::GPUTextureAspect::All);
if(text->as_str()=="stencil-only"_str)return Ok(wasmto::web::GPUTextureAspect::Stencil_only);
if(text->as_str()=="depth-only"_str)return Ok(wasmto::web::GPUTextureAspect::Depth_only);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
template<> struct ValueCodec<wasmto::web::GPUBufferMapState> {
static auto encode(wasmto::web::GPUBufferMapState value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::GPUBufferMapState::Unmapped:return Ok(JsValue::string("unmapped"_str));
case wasmto::web::GPUBufferMapState::Pending:return Ok(JsValue::string("pending"_str));
case wasmto::web::GPUBufferMapState::Mapped:return Ok(JsValue::string("mapped"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::GPUBufferMapState,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="unmapped"_str)return Ok(wasmto::web::GPUBufferMapState::Unmapped);
if(text->as_str()=="pending"_str)return Ok(wasmto::web::GPUBufferMapState::Pending);
if(text->as_str()=="mapped"_str)return Ok(wasmto::web::GPUBufferMapState::Mapped);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
template<> struct ValueCodec<wasmto::web::GPULoadOp> {
static auto encode(wasmto::web::GPULoadOp value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::GPULoadOp::Load:return Ok(JsValue::string("load"_str));
case wasmto::web::GPULoadOp::Clear:return Ok(JsValue::string("clear"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::GPULoadOp,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="load"_str)return Ok(wasmto::web::GPULoadOp::Load);
if(text->as_str()=="clear"_str)return Ok(wasmto::web::GPULoadOp::Clear);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
template<> struct ValueCodec<wasmto::web::GPUStoreOp> {
static auto encode(wasmto::web::GPUStoreOp value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::GPUStoreOp::Store:return Ok(JsValue::string("store"_str));
case wasmto::web::GPUStoreOp::Discard:return Ok(JsValue::string("discard"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::GPUStoreOp,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="store"_str)return Ok(wasmto::web::GPUStoreOp::Store);
if(text->as_str()=="discard"_str)return Ok(wasmto::web::GPUStoreOp::Discard);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
template<> struct ValueCodec<wasmto::web::GPUDeviceLostReason> {
static auto encode(wasmto::web::GPUDeviceLostReason value)->Result<JsValue,JsError>{
switch(value){
case wasmto::web::GPUDeviceLostReason::Unknown:return Ok(JsValue::string("unknown"_str));
case wasmto::web::GPUDeviceLostReason::Destroyed:return Ok(JsValue::string("destroyed"_str));
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
static auto decode(JsValue value)->Result<wasmto::web::GPUDeviceLostReason,JsError>{auto text=value.as_string();
if(text.is_some()){
if(text->as_str()=="unknown"_str)return Ok(wasmto::web::GPUDeviceLostReason::Unknown);
if(text->as_str()=="destroyed"_str)return Ok(wasmto::web::GPUDeviceLostReason::Destroyed);
}return Err(JsError(JsValue::error("Unknown WebIDL enum value"_str)));}
};
}
export namespace wasmto::web {
inline auto convert_gpu_power_preference(ref<str> value)->GPUPowerPreference {return wasmto::decode_js_value<GPUPowerPreference>(JsValue::string(value)).unwrap();}
inline auto convert_gpu_texture_format(ref<str> value)->GPUTextureFormat {return wasmto::decode_js_value<GPUTextureFormat>(JsValue::string(value)).unwrap();}
inline auto convert_gpu_feature_name(ref<str> value)->GPUFeatureName {return wasmto::decode_js_value<GPUFeatureName>(JsValue::string(value)).unwrap();}
inline auto convert_gpu_texture_dimension(ref<str> value)->GPUTextureDimension {return wasmto::decode_js_value<GPUTextureDimension>(JsValue::string(value)).unwrap();}
inline auto convert_gpu_texture_view_dimension(ref<str> value)->GPUTextureViewDimension {return wasmto::decode_js_value<GPUTextureViewDimension>(JsValue::string(value)).unwrap();}
inline auto convert_gpu_address_mode(ref<str> value)->GPUAddressMode {return wasmto::decode_js_value<GPUAddressMode>(JsValue::string(value)).unwrap();}
inline auto convert_gpu_filter_mode(ref<str> value)->GPUFilterMode {return wasmto::decode_js_value<GPUFilterMode>(JsValue::string(value)).unwrap();}
inline auto convert_gpu_mipmap_filter_mode(ref<str> value)->GPUMipmapFilterMode {return wasmto::decode_js_value<GPUMipmapFilterMode>(JsValue::string(value)).unwrap();}
inline auto convert_gpu_compare_function(ref<str> value)->GPUCompareFunction {return wasmto::decode_js_value<GPUCompareFunction>(JsValue::string(value)).unwrap();}
inline auto convert_gpu_buffer_binding_type(ref<str> value)->GPUBufferBindingType {return wasmto::decode_js_value<GPUBufferBindingType>(JsValue::string(value)).unwrap();}
inline auto convert_gpu_sampler_binding_type(ref<str> value)->GPUSamplerBindingType {return wasmto::decode_js_value<GPUSamplerBindingType>(JsValue::string(value)).unwrap();}
inline auto convert_gpu_texture_sample_type(ref<str> value)->GPUTextureSampleType {return wasmto::decode_js_value<GPUTextureSampleType>(JsValue::string(value)).unwrap();}
inline auto convert_gpu_storage_texture_access(ref<str> value)->GPUStorageTextureAccess {return wasmto::decode_js_value<GPUStorageTextureAccess>(JsValue::string(value)).unwrap();}
inline auto convert_gpu_auto_layout_mode(ref<str> value)->GPUAutoLayoutMode {return wasmto::decode_js_value<GPUAutoLayoutMode>(JsValue::string(value)).unwrap();}
inline auto convert_gpu_vertex_step_mode(ref<str> value)->GPUVertexStepMode {return wasmto::decode_js_value<GPUVertexStepMode>(JsValue::string(value)).unwrap();}
inline auto convert_gpu_vertex_format(ref<str> value)->GPUVertexFormat {return wasmto::decode_js_value<GPUVertexFormat>(JsValue::string(value)).unwrap();}
inline auto convert_gpu_primitive_topology(ref<str> value)->GPUPrimitiveTopology {return wasmto::decode_js_value<GPUPrimitiveTopology>(JsValue::string(value)).unwrap();}
inline auto convert_gpu_index_format(ref<str> value)->GPUIndexFormat {return wasmto::decode_js_value<GPUIndexFormat>(JsValue::string(value)).unwrap();}
inline auto convert_gpu_front_face(ref<str> value)->GPUFrontFace {return wasmto::decode_js_value<GPUFrontFace>(JsValue::string(value)).unwrap();}
inline auto convert_gpu_cull_mode(ref<str> value)->GPUCullMode {return wasmto::decode_js_value<GPUCullMode>(JsValue::string(value)).unwrap();}
inline auto convert_gpu_stencil_operation(ref<str> value)->GPUStencilOperation {return wasmto::decode_js_value<GPUStencilOperation>(JsValue::string(value)).unwrap();}
inline auto convert_gpu_blend_operation(ref<str> value)->GPUBlendOperation {return wasmto::decode_js_value<GPUBlendOperation>(JsValue::string(value)).unwrap();}
inline auto convert_gpu_blend_factor(ref<str> value)->GPUBlendFactor {return wasmto::decode_js_value<GPUBlendFactor>(JsValue::string(value)).unwrap();}
inline auto convert_gpu_error_filter(ref<str> value)->GPUErrorFilter {return wasmto::decode_js_value<GPUErrorFilter>(JsValue::string(value)).unwrap();}
inline auto convert_gpu_compilation_message_type(ref<str> value)->GPUCompilationMessageType {return wasmto::decode_js_value<GPUCompilationMessageType>(JsValue::string(value)).unwrap();}
inline auto convert_predefined_color_space(ref<str> value)->PredefinedColorSpace {return wasmto::decode_js_value<PredefinedColorSpace>(JsValue::string(value)).unwrap();}
inline auto convert_gpu_canvas_tone_mapping_mode(ref<str> value)->GPUCanvasToneMappingMode {return wasmto::decode_js_value<GPUCanvasToneMappingMode>(JsValue::string(value)).unwrap();}
inline auto convert_gpu_canvas_alpha_mode(ref<str> value)->GPUCanvasAlphaMode {return wasmto::decode_js_value<GPUCanvasAlphaMode>(JsValue::string(value)).unwrap();}
inline auto convert_gpu_texture_aspect(ref<str> value)->GPUTextureAspect {return wasmto::decode_js_value<GPUTextureAspect>(JsValue::string(value)).unwrap();}
inline auto convert_gpu_buffer_map_state(ref<str> value)->GPUBufferMapState {return wasmto::decode_js_value<GPUBufferMapState>(JsValue::string(value)).unwrap();}
inline auto convert_gpu_load_op(ref<str> value)->GPULoadOp {return wasmto::decode_js_value<GPULoadOp>(JsValue::string(value)).unwrap();}
inline auto convert_gpu_store_op(ref<str> value)->GPUStoreOp {return wasmto::decode_js_value<GPUStoreOp>(JsValue::string(value)).unwrap();}
inline auto convert_gpu_device_lost_reason(ref<str> value)->GPUDeviceLostReason {return wasmto::decode_js_value<GPUDeviceLostReason>(JsValue::string(value)).unwrap();}
class GPURequestAdapterOptions;
class GPUQueueDescriptor;
class GPUDeviceDescriptor;
class GPUBufferDescriptor;
class GPUExtent3DDict;
class GPUTextureDescriptor;
class GPUSamplerDescriptor;
class GPUBufferBindingLayout;
class GPUSamplerBindingLayout;
class GPUTextureBindingLayout;
class GPUStorageTextureBindingLayout;
class GPUExternalTextureBindingLayout;
class GPUBindGroupLayoutEntry;
class GPUBindGroupLayoutDescriptor;
class GPUPipelineLayoutDescriptor;
class GPUShaderModuleCompilationHint;
class GPUShaderModuleDescriptor;
class GPUVertexAttribute;
class GPUVertexBufferLayout;
class GPUVertexState;
class GPUPrimitiveState;
class GPUStencilFaceState;
class GPUDepthStencilState;
class GPUMultisampleState;
class GPUBlendComponent;
class GPUBlendState;
class GPUColorTargetState;
class GPUFragmentState;
class GPURenderPipelineDescriptor;
class GPUProgrammableStage;
class GPUComputePipelineDescriptor;
class GPUBufferBinding;
class GPUBindGroupEntry;
class GPUBindGroupDescriptor;
class GPUCommandEncoderDescriptor;
class GPUCanvasToneMapping;
class GPUCanvasConfiguration;
class GPUTextureViewDescriptor;
class GPUOrigin3DDict;
class GPUTexelCopyTextureInfo;
class GPUTexelCopyBufferLayout;
class GPUColorDict;
class GPURenderPassColorAttachment;
class GPURenderPassDepthStencilAttachment;
class GPURenderPassTimestampWrites;
class GPURenderPassDescriptor;
class GPUComputePassTimestampWrites;
class GPUComputePassDescriptor;
class GPUTexelCopyBufferInfo;
class GPUCommandBufferDescriptor;
class GPU;
struct GPUTag;
class GPUAdapter;
struct GPUAdapterTag;
class GPUSupportedFeatures;
struct GPUSupportedFeaturesTag;
class GPUSupportedLimits;
struct GPUSupportedLimitsTag;
class GPUDevice;
struct GPUDeviceTag;
class GPUShaderModule;
struct GPUShaderModuleTag;
class GPUCompilationInfo;
struct GPUCompilationInfoTag;
class GPUCompilationMessage;
struct GPUCompilationMessageTag;
class GPURenderPipeline;
struct GPURenderPipelineTag;
class GPUComputePipeline;
struct GPUComputePipelineTag;
class GPUCanvasContext;
struct GPUCanvasContextTag;
class GPUTexture;
struct GPUTextureTag;
class GPUBuffer;
struct GPUBufferTag;
class GPUQueue;
struct GPUQueueTag;
class GPUCommandEncoder;
struct GPUCommandEncoderTag;
class GPURenderPassEncoder;
struct GPURenderPassEncoderTag;
class GPUComputePassEncoder;
struct GPUComputePassEncoderTag;
class GPUError;
struct GPUErrorTag;
class GPUDeviceLostInfo;
struct GPUDeviceLostInfoTag;
class GPUBufferUsage;
struct GPUBufferUsageTag;
class GPUMapMode;
struct GPUMapModeTag;
class GPUTextureUsage;
struct GPUTextureUsageTag;
class GPUShaderStage;
struct GPUShaderStageTag;
class GPUColorWrite;
struct GPUColorWriteTag;
namespace webgpu_abi {
#if RSTD_ARCH_WASM32 && RSTD_OS_UNKNOWN
[[wasmto::bindgen(import, method, js_name("requestAdapter"))]]
auto webgpu_gpu_request_adapter(JsValue receiver,JsValue options)->Result<Promise<JsValue>,JsError>;
[[wasmto::bindgen(import, method, js_name("getPreferredCanvasFormat"))]]
auto webgpu_gpu_get_preferred_canvas_format(JsValue receiver)->Result<JsValue,JsError>;
[[wasmto::bindgen(import, method, js_name("requestDevice"))]]
auto webgpu_gpu_adapter_request_device(JsValue receiver,JsValue descriptor)->Result<Promise<JsValue>,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("features"))]]
auto webgpu_gpu_adapter_features(JsValue receiver)->Result<JsValue,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("limits"))]]
auto webgpu_gpu_adapter_limits(JsValue receiver)->Result<JsValue,JsError>;
[[wasmto::bindgen(import, method, js_name("has"))]]
auto webgpu_gpu_supported_features_has(JsValue receiver,ref<str> value)->Result<bool,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("size"))]]
auto webgpu_gpu_supported_features_size(JsValue receiver)->Result<u32,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("maxTextureDimension2D"))]]
auto webgpu_gpu_supported_limits_max_texture_dimension2d(JsValue receiver)->Result<u32,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("maxTextureArrayLayers"))]]
auto webgpu_gpu_supported_limits_max_texture_array_layers(JsValue receiver)->Result<u32,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("maxBindGroups"))]]
auto webgpu_gpu_supported_limits_max_bind_groups(JsValue receiver)->Result<u32,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("maxVertexBuffers"))]]
auto webgpu_gpu_supported_limits_max_vertex_buffers(JsValue receiver)->Result<u32,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("maxVertexAttributes"))]]
auto webgpu_gpu_supported_limits_max_vertex_attributes(JsValue receiver)->Result<u32,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("maxVertexBufferArrayStride"))]]
auto webgpu_gpu_supported_limits_max_vertex_buffer_array_stride(JsValue receiver)->Result<u32,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("maxColorAttachments"))]]
auto webgpu_gpu_supported_limits_max_color_attachments(JsValue receiver)->Result<u32,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("maxBufferSize"))]]
auto webgpu_gpu_supported_limits_max_buffer_size(JsValue receiver)->Result<f64,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("maxStorageBufferBindingSize"))]]
auto webgpu_gpu_supported_limits_max_storage_buffer_binding_size(JsValue receiver)->Result<f64,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("maxComputeWorkgroupsPerDimension"))]]
auto webgpu_gpu_supported_limits_max_compute_workgroups_per_dimension(JsValue receiver)->Result<u32,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("features"))]]
auto webgpu_gpu_device_features(JsValue receiver)->Result<JsValue,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("limits"))]]
auto webgpu_gpu_device_limits(JsValue receiver)->Result<JsValue,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("queue"))]]
auto webgpu_gpu_device_queue(JsValue receiver)->Result<JsValue,JsError>;
[[wasmto::bindgen(import, method, js_name("createBuffer"))]]
auto webgpu_gpu_device_create_buffer(JsValue receiver,JsValue descriptor)->Result<JsValue,JsError>;
[[wasmto::bindgen(import, method, js_name("createTexture"))]]
auto webgpu_gpu_device_create_texture(JsValue receiver,JsValue descriptor)->Result<JsValue,JsError>;
[[wasmto::bindgen(import, method, js_name("createSampler"))]]
auto webgpu_gpu_device_create_sampler(JsValue receiver,JsValue descriptor)->Result<JsValue,JsError>;
[[wasmto::bindgen(import, method, js_name("createBindGroupLayout"))]]
auto webgpu_gpu_device_create_bind_group_layout(JsValue receiver,JsValue descriptor)->Result<JsValue,JsError>;
[[wasmto::bindgen(import, method, js_name("createPipelineLayout"))]]
auto webgpu_gpu_device_create_pipeline_layout(JsValue receiver,JsValue descriptor)->Result<JsValue,JsError>;
[[wasmto::bindgen(import, method, js_name("createShaderModule"))]]
auto webgpu_gpu_device_create_shader_module(JsValue receiver,JsValue descriptor)->Result<JsValue,JsError>;
[[wasmto::bindgen(import, method, js_name("createRenderPipeline"))]]
auto webgpu_gpu_device_create_render_pipeline(JsValue receiver,JsValue descriptor)->Result<JsValue,JsError>;
[[wasmto::bindgen(import, method, js_name("createComputePipeline"))]]
auto webgpu_gpu_device_create_compute_pipeline(JsValue receiver,JsValue descriptor)->Result<JsValue,JsError>;
[[wasmto::bindgen(import, method, js_name("createRenderPipelineAsync"))]]
auto webgpu_gpu_device_create_render_pipeline_async(JsValue receiver,JsValue descriptor)->Result<Promise<JsValue>,JsError>;
[[wasmto::bindgen(import, method, js_name("createComputePipelineAsync"))]]
auto webgpu_gpu_device_create_compute_pipeline_async(JsValue receiver,JsValue descriptor)->Result<Promise<JsValue>,JsError>;
[[wasmto::bindgen(import, method, js_name("createBindGroup"))]]
auto webgpu_gpu_device_create_bind_group(JsValue receiver,JsValue descriptor)->Result<JsValue,JsError>;
[[wasmto::bindgen(import, method, js_name("createCommandEncoder"))]]
auto webgpu_gpu_device_create_command_encoder(JsValue receiver,JsValue descriptor)->Result<JsValue,JsError>;
[[wasmto::bindgen(import, method, js_name("destroy"))]]
auto webgpu_gpu_device_destroy(JsValue receiver)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, js_name("pushErrorScope"))]]
auto webgpu_gpu_device_push_error_scope(JsValue receiver,JsValue filter)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, js_name("popErrorScope"))]]
auto webgpu_gpu_device_pop_error_scope(JsValue receiver)->Result<Promise<JsValue>,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("lost"))]]
auto webgpu_gpu_device_lost(JsValue receiver)->Result<Promise<JsValue>,JsError>;
[[wasmto::bindgen(import, method, js_name("getCompilationInfo"))]]
auto webgpu_gpu_shader_module_get_compilation_info(JsValue receiver)->Result<Promise<JsValue>,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("messages"))]]
auto webgpu_gpu_compilation_info_messages(JsValue receiver)->Result<JsValue,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("message"))]]
auto webgpu_gpu_compilation_message_message(JsValue receiver)->Result<String,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("type"))]]
auto webgpu_gpu_compilation_message_type(JsValue receiver)->Result<JsValue,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("lineNum"))]]
auto webgpu_gpu_compilation_message_line_num(JsValue receiver)->Result<f64,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("linePos"))]]
auto webgpu_gpu_compilation_message_line_pos(JsValue receiver)->Result<f64,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("offset"))]]
auto webgpu_gpu_compilation_message_offset(JsValue receiver)->Result<f64,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("length"))]]
auto webgpu_gpu_compilation_message_length(JsValue receiver)->Result<f64,JsError>;
[[wasmto::bindgen(import, method, js_name("getBindGroupLayout"))]]
auto webgpu_gpu_render_pipeline_get_bind_group_layout(JsValue receiver,u32 index)->Result<JsValue,JsError>;
[[wasmto::bindgen(import, method, js_name("getBindGroupLayout"))]]
auto webgpu_gpu_compute_pipeline_get_bind_group_layout(JsValue receiver,u32 index)->Result<JsValue,JsError>;
[[wasmto::bindgen(import, method, js_name("configure"))]]
auto webgpu_gpu_canvas_context_configure(JsValue receiver,JsValue configuration)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, js_name("unconfigure"))]]
auto webgpu_gpu_canvas_context_unconfigure(JsValue receiver)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, js_name("getCurrentTexture"))]]
auto webgpu_gpu_canvas_context_get_current_texture(JsValue receiver)->Result<JsValue,JsError>;
[[wasmto::bindgen(import, method, js_name("createView"))]]
auto webgpu_gpu_texture_create_view(JsValue receiver,JsValue descriptor)->Result<JsValue,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("width"))]]
auto webgpu_gpu_texture_width(JsValue receiver)->Result<u32,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("height"))]]
auto webgpu_gpu_texture_height(JsValue receiver)->Result<u32,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("depthOrArrayLayers"))]]
auto webgpu_gpu_texture_depth_or_array_layers(JsValue receiver)->Result<u32,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("mipLevelCount"))]]
auto webgpu_gpu_texture_mip_level_count(JsValue receiver)->Result<u32,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("sampleCount"))]]
auto webgpu_gpu_texture_sample_count(JsValue receiver)->Result<u32,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("format"))]]
auto webgpu_gpu_texture_format(JsValue receiver)->Result<JsValue,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("usage"))]]
auto webgpu_gpu_texture_usage(JsValue receiver)->Result<u32,JsError>;
[[wasmto::bindgen(import, method, js_name("destroy"))]]
auto webgpu_gpu_texture_destroy(JsValue receiver)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("size"))]]
auto webgpu_gpu_buffer_size(JsValue receiver)->Result<f64,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("usage"))]]
auto webgpu_gpu_buffer_usage(JsValue receiver)->Result<u32,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("mapState"))]]
auto webgpu_gpu_buffer_map_state(JsValue receiver)->Result<JsValue,JsError>;
[[wasmto::bindgen(import, method, js_name("mapAsync"))]]
auto webgpu_gpu_buffer_map_async(JsValue receiver,u32 mode,f64 offset,JsValue size)->Result<Promise<JsValue>,JsError>;
[[wasmto::bindgen(import, method, js_name("getMappedRange"))]]
auto webgpu_gpu_buffer_get_mapped_range(JsValue receiver,f64 offset,JsValue size)->Result<JsValue,JsError>;
[[wasmto::bindgen(import, method, js_name("unmap"))]]
auto webgpu_gpu_buffer_unmap(JsValue receiver)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, js_name("destroy"))]]
auto webgpu_gpu_buffer_destroy(JsValue receiver)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, js_name("submit"))]]
auto webgpu_gpu_queue_submit(JsValue receiver,JsValue commandBuffers)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, js_name("onSubmittedWorkDone"))]]
auto webgpu_gpu_queue_on_submitted_work_done(JsValue receiver)->Result<Promise<JsValue>,JsError>;
[[wasmto::bindgen(import, method, js_name("writeBuffer"))]]
auto webgpu_gpu_queue_write_buffer_bytes(JsValue receiver,JsValue buffer,f64 bufferOffset,wasmto::BorrowedBytes data,f64 dataOffset,JsValue size)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, js_name("writeBuffer"))]]
auto webgpu_gpu_queue_write_buffer_f32(JsValue receiver,JsValue buffer,f64 bufferOffset,slice<f32> data,f64 dataOffset,JsValue size)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, js_name("writeBuffer"))]]
auto webgpu_gpu_queue_write_buffer_u32(JsValue receiver,JsValue buffer,f64 bufferOffset,slice<u32> data,f64 dataOffset,JsValue size)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, js_name("writeTexture"))]]
auto webgpu_gpu_queue_write_texture_bytes(JsValue receiver,JsValue destination,wasmto::BorrowedBytes data,JsValue dataLayout,JsValue size)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, js_name("beginRenderPass"))]]
auto webgpu_gpu_command_encoder_begin_render_pass(JsValue receiver,JsValue descriptor)->Result<JsValue,JsError>;
[[wasmto::bindgen(import, method, js_name("beginComputePass"))]]
auto webgpu_gpu_command_encoder_begin_compute_pass(JsValue receiver,JsValue descriptor)->Result<JsValue,JsError>;
[[wasmto::bindgen(import, method, js_name("copyBufferToBuffer"))]]
auto webgpu_gpu_command_encoder_copy_buffer_to_buffer(JsValue receiver,JsValue source,f64 sourceOffset,JsValue destination,f64 destinationOffset,JsValue size)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, js_name("copyBufferToTexture"))]]
auto webgpu_gpu_command_encoder_copy_buffer_to_texture(JsValue receiver,JsValue source,JsValue destination,JsValue copySize)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, js_name("copyTextureToBuffer"))]]
auto webgpu_gpu_command_encoder_copy_texture_to_buffer(JsValue receiver,JsValue source,JsValue destination,JsValue copySize)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, js_name("copyTextureToTexture"))]]
auto webgpu_gpu_command_encoder_copy_texture_to_texture(JsValue receiver,JsValue source,JsValue destination,JsValue copySize)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, js_name("clearBuffer"))]]
auto webgpu_gpu_command_encoder_clear_buffer(JsValue receiver,JsValue buffer,f64 offset,JsValue size)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, js_name("finish"))]]
auto webgpu_gpu_command_encoder_finish(JsValue receiver,JsValue descriptor)->Result<JsValue,JsError>;
[[wasmto::bindgen(import, method, js_name("setPipeline"))]]
auto webgpu_gpu_render_pass_encoder_set_pipeline(JsValue receiver,JsValue pipeline)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, js_name("setBindGroup"))]]
auto webgpu_gpu_render_pass_encoder_set_bind_group(JsValue receiver,u32 index,JsValue bindGroup,JsValue dynamicOffsets)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, js_name("setViewport"))]]
auto webgpu_gpu_render_pass_encoder_set_viewport(JsValue receiver,f32 x,f32 y,f32 width,f32 height,f32 minDepth,f32 maxDepth)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, js_name("setScissorRect"))]]
auto webgpu_gpu_render_pass_encoder_set_scissor_rect(JsValue receiver,u32 x,u32 y,u32 width,u32 height)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, js_name("setBlendConstant"))]]
auto webgpu_gpu_render_pass_encoder_set_blend_constant(JsValue receiver,JsValue color)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, js_name("setStencilReference"))]]
auto webgpu_gpu_render_pass_encoder_set_stencil_reference(JsValue receiver,u32 reference)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, js_name("setIndexBuffer"))]]
auto webgpu_gpu_render_pass_encoder_set_index_buffer(JsValue receiver,JsValue buffer,JsValue indexFormat,f64 offset,JsValue size)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, js_name("setVertexBuffer"))]]
auto webgpu_gpu_render_pass_encoder_set_vertex_buffer(JsValue receiver,u32 slot,JsValue buffer,f64 offset,JsValue size)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, js_name("draw"))]]
auto webgpu_gpu_render_pass_encoder_draw(JsValue receiver,u32 vertexCount,u32 instanceCount,u32 firstVertex,u32 firstInstance)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, js_name("drawIndexed"))]]
auto webgpu_gpu_render_pass_encoder_draw_indexed(JsValue receiver,u32 indexCount,u32 instanceCount,u32 firstIndex,i32 baseVertex,u32 firstInstance)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, js_name("drawIndirect"))]]
auto webgpu_gpu_render_pass_encoder_draw_indirect(JsValue receiver,JsValue indirectBuffer,f64 indirectOffset)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, js_name("drawIndexedIndirect"))]]
auto webgpu_gpu_render_pass_encoder_draw_indexed_indirect(JsValue receiver,JsValue indirectBuffer,f64 indirectOffset)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, js_name("end"))]]
auto webgpu_gpu_render_pass_encoder_end(JsValue receiver)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, js_name("setPipeline"))]]
auto webgpu_gpu_compute_pass_encoder_set_pipeline(JsValue receiver,JsValue pipeline)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, js_name("setBindGroup"))]]
auto webgpu_gpu_compute_pass_encoder_set_bind_group(JsValue receiver,u32 index,JsValue bindGroup,JsValue dynamicOffsets)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, js_name("dispatchWorkgroups"))]]
auto webgpu_gpu_compute_pass_encoder_dispatch_workgroups(JsValue receiver,u32 workgroupCountX,u32 workgroupCountY,u32 workgroupCountZ)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, js_name("dispatchWorkgroupsIndirect"))]]
auto webgpu_gpu_compute_pass_encoder_dispatch_workgroups_indirect(JsValue receiver,JsValue indirectBuffer,f64 indirectOffset)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, js_name("end"))]]
auto webgpu_gpu_compute_pass_encoder_end(JsValue receiver)->Result<empty,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("message"))]]
auto webgpu_gpu_error_message(JsValue receiver)->Result<String,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("reason"))]]
auto webgpu_gpu_device_lost_info_reason(JsValue receiver)->Result<JsValue,JsError>;
[[wasmto::bindgen(import, method, getter, js_name("message"))]]
auto webgpu_gpu_device_lost_info_message(JsValue receiver)->Result<String,JsError>;
#endif
}
class GPU {
public:
explicit GPU(JsValue value):value_(rstd::move(value)){}
explicit GPU(wasmto::Handle<GPUTag> value):value_(value.into_value()){}
static auto from_raw(u32 value)->GPU {return GPU(JsValue::from_raw(value));}
auto raw()const->u32{return value_.raw();}
auto value()const->const JsValue&{return value_;}
auto into_value()->JsValue{return rstd::move(value_);}
auto request_adapter(const GPURequestAdapterOptions& options)const->Result<Promise<Option<GPUAdapter>>,JsError>;
auto get_preferred_canvas_format()const->Result<GPUTextureFormat,JsError>;
private:
JsValue value_;
};
class GPUAdapter {
public:
explicit GPUAdapter(JsValue value):value_(rstd::move(value)){}
explicit GPUAdapter(wasmto::Handle<GPUAdapterTag> value):value_(value.into_value()){}
static auto from_raw(u32 value)->GPUAdapter {return GPUAdapter(JsValue::from_raw(value));}
auto raw()const->u32{return value_.raw();}
auto value()const->const JsValue&{return value_;}
auto into_value()->JsValue{return rstd::move(value_);}
auto request_device(const GPUDeviceDescriptor& descriptor)const->Result<Promise<GPUDevice>,JsError>;
auto features()const->Result<GPUSupportedFeatures,JsError>;
auto limits()const->Result<GPUSupportedLimits,JsError>;
private:
JsValue value_;
};
class GPUSupportedFeatures {
public:
explicit GPUSupportedFeatures(JsValue value):value_(rstd::move(value)){}
explicit GPUSupportedFeatures(wasmto::Handle<GPUSupportedFeaturesTag> value):value_(value.into_value()){}
static auto from_raw(u32 value)->GPUSupportedFeatures {return GPUSupportedFeatures(JsValue::from_raw(value));}
auto raw()const->u32{return value_.raw();}
auto value()const->const JsValue&{return value_;}
auto into_value()->JsValue{return rstd::move(value_);}
auto has(ref<str> value)const->Result<bool,JsError>;
auto size()const->Result<u32,JsError>;
private:
JsValue value_;
};
class GPUSupportedLimits {
public:
explicit GPUSupportedLimits(JsValue value):value_(rstd::move(value)){}
explicit GPUSupportedLimits(wasmto::Handle<GPUSupportedLimitsTag> value):value_(value.into_value()){}
static auto from_raw(u32 value)->GPUSupportedLimits {return GPUSupportedLimits(JsValue::from_raw(value));}
auto raw()const->u32{return value_.raw();}
auto value()const->const JsValue&{return value_;}
auto into_value()->JsValue{return rstd::move(value_);}
auto max_texture_dimension2d()const->Result<u32,JsError>;
auto max_texture_array_layers()const->Result<u32,JsError>;
auto max_bind_groups()const->Result<u32,JsError>;
auto max_vertex_buffers()const->Result<u32,JsError>;
auto max_vertex_attributes()const->Result<u32,JsError>;
auto max_vertex_buffer_array_stride()const->Result<u32,JsError>;
auto max_color_attachments()const->Result<u32,JsError>;
auto max_buffer_size()const->Result<u64,JsError>;
auto max_storage_buffer_binding_size()const->Result<u64,JsError>;
auto max_compute_workgroups_per_dimension()const->Result<u32,JsError>;
private:
JsValue value_;
};
class GPUDevice {
public:
explicit GPUDevice(JsValue value):value_(rstd::move(value)){}
explicit GPUDevice(wasmto::Handle<GPUDeviceTag> value):value_(value.into_value()){}
static auto from_raw(u32 value)->GPUDevice {return GPUDevice(JsValue::from_raw(value));}
auto raw()const->u32{return value_.raw();}
auto value()const->const JsValue&{return value_;}
auto into_value()->JsValue{return rstd::move(value_);}
auto features()const->Result<GPUSupportedFeatures,JsError>;
auto limits()const->Result<GPUSupportedLimits,JsError>;
auto queue()const->Result<GPUQueue,JsError>;
auto create_buffer(const GPUBufferDescriptor& descriptor)const->Result<GPUBuffer,JsError>;
auto create_texture(const GPUTextureDescriptor& descriptor)const->Result<GPUTexture,JsError>;
auto create_sampler(const GPUSamplerDescriptor& descriptor)const->Result<GPUSampler,JsError>;
auto create_bind_group_layout(const GPUBindGroupLayoutDescriptor& descriptor)const->Result<GPUBindGroupLayout,JsError>;
auto create_pipeline_layout(const GPUPipelineLayoutDescriptor& descriptor)const->Result<GPUPipelineLayout,JsError>;
auto create_shader_module(const GPUShaderModuleDescriptor& descriptor)const->Result<GPUShaderModule,JsError>;
auto create_render_pipeline(const GPURenderPipelineDescriptor& descriptor)const->Result<GPURenderPipeline,JsError>;
auto create_compute_pipeline(const GPUComputePipelineDescriptor& descriptor)const->Result<GPUComputePipeline,JsError>;
auto create_render_pipeline_async(const GPURenderPipelineDescriptor& descriptor)const->Result<Promise<GPURenderPipeline>,JsError>;
auto create_compute_pipeline_async(const GPUComputePipelineDescriptor& descriptor)const->Result<Promise<GPUComputePipeline>,JsError>;
auto create_bind_group(const GPUBindGroupDescriptor& descriptor)const->Result<GPUBindGroup,JsError>;
auto create_command_encoder(const GPUCommandEncoderDescriptor& descriptor)const->Result<GPUCommandEncoder,JsError>;
auto destroy()const->Result<empty,JsError>;
auto push_error_scope(GPUErrorFilter filter)const->Result<empty,JsError>;
auto pop_error_scope()const->Result<Promise<Option<GPUError>>,JsError>;
auto lost()const->Result<Promise<GPUDeviceLostInfo>,JsError>;
private:
JsValue value_;
};
class GPUShaderModule {
public:
explicit GPUShaderModule(JsValue value):value_(rstd::move(value)){}
explicit GPUShaderModule(wasmto::Handle<GPUShaderModuleTag> value):value_(value.into_value()){}
static auto from_raw(u32 value)->GPUShaderModule {return GPUShaderModule(JsValue::from_raw(value));}
auto raw()const->u32{return value_.raw();}
auto value()const->const JsValue&{return value_;}
auto into_value()->JsValue{return rstd::move(value_);}
auto get_compilation_info()const->Result<Promise<GPUCompilationInfo>,JsError>;
private:
JsValue value_;
};
class GPUCompilationInfo {
public:
explicit GPUCompilationInfo(JsValue value):value_(rstd::move(value)){}
explicit GPUCompilationInfo(wasmto::Handle<GPUCompilationInfoTag> value):value_(value.into_value()){}
static auto from_raw(u32 value)->GPUCompilationInfo {return GPUCompilationInfo(JsValue::from_raw(value));}
auto raw()const->u32{return value_.raw();}
auto value()const->const JsValue&{return value_;}
auto into_value()->JsValue{return rstd::move(value_);}
auto messages()const->Result<Vec<GPUCompilationMessage>,JsError>;
private:
JsValue value_;
};
class GPUCompilationMessage {
public:
explicit GPUCompilationMessage(JsValue value):value_(rstd::move(value)){}
explicit GPUCompilationMessage(wasmto::Handle<GPUCompilationMessageTag> value):value_(value.into_value()){}
static auto from_raw(u32 value)->GPUCompilationMessage {return GPUCompilationMessage(JsValue::from_raw(value));}
auto raw()const->u32{return value_.raw();}
auto value()const->const JsValue&{return value_;}
auto into_value()->JsValue{return rstd::move(value_);}
auto message()const->Result<String,JsError>;
auto type()const->Result<GPUCompilationMessageType,JsError>;
auto line_num()const->Result<u64,JsError>;
auto line_pos()const->Result<u64,JsError>;
auto offset()const->Result<u64,JsError>;
auto length()const->Result<u64,JsError>;
private:
JsValue value_;
};
class GPURenderPipeline {
public:
explicit GPURenderPipeline(JsValue value):value_(rstd::move(value)){}
explicit GPURenderPipeline(wasmto::Handle<GPURenderPipelineTag> value):value_(value.into_value()){}
static auto from_raw(u32 value)->GPURenderPipeline {return GPURenderPipeline(JsValue::from_raw(value));}
auto raw()const->u32{return value_.raw();}
auto value()const->const JsValue&{return value_;}
auto into_value()->JsValue{return rstd::move(value_);}
auto get_bind_group_layout(u32 index)const->Result<GPUBindGroupLayout,JsError>;
private:
JsValue value_;
};
class GPUComputePipeline {
public:
explicit GPUComputePipeline(JsValue value):value_(rstd::move(value)){}
explicit GPUComputePipeline(wasmto::Handle<GPUComputePipelineTag> value):value_(value.into_value()){}
static auto from_raw(u32 value)->GPUComputePipeline {return GPUComputePipeline(JsValue::from_raw(value));}
auto raw()const->u32{return value_.raw();}
auto value()const->const JsValue&{return value_;}
auto into_value()->JsValue{return rstd::move(value_);}
auto get_bind_group_layout(u32 index)const->Result<GPUBindGroupLayout,JsError>;
private:
JsValue value_;
};
class GPUCanvasContext {
public:
explicit GPUCanvasContext(JsValue value):value_(rstd::move(value)){}
explicit GPUCanvasContext(wasmto::Handle<GPUCanvasContextTag> value):value_(value.into_value()){}
static auto from_raw(u32 value)->GPUCanvasContext {return GPUCanvasContext(JsValue::from_raw(value));}
auto raw()const->u32{return value_.raw();}
auto value()const->const JsValue&{return value_;}
auto into_value()->JsValue{return rstd::move(value_);}
auto configure(const GPUCanvasConfiguration& configuration)const->Result<empty,JsError>;
auto unconfigure()const->Result<empty,JsError>;
auto get_current_texture()const->Result<GPUTexture,JsError>;
private:
JsValue value_;
};
class GPUTexture {
public:
explicit GPUTexture(JsValue value):value_(rstd::move(value)){}
explicit GPUTexture(wasmto::Handle<GPUTextureTag> value):value_(value.into_value()){}
static auto from_raw(u32 value)->GPUTexture {return GPUTexture(JsValue::from_raw(value));}
auto raw()const->u32{return value_.raw();}
auto value()const->const JsValue&{return value_;}
auto into_value()->JsValue{return rstd::move(value_);}
auto create_view(const GPUTextureViewDescriptor& descriptor)const->Result<GPUTextureView,JsError>;
auto width()const->Result<u32,JsError>;
auto height()const->Result<u32,JsError>;
auto depth_or_array_layers()const->Result<u32,JsError>;
auto mip_level_count()const->Result<u32,JsError>;
auto sample_count()const->Result<u32,JsError>;
auto format()const->Result<GPUTextureFormat,JsError>;
auto usage()const->Result<u32,JsError>;
auto destroy()const->Result<empty,JsError>;
private:
JsValue value_;
};
class GPUBuffer {
public:
explicit GPUBuffer(JsValue value):value_(rstd::move(value)){}
explicit GPUBuffer(wasmto::Handle<GPUBufferTag> value):value_(value.into_value()){}
static auto from_raw(u32 value)->GPUBuffer {return GPUBuffer(JsValue::from_raw(value));}
auto raw()const->u32{return value_.raw();}
auto value()const->const JsValue&{return value_;}
auto into_value()->JsValue{return rstd::move(value_);}
auto size()const->Result<u64,JsError>;
auto usage()const->Result<u32,JsError>;
auto map_state()const->Result<GPUBufferMapState,JsError>;
auto map_async(u32 mode,u64 offset,const Option<u64>& size)const->Result<Promise<empty>,JsError>;
auto get_mapped_range(u64 offset,const Option<u64>& size)const->Result<wasmto::ArrayBuffer,JsError>;
auto unmap()const->Result<empty,JsError>;
auto destroy()const->Result<empty,JsError>;
private:
JsValue value_;
};
class GPUQueue {
public:
explicit GPUQueue(JsValue value):value_(rstd::move(value)){}
explicit GPUQueue(wasmto::Handle<GPUQueueTag> value):value_(value.into_value()){}
static auto from_raw(u32 value)->GPUQueue {return GPUQueue(JsValue::from_raw(value));}
auto raw()const->u32{return value_.raw();}
auto value()const->const JsValue&{return value_;}
auto into_value()->JsValue{return rstd::move(value_);}
auto submit(slice<GPUCommandBuffer> commandBuffers)const->Result<empty,JsError>;
auto on_submitted_work_done()const->Result<Promise<empty>,JsError>;
auto write_buffer_bytes(const GPUBuffer& buffer,u64 bufferOffset,slice<byte> data,u64 dataOffset,const Option<u64>& size)const->Result<empty,JsError>;
auto write_buffer_f32(const GPUBuffer& buffer,u64 bufferOffset,slice<f32> data,u64 dataOffset,const Option<u64>& size)const->Result<empty,JsError>;
auto write_buffer_u32(const GPUBuffer& buffer,u64 bufferOffset,slice<u32> data,u64 dataOffset,const Option<u64>& size)const->Result<empty,JsError>;
auto write_texture_bytes(const GPUTexelCopyTextureInfo& destination,slice<byte> data,const GPUTexelCopyBufferLayout& dataLayout,const wasmto::Union<Vec<u32>,GPUExtent3DDict>& size)const->Result<empty,JsError>;
private:
JsValue value_;
};
class GPUCommandEncoder {
public:
explicit GPUCommandEncoder(JsValue value):value_(rstd::move(value)){}
explicit GPUCommandEncoder(wasmto::Handle<GPUCommandEncoderTag> value):value_(value.into_value()){}
static auto from_raw(u32 value)->GPUCommandEncoder {return GPUCommandEncoder(JsValue::from_raw(value));}
auto raw()const->u32{return value_.raw();}
auto value()const->const JsValue&{return value_;}
auto into_value()->JsValue{return rstd::move(value_);}
auto begin_render_pass(const GPURenderPassDescriptor& descriptor)const->Result<GPURenderPassEncoder,JsError>;
auto begin_compute_pass(const GPUComputePassDescriptor& descriptor)const->Result<GPUComputePassEncoder,JsError>;
auto copy_buffer_to_buffer(const GPUBuffer& source,u64 sourceOffset,const GPUBuffer& destination,u64 destinationOffset,const Option<u64>& size)const->Result<empty,JsError>;
auto copy_buffer_to_texture(const GPUTexelCopyBufferInfo& source,const GPUTexelCopyTextureInfo& destination,const wasmto::Union<Vec<u32>,GPUExtent3DDict>& copySize)const->Result<empty,JsError>;
auto copy_texture_to_buffer(const GPUTexelCopyTextureInfo& source,const GPUTexelCopyBufferInfo& destination,const wasmto::Union<Vec<u32>,GPUExtent3DDict>& copySize)const->Result<empty,JsError>;
auto copy_texture_to_texture(const GPUTexelCopyTextureInfo& source,const GPUTexelCopyTextureInfo& destination,const wasmto::Union<Vec<u32>,GPUExtent3DDict>& copySize)const->Result<empty,JsError>;
auto clear_buffer(const GPUBuffer& buffer,u64 offset,const Option<u64>& size)const->Result<empty,JsError>;
auto finish(const GPUCommandBufferDescriptor& descriptor)const->Result<GPUCommandBuffer,JsError>;
private:
JsValue value_;
};
class GPURenderPassEncoder {
public:
explicit GPURenderPassEncoder(JsValue value):value_(rstd::move(value)){}
explicit GPURenderPassEncoder(wasmto::Handle<GPURenderPassEncoderTag> value):value_(value.into_value()){}
static auto from_raw(u32 value)->GPURenderPassEncoder {return GPURenderPassEncoder(JsValue::from_raw(value));}
auto raw()const->u32{return value_.raw();}
auto value()const->const JsValue&{return value_;}
auto into_value()->JsValue{return rstd::move(value_);}
auto set_pipeline(const GPURenderPipeline& pipeline)const->Result<empty,JsError>;
auto set_bind_group(u32 index,const Option<GPUBindGroup>& bindGroup,slice<u32> dynamicOffsets)const->Result<empty,JsError>;
auto set_viewport(f32 x,f32 y,f32 width,f32 height,f32 minDepth,f32 maxDepth)const->Result<empty,JsError>;
auto set_scissor_rect(u32 x,u32 y,u32 width,u32 height)const->Result<empty,JsError>;
auto set_blend_constant(const wasmto::Union<Vec<f64>,GPUColorDict>& color)const->Result<empty,JsError>;
auto set_stencil_reference(u32 reference)const->Result<empty,JsError>;
auto set_index_buffer(const GPUBuffer& buffer,GPUIndexFormat indexFormat,u64 offset,const Option<u64>& size)const->Result<empty,JsError>;
auto set_vertex_buffer(u32 slot,const Option<GPUBuffer>& buffer,u64 offset,const Option<u64>& size)const->Result<empty,JsError>;
auto draw(u32 vertexCount,u32 instanceCount,u32 firstVertex,u32 firstInstance)const->Result<empty,JsError>;
auto draw_indexed(u32 indexCount,u32 instanceCount,u32 firstIndex,i32 baseVertex,u32 firstInstance)const->Result<empty,JsError>;
auto draw_indirect(const GPUBuffer& indirectBuffer,u64 indirectOffset)const->Result<empty,JsError>;
auto draw_indexed_indirect(const GPUBuffer& indirectBuffer,u64 indirectOffset)const->Result<empty,JsError>;
auto end()const->Result<empty,JsError>;
private:
JsValue value_;
};
class GPUComputePassEncoder {
public:
explicit GPUComputePassEncoder(JsValue value):value_(rstd::move(value)){}
explicit GPUComputePassEncoder(wasmto::Handle<GPUComputePassEncoderTag> value):value_(value.into_value()){}
static auto from_raw(u32 value)->GPUComputePassEncoder {return GPUComputePassEncoder(JsValue::from_raw(value));}
auto raw()const->u32{return value_.raw();}
auto value()const->const JsValue&{return value_;}
auto into_value()->JsValue{return rstd::move(value_);}
auto set_pipeline(const GPUComputePipeline& pipeline)const->Result<empty,JsError>;
auto set_bind_group(u32 index,const Option<GPUBindGroup>& bindGroup,slice<u32> dynamicOffsets)const->Result<empty,JsError>;
auto dispatch_workgroups(u32 workgroupCountX,u32 workgroupCountY,u32 workgroupCountZ)const->Result<empty,JsError>;
auto dispatch_workgroups_indirect(const GPUBuffer& indirectBuffer,u64 indirectOffset)const->Result<empty,JsError>;
auto end()const->Result<empty,JsError>;
private:
JsValue value_;
};
class GPUError {
public:
explicit GPUError(JsValue value):value_(rstd::move(value)){}
explicit GPUError(wasmto::Handle<GPUErrorTag> value):value_(value.into_value()){}
static auto from_raw(u32 value)->GPUError {return GPUError(JsValue::from_raw(value));}
auto raw()const->u32{return value_.raw();}
auto value()const->const JsValue&{return value_;}
auto into_value()->JsValue{return rstd::move(value_);}
auto message()const->Result<String,JsError>;
private:
JsValue value_;
};
class GPUDeviceLostInfo {
public:
explicit GPUDeviceLostInfo(JsValue value):value_(rstd::move(value)){}
explicit GPUDeviceLostInfo(wasmto::Handle<GPUDeviceLostInfoTag> value):value_(value.into_value()){}
static auto from_raw(u32 value)->GPUDeviceLostInfo {return GPUDeviceLostInfo(JsValue::from_raw(value));}
auto raw()const->u32{return value_.raw();}
auto value()const->const JsValue&{return value_;}
auto into_value()->JsValue{return rstd::move(value_);}
auto reason()const->Result<GPUDeviceLostReason,JsError>;
auto message()const->Result<String,JsError>;
private:
JsValue value_;
};
class GPUBufferUsage {
public:
inline static constexpr u32 MAP_READ=u32(0x0001);
inline static constexpr u32 MAP_WRITE=u32(0x0002);
inline static constexpr u32 COPY_SRC=u32(0x0004);
inline static constexpr u32 COPY_DST=u32(0x0008);
inline static constexpr u32 INDEX=u32(0x0010);
inline static constexpr u32 VERTEX=u32(0x0020);
inline static constexpr u32 UNIFORM=u32(0x0040);
inline static constexpr u32 STORAGE=u32(0x0080);
inline static constexpr u32 INDIRECT=u32(0x0100);
inline static constexpr u32 QUERY_RESOLVE=u32(0x0200);
};
class GPUMapMode {
public:
inline static constexpr u32 READ=u32(0x0001);
inline static constexpr u32 WRITE=u32(0x0002);
};
class GPUTextureUsage {
public:
inline static constexpr u32 COPY_SRC=u32(0x01);
inline static constexpr u32 COPY_DST=u32(0x02);
inline static constexpr u32 TEXTURE_BINDING=u32(0x04);
inline static constexpr u32 STORAGE_BINDING=u32(0x08);
inline static constexpr u32 RENDER_ATTACHMENT=u32(0x10);
};
class GPUShaderStage {
public:
inline static constexpr u32 VERTEX=u32(0x1);
inline static constexpr u32 FRAGMENT=u32(0x2);
inline static constexpr u32 COMPUTE=u32(0x4);
};
class GPUColorWrite {
public:
inline static constexpr u32 RED=u32(0x1);
inline static constexpr u32 GREEN=u32(0x2);
inline static constexpr u32 BLUE=u32(0x4);
inline static constexpr u32 ALPHA=u32(0x8);
inline static constexpr u32 ALL=u32(0xF);
};
class GPURequestAdapterOptions {
public:
auto feature_level(String value)->GPURequestAdapterOptions& {feature_level_=Some(rstd::move(value));return *this;}
auto feature_level(ref<str> value)->GPURequestAdapterOptions& {return feature_level(String::make(value));}
auto feature_level_value()const->const Option<String>& {return feature_level_;}
auto power_preference(GPUPowerPreference value)->GPURequestAdapterOptions& {power_preference_=Some(rstd::move(value));return *this;}
auto power_preference_value()const->const Option<GPUPowerPreference>& {return power_preference_;}
auto force_fallback_adapter(bool value)->GPURequestAdapterOptions& {force_fallback_adapter_=Some(rstd::move(value));return *this;}
auto force_fallback_adapter_value()const->const Option<bool>& {return force_fallback_adapter_;}
auto xr_compatible(bool value)->GPURequestAdapterOptions& {xr_compatible_=Some(rstd::move(value));return *this;}
auto xr_compatible_value()const->const Option<bool>& {return xr_compatible_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(feature_level_.is_some()){
auto encoded_feature_level=wasmto::encode_js_value(*feature_level_);
if(encoded_feature_level.is_err())return Err(rstd::move(encoded_feature_level).unwrap_err());
output.set_property("featureLevel"_str,*encoded_feature_level);
}
if(power_preference_.is_some()){
auto encoded_power_preference=wasmto::encode_js_value(*power_preference_);
if(encoded_power_preference.is_err())return Err(rstd::move(encoded_power_preference).unwrap_err());
output.set_property("powerPreference"_str,*encoded_power_preference);
}
if(force_fallback_adapter_.is_some()){
auto encoded_force_fallback_adapter=wasmto::encode_js_value(*force_fallback_adapter_);
if(encoded_force_fallback_adapter.is_err())return Err(rstd::move(encoded_force_fallback_adapter).unwrap_err());
output.set_property("forceFallbackAdapter"_str,*encoded_force_fallback_adapter);
}
if(xr_compatible_.is_some()){
auto encoded_xr_compatible=wasmto::encode_js_value(*xr_compatible_);
if(encoded_xr_compatible.is_err())return Err(rstd::move(encoded_xr_compatible).unwrap_err());
output.set_property("xrCompatible"_str,*encoded_xr_compatible);
}
return Ok(rstd::move(output));}
private:
Option<String> feature_level_{};
Option<GPUPowerPreference> power_preference_{};
Option<bool> force_fallback_adapter_{};
Option<bool> xr_compatible_{};
};
class GPUQueueDescriptor {
public:
auto label(String value)->GPUQueueDescriptor& {label_=Some(rstd::move(value));return *this;}
auto label(ref<str> value)->GPUQueueDescriptor& {return label(String::make(value));}
auto label_value()const->const Option<String>& {return label_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(label_.is_some()){
auto encoded_label=wasmto::encode_js_value(*label_);
if(encoded_label.is_err())return Err(rstd::move(encoded_label).unwrap_err());
output.set_property("label"_str,*encoded_label);
}
return Ok(rstd::move(output));}
private:
Option<String> label_{};
};
class GPUDeviceDescriptor {
public:
auto label(String value)->GPUDeviceDescriptor& {label_=Some(rstd::move(value));return *this;}
auto label(ref<str> value)->GPUDeviceDescriptor& {return label(String::make(value));}
auto label_value()const->const Option<String>& {return label_;}
using RequiredFeatures=Vec<GPUFeatureName>;
auto required_features(Vec<GPUFeatureName> value)->GPUDeviceDescriptor& {required_features_=Some(rstd::move(value));return *this;}
auto required_features_value()const->const Option<Vec<GPUFeatureName>>& {return required_features_;}
using RequiredLimits=wasmto::Record<wasmto::Union<u64,empty>>;
auto required_limits(wasmto::Record<wasmto::Union<u64,empty>> value)->GPUDeviceDescriptor& {required_limits_=Some(rstd::move(value));return *this;}
auto required_limits_value()const->const Option<wasmto::Record<wasmto::Union<u64,empty>>>& {return required_limits_;}
auto default_queue(GPUQueueDescriptor value)->GPUDeviceDescriptor& {default_queue_=Some(rstd::move(value));return *this;}
auto default_queue_value()const->const Option<GPUQueueDescriptor>& {return default_queue_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(label_.is_some()){
auto encoded_label=wasmto::encode_js_value(*label_);
if(encoded_label.is_err())return Err(rstd::move(encoded_label).unwrap_err());
output.set_property("label"_str,*encoded_label);
}
if(required_features_.is_some()){
auto encoded_required_features=wasmto::encode_js_value(*required_features_);
if(encoded_required_features.is_err())return Err(rstd::move(encoded_required_features).unwrap_err());
output.set_property("requiredFeatures"_str,*encoded_required_features);
}
if(required_limits_.is_some()){
auto encoded_required_limits=wasmto::encode_js_value(*required_limits_);
if(encoded_required_limits.is_err())return Err(rstd::move(encoded_required_limits).unwrap_err());
output.set_property("requiredLimits"_str,*encoded_required_limits);
}
if(default_queue_.is_some()){
auto encoded_default_queue=wasmto::encode_js_value(*default_queue_);
if(encoded_default_queue.is_err())return Err(rstd::move(encoded_default_queue).unwrap_err());
output.set_property("defaultQueue"_str,*encoded_default_queue);
}
return Ok(rstd::move(output));}
private:
Option<String> label_{};
Option<Vec<GPUFeatureName>> required_features_{};
Option<wasmto::Record<wasmto::Union<u64,empty>>> required_limits_{};
Option<GPUQueueDescriptor> default_queue_{};
};
class GPUBufferDescriptor {
public:
auto label(String value)->GPUBufferDescriptor& {label_=Some(rstd::move(value));return *this;}
auto label(ref<str> value)->GPUBufferDescriptor& {return label(String::make(value));}
auto label_value()const->const Option<String>& {return label_;}
auto size(u64 value)->GPUBufferDescriptor& {size_=Some(rstd::move(value));return *this;}
auto size_value()const->const Option<u64>& {return size_;}
auto usage(u32 value)->GPUBufferDescriptor& {usage_=Some(rstd::move(value));return *this;}
auto usage_value()const->const Option<u32>& {return usage_;}
auto mapped_at_creation(bool value)->GPUBufferDescriptor& {mapped_at_creation_=Some(rstd::move(value));return *this;}
auto mapped_at_creation_value()const->const Option<bool>& {return mapped_at_creation_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(label_.is_some()){
auto encoded_label=wasmto::encode_js_value(*label_);
if(encoded_label.is_err())return Err(rstd::move(encoded_label).unwrap_err());
output.set_property("label"_str,*encoded_label);
}
if(size_.is_none())return Err(JsError(JsValue::error("Missing required field GPUBufferDescriptor.size"_str)));
if(size_.is_some()){
auto encoded_size=wasmto::encode_js_value(*size_);
if(encoded_size.is_err())return Err(rstd::move(encoded_size).unwrap_err());
output.set_property("size"_str,*encoded_size);
}
if(usage_.is_none())return Err(JsError(JsValue::error("Missing required field GPUBufferDescriptor.usage"_str)));
if(usage_.is_some()){
auto encoded_usage=wasmto::encode_js_value(*usage_);
if(encoded_usage.is_err())return Err(rstd::move(encoded_usage).unwrap_err());
output.set_property("usage"_str,*encoded_usage);
}
if(mapped_at_creation_.is_some()){
auto encoded_mapped_at_creation=wasmto::encode_js_value(*mapped_at_creation_);
if(encoded_mapped_at_creation.is_err())return Err(rstd::move(encoded_mapped_at_creation).unwrap_err());
output.set_property("mappedAtCreation"_str,*encoded_mapped_at_creation);
}
return Ok(rstd::move(output));}
private:
Option<String> label_{};
Option<u64> size_{};
Option<u32> usage_{};
Option<bool> mapped_at_creation_{};
};
class GPUExtent3DDict {
public:
auto width(u32 value)->GPUExtent3DDict& {width_=Some(rstd::move(value));return *this;}
auto width_value()const->const Option<u32>& {return width_;}
auto height(u32 value)->GPUExtent3DDict& {height_=Some(rstd::move(value));return *this;}
auto height_value()const->const Option<u32>& {return height_;}
auto depth_or_array_layers(u32 value)->GPUExtent3DDict& {depth_or_array_layers_=Some(rstd::move(value));return *this;}
auto depth_or_array_layers_value()const->const Option<u32>& {return depth_or_array_layers_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(width_.is_none())return Err(JsError(JsValue::error("Missing required field GPUExtent3DDict.width"_str)));
if(width_.is_some()){
auto encoded_width=wasmto::encode_js_value(*width_);
if(encoded_width.is_err())return Err(rstd::move(encoded_width).unwrap_err());
output.set_property("width"_str,*encoded_width);
}
if(height_.is_some()){
auto encoded_height=wasmto::encode_js_value(*height_);
if(encoded_height.is_err())return Err(rstd::move(encoded_height).unwrap_err());
output.set_property("height"_str,*encoded_height);
}
if(depth_or_array_layers_.is_some()){
auto encoded_depth_or_array_layers=wasmto::encode_js_value(*depth_or_array_layers_);
if(encoded_depth_or_array_layers.is_err())return Err(rstd::move(encoded_depth_or_array_layers).unwrap_err());
output.set_property("depthOrArrayLayers"_str,*encoded_depth_or_array_layers);
}
return Ok(rstd::move(output));}
private:
Option<u32> width_{};
Option<u32> height_{};
Option<u32> depth_or_array_layers_{};
};
class GPUTextureDescriptor {
public:
auto label(String value)->GPUTextureDescriptor& {label_=Some(rstd::move(value));return *this;}
auto label(ref<str> value)->GPUTextureDescriptor& {return label(String::make(value));}
auto label_value()const->const Option<String>& {return label_;}
using Size=wasmto::Union<Vec<u32>,GPUExtent3DDict>;
auto size(wasmto::Union<Vec<u32>,GPUExtent3DDict> value)->GPUTextureDescriptor& {size_=Some(rstd::move(value));return *this;}
auto size_value()const->const Option<wasmto::Union<Vec<u32>,GPUExtent3DDict>>& {return size_;}
auto mip_level_count(u32 value)->GPUTextureDescriptor& {mip_level_count_=Some(rstd::move(value));return *this;}
auto mip_level_count_value()const->const Option<u32>& {return mip_level_count_;}
auto sample_count(u32 value)->GPUTextureDescriptor& {sample_count_=Some(rstd::move(value));return *this;}
auto sample_count_value()const->const Option<u32>& {return sample_count_;}
auto dimension(GPUTextureDimension value)->GPUTextureDescriptor& {dimension_=Some(rstd::move(value));return *this;}
auto dimension_value()const->const Option<GPUTextureDimension>& {return dimension_;}
auto format(GPUTextureFormat value)->GPUTextureDescriptor& {format_=Some(rstd::move(value));return *this;}
auto format_value()const->const Option<GPUTextureFormat>& {return format_;}
auto usage(u32 value)->GPUTextureDescriptor& {usage_=Some(rstd::move(value));return *this;}
auto usage_value()const->const Option<u32>& {return usage_;}
using ViewFormats=Vec<GPUTextureFormat>;
auto view_formats(Vec<GPUTextureFormat> value)->GPUTextureDescriptor& {view_formats_=Some(rstd::move(value));return *this;}
auto view_formats_value()const->const Option<Vec<GPUTextureFormat>>& {return view_formats_;}
auto texture_binding_view_dimension(GPUTextureViewDimension value)->GPUTextureDescriptor& {texture_binding_view_dimension_=Some(rstd::move(value));return *this;}
auto texture_binding_view_dimension_value()const->const Option<GPUTextureViewDimension>& {return texture_binding_view_dimension_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(label_.is_some()){
auto encoded_label=wasmto::encode_js_value(*label_);
if(encoded_label.is_err())return Err(rstd::move(encoded_label).unwrap_err());
output.set_property("label"_str,*encoded_label);
}
if(size_.is_none())return Err(JsError(JsValue::error("Missing required field GPUTextureDescriptor.size"_str)));
if(size_.is_some()){
auto encoded_size=wasmto::encode_js_value(*size_);
if(encoded_size.is_err())return Err(rstd::move(encoded_size).unwrap_err());
output.set_property("size"_str,*encoded_size);
}
if(mip_level_count_.is_some()){
auto encoded_mip_level_count=wasmto::encode_js_value(*mip_level_count_);
if(encoded_mip_level_count.is_err())return Err(rstd::move(encoded_mip_level_count).unwrap_err());
output.set_property("mipLevelCount"_str,*encoded_mip_level_count);
}
if(sample_count_.is_some()){
auto encoded_sample_count=wasmto::encode_js_value(*sample_count_);
if(encoded_sample_count.is_err())return Err(rstd::move(encoded_sample_count).unwrap_err());
output.set_property("sampleCount"_str,*encoded_sample_count);
}
if(dimension_.is_some()){
auto encoded_dimension=wasmto::encode_js_value(*dimension_);
if(encoded_dimension.is_err())return Err(rstd::move(encoded_dimension).unwrap_err());
output.set_property("dimension"_str,*encoded_dimension);
}
if(format_.is_none())return Err(JsError(JsValue::error("Missing required field GPUTextureDescriptor.format"_str)));
if(format_.is_some()){
auto encoded_format=wasmto::encode_js_value(*format_);
if(encoded_format.is_err())return Err(rstd::move(encoded_format).unwrap_err());
output.set_property("format"_str,*encoded_format);
}
if(usage_.is_none())return Err(JsError(JsValue::error("Missing required field GPUTextureDescriptor.usage"_str)));
if(usage_.is_some()){
auto encoded_usage=wasmto::encode_js_value(*usage_);
if(encoded_usage.is_err())return Err(rstd::move(encoded_usage).unwrap_err());
output.set_property("usage"_str,*encoded_usage);
}
if(view_formats_.is_some()){
auto encoded_view_formats=wasmto::encode_js_value(*view_formats_);
if(encoded_view_formats.is_err())return Err(rstd::move(encoded_view_formats).unwrap_err());
output.set_property("viewFormats"_str,*encoded_view_formats);
}
if(texture_binding_view_dimension_.is_some()){
auto encoded_texture_binding_view_dimension=wasmto::encode_js_value(*texture_binding_view_dimension_);
if(encoded_texture_binding_view_dimension.is_err())return Err(rstd::move(encoded_texture_binding_view_dimension).unwrap_err());
output.set_property("textureBindingViewDimension"_str,*encoded_texture_binding_view_dimension);
}
return Ok(rstd::move(output));}
private:
Option<String> label_{};
Option<wasmto::Union<Vec<u32>,GPUExtent3DDict>> size_{};
Option<u32> mip_level_count_{};
Option<u32> sample_count_{};
Option<GPUTextureDimension> dimension_{};
Option<GPUTextureFormat> format_{};
Option<u32> usage_{};
Option<Vec<GPUTextureFormat>> view_formats_{};
Option<GPUTextureViewDimension> texture_binding_view_dimension_{};
};
class GPUSamplerDescriptor {
public:
auto label(String value)->GPUSamplerDescriptor& {label_=Some(rstd::move(value));return *this;}
auto label(ref<str> value)->GPUSamplerDescriptor& {return label(String::make(value));}
auto label_value()const->const Option<String>& {return label_;}
auto address_mode_u(GPUAddressMode value)->GPUSamplerDescriptor& {address_mode_u_=Some(rstd::move(value));return *this;}
auto address_mode_u_value()const->const Option<GPUAddressMode>& {return address_mode_u_;}
auto address_mode_v(GPUAddressMode value)->GPUSamplerDescriptor& {address_mode_v_=Some(rstd::move(value));return *this;}
auto address_mode_v_value()const->const Option<GPUAddressMode>& {return address_mode_v_;}
auto address_mode_w(GPUAddressMode value)->GPUSamplerDescriptor& {address_mode_w_=Some(rstd::move(value));return *this;}
auto address_mode_w_value()const->const Option<GPUAddressMode>& {return address_mode_w_;}
auto mag_filter(GPUFilterMode value)->GPUSamplerDescriptor& {mag_filter_=Some(rstd::move(value));return *this;}
auto mag_filter_value()const->const Option<GPUFilterMode>& {return mag_filter_;}
auto min_filter(GPUFilterMode value)->GPUSamplerDescriptor& {min_filter_=Some(rstd::move(value));return *this;}
auto min_filter_value()const->const Option<GPUFilterMode>& {return min_filter_;}
auto mipmap_filter(GPUMipmapFilterMode value)->GPUSamplerDescriptor& {mipmap_filter_=Some(rstd::move(value));return *this;}
auto mipmap_filter_value()const->const Option<GPUMipmapFilterMode>& {return mipmap_filter_;}
auto lod_min_clamp(f32 value)->GPUSamplerDescriptor& {lod_min_clamp_=Some(rstd::move(value));return *this;}
auto lod_min_clamp_value()const->const Option<f32>& {return lod_min_clamp_;}
auto lod_max_clamp(f32 value)->GPUSamplerDescriptor& {lod_max_clamp_=Some(rstd::move(value));return *this;}
auto lod_max_clamp_value()const->const Option<f32>& {return lod_max_clamp_;}
auto compare(GPUCompareFunction value)->GPUSamplerDescriptor& {compare_=Some(rstd::move(value));return *this;}
auto compare_value()const->const Option<GPUCompareFunction>& {return compare_;}
auto max_anisotropy(u32 value)->GPUSamplerDescriptor& {max_anisotropy_=Some(rstd::move(value));return *this;}
auto max_anisotropy_value()const->const Option<u32>& {return max_anisotropy_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(label_.is_some()){
auto encoded_label=wasmto::encode_js_value(*label_);
if(encoded_label.is_err())return Err(rstd::move(encoded_label).unwrap_err());
output.set_property("label"_str,*encoded_label);
}
if(address_mode_u_.is_some()){
auto encoded_address_mode_u=wasmto::encode_js_value(*address_mode_u_);
if(encoded_address_mode_u.is_err())return Err(rstd::move(encoded_address_mode_u).unwrap_err());
output.set_property("addressModeU"_str,*encoded_address_mode_u);
}
if(address_mode_v_.is_some()){
auto encoded_address_mode_v=wasmto::encode_js_value(*address_mode_v_);
if(encoded_address_mode_v.is_err())return Err(rstd::move(encoded_address_mode_v).unwrap_err());
output.set_property("addressModeV"_str,*encoded_address_mode_v);
}
if(address_mode_w_.is_some()){
auto encoded_address_mode_w=wasmto::encode_js_value(*address_mode_w_);
if(encoded_address_mode_w.is_err())return Err(rstd::move(encoded_address_mode_w).unwrap_err());
output.set_property("addressModeW"_str,*encoded_address_mode_w);
}
if(mag_filter_.is_some()){
auto encoded_mag_filter=wasmto::encode_js_value(*mag_filter_);
if(encoded_mag_filter.is_err())return Err(rstd::move(encoded_mag_filter).unwrap_err());
output.set_property("magFilter"_str,*encoded_mag_filter);
}
if(min_filter_.is_some()){
auto encoded_min_filter=wasmto::encode_js_value(*min_filter_);
if(encoded_min_filter.is_err())return Err(rstd::move(encoded_min_filter).unwrap_err());
output.set_property("minFilter"_str,*encoded_min_filter);
}
if(mipmap_filter_.is_some()){
auto encoded_mipmap_filter=wasmto::encode_js_value(*mipmap_filter_);
if(encoded_mipmap_filter.is_err())return Err(rstd::move(encoded_mipmap_filter).unwrap_err());
output.set_property("mipmapFilter"_str,*encoded_mipmap_filter);
}
if(lod_min_clamp_.is_some()){
auto encoded_lod_min_clamp=wasmto::encode_js_value(*lod_min_clamp_);
if(encoded_lod_min_clamp.is_err())return Err(rstd::move(encoded_lod_min_clamp).unwrap_err());
output.set_property("lodMinClamp"_str,*encoded_lod_min_clamp);
}
if(lod_max_clamp_.is_some()){
auto encoded_lod_max_clamp=wasmto::encode_js_value(*lod_max_clamp_);
if(encoded_lod_max_clamp.is_err())return Err(rstd::move(encoded_lod_max_clamp).unwrap_err());
output.set_property("lodMaxClamp"_str,*encoded_lod_max_clamp);
}
if(compare_.is_some()){
auto encoded_compare=wasmto::encode_js_value(*compare_);
if(encoded_compare.is_err())return Err(rstd::move(encoded_compare).unwrap_err());
output.set_property("compare"_str,*encoded_compare);
}
if(max_anisotropy_.is_some()){
auto encoded_max_anisotropy=wasmto::encode_js_value(*max_anisotropy_);
if(encoded_max_anisotropy.is_err())return Err(rstd::move(encoded_max_anisotropy).unwrap_err());
output.set_property("maxAnisotropy"_str,*encoded_max_anisotropy);
}
return Ok(rstd::move(output));}
private:
Option<String> label_{};
Option<GPUAddressMode> address_mode_u_{};
Option<GPUAddressMode> address_mode_v_{};
Option<GPUAddressMode> address_mode_w_{};
Option<GPUFilterMode> mag_filter_{};
Option<GPUFilterMode> min_filter_{};
Option<GPUMipmapFilterMode> mipmap_filter_{};
Option<f32> lod_min_clamp_{};
Option<f32> lod_max_clamp_{};
Option<GPUCompareFunction> compare_{};
Option<u32> max_anisotropy_{};
};
class GPUBufferBindingLayout {
public:
auto type(GPUBufferBindingType value)->GPUBufferBindingLayout& {type_=Some(rstd::move(value));return *this;}
auto type_value()const->const Option<GPUBufferBindingType>& {return type_;}
auto has_dynamic_offset(bool value)->GPUBufferBindingLayout& {has_dynamic_offset_=Some(rstd::move(value));return *this;}
auto has_dynamic_offset_value()const->const Option<bool>& {return has_dynamic_offset_;}
auto min_binding_size(u64 value)->GPUBufferBindingLayout& {min_binding_size_=Some(rstd::move(value));return *this;}
auto min_binding_size_value()const->const Option<u64>& {return min_binding_size_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(type_.is_some()){
auto encoded_type=wasmto::encode_js_value(*type_);
if(encoded_type.is_err())return Err(rstd::move(encoded_type).unwrap_err());
output.set_property("type"_str,*encoded_type);
}
if(has_dynamic_offset_.is_some()){
auto encoded_has_dynamic_offset=wasmto::encode_js_value(*has_dynamic_offset_);
if(encoded_has_dynamic_offset.is_err())return Err(rstd::move(encoded_has_dynamic_offset).unwrap_err());
output.set_property("hasDynamicOffset"_str,*encoded_has_dynamic_offset);
}
if(min_binding_size_.is_some()){
auto encoded_min_binding_size=wasmto::encode_js_value(*min_binding_size_);
if(encoded_min_binding_size.is_err())return Err(rstd::move(encoded_min_binding_size).unwrap_err());
output.set_property("minBindingSize"_str,*encoded_min_binding_size);
}
return Ok(rstd::move(output));}
private:
Option<GPUBufferBindingType> type_{};
Option<bool> has_dynamic_offset_{};
Option<u64> min_binding_size_{};
};
class GPUSamplerBindingLayout {
public:
auto type(GPUSamplerBindingType value)->GPUSamplerBindingLayout& {type_=Some(rstd::move(value));return *this;}
auto type_value()const->const Option<GPUSamplerBindingType>& {return type_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(type_.is_some()){
auto encoded_type=wasmto::encode_js_value(*type_);
if(encoded_type.is_err())return Err(rstd::move(encoded_type).unwrap_err());
output.set_property("type"_str,*encoded_type);
}
return Ok(rstd::move(output));}
private:
Option<GPUSamplerBindingType> type_{};
};
class GPUTextureBindingLayout {
public:
auto sample_type(GPUTextureSampleType value)->GPUTextureBindingLayout& {sample_type_=Some(rstd::move(value));return *this;}
auto sample_type_value()const->const Option<GPUTextureSampleType>& {return sample_type_;}
auto view_dimension(GPUTextureViewDimension value)->GPUTextureBindingLayout& {view_dimension_=Some(rstd::move(value));return *this;}
auto view_dimension_value()const->const Option<GPUTextureViewDimension>& {return view_dimension_;}
auto multisampled(bool value)->GPUTextureBindingLayout& {multisampled_=Some(rstd::move(value));return *this;}
auto multisampled_value()const->const Option<bool>& {return multisampled_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(sample_type_.is_some()){
auto encoded_sample_type=wasmto::encode_js_value(*sample_type_);
if(encoded_sample_type.is_err())return Err(rstd::move(encoded_sample_type).unwrap_err());
output.set_property("sampleType"_str,*encoded_sample_type);
}
if(view_dimension_.is_some()){
auto encoded_view_dimension=wasmto::encode_js_value(*view_dimension_);
if(encoded_view_dimension.is_err())return Err(rstd::move(encoded_view_dimension).unwrap_err());
output.set_property("viewDimension"_str,*encoded_view_dimension);
}
if(multisampled_.is_some()){
auto encoded_multisampled=wasmto::encode_js_value(*multisampled_);
if(encoded_multisampled.is_err())return Err(rstd::move(encoded_multisampled).unwrap_err());
output.set_property("multisampled"_str,*encoded_multisampled);
}
return Ok(rstd::move(output));}
private:
Option<GPUTextureSampleType> sample_type_{};
Option<GPUTextureViewDimension> view_dimension_{};
Option<bool> multisampled_{};
};
class GPUStorageTextureBindingLayout {
public:
auto access(GPUStorageTextureAccess value)->GPUStorageTextureBindingLayout& {access_=Some(rstd::move(value));return *this;}
auto access_value()const->const Option<GPUStorageTextureAccess>& {return access_;}
auto format(GPUTextureFormat value)->GPUStorageTextureBindingLayout& {format_=Some(rstd::move(value));return *this;}
auto format_value()const->const Option<GPUTextureFormat>& {return format_;}
auto view_dimension(GPUTextureViewDimension value)->GPUStorageTextureBindingLayout& {view_dimension_=Some(rstd::move(value));return *this;}
auto view_dimension_value()const->const Option<GPUTextureViewDimension>& {return view_dimension_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(access_.is_some()){
auto encoded_access=wasmto::encode_js_value(*access_);
if(encoded_access.is_err())return Err(rstd::move(encoded_access).unwrap_err());
output.set_property("access"_str,*encoded_access);
}
if(format_.is_none())return Err(JsError(JsValue::error("Missing required field GPUStorageTextureBindingLayout.format"_str)));
if(format_.is_some()){
auto encoded_format=wasmto::encode_js_value(*format_);
if(encoded_format.is_err())return Err(rstd::move(encoded_format).unwrap_err());
output.set_property("format"_str,*encoded_format);
}
if(view_dimension_.is_some()){
auto encoded_view_dimension=wasmto::encode_js_value(*view_dimension_);
if(encoded_view_dimension.is_err())return Err(rstd::move(encoded_view_dimension).unwrap_err());
output.set_property("viewDimension"_str,*encoded_view_dimension);
}
return Ok(rstd::move(output));}
private:
Option<GPUStorageTextureAccess> access_{};
Option<GPUTextureFormat> format_{};
Option<GPUTextureViewDimension> view_dimension_{};
};
class GPUExternalTextureBindingLayout {
public:
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
return Ok(rstd::move(output));}
private:
};
class GPUBindGroupLayoutEntry {
public:
auto binding(u32 value)->GPUBindGroupLayoutEntry& {binding_=Some(rstd::move(value));return *this;}
auto binding_value()const->const Option<u32>& {return binding_;}
auto visibility(u32 value)->GPUBindGroupLayoutEntry& {visibility_=Some(rstd::move(value));return *this;}
auto visibility_value()const->const Option<u32>& {return visibility_;}
auto buffer(GPUBufferBindingLayout value)->GPUBindGroupLayoutEntry& {buffer_=Some(rstd::move(value));return *this;}
auto buffer_value()const->const Option<GPUBufferBindingLayout>& {return buffer_;}
auto sampler(GPUSamplerBindingLayout value)->GPUBindGroupLayoutEntry& {sampler_=Some(rstd::move(value));return *this;}
auto sampler_value()const->const Option<GPUSamplerBindingLayout>& {return sampler_;}
auto texture(GPUTextureBindingLayout value)->GPUBindGroupLayoutEntry& {texture_=Some(rstd::move(value));return *this;}
auto texture_value()const->const Option<GPUTextureBindingLayout>& {return texture_;}
auto storage_texture(GPUStorageTextureBindingLayout value)->GPUBindGroupLayoutEntry& {storage_texture_=Some(rstd::move(value));return *this;}
auto storage_texture_value()const->const Option<GPUStorageTextureBindingLayout>& {return storage_texture_;}
auto external_texture(GPUExternalTextureBindingLayout value)->GPUBindGroupLayoutEntry& {external_texture_=Some(rstd::move(value));return *this;}
auto external_texture_value()const->const Option<GPUExternalTextureBindingLayout>& {return external_texture_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(binding_.is_none())return Err(JsError(JsValue::error("Missing required field GPUBindGroupLayoutEntry.binding"_str)));
if(binding_.is_some()){
auto encoded_binding=wasmto::encode_js_value(*binding_);
if(encoded_binding.is_err())return Err(rstd::move(encoded_binding).unwrap_err());
output.set_property("binding"_str,*encoded_binding);
}
if(visibility_.is_none())return Err(JsError(JsValue::error("Missing required field GPUBindGroupLayoutEntry.visibility"_str)));
if(visibility_.is_some()){
auto encoded_visibility=wasmto::encode_js_value(*visibility_);
if(encoded_visibility.is_err())return Err(rstd::move(encoded_visibility).unwrap_err());
output.set_property("visibility"_str,*encoded_visibility);
}
if(buffer_.is_some()){
auto encoded_buffer=wasmto::encode_js_value(*buffer_);
if(encoded_buffer.is_err())return Err(rstd::move(encoded_buffer).unwrap_err());
output.set_property("buffer"_str,*encoded_buffer);
}
if(sampler_.is_some()){
auto encoded_sampler=wasmto::encode_js_value(*sampler_);
if(encoded_sampler.is_err())return Err(rstd::move(encoded_sampler).unwrap_err());
output.set_property("sampler"_str,*encoded_sampler);
}
if(texture_.is_some()){
auto encoded_texture=wasmto::encode_js_value(*texture_);
if(encoded_texture.is_err())return Err(rstd::move(encoded_texture).unwrap_err());
output.set_property("texture"_str,*encoded_texture);
}
if(storage_texture_.is_some()){
auto encoded_storage_texture=wasmto::encode_js_value(*storage_texture_);
if(encoded_storage_texture.is_err())return Err(rstd::move(encoded_storage_texture).unwrap_err());
output.set_property("storageTexture"_str,*encoded_storage_texture);
}
if(external_texture_.is_some()){
auto encoded_external_texture=wasmto::encode_js_value(*external_texture_);
if(encoded_external_texture.is_err())return Err(rstd::move(encoded_external_texture).unwrap_err());
output.set_property("externalTexture"_str,*encoded_external_texture);
}
return Ok(rstd::move(output));}
private:
Option<u32> binding_{};
Option<u32> visibility_{};
Option<GPUBufferBindingLayout> buffer_{};
Option<GPUSamplerBindingLayout> sampler_{};
Option<GPUTextureBindingLayout> texture_{};
Option<GPUStorageTextureBindingLayout> storage_texture_{};
Option<GPUExternalTextureBindingLayout> external_texture_{};
};
class GPUBindGroupLayoutDescriptor {
public:
auto label(String value)->GPUBindGroupLayoutDescriptor& {label_=Some(rstd::move(value));return *this;}
auto label(ref<str> value)->GPUBindGroupLayoutDescriptor& {return label(String::make(value));}
auto label_value()const->const Option<String>& {return label_;}
using Entries=Vec<GPUBindGroupLayoutEntry>;
auto entries(Vec<GPUBindGroupLayoutEntry> value)->GPUBindGroupLayoutDescriptor& {entries_=Some(rstd::move(value));return *this;}
auto entries_value()const->const Option<Vec<GPUBindGroupLayoutEntry>>& {return entries_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(label_.is_some()){
auto encoded_label=wasmto::encode_js_value(*label_);
if(encoded_label.is_err())return Err(rstd::move(encoded_label).unwrap_err());
output.set_property("label"_str,*encoded_label);
}
if(entries_.is_none())return Err(JsError(JsValue::error("Missing required field GPUBindGroupLayoutDescriptor.entries"_str)));
if(entries_.is_some()){
auto encoded_entries=wasmto::encode_js_value(*entries_);
if(encoded_entries.is_err())return Err(rstd::move(encoded_entries).unwrap_err());
output.set_property("entries"_str,*encoded_entries);
}
return Ok(rstd::move(output));}
private:
Option<String> label_{};
Option<Vec<GPUBindGroupLayoutEntry>> entries_{};
};
class GPUPipelineLayoutDescriptor {
public:
auto label(String value)->GPUPipelineLayoutDescriptor& {label_=Some(rstd::move(value));return *this;}
auto label(ref<str> value)->GPUPipelineLayoutDescriptor& {return label(String::make(value));}
auto label_value()const->const Option<String>& {return label_;}
using BindGroupLayouts=Vec<Option<GPUBindGroupLayout>>;
auto bind_group_layouts(Vec<Option<GPUBindGroupLayout>> value)->GPUPipelineLayoutDescriptor& {bind_group_layouts_=Some(rstd::move(value));return *this;}
auto bind_group_layouts_value()const->const Option<Vec<Option<GPUBindGroupLayout>>>& {return bind_group_layouts_;}
auto immediate_size(u32 value)->GPUPipelineLayoutDescriptor& {immediate_size_=Some(rstd::move(value));return *this;}
auto immediate_size_value()const->const Option<u32>& {return immediate_size_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(label_.is_some()){
auto encoded_label=wasmto::encode_js_value(*label_);
if(encoded_label.is_err())return Err(rstd::move(encoded_label).unwrap_err());
output.set_property("label"_str,*encoded_label);
}
if(bind_group_layouts_.is_none())return Err(JsError(JsValue::error("Missing required field GPUPipelineLayoutDescriptor.bindGroupLayouts"_str)));
if(bind_group_layouts_.is_some()){
auto encoded_bind_group_layouts=wasmto::encode_js_value(*bind_group_layouts_);
if(encoded_bind_group_layouts.is_err())return Err(rstd::move(encoded_bind_group_layouts).unwrap_err());
output.set_property("bindGroupLayouts"_str,*encoded_bind_group_layouts);
}
if(immediate_size_.is_some()){
auto encoded_immediate_size=wasmto::encode_js_value(*immediate_size_);
if(encoded_immediate_size.is_err())return Err(rstd::move(encoded_immediate_size).unwrap_err());
output.set_property("immediateSize"_str,*encoded_immediate_size);
}
return Ok(rstd::move(output));}
private:
Option<String> label_{};
Option<Vec<Option<GPUBindGroupLayout>>> bind_group_layouts_{};
Option<u32> immediate_size_{};
};
class GPUShaderModuleCompilationHint {
public:
auto entry_point(String value)->GPUShaderModuleCompilationHint& {entry_point_=Some(rstd::move(value));return *this;}
auto entry_point(ref<str> value)->GPUShaderModuleCompilationHint& {return entry_point(String::make(value));}
auto entry_point_value()const->const Option<String>& {return entry_point_;}
using Layout=wasmto::Union<GPUPipelineLayout,GPUAutoLayoutMode>;
auto layout(wasmto::Union<GPUPipelineLayout,GPUAutoLayoutMode> value)->GPUShaderModuleCompilationHint& {layout_=Some(rstd::move(value));return *this;}
auto layout_value()const->const Option<wasmto::Union<GPUPipelineLayout,GPUAutoLayoutMode>>& {return layout_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(entry_point_.is_none())return Err(JsError(JsValue::error("Missing required field GPUShaderModuleCompilationHint.entryPoint"_str)));
if(entry_point_.is_some()){
auto encoded_entry_point=wasmto::encode_js_value(*entry_point_);
if(encoded_entry_point.is_err())return Err(rstd::move(encoded_entry_point).unwrap_err());
output.set_property("entryPoint"_str,*encoded_entry_point);
}
if(layout_.is_some()){
auto encoded_layout=wasmto::encode_js_value(*layout_);
if(encoded_layout.is_err())return Err(rstd::move(encoded_layout).unwrap_err());
output.set_property("layout"_str,*encoded_layout);
}
return Ok(rstd::move(output));}
private:
Option<String> entry_point_{};
Option<wasmto::Union<GPUPipelineLayout,GPUAutoLayoutMode>> layout_{};
};
class GPUShaderModuleDescriptor {
public:
auto label(String value)->GPUShaderModuleDescriptor& {label_=Some(rstd::move(value));return *this;}
auto label(ref<str> value)->GPUShaderModuleDescriptor& {return label(String::make(value));}
auto label_value()const->const Option<String>& {return label_;}
auto code(String value)->GPUShaderModuleDescriptor& {code_=Some(rstd::move(value));return *this;}
auto code(ref<str> value)->GPUShaderModuleDescriptor& {return code(String::make(value));}
auto code_value()const->const Option<String>& {return code_;}
using CompilationHints=Vec<GPUShaderModuleCompilationHint>;
auto compilation_hints(Vec<GPUShaderModuleCompilationHint> value)->GPUShaderModuleDescriptor& {compilation_hints_=Some(rstd::move(value));return *this;}
auto compilation_hints_value()const->const Option<Vec<GPUShaderModuleCompilationHint>>& {return compilation_hints_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(label_.is_some()){
auto encoded_label=wasmto::encode_js_value(*label_);
if(encoded_label.is_err())return Err(rstd::move(encoded_label).unwrap_err());
output.set_property("label"_str,*encoded_label);
}
if(code_.is_none())return Err(JsError(JsValue::error("Missing required field GPUShaderModuleDescriptor.code"_str)));
if(code_.is_some()){
auto encoded_code=wasmto::encode_js_value(*code_);
if(encoded_code.is_err())return Err(rstd::move(encoded_code).unwrap_err());
output.set_property("code"_str,*encoded_code);
}
if(compilation_hints_.is_some()){
auto encoded_compilation_hints=wasmto::encode_js_value(*compilation_hints_);
if(encoded_compilation_hints.is_err())return Err(rstd::move(encoded_compilation_hints).unwrap_err());
output.set_property("compilationHints"_str,*encoded_compilation_hints);
}
return Ok(rstd::move(output));}
private:
Option<String> label_{};
Option<String> code_{};
Option<Vec<GPUShaderModuleCompilationHint>> compilation_hints_{};
};
class GPUVertexAttribute {
public:
auto format(GPUVertexFormat value)->GPUVertexAttribute& {format_=Some(rstd::move(value));return *this;}
auto format_value()const->const Option<GPUVertexFormat>& {return format_;}
auto offset(u64 value)->GPUVertexAttribute& {offset_=Some(rstd::move(value));return *this;}
auto offset_value()const->const Option<u64>& {return offset_;}
auto shader_location(u32 value)->GPUVertexAttribute& {shader_location_=Some(rstd::move(value));return *this;}
auto shader_location_value()const->const Option<u32>& {return shader_location_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(format_.is_none())return Err(JsError(JsValue::error("Missing required field GPUVertexAttribute.format"_str)));
if(format_.is_some()){
auto encoded_format=wasmto::encode_js_value(*format_);
if(encoded_format.is_err())return Err(rstd::move(encoded_format).unwrap_err());
output.set_property("format"_str,*encoded_format);
}
if(offset_.is_none())return Err(JsError(JsValue::error("Missing required field GPUVertexAttribute.offset"_str)));
if(offset_.is_some()){
auto encoded_offset=wasmto::encode_js_value(*offset_);
if(encoded_offset.is_err())return Err(rstd::move(encoded_offset).unwrap_err());
output.set_property("offset"_str,*encoded_offset);
}
if(shader_location_.is_none())return Err(JsError(JsValue::error("Missing required field GPUVertexAttribute.shaderLocation"_str)));
if(shader_location_.is_some()){
auto encoded_shader_location=wasmto::encode_js_value(*shader_location_);
if(encoded_shader_location.is_err())return Err(rstd::move(encoded_shader_location).unwrap_err());
output.set_property("shaderLocation"_str,*encoded_shader_location);
}
return Ok(rstd::move(output));}
private:
Option<GPUVertexFormat> format_{};
Option<u64> offset_{};
Option<u32> shader_location_{};
};
class GPUVertexBufferLayout {
public:
auto array_stride(u64 value)->GPUVertexBufferLayout& {array_stride_=Some(rstd::move(value));return *this;}
auto array_stride_value()const->const Option<u64>& {return array_stride_;}
auto step_mode(GPUVertexStepMode value)->GPUVertexBufferLayout& {step_mode_=Some(rstd::move(value));return *this;}
auto step_mode_value()const->const Option<GPUVertexStepMode>& {return step_mode_;}
using Attributes=Vec<GPUVertexAttribute>;
auto attributes(Vec<GPUVertexAttribute> value)->GPUVertexBufferLayout& {attributes_=Some(rstd::move(value));return *this;}
auto attributes_value()const->const Option<Vec<GPUVertexAttribute>>& {return attributes_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(array_stride_.is_none())return Err(JsError(JsValue::error("Missing required field GPUVertexBufferLayout.arrayStride"_str)));
if(array_stride_.is_some()){
auto encoded_array_stride=wasmto::encode_js_value(*array_stride_);
if(encoded_array_stride.is_err())return Err(rstd::move(encoded_array_stride).unwrap_err());
output.set_property("arrayStride"_str,*encoded_array_stride);
}
if(step_mode_.is_some()){
auto encoded_step_mode=wasmto::encode_js_value(*step_mode_);
if(encoded_step_mode.is_err())return Err(rstd::move(encoded_step_mode).unwrap_err());
output.set_property("stepMode"_str,*encoded_step_mode);
}
if(attributes_.is_none())return Err(JsError(JsValue::error("Missing required field GPUVertexBufferLayout.attributes"_str)));
if(attributes_.is_some()){
auto encoded_attributes=wasmto::encode_js_value(*attributes_);
if(encoded_attributes.is_err())return Err(rstd::move(encoded_attributes).unwrap_err());
output.set_property("attributes"_str,*encoded_attributes);
}
return Ok(rstd::move(output));}
private:
Option<u64> array_stride_{};
Option<GPUVertexStepMode> step_mode_{};
Option<Vec<GPUVertexAttribute>> attributes_{};
};
class GPUVertexState {
public:
auto module(GPUShaderModule value)->GPUVertexState& {module_=Some(rstd::move(value));return *this;}
auto module_value()const->const Option<GPUShaderModule>& {return module_;}
auto entry_point(String value)->GPUVertexState& {entry_point_=Some(rstd::move(value));return *this;}
auto entry_point(ref<str> value)->GPUVertexState& {return entry_point(String::make(value));}
auto entry_point_value()const->const Option<String>& {return entry_point_;}
using Constants=wasmto::Record<f64>;
auto constants(wasmto::Record<f64> value)->GPUVertexState& {constants_=Some(rstd::move(value));return *this;}
auto constants_value()const->const Option<wasmto::Record<f64>>& {return constants_;}
using Buffers=Vec<Option<GPUVertexBufferLayout>>;
auto buffers(Vec<Option<GPUVertexBufferLayout>> value)->GPUVertexState& {buffers_=Some(rstd::move(value));return *this;}
auto buffers_value()const->const Option<Vec<Option<GPUVertexBufferLayout>>>& {return buffers_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(module_.is_none())return Err(JsError(JsValue::error("Missing required field GPUVertexState.module"_str)));
if(module_.is_some()){
auto encoded_module=wasmto::encode_js_value(*module_);
if(encoded_module.is_err())return Err(rstd::move(encoded_module).unwrap_err());
output.set_property("module"_str,*encoded_module);
}
if(entry_point_.is_some()){
auto encoded_entry_point=wasmto::encode_js_value(*entry_point_);
if(encoded_entry_point.is_err())return Err(rstd::move(encoded_entry_point).unwrap_err());
output.set_property("entryPoint"_str,*encoded_entry_point);
}
if(constants_.is_some()){
auto encoded_constants=wasmto::encode_js_value(*constants_);
if(encoded_constants.is_err())return Err(rstd::move(encoded_constants).unwrap_err());
output.set_property("constants"_str,*encoded_constants);
}
if(buffers_.is_some()){
auto encoded_buffers=wasmto::encode_js_value(*buffers_);
if(encoded_buffers.is_err())return Err(rstd::move(encoded_buffers).unwrap_err());
output.set_property("buffers"_str,*encoded_buffers);
}
return Ok(rstd::move(output));}
private:
Option<GPUShaderModule> module_{};
Option<String> entry_point_{};
Option<wasmto::Record<f64>> constants_{};
Option<Vec<Option<GPUVertexBufferLayout>>> buffers_{};
};
class GPUPrimitiveState {
public:
auto topology(GPUPrimitiveTopology value)->GPUPrimitiveState& {topology_=Some(rstd::move(value));return *this;}
auto topology_value()const->const Option<GPUPrimitiveTopology>& {return topology_;}
auto strip_index_format(GPUIndexFormat value)->GPUPrimitiveState& {strip_index_format_=Some(rstd::move(value));return *this;}
auto strip_index_format_value()const->const Option<GPUIndexFormat>& {return strip_index_format_;}
auto front_face(GPUFrontFace value)->GPUPrimitiveState& {front_face_=Some(rstd::move(value));return *this;}
auto front_face_value()const->const Option<GPUFrontFace>& {return front_face_;}
auto cull_mode(GPUCullMode value)->GPUPrimitiveState& {cull_mode_=Some(rstd::move(value));return *this;}
auto cull_mode_value()const->const Option<GPUCullMode>& {return cull_mode_;}
auto unclipped_depth(bool value)->GPUPrimitiveState& {unclipped_depth_=Some(rstd::move(value));return *this;}
auto unclipped_depth_value()const->const Option<bool>& {return unclipped_depth_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(topology_.is_some()){
auto encoded_topology=wasmto::encode_js_value(*topology_);
if(encoded_topology.is_err())return Err(rstd::move(encoded_topology).unwrap_err());
output.set_property("topology"_str,*encoded_topology);
}
if(strip_index_format_.is_some()){
auto encoded_strip_index_format=wasmto::encode_js_value(*strip_index_format_);
if(encoded_strip_index_format.is_err())return Err(rstd::move(encoded_strip_index_format).unwrap_err());
output.set_property("stripIndexFormat"_str,*encoded_strip_index_format);
}
if(front_face_.is_some()){
auto encoded_front_face=wasmto::encode_js_value(*front_face_);
if(encoded_front_face.is_err())return Err(rstd::move(encoded_front_face).unwrap_err());
output.set_property("frontFace"_str,*encoded_front_face);
}
if(cull_mode_.is_some()){
auto encoded_cull_mode=wasmto::encode_js_value(*cull_mode_);
if(encoded_cull_mode.is_err())return Err(rstd::move(encoded_cull_mode).unwrap_err());
output.set_property("cullMode"_str,*encoded_cull_mode);
}
if(unclipped_depth_.is_some()){
auto encoded_unclipped_depth=wasmto::encode_js_value(*unclipped_depth_);
if(encoded_unclipped_depth.is_err())return Err(rstd::move(encoded_unclipped_depth).unwrap_err());
output.set_property("unclippedDepth"_str,*encoded_unclipped_depth);
}
return Ok(rstd::move(output));}
private:
Option<GPUPrimitiveTopology> topology_{};
Option<GPUIndexFormat> strip_index_format_{};
Option<GPUFrontFace> front_face_{};
Option<GPUCullMode> cull_mode_{};
Option<bool> unclipped_depth_{};
};
class GPUStencilFaceState {
public:
auto compare(GPUCompareFunction value)->GPUStencilFaceState& {compare_=Some(rstd::move(value));return *this;}
auto compare_value()const->const Option<GPUCompareFunction>& {return compare_;}
auto fail_op(GPUStencilOperation value)->GPUStencilFaceState& {fail_op_=Some(rstd::move(value));return *this;}
auto fail_op_value()const->const Option<GPUStencilOperation>& {return fail_op_;}
auto depth_fail_op(GPUStencilOperation value)->GPUStencilFaceState& {depth_fail_op_=Some(rstd::move(value));return *this;}
auto depth_fail_op_value()const->const Option<GPUStencilOperation>& {return depth_fail_op_;}
auto pass_op(GPUStencilOperation value)->GPUStencilFaceState& {pass_op_=Some(rstd::move(value));return *this;}
auto pass_op_value()const->const Option<GPUStencilOperation>& {return pass_op_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(compare_.is_some()){
auto encoded_compare=wasmto::encode_js_value(*compare_);
if(encoded_compare.is_err())return Err(rstd::move(encoded_compare).unwrap_err());
output.set_property("compare"_str,*encoded_compare);
}
if(fail_op_.is_some()){
auto encoded_fail_op=wasmto::encode_js_value(*fail_op_);
if(encoded_fail_op.is_err())return Err(rstd::move(encoded_fail_op).unwrap_err());
output.set_property("failOp"_str,*encoded_fail_op);
}
if(depth_fail_op_.is_some()){
auto encoded_depth_fail_op=wasmto::encode_js_value(*depth_fail_op_);
if(encoded_depth_fail_op.is_err())return Err(rstd::move(encoded_depth_fail_op).unwrap_err());
output.set_property("depthFailOp"_str,*encoded_depth_fail_op);
}
if(pass_op_.is_some()){
auto encoded_pass_op=wasmto::encode_js_value(*pass_op_);
if(encoded_pass_op.is_err())return Err(rstd::move(encoded_pass_op).unwrap_err());
output.set_property("passOp"_str,*encoded_pass_op);
}
return Ok(rstd::move(output));}
private:
Option<GPUCompareFunction> compare_{};
Option<GPUStencilOperation> fail_op_{};
Option<GPUStencilOperation> depth_fail_op_{};
Option<GPUStencilOperation> pass_op_{};
};
class GPUDepthStencilState {
public:
auto format(GPUTextureFormat value)->GPUDepthStencilState& {format_=Some(rstd::move(value));return *this;}
auto format_value()const->const Option<GPUTextureFormat>& {return format_;}
auto depth_write_enabled(bool value)->GPUDepthStencilState& {depth_write_enabled_=Some(rstd::move(value));return *this;}
auto depth_write_enabled_value()const->const Option<bool>& {return depth_write_enabled_;}
auto depth_compare(GPUCompareFunction value)->GPUDepthStencilState& {depth_compare_=Some(rstd::move(value));return *this;}
auto depth_compare_value()const->const Option<GPUCompareFunction>& {return depth_compare_;}
auto stencil_front(GPUStencilFaceState value)->GPUDepthStencilState& {stencil_front_=Some(rstd::move(value));return *this;}
auto stencil_front_value()const->const Option<GPUStencilFaceState>& {return stencil_front_;}
auto stencil_back(GPUStencilFaceState value)->GPUDepthStencilState& {stencil_back_=Some(rstd::move(value));return *this;}
auto stencil_back_value()const->const Option<GPUStencilFaceState>& {return stencil_back_;}
auto stencil_read_mask(u32 value)->GPUDepthStencilState& {stencil_read_mask_=Some(rstd::move(value));return *this;}
auto stencil_read_mask_value()const->const Option<u32>& {return stencil_read_mask_;}
auto stencil_write_mask(u32 value)->GPUDepthStencilState& {stencil_write_mask_=Some(rstd::move(value));return *this;}
auto stencil_write_mask_value()const->const Option<u32>& {return stencil_write_mask_;}
auto depth_bias(i32 value)->GPUDepthStencilState& {depth_bias_=Some(rstd::move(value));return *this;}
auto depth_bias_value()const->const Option<i32>& {return depth_bias_;}
auto depth_bias_slope_scale(f32 value)->GPUDepthStencilState& {depth_bias_slope_scale_=Some(rstd::move(value));return *this;}
auto depth_bias_slope_scale_value()const->const Option<f32>& {return depth_bias_slope_scale_;}
auto depth_bias_clamp(f32 value)->GPUDepthStencilState& {depth_bias_clamp_=Some(rstd::move(value));return *this;}
auto depth_bias_clamp_value()const->const Option<f32>& {return depth_bias_clamp_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(format_.is_none())return Err(JsError(JsValue::error("Missing required field GPUDepthStencilState.format"_str)));
if(format_.is_some()){
auto encoded_format=wasmto::encode_js_value(*format_);
if(encoded_format.is_err())return Err(rstd::move(encoded_format).unwrap_err());
output.set_property("format"_str,*encoded_format);
}
if(depth_write_enabled_.is_some()){
auto encoded_depth_write_enabled=wasmto::encode_js_value(*depth_write_enabled_);
if(encoded_depth_write_enabled.is_err())return Err(rstd::move(encoded_depth_write_enabled).unwrap_err());
output.set_property("depthWriteEnabled"_str,*encoded_depth_write_enabled);
}
if(depth_compare_.is_some()){
auto encoded_depth_compare=wasmto::encode_js_value(*depth_compare_);
if(encoded_depth_compare.is_err())return Err(rstd::move(encoded_depth_compare).unwrap_err());
output.set_property("depthCompare"_str,*encoded_depth_compare);
}
if(stencil_front_.is_some()){
auto encoded_stencil_front=wasmto::encode_js_value(*stencil_front_);
if(encoded_stencil_front.is_err())return Err(rstd::move(encoded_stencil_front).unwrap_err());
output.set_property("stencilFront"_str,*encoded_stencil_front);
}
if(stencil_back_.is_some()){
auto encoded_stencil_back=wasmto::encode_js_value(*stencil_back_);
if(encoded_stencil_back.is_err())return Err(rstd::move(encoded_stencil_back).unwrap_err());
output.set_property("stencilBack"_str,*encoded_stencil_back);
}
if(stencil_read_mask_.is_some()){
auto encoded_stencil_read_mask=wasmto::encode_js_value(*stencil_read_mask_);
if(encoded_stencil_read_mask.is_err())return Err(rstd::move(encoded_stencil_read_mask).unwrap_err());
output.set_property("stencilReadMask"_str,*encoded_stencil_read_mask);
}
if(stencil_write_mask_.is_some()){
auto encoded_stencil_write_mask=wasmto::encode_js_value(*stencil_write_mask_);
if(encoded_stencil_write_mask.is_err())return Err(rstd::move(encoded_stencil_write_mask).unwrap_err());
output.set_property("stencilWriteMask"_str,*encoded_stencil_write_mask);
}
if(depth_bias_.is_some()){
auto encoded_depth_bias=wasmto::encode_js_value(*depth_bias_);
if(encoded_depth_bias.is_err())return Err(rstd::move(encoded_depth_bias).unwrap_err());
output.set_property("depthBias"_str,*encoded_depth_bias);
}
if(depth_bias_slope_scale_.is_some()){
auto encoded_depth_bias_slope_scale=wasmto::encode_js_value(*depth_bias_slope_scale_);
if(encoded_depth_bias_slope_scale.is_err())return Err(rstd::move(encoded_depth_bias_slope_scale).unwrap_err());
output.set_property("depthBiasSlopeScale"_str,*encoded_depth_bias_slope_scale);
}
if(depth_bias_clamp_.is_some()){
auto encoded_depth_bias_clamp=wasmto::encode_js_value(*depth_bias_clamp_);
if(encoded_depth_bias_clamp.is_err())return Err(rstd::move(encoded_depth_bias_clamp).unwrap_err());
output.set_property("depthBiasClamp"_str,*encoded_depth_bias_clamp);
}
return Ok(rstd::move(output));}
private:
Option<GPUTextureFormat> format_{};
Option<bool> depth_write_enabled_{};
Option<GPUCompareFunction> depth_compare_{};
Option<GPUStencilFaceState> stencil_front_{};
Option<GPUStencilFaceState> stencil_back_{};
Option<u32> stencil_read_mask_{};
Option<u32> stencil_write_mask_{};
Option<i32> depth_bias_{};
Option<f32> depth_bias_slope_scale_{};
Option<f32> depth_bias_clamp_{};
};
class GPUMultisampleState {
public:
auto count(u32 value)->GPUMultisampleState& {count_=Some(rstd::move(value));return *this;}
auto count_value()const->const Option<u32>& {return count_;}
auto mask(u32 value)->GPUMultisampleState& {mask_=Some(rstd::move(value));return *this;}
auto mask_value()const->const Option<u32>& {return mask_;}
auto alpha_to_coverage_enabled(bool value)->GPUMultisampleState& {alpha_to_coverage_enabled_=Some(rstd::move(value));return *this;}
auto alpha_to_coverage_enabled_value()const->const Option<bool>& {return alpha_to_coverage_enabled_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(count_.is_some()){
auto encoded_count=wasmto::encode_js_value(*count_);
if(encoded_count.is_err())return Err(rstd::move(encoded_count).unwrap_err());
output.set_property("count"_str,*encoded_count);
}
if(mask_.is_some()){
auto encoded_mask=wasmto::encode_js_value(*mask_);
if(encoded_mask.is_err())return Err(rstd::move(encoded_mask).unwrap_err());
output.set_property("mask"_str,*encoded_mask);
}
if(alpha_to_coverage_enabled_.is_some()){
auto encoded_alpha_to_coverage_enabled=wasmto::encode_js_value(*alpha_to_coverage_enabled_);
if(encoded_alpha_to_coverage_enabled.is_err())return Err(rstd::move(encoded_alpha_to_coverage_enabled).unwrap_err());
output.set_property("alphaToCoverageEnabled"_str,*encoded_alpha_to_coverage_enabled);
}
return Ok(rstd::move(output));}
private:
Option<u32> count_{};
Option<u32> mask_{};
Option<bool> alpha_to_coverage_enabled_{};
};
class GPUBlendComponent {
public:
auto operation(GPUBlendOperation value)->GPUBlendComponent& {operation_=Some(rstd::move(value));return *this;}
auto operation_value()const->const Option<GPUBlendOperation>& {return operation_;}
auto src_factor(GPUBlendFactor value)->GPUBlendComponent& {src_factor_=Some(rstd::move(value));return *this;}
auto src_factor_value()const->const Option<GPUBlendFactor>& {return src_factor_;}
auto dst_factor(GPUBlendFactor value)->GPUBlendComponent& {dst_factor_=Some(rstd::move(value));return *this;}
auto dst_factor_value()const->const Option<GPUBlendFactor>& {return dst_factor_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(operation_.is_some()){
auto encoded_operation=wasmto::encode_js_value(*operation_);
if(encoded_operation.is_err())return Err(rstd::move(encoded_operation).unwrap_err());
output.set_property("operation"_str,*encoded_operation);
}
if(src_factor_.is_some()){
auto encoded_src_factor=wasmto::encode_js_value(*src_factor_);
if(encoded_src_factor.is_err())return Err(rstd::move(encoded_src_factor).unwrap_err());
output.set_property("srcFactor"_str,*encoded_src_factor);
}
if(dst_factor_.is_some()){
auto encoded_dst_factor=wasmto::encode_js_value(*dst_factor_);
if(encoded_dst_factor.is_err())return Err(rstd::move(encoded_dst_factor).unwrap_err());
output.set_property("dstFactor"_str,*encoded_dst_factor);
}
return Ok(rstd::move(output));}
private:
Option<GPUBlendOperation> operation_{};
Option<GPUBlendFactor> src_factor_{};
Option<GPUBlendFactor> dst_factor_{};
};
class GPUBlendState {
public:
auto color(GPUBlendComponent value)->GPUBlendState& {color_=Some(rstd::move(value));return *this;}
auto color_value()const->const Option<GPUBlendComponent>& {return color_;}
auto alpha(GPUBlendComponent value)->GPUBlendState& {alpha_=Some(rstd::move(value));return *this;}
auto alpha_value()const->const Option<GPUBlendComponent>& {return alpha_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(color_.is_none())return Err(JsError(JsValue::error("Missing required field GPUBlendState.color"_str)));
if(color_.is_some()){
auto encoded_color=wasmto::encode_js_value(*color_);
if(encoded_color.is_err())return Err(rstd::move(encoded_color).unwrap_err());
output.set_property("color"_str,*encoded_color);
}
if(alpha_.is_none())return Err(JsError(JsValue::error("Missing required field GPUBlendState.alpha"_str)));
if(alpha_.is_some()){
auto encoded_alpha=wasmto::encode_js_value(*alpha_);
if(encoded_alpha.is_err())return Err(rstd::move(encoded_alpha).unwrap_err());
output.set_property("alpha"_str,*encoded_alpha);
}
return Ok(rstd::move(output));}
private:
Option<GPUBlendComponent> color_{};
Option<GPUBlendComponent> alpha_{};
};
class GPUColorTargetState {
public:
auto format(GPUTextureFormat value)->GPUColorTargetState& {format_=Some(rstd::move(value));return *this;}
auto format_value()const->const Option<GPUTextureFormat>& {return format_;}
auto blend(GPUBlendState value)->GPUColorTargetState& {blend_=Some(rstd::move(value));return *this;}
auto blend_value()const->const Option<GPUBlendState>& {return blend_;}
auto write_mask(u32 value)->GPUColorTargetState& {write_mask_=Some(rstd::move(value));return *this;}
auto write_mask_value()const->const Option<u32>& {return write_mask_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(format_.is_none())return Err(JsError(JsValue::error("Missing required field GPUColorTargetState.format"_str)));
if(format_.is_some()){
auto encoded_format=wasmto::encode_js_value(*format_);
if(encoded_format.is_err())return Err(rstd::move(encoded_format).unwrap_err());
output.set_property("format"_str,*encoded_format);
}
if(blend_.is_some()){
auto encoded_blend=wasmto::encode_js_value(*blend_);
if(encoded_blend.is_err())return Err(rstd::move(encoded_blend).unwrap_err());
output.set_property("blend"_str,*encoded_blend);
}
if(write_mask_.is_some()){
auto encoded_write_mask=wasmto::encode_js_value(*write_mask_);
if(encoded_write_mask.is_err())return Err(rstd::move(encoded_write_mask).unwrap_err());
output.set_property("writeMask"_str,*encoded_write_mask);
}
return Ok(rstd::move(output));}
private:
Option<GPUTextureFormat> format_{};
Option<GPUBlendState> blend_{};
Option<u32> write_mask_{};
};
class GPUFragmentState {
public:
auto module(GPUShaderModule value)->GPUFragmentState& {module_=Some(rstd::move(value));return *this;}
auto module_value()const->const Option<GPUShaderModule>& {return module_;}
auto entry_point(String value)->GPUFragmentState& {entry_point_=Some(rstd::move(value));return *this;}
auto entry_point(ref<str> value)->GPUFragmentState& {return entry_point(String::make(value));}
auto entry_point_value()const->const Option<String>& {return entry_point_;}
using Constants=wasmto::Record<f64>;
auto constants(wasmto::Record<f64> value)->GPUFragmentState& {constants_=Some(rstd::move(value));return *this;}
auto constants_value()const->const Option<wasmto::Record<f64>>& {return constants_;}
using Targets=Vec<Option<GPUColorTargetState>>;
auto targets(Vec<Option<GPUColorTargetState>> value)->GPUFragmentState& {targets_=Some(rstd::move(value));return *this;}
auto targets_value()const->const Option<Vec<Option<GPUColorTargetState>>>& {return targets_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(module_.is_none())return Err(JsError(JsValue::error("Missing required field GPUFragmentState.module"_str)));
if(module_.is_some()){
auto encoded_module=wasmto::encode_js_value(*module_);
if(encoded_module.is_err())return Err(rstd::move(encoded_module).unwrap_err());
output.set_property("module"_str,*encoded_module);
}
if(entry_point_.is_some()){
auto encoded_entry_point=wasmto::encode_js_value(*entry_point_);
if(encoded_entry_point.is_err())return Err(rstd::move(encoded_entry_point).unwrap_err());
output.set_property("entryPoint"_str,*encoded_entry_point);
}
if(constants_.is_some()){
auto encoded_constants=wasmto::encode_js_value(*constants_);
if(encoded_constants.is_err())return Err(rstd::move(encoded_constants).unwrap_err());
output.set_property("constants"_str,*encoded_constants);
}
if(targets_.is_none())return Err(JsError(JsValue::error("Missing required field GPUFragmentState.targets"_str)));
if(targets_.is_some()){
auto encoded_targets=wasmto::encode_js_value(*targets_);
if(encoded_targets.is_err())return Err(rstd::move(encoded_targets).unwrap_err());
output.set_property("targets"_str,*encoded_targets);
}
return Ok(rstd::move(output));}
private:
Option<GPUShaderModule> module_{};
Option<String> entry_point_{};
Option<wasmto::Record<f64>> constants_{};
Option<Vec<Option<GPUColorTargetState>>> targets_{};
};
class GPURenderPipelineDescriptor {
public:
auto label(String value)->GPURenderPipelineDescriptor& {label_=Some(rstd::move(value));return *this;}
auto label(ref<str> value)->GPURenderPipelineDescriptor& {return label(String::make(value));}
auto label_value()const->const Option<String>& {return label_;}
using Layout=wasmto::Union<GPUPipelineLayout,GPUAutoLayoutMode>;
auto layout(wasmto::Union<GPUPipelineLayout,GPUAutoLayoutMode> value)->GPURenderPipelineDescriptor& {layout_=Some(rstd::move(value));return *this;}
auto layout_value()const->const Option<wasmto::Union<GPUPipelineLayout,GPUAutoLayoutMode>>& {return layout_;}
auto vertex(GPUVertexState value)->GPURenderPipelineDescriptor& {vertex_=Some(rstd::move(value));return *this;}
auto vertex_value()const->const Option<GPUVertexState>& {return vertex_;}
auto primitive(GPUPrimitiveState value)->GPURenderPipelineDescriptor& {primitive_=Some(rstd::move(value));return *this;}
auto primitive_value()const->const Option<GPUPrimitiveState>& {return primitive_;}
auto depth_stencil(GPUDepthStencilState value)->GPURenderPipelineDescriptor& {depth_stencil_=Some(rstd::move(value));return *this;}
auto depth_stencil_value()const->const Option<GPUDepthStencilState>& {return depth_stencil_;}
auto multisample(GPUMultisampleState value)->GPURenderPipelineDescriptor& {multisample_=Some(rstd::move(value));return *this;}
auto multisample_value()const->const Option<GPUMultisampleState>& {return multisample_;}
auto fragment(GPUFragmentState value)->GPURenderPipelineDescriptor& {fragment_=Some(rstd::move(value));return *this;}
auto fragment_value()const->const Option<GPUFragmentState>& {return fragment_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(label_.is_some()){
auto encoded_label=wasmto::encode_js_value(*label_);
if(encoded_label.is_err())return Err(rstd::move(encoded_label).unwrap_err());
output.set_property("label"_str,*encoded_label);
}
if(layout_.is_none())return Err(JsError(JsValue::error("Missing required field GPURenderPipelineDescriptor.layout"_str)));
if(layout_.is_some()){
auto encoded_layout=wasmto::encode_js_value(*layout_);
if(encoded_layout.is_err())return Err(rstd::move(encoded_layout).unwrap_err());
output.set_property("layout"_str,*encoded_layout);
}
if(vertex_.is_none())return Err(JsError(JsValue::error("Missing required field GPURenderPipelineDescriptor.vertex"_str)));
if(vertex_.is_some()){
auto encoded_vertex=wasmto::encode_js_value(*vertex_);
if(encoded_vertex.is_err())return Err(rstd::move(encoded_vertex).unwrap_err());
output.set_property("vertex"_str,*encoded_vertex);
}
if(primitive_.is_some()){
auto encoded_primitive=wasmto::encode_js_value(*primitive_);
if(encoded_primitive.is_err())return Err(rstd::move(encoded_primitive).unwrap_err());
output.set_property("primitive"_str,*encoded_primitive);
}
if(depth_stencil_.is_some()){
auto encoded_depth_stencil=wasmto::encode_js_value(*depth_stencil_);
if(encoded_depth_stencil.is_err())return Err(rstd::move(encoded_depth_stencil).unwrap_err());
output.set_property("depthStencil"_str,*encoded_depth_stencil);
}
if(multisample_.is_some()){
auto encoded_multisample=wasmto::encode_js_value(*multisample_);
if(encoded_multisample.is_err())return Err(rstd::move(encoded_multisample).unwrap_err());
output.set_property("multisample"_str,*encoded_multisample);
}
if(fragment_.is_some()){
auto encoded_fragment=wasmto::encode_js_value(*fragment_);
if(encoded_fragment.is_err())return Err(rstd::move(encoded_fragment).unwrap_err());
output.set_property("fragment"_str,*encoded_fragment);
}
return Ok(rstd::move(output));}
private:
Option<String> label_{};
Option<wasmto::Union<GPUPipelineLayout,GPUAutoLayoutMode>> layout_{};
Option<GPUVertexState> vertex_{};
Option<GPUPrimitiveState> primitive_{};
Option<GPUDepthStencilState> depth_stencil_{};
Option<GPUMultisampleState> multisample_{};
Option<GPUFragmentState> fragment_{};
};
class GPUProgrammableStage {
public:
auto module(GPUShaderModule value)->GPUProgrammableStage& {module_=Some(rstd::move(value));return *this;}
auto module_value()const->const Option<GPUShaderModule>& {return module_;}
auto entry_point(String value)->GPUProgrammableStage& {entry_point_=Some(rstd::move(value));return *this;}
auto entry_point(ref<str> value)->GPUProgrammableStage& {return entry_point(String::make(value));}
auto entry_point_value()const->const Option<String>& {return entry_point_;}
using Constants=wasmto::Record<f64>;
auto constants(wasmto::Record<f64> value)->GPUProgrammableStage& {constants_=Some(rstd::move(value));return *this;}
auto constants_value()const->const Option<wasmto::Record<f64>>& {return constants_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(module_.is_none())return Err(JsError(JsValue::error("Missing required field GPUProgrammableStage.module"_str)));
if(module_.is_some()){
auto encoded_module=wasmto::encode_js_value(*module_);
if(encoded_module.is_err())return Err(rstd::move(encoded_module).unwrap_err());
output.set_property("module"_str,*encoded_module);
}
if(entry_point_.is_some()){
auto encoded_entry_point=wasmto::encode_js_value(*entry_point_);
if(encoded_entry_point.is_err())return Err(rstd::move(encoded_entry_point).unwrap_err());
output.set_property("entryPoint"_str,*encoded_entry_point);
}
if(constants_.is_some()){
auto encoded_constants=wasmto::encode_js_value(*constants_);
if(encoded_constants.is_err())return Err(rstd::move(encoded_constants).unwrap_err());
output.set_property("constants"_str,*encoded_constants);
}
return Ok(rstd::move(output));}
private:
Option<GPUShaderModule> module_{};
Option<String> entry_point_{};
Option<wasmto::Record<f64>> constants_{};
};
class GPUComputePipelineDescriptor {
public:
auto label(String value)->GPUComputePipelineDescriptor& {label_=Some(rstd::move(value));return *this;}
auto label(ref<str> value)->GPUComputePipelineDescriptor& {return label(String::make(value));}
auto label_value()const->const Option<String>& {return label_;}
using Layout=wasmto::Union<GPUPipelineLayout,GPUAutoLayoutMode>;
auto layout(wasmto::Union<GPUPipelineLayout,GPUAutoLayoutMode> value)->GPUComputePipelineDescriptor& {layout_=Some(rstd::move(value));return *this;}
auto layout_value()const->const Option<wasmto::Union<GPUPipelineLayout,GPUAutoLayoutMode>>& {return layout_;}
auto compute(GPUProgrammableStage value)->GPUComputePipelineDescriptor& {compute_=Some(rstd::move(value));return *this;}
auto compute_value()const->const Option<GPUProgrammableStage>& {return compute_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(label_.is_some()){
auto encoded_label=wasmto::encode_js_value(*label_);
if(encoded_label.is_err())return Err(rstd::move(encoded_label).unwrap_err());
output.set_property("label"_str,*encoded_label);
}
if(layout_.is_none())return Err(JsError(JsValue::error("Missing required field GPUComputePipelineDescriptor.layout"_str)));
if(layout_.is_some()){
auto encoded_layout=wasmto::encode_js_value(*layout_);
if(encoded_layout.is_err())return Err(rstd::move(encoded_layout).unwrap_err());
output.set_property("layout"_str,*encoded_layout);
}
if(compute_.is_none())return Err(JsError(JsValue::error("Missing required field GPUComputePipelineDescriptor.compute"_str)));
if(compute_.is_some()){
auto encoded_compute=wasmto::encode_js_value(*compute_);
if(encoded_compute.is_err())return Err(rstd::move(encoded_compute).unwrap_err());
output.set_property("compute"_str,*encoded_compute);
}
return Ok(rstd::move(output));}
private:
Option<String> label_{};
Option<wasmto::Union<GPUPipelineLayout,GPUAutoLayoutMode>> layout_{};
Option<GPUProgrammableStage> compute_{};
};
class GPUBufferBinding {
public:
auto buffer(GPUBuffer value)->GPUBufferBinding& {buffer_=Some(rstd::move(value));return *this;}
auto buffer_value()const->const Option<GPUBuffer>& {return buffer_;}
auto offset(u64 value)->GPUBufferBinding& {offset_=Some(rstd::move(value));return *this;}
auto offset_value()const->const Option<u64>& {return offset_;}
auto size(u64 value)->GPUBufferBinding& {size_=Some(rstd::move(value));return *this;}
auto size_value()const->const Option<u64>& {return size_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(buffer_.is_none())return Err(JsError(JsValue::error("Missing required field GPUBufferBinding.buffer"_str)));
if(buffer_.is_some()){
auto encoded_buffer=wasmto::encode_js_value(*buffer_);
if(encoded_buffer.is_err())return Err(rstd::move(encoded_buffer).unwrap_err());
output.set_property("buffer"_str,*encoded_buffer);
}
if(offset_.is_some()){
auto encoded_offset=wasmto::encode_js_value(*offset_);
if(encoded_offset.is_err())return Err(rstd::move(encoded_offset).unwrap_err());
output.set_property("offset"_str,*encoded_offset);
}
if(size_.is_some()){
auto encoded_size=wasmto::encode_js_value(*size_);
if(encoded_size.is_err())return Err(rstd::move(encoded_size).unwrap_err());
output.set_property("size"_str,*encoded_size);
}
return Ok(rstd::move(output));}
private:
Option<GPUBuffer> buffer_{};
Option<u64> offset_{};
Option<u64> size_{};
};
class GPUBindGroupEntry {
public:
auto binding(u32 value)->GPUBindGroupEntry& {binding_=Some(rstd::move(value));return *this;}
auto binding_value()const->const Option<u32>& {return binding_;}
using Resource=wasmto::Union<GPUSampler,GPUTexture,GPUTextureView,GPUBuffer,GPUBufferBinding,GPUExternalTexture>;
auto resource(wasmto::Union<GPUSampler,GPUTexture,GPUTextureView,GPUBuffer,GPUBufferBinding,GPUExternalTexture> value)->GPUBindGroupEntry& {resource_=Some(rstd::move(value));return *this;}
auto resource_value()const->const Option<wasmto::Union<GPUSampler,GPUTexture,GPUTextureView,GPUBuffer,GPUBufferBinding,GPUExternalTexture>>& {return resource_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(binding_.is_none())return Err(JsError(JsValue::error("Missing required field GPUBindGroupEntry.binding"_str)));
if(binding_.is_some()){
auto encoded_binding=wasmto::encode_js_value(*binding_);
if(encoded_binding.is_err())return Err(rstd::move(encoded_binding).unwrap_err());
output.set_property("binding"_str,*encoded_binding);
}
if(resource_.is_none())return Err(JsError(JsValue::error("Missing required field GPUBindGroupEntry.resource"_str)));
if(resource_.is_some()){
auto encoded_resource=wasmto::encode_js_value(*resource_);
if(encoded_resource.is_err())return Err(rstd::move(encoded_resource).unwrap_err());
output.set_property("resource"_str,*encoded_resource);
}
return Ok(rstd::move(output));}
private:
Option<u32> binding_{};
Option<wasmto::Union<GPUSampler,GPUTexture,GPUTextureView,GPUBuffer,GPUBufferBinding,GPUExternalTexture>> resource_{};
};
class GPUBindGroupDescriptor {
public:
auto label(String value)->GPUBindGroupDescriptor& {label_=Some(rstd::move(value));return *this;}
auto label(ref<str> value)->GPUBindGroupDescriptor& {return label(String::make(value));}
auto label_value()const->const Option<String>& {return label_;}
auto layout(GPUBindGroupLayout value)->GPUBindGroupDescriptor& {layout_=Some(rstd::move(value));return *this;}
auto layout_value()const->const Option<GPUBindGroupLayout>& {return layout_;}
using Entries=Vec<GPUBindGroupEntry>;
auto entries(Vec<GPUBindGroupEntry> value)->GPUBindGroupDescriptor& {entries_=Some(rstd::move(value));return *this;}
auto entries_value()const->const Option<Vec<GPUBindGroupEntry>>& {return entries_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(label_.is_some()){
auto encoded_label=wasmto::encode_js_value(*label_);
if(encoded_label.is_err())return Err(rstd::move(encoded_label).unwrap_err());
output.set_property("label"_str,*encoded_label);
}
if(layout_.is_none())return Err(JsError(JsValue::error("Missing required field GPUBindGroupDescriptor.layout"_str)));
if(layout_.is_some()){
auto encoded_layout=wasmto::encode_js_value(*layout_);
if(encoded_layout.is_err())return Err(rstd::move(encoded_layout).unwrap_err());
output.set_property("layout"_str,*encoded_layout);
}
if(entries_.is_none())return Err(JsError(JsValue::error("Missing required field GPUBindGroupDescriptor.entries"_str)));
if(entries_.is_some()){
auto encoded_entries=wasmto::encode_js_value(*entries_);
if(encoded_entries.is_err())return Err(rstd::move(encoded_entries).unwrap_err());
output.set_property("entries"_str,*encoded_entries);
}
return Ok(rstd::move(output));}
private:
Option<String> label_{};
Option<GPUBindGroupLayout> layout_{};
Option<Vec<GPUBindGroupEntry>> entries_{};
};
class GPUCommandEncoderDescriptor {
public:
auto label(String value)->GPUCommandEncoderDescriptor& {label_=Some(rstd::move(value));return *this;}
auto label(ref<str> value)->GPUCommandEncoderDescriptor& {return label(String::make(value));}
auto label_value()const->const Option<String>& {return label_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(label_.is_some()){
auto encoded_label=wasmto::encode_js_value(*label_);
if(encoded_label.is_err())return Err(rstd::move(encoded_label).unwrap_err());
output.set_property("label"_str,*encoded_label);
}
return Ok(rstd::move(output));}
private:
Option<String> label_{};
};
class GPUCanvasToneMapping {
public:
auto mode(GPUCanvasToneMappingMode value)->GPUCanvasToneMapping& {mode_=Some(rstd::move(value));return *this;}
auto mode_value()const->const Option<GPUCanvasToneMappingMode>& {return mode_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(mode_.is_some()){
auto encoded_mode=wasmto::encode_js_value(*mode_);
if(encoded_mode.is_err())return Err(rstd::move(encoded_mode).unwrap_err());
output.set_property("mode"_str,*encoded_mode);
}
return Ok(rstd::move(output));}
private:
Option<GPUCanvasToneMappingMode> mode_{};
};
class GPUCanvasConfiguration {
public:
auto device(GPUDevice value)->GPUCanvasConfiguration& {device_=Some(rstd::move(value));return *this;}
auto device_value()const->const Option<GPUDevice>& {return device_;}
auto format(GPUTextureFormat value)->GPUCanvasConfiguration& {format_=Some(rstd::move(value));return *this;}
auto format_value()const->const Option<GPUTextureFormat>& {return format_;}
auto usage(u32 value)->GPUCanvasConfiguration& {usage_=Some(rstd::move(value));return *this;}
auto usage_value()const->const Option<u32>& {return usage_;}
using ViewFormats=Vec<GPUTextureFormat>;
auto view_formats(Vec<GPUTextureFormat> value)->GPUCanvasConfiguration& {view_formats_=Some(rstd::move(value));return *this;}
auto view_formats_value()const->const Option<Vec<GPUTextureFormat>>& {return view_formats_;}
auto color_space(PredefinedColorSpace value)->GPUCanvasConfiguration& {color_space_=Some(rstd::move(value));return *this;}
auto color_space_value()const->const Option<PredefinedColorSpace>& {return color_space_;}
auto tone_mapping(GPUCanvasToneMapping value)->GPUCanvasConfiguration& {tone_mapping_=Some(rstd::move(value));return *this;}
auto tone_mapping_value()const->const Option<GPUCanvasToneMapping>& {return tone_mapping_;}
auto alpha_mode(GPUCanvasAlphaMode value)->GPUCanvasConfiguration& {alpha_mode_=Some(rstd::move(value));return *this;}
auto alpha_mode_value()const->const Option<GPUCanvasAlphaMode>& {return alpha_mode_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(device_.is_none())return Err(JsError(JsValue::error("Missing required field GPUCanvasConfiguration.device"_str)));
if(device_.is_some()){
auto encoded_device=wasmto::encode_js_value(*device_);
if(encoded_device.is_err())return Err(rstd::move(encoded_device).unwrap_err());
output.set_property("device"_str,*encoded_device);
}
if(format_.is_none())return Err(JsError(JsValue::error("Missing required field GPUCanvasConfiguration.format"_str)));
if(format_.is_some()){
auto encoded_format=wasmto::encode_js_value(*format_);
if(encoded_format.is_err())return Err(rstd::move(encoded_format).unwrap_err());
output.set_property("format"_str,*encoded_format);
}
if(usage_.is_some()){
auto encoded_usage=wasmto::encode_js_value(*usage_);
if(encoded_usage.is_err())return Err(rstd::move(encoded_usage).unwrap_err());
output.set_property("usage"_str,*encoded_usage);
}
if(view_formats_.is_some()){
auto encoded_view_formats=wasmto::encode_js_value(*view_formats_);
if(encoded_view_formats.is_err())return Err(rstd::move(encoded_view_formats).unwrap_err());
output.set_property("viewFormats"_str,*encoded_view_formats);
}
if(color_space_.is_some()){
auto encoded_color_space=wasmto::encode_js_value(*color_space_);
if(encoded_color_space.is_err())return Err(rstd::move(encoded_color_space).unwrap_err());
output.set_property("colorSpace"_str,*encoded_color_space);
}
if(tone_mapping_.is_some()){
auto encoded_tone_mapping=wasmto::encode_js_value(*tone_mapping_);
if(encoded_tone_mapping.is_err())return Err(rstd::move(encoded_tone_mapping).unwrap_err());
output.set_property("toneMapping"_str,*encoded_tone_mapping);
}
if(alpha_mode_.is_some()){
auto encoded_alpha_mode=wasmto::encode_js_value(*alpha_mode_);
if(encoded_alpha_mode.is_err())return Err(rstd::move(encoded_alpha_mode).unwrap_err());
output.set_property("alphaMode"_str,*encoded_alpha_mode);
}
return Ok(rstd::move(output));}
private:
Option<GPUDevice> device_{};
Option<GPUTextureFormat> format_{};
Option<u32> usage_{};
Option<Vec<GPUTextureFormat>> view_formats_{};
Option<PredefinedColorSpace> color_space_{};
Option<GPUCanvasToneMapping> tone_mapping_{};
Option<GPUCanvasAlphaMode> alpha_mode_{};
};
class GPUTextureViewDescriptor {
public:
auto label(String value)->GPUTextureViewDescriptor& {label_=Some(rstd::move(value));return *this;}
auto label(ref<str> value)->GPUTextureViewDescriptor& {return label(String::make(value));}
auto label_value()const->const Option<String>& {return label_;}
auto format(GPUTextureFormat value)->GPUTextureViewDescriptor& {format_=Some(rstd::move(value));return *this;}
auto format_value()const->const Option<GPUTextureFormat>& {return format_;}
auto dimension(GPUTextureViewDimension value)->GPUTextureViewDescriptor& {dimension_=Some(rstd::move(value));return *this;}
auto dimension_value()const->const Option<GPUTextureViewDimension>& {return dimension_;}
auto usage(u32 value)->GPUTextureViewDescriptor& {usage_=Some(rstd::move(value));return *this;}
auto usage_value()const->const Option<u32>& {return usage_;}
auto aspect(GPUTextureAspect value)->GPUTextureViewDescriptor& {aspect_=Some(rstd::move(value));return *this;}
auto aspect_value()const->const Option<GPUTextureAspect>& {return aspect_;}
auto base_mip_level(u32 value)->GPUTextureViewDescriptor& {base_mip_level_=Some(rstd::move(value));return *this;}
auto base_mip_level_value()const->const Option<u32>& {return base_mip_level_;}
auto mip_level_count(u32 value)->GPUTextureViewDescriptor& {mip_level_count_=Some(rstd::move(value));return *this;}
auto mip_level_count_value()const->const Option<u32>& {return mip_level_count_;}
auto base_array_layer(u32 value)->GPUTextureViewDescriptor& {base_array_layer_=Some(rstd::move(value));return *this;}
auto base_array_layer_value()const->const Option<u32>& {return base_array_layer_;}
auto array_layer_count(u32 value)->GPUTextureViewDescriptor& {array_layer_count_=Some(rstd::move(value));return *this;}
auto array_layer_count_value()const->const Option<u32>& {return array_layer_count_;}
auto swizzle(String value)->GPUTextureViewDescriptor& {swizzle_=Some(rstd::move(value));return *this;}
auto swizzle(ref<str> value)->GPUTextureViewDescriptor& {return swizzle(String::make(value));}
auto swizzle_value()const->const Option<String>& {return swizzle_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(label_.is_some()){
auto encoded_label=wasmto::encode_js_value(*label_);
if(encoded_label.is_err())return Err(rstd::move(encoded_label).unwrap_err());
output.set_property("label"_str,*encoded_label);
}
if(format_.is_some()){
auto encoded_format=wasmto::encode_js_value(*format_);
if(encoded_format.is_err())return Err(rstd::move(encoded_format).unwrap_err());
output.set_property("format"_str,*encoded_format);
}
if(dimension_.is_some()){
auto encoded_dimension=wasmto::encode_js_value(*dimension_);
if(encoded_dimension.is_err())return Err(rstd::move(encoded_dimension).unwrap_err());
output.set_property("dimension"_str,*encoded_dimension);
}
if(usage_.is_some()){
auto encoded_usage=wasmto::encode_js_value(*usage_);
if(encoded_usage.is_err())return Err(rstd::move(encoded_usage).unwrap_err());
output.set_property("usage"_str,*encoded_usage);
}
if(aspect_.is_some()){
auto encoded_aspect=wasmto::encode_js_value(*aspect_);
if(encoded_aspect.is_err())return Err(rstd::move(encoded_aspect).unwrap_err());
output.set_property("aspect"_str,*encoded_aspect);
}
if(base_mip_level_.is_some()){
auto encoded_base_mip_level=wasmto::encode_js_value(*base_mip_level_);
if(encoded_base_mip_level.is_err())return Err(rstd::move(encoded_base_mip_level).unwrap_err());
output.set_property("baseMipLevel"_str,*encoded_base_mip_level);
}
if(mip_level_count_.is_some()){
auto encoded_mip_level_count=wasmto::encode_js_value(*mip_level_count_);
if(encoded_mip_level_count.is_err())return Err(rstd::move(encoded_mip_level_count).unwrap_err());
output.set_property("mipLevelCount"_str,*encoded_mip_level_count);
}
if(base_array_layer_.is_some()){
auto encoded_base_array_layer=wasmto::encode_js_value(*base_array_layer_);
if(encoded_base_array_layer.is_err())return Err(rstd::move(encoded_base_array_layer).unwrap_err());
output.set_property("baseArrayLayer"_str,*encoded_base_array_layer);
}
if(array_layer_count_.is_some()){
auto encoded_array_layer_count=wasmto::encode_js_value(*array_layer_count_);
if(encoded_array_layer_count.is_err())return Err(rstd::move(encoded_array_layer_count).unwrap_err());
output.set_property("arrayLayerCount"_str,*encoded_array_layer_count);
}
if(swizzle_.is_some()){
auto encoded_swizzle=wasmto::encode_js_value(*swizzle_);
if(encoded_swizzle.is_err())return Err(rstd::move(encoded_swizzle).unwrap_err());
output.set_property("swizzle"_str,*encoded_swizzle);
}
return Ok(rstd::move(output));}
private:
Option<String> label_{};
Option<GPUTextureFormat> format_{};
Option<GPUTextureViewDimension> dimension_{};
Option<u32> usage_{};
Option<GPUTextureAspect> aspect_{};
Option<u32> base_mip_level_{};
Option<u32> mip_level_count_{};
Option<u32> base_array_layer_{};
Option<u32> array_layer_count_{};
Option<String> swizzle_{};
};
class GPUOrigin3DDict {
public:
auto x(u32 value)->GPUOrigin3DDict& {x_=Some(rstd::move(value));return *this;}
auto x_value()const->const Option<u32>& {return x_;}
auto y(u32 value)->GPUOrigin3DDict& {y_=Some(rstd::move(value));return *this;}
auto y_value()const->const Option<u32>& {return y_;}
auto z(u32 value)->GPUOrigin3DDict& {z_=Some(rstd::move(value));return *this;}
auto z_value()const->const Option<u32>& {return z_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(x_.is_some()){
auto encoded_x=wasmto::encode_js_value(*x_);
if(encoded_x.is_err())return Err(rstd::move(encoded_x).unwrap_err());
output.set_property("x"_str,*encoded_x);
}
if(y_.is_some()){
auto encoded_y=wasmto::encode_js_value(*y_);
if(encoded_y.is_err())return Err(rstd::move(encoded_y).unwrap_err());
output.set_property("y"_str,*encoded_y);
}
if(z_.is_some()){
auto encoded_z=wasmto::encode_js_value(*z_);
if(encoded_z.is_err())return Err(rstd::move(encoded_z).unwrap_err());
output.set_property("z"_str,*encoded_z);
}
return Ok(rstd::move(output));}
private:
Option<u32> x_{};
Option<u32> y_{};
Option<u32> z_{};
};
class GPUTexelCopyTextureInfo {
public:
auto texture(GPUTexture value)->GPUTexelCopyTextureInfo& {texture_=Some(rstd::move(value));return *this;}
auto texture_value()const->const Option<GPUTexture>& {return texture_;}
auto mip_level(u32 value)->GPUTexelCopyTextureInfo& {mip_level_=Some(rstd::move(value));return *this;}
auto mip_level_value()const->const Option<u32>& {return mip_level_;}
using Origin=wasmto::Union<Vec<u32>,GPUOrigin3DDict>;
auto origin(wasmto::Union<Vec<u32>,GPUOrigin3DDict> value)->GPUTexelCopyTextureInfo& {origin_=Some(rstd::move(value));return *this;}
auto origin_value()const->const Option<wasmto::Union<Vec<u32>,GPUOrigin3DDict>>& {return origin_;}
auto aspect(GPUTextureAspect value)->GPUTexelCopyTextureInfo& {aspect_=Some(rstd::move(value));return *this;}
auto aspect_value()const->const Option<GPUTextureAspect>& {return aspect_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(texture_.is_none())return Err(JsError(JsValue::error("Missing required field GPUTexelCopyTextureInfo.texture"_str)));
if(texture_.is_some()){
auto encoded_texture=wasmto::encode_js_value(*texture_);
if(encoded_texture.is_err())return Err(rstd::move(encoded_texture).unwrap_err());
output.set_property("texture"_str,*encoded_texture);
}
if(mip_level_.is_some()){
auto encoded_mip_level=wasmto::encode_js_value(*mip_level_);
if(encoded_mip_level.is_err())return Err(rstd::move(encoded_mip_level).unwrap_err());
output.set_property("mipLevel"_str,*encoded_mip_level);
}
if(origin_.is_some()){
auto encoded_origin=wasmto::encode_js_value(*origin_);
if(encoded_origin.is_err())return Err(rstd::move(encoded_origin).unwrap_err());
output.set_property("origin"_str,*encoded_origin);
}
if(aspect_.is_some()){
auto encoded_aspect=wasmto::encode_js_value(*aspect_);
if(encoded_aspect.is_err())return Err(rstd::move(encoded_aspect).unwrap_err());
output.set_property("aspect"_str,*encoded_aspect);
}
return Ok(rstd::move(output));}
private:
Option<GPUTexture> texture_{};
Option<u32> mip_level_{};
Option<wasmto::Union<Vec<u32>,GPUOrigin3DDict>> origin_{};
Option<GPUTextureAspect> aspect_{};
};
class GPUTexelCopyBufferLayout {
public:
auto offset(u64 value)->GPUTexelCopyBufferLayout& {offset_=Some(rstd::move(value));return *this;}
auto offset_value()const->const Option<u64>& {return offset_;}
auto bytes_per_row(u32 value)->GPUTexelCopyBufferLayout& {bytes_per_row_=Some(rstd::move(value));return *this;}
auto bytes_per_row_value()const->const Option<u32>& {return bytes_per_row_;}
auto rows_per_image(u32 value)->GPUTexelCopyBufferLayout& {rows_per_image_=Some(rstd::move(value));return *this;}
auto rows_per_image_value()const->const Option<u32>& {return rows_per_image_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(offset_.is_some()){
auto encoded_offset=wasmto::encode_js_value(*offset_);
if(encoded_offset.is_err())return Err(rstd::move(encoded_offset).unwrap_err());
output.set_property("offset"_str,*encoded_offset);
}
if(bytes_per_row_.is_some()){
auto encoded_bytes_per_row=wasmto::encode_js_value(*bytes_per_row_);
if(encoded_bytes_per_row.is_err())return Err(rstd::move(encoded_bytes_per_row).unwrap_err());
output.set_property("bytesPerRow"_str,*encoded_bytes_per_row);
}
if(rows_per_image_.is_some()){
auto encoded_rows_per_image=wasmto::encode_js_value(*rows_per_image_);
if(encoded_rows_per_image.is_err())return Err(rstd::move(encoded_rows_per_image).unwrap_err());
output.set_property("rowsPerImage"_str,*encoded_rows_per_image);
}
return Ok(rstd::move(output));}
private:
Option<u64> offset_{};
Option<u32> bytes_per_row_{};
Option<u32> rows_per_image_{};
};
class GPUColorDict {
public:
auto r(f64 value)->GPUColorDict& {r_=Some(rstd::move(value));return *this;}
auto r_value()const->const Option<f64>& {return r_;}
auto g(f64 value)->GPUColorDict& {g_=Some(rstd::move(value));return *this;}
auto g_value()const->const Option<f64>& {return g_;}
auto b(f64 value)->GPUColorDict& {b_=Some(rstd::move(value));return *this;}
auto b_value()const->const Option<f64>& {return b_;}
auto a(f64 value)->GPUColorDict& {a_=Some(rstd::move(value));return *this;}
auto a_value()const->const Option<f64>& {return a_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(r_.is_none())return Err(JsError(JsValue::error("Missing required field GPUColorDict.r"_str)));
if(r_.is_some()){
auto encoded_r=wasmto::encode_js_value(*r_);
if(encoded_r.is_err())return Err(rstd::move(encoded_r).unwrap_err());
output.set_property("r"_str,*encoded_r);
}
if(g_.is_none())return Err(JsError(JsValue::error("Missing required field GPUColorDict.g"_str)));
if(g_.is_some()){
auto encoded_g=wasmto::encode_js_value(*g_);
if(encoded_g.is_err())return Err(rstd::move(encoded_g).unwrap_err());
output.set_property("g"_str,*encoded_g);
}
if(b_.is_none())return Err(JsError(JsValue::error("Missing required field GPUColorDict.b"_str)));
if(b_.is_some()){
auto encoded_b=wasmto::encode_js_value(*b_);
if(encoded_b.is_err())return Err(rstd::move(encoded_b).unwrap_err());
output.set_property("b"_str,*encoded_b);
}
if(a_.is_none())return Err(JsError(JsValue::error("Missing required field GPUColorDict.a"_str)));
if(a_.is_some()){
auto encoded_a=wasmto::encode_js_value(*a_);
if(encoded_a.is_err())return Err(rstd::move(encoded_a).unwrap_err());
output.set_property("a"_str,*encoded_a);
}
return Ok(rstd::move(output));}
private:
Option<f64> r_{};
Option<f64> g_{};
Option<f64> b_{};
Option<f64> a_{};
};
class GPURenderPassColorAttachment {
public:
using View=wasmto::Union<GPUTexture,GPUTextureView>;
auto view(wasmto::Union<GPUTexture,GPUTextureView> value)->GPURenderPassColorAttachment& {view_=Some(rstd::move(value));return *this;}
auto view_value()const->const Option<wasmto::Union<GPUTexture,GPUTextureView>>& {return view_;}
auto depth_slice(u32 value)->GPURenderPassColorAttachment& {depth_slice_=Some(rstd::move(value));return *this;}
auto depth_slice_value()const->const Option<u32>& {return depth_slice_;}
using ResolveTarget=wasmto::Union<GPUTexture,GPUTextureView>;
auto resolve_target(wasmto::Union<GPUTexture,GPUTextureView> value)->GPURenderPassColorAttachment& {resolve_target_=Some(rstd::move(value));return *this;}
auto resolve_target_value()const->const Option<wasmto::Union<GPUTexture,GPUTextureView>>& {return resolve_target_;}
using ClearValue=wasmto::Union<Vec<f64>,GPUColorDict>;
auto clear_value(wasmto::Union<Vec<f64>,GPUColorDict> value)->GPURenderPassColorAttachment& {clear_value_=Some(rstd::move(value));return *this;}
auto clear_value_value()const->const Option<wasmto::Union<Vec<f64>,GPUColorDict>>& {return clear_value_;}
auto load_op(GPULoadOp value)->GPURenderPassColorAttachment& {load_op_=Some(rstd::move(value));return *this;}
auto load_op_value()const->const Option<GPULoadOp>& {return load_op_;}
auto store_op(GPUStoreOp value)->GPURenderPassColorAttachment& {store_op_=Some(rstd::move(value));return *this;}
auto store_op_value()const->const Option<GPUStoreOp>& {return store_op_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(view_.is_none())return Err(JsError(JsValue::error("Missing required field GPURenderPassColorAttachment.view"_str)));
if(view_.is_some()){
auto encoded_view=wasmto::encode_js_value(*view_);
if(encoded_view.is_err())return Err(rstd::move(encoded_view).unwrap_err());
output.set_property("view"_str,*encoded_view);
}
if(depth_slice_.is_some()){
auto encoded_depth_slice=wasmto::encode_js_value(*depth_slice_);
if(encoded_depth_slice.is_err())return Err(rstd::move(encoded_depth_slice).unwrap_err());
output.set_property("depthSlice"_str,*encoded_depth_slice);
}
if(resolve_target_.is_some()){
auto encoded_resolve_target=wasmto::encode_js_value(*resolve_target_);
if(encoded_resolve_target.is_err())return Err(rstd::move(encoded_resolve_target).unwrap_err());
output.set_property("resolveTarget"_str,*encoded_resolve_target);
}
if(clear_value_.is_some()){
auto encoded_clear_value=wasmto::encode_js_value(*clear_value_);
if(encoded_clear_value.is_err())return Err(rstd::move(encoded_clear_value).unwrap_err());
output.set_property("clearValue"_str,*encoded_clear_value);
}
if(load_op_.is_none())return Err(JsError(JsValue::error("Missing required field GPURenderPassColorAttachment.loadOp"_str)));
if(load_op_.is_some()){
auto encoded_load_op=wasmto::encode_js_value(*load_op_);
if(encoded_load_op.is_err())return Err(rstd::move(encoded_load_op).unwrap_err());
output.set_property("loadOp"_str,*encoded_load_op);
}
if(store_op_.is_none())return Err(JsError(JsValue::error("Missing required field GPURenderPassColorAttachment.storeOp"_str)));
if(store_op_.is_some()){
auto encoded_store_op=wasmto::encode_js_value(*store_op_);
if(encoded_store_op.is_err())return Err(rstd::move(encoded_store_op).unwrap_err());
output.set_property("storeOp"_str,*encoded_store_op);
}
return Ok(rstd::move(output));}
private:
Option<wasmto::Union<GPUTexture,GPUTextureView>> view_{};
Option<u32> depth_slice_{};
Option<wasmto::Union<GPUTexture,GPUTextureView>> resolve_target_{};
Option<wasmto::Union<Vec<f64>,GPUColorDict>> clear_value_{};
Option<GPULoadOp> load_op_{};
Option<GPUStoreOp> store_op_{};
};
class GPURenderPassDepthStencilAttachment {
public:
using View=wasmto::Union<GPUTexture,GPUTextureView>;
auto view(wasmto::Union<GPUTexture,GPUTextureView> value)->GPURenderPassDepthStencilAttachment& {view_=Some(rstd::move(value));return *this;}
auto view_value()const->const Option<wasmto::Union<GPUTexture,GPUTextureView>>& {return view_;}
auto depth_clear_value(f32 value)->GPURenderPassDepthStencilAttachment& {depth_clear_value_=Some(rstd::move(value));return *this;}
auto depth_clear_value_value()const->const Option<f32>& {return depth_clear_value_;}
auto depth_load_op(GPULoadOp value)->GPURenderPassDepthStencilAttachment& {depth_load_op_=Some(rstd::move(value));return *this;}
auto depth_load_op_value()const->const Option<GPULoadOp>& {return depth_load_op_;}
auto depth_store_op(GPUStoreOp value)->GPURenderPassDepthStencilAttachment& {depth_store_op_=Some(rstd::move(value));return *this;}
auto depth_store_op_value()const->const Option<GPUStoreOp>& {return depth_store_op_;}
auto depth_read_only(bool value)->GPURenderPassDepthStencilAttachment& {depth_read_only_=Some(rstd::move(value));return *this;}
auto depth_read_only_value()const->const Option<bool>& {return depth_read_only_;}
auto stencil_clear_value(u32 value)->GPURenderPassDepthStencilAttachment& {stencil_clear_value_=Some(rstd::move(value));return *this;}
auto stencil_clear_value_value()const->const Option<u32>& {return stencil_clear_value_;}
auto stencil_load_op(GPULoadOp value)->GPURenderPassDepthStencilAttachment& {stencil_load_op_=Some(rstd::move(value));return *this;}
auto stencil_load_op_value()const->const Option<GPULoadOp>& {return stencil_load_op_;}
auto stencil_store_op(GPUStoreOp value)->GPURenderPassDepthStencilAttachment& {stencil_store_op_=Some(rstd::move(value));return *this;}
auto stencil_store_op_value()const->const Option<GPUStoreOp>& {return stencil_store_op_;}
auto stencil_read_only(bool value)->GPURenderPassDepthStencilAttachment& {stencil_read_only_=Some(rstd::move(value));return *this;}
auto stencil_read_only_value()const->const Option<bool>& {return stencil_read_only_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(view_.is_none())return Err(JsError(JsValue::error("Missing required field GPURenderPassDepthStencilAttachment.view"_str)));
if(view_.is_some()){
auto encoded_view=wasmto::encode_js_value(*view_);
if(encoded_view.is_err())return Err(rstd::move(encoded_view).unwrap_err());
output.set_property("view"_str,*encoded_view);
}
if(depth_clear_value_.is_some()){
auto encoded_depth_clear_value=wasmto::encode_js_value(*depth_clear_value_);
if(encoded_depth_clear_value.is_err())return Err(rstd::move(encoded_depth_clear_value).unwrap_err());
output.set_property("depthClearValue"_str,*encoded_depth_clear_value);
}
if(depth_load_op_.is_some()){
auto encoded_depth_load_op=wasmto::encode_js_value(*depth_load_op_);
if(encoded_depth_load_op.is_err())return Err(rstd::move(encoded_depth_load_op).unwrap_err());
output.set_property("depthLoadOp"_str,*encoded_depth_load_op);
}
if(depth_store_op_.is_some()){
auto encoded_depth_store_op=wasmto::encode_js_value(*depth_store_op_);
if(encoded_depth_store_op.is_err())return Err(rstd::move(encoded_depth_store_op).unwrap_err());
output.set_property("depthStoreOp"_str,*encoded_depth_store_op);
}
if(depth_read_only_.is_some()){
auto encoded_depth_read_only=wasmto::encode_js_value(*depth_read_only_);
if(encoded_depth_read_only.is_err())return Err(rstd::move(encoded_depth_read_only).unwrap_err());
output.set_property("depthReadOnly"_str,*encoded_depth_read_only);
}
if(stencil_clear_value_.is_some()){
auto encoded_stencil_clear_value=wasmto::encode_js_value(*stencil_clear_value_);
if(encoded_stencil_clear_value.is_err())return Err(rstd::move(encoded_stencil_clear_value).unwrap_err());
output.set_property("stencilClearValue"_str,*encoded_stencil_clear_value);
}
if(stencil_load_op_.is_some()){
auto encoded_stencil_load_op=wasmto::encode_js_value(*stencil_load_op_);
if(encoded_stencil_load_op.is_err())return Err(rstd::move(encoded_stencil_load_op).unwrap_err());
output.set_property("stencilLoadOp"_str,*encoded_stencil_load_op);
}
if(stencil_store_op_.is_some()){
auto encoded_stencil_store_op=wasmto::encode_js_value(*stencil_store_op_);
if(encoded_stencil_store_op.is_err())return Err(rstd::move(encoded_stencil_store_op).unwrap_err());
output.set_property("stencilStoreOp"_str,*encoded_stencil_store_op);
}
if(stencil_read_only_.is_some()){
auto encoded_stencil_read_only=wasmto::encode_js_value(*stencil_read_only_);
if(encoded_stencil_read_only.is_err())return Err(rstd::move(encoded_stencil_read_only).unwrap_err());
output.set_property("stencilReadOnly"_str,*encoded_stencil_read_only);
}
return Ok(rstd::move(output));}
private:
Option<wasmto::Union<GPUTexture,GPUTextureView>> view_{};
Option<f32> depth_clear_value_{};
Option<GPULoadOp> depth_load_op_{};
Option<GPUStoreOp> depth_store_op_{};
Option<bool> depth_read_only_{};
Option<u32> stencil_clear_value_{};
Option<GPULoadOp> stencil_load_op_{};
Option<GPUStoreOp> stencil_store_op_{};
Option<bool> stencil_read_only_{};
};
class GPURenderPassTimestampWrites {
public:
auto query_set(GPUQuerySet value)->GPURenderPassTimestampWrites& {query_set_=Some(rstd::move(value));return *this;}
auto query_set_value()const->const Option<GPUQuerySet>& {return query_set_;}
auto beginning_of_pass_write_index(u32 value)->GPURenderPassTimestampWrites& {beginning_of_pass_write_index_=Some(rstd::move(value));return *this;}
auto beginning_of_pass_write_index_value()const->const Option<u32>& {return beginning_of_pass_write_index_;}
auto end_of_pass_write_index(u32 value)->GPURenderPassTimestampWrites& {end_of_pass_write_index_=Some(rstd::move(value));return *this;}
auto end_of_pass_write_index_value()const->const Option<u32>& {return end_of_pass_write_index_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(query_set_.is_none())return Err(JsError(JsValue::error("Missing required field GPURenderPassTimestampWrites.querySet"_str)));
if(query_set_.is_some()){
auto encoded_query_set=wasmto::encode_js_value(*query_set_);
if(encoded_query_set.is_err())return Err(rstd::move(encoded_query_set).unwrap_err());
output.set_property("querySet"_str,*encoded_query_set);
}
if(beginning_of_pass_write_index_.is_some()){
auto encoded_beginning_of_pass_write_index=wasmto::encode_js_value(*beginning_of_pass_write_index_);
if(encoded_beginning_of_pass_write_index.is_err())return Err(rstd::move(encoded_beginning_of_pass_write_index).unwrap_err());
output.set_property("beginningOfPassWriteIndex"_str,*encoded_beginning_of_pass_write_index);
}
if(end_of_pass_write_index_.is_some()){
auto encoded_end_of_pass_write_index=wasmto::encode_js_value(*end_of_pass_write_index_);
if(encoded_end_of_pass_write_index.is_err())return Err(rstd::move(encoded_end_of_pass_write_index).unwrap_err());
output.set_property("endOfPassWriteIndex"_str,*encoded_end_of_pass_write_index);
}
return Ok(rstd::move(output));}
private:
Option<GPUQuerySet> query_set_{};
Option<u32> beginning_of_pass_write_index_{};
Option<u32> end_of_pass_write_index_{};
};
class GPURenderPassDescriptor {
public:
auto label(String value)->GPURenderPassDescriptor& {label_=Some(rstd::move(value));return *this;}
auto label(ref<str> value)->GPURenderPassDescriptor& {return label(String::make(value));}
auto label_value()const->const Option<String>& {return label_;}
using ColorAttachments=Vec<Option<GPURenderPassColorAttachment>>;
auto color_attachments(Vec<Option<GPURenderPassColorAttachment>> value)->GPURenderPassDescriptor& {color_attachments_=Some(rstd::move(value));return *this;}
auto color_attachments_value()const->const Option<Vec<Option<GPURenderPassColorAttachment>>>& {return color_attachments_;}
auto depth_stencil_attachment(GPURenderPassDepthStencilAttachment value)->GPURenderPassDescriptor& {depth_stencil_attachment_=Some(rstd::move(value));return *this;}
auto depth_stencil_attachment_value()const->const Option<GPURenderPassDepthStencilAttachment>& {return depth_stencil_attachment_;}
auto occlusion_query_set(GPUQuerySet value)->GPURenderPassDescriptor& {occlusion_query_set_=Some(rstd::move(value));return *this;}
auto occlusion_query_set_value()const->const Option<GPUQuerySet>& {return occlusion_query_set_;}
auto timestamp_writes(GPURenderPassTimestampWrites value)->GPURenderPassDescriptor& {timestamp_writes_=Some(rstd::move(value));return *this;}
auto timestamp_writes_value()const->const Option<GPURenderPassTimestampWrites>& {return timestamp_writes_;}
auto max_draw_count(u64 value)->GPURenderPassDescriptor& {max_draw_count_=Some(rstd::move(value));return *this;}
auto max_draw_count_value()const->const Option<u64>& {return max_draw_count_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(label_.is_some()){
auto encoded_label=wasmto::encode_js_value(*label_);
if(encoded_label.is_err())return Err(rstd::move(encoded_label).unwrap_err());
output.set_property("label"_str,*encoded_label);
}
if(color_attachments_.is_none())return Err(JsError(JsValue::error("Missing required field GPURenderPassDescriptor.colorAttachments"_str)));
if(color_attachments_.is_some()){
auto encoded_color_attachments=wasmto::encode_js_value(*color_attachments_);
if(encoded_color_attachments.is_err())return Err(rstd::move(encoded_color_attachments).unwrap_err());
output.set_property("colorAttachments"_str,*encoded_color_attachments);
}
if(depth_stencil_attachment_.is_some()){
auto encoded_depth_stencil_attachment=wasmto::encode_js_value(*depth_stencil_attachment_);
if(encoded_depth_stencil_attachment.is_err())return Err(rstd::move(encoded_depth_stencil_attachment).unwrap_err());
output.set_property("depthStencilAttachment"_str,*encoded_depth_stencil_attachment);
}
if(occlusion_query_set_.is_some()){
auto encoded_occlusion_query_set=wasmto::encode_js_value(*occlusion_query_set_);
if(encoded_occlusion_query_set.is_err())return Err(rstd::move(encoded_occlusion_query_set).unwrap_err());
output.set_property("occlusionQuerySet"_str,*encoded_occlusion_query_set);
}
if(timestamp_writes_.is_some()){
auto encoded_timestamp_writes=wasmto::encode_js_value(*timestamp_writes_);
if(encoded_timestamp_writes.is_err())return Err(rstd::move(encoded_timestamp_writes).unwrap_err());
output.set_property("timestampWrites"_str,*encoded_timestamp_writes);
}
if(max_draw_count_.is_some()){
auto encoded_max_draw_count=wasmto::encode_js_value(*max_draw_count_);
if(encoded_max_draw_count.is_err())return Err(rstd::move(encoded_max_draw_count).unwrap_err());
output.set_property("maxDrawCount"_str,*encoded_max_draw_count);
}
return Ok(rstd::move(output));}
private:
Option<String> label_{};
Option<Vec<Option<GPURenderPassColorAttachment>>> color_attachments_{};
Option<GPURenderPassDepthStencilAttachment> depth_stencil_attachment_{};
Option<GPUQuerySet> occlusion_query_set_{};
Option<GPURenderPassTimestampWrites> timestamp_writes_{};
Option<u64> max_draw_count_{};
};
class GPUComputePassTimestampWrites {
public:
auto query_set(GPUQuerySet value)->GPUComputePassTimestampWrites& {query_set_=Some(rstd::move(value));return *this;}
auto query_set_value()const->const Option<GPUQuerySet>& {return query_set_;}
auto beginning_of_pass_write_index(u32 value)->GPUComputePassTimestampWrites& {beginning_of_pass_write_index_=Some(rstd::move(value));return *this;}
auto beginning_of_pass_write_index_value()const->const Option<u32>& {return beginning_of_pass_write_index_;}
auto end_of_pass_write_index(u32 value)->GPUComputePassTimestampWrites& {end_of_pass_write_index_=Some(rstd::move(value));return *this;}
auto end_of_pass_write_index_value()const->const Option<u32>& {return end_of_pass_write_index_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(query_set_.is_none())return Err(JsError(JsValue::error("Missing required field GPUComputePassTimestampWrites.querySet"_str)));
if(query_set_.is_some()){
auto encoded_query_set=wasmto::encode_js_value(*query_set_);
if(encoded_query_set.is_err())return Err(rstd::move(encoded_query_set).unwrap_err());
output.set_property("querySet"_str,*encoded_query_set);
}
if(beginning_of_pass_write_index_.is_some()){
auto encoded_beginning_of_pass_write_index=wasmto::encode_js_value(*beginning_of_pass_write_index_);
if(encoded_beginning_of_pass_write_index.is_err())return Err(rstd::move(encoded_beginning_of_pass_write_index).unwrap_err());
output.set_property("beginningOfPassWriteIndex"_str,*encoded_beginning_of_pass_write_index);
}
if(end_of_pass_write_index_.is_some()){
auto encoded_end_of_pass_write_index=wasmto::encode_js_value(*end_of_pass_write_index_);
if(encoded_end_of_pass_write_index.is_err())return Err(rstd::move(encoded_end_of_pass_write_index).unwrap_err());
output.set_property("endOfPassWriteIndex"_str,*encoded_end_of_pass_write_index);
}
return Ok(rstd::move(output));}
private:
Option<GPUQuerySet> query_set_{};
Option<u32> beginning_of_pass_write_index_{};
Option<u32> end_of_pass_write_index_{};
};
class GPUComputePassDescriptor {
public:
auto label(String value)->GPUComputePassDescriptor& {label_=Some(rstd::move(value));return *this;}
auto label(ref<str> value)->GPUComputePassDescriptor& {return label(String::make(value));}
auto label_value()const->const Option<String>& {return label_;}
auto timestamp_writes(GPUComputePassTimestampWrites value)->GPUComputePassDescriptor& {timestamp_writes_=Some(rstd::move(value));return *this;}
auto timestamp_writes_value()const->const Option<GPUComputePassTimestampWrites>& {return timestamp_writes_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(label_.is_some()){
auto encoded_label=wasmto::encode_js_value(*label_);
if(encoded_label.is_err())return Err(rstd::move(encoded_label).unwrap_err());
output.set_property("label"_str,*encoded_label);
}
if(timestamp_writes_.is_some()){
auto encoded_timestamp_writes=wasmto::encode_js_value(*timestamp_writes_);
if(encoded_timestamp_writes.is_err())return Err(rstd::move(encoded_timestamp_writes).unwrap_err());
output.set_property("timestampWrites"_str,*encoded_timestamp_writes);
}
return Ok(rstd::move(output));}
private:
Option<String> label_{};
Option<GPUComputePassTimestampWrites> timestamp_writes_{};
};
class GPUTexelCopyBufferInfo {
public:
auto offset(u64 value)->GPUTexelCopyBufferInfo& {offset_=Some(rstd::move(value));return *this;}
auto offset_value()const->const Option<u64>& {return offset_;}
auto bytes_per_row(u32 value)->GPUTexelCopyBufferInfo& {bytes_per_row_=Some(rstd::move(value));return *this;}
auto bytes_per_row_value()const->const Option<u32>& {return bytes_per_row_;}
auto rows_per_image(u32 value)->GPUTexelCopyBufferInfo& {rows_per_image_=Some(rstd::move(value));return *this;}
auto rows_per_image_value()const->const Option<u32>& {return rows_per_image_;}
auto buffer(GPUBuffer value)->GPUTexelCopyBufferInfo& {buffer_=Some(rstd::move(value));return *this;}
auto buffer_value()const->const Option<GPUBuffer>& {return buffer_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(offset_.is_some()){
auto encoded_offset=wasmto::encode_js_value(*offset_);
if(encoded_offset.is_err())return Err(rstd::move(encoded_offset).unwrap_err());
output.set_property("offset"_str,*encoded_offset);
}
if(bytes_per_row_.is_some()){
auto encoded_bytes_per_row=wasmto::encode_js_value(*bytes_per_row_);
if(encoded_bytes_per_row.is_err())return Err(rstd::move(encoded_bytes_per_row).unwrap_err());
output.set_property("bytesPerRow"_str,*encoded_bytes_per_row);
}
if(rows_per_image_.is_some()){
auto encoded_rows_per_image=wasmto::encode_js_value(*rows_per_image_);
if(encoded_rows_per_image.is_err())return Err(rstd::move(encoded_rows_per_image).unwrap_err());
output.set_property("rowsPerImage"_str,*encoded_rows_per_image);
}
if(buffer_.is_none())return Err(JsError(JsValue::error("Missing required field GPUTexelCopyBufferInfo.buffer"_str)));
if(buffer_.is_some()){
auto encoded_buffer=wasmto::encode_js_value(*buffer_);
if(encoded_buffer.is_err())return Err(rstd::move(encoded_buffer).unwrap_err());
output.set_property("buffer"_str,*encoded_buffer);
}
return Ok(rstd::move(output));}
private:
Option<u64> offset_{};
Option<u32> bytes_per_row_{};
Option<u32> rows_per_image_{};
Option<GPUBuffer> buffer_{};
};
class GPUCommandBufferDescriptor {
public:
auto label(String value)->GPUCommandBufferDescriptor& {label_=Some(rstd::move(value));return *this;}
auto label(ref<str> value)->GPUCommandBufferDescriptor& {return label(String::make(value));}
auto label_value()const->const Option<String>& {return label_;}
auto try_to_value()const->Result<JsValue,JsError> {auto output=JsValue::object();
if(label_.is_some()){
auto encoded_label=wasmto::encode_js_value(*label_);
if(encoded_label.is_err())return Err(rstd::move(encoded_label).unwrap_err());
output.set_property("label"_str,*encoded_label);
}
return Ok(rstd::move(output));}
private:
Option<String> label_{};
};
#if RSTD_ARCH_WASM32 && RSTD_OS_UNKNOWN
inline auto GPU::request_adapter(const GPURequestAdapterOptions& options={})const->Result<Promise<Option<GPUAdapter>>,JsError> {
auto arg_options=wasmto::encode_js_value(options);if(arg_options.is_err())return Err(rstd::move(arg_options).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_request_adapter(value_,*arg_options);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(Promise<Option<GPUAdapter>>::from_raw(rstd::move(result).unwrap().into_value().into_raw()));
}
inline auto GPU::get_preferred_canvas_format()const->Result<GPUTextureFormat,JsError> {
auto result=webgpu_abi::webgpu_gpu_get_preferred_canvas_format(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<GPUTextureFormat>(rstd::move(result).unwrap());
}
inline auto GPUAdapter::request_device(const GPUDeviceDescriptor& descriptor={})const->Result<Promise<GPUDevice>,JsError> {
auto arg_descriptor=wasmto::encode_js_value(descriptor);if(arg_descriptor.is_err())return Err(rstd::move(arg_descriptor).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_adapter_request_device(value_,*arg_descriptor);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(Promise<GPUDevice>::from_raw(rstd::move(result).unwrap().into_value().into_raw()));
}
inline auto GPUAdapter::features()const->Result<GPUSupportedFeatures,JsError> {
auto result=webgpu_abi::webgpu_gpu_adapter_features(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<GPUSupportedFeatures>(rstd::move(result).unwrap());
}
inline auto GPUAdapter::limits()const->Result<GPUSupportedLimits,JsError> {
auto result=webgpu_abi::webgpu_gpu_adapter_limits(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<GPUSupportedLimits>(rstd::move(result).unwrap());
}
inline auto GPUSupportedFeatures::has(ref<str> value)const->Result<bool,JsError> {
auto result=webgpu_abi::webgpu_gpu_supported_features_has(value_,value);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(rstd::move(result).unwrap());
}
inline auto GPUSupportedFeatures::size()const->Result<u32,JsError> {
auto result=webgpu_abi::webgpu_gpu_supported_features_size(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(rstd::move(result).unwrap());
}
inline auto GPUSupportedLimits::max_texture_dimension2d()const->Result<u32,JsError> {
auto result=webgpu_abi::webgpu_gpu_supported_limits_max_texture_dimension2d(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(rstd::move(result).unwrap());
}
inline auto GPUSupportedLimits::max_texture_array_layers()const->Result<u32,JsError> {
auto result=webgpu_abi::webgpu_gpu_supported_limits_max_texture_array_layers(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(rstd::move(result).unwrap());
}
inline auto GPUSupportedLimits::max_bind_groups()const->Result<u32,JsError> {
auto result=webgpu_abi::webgpu_gpu_supported_limits_max_bind_groups(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(rstd::move(result).unwrap());
}
inline auto GPUSupportedLimits::max_vertex_buffers()const->Result<u32,JsError> {
auto result=webgpu_abi::webgpu_gpu_supported_limits_max_vertex_buffers(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(rstd::move(result).unwrap());
}
inline auto GPUSupportedLimits::max_vertex_attributes()const->Result<u32,JsError> {
auto result=webgpu_abi::webgpu_gpu_supported_limits_max_vertex_attributes(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(rstd::move(result).unwrap());
}
inline auto GPUSupportedLimits::max_vertex_buffer_array_stride()const->Result<u32,JsError> {
auto result=webgpu_abi::webgpu_gpu_supported_limits_max_vertex_buffer_array_stride(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(rstd::move(result).unwrap());
}
inline auto GPUSupportedLimits::max_color_attachments()const->Result<u32,JsError> {
auto result=webgpu_abi::webgpu_gpu_supported_limits_max_color_attachments(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(rstd::move(result).unwrap());
}
inline auto GPUSupportedLimits::max_buffer_size()const->Result<u64,JsError> {
auto result=webgpu_abi::webgpu_gpu_supported_limits_max_buffer_size(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<u64>(JsValue::number(rstd::move(result).unwrap()));
}
inline auto GPUSupportedLimits::max_storage_buffer_binding_size()const->Result<u64,JsError> {
auto result=webgpu_abi::webgpu_gpu_supported_limits_max_storage_buffer_binding_size(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<u64>(JsValue::number(rstd::move(result).unwrap()));
}
inline auto GPUSupportedLimits::max_compute_workgroups_per_dimension()const->Result<u32,JsError> {
auto result=webgpu_abi::webgpu_gpu_supported_limits_max_compute_workgroups_per_dimension(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(rstd::move(result).unwrap());
}
inline auto GPUDevice::features()const->Result<GPUSupportedFeatures,JsError> {
auto result=webgpu_abi::webgpu_gpu_device_features(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<GPUSupportedFeatures>(rstd::move(result).unwrap());
}
inline auto GPUDevice::limits()const->Result<GPUSupportedLimits,JsError> {
auto result=webgpu_abi::webgpu_gpu_device_limits(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<GPUSupportedLimits>(rstd::move(result).unwrap());
}
inline auto GPUDevice::queue()const->Result<GPUQueue,JsError> {
auto result=webgpu_abi::webgpu_gpu_device_queue(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<GPUQueue>(rstd::move(result).unwrap());
}
inline auto GPUDevice::create_buffer(const GPUBufferDescriptor& descriptor)const->Result<GPUBuffer,JsError> {
auto arg_descriptor=wasmto::encode_js_value(descriptor);if(arg_descriptor.is_err())return Err(rstd::move(arg_descriptor).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_device_create_buffer(value_,*arg_descriptor);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<GPUBuffer>(rstd::move(result).unwrap());
}
inline auto GPUDevice::create_texture(const GPUTextureDescriptor& descriptor)const->Result<GPUTexture,JsError> {
auto arg_descriptor=wasmto::encode_js_value(descriptor);if(arg_descriptor.is_err())return Err(rstd::move(arg_descriptor).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_device_create_texture(value_,*arg_descriptor);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<GPUTexture>(rstd::move(result).unwrap());
}
inline auto GPUDevice::create_sampler(const GPUSamplerDescriptor& descriptor={})const->Result<GPUSampler,JsError> {
auto arg_descriptor=wasmto::encode_js_value(descriptor);if(arg_descriptor.is_err())return Err(rstd::move(arg_descriptor).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_device_create_sampler(value_,*arg_descriptor);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<GPUSampler>(rstd::move(result).unwrap());
}
inline auto GPUDevice::create_bind_group_layout(const GPUBindGroupLayoutDescriptor& descriptor)const->Result<GPUBindGroupLayout,JsError> {
auto arg_descriptor=wasmto::encode_js_value(descriptor);if(arg_descriptor.is_err())return Err(rstd::move(arg_descriptor).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_device_create_bind_group_layout(value_,*arg_descriptor);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<GPUBindGroupLayout>(rstd::move(result).unwrap());
}
inline auto GPUDevice::create_pipeline_layout(const GPUPipelineLayoutDescriptor& descriptor)const->Result<GPUPipelineLayout,JsError> {
auto arg_descriptor=wasmto::encode_js_value(descriptor);if(arg_descriptor.is_err())return Err(rstd::move(arg_descriptor).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_device_create_pipeline_layout(value_,*arg_descriptor);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<GPUPipelineLayout>(rstd::move(result).unwrap());
}
inline auto GPUDevice::create_shader_module(const GPUShaderModuleDescriptor& descriptor)const->Result<GPUShaderModule,JsError> {
auto arg_descriptor=wasmto::encode_js_value(descriptor);if(arg_descriptor.is_err())return Err(rstd::move(arg_descriptor).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_device_create_shader_module(value_,*arg_descriptor);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<GPUShaderModule>(rstd::move(result).unwrap());
}
inline auto GPUDevice::create_render_pipeline(const GPURenderPipelineDescriptor& descriptor)const->Result<GPURenderPipeline,JsError> {
auto arg_descriptor=wasmto::encode_js_value(descriptor);if(arg_descriptor.is_err())return Err(rstd::move(arg_descriptor).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_device_create_render_pipeline(value_,*arg_descriptor);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<GPURenderPipeline>(rstd::move(result).unwrap());
}
inline auto GPUDevice::create_compute_pipeline(const GPUComputePipelineDescriptor& descriptor)const->Result<GPUComputePipeline,JsError> {
auto arg_descriptor=wasmto::encode_js_value(descriptor);if(arg_descriptor.is_err())return Err(rstd::move(arg_descriptor).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_device_create_compute_pipeline(value_,*arg_descriptor);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<GPUComputePipeline>(rstd::move(result).unwrap());
}
inline auto GPUDevice::create_render_pipeline_async(const GPURenderPipelineDescriptor& descriptor)const->Result<Promise<GPURenderPipeline>,JsError> {
auto arg_descriptor=wasmto::encode_js_value(descriptor);if(arg_descriptor.is_err())return Err(rstd::move(arg_descriptor).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_device_create_render_pipeline_async(value_,*arg_descriptor);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(Promise<GPURenderPipeline>::from_raw(rstd::move(result).unwrap().into_value().into_raw()));
}
inline auto GPUDevice::create_compute_pipeline_async(const GPUComputePipelineDescriptor& descriptor)const->Result<Promise<GPUComputePipeline>,JsError> {
auto arg_descriptor=wasmto::encode_js_value(descriptor);if(arg_descriptor.is_err())return Err(rstd::move(arg_descriptor).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_device_create_compute_pipeline_async(value_,*arg_descriptor);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(Promise<GPUComputePipeline>::from_raw(rstd::move(result).unwrap().into_value().into_raw()));
}
inline auto GPUDevice::create_bind_group(const GPUBindGroupDescriptor& descriptor)const->Result<GPUBindGroup,JsError> {
auto arg_descriptor=wasmto::encode_js_value(descriptor);if(arg_descriptor.is_err())return Err(rstd::move(arg_descriptor).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_device_create_bind_group(value_,*arg_descriptor);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<GPUBindGroup>(rstd::move(result).unwrap());
}
inline auto GPUDevice::create_command_encoder(const GPUCommandEncoderDescriptor& descriptor={})const->Result<GPUCommandEncoder,JsError> {
auto arg_descriptor=wasmto::encode_js_value(descriptor);if(arg_descriptor.is_err())return Err(rstd::move(arg_descriptor).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_device_create_command_encoder(value_,*arg_descriptor);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<GPUCommandEncoder>(rstd::move(result).unwrap());
}
inline auto GPUDevice::destroy()const->Result<empty,JsError> {
auto result=webgpu_abi::webgpu_gpu_device_destroy(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPUDevice::push_error_scope(GPUErrorFilter filter)const->Result<empty,JsError> {
auto arg_filter=wasmto::encode_js_value(filter);if(arg_filter.is_err())return Err(rstd::move(arg_filter).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_device_push_error_scope(value_,*arg_filter);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPUDevice::pop_error_scope()const->Result<Promise<Option<GPUError>>,JsError> {
auto result=webgpu_abi::webgpu_gpu_device_pop_error_scope(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(Promise<Option<GPUError>>::from_raw(rstd::move(result).unwrap().into_value().into_raw()));
}
inline auto GPUDevice::lost()const->Result<Promise<GPUDeviceLostInfo>,JsError> {
auto result=webgpu_abi::webgpu_gpu_device_lost(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(Promise<GPUDeviceLostInfo>::from_raw(rstd::move(result).unwrap().into_value().into_raw()));
}
inline auto GPUShaderModule::get_compilation_info()const->Result<Promise<GPUCompilationInfo>,JsError> {
auto result=webgpu_abi::webgpu_gpu_shader_module_get_compilation_info(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(Promise<GPUCompilationInfo>::from_raw(rstd::move(result).unwrap().into_value().into_raw()));
}
inline auto GPUCompilationInfo::messages()const->Result<Vec<GPUCompilationMessage>,JsError> {
auto result=webgpu_abi::webgpu_gpu_compilation_info_messages(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<Vec<GPUCompilationMessage>>(rstd::move(result).unwrap());
}
inline auto GPUCompilationMessage::message()const->Result<String,JsError> {
auto result=webgpu_abi::webgpu_gpu_compilation_message_message(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(rstd::move(result).unwrap());
}
inline auto GPUCompilationMessage::type()const->Result<GPUCompilationMessageType,JsError> {
auto result=webgpu_abi::webgpu_gpu_compilation_message_type(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<GPUCompilationMessageType>(rstd::move(result).unwrap());
}
inline auto GPUCompilationMessage::line_num()const->Result<u64,JsError> {
auto result=webgpu_abi::webgpu_gpu_compilation_message_line_num(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<u64>(JsValue::number(rstd::move(result).unwrap()));
}
inline auto GPUCompilationMessage::line_pos()const->Result<u64,JsError> {
auto result=webgpu_abi::webgpu_gpu_compilation_message_line_pos(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<u64>(JsValue::number(rstd::move(result).unwrap()));
}
inline auto GPUCompilationMessage::offset()const->Result<u64,JsError> {
auto result=webgpu_abi::webgpu_gpu_compilation_message_offset(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<u64>(JsValue::number(rstd::move(result).unwrap()));
}
inline auto GPUCompilationMessage::length()const->Result<u64,JsError> {
auto result=webgpu_abi::webgpu_gpu_compilation_message_length(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<u64>(JsValue::number(rstd::move(result).unwrap()));
}
inline auto GPURenderPipeline::get_bind_group_layout(u32 index)const->Result<GPUBindGroupLayout,JsError> {
auto result=webgpu_abi::webgpu_gpu_render_pipeline_get_bind_group_layout(value_,index);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<GPUBindGroupLayout>(rstd::move(result).unwrap());
}
inline auto GPUComputePipeline::get_bind_group_layout(u32 index)const->Result<GPUBindGroupLayout,JsError> {
auto result=webgpu_abi::webgpu_gpu_compute_pipeline_get_bind_group_layout(value_,index);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<GPUBindGroupLayout>(rstd::move(result).unwrap());
}
inline auto GPUCanvasContext::configure(const GPUCanvasConfiguration& configuration)const->Result<empty,JsError> {
auto arg_configuration=wasmto::encode_js_value(configuration);if(arg_configuration.is_err())return Err(rstd::move(arg_configuration).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_canvas_context_configure(value_,*arg_configuration);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPUCanvasContext::unconfigure()const->Result<empty,JsError> {
auto result=webgpu_abi::webgpu_gpu_canvas_context_unconfigure(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPUCanvasContext::get_current_texture()const->Result<GPUTexture,JsError> {
auto result=webgpu_abi::webgpu_gpu_canvas_context_get_current_texture(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<GPUTexture>(rstd::move(result).unwrap());
}
inline auto GPUTexture::create_view(const GPUTextureViewDescriptor& descriptor={})const->Result<GPUTextureView,JsError> {
auto arg_descriptor=wasmto::encode_js_value(descriptor);if(arg_descriptor.is_err())return Err(rstd::move(arg_descriptor).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_texture_create_view(value_,*arg_descriptor);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<GPUTextureView>(rstd::move(result).unwrap());
}
inline auto GPUTexture::width()const->Result<u32,JsError> {
auto result=webgpu_abi::webgpu_gpu_texture_width(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(rstd::move(result).unwrap());
}
inline auto GPUTexture::height()const->Result<u32,JsError> {
auto result=webgpu_abi::webgpu_gpu_texture_height(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(rstd::move(result).unwrap());
}
inline auto GPUTexture::depth_or_array_layers()const->Result<u32,JsError> {
auto result=webgpu_abi::webgpu_gpu_texture_depth_or_array_layers(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(rstd::move(result).unwrap());
}
inline auto GPUTexture::mip_level_count()const->Result<u32,JsError> {
auto result=webgpu_abi::webgpu_gpu_texture_mip_level_count(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(rstd::move(result).unwrap());
}
inline auto GPUTexture::sample_count()const->Result<u32,JsError> {
auto result=webgpu_abi::webgpu_gpu_texture_sample_count(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(rstd::move(result).unwrap());
}
inline auto GPUTexture::format()const->Result<GPUTextureFormat,JsError> {
auto result=webgpu_abi::webgpu_gpu_texture_format(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<GPUTextureFormat>(rstd::move(result).unwrap());
}
inline auto GPUTexture::usage()const->Result<u32,JsError> {
auto result=webgpu_abi::webgpu_gpu_texture_usage(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(rstd::move(result).unwrap());
}
inline auto GPUTexture::destroy()const->Result<empty,JsError> {
auto result=webgpu_abi::webgpu_gpu_texture_destroy(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPUBuffer::size()const->Result<u64,JsError> {
auto result=webgpu_abi::webgpu_gpu_buffer_size(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<u64>(JsValue::number(rstd::move(result).unwrap()));
}
inline auto GPUBuffer::usage()const->Result<u32,JsError> {
auto result=webgpu_abi::webgpu_gpu_buffer_usage(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(rstd::move(result).unwrap());
}
inline auto GPUBuffer::map_state()const->Result<GPUBufferMapState,JsError> {
auto result=webgpu_abi::webgpu_gpu_buffer_map_state(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<GPUBufferMapState>(rstd::move(result).unwrap());
}
inline auto GPUBuffer::map_async(u32 mode,u64 offset=u64(0),const Option<u64>& size={})const->Result<Promise<empty>,JsError> {
auto arg_offset=wasmto::abi::safe_number(offset);if(arg_offset.is_err())return Err(rstd::move(arg_offset).unwrap_err());
auto arg_size=size.is_none()?Result<JsValue,JsError>(Ok(JsValue::undefined())):wasmto::encode_js_value(*size);if(arg_size.is_err())return Err(rstd::move(arg_size).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_buffer_map_async(value_,mode,*arg_offset,*arg_size);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(Promise<empty>::from_raw(rstd::move(result).unwrap().into_value().into_raw()));
}
inline auto GPUBuffer::get_mapped_range(u64 offset=u64(0),const Option<u64>& size={})const->Result<wasmto::ArrayBuffer,JsError> {
auto arg_offset=wasmto::abi::safe_number(offset);if(arg_offset.is_err())return Err(rstd::move(arg_offset).unwrap_err());
auto arg_size=size.is_none()?Result<JsValue,JsError>(Ok(JsValue::undefined())):wasmto::encode_js_value(*size);if(arg_size.is_err())return Err(rstd::move(arg_size).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_buffer_get_mapped_range(value_,*arg_offset,*arg_size);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<wasmto::ArrayBuffer>(rstd::move(result).unwrap());
}
inline auto GPUBuffer::unmap()const->Result<empty,JsError> {
auto result=webgpu_abi::webgpu_gpu_buffer_unmap(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPUBuffer::destroy()const->Result<empty,JsError> {
auto result=webgpu_abi::webgpu_gpu_buffer_destroy(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPUQueue::submit(slice<GPUCommandBuffer> commandBuffers)const->Result<empty,JsError> {
auto arg_commandBuffers=wasmto::encode_js_sequence(commandBuffers);if(arg_commandBuffers.is_err())return Err(rstd::move(arg_commandBuffers).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_queue_submit(value_,*arg_commandBuffers);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPUQueue::on_submitted_work_done()const->Result<Promise<empty>,JsError> {
auto result=webgpu_abi::webgpu_gpu_queue_on_submitted_work_done(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(Promise<empty>::from_raw(rstd::move(result).unwrap().into_value().into_raw()));
}
inline auto GPUQueue::write_buffer_bytes(const GPUBuffer& buffer,u64 bufferOffset,slice<byte> data,u64 dataOffset=u64(0),const Option<u64>& size={})const->Result<empty,JsError> {
auto arg_bufferOffset=wasmto::abi::safe_number(bufferOffset);if(arg_bufferOffset.is_err())return Err(rstd::move(arg_bufferOffset).unwrap_err());
auto arg_dataOffset=wasmto::abi::safe_number(dataOffset);if(arg_dataOffset.is_err())return Err(rstd::move(arg_dataOffset).unwrap_err());
auto arg_size=size.is_none()?Result<JsValue,JsError>(Ok(JsValue::undefined())):wasmto::encode_js_value(*size);if(arg_size.is_err())return Err(rstd::move(arg_size).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_queue_write_buffer_bytes(value_,buffer.value(),*arg_bufferOffset,wasmto::BorrowedBytes(data),*arg_dataOffset,*arg_size);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPUQueue::write_buffer_f32(const GPUBuffer& buffer,u64 bufferOffset,slice<f32> data,u64 dataOffset=u64(0),const Option<u64>& size={})const->Result<empty,JsError> {
auto arg_bufferOffset=wasmto::abi::safe_number(bufferOffset);if(arg_bufferOffset.is_err())return Err(rstd::move(arg_bufferOffset).unwrap_err());
auto arg_dataOffset=wasmto::abi::safe_number(dataOffset);if(arg_dataOffset.is_err())return Err(rstd::move(arg_dataOffset).unwrap_err());
auto arg_size=size.is_none()?Result<JsValue,JsError>(Ok(JsValue::undefined())):wasmto::encode_js_value(*size);if(arg_size.is_err())return Err(rstd::move(arg_size).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_queue_write_buffer_f32(value_,buffer.value(),*arg_bufferOffset,data,*arg_dataOffset,*arg_size);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPUQueue::write_buffer_u32(const GPUBuffer& buffer,u64 bufferOffset,slice<u32> data,u64 dataOffset=u64(0),const Option<u64>& size={})const->Result<empty,JsError> {
auto arg_bufferOffset=wasmto::abi::safe_number(bufferOffset);if(arg_bufferOffset.is_err())return Err(rstd::move(arg_bufferOffset).unwrap_err());
auto arg_dataOffset=wasmto::abi::safe_number(dataOffset);if(arg_dataOffset.is_err())return Err(rstd::move(arg_dataOffset).unwrap_err());
auto arg_size=size.is_none()?Result<JsValue,JsError>(Ok(JsValue::undefined())):wasmto::encode_js_value(*size);if(arg_size.is_err())return Err(rstd::move(arg_size).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_queue_write_buffer_u32(value_,buffer.value(),*arg_bufferOffset,data,*arg_dataOffset,*arg_size);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPUQueue::write_texture_bytes(const GPUTexelCopyTextureInfo& destination,slice<byte> data,const GPUTexelCopyBufferLayout& dataLayout,const wasmto::Union<Vec<u32>,GPUExtent3DDict>& size)const->Result<empty,JsError> {
auto arg_destination=wasmto::encode_js_value(destination);if(arg_destination.is_err())return Err(rstd::move(arg_destination).unwrap_err());
auto arg_dataLayout=wasmto::encode_js_value(dataLayout);if(arg_dataLayout.is_err())return Err(rstd::move(arg_dataLayout).unwrap_err());
auto arg_size=wasmto::encode_js_value(size);if(arg_size.is_err())return Err(rstd::move(arg_size).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_queue_write_texture_bytes(value_,*arg_destination,wasmto::BorrowedBytes(data),*arg_dataLayout,*arg_size);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPUCommandEncoder::begin_render_pass(const GPURenderPassDescriptor& descriptor)const->Result<GPURenderPassEncoder,JsError> {
auto arg_descriptor=wasmto::encode_js_value(descriptor);if(arg_descriptor.is_err())return Err(rstd::move(arg_descriptor).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_command_encoder_begin_render_pass(value_,*arg_descriptor);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<GPURenderPassEncoder>(rstd::move(result).unwrap());
}
inline auto GPUCommandEncoder::begin_compute_pass(const GPUComputePassDescriptor& descriptor={})const->Result<GPUComputePassEncoder,JsError> {
auto arg_descriptor=wasmto::encode_js_value(descriptor);if(arg_descriptor.is_err())return Err(rstd::move(arg_descriptor).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_command_encoder_begin_compute_pass(value_,*arg_descriptor);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<GPUComputePassEncoder>(rstd::move(result).unwrap());
}
inline auto GPUCommandEncoder::copy_buffer_to_buffer(const GPUBuffer& source,u64 sourceOffset,const GPUBuffer& destination,u64 destinationOffset,const Option<u64>& size={})const->Result<empty,JsError> {
auto arg_sourceOffset=wasmto::abi::safe_number(sourceOffset);if(arg_sourceOffset.is_err())return Err(rstd::move(arg_sourceOffset).unwrap_err());
auto arg_destinationOffset=wasmto::abi::safe_number(destinationOffset);if(arg_destinationOffset.is_err())return Err(rstd::move(arg_destinationOffset).unwrap_err());
auto arg_size=size.is_none()?Result<JsValue,JsError>(Ok(JsValue::undefined())):wasmto::encode_js_value(*size);if(arg_size.is_err())return Err(rstd::move(arg_size).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_command_encoder_copy_buffer_to_buffer(value_,source.value(),*arg_sourceOffset,destination.value(),*arg_destinationOffset,*arg_size);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPUCommandEncoder::copy_buffer_to_texture(const GPUTexelCopyBufferInfo& source,const GPUTexelCopyTextureInfo& destination,const wasmto::Union<Vec<u32>,GPUExtent3DDict>& copySize)const->Result<empty,JsError> {
auto arg_source=wasmto::encode_js_value(source);if(arg_source.is_err())return Err(rstd::move(arg_source).unwrap_err());
auto arg_destination=wasmto::encode_js_value(destination);if(arg_destination.is_err())return Err(rstd::move(arg_destination).unwrap_err());
auto arg_copySize=wasmto::encode_js_value(copySize);if(arg_copySize.is_err())return Err(rstd::move(arg_copySize).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_command_encoder_copy_buffer_to_texture(value_,*arg_source,*arg_destination,*arg_copySize);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPUCommandEncoder::copy_texture_to_buffer(const GPUTexelCopyTextureInfo& source,const GPUTexelCopyBufferInfo& destination,const wasmto::Union<Vec<u32>,GPUExtent3DDict>& copySize)const->Result<empty,JsError> {
auto arg_source=wasmto::encode_js_value(source);if(arg_source.is_err())return Err(rstd::move(arg_source).unwrap_err());
auto arg_destination=wasmto::encode_js_value(destination);if(arg_destination.is_err())return Err(rstd::move(arg_destination).unwrap_err());
auto arg_copySize=wasmto::encode_js_value(copySize);if(arg_copySize.is_err())return Err(rstd::move(arg_copySize).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_command_encoder_copy_texture_to_buffer(value_,*arg_source,*arg_destination,*arg_copySize);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPUCommandEncoder::copy_texture_to_texture(const GPUTexelCopyTextureInfo& source,const GPUTexelCopyTextureInfo& destination,const wasmto::Union<Vec<u32>,GPUExtent3DDict>& copySize)const->Result<empty,JsError> {
auto arg_source=wasmto::encode_js_value(source);if(arg_source.is_err())return Err(rstd::move(arg_source).unwrap_err());
auto arg_destination=wasmto::encode_js_value(destination);if(arg_destination.is_err())return Err(rstd::move(arg_destination).unwrap_err());
auto arg_copySize=wasmto::encode_js_value(copySize);if(arg_copySize.is_err())return Err(rstd::move(arg_copySize).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_command_encoder_copy_texture_to_texture(value_,*arg_source,*arg_destination,*arg_copySize);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPUCommandEncoder::clear_buffer(const GPUBuffer& buffer,u64 offset=u64(0),const Option<u64>& size={})const->Result<empty,JsError> {
auto arg_offset=wasmto::abi::safe_number(offset);if(arg_offset.is_err())return Err(rstd::move(arg_offset).unwrap_err());
auto arg_size=size.is_none()?Result<JsValue,JsError>(Ok(JsValue::undefined())):wasmto::encode_js_value(*size);if(arg_size.is_err())return Err(rstd::move(arg_size).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_command_encoder_clear_buffer(value_,buffer.value(),*arg_offset,*arg_size);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPUCommandEncoder::finish(const GPUCommandBufferDescriptor& descriptor={})const->Result<GPUCommandBuffer,JsError> {
auto arg_descriptor=wasmto::encode_js_value(descriptor);if(arg_descriptor.is_err())return Err(rstd::move(arg_descriptor).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_command_encoder_finish(value_,*arg_descriptor);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<GPUCommandBuffer>(rstd::move(result).unwrap());
}
inline auto GPURenderPassEncoder::set_pipeline(const GPURenderPipeline& pipeline)const->Result<empty,JsError> {
auto result=webgpu_abi::webgpu_gpu_render_pass_encoder_set_pipeline(value_,pipeline.value());
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPURenderPassEncoder::set_bind_group(u32 index,const Option<GPUBindGroup>& bindGroup,slice<u32> dynamicOffsets={})const->Result<empty,JsError> {
auto arg_dynamicOffsets=wasmto::encode_js_sequence(dynamicOffsets);if(arg_dynamicOffsets.is_err())return Err(rstd::move(arg_dynamicOffsets).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_render_pass_encoder_set_bind_group(value_,index,bindGroup.is_some()?bindGroup->value():JsValue::null(),*arg_dynamicOffsets);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPURenderPassEncoder::set_viewport(f32 x,f32 y,f32 width,f32 height,f32 minDepth,f32 maxDepth)const->Result<empty,JsError> {
auto result=webgpu_abi::webgpu_gpu_render_pass_encoder_set_viewport(value_,x,y,width,height,minDepth,maxDepth);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPURenderPassEncoder::set_scissor_rect(u32 x,u32 y,u32 width,u32 height)const->Result<empty,JsError> {
auto result=webgpu_abi::webgpu_gpu_render_pass_encoder_set_scissor_rect(value_,x,y,width,height);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPURenderPassEncoder::set_blend_constant(const wasmto::Union<Vec<f64>,GPUColorDict>& color)const->Result<empty,JsError> {
auto arg_color=wasmto::encode_js_value(color);if(arg_color.is_err())return Err(rstd::move(arg_color).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_render_pass_encoder_set_blend_constant(value_,*arg_color);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPURenderPassEncoder::set_stencil_reference(u32 reference)const->Result<empty,JsError> {
auto result=webgpu_abi::webgpu_gpu_render_pass_encoder_set_stencil_reference(value_,reference);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPURenderPassEncoder::set_index_buffer(const GPUBuffer& buffer,GPUIndexFormat indexFormat,u64 offset=u64(0),const Option<u64>& size={})const->Result<empty,JsError> {
auto arg_indexFormat=wasmto::encode_js_value(indexFormat);if(arg_indexFormat.is_err())return Err(rstd::move(arg_indexFormat).unwrap_err());
auto arg_offset=wasmto::abi::safe_number(offset);if(arg_offset.is_err())return Err(rstd::move(arg_offset).unwrap_err());
auto arg_size=size.is_none()?Result<JsValue,JsError>(Ok(JsValue::undefined())):wasmto::encode_js_value(*size);if(arg_size.is_err())return Err(rstd::move(arg_size).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_render_pass_encoder_set_index_buffer(value_,buffer.value(),*arg_indexFormat,*arg_offset,*arg_size);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPURenderPassEncoder::set_vertex_buffer(u32 slot,const Option<GPUBuffer>& buffer,u64 offset=u64(0),const Option<u64>& size={})const->Result<empty,JsError> {
auto arg_offset=wasmto::abi::safe_number(offset);if(arg_offset.is_err())return Err(rstd::move(arg_offset).unwrap_err());
auto arg_size=size.is_none()?Result<JsValue,JsError>(Ok(JsValue::undefined())):wasmto::encode_js_value(*size);if(arg_size.is_err())return Err(rstd::move(arg_size).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_render_pass_encoder_set_vertex_buffer(value_,slot,buffer.is_some()?buffer->value():JsValue::null(),*arg_offset,*arg_size);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPURenderPassEncoder::draw(u32 vertexCount,u32 instanceCount=u32(1),u32 firstVertex=u32(0),u32 firstInstance=u32(0))const->Result<empty,JsError> {
auto result=webgpu_abi::webgpu_gpu_render_pass_encoder_draw(value_,vertexCount,instanceCount,firstVertex,firstInstance);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPURenderPassEncoder::draw_indexed(u32 indexCount,u32 instanceCount=u32(1),u32 firstIndex=u32(0),i32 baseVertex=i32(0),u32 firstInstance=u32(0))const->Result<empty,JsError> {
auto result=webgpu_abi::webgpu_gpu_render_pass_encoder_draw_indexed(value_,indexCount,instanceCount,firstIndex,baseVertex,firstInstance);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPURenderPassEncoder::draw_indirect(const GPUBuffer& indirectBuffer,u64 indirectOffset)const->Result<empty,JsError> {
auto arg_indirectOffset=wasmto::abi::safe_number(indirectOffset);if(arg_indirectOffset.is_err())return Err(rstd::move(arg_indirectOffset).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_render_pass_encoder_draw_indirect(value_,indirectBuffer.value(),*arg_indirectOffset);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPURenderPassEncoder::draw_indexed_indirect(const GPUBuffer& indirectBuffer,u64 indirectOffset)const->Result<empty,JsError> {
auto arg_indirectOffset=wasmto::abi::safe_number(indirectOffset);if(arg_indirectOffset.is_err())return Err(rstd::move(arg_indirectOffset).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_render_pass_encoder_draw_indexed_indirect(value_,indirectBuffer.value(),*arg_indirectOffset);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPURenderPassEncoder::end()const->Result<empty,JsError> {
auto result=webgpu_abi::webgpu_gpu_render_pass_encoder_end(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPUComputePassEncoder::set_pipeline(const GPUComputePipeline& pipeline)const->Result<empty,JsError> {
auto result=webgpu_abi::webgpu_gpu_compute_pass_encoder_set_pipeline(value_,pipeline.value());
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPUComputePassEncoder::set_bind_group(u32 index,const Option<GPUBindGroup>& bindGroup,slice<u32> dynamicOffsets={})const->Result<empty,JsError> {
auto arg_dynamicOffsets=wasmto::encode_js_sequence(dynamicOffsets);if(arg_dynamicOffsets.is_err())return Err(rstd::move(arg_dynamicOffsets).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_compute_pass_encoder_set_bind_group(value_,index,bindGroup.is_some()?bindGroup->value():JsValue::null(),*arg_dynamicOffsets);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPUComputePassEncoder::dispatch_workgroups(u32 workgroupCountX,u32 workgroupCountY=u32(1),u32 workgroupCountZ=u32(1))const->Result<empty,JsError> {
auto result=webgpu_abi::webgpu_gpu_compute_pass_encoder_dispatch_workgroups(value_,workgroupCountX,workgroupCountY,workgroupCountZ);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPUComputePassEncoder::dispatch_workgroups_indirect(const GPUBuffer& indirectBuffer,u64 indirectOffset)const->Result<empty,JsError> {
auto arg_indirectOffset=wasmto::abi::safe_number(indirectOffset);if(arg_indirectOffset.is_err())return Err(rstd::move(arg_indirectOffset).unwrap_err());
auto result=webgpu_abi::webgpu_gpu_compute_pass_encoder_dispatch_workgroups_indirect(value_,indirectBuffer.value(),*arg_indirectOffset);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPUComputePassEncoder::end()const->Result<empty,JsError> {
auto result=webgpu_abi::webgpu_gpu_compute_pass_encoder_end(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto GPUError::message()const->Result<String,JsError> {
auto result=webgpu_abi::webgpu_gpu_error_message(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(rstd::move(result).unwrap());
}
inline auto GPUDeviceLostInfo::reason()const->Result<GPUDeviceLostReason,JsError> {
auto result=webgpu_abi::webgpu_gpu_device_lost_info_reason(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<GPUDeviceLostReason>(rstd::move(result).unwrap());
}
inline auto GPUDeviceLostInfo::message()const->Result<String,JsError> {
auto result=webgpu_abi::webgpu_gpu_device_lost_info_message(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(rstd::move(result).unwrap());
}

#endif
}
export namespace rstd {
template<> struct Impl<wasmto::Abi,::wasmto::web::GPU>:wasmto::abi::Handle<::wasmto::web::GPU,wasmto::abi::Kind::JsValue>{};
template<> struct Impl<wasmto::Abi,::wasmto::web::GPUAdapter>:wasmto::abi::Handle<::wasmto::web::GPUAdapter,wasmto::abi::Kind::JsValue>{};
template<> struct Impl<wasmto::Abi,::wasmto::web::GPUSupportedFeatures>:wasmto::abi::Handle<::wasmto::web::GPUSupportedFeatures,wasmto::abi::Kind::JsValue>{};
template<> struct Impl<wasmto::Abi,::wasmto::web::GPUSupportedLimits>:wasmto::abi::Handle<::wasmto::web::GPUSupportedLimits,wasmto::abi::Kind::JsValue>{};
template<> struct Impl<wasmto::Abi,::wasmto::web::GPUDevice>:wasmto::abi::Handle<::wasmto::web::GPUDevice,wasmto::abi::Kind::JsValue>{};
template<> struct Impl<wasmto::Abi,::wasmto::web::GPUShaderModule>:wasmto::abi::Handle<::wasmto::web::GPUShaderModule,wasmto::abi::Kind::JsValue>{};
template<> struct Impl<wasmto::Abi,::wasmto::web::GPUCompilationInfo>:wasmto::abi::Handle<::wasmto::web::GPUCompilationInfo,wasmto::abi::Kind::JsValue>{};
template<> struct Impl<wasmto::Abi,::wasmto::web::GPUCompilationMessage>:wasmto::abi::Handle<::wasmto::web::GPUCompilationMessage,wasmto::abi::Kind::JsValue>{};
template<> struct Impl<wasmto::Abi,::wasmto::web::GPURenderPipeline>:wasmto::abi::Handle<::wasmto::web::GPURenderPipeline,wasmto::abi::Kind::JsValue>{};
template<> struct Impl<wasmto::Abi,::wasmto::web::GPUComputePipeline>:wasmto::abi::Handle<::wasmto::web::GPUComputePipeline,wasmto::abi::Kind::JsValue>{};
template<> struct Impl<wasmto::Abi,::wasmto::web::GPUCanvasContext>:wasmto::abi::Handle<::wasmto::web::GPUCanvasContext,wasmto::abi::Kind::JsValue>{};
template<> struct Impl<wasmto::Abi,::wasmto::web::GPUTexture>:wasmto::abi::Handle<::wasmto::web::GPUTexture,wasmto::abi::Kind::JsValue>{};
template<> struct Impl<wasmto::Abi,::wasmto::web::GPUBuffer>:wasmto::abi::Handle<::wasmto::web::GPUBuffer,wasmto::abi::Kind::JsValue>{};
template<> struct Impl<wasmto::Abi,::wasmto::web::GPUQueue>:wasmto::abi::Handle<::wasmto::web::GPUQueue,wasmto::abi::Kind::JsValue>{};
template<> struct Impl<wasmto::Abi,::wasmto::web::GPUCommandEncoder>:wasmto::abi::Handle<::wasmto::web::GPUCommandEncoder,wasmto::abi::Kind::JsValue>{};
template<> struct Impl<wasmto::Abi,::wasmto::web::GPURenderPassEncoder>:wasmto::abi::Handle<::wasmto::web::GPURenderPassEncoder,wasmto::abi::Kind::JsValue>{};
template<> struct Impl<wasmto::Abi,::wasmto::web::GPUComputePassEncoder>:wasmto::abi::Handle<::wasmto::web::GPUComputePassEncoder,wasmto::abi::Kind::JsValue>{};
template<> struct Impl<wasmto::Abi,::wasmto::web::GPUError>:wasmto::abi::Handle<::wasmto::web::GPUError,wasmto::abi::Kind::JsValue>{};
template<> struct Impl<wasmto::Abi,::wasmto::web::GPUDeviceLostInfo>:wasmto::abi::Handle<::wasmto::web::GPUDeviceLostInfo,wasmto::abi::Kind::JsValue>{};
}
// clang-format on
