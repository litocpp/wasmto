// clang-format off
module;
#include <array>
#include <string_view>
export module wasmto.web:webgl_metadata;
export namespace wasmto::web::webgl_metadata {
inline constexpr auto source=std::string_view("https://registry.khronos.org/webgl/specs/latest/2.0/");
struct Operation{std::string_view owner,name,result,exposure;};
inline constexpr auto interfaces=std::array<std::string_view,22>{
"WebGLObject",
"WebGLBuffer",
"WebGLFramebuffer",
"WebGLProgram",
"WebGLRenderbuffer",
"WebGLShader",
"WebGLTexture",
"WebGLUniformLocation",
"WebGLActiveInfo",
"WebGLShaderPrecisionFormat",
"WebGLRenderingContextBase",
"WebGLRenderingContextOverloads",
"WebGLRenderingContext",
"WebGLContextEvent",
"WebGLQuery",
"WebGLSampler",
"WebGLSync",
"WebGLTransformFeedback",
"WebGLVertexArrayObject",
"WebGL2RenderingContextBase",
"WebGL2RenderingContextOverloads",
"WebGL2RenderingContext",
};
inline constexpr auto dictionaries=std::array<std::string_view,2>{
"WebGLContextAttributes",
"WebGLContextEventInit",
};
inline constexpr auto enumerations=std::array<std::string_view,1>{
"WebGLPowerPreference",
};
inline constexpr auto dedicated_worker_interfaces=std::array<std::string_view,0>{
};
inline constexpr auto operations=std::array<Operation,34>{
Operation{"WebGL2RenderingContext","createShader","WebGLShader?",""},
Operation{"WebGL2RenderingContext","shaderSource","undefined",""},
Operation{"WebGL2RenderingContext","compileShader","undefined",""},
Operation{"WebGL2RenderingContext","getShaderParameter","any",""},
Operation{"WebGL2RenderingContext","getShaderInfoLog","DOMString?",""},
Operation{"WebGL2RenderingContext","deleteShader","undefined",""},
Operation{"WebGL2RenderingContext","createProgram","WebGLProgram",""},
Operation{"WebGL2RenderingContext","attachShader","undefined",""},
Operation{"WebGL2RenderingContext","linkProgram","undefined",""},
Operation{"WebGL2RenderingContext","getProgramParameter","any",""},
Operation{"WebGL2RenderingContext","getProgramInfoLog","DOMString?",""},
Operation{"WebGL2RenderingContext","useProgram","undefined",""},
Operation{"WebGL2RenderingContext","deleteProgram","undefined",""},
Operation{"WebGL2RenderingContext","createBuffer","WebGLBuffer",""},
Operation{"WebGL2RenderingContext","bindBuffer","undefined",""},
Operation{"WebGL2RenderingContext","bufferData","undefined",""},
Operation{"WebGL2RenderingContext","bufferData","undefined",""},
Operation{"WebGL2RenderingContext","bufferData","undefined",""},
Operation{"WebGL2RenderingContext","deleteBuffer","undefined",""},
Operation{"WebGL2RenderingContext","createVertexArray","WebGLVertexArrayObject",""},
Operation{"WebGL2RenderingContext","bindVertexArray","undefined",""},
Operation{"WebGL2RenderingContext","deleteVertexArray","undefined",""},
Operation{"WebGL2RenderingContext","getAttribLocation","GLint",""},
Operation{"WebGL2RenderingContext","enableVertexAttribArray","undefined",""},
Operation{"WebGL2RenderingContext","vertexAttribPointer","undefined",""},
Operation{"WebGL2RenderingContext","getUniformLocation","WebGLUniformLocation?",""},
Operation{"WebGL2RenderingContext","uniformMatrix4fv","undefined",""},
Operation{"WebGL2RenderingContext","viewport","undefined",""},
Operation{"WebGL2RenderingContext","clearColor","undefined",""},
Operation{"WebGL2RenderingContext","clear","undefined",""},
Operation{"WebGL2RenderingContext","drawElements","undefined",""},
Operation{"WebGL2RenderingContext","getError","GLenum",""},
Operation{"WebGL2RenderingContext","isContextLost","boolean",""},
Operation{"WebGL2RenderingContext","readPixels","undefined",""},
};
}
// clang-format on
