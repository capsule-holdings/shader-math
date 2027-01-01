// Opt-in: lets HLSL code that C++ has no syntax for compile, by redefining
// words until syntax_end.hpp is included. Include it right before the shader
// code (inside a namespace is fine, inside a class or function is not), and no C++ header in between.
//
//   #include <shader_math/syntax.hpp>
//   using namespace shader_math::hlsl;
//   #include <shader_math/hlsl_syntax_begin.hpp>
//   #include "tonemap.hlsl"
//   #include <shader_math/syntax_end.hpp>
//
//   float                        a class that also has s.xxx and s % t
//   in                           nothing
//   inout float3 p, out float s  float3& p, float& s
//   precise row_major column_major uniform groupshared globallycoherent
//   nointerpolation noperspective centroid linear
//   unorm snorm export           nothing
//   [unroll] [loop] [branch] [flatten] [fastopt] [forcecase]
//   [allow_uav_condition] [numthreads(8, 8, 1)]
//                                an empty attribute (not [unroll(4)])
//   interface I { ... };         a struct
//   cbuffer C { float4 a; }      variables (not with : register(b0)), also tbuffer
//   this.a                       (*this).a, so this->a does not work
//   max(v.x, v.y), v.x * 0.1     that float too, not a C++ float or double
//   vector<float, 3>             float3, and matrix<float, 3, 3> float3x3
//   double                       a class like float, so that d * s is a double
//   int, bool                    the same types under another name
//   float3(a, b, c)              float3{a, b, c}, which goes from left to right
//
// `inout Light l` for a struct of the shader needs its name first, right after
// begin or after the struct: struct Light; SHADER_MATH_INOUT_TYPE(Light);
// With SHADER_MATH_SYNTAX_PLAIN_FLOAT defined before the include, float and
// double stay the C++ types (no s.xxx), for code that calls overloads F(float)
// and F(float3) with literals.
//
// The qualifier `sample` is not among them, because HLSL allows the name for
// variables and functions. Shaders that use it need #define sample.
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

// shader code converts double to float and float to int, and aligned members
// pad its structs
#if defined(_MSC_VER) && !defined(__clang__)
#  pragma warning(push)
#  pragma warning(disable : 4065 4244 4305 4324)
#endif

#include <shader_math/detail/c_macros.hpp>
#pragma push_macro("float")
#pragma push_macro("float16_t")
#pragma push_macro("half")
#pragma push_macro("min16float")
#pragma push_macro("min10float")
#pragma push_macro("int")
#pragma push_macro("bool")
#pragma push_macro("double")
#pragma push_macro("float64_t")
#pragma push_macro("in")
#pragma push_macro("out")
#pragma push_macro("inout")
#pragma push_macro("precise")
#pragma push_macro("uniform")
#pragma push_macro("vector")
#pragma push_macro("matrix")
#pragma push_macro("dot")
#pragma push_macro("length")
#pragma push_macro("distance")
#pragma push_macro("SHADER_MATH_INOUT_TYPE")
#pragma push_macro("row_major")
#pragma push_macro("column_major")
#pragma push_macro("nointerpolation")
#pragma push_macro("noperspective")
#pragma push_macro("centroid")
#pragma push_macro("linear")
#pragma push_macro("interface")
#pragma push_macro("globallycoherent")
#pragma push_macro("groupshared")
#pragma push_macro("unsigned")
#pragma push_macro("cbuffer")
#pragma push_macro("numthreads")
#pragma push_macro("unroll")
#pragma push_macro("loop")
#pragma push_macro("branch")
#pragma push_macro("flatten")
#pragma push_macro("this")
#pragma push_macro("tbuffer")
#pragma push_macro("export")
#pragma push_macro("unorm")
#pragma push_macro("snorm")
#pragma push_macro("fastopt")
#pragma push_macro("forcecase")
#pragma push_macro("allow_uav_condition")
#undef float
#undef float16_t
#undef half
#undef min16float
#undef min10float
#undef float64_t
#undef int
#undef bool
#undef double
#undef in
#undef out
#undef inout
#undef precise
#undef uniform
#undef vector
#undef matrix
#undef dot
#undef length
#undef distance
#undef SHADER_MATH_INOUT_TYPE
#undef row_major
#undef column_major
#undef nointerpolation
#undef noperspective
#undef centroid
#undef linear
#undef interface
#undef globallycoherent
#undef groupshared
#undef unsigned
#undef cbuffer
#undef numthreads
#undef unroll
#undef loop
#undef branch
#undef flatten
#undef this
#undef tbuffer
#undef export
#undef unorm
#undef snorm
#undef fastopt
#undef forcecase
#undef allow_uav_condition

