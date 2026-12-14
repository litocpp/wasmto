// clang-format off
module;
#include <rstd/macro.hpp>

export module wasmto.web:webgl;
import rstd;
import wasmto;
using namespace rstd::prelude;
using namespace rstd::literals;

export namespace wasmto::web {
struct WebGLBufferTag;
using WebGLBuffer = wasmto::Handle<WebGLBufferTag>;
struct WebGLProgramTag;
using WebGLProgram = wasmto::Handle<WebGLProgramTag>;
struct WebGLShaderTag;
using WebGLShader = wasmto::Handle<WebGLShaderTag>;
struct WebGLUniformLocationTag;
using WebGLUniformLocation = wasmto::Handle<WebGLUniformLocationTag>;
struct WebGLVertexArrayObjectTag;
using WebGLVertexArrayObject = wasmto::Handle<WebGLVertexArrayObjectTag>;
}
export namespace wasmto {
}
export namespace wasmto::web {
class WebGL2RenderingContext;
struct WebGL2RenderingContextTag;
namespace webgl_abi {
#if RSTD_ARCH_WASM32 && RSTD_OS_UNKNOWN
[[pmacro::attr("wasmto::bindgen", import, method, js_name("createShader"))]]
auto webgl_web_gl2_rendering_context_create_shader(JsValue receiver,u32 type)->Result<Option<JsValue>,JsError>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("shaderSource"))]]
auto webgl_web_gl2_rendering_context_shader_source(JsValue receiver,JsValue shader,ref<str> source)->Result<empty,JsError>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("compileShader"))]]
auto webgl_web_gl2_rendering_context_compile_shader(JsValue receiver,JsValue shader)->Result<empty,JsError>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("getShaderParameter"))]]
auto webgl_web_gl2_rendering_context_get_shader_parameter(JsValue receiver,JsValue shader,u32 pname)->Result<JsValue,JsError>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("getShaderInfoLog"))]]
auto webgl_web_gl2_rendering_context_get_shader_info_log(JsValue receiver,JsValue shader)->Result<Option<String>,JsError>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("deleteShader"))]]
auto webgl_web_gl2_rendering_context_delete_shader(JsValue receiver,JsValue shader)->Result<empty,JsError>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("createProgram"))]]
auto webgl_web_gl2_rendering_context_create_program(JsValue receiver)->Result<Option<JsValue>,JsError>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("attachShader"))]]
auto webgl_web_gl2_rendering_context_attach_shader(JsValue receiver,JsValue program,JsValue shader)->Result<empty,JsError>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("linkProgram"))]]
auto webgl_web_gl2_rendering_context_link_program(JsValue receiver,JsValue program)->Result<empty,JsError>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("getProgramParameter"))]]
auto webgl_web_gl2_rendering_context_get_program_parameter(JsValue receiver,JsValue program,u32 pname)->Result<JsValue,JsError>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("getProgramInfoLog"))]]
auto webgl_web_gl2_rendering_context_get_program_info_log(JsValue receiver,JsValue program)->Result<Option<String>,JsError>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("useProgram"))]]
auto webgl_web_gl2_rendering_context_use_program(JsValue receiver,JsValue program)->Result<empty,JsError>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("deleteProgram"))]]
auto webgl_web_gl2_rendering_context_delete_program(JsValue receiver,JsValue program)->Result<empty,JsError>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("createBuffer"))]]
auto webgl_web_gl2_rendering_context_create_buffer(JsValue receiver)->Result<Option<JsValue>,JsError>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("bindBuffer"))]]
auto webgl_web_gl2_rendering_context_bind_buffer(JsValue receiver,u32 target,JsValue buffer)->Result<empty,JsError>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("bufferData"))]]
auto webgl_web_gl2_rendering_context_buffer_data_f32(JsValue receiver,u32 target,slice<f32> srcData,u32 usage)->Result<empty,JsError>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("bufferData"))]]
auto webgl_web_gl2_rendering_context_buffer_data_u32(JsValue receiver,u32 target,slice<u32> srcData,u32 usage)->Result<empty,JsError>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("bufferData"))]]
auto webgl_web_gl2_rendering_context_buffer_data_bytes(JsValue receiver,u32 target,wasmto::BorrowedBytes srcData,u32 usage)->Result<empty,JsError>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("deleteBuffer"))]]
auto webgl_web_gl2_rendering_context_delete_buffer(JsValue receiver,JsValue buffer)->Result<empty,JsError>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("createVertexArray"))]]
auto webgl_web_gl2_rendering_context_create_vertex_array(JsValue receiver)->Result<Option<JsValue>,JsError>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("bindVertexArray"))]]
auto webgl_web_gl2_rendering_context_bind_vertex_array(JsValue receiver,JsValue array)->Result<empty,JsError>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("deleteVertexArray"))]]
auto webgl_web_gl2_rendering_context_delete_vertex_array(JsValue receiver,JsValue vertexArray)->Result<empty,JsError>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("getAttribLocation"))]]
auto webgl_web_gl2_rendering_context_get_attrib_location(JsValue receiver,JsValue program,ref<str> name)->Result<i32,JsError>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("enableVertexAttribArray"))]]
auto webgl_web_gl2_rendering_context_enable_vertex_attrib_array(JsValue receiver,u32 index)->Result<empty,JsError>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("vertexAttribPointer"))]]
auto webgl_web_gl2_rendering_context_vertex_attrib_pointer(JsValue receiver,u32 index,i32 size,u32 type,bool normalized,i32 stride,f64 offset)->Result<empty,JsError>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("getUniformLocation"))]]
auto webgl_web_gl2_rendering_context_get_uniform_location(JsValue receiver,JsValue program,ref<str> name)->Result<Option<JsValue>,JsError>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("uniformMatrix4fv"))]]
auto webgl_web_gl2_rendering_context_uniform_matrix4fv(JsValue receiver,JsValue location,bool transpose,slice<f32> data,f64 srcOffset,u32 srcLength)->Result<empty,JsError>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("viewport"))]]
auto webgl_web_gl2_rendering_context_viewport(JsValue receiver,i32 x,i32 y,i32 width,i32 height)->Result<empty,JsError>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("clearColor"))]]
auto webgl_web_gl2_rendering_context_clear_color(JsValue receiver,f32 red,f32 green,f32 blue,f32 alpha)->Result<empty,JsError>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("clear"))]]
auto webgl_web_gl2_rendering_context_clear(JsValue receiver,u32 mask)->Result<empty,JsError>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("drawElements"))]]
auto webgl_web_gl2_rendering_context_draw_elements(JsValue receiver,u32 mode,i32 count,u32 type,f64 offset)->Result<empty,JsError>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("getError"))]]
auto webgl_web_gl2_rendering_context_get_error(JsValue receiver)->Result<u32,JsError>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("isContextLost"))]]
auto webgl_web_gl2_rendering_context_is_context_lost(JsValue receiver)->Result<bool,JsError>;
[[pmacro::attr("wasmto::bindgen", import, method, js_name("readPixels"))]]
auto webgl_web_gl2_rendering_context_read_pixels(JsValue receiver,i32 x,i32 y,i32 width,i32 height,u32 format,u32 type,mut_ref<byte[]> dstData)->Result<empty,JsError>;
#endif
}
class WebGL2RenderingContext {
public:
explicit WebGL2RenderingContext(JsValue value):value_(rstd::move(value)){}
explicit WebGL2RenderingContext(wasmto::Handle<WebGL2RenderingContextTag> value):value_(value.into_value()){}
static auto from_raw(u32 value)->WebGL2RenderingContext {return WebGL2RenderingContext(JsValue::from_raw(value));}
auto raw()const->u32{return value_.raw();}
auto value()const->const JsValue&{return value_;}
auto into_value()->JsValue{return rstd::move(value_);}
inline static constexpr u32 VERTEX_SHADER=u32(0x8B31);
inline static constexpr u32 FRAGMENT_SHADER=u32(0x8B30);
inline static constexpr u32 COMPILE_STATUS=u32(0x8B81);
inline static constexpr u32 LINK_STATUS=u32(0x8B82);
inline static constexpr u32 ARRAY_BUFFER=u32(0x8892);
inline static constexpr u32 ELEMENT_ARRAY_BUFFER=u32(0x8893);
inline static constexpr u32 STATIC_DRAW=u32(0x88E4);
inline static constexpr u32 FLOAT=u32(0x1406);
inline static constexpr u32 UNSIGNED_INT=u32(0x1405);
inline static constexpr u32 UNSIGNED_BYTE=u32(0x1401);
inline static constexpr u32 TRIANGLES=u32(0x0004);
inline static constexpr u32 COLOR_BUFFER_BIT=u32(0x00004000);
inline static constexpr u32 RGBA=u32(0x1908);
inline static constexpr u32 NO_ERROR=u32(0);
auto create_shader(u32 type)const->Result<Option<WebGLShader>,JsError>;
auto shader_source(const WebGLShader& shader,ref<str> source)const->Result<empty,JsError>;
auto compile_shader(const WebGLShader& shader)const->Result<empty,JsError>;
auto get_shader_parameter(const WebGLShader& shader,u32 pname)const->Result<JsValue,JsError>;
auto get_shader_info_log(const WebGLShader& shader)const->Result<Option<String>,JsError>;
auto delete_shader(const Option<WebGLShader>& shader)const->Result<empty,JsError>;
auto create_program()const->Result<Option<WebGLProgram>,JsError>;
auto attach_shader(const WebGLProgram& program,const WebGLShader& shader)const->Result<empty,JsError>;
auto link_program(const WebGLProgram& program)const->Result<empty,JsError>;
auto get_program_parameter(const WebGLProgram& program,u32 pname)const->Result<JsValue,JsError>;
auto get_program_info_log(const WebGLProgram& program)const->Result<Option<String>,JsError>;
auto use_program(const Option<WebGLProgram>& program)const->Result<empty,JsError>;
auto delete_program(const Option<WebGLProgram>& program)const->Result<empty,JsError>;
auto create_buffer()const->Result<Option<WebGLBuffer>,JsError>;
auto bind_buffer(u32 target,const Option<WebGLBuffer>& buffer)const->Result<empty,JsError>;
auto buffer_data_f32(u32 target,slice<f32> srcData,u32 usage)const->Result<empty,JsError>;
auto buffer_data_u32(u32 target,slice<u32> srcData,u32 usage)const->Result<empty,JsError>;
auto buffer_data_bytes(u32 target,slice<byte> srcData,u32 usage)const->Result<empty,JsError>;
auto delete_buffer(const Option<WebGLBuffer>& buffer)const->Result<empty,JsError>;
auto create_vertex_array()const->Result<Option<WebGLVertexArrayObject>,JsError>;
auto bind_vertex_array(const Option<WebGLVertexArrayObject>& array)const->Result<empty,JsError>;
auto delete_vertex_array(const Option<WebGLVertexArrayObject>& vertexArray)const->Result<empty,JsError>;
auto get_attrib_location(const WebGLProgram& program,ref<str> name)const->Result<i32,JsError>;
auto enable_vertex_attrib_array(u32 index)const->Result<empty,JsError>;
auto vertex_attrib_pointer(u32 index,i32 size,u32 type,bool normalized,i32 stride,i64 offset)const->Result<empty,JsError>;
auto get_uniform_location(const WebGLProgram& program,ref<str> name)const->Result<Option<WebGLUniformLocation>,JsError>;
auto uniform_matrix4fv(const Option<WebGLUniformLocation>& location,bool transpose,slice<f32> data,u64 srcOffset,u32 srcLength)const->Result<empty,JsError>;
auto viewport(i32 x,i32 y,i32 width,i32 height)const->Result<empty,JsError>;
auto clear_color(f32 red,f32 green,f32 blue,f32 alpha)const->Result<empty,JsError>;
auto clear(u32 mask)const->Result<empty,JsError>;
auto draw_elements(u32 mode,i32 count,u32 type,i64 offset)const->Result<empty,JsError>;
auto get_error()const->Result<u32,JsError>;
auto is_context_lost()const->Result<bool,JsError>;
auto read_pixels(i32 x,i32 y,i32 width,i32 height,u32 format,u32 type,mut_ref<byte[]> dstData)const->Result<empty,JsError>;
private:
JsValue value_;
};
#if RSTD_ARCH_WASM32 && RSTD_OS_UNKNOWN
inline auto WebGL2RenderingContext::create_shader(u32 type)const->Result<Option<WebGLShader>,JsError> {
auto result=webgl_abi::webgl_web_gl2_rendering_context_create_shader(value_,type);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
auto value=rstd::move(result).unwrap();
if(value.is_none())return Ok(Option<WebGLShader>{});return Ok(Some(WebGLShader::from_raw(rstd::move(*value).into_raw())));
}
inline auto WebGL2RenderingContext::shader_source(const WebGLShader& shader,ref<str> source)const->Result<empty,JsError> {
auto result=webgl_abi::webgl_web_gl2_rendering_context_shader_source(value_,shader.value(),source);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto WebGL2RenderingContext::compile_shader(const WebGLShader& shader)const->Result<empty,JsError> {
auto result=webgl_abi::webgl_web_gl2_rendering_context_compile_shader(value_,shader.value());
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto WebGL2RenderingContext::get_shader_parameter(const WebGLShader& shader,u32 pname)const->Result<JsValue,JsError> {
auto result=webgl_abi::webgl_web_gl2_rendering_context_get_shader_parameter(value_,shader.value(),pname);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<JsValue>(rstd::move(result).unwrap());
}
inline auto WebGL2RenderingContext::get_shader_info_log(const WebGLShader& shader)const->Result<Option<String>,JsError> {
auto result=webgl_abi::webgl_web_gl2_rendering_context_get_shader_info_log(value_,shader.value());
if(result.is_err())return Err(rstd::move(result).unwrap_err());
auto value=rstd::move(result).unwrap();
if(value.is_none())return Ok(Option<String>{});return Ok(Some(rstd::move(*value)));
}
inline auto WebGL2RenderingContext::delete_shader(const Option<WebGLShader>& shader)const->Result<empty,JsError> {
auto result=webgl_abi::webgl_web_gl2_rendering_context_delete_shader(value_,shader.is_some()?shader->value():JsValue::null());
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto WebGL2RenderingContext::create_program()const->Result<Option<WebGLProgram>,JsError> {
auto result=webgl_abi::webgl_web_gl2_rendering_context_create_program(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
auto value=rstd::move(result).unwrap();
if(value.is_none())return Ok(Option<WebGLProgram>{});return Ok(Some(WebGLProgram::from_raw(rstd::move(*value).into_raw())));
}
inline auto WebGL2RenderingContext::attach_shader(const WebGLProgram& program,const WebGLShader& shader)const->Result<empty,JsError> {
auto result=webgl_abi::webgl_web_gl2_rendering_context_attach_shader(value_,program.value(),shader.value());
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto WebGL2RenderingContext::link_program(const WebGLProgram& program)const->Result<empty,JsError> {
auto result=webgl_abi::webgl_web_gl2_rendering_context_link_program(value_,program.value());
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto WebGL2RenderingContext::get_program_parameter(const WebGLProgram& program,u32 pname)const->Result<JsValue,JsError> {
auto result=webgl_abi::webgl_web_gl2_rendering_context_get_program_parameter(value_,program.value(),pname);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return wasmto::decode_js_value<JsValue>(rstd::move(result).unwrap());
}
inline auto WebGL2RenderingContext::get_program_info_log(const WebGLProgram& program)const->Result<Option<String>,JsError> {
auto result=webgl_abi::webgl_web_gl2_rendering_context_get_program_info_log(value_,program.value());
if(result.is_err())return Err(rstd::move(result).unwrap_err());
auto value=rstd::move(result).unwrap();
if(value.is_none())return Ok(Option<String>{});return Ok(Some(rstd::move(*value)));
}
inline auto WebGL2RenderingContext::use_program(const Option<WebGLProgram>& program)const->Result<empty,JsError> {
auto result=webgl_abi::webgl_web_gl2_rendering_context_use_program(value_,program.is_some()?program->value():JsValue::null());
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto WebGL2RenderingContext::delete_program(const Option<WebGLProgram>& program)const->Result<empty,JsError> {
auto result=webgl_abi::webgl_web_gl2_rendering_context_delete_program(value_,program.is_some()?program->value():JsValue::null());
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto WebGL2RenderingContext::create_buffer()const->Result<Option<WebGLBuffer>,JsError> {
auto result=webgl_abi::webgl_web_gl2_rendering_context_create_buffer(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
auto value=rstd::move(result).unwrap();
if(value.is_none())return Ok(Option<WebGLBuffer>{});return Ok(Some(WebGLBuffer::from_raw(rstd::move(*value).into_raw())));
}
inline auto WebGL2RenderingContext::bind_buffer(u32 target,const Option<WebGLBuffer>& buffer)const->Result<empty,JsError> {
auto result=webgl_abi::webgl_web_gl2_rendering_context_bind_buffer(value_,target,buffer.is_some()?buffer->value():JsValue::null());
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto WebGL2RenderingContext::buffer_data_f32(u32 target,slice<f32> srcData,u32 usage)const->Result<empty,JsError> {
auto result=webgl_abi::webgl_web_gl2_rendering_context_buffer_data_f32(value_,target,srcData,usage);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto WebGL2RenderingContext::buffer_data_u32(u32 target,slice<u32> srcData,u32 usage)const->Result<empty,JsError> {
auto result=webgl_abi::webgl_web_gl2_rendering_context_buffer_data_u32(value_,target,srcData,usage);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto WebGL2RenderingContext::buffer_data_bytes(u32 target,slice<byte> srcData,u32 usage)const->Result<empty,JsError> {
auto result=webgl_abi::webgl_web_gl2_rendering_context_buffer_data_bytes(value_,target,wasmto::BorrowedBytes(srcData),usage);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto WebGL2RenderingContext::delete_buffer(const Option<WebGLBuffer>& buffer)const->Result<empty,JsError> {
auto result=webgl_abi::webgl_web_gl2_rendering_context_delete_buffer(value_,buffer.is_some()?buffer->value():JsValue::null());
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto WebGL2RenderingContext::create_vertex_array()const->Result<Option<WebGLVertexArrayObject>,JsError> {
auto result=webgl_abi::webgl_web_gl2_rendering_context_create_vertex_array(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
auto value=rstd::move(result).unwrap();
if(value.is_none())return Ok(Option<WebGLVertexArrayObject>{});return Ok(Some(WebGLVertexArrayObject::from_raw(rstd::move(*value).into_raw())));
}
inline auto WebGL2RenderingContext::bind_vertex_array(const Option<WebGLVertexArrayObject>& array)const->Result<empty,JsError> {
auto result=webgl_abi::webgl_web_gl2_rendering_context_bind_vertex_array(value_,array.is_some()?array->value():JsValue::null());
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto WebGL2RenderingContext::delete_vertex_array(const Option<WebGLVertexArrayObject>& vertexArray)const->Result<empty,JsError> {
auto result=webgl_abi::webgl_web_gl2_rendering_context_delete_vertex_array(value_,vertexArray.is_some()?vertexArray->value():JsValue::null());
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto WebGL2RenderingContext::get_attrib_location(const WebGLProgram& program,ref<str> name)const->Result<i32,JsError> {
auto result=webgl_abi::webgl_web_gl2_rendering_context_get_attrib_location(value_,program.value(),name);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(rstd::move(result).unwrap());
}
inline auto WebGL2RenderingContext::enable_vertex_attrib_array(u32 index)const->Result<empty,JsError> {
auto result=webgl_abi::webgl_web_gl2_rendering_context_enable_vertex_attrib_array(value_,index);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto WebGL2RenderingContext::vertex_attrib_pointer(u32 index,i32 size,u32 type,bool normalized,i32 stride,i64 offset)const->Result<empty,JsError> {
auto arg_offset=wasmto::abi::safe_number(offset);if(arg_offset.is_err())return Err(rstd::move(arg_offset).unwrap_err());
auto result=webgl_abi::webgl_web_gl2_rendering_context_vertex_attrib_pointer(value_,index,size,type,normalized,stride,*arg_offset);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto WebGL2RenderingContext::get_uniform_location(const WebGLProgram& program,ref<str> name)const->Result<Option<WebGLUniformLocation>,JsError> {
auto result=webgl_abi::webgl_web_gl2_rendering_context_get_uniform_location(value_,program.value(),name);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
auto value=rstd::move(result).unwrap();
if(value.is_none())return Ok(Option<WebGLUniformLocation>{});return Ok(Some(WebGLUniformLocation::from_raw(rstd::move(*value).into_raw())));
}
inline auto WebGL2RenderingContext::uniform_matrix4fv(const Option<WebGLUniformLocation>& location,bool transpose,slice<f32> data,u64 srcOffset=u64(0),u32 srcLength=u32(0))const->Result<empty,JsError> {
auto arg_srcOffset=wasmto::abi::safe_number(srcOffset);if(arg_srcOffset.is_err())return Err(rstd::move(arg_srcOffset).unwrap_err());
auto result=webgl_abi::webgl_web_gl2_rendering_context_uniform_matrix4fv(value_,location.is_some()?location->value():JsValue::null(),transpose,data,*arg_srcOffset,srcLength);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto WebGL2RenderingContext::viewport(i32 x,i32 y,i32 width,i32 height)const->Result<empty,JsError> {
auto result=webgl_abi::webgl_web_gl2_rendering_context_viewport(value_,x,y,width,height);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto WebGL2RenderingContext::clear_color(f32 red,f32 green,f32 blue,f32 alpha)const->Result<empty,JsError> {
auto result=webgl_abi::webgl_web_gl2_rendering_context_clear_color(value_,red,green,blue,alpha);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto WebGL2RenderingContext::clear(u32 mask)const->Result<empty,JsError> {
auto result=webgl_abi::webgl_web_gl2_rendering_context_clear(value_,mask);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto WebGL2RenderingContext::draw_elements(u32 mode,i32 count,u32 type,i64 offset)const->Result<empty,JsError> {
auto arg_offset=wasmto::abi::safe_number(offset);if(arg_offset.is_err())return Err(rstd::move(arg_offset).unwrap_err());
auto result=webgl_abi::webgl_web_gl2_rendering_context_draw_elements(value_,mode,count,type,*arg_offset);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}
inline auto WebGL2RenderingContext::get_error()const->Result<u32,JsError> {
auto result=webgl_abi::webgl_web_gl2_rendering_context_get_error(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(rstd::move(result).unwrap());
}
inline auto WebGL2RenderingContext::is_context_lost()const->Result<bool,JsError> {
auto result=webgl_abi::webgl_web_gl2_rendering_context_is_context_lost(value_);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(rstd::move(result).unwrap());
}
inline auto WebGL2RenderingContext::read_pixels(i32 x,i32 y,i32 width,i32 height,u32 format,u32 type,mut_ref<byte[]> dstData)const->Result<empty,JsError> {
auto result=webgl_abi::webgl_web_gl2_rendering_context_read_pixels(value_,x,y,width,height,format,type,dstData);
if(result.is_err())return Err(rstd::move(result).unwrap_err());
return Ok(empty{});
}

#endif
}
export namespace rstd {
template<> struct Impl<wasmto::Abi,::wasmto::web::WebGL2RenderingContext>:wasmto::abi::Handle<::wasmto::web::WebGL2RenderingContext,wasmto::abi::Kind::JsValue>{};
}
// clang-format on
