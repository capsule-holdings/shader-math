// Ends what hlsl_syntax_begin.hpp or glsl_syntax_begin.hpp started: every word
// they redefine means again what it did before.
#if !defined(SHADER_MATH_SYNTAX_ACTIVE)
#  error "shader-math: syntax_end.hpp without hlsl_syntax_begin.hpp or glsl_syntax_begin.hpp"
#endif

#undef float
#undef in
#undef out
#undef inout
#undef precise
#pragma pop_macro("float")
#pragma pop_macro("in")
#pragma pop_macro("out")
#pragma pop_macro("inout")
#pragma pop_macro("precise")

#if SHADER_MATH_SYNTAX_ACTIVE == 1
#undef row_major
#undef column_major
#undef unroll
#undef loop
#undef branch
#undef flatten
#pragma pop_macro("row_major")
#pragma pop_macro("column_major")
#pragma pop_macro("unroll")
#pragma pop_macro("loop")
#pragma pop_macro("branch")
#pragma pop_macro("flatten")
#else
#undef highp
#undef mediump
#undef lowp
#undef precision
#pragma pop_macro("highp")
#pragma pop_macro("mediump")
#pragma pop_macro("lowp")
#pragma pop_macro("precision")
#undef SM_SYNTAX_CAT
#undef SM_SYNTAX_CAT2
#endif

#if defined(__clang__)
#  pragma clang diagnostic pop
#endif
#undef SHADER_MATH_SYNTAX_ACTIVE