using ::shader_math::detail::syntax_names::sm_hlsl_float;
#if defined(SHADER_MATH_HAS_HALF)
using ::shader_math::detail::syntax_names::sm_hlsl_float16;
using ::shader_math::detail::syntax_names::sm_plain_hlsl_float16;
#endif
using ::shader_math::detail::syntax_names::sm_hlsl_matrix;
using ::shader_math::detail::syntax_names::sm_hlsl_vector;
using ::shader_math::detail::syntax_names::sm_plain_float;
using ::shader_math::detail::syntax_names::sm_bool;
using ::shader_math::detail::syntax_names::sm_double;
using ::shader_math::detail::syntax_names::sm_hlsl_double;
// both: a using-declaration of the first alone would hide those of hlsl
using ::shader_math::hlsl::operator+;
using ::shader_math::hlsl::operator-;
using ::shader_math::hlsl::operator*;
using ::shader_math::hlsl::operator/;
using ::shader_math::detail::syntax_names::operator+;
using ::shader_math::detail::syntax_names::operator-;
using ::shader_math::detail::syntax_names::operator*;
using ::shader_math::detail::syntax_names::operator/;
using ::shader_math::detail::syntax_names::sm_int;
namespace sm_hlsl_inout {
using namespace ::shader_math::detail::hlsl_inout;
}
namespace sm_hlsl_unsigned = ::shader_math::detail::syntax_names::sm_hlsl_unsigned;

#if !defined(SHADER_MATH_SYNTAX_PLAIN_FLOAT)
using namespace ::shader_math::detail::hlsl_comp_fns;
// A using-declaration would hide the 1h of <chrono> from C++ code that follows
// in the same namespace
#if defined(SHADER_MATH_HAS_HALF)
using namespace ::shader_math::detail::syntax_names::hlsl_literals;
#endif
using ::shader_math::hlsl::operator==;
using ::shader_math::hlsl::operator!=;
using ::shader_math::hlsl::operator<;
using ::shader_math::hlsl::operator<=;
using ::shader_math::hlsl::operator>;
using ::shader_math::hlsl::operator>=;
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
#  define float16_t sm_plain_hlsl_float16
#  define double sm_double
#else
#  define float sm_hlsl_float
#  define float16_t sm_hlsl_float16
#  if defined(SHADER_MATH_HAS_HALF)
#    define half sm_hlsl_half
#    define min16float sm_hlsl_min16float
#    define min10float sm_hlsl_min10float
#  endif
#  define double sm_hlsl_double
#  define float64_t sm_hlsl_double
#endif
#define int sm_int
#define bool sm_bool
#define in
#define out sm_hlsl_inout::
#define inout sm_hlsl_inout::
#define SHADER_MATH_INOUT_TYPE(T)                          \
    namespace sm_hlsl_inout {                               \
    using namespace ::shader_math::detail::hlsl_inout;      \
    using T = T&;                                          \
    }                                                      \
    static_assert(true)
#if !defined(SHADER_MATH_SYNTAX_PLAIN_FLOAT)
#  define vector sm_hlsl_vector
#  define matrix sm_hlsl_matrix
#  define dot(...) ::shader_math::detail::shader_result<::shader_math::hlsl::lang_tag>(dot(__VA_ARGS__))
#  define length(...) ::shader_math::detail::shader_result<::shader_math::hlsl::lang_tag>(length(__VA_ARGS__))
#  define distance(...) ::shader_math::detail::shader_result<::shader_math::hlsl::lang_tag>(distance(__VA_ARGS__))
#endif
#define precise
#define uniform
#define row_major
#define column_major
#define nointerpolation
#define noperspective
#define centroid
#define linear
#define interface struct
#define globallycoherent
#define groupshared
#define unsigned sm_hlsl_unsigned::
#define cbuffer inline namespace
#define numthreads(...) []
#define unroll []
#define loop []
#define branch []
#define flatten []
#define fastopt []
#define forcecase []
#define allow_uav_condition []
#define tbuffer inline namespace
#define export
#define unorm
#define snorm
#define this (*this)

#include <shader_math/detail/hlsl_constructors.hpp>
