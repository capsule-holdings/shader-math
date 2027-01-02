// Opt-in: lets GLSL code that C++ has no syntax for compile, by redefining
// words until syntax_end.hpp is included. Include it right before the shader
// code (inside a namespace is fine, inside a class or function is not), and no C++ header in between.
//
//   #include <shader_math/syntax.hpp>
//   using namespace shader_math::glsl;
//   #include <shader_math/glsl_syntax_begin.hpp>
//   #include "noise.glsl"
//   #include <shader_math/syntax_end.hpp>
//
//   float                      a class that also has s.xxx
//   in                         nothing
//   inout vec3 p, out float s  vec3& p, float& s
//   precise highp mediump lowp, precision highp float;    nothing
//   uniform varying attribute layout(...) flat smooth noperspective centroid
//   shared invariant           nothing
//   bool(v), a == b for structs without arrays
//   new delete char signed register private protected friend virtual explicit
//   try catch throw export mutable typeid typename
//                              ordinary names, as in GLSL
//   dot, length, distance      what they give is that float, too
//   double                     a class like float, so that d * s is a double
//   int, bool                  the same types under another name
//   vec3(a, b, c)              vec3{a, b, c}, which goes from left to right
//
// `inout Light l` for a struct of the shader needs its name first, right after
// begin or after the struct: struct Light; SHADER_MATH_INOUT_TYPE(Light);
// With SHADER_MATH_SYNTAX_PLAIN_FLOAT defined before the include, float and
// double stay the C++ types (no s.xxx), for code that calls overloads F(float)
// and F(float3) with literals.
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

// shader code converts double to float and float to int, and aligned members
// pad its structs
#if defined(_MSC_VER) && !defined(__clang__)
#  pragma warning(push)
#  pragma warning(disable : 4065 4244 4305 4324)
#endif

#include <shader_math/detail/c_macros.hpp>
#pragma push_macro("float")
#pragma push_macro("float16_t")
#pragma push_macro("int")
#pragma push_macro("bool")
#pragma push_macro("double")
#pragma push_macro("float64_t")
#pragma push_macro("in")
#pragma push_macro("out")
#pragma push_macro("inout")
#pragma push_macro("precise")
#pragma push_macro("uniform")
#pragma push_macro("dot")
#pragma push_macro("length")
#pragma push_macro("distance")
#pragma push_macro("SHADER_MATH_INOUT_TYPE")
#pragma push_macro("highp")
#pragma push_macro("mediump")
#pragma push_macro("lowp")
#pragma push_macro("precision")
#pragma push_macro("layout")
#pragma push_macro("varying")
#pragma push_macro("attribute")
#pragma push_macro("flat")
#pragma push_macro("smooth")
#pragma push_macro("noperspective")
#pragma push_macro("centroid")
#pragma push_macro("shared")
#pragma push_macro("invariant")
#pragma push_macro("new")
#pragma push_macro("delete")
#pragma push_macro("char")
#pragma push_macro("signed")
#pragma push_macro("register")
#pragma push_macro("private")
#pragma push_macro("protected")
#pragma push_macro("friend")
#pragma push_macro("virtual")
#pragma push_macro("explicit")
#pragma push_macro("try")
#pragma push_macro("catch")
#pragma push_macro("throw")
#pragma push_macro("export")
#pragma push_macro("mutable")
#pragma push_macro("typeid")
#pragma push_macro("typename")
#undef float
#undef float16_t
#undef float64_t
#undef int
#undef bool
#undef double
#undef in
#undef out
#undef inout
#undef precise
#undef uniform
#undef dot
#undef length
#undef distance
#undef SHADER_MATH_INOUT_TYPE
#undef highp
#undef mediump
#undef lowp
#undef precision
#undef layout
#undef varying
#undef attribute
#undef flat
#undef smooth
#undef noperspective
#undef centroid
#undef shared
#undef invariant
#undef new
#undef delete
#undef char
#undef signed
#undef register
#undef private
#undef protected
#undef friend
#undef virtual
#undef explicit
#undef try
#undef catch
#undef throw
#undef export
#undef mutable
#undef typeid
#undef typename

