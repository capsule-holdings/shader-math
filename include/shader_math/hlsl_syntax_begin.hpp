// Opt-in: lets HLSL code that C++ has no syntax for compile, by redefining
// words until syntax_end.hpp is included. Include it right before the shader
// code (inside a namespace is fine), and no C++ header in between.
//
//   #include <shader_math/syntax.hpp>
//   using namespace shader_math::hlsl;
//   #include <shader_math/hlsl_syntax_begin.hpp>
//   #include "tonemap.hlsl"
//   #include <shader_math/syntax_end.hpp>
//
//   float                        a class that also has s.xxx and s % t
//   in                           nothing
//   inout(float3) p, out(T) p    float3& p (without the parentheses: an error)
//   precise row_major column_major        nothing
//   [unroll] [loop] [branch] [flatten]    an empty attribute (not [unroll(4)])
//
// No #pragma once: it can be used several times in one file.
#if !defined(SHADER_MATH_SYNTAX)
#  error "shader-math: include <shader_math/syntax.hpp> first, outside every namespace"
#endif
#if defined(SHADER_MATH_SYNTAX_ACTIVE)
#  error "shader-math: syntax_end.hpp is missing before this syntax_begin header"
#endif
#define SHADER_MATH_SYNTAX_ACTIVE 1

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
#pragma push_macro("row_major")
#pragma push_macro("column_major")
#pragma push_macro("unroll")
#pragma push_macro("loop")
#pragma push_macro("branch")
#pragma push_macro("flatten")
#undef in
#undef out
#undef inout
#undef precise
#undef row_major
#undef column_major
#undef unroll
#undef loop
#undef branch
#undef flatten

#define float ::shader_math::detail::shader_float<::shader_math::hlsl::lang_tag>
#define in
#define out(...) ::shader_math::detail::shader_ref_t<__VA_ARGS__>
#define inout(...) ::shader_math::detail::shader_ref_t<__VA_ARGS__>
#define precise
#define row_major
#define column_major
#define unroll []
#define loop []
#define branch []
#define flatten []
