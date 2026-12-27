// Opt-in: lets GLSL code that C++ has no syntax for compile, by redefining
// words until syntax_end.hpp is included. Include it right before the shader
// code (inside a namespace is fine), and no C++ header in between.
//
//   #include <shader_math/syntax.hpp>
//   using namespace shader_math::glsl;
//   #include <shader_math/glsl_syntax_begin.hpp>
//   #include "noise.glsl"
//   #include <shader_math/syntax_end.hpp>
//
//   float                      a class that also has s.xxx
//   in                         nothing
//   inout(vec3) p, out(T) p    vec3& p (without the parentheses: an error)
//   precise highp mediump lowp, precision highp float;    nothing
//
// No #pragma once: it can be used several times in one file.
#if !defined(SHADER_MATH_SYNTAX)
#  error "shader-math: include <shader_math/syntax.hpp> first, outside every namespace"
#endif
#if defined(SHADER_MATH_SYNTAX_ACTIVE)
#  error "shader-math: syntax_end.hpp is missing before this syntax_begin header"
#endif
#define SHADER_MATH_SYNTAX_ACTIVE 2

#if defined(__clang__)
#  pragma clang diagnostic push
#  pragma clang diagnostic ignored "-Wkeyword-macro"
#  if __has_warning("-Wcompound-token-split-by-macro")
#    pragma clang diagnostic ignored "-Wcompound-token-split-by-macro"
#  endif
#endif

#pragma push_macro("float")
#pragma push_macro("in")
#pragma push_macro("out")
#pragma push_macro("inout")
#pragma push_macro("precise")
#pragma push_macro("highp")
#pragma push_macro("mediump")
#pragma push_macro("lowp")
#pragma push_macro("precision")
#undef in
#undef out
#undef inout
#undef precise
#undef highp
#undef mediump
#undef lowp
#undef precision

#define float ::shader_math::detail::shader_float<::shader_math::glsl::lang_tag>
#define in
#define out(...) ::shader_math::detail::shader_ref_t<__VA_ARGS__>
#define inout(...) ::shader_math::detail::shader_ref_t<__VA_ARGS__>
#define precise
#define highp
#define mediump
#define lowp
#define SM_SYNTAX_CAT2(a, b) a##b
#define SM_SYNTAX_CAT(a, b) SM_SYNTAX_CAT2(a, b)
#define precision using SM_SYNTAX_CAT(sm_precision_, __COUNTER__) [[maybe_unused]] =