using ::shader_math::detail::syntax_names::sm_glsl_float;
#if defined(SHADER_MATH_HAS_HALF)
using ::shader_math::detail::syntax_names::sm_glsl_float16;
using ::shader_math::detail::syntax_names::sm_plain_glsl_float16;
#endif
using ::shader_math::detail::syntax_names::sm_plain_float;
using ::shader_math::detail::syntax_names::sm_bool;
using ::shader_math::detail::syntax_names::sm_double;
using ::shader_math::detail::syntax_names::sm_glsl_double;
// both: a using-declaration of the first alone would hide those of glsl
using ::shader_math::glsl::operator+;
using ::shader_math::glsl::operator-;
using ::shader_math::glsl::operator*;
using ::shader_math::glsl::operator/;
using ::shader_math::detail::syntax_names::operator+;
using ::shader_math::detail::syntax_names::operator-;
using ::shader_math::detail::syntax_names::operator*;
using ::shader_math::detail::syntax_names::operator/;
using ::shader_math::detail::syntax_names::sm_int;
using ::shader_math::detail::syntax_names::operator==;
using ::shader_math::detail::syntax_names::sm_syntax_length;
namespace sm_glsl_inout {
using namespace ::shader_math::detail::glsl_inout;
}

#if !defined(SHADER_MATH_SYNTAX_PLAIN_FLOAT)
using namespace ::shader_math::detail::glsl_comp_fns;
// 7s needs int16_literals: brought in here, it would take over the 1s of <chrono>
// in C++ code that follows in the same namespace
#if defined(SHADER_MATH_HAS_HALF) && !defined(__clang__)
using namespace ::shader_math::detail::syntax_names::glsl_literals;
#endif
using ::shader_math::glsl::operator==;
using ::shader_math::glsl::operator!=;
using ::shader_math::detail::syntax_names::float_comps::operator+;
using ::shader_math::detail::syntax_names::float_comps::operator-;
using ::shader_math::detail::syntax_names::float_comps::operator*;
using ::shader_math::detail::syntax_names::float_comps::operator/;
using ::shader_math::detail::syntax_names::float_comps::operator==;
using ::shader_math::detail::syntax_names::float_comps::operator!=;
using ::shader_math::detail::syntax_names::float_comps::operator<;
using ::shader_math::detail::syntax_names::float_comps::operator<=;
using ::shader_math::detail::syntax_names::float_comps::operator>;
using ::shader_math::detail::syntax_names::float_comps::operator>=;
#endif

#if defined(SHADER_MATH_SYNTAX_PLAIN_FLOAT)
#  define float sm_plain_float
#  define float16_t sm_plain_glsl_float16
#  define double sm_double
#else
#  define float sm_glsl_float
#  define float16_t sm_glsl_float16
#  define double sm_glsl_double
#  define float64_t sm_glsl_double
#endif
#define int sm_int
#define bool sm_bool
#define in
#define out sm_glsl_inout::
#define inout sm_glsl_inout::
#define SHADER_MATH_INOUT_TYPE(T)                          \
    namespace sm_glsl_inout {                               \
    using namespace ::shader_math::detail::glsl_inout;      \
    using T = T&;                                          \
    }                                                      \
    static_assert(true)
#if !defined(SHADER_MATH_SYNTAX_PLAIN_FLOAT)
#  define dot(...) ::shader_math::detail::shader_result<::shader_math::glsl::lang_tag>(dot(__VA_ARGS__))
#  if defined(SHADER_MATH_SYNTAX_LENGTH_MEMBER)
#    define length sm_syntax_length
#  else  // not v.length()
#    define SM_SYNTAX_LENGTH() length()
#    define SM_SYNTAX_LENGTH1(...) \
      ::shader_math::detail::shader_result<::shader_math::glsl::lang_tag>(length(__VA_ARGS__))
#    define length(...) SM_SYNTAX_LENGTH##__VA_OPT__(1)(__VA_ARGS__)
#  endif
#  define distance(...) ::shader_math::detail::shader_result<::shader_math::glsl::lang_tag>(distance(__VA_ARGS__))
#endif
#define precise
#define uniform
#define highp
#define mediump
#define lowp
#define layout(...)
#define varying
#define attribute
#define flat
#define smooth
#define noperspective
#define centroid
#define shared
#define invariant
// bool(v): the bool of `inout bool b` has no parentheses after it
#define sm_bool(...) ::shader_math::detail::shader_bool(__VA_ARGS__)
// keywords of C++ that are ordinary names in GLSL
#define new sm_name_new
#define delete sm_name_delete
#define char sm_name_char
#define signed sm_name_signed
#define register sm_name_register
#define private sm_name_private
#define protected sm_name_protected
#define friend sm_name_friend
#define virtual sm_name_virtual
#define explicit sm_name_explicit
#define try sm_name_try
#define catch sm_name_catch
#define throw sm_name_throw
#define export sm_name_export
#define mutable sm_name_mutable
#define typeid sm_name_typeid
#define typename sm_name_typename
#define SM_SYNTAX_CAT2(a, b) a##b
#define SM_SYNTAX_CAT(a, b) SM_SYNTAX_CAT2(a, b)
#define precision using SM_SYNTAX_CAT(sm_precision_, __COUNTER__) [[maybe_unused]] =

#include <shader_math/detail/glsl_constructors.hpp>
