// Ends what hlsl_syntax_begin.hpp or glsl_syntax_begin.hpp started: every word
// they redefine means again what it did before.
#if !defined(SHADER_MATH_SYNTAX_ACTIVE)
#  error "shader-math: syntax_end.hpp without hlsl_syntax_begin.hpp or glsl_syntax_begin.hpp"
#endif

#undef float
#undef float16_t
#undef int
#undef bool
#undef double
#undef float64_t
#undef in
#undef out
#undef inout
#undef precise
#undef uniform
#undef dot
#undef length
#undef distance
#undef SHADER_MATH_INOUT_TYPE
#pragma pop_macro("float")
#pragma pop_macro("float16_t")
#pragma pop_macro("int")
#pragma pop_macro("bool")
#pragma pop_macro("double")
#pragma pop_macro("float64_t")
#pragma pop_macro("in")
#pragma pop_macro("out")
#pragma pop_macro("inout")
#pragma pop_macro("precise")
#pragma pop_macro("uniform")
#pragma pop_macro("dot")
#pragma pop_macro("length")
#pragma pop_macro("distance")
#pragma pop_macro("SHADER_MATH_INOUT_TYPE")

#if SHADER_MATH_SYNTAX_ACTIVE == 1
#include <shader_math/detail/hlsl_constructors.hpp>
#undef vector
#undef matrix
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
#pragma pop_macro("vector")
#pragma pop_macro("matrix")
#pragma pop_macro("row_major")
#pragma pop_macro("column_major")
#pragma pop_macro("nointerpolation")
#pragma pop_macro("noperspective")
#pragma pop_macro("centroid")
#pragma pop_macro("linear")
#pragma pop_macro("interface")
#pragma pop_macro("globallycoherent")
#pragma pop_macro("groupshared")
#pragma pop_macro("unsigned")
#pragma pop_macro("cbuffer")
#pragma pop_macro("numthreads")
#pragma pop_macro("unroll")
#pragma pop_macro("loop")
#pragma pop_macro("branch")
#pragma pop_macro("flatten")
#pragma pop_macro("this")
#pragma pop_macro("tbuffer")
#pragma pop_macro("export")
#pragma pop_macro("unorm")
#pragma pop_macro("snorm")
#pragma pop_macro("fastopt")
#pragma pop_macro("forcecase")
#pragma pop_macro("allow_uav_condition")
#else
#include <shader_math/detail/glsl_constructors.hpp>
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
#undef sm_bool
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
#pragma pop_macro("highp")
#pragma pop_macro("mediump")
#pragma pop_macro("lowp")
#pragma pop_macro("precision")
#pragma pop_macro("layout")
#pragma pop_macro("varying")
#pragma pop_macro("attribute")
#pragma pop_macro("flat")
#pragma pop_macro("smooth")
#pragma pop_macro("noperspective")
#pragma pop_macro("centroid")
#pragma pop_macro("shared")
#pragma pop_macro("invariant")
#pragma pop_macro("new")
#pragma pop_macro("delete")
#pragma pop_macro("char")
#pragma pop_macro("signed")
#pragma pop_macro("register")
#pragma pop_macro("private")
#pragma pop_macro("protected")
#pragma pop_macro("friend")
#pragma pop_macro("virtual")
#pragma pop_macro("explicit")
#pragma pop_macro("try")
#pragma pop_macro("catch")
#pragma pop_macro("throw")
#pragma pop_macro("export")
#pragma pop_macro("mutable")
#pragma pop_macro("typeid")
#pragma pop_macro("typename")
#undef SM_SYNTAX_LENGTH
#undef SM_SYNTAX_LENGTH1
#undef SM_SYNTAX_CAT
#undef SM_SYNTAX_CAT2
#endif

#if defined(__clang__)
#  pragma clang diagnostic pop
#endif
#undef SHADER_MATH_SYNTAX_ACTIVE

#if defined(_MSC_VER) && !defined(__clang__)
#  pragma warning(pop)
#endif
