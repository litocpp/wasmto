// clang-format off
export module wasmto.web:webgl_metadata;
import rstd.core;
using namespace rstd::literals;
export namespace wasmto::web::webgl_metadata {
inline constexpr auto source="https://registry.khronos.org/webgl/specs/latest/2.0/"_str;
struct Operation{rstd::ref<rstd::str> owner,name,result,exposure;};
inline constexpr auto interfaces=rstd::array<rstd::ref<rstd::str>,22>{
"WebGLObject"_str,
"WebGLBuffer"_str,
"WebGLFramebuffer"_str,
"WebGLProgram"_str,
"WebGLRenderbuffer"_str,
"WebGLShader"_str,
"WebGLTexture"_str,
"WebGLUniformLocation"_str,
"WebGLActiveInfo"_str,
"WebGLShaderPrecisionFormat"_str,
"WebGLRenderingContextBase"_str,
"WebGLRenderingContextOverloads"_str,
"WebGLRenderingContext"_str,
"WebGLContextEvent"_str,
"WebGLQuery"_str,
"WebGLSampler"_str,
"WebGLSync"_str,
"WebGLTransformFeedback"_str,
"WebGLVertexArrayObject"_str,
"WebGL2RenderingContextBase"_str,
"WebGL2RenderingContextOverloads"_str,
"WebGL2RenderingContext"_str,
};
inline constexpr auto dictionaries=rstd::array<rstd::ref<rstd::str>,2>{
"WebGLContextAttributes"_str,
"WebGLContextEventInit"_str,
};
inline constexpr auto enumerations=rstd::array<rstd::ref<rstd::str>,1>{
"WebGLPowerPreference"_str,
};
inline constexpr auto dedicated_worker_interfaces=rstd::array<rstd::ref<rstd::str>,0>{
};
inline constexpr auto operations=rstd::array<Operation,34>{
Operation{"WebGL2RenderingContext"_str,"createShader"_str,"WebGLShader?"_str,""_str},
Operation{"WebGL2RenderingContext"_str,"shaderSource"_str,"undefined"_str,""_str},
Operation{"WebGL2RenderingContext"_str,"compileShader"_str,"undefined"_str,""_str},
Operation{"WebGL2RenderingContext"_str,"getShaderParameter"_str,"any"_str,""_str},
Operation{"WebGL2RenderingContext"_str,"getShaderInfoLog"_str,"DOMString?"_str,""_str},
Operation{"WebGL2RenderingContext"_str,"deleteShader"_str,"undefined"_str,""_str},
Operation{"WebGL2RenderingContext"_str,"createProgram"_str,"WebGLProgram"_str,""_str},
Operation{"WebGL2RenderingContext"_str,"attachShader"_str,"undefined"_str,""_str},
Operation{"WebGL2RenderingContext"_str,"linkProgram"_str,"undefined"_str,""_str},
Operation{"WebGL2RenderingContext"_str,"getProgramParameter"_str,"any"_str,""_str},
Operation{"WebGL2RenderingContext"_str,"getProgramInfoLog"_str,"DOMString?"_str,""_str},
Operation{"WebGL2RenderingContext"_str,"useProgram"_str,"undefined"_str,""_str},
Operation{"WebGL2RenderingContext"_str,"deleteProgram"_str,"undefined"_str,""_str},
Operation{"WebGL2RenderingContext"_str,"createBuffer"_str,"WebGLBuffer"_str,""_str},
Operation{"WebGL2RenderingContext"_str,"bindBuffer"_str,"undefined"_str,""_str},
Operation{"WebGL2RenderingContext"_str,"bufferData"_str,"undefined"_str,""_str},
Operation{"WebGL2RenderingContext"_str,"bufferData"_str,"undefined"_str,""_str},
Operation{"WebGL2RenderingContext"_str,"bufferData"_str,"undefined"_str,""_str},
Operation{"WebGL2RenderingContext"_str,"deleteBuffer"_str,"undefined"_str,""_str},
Operation{"WebGL2RenderingContext"_str,"createVertexArray"_str,"WebGLVertexArrayObject"_str,""_str},
Operation{"WebGL2RenderingContext"_str,"bindVertexArray"_str,"undefined"_str,""_str},
Operation{"WebGL2RenderingContext"_str,"deleteVertexArray"_str,"undefined"_str,""_str},
Operation{"WebGL2RenderingContext"_str,"getAttribLocation"_str,"GLint"_str,""_str},
Operation{"WebGL2RenderingContext"_str,"enableVertexAttribArray"_str,"undefined"_str,""_str},
Operation{"WebGL2RenderingContext"_str,"vertexAttribPointer"_str,"undefined"_str,""_str},
Operation{"WebGL2RenderingContext"_str,"getUniformLocation"_str,"WebGLUniformLocation?"_str,""_str},
Operation{"WebGL2RenderingContext"_str,"uniformMatrix4fv"_str,"undefined"_str,""_str},
Operation{"WebGL2RenderingContext"_str,"viewport"_str,"undefined"_str,""_str},
Operation{"WebGL2RenderingContext"_str,"clearColor"_str,"undefined"_str,""_str},
Operation{"WebGL2RenderingContext"_str,"clear"_str,"undefined"_str,""_str},
Operation{"WebGL2RenderingContext"_str,"drawElements"_str,"undefined"_str,""_str},
Operation{"WebGL2RenderingContext"_str,"getError"_str,"GLenum"_str,""_str},
Operation{"WebGL2RenderingContext"_str,"isContextLost"_str,"boolean"_str,""_str},
Operation{"WebGL2RenderingContext"_str,"readPixels"_str,"undefined"_str,""_str},
};
}
// clang-format on
