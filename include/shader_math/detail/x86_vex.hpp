// The FMA3, F16C and AVX1 instructions the x86 backend uses beyond SSE4.1.
// They come with <immintrin.h>, which also declares AVX-512 and more: 0.5 s of
// the 1.4 s g++ takes for hlsl.hpp. So on gcc this header calls the builtins
// that its <immintrin.h> wraps; clang (whose builtins come and go) and MSVC
// include the header.
// Included exclusively via <shader_math/simd.hpp>; do not include directly.
#pragma once

#if !defined(SHADER_MATH_SIMD_DISPATCH)
#  error "shader-math: include <shader_math/simd.hpp> instead of detail/x86_vex.hpp"
#endif

#if defined(__GNUC__) && !defined(__clang__)
#  include <smmintrin.h>
#  define SM_VEX(intrinsic, builtin) builtin
#else
#  include <immintrin.h>
#  define SM_VEX(intrinsic, builtin) intrinsic
#endif

namespace shader_math {
namespace detail {
namespace vex {

#if defined(SHADER_MATH_HAS_FMA)
SHADER_MATH_INLINE __m128 fmadd(__m128 a, __m128 b, __m128 c) {
    return SM_VEX(_mm_fmadd_ps, __builtin_ia32_vfmaddps)(a, b, c);
}
SHADER_MATH_INLINE __m128d fmadd(__m128d a, __m128d b, __m128d c) {
    return SM_VEX(_mm_fmadd_pd, __builtin_ia32_vfmaddpd)(a, b, c);
}
// c - a * b
SHADER_MATH_INLINE __m128 fnmadd(__m128 a, __m128 b, __m128 c) {
    return SM_VEX(_mm_fnmadd_ps, __builtin_ia32_vfnmaddps)(a, b, c);
}
SHADER_MATH_INLINE __m128d fnmadd(__m128d a, __m128d b, __m128d c) {
    return SM_VEX(_mm_fnmadd_pd, __builtin_ia32_vfnmaddpd)(a, b, c);
}
#endif

#if defined(__AVX2__)
// shifts by a count per lane; from 32 on the result is 0 (sign bits for srav)
#  define SHADER_MATH_HAS_LANE_SHIFTS 1
#  if defined(__GNUC__) && !defined(__clang__)
SHADER_MATH_INLINE __m128i sllv(__m128i a, __m128i n) {
    return reinterpret_cast<__m128i>(__builtin_ia32_psllv4si(reinterpret_cast<__v4si>(a), reinterpret_cast<__v4si>(n)));
}
SHADER_MATH_INLINE __m128i srlv(__m128i a, __m128i n) {
    return reinterpret_cast<__m128i>(__builtin_ia32_psrlv4si(reinterpret_cast<__v4si>(a), reinterpret_cast<__v4si>(n)));
}
SHADER_MATH_INLINE __m128i srav(__m128i a, __m128i n) {
    return reinterpret_cast<__m128i>(__builtin_ia32_psrav4si(reinterpret_cast<__v4si>(a), reinterpret_cast<__v4si>(n)));
}
#  else
SHADER_MATH_INLINE __m128i sllv(__m128i a, __m128i n) { return _mm_sllv_epi32(a, n); }
SHADER_MATH_INLINE __m128i srlv(__m128i a, __m128i n) { return _mm_srlv_epi32(a, n); }
SHADER_MATH_INLINE __m128i srav(__m128i a, __m128i n) { return _mm_srav_epi32(a, n); }
#  endif
#endif

#if defined(SHADER_MATH_HAS_F16C)
// four binary16 values in the low 64 bits <-> four floats
SHADER_MATH_INLINE __m128 half_to_float(__m128i h) {
#  if defined(__GNUC__) && !defined(__clang__)
    return __builtin_ia32_vcvtph2ps(reinterpret_cast<__v8hi>(h));
#  else
    return _mm_cvtph_ps(h);
#  endif
}
template <int Round>
SHADER_MATH_INLINE __m128i float_to_half(__m128 f) {
#  if defined(__GNUC__) && !defined(__clang__)
    return reinterpret_cast<__m128i>(__builtin_ia32_vcvtps2ph(f, Round));
#  else
    return _mm_cvtps_ph(f, Round);
#  endif
}
#endif

#if defined(SHADER_MATH_HAS_FMA) && defined(SHADER_MATH_HAS_AVX)
#  if defined(__GNUC__) && !defined(__clang__)
using m256 = float __attribute__((__vector_size__(32), __may_alias__));
#  else
using m256 = __m256;
#  endif
SHADER_MATH_INLINE m256 fmadd(m256 a, m256 b, m256 c) {
    return SM_VEX(_mm256_fmadd_ps, __builtin_ia32_vfmaddps256)(a, b, c);
}
SHADER_MATH_INLINE m256 mul(m256 a, m256 b) {
#  if defined(__GNUC__) && !defined(__clang__)
    return a * b;
#  else
    return _mm256_mul_ps(a, b);
#  endif
}
SHADER_MATH_INLINE m256 pack(__m128 lo, __m128 hi) {
    return SM_VEX(_mm256_insertf128_ps, __builtin_ia32_vinsertf128_ps256)(
        SM_VEX(_mm256_castps128_ps256, __builtin_ia32_ps256_ps)(lo), hi, 1);
}
SHADER_MATH_INLINE __m128 lo(m256 v) { return SM_VEX(_mm256_castps256_ps128, __builtin_ia32_ps_ps256)(v); }
SHADER_MATH_INLINE __m128 hi(m256 v) { return SM_VEX(_mm256_extractf128_ps, __builtin_ia32_vextractf128_ps256)(v, 1); }
// lane J of each 128-bit half in all lanes of that half
template <int J>
SHADER_MATH_INLINE m256 broadcast_per_half(m256 v) {
    return SM_VEX(_mm256_permute_ps, __builtin_ia32_vpermilps256)(v, _MM_SHUFFLE(J, J, J, J));
}
#endif

}  // namespace vex
}  // namespace detail
}  // namespace shader_math
#undef SM_VEX
