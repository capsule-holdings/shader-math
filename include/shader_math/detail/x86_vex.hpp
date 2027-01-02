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

#if defined(SHADER_MATH_HAS_FMA) && defined(__AVX2__)
// four doubles, and four int32 beside them (simd_math.hpp)
#  define SHADER_MATH_HAS_D256 1
#  if defined(__GNUC__) && !defined(__clang__)
using d256 = double __attribute__((__vector_size__(32), __may_alias__));
using l256 = long long __attribute__((__vector_size__(32), __may_alias__));
using i256 = int __attribute__((__vector_size__(32), __may_alias__));
SHADER_MATH_INLINE d256 d_splat(double s) { return d256{s, s, s, s}; }
SHADER_MATH_INLINE d256 d_load(const double* p) { return __builtin_ia32_loadupd256(p); }
SHADER_MATH_INLINE void d_store(double* p, d256 a) { __builtin_ia32_storeupd256(p, a); }
SHADER_MATH_INLINE d256 d_set(double x, double y, double z, double w) { return d256{x, y, z, w}; }
SHADER_MATH_INLINE d256 d_add(d256 a, d256 b) { return a + b; }
SHADER_MATH_INLINE d256 d_sub(d256 a, d256 b) { return a - b; }
SHADER_MATH_INLINE d256 d_mul(d256 a, d256 b) { return a * b; }
SHADER_MATH_INLINE d256 d_div(d256 a, d256 b) { return a / b; }
SHADER_MATH_INLINE d256 d_sqrt(d256 a) { return __builtin_ia32_sqrtpd256(a); }
SHADER_MATH_INLINE d256 d_min(d256 a, d256 b) { return __builtin_ia32_minpd256(a, b); }
SHADER_MATH_INLINE d256 d_max(d256 a, d256 b) { return __builtin_ia32_maxpd256(a, b); }
SHADER_MATH_INLINE d256 d_fmadd(d256 a, d256 b, d256 c) { return __builtin_ia32_vfmaddpd256(a, b, c); }
SHADER_MATH_INLINE d256 d_fnmadd(d256 a, d256 b, d256 c) { return __builtin_ia32_vfmaddpd256(-a, b, c); }
SHADER_MATH_INLINE d256 d_and(d256 a, d256 b) { return reinterpret_cast<d256>(reinterpret_cast<l256>(a) & reinterpret_cast<l256>(b)); }
SHADER_MATH_INLINE d256 d_or(d256 a, d256 b) { return reinterpret_cast<d256>(reinterpret_cast<l256>(a) | reinterpret_cast<l256>(b)); }
SHADER_MATH_INLINE d256 d_xor(d256 a, d256 b) { return reinterpret_cast<d256>(reinterpret_cast<l256>(a) ^ reinterpret_cast<l256>(b)); }
SHADER_MATH_INLINE d256 d_andnot(d256 a, d256 b) { return reinterpret_cast<d256>(~reinterpret_cast<l256>(a) & reinterpret_cast<l256>(b)); }
SHADER_MATH_INLINE d256 d_lt(d256 a, d256 b) { return __builtin_ia32_cmppd256(a, b, 17); }  // _CMP_LT_OQ
// P is one of the _CMP_ predicates
template <int P>
SHADER_MATH_INLINE d256 d_cmp(d256 a, d256 b) { return __builtin_ia32_cmppd256(a, b, P); }
template <int M>
SHADER_MATH_INLINE d256 d_round(d256 a) { return __builtin_ia32_roundpd256(a, M); }
SHADER_MATH_INLINE d256 d_join(__m128d lo, __m128d hi) {
    return __builtin_ia32_vinsertf128_pd256(__builtin_ia32_pd256_pd(lo), hi, 1);
}
SHADER_MATH_INLINE __m128d d_lo(d256 a) { return __builtin_ia32_pd_pd256(a); }
SHADER_MATH_INLINE __m128d d_hi(d256 a) { return __builtin_ia32_vextractf128_pd256(a, 1); }
// m ? a : b, by the sign of each int32 lane of m, and of each double of m
SHADER_MATH_INLINE d256 d_sel(__m128i m, d256 a, d256 b) {
    return __builtin_ia32_blendvpd256(b, a, reinterpret_cast<d256>(__builtin_ia32_pmovsxdq256(reinterpret_cast<__v4si>(m))));
}
SHADER_MATH_INLINE d256 d_blend(d256 m, d256 a, d256 b) { return __builtin_ia32_blendvpd256(b, a, m); }
SHADER_MATH_INLINE d256 d_from_f32(__m128 a) { return __builtin_ia32_cvtps2pd256(a); }
SHADER_MATH_INLINE __m128 d_to_f32(d256 a) { return __builtin_ia32_cvtpd2ps256(a); }
SHADER_MATH_INLINE d256 d_from_i32(__m128i a) { return __builtin_ia32_cvtdq2pd256(reinterpret_cast<__v4si>(a)); }
SHADER_MATH_INLINE __m128i d_nearest(d256 a) { return reinterpret_cast<__m128i>(__builtin_ia32_cvtpd2dq256(a)); }
SHADER_MATH_INLINE __m128i d_truncate(d256 a) { return reinterpret_cast<__m128i>(__builtin_ia32_cvttpd2dq256(a)); }
// four int32 to 64 bits, shifted left by K
template <int K>
SHADER_MATH_INLINE d256 d_bits_shl(__m128i a) {
    return reinterpret_cast<d256>(reinterpret_cast<l256>(__builtin_ia32_pmovsxdq256(reinterpret_cast<__v4si>(a))) << K);
}
template <int K>
SHADER_MATH_INLINE d256 d_shl64(d256 a) { return reinterpret_cast<d256>(reinterpret_cast<l256>(a) << K); }
// the bits of b shifted left by 52, added to those of a
SHADER_MATH_INLINE d256 d_add_shl52(d256 a, d256 b) {
    using u256 = unsigned long long __attribute__((__vector_size__(32), __may_alias__));
    return reinterpret_cast<d256>(reinterpret_cast<u256>(a) + (reinterpret_cast<u256>(b) << 52));
}
SHADER_MATH_INLINE d256 d_sub_hi(d256 a, d256 b) { return reinterpret_cast<d256>(reinterpret_cast<i256>(a) - reinterpret_cast<i256>(b)); }
// the high halves of the four lanes
SHADER_MATH_INLINE __m128i d_hi32(d256 a) {
    const i256 v = reinterpret_cast<i256>(a);
    return _mm_set_epi32(v[7], v[5], v[3], v[1]);
}
#  else
using d256 = __m256d;
#    if defined(_MSC_VER) && !defined(__clang__)
// As integers: from _mm256_set1_pd, _mm256_set_pd and _mm_set_sd, MSVC (19.44,
// /O2 /arch:AVX2) can read a lane of another vector than the one asked for.
SHADER_MATH_INLINE __m128i d_bits(const double& s) { return _mm_loadl_epi64(reinterpret_cast<const __m128i*>(&s)); }
SHADER_MATH_INLINE d256 d_splat(double s) {
    return _mm256_castsi256_pd(_mm256_broadcastq_epi64(d_bits(s)));
}
SHADER_MATH_INLINE d256 d_set(double x, double y, double z, double w) {
    return _mm256_castsi256_pd(_mm256_inserti128_si256(_mm256_castsi128_si256(_mm_unpacklo_epi64(d_bits(x), d_bits(y))),
                                                       _mm_unpacklo_epi64(d_bits(z), d_bits(w)), 1));
}
#    else
SHADER_MATH_INLINE d256 d_splat(double s) { return _mm256_set1_pd(s); }
SHADER_MATH_INLINE d256 d_set(double x, double y, double z, double w) { return _mm256_set_pd(w, z, y, x); }
#    endif
SHADER_MATH_INLINE d256 d_load(const double* p) { return _mm256_loadu_pd(p); }
SHADER_MATH_INLINE void d_store(double* p, d256 a) { _mm256_storeu_pd(p, a); }
SHADER_MATH_INLINE d256 d_add(d256 a, d256 b) { return _mm256_add_pd(a, b); }
SHADER_MATH_INLINE d256 d_sub(d256 a, d256 b) { return _mm256_sub_pd(a, b); }
SHADER_MATH_INLINE d256 d_mul(d256 a, d256 b) { return _mm256_mul_pd(a, b); }
SHADER_MATH_INLINE d256 d_div(d256 a, d256 b) { return _mm256_div_pd(a, b); }
SHADER_MATH_INLINE d256 d_sqrt(d256 a) { return _mm256_sqrt_pd(a); }
SHADER_MATH_INLINE d256 d_min(d256 a, d256 b) { return _mm256_min_pd(a, b); }
SHADER_MATH_INLINE d256 d_max(d256 a, d256 b) { return _mm256_max_pd(a, b); }
SHADER_MATH_INLINE d256 d_fmadd(d256 a, d256 b, d256 c) { return _mm256_fmadd_pd(a, b, c); }
SHADER_MATH_INLINE d256 d_fnmadd(d256 a, d256 b, d256 c) { return _mm256_fnmadd_pd(a, b, c); }
SHADER_MATH_INLINE d256 d_and(d256 a, d256 b) { return _mm256_and_pd(a, b); }
SHADER_MATH_INLINE d256 d_or(d256 a, d256 b) { return _mm256_or_pd(a, b); }
SHADER_MATH_INLINE d256 d_xor(d256 a, d256 b) { return _mm256_xor_pd(a, b); }
SHADER_MATH_INLINE d256 d_andnot(d256 a, d256 b) { return _mm256_andnot_pd(a, b); }
SHADER_MATH_INLINE d256 d_lt(d256 a, d256 b) { return _mm256_cmp_pd(a, b, _CMP_LT_OQ); }
template <int P>
SHADER_MATH_INLINE d256 d_cmp(d256 a, d256 b) { return _mm256_cmp_pd(a, b, P); }
template <int M>
SHADER_MATH_INLINE d256 d_round(d256 a) { return _mm256_round_pd(a, M); }
SHADER_MATH_INLINE d256 d_join(__m128d lo, __m128d hi) {
    return _mm256_insertf128_pd(_mm256_castpd128_pd256(lo), hi, 1);
}
SHADER_MATH_INLINE __m128d d_lo(d256 a) { return _mm256_castpd256_pd128(a); }
SHADER_MATH_INLINE __m128d d_hi(d256 a) { return _mm256_extractf128_pd(a, 1); }
SHADER_MATH_INLINE d256 d_sel(__m128i m, d256 a, d256 b) {
    return _mm256_blendv_pd(b, a, _mm256_castsi256_pd(_mm256_cvtepi32_epi64(m)));
}
SHADER_MATH_INLINE d256 d_blend(d256 m, d256 a, d256 b) { return _mm256_blendv_pd(b, a, m); }
SHADER_MATH_INLINE d256 d_from_f32(__m128 a) { return _mm256_cvtps_pd(a); }
SHADER_MATH_INLINE __m128 d_to_f32(d256 a) { return _mm256_cvtpd_ps(a); }
SHADER_MATH_INLINE d256 d_from_i32(__m128i a) { return _mm256_cvtepi32_pd(a); }
SHADER_MATH_INLINE __m128i d_nearest(d256 a) { return _mm256_cvtpd_epi32(a); }
SHADER_MATH_INLINE __m128i d_truncate(d256 a) { return _mm256_cvttpd_epi32(a); }
template <int K>
SHADER_MATH_INLINE d256 d_bits_shl(__m128i a) {
    return _mm256_castsi256_pd(_mm256_slli_epi64(_mm256_cvtepi32_epi64(a), K));
}
template <int K>
SHADER_MATH_INLINE d256 d_shl64(d256 a) { return _mm256_castsi256_pd(_mm256_slli_epi64(_mm256_castpd_si256(a), K)); }
SHADER_MATH_INLINE d256 d_add_shl52(d256 a, d256 b) {
    return _mm256_castsi256_pd(_mm256_add_epi64(_mm256_castpd_si256(a), _mm256_slli_epi64(_mm256_castpd_si256(b), 52)));
}
SHADER_MATH_INLINE d256 d_sub_hi(d256 a, d256 b) {
    return _mm256_castsi256_pd(_mm256_sub_epi32(_mm256_castpd_si256(a), _mm256_castpd_si256(b)));
}
SHADER_MATH_INLINE __m128i d_hi32(d256 a) {
    const __m128 lo = _mm_castpd_ps(_mm256_castpd256_pd128(a)), hi = _mm_castpd_ps(_mm256_extractf128_pd(a, 1));
    return _mm_castps_si128(_mm_shuffle_ps(lo, hi, _MM_SHUFFLE(3, 1, 3, 1)));
}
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
