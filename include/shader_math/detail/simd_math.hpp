// Transcendental functions on float lanes, computed in double, two lanes at a
// time: range reduction and a polynomial whose error is far below half an ulp
// of a float, then one rounding. The results are as accurate as a good libm
// (0.51 ulp) or better and, because double hides the rounding of the steps in
// between, practically the same with and without FMA.
// Included exclusively via <shader_math/simd.hpp>; do not include directly.
#pragma once

#if !defined(SHADER_MATH_SIMD_DISPATCH)
#  error "shader-math: include <shader_math/simd.hpp> instead of detail/simd_math.hpp"
#endif

#include <cstdint>

namespace shader_math {
namespace detail {
namespace simd_math {

// ---- two double lanes ------------------------------------------------------
#if defined(SHADER_MATH_ISA_NEON)

using d2 = float64x2_t;
using m2 = uint64x2_t;  // all bits of a lane set or clear
using i2 = int64x2_t;   // small integers

SHADER_MATH_INLINE d2 splat(double s) { return vdupq_n_f64(s); }
SHADER_MATH_INLINE d2 add(d2 a, d2 b) { return vaddq_f64(a, b); }
SHADER_MATH_INLINE d2 sub(d2 a, d2 b) { return vsubq_f64(a, b); }
SHADER_MATH_INLINE d2 mul(d2 a, d2 b) { return vmulq_f64(a, b); }
SHADER_MATH_INLINE d2 div(d2 a, d2 b) { return vdivq_f64(a, b); }
SHADER_MATH_INLINE d2 sqrt(d2 a) { return vsqrtq_f64(a); }
SHADER_MATH_INLINE d2 abs(d2 a) { return vabsq_f64(a); }
// a * b + c and c - a * b
SHADER_MATH_INLINE d2 madd(d2 a, d2 b, d2 c) { return vfmaq_f64(c, a, b); }
SHADER_MATH_INLINE d2 nmadd(d2 a, d2 b, d2 c) { return vfmsq_f64(c, a, b); }
// limits a, and keeps a NaN
SHADER_MATH_INLINE d2 clamp(d2 a, double lo, double hi) {
    return vminq_f64(vmaxq_f64(a, splat(lo)), splat(hi));
}
SHADER_MATH_INLINE m2 eq(d2 a, d2 b) { return vceqq_f64(a, b); }
SHADER_MATH_INLINE m2 lt(d2 a, d2 b) { return vcltq_f64(a, b); }
SHADER_MATH_INLINE m2 both(m2 a, m2 b) { return vandq_u64(a, b); }
SHADER_MATH_INLINE m2 either(m2 a, m2 b) { return vorrq_u64(a, b); }
SHADER_MATH_INLINE d2 sel(m2 m, d2 a, d2 b) { return vbslq_f64(m, a, b); }
// a, and 0 where m is clear (set)
SHADER_MATH_INLINE d2 keep(m2 m, d2 a) { return vreinterpretq_f64_u64(vandq_u64(vreinterpretq_u64_f64(a), m)); }
SHADER_MATH_INLINE d2 drop(m2 m, d2 a) { return vreinterpretq_f64_u64(vbicq_u64(vreinterpretq_u64_f64(a), m)); }
// a with the sign bit flipped where s has it set
SHADER_MATH_INLINE d2 flip(d2 a, d2 s) {
    const uint64x2_t sign = vandq_u64(vreinterpretq_u64_f64(s), vdupq_n_u64(std::uint64_t{1} << 63));
    return vreinterpretq_f64_u64(veorq_u64(vreinterpretq_u64_f64(a), sign));
}
SHADER_MATH_INLINE i2 nearest(d2 a) { return vcvtnq_s64_f64(a); }
SHADER_MATH_INLINE d2 to_d2(i2 n) { return vcvtq_f64_s64(n); }
SHADER_MATH_INLINE i2 plus(i2 n, int k) { return vaddq_s64(n, vdupq_n_s64(k)); }
SHADER_MATH_INLINE m2 odd(i2 n) { return vtstq_s64(n, vdupq_n_s64(1)); }
// a sign bit (as a -0.0) where bit 1 of n is set
SHADER_MATH_INLINE d2 bit1_sign(i2 n) {
    return vreinterpretq_f64_s64(vshlq_n_s64(vandq_s64(n, vdupq_n_s64(2)), 62));
}
// 2^n for -1022 <= n <= 1023
SHADER_MATH_INLINE d2 pow2(i2 n) {
    return vreinterpretq_f64_s64(vshlq_n_s64(vaddq_s64(n, vdupq_n_s64(1023)), 52));
}
// a = m * 2^e for a normal a > 0, with m in [sqrt(0.5), sqrt(2))
SHADER_MATH_INLINE void split(d2 a, d2& m, d2& e) {
    const int64x2_t bits = vreinterpretq_s64_f64(a);
    const int64x2_t k = vshrq_n_s64(vsubq_s64(bits, vdupq_n_s64(0x3FE6A09E00000000)), 52);
    m = vreinterpretq_f64_s64(vsubq_s64(bits, vshlq_n_s64(k, 52)));
    e = vcvtq_f64_s64(k);
}
SHADER_MATH_INLINE d2 lo_half(freg v) { return vcvt_f64_f32(vget_low_f32(v)); }
SHADER_MATH_INLINE d2 hi_half(freg v) { return vcvt_high_f64_f32(v); }
SHADER_MATH_INLINE freg join(d2 lo, d2 hi) { return vcvt_high_f32_f64(vcvt_f32_f64(lo), hi); }
SHADER_MATH_INLINE freg join(d2 lo) { return vcombine_f32(vcvt_f32_f64(lo), vdup_n_f32(0.0f)); }

#elif defined(SHADER_MATH_HAS_D256)  // AVX2 with FMA: all four lanes at once

using d2 = vex::d256;
using m2 = vex::d256;
using i2 = __m128i;

SHADER_MATH_INLINE d2 splat(double s) { return vex::d_splat(s); }
SHADER_MATH_INLINE d2 add(d2 a, d2 b) { return vex::d_add(a, b); }
SHADER_MATH_INLINE d2 sub(d2 a, d2 b) { return vex::d_sub(a, b); }
SHADER_MATH_INLINE d2 mul(d2 a, d2 b) { return vex::d_mul(a, b); }
SHADER_MATH_INLINE d2 div(d2 a, d2 b) { return vex::d_div(a, b); }
SHADER_MATH_INLINE d2 sqrt(d2 a) { return vex::d_sqrt(a); }
SHADER_MATH_INLINE d2 abs(d2 a) { return vex::d_andnot(splat(-0.0), a); }
SHADER_MATH_INLINE d2 madd(d2 a, d2 b, d2 c) { return vex::d_fmadd(a, b, c); }
SHADER_MATH_INLINE d2 nmadd(d2 a, d2 b, d2 c) { return vex::d_fnmadd(a, b, c); }
// the second operand where one is NaN, as below
SHADER_MATH_INLINE d2 clamp(d2 a, double lo, double hi) {
    return vex::d_min(splat(hi), vex::d_max(splat(lo), a));
}
SHADER_MATH_INLINE m2 lt(d2 a, d2 b) { return vex::d_lt(a, b); }
// by the sign of each lane of m
SHADER_MATH_INLINE d2 sel(m2 m, d2 a, d2 b) { return vex::d_blend(m, a, b); }
SHADER_MATH_INLINE d2 keep(m2 m, d2 a) { return vex::d_and(m, a); }
SHADER_MATH_INLINE d2 drop(m2 m, d2 a) { return vex::d_andnot(m, a); }
SHADER_MATH_INLINE d2 flip(d2 a, d2 s) { return vex::d_xor(a, vex::d_and(s, splat(-0.0))); }
SHADER_MATH_INLINE i2 nearest(d2 a) { return vex::d_nearest(a); }
SHADER_MATH_INLINE d2 to_d2(i2 n) { return vex::d_from_i32(n); }
SHADER_MATH_INLINE i2 plus(i2 n, int k) { return _mm_add_epi32(n, _mm_set1_epi32(k)); }
SHADER_MATH_INLINE m2 odd(i2 n) {
    return vex::d_bits_shl<0>(_mm_sub_epi32(_mm_setzero_si128(), _mm_and_si128(n, _mm_set1_epi32(1))));
}
SHADER_MATH_INLINE d2 bit1_sign(i2 n) { return vex::d_bits_shl<62>(_mm_and_si128(n, _mm_set1_epi32(2))); }
SHADER_MATH_INLINE d2 pow2(i2 n) { return vex::d_bits_shl<52>(_mm_add_epi32(n, _mm_set1_epi32(1023))); }
// for the integer in the low bits of b: a * 2^n, and odd() and bit1_sign(), of
// which only the sign bits count
SHADER_MATH_INLINE d2 add_exponent(d2 a, d2 b) { return vex::d_add_shl52(a, b); }
SHADER_MATH_INLINE m2 odd(d2 b) { return vex::d_shl64<63>(b); }
SHADER_MATH_INLINE d2 bit1_sign(d2 b) { return vex::d_shl64<62>(b); }
SHADER_MATH_INLINE void split(d2 a, d2& m, d2& e) {
    // on the high half of each lane, as below
    const __m128i k = _mm_srai_epi32(_mm_sub_epi32(vex::d_hi32(a), _mm_set1_epi32(0x3FE6A09E)), 20);
    m = vex::d_sub_hi(a, vex::d_bits_shl<52>(k));
    e = vex::d_from_i32(k);
}

#else  // SSE2

using d2 = __m128d;
using m2 = __m128d;
using i2 = __m128i;  // the integers are the two low 32-bit lanes

SHADER_MATH_INLINE d2 splat(double s) { return _mm_set1_pd(s); }
SHADER_MATH_INLINE d2 add(d2 a, d2 b) { return _mm_add_pd(a, b); }
SHADER_MATH_INLINE d2 sub(d2 a, d2 b) { return _mm_sub_pd(a, b); }
SHADER_MATH_INLINE d2 mul(d2 a, d2 b) { return _mm_mul_pd(a, b); }
SHADER_MATH_INLINE d2 div(d2 a, d2 b) { return _mm_div_pd(a, b); }
SHADER_MATH_INLINE d2 sqrt(d2 a) { return _mm_sqrt_pd(a); }
SHADER_MATH_INLINE d2 abs(d2 a) { return _mm_andnot_pd(_mm_set1_pd(-0.0), a); }
SHADER_MATH_INLINE d2 madd(d2 a, d2 b, d2 c) {
#  if defined(SHADER_MATH_HAS_FMA)
    return vex::fmadd(a, b, c);
#  else
    return _mm_add_pd(_mm_mul_pd(a, b), c);
#  endif
}
SHADER_MATH_INLINE d2 nmadd(d2 a, d2 b, d2 c) {
#  if defined(SHADER_MATH_HAS_FMA)
    return vex::fnmadd(a, b, c);
#  else
    return _mm_sub_pd(c, _mm_mul_pd(a, b));
#  endif
}
// minpd / maxpd return the second operand when one is NaN
SHADER_MATH_INLINE d2 clamp(d2 a, double lo, double hi) {
    return _mm_min_pd(splat(hi), _mm_max_pd(splat(lo), a));
}
SHADER_MATH_INLINE m2 eq(d2 a, d2 b) { return _mm_cmpeq_pd(a, b); }
SHADER_MATH_INLINE m2 lt(d2 a, d2 b) { return _mm_cmplt_pd(a, b); }
SHADER_MATH_INLINE m2 both(m2 a, m2 b) { return _mm_and_pd(a, b); }
SHADER_MATH_INLINE m2 either(m2 a, m2 b) { return _mm_or_pd(a, b); }
SHADER_MATH_INLINE d2 sel(m2 m, d2 a, d2 b) {
    return _mm_or_pd(_mm_and_pd(m, a), _mm_andnot_pd(m, b));
}
SHADER_MATH_INLINE d2 keep(m2 m, d2 a) { return _mm_and_pd(m, a); }
SHADER_MATH_INLINE d2 drop(m2 m, d2 a) { return _mm_andnot_pd(m, a); }
SHADER_MATH_INLINE d2 flip(d2 a, d2 s) { return _mm_xor_pd(a, _mm_and_pd(s, _mm_set1_pd(-0.0))); }
SHADER_MATH_INLINE i2 nearest(d2 a) { return _mm_cvtpd_epi32(a); }
SHADER_MATH_INLINE d2 to_d2(i2 n) { return _mm_cvtepi32_pd(n); }
SHADER_MATH_INLINE i2 plus(i2 n, int k) { return _mm_add_epi32(n, _mm_set1_epi32(k)); }
SHADER_MATH_INLINE m2 odd(i2 n) {
    const __m128i one = _mm_set1_epi32(1);
    const __m128i m = _mm_cmpeq_epi32(_mm_and_si128(n, one), one);
    return _mm_castsi128_pd(_mm_unpacklo_epi32(m, m));
}
SHADER_MATH_INLINE d2 bit1_sign(i2 n) {
    const __m128i s = _mm_slli_epi32(_mm_and_si128(n, _mm_set1_epi32(2)), 30);
    return _mm_castsi128_pd(_mm_unpacklo_epi32(_mm_setzero_si128(), s));
}
// for the integer in the low bits of b: a * 2^n, and odd() and bit1_sign(), where
// only the sign bit of the latter counts
SHADER_MATH_INLINE d2 add_exponent(d2 a, d2 b) {
    return _mm_castsi128_pd(_mm_add_epi64(_mm_castpd_si128(a), _mm_slli_epi64(_mm_castpd_si128(b), 52)));
}
SHADER_MATH_INLINE m2 odd(d2 b) {
    const __m128i low = _mm_shuffle_epi32(_mm_castpd_si128(b), _MM_SHUFFLE(2, 2, 0, 0));
    return _mm_castsi128_pd(_mm_srai_epi32(_mm_slli_epi32(low, 31), 31));
}
SHADER_MATH_INLINE d2 bit1_sign(d2 b) { return _mm_castsi128_pd(_mm_slli_epi64(_mm_castpd_si128(b), 62)); }
SHADER_MATH_INLINE d2 pow2(i2 n) {
    const __m128i s = _mm_slli_epi32(_mm_add_epi32(n, _mm_set1_epi32(1023)), 20);
    return _mm_castsi128_pd(_mm_unpacklo_epi32(_mm_setzero_si128(), s));
}
SHADER_MATH_INLINE void split(d2 a, d2& m, d2& e) {
    // on the high half of each lane, which SSE2 can shift with its sign
    const __m128i bits = _mm_castpd_si128(a);
    const __m128i d = _mm_sub_epi32(bits, _mm_set_epi32(0x3FE6A09E, 0, 0x3FE6A09E, 0));
    m = _mm_castsi128_pd(
        _mm_sub_epi32(bits, _mm_and_si128(d, _mm_set_epi32(-0x100000, 0, -0x100000, 0))));
    e = _mm_cvtepi32_pd(_mm_shuffle_epi32(_mm_srai_epi32(d, 20), _MM_SHUFFLE(3, 1, 3, 1)));
}
SHADER_MATH_INLINE d2 lo_half(freg v) { return _mm_cvtps_pd(v); }
SHADER_MATH_INLINE d2 hi_half(freg v) { return _mm_cvtps_pd(_mm_movehl_ps(v, v)); }
SHADER_MATH_INLINE freg join(d2 lo, d2 hi) { return _mm_movelh_ps(_mm_cvtpd_ps(lo), _mm_cvtpd_ps(hi)); }
SHADER_MATH_INLINE freg join(d2 lo) { return _mm_cvtpd_ps(lo); }

#endif

// ---- functions of two lanes (four with AVX2) ------------------------------------------------
inline constexpr double pi = 3.141592653589793;
inline constexpr double ln2 = 0.6931471805599453;
inline constexpr double log2_e = 1.4426950408889634;

#if defined(SHADER_MATH_ISA_SSE2) && !defined(SHADER_MATH_HAS_FMA)
// c0 + c1 * x + c2 * x^2 + ..., for up to eight coefficients. By pairs and fours
// (Estrin's scheme) rather than one by one, where each step would wait for the
// one before. With FMA there are half as many operations to wait for, and the
// powers of x cost more than they save.
SHADER_MATH_INLINE d2 poly2(d2 x, double c0, double c1) { return madd(x, splat(c1), splat(c0)); }
SHADER_MATH_INLINE d2 poly4(d2 x, d2 x2, double c0, double c1, double c2, double c3) {
    return madd(x2, poly2(x, c2, c3), poly2(x, c0, c1));
}
SHADER_MATH_INLINE d2 poly(d2 x, double c0, double c1, double c2, double c3, double c4) {
    const d2 x2 = mul(x, x);
    return madd(mul(x2, x2), splat(c4), poly4(x, x2, c0, c1, c2, c3));
}
SHADER_MATH_INLINE d2 poly(d2 x, double c0, double c1, double c2, double c3, double c4, double c5, double c6) {
    const d2 x2 = mul(x, x);
    return madd(mul(x2, x2), madd(x2, splat(c6), poly2(x, c4, c5)), poly4(x, x2, c0, c1, c2, c3));
}
SHADER_MATH_INLINE d2 poly(d2 x, double c0, double c1, double c2, double c3, double c4, double c5, double c6, double c7) {
    const d2 x2 = mul(x, x);
    return madd(mul(x2, x2), poly4(x, x2, c4, c5, c6, c7), poly4(x, x2, c0, c1, c2, c3));
}
#else
// c0 + x * (c1 + x * (...))
template <class... C>
SHADER_MATH_INLINE d2 poly(d2 x, double c0, C... c) {
    if constexpr (sizeof...(C) == 0)
        return splat(c0);
    else
        return madd(x, poly(x, c...), splat(c0));
}
#endif

#if defined(SHADER_MATH_ISA_SSE2) && !defined(_M_FP_FAST)
#  define SM_ROUND_BY_ADDING 1
// the integer nearest to t, and b with that integer in its low bits, for
// |t| < 2^51
SHADER_MATH_INLINE d2 nearest(d2 t, d2& b) {
    const d2 magic = splat(6755399441055744.0);  // 1.5 * 2^52
    // (each step as written: reassociated, as -ffast-math allows, this would be t)
    b = add(t, magic);
#  if defined(__GNUC__)
    __asm__("" : "+x"(b));
#  endif
    d2 n = sub(b, magic);
#  if defined(__GNUC__)
    __asm__("" : "+x"(n));
#  endif
    return n;
}
#endif

// 2^x. Limited to exponents of which a float is infinite or 0
SHADER_MATH_INLINE d2 exp2(d2 x) {
    const d2 t = clamp(x, -400.0, 400.0);
#if defined(SM_ROUND_BY_ADDING)
    d2 b;
    const d2 r = sub(t, nearest(t, b));
#else
    const i2 n = nearest(t);
    const d2 r = sub(t, to_d2(n));
#endif
    const d2 p = poly(r, 1.0, 0.6931471805599453, 0.24022650922288757, 0.055504108839096185, 0.009618056678524637,
                      0.001333350238616277, 0.0001546144469856913, 1.5297323760701075e-05);
#if defined(SM_ROUND_BY_ADDING)
    return add_exponent(p, b);
#else
    return mul(pow2(n), p);
#endif
}
SHADER_MATH_INLINE d2 exp(d2 x) { return exp2(mul(x, splat(log2_e))); }

// log(x) for 0 < x < infinity in units of log(b), given 1 / ln(b) and ln(2) / ln(b)
SHADER_MATH_INLINE d2 log(d2 x, double scale, double scale2) {
    d2 m, e;
    split(x, m, e);
    const d2 s = div(sub(m, splat(1.0)), add(m, splat(1.0)));
    // log(m) = 2 atanh(s)
    const double k = 2.0 * scale;
    const d2 p = poly(mul(s, s), k, 0.33333333277248545 * k, 0.20000060919903062 * k, 0.14275410407980332 * k,
                      0.11665233608151918 * k);
    return scale2 == 1.0 ? madd(s, p, e) : madd(e, splat(scale2), mul(s, p));
}
SHADER_MATH_INLINE d2 log(d2 x) { return log(x, 1.0, ln2); }
SHADER_MATH_INLINE d2 log2(d2 x) { return log(x, log2_e, 1.0); }
SHADER_MATH_INLINE d2 log10(d2 x) { return log(x, 0.4342944819032518, 0.3010299956639812); }

// for 0 < x < infinity and a finite y
SHADER_MATH_INLINE d2 pow(d2 x, d2 y) { return exp2(mul(y, log2(x))); }

// x = n * pi/2 + r with |r| <= pi/4, for |x| < 2^20: the first part of pi/2 has
// 33 bits, so that n times it is exact
inline constexpr float reduce_max = 1048576.0f;
#if defined(SM_ROUND_BY_ADDING)
using n2 = d2;  // n in the low bits
#  undef SM_ROUND_BY_ADDING
SHADER_MATH_INLINE d2 nearest_n(d2 t, n2& n) { return nearest(t, n); }
SHADER_MATH_INLINE n2 next(n2 n) { return add(n, splat(1.0)); }
#else
using n2 = i2;
SHADER_MATH_INLINE d2 nearest_n(d2 t, n2& n) { return to_d2(n = nearest(t)); }
SHADER_MATH_INLINE n2 next(n2 n) { return plus(n, 1); }
#endif
SHADER_MATH_INLINE n2 reduce(d2 x, d2& r) {
    n2 n;
    const d2 k = nearest_n(mul(x, splat(0.6366197723675814)), n);
    r = nmadd(k, splat(6.077100506506192e-11), nmadd(k, splat(1.5707963267341256), x));
    return n;
}
SHADER_MATH_INLINE d2 sin_poly(d2 r, d2 z) {
    return mul(r, poly(z, 1.0, -0.1666666666385529, 0.008333331874710208, -0.00019840086735384846,
                2.724992580305979e-06));
}
SHADER_MATH_INLINE d2 cos_poly(d2 z) {
    return poly(z, 1.0, -0.49999999969119313, 0.04166665064451703, -0.0013887589155600576,
                2.4463788293265746e-05);
}
// sin(r + n * pi/2)
SHADER_MATH_INLINE d2 sin_quadrant(d2 s, d2 c, n2 n) { return flip(sel(odd(n), c, s), bit1_sign(n)); }
SHADER_MATH_INLINE d2 sin(d2 x) {
    d2 r;
    const n2 n = reduce(x, r);
    const d2 z = mul(r, r);
    return sin_quadrant(sin_poly(r, z), cos_poly(z), n);
}
SHADER_MATH_INLINE d2 cos(d2 x) {
    d2 r;
    const n2 n = reduce(x, r);
    const d2 z = mul(r, r);
    return sin_quadrant(sin_poly(r, z), cos_poly(z), next(n));
}
SHADER_MATH_INLINE void sincos(d2 x, d2& s, d2& c) {
    d2 r;
    const n2 n = reduce(x, r);
    const d2 z = mul(r, r);
    const d2 sp = sin_poly(r, z), cp = cos_poly(z);
    s = sin_quadrant(sp, cp, n);
    c = sin_quadrant(sp, cp, next(n));
}
SHADER_MATH_INLINE d2 tan(d2 x) {
    d2 r;
    const n2 n = reduce(x, r);
    const d2 z = mul(r, r);
    const d2 s = sin_poly(r, z), c = cos_poly(z);
    const m2 o = odd(n);
    // tan(r + pi/2) = -cos(r) / sin(r)
    return div(sel(o, c, s), sel(o, flip(s, splat(-0.0)), c));
}

// atan(y / x) for y, x >= 0, with lo = tan(pi/8) * x and hi = x / tan(pi/8): around
// 0, 1 and infinity, as the atan of y / x, of (y - x) / (y + x) and of -x / y.
// NaN for two zeros and for two infinities
SHADER_MATH_INLINE d2 atan_ratio(d2 y, d2 x, d2 lo, d2 hi) {
    const m2 small = lt(y, lo), large = lt(hi, y);
    const d2 num = sub(drop(large, y), drop(small, x));
    const d2 den = add(drop(large, x), drop(small, y));
    const d2 base = add(drop(small, splat(pi / 4)), keep(large, splat(pi / 4)));
    const d2 t = div(num, den);
    return add(base, mul(t, poly(mul(t, t), 1.0, -0.333333332792548, 0.19999977258688387,
                -0.14284151193628614, 0.11071365021884794, -0.08624676145249494, 0.050481385120797445)));
}
inline constexpr double tan_pi_8 = 0.41421356237309503, cot_pi_8 = 2.414213562373095;
SHADER_MATH_INLINE d2 atan(d2 x) {
    return flip(atan_ratio(abs(x), splat(1.0), splat(tan_pi_8), splat(cot_pi_8)), x);
}
SHADER_MATH_INLINE d2 atan2(d2 y, d2 x) {
    const d2 a = abs(x);
    const d2 r = atan_ratio(abs(y), a, mul(a, splat(tan_pi_8)), mul(a, splat(cot_pi_8)));
    return flip(sel(lt(x, splat(0.0)), sub(splat(pi), r), r), y);
}

// asin(s) for 0 <= s <= 0.5, z = s * s
SHADER_MATH_INLINE d2 asin_poly(d2 s, d2 z) {
    return mul(s, poly(z, 1.0, 0.16666666686085643, 0.07499992404401838, 0.04464766388813485,
                0.030269138728589183, 0.023611817008891752, 0.010574415516912907, 0.030974540371355073));
}
SHADER_MATH_INLINE d2 asin(d2 x) {
    const d2 a = abs(x);
    const m2 small = lt(a, splat(0.5));
    const d2 z = sel(small, mul(a, a), mul(sub(splat(1.0), a), splat(0.5)));
    const d2 p = asin_poly(sel(small, a, sqrt(z)), z);
    return flip(sel(small, p, nmadd(splat(2.0), p, splat(pi / 2))), x);
}
SHADER_MATH_INLINE d2 acos(d2 x) {
    const d2 a = abs(x);
    const m2 small = lt(a, splat(0.5));
    const d2 z = sel(small, mul(a, a), mul(sub(splat(1.0), a), splat(0.5)));
    const d2 p = asin_poly(sel(small, a, sqrt(z)), z);
    const d2 large = add(p, p);
    return sel(small, sub(splat(pi / 2), flip(p, x)), sel(lt(x, splat(0.0)), sub(splat(pi), large), large));
}

// (e^x - e^-x) / 2 loses its digits near 0
SHADER_MATH_INLINE d2 sinh_of(d2 x, d2 e, d2 inv) {
    const d2 z = mul(x, x);
    const d2 p = mul(x, poly(z, 1.0, 0.16666666646842135, 0.00833333967591706, 0.00019838101968683888,
                2.8062802582276946e-06));
    return sel(lt(z, splat(1.0)), p, mul(sub(e, inv), splat(0.5)));
}
SHADER_MATH_INLINE d2 sinh(d2 x) {
    const d2 e = exp(x);
    return sinh_of(x, e, div(splat(1.0), e));
}
SHADER_MATH_INLINE d2 cosh(d2 x) {
    const d2 e = exp(x);
    return mul(add(e, div(splat(1.0), e)), splat(0.5));
}
SHADER_MATH_INLINE d2 tanh(d2 x) {
    const d2 e = exp(x);
    const d2 inv = div(splat(1.0), e);
    return div(sinh_of(x, e, inv), mul(add(e, inv), splat(0.5)));
}

// The logarithm loses its digits near 0, where x - x^3 * c is enough
SHADER_MATH_INLINE d2 near_0(d2 x, double c, d2 r) {
    const d2 z = mul(x, x);
    return sel(lt(z, splat(1e-6)), mul(x, madd(z, splat(c), splat(1.0))), r);
}
// for a finite x
SHADER_MATH_INLINE d2 asinh(d2 x) {
    const d2 a = abs(x);
    return near_0(x, -1.0 / 6.0, flip(log(add(a, sqrt(madd(a, a, splat(1.0))))), x));
}
// for 1 <= x < infinity
SHADER_MATH_INLINE d2 acosh(d2 x) { return log(add(x, sqrt(sub(mul(x, x), splat(1.0))))); }
// for |x| < 1
SHADER_MATH_INLINE d2 atanh(d2 x) {
    const d2 one = splat(1.0);
    return near_0(x, 1.0 / 3.0, mul(log(div(add(one, x), sub(one, x))), splat(0.5)));
}

// ---- on a float register ---------------------------------------------------
// name_regs<N>, for the first N lanes (2 or 4). Not forced inline: a call costs
// little next to the work, and keeps the caller small.
#if defined(SHADER_MATH_HAS_D256)
#  define SM_SIMD_MATH1(name)   \
    template <int N>            \
    inline freg name##_regs(freg v) { return vex::d_to_f32(name(vex::d_from_f32(v))); }
#  define SM_SIMD_MATH2(name)                                                        \
    template <int N>                                                                 \
    inline freg name##_regs(freg a, freg b) {                                        \
        return vex::d_to_f32(name(vex::d_from_f32(a), vex::d_from_f32(b)));          \
    }
#else
#  define SM_SIMD_MATH1(name)                                                        \
    template <int N>                                                                 \
    inline freg name##_regs(freg v) {                                                \
        if constexpr (N == 2)                                                        \
            return join(name(lo_half(v)));                                           \
        else                                                                         \
            return join(name(lo_half(v)), name(hi_half(v)));                         \
    }
#  define SM_SIMD_MATH2(name)                                                        \
    template <int N>                                                                 \
    inline freg name##_regs(freg a, freg b) {                                        \
        if constexpr (N == 2)                                                        \
            return join(name(lo_half(a), lo_half(b)));                               \
        else                                                                         \
            return join(name(lo_half(a), lo_half(b)), name(hi_half(a), hi_half(b))); \
    }
#endif
SM_SIMD_MATH1(exp)
SM_SIMD_MATH1(exp2)
SM_SIMD_MATH1(log)
SM_SIMD_MATH1(log2)
SM_SIMD_MATH1(log10)
SM_SIMD_MATH1(sin)
SM_SIMD_MATH1(cos)
SM_SIMD_MATH1(tan)
SM_SIMD_MATH1(asin)
SM_SIMD_MATH1(acos)
SM_SIMD_MATH1(atan)
SM_SIMD_MATH1(sinh)
SM_SIMD_MATH1(cosh)
SM_SIMD_MATH1(tanh)
SM_SIMD_MATH1(asinh)
SM_SIMD_MATH1(acosh)
SM_SIMD_MATH1(atanh)
SM_SIMD_MATH2(pow)
SM_SIMD_MATH2(atan2)
#undef SM_SIMD_MATH1
#undef SM_SIMD_MATH2
template <int N>
inline void sincos_regs(freg v, freg& s, freg& c) {
#if defined(SHADER_MATH_HAS_D256)
    d2 s4, c4;
    sincos(vex::d_from_f32(v), s4, c4);
    s = vex::d_to_f32(s4);
    c = vex::d_to_f32(c4);
#else
    d2 s0, c0, s1, c1;
    sincos(lo_half(v), s0, c0);
    if constexpr (N == 2) {
        s = join(s0);
        c = join(c0);
    } else {
        sincos(hi_half(v), s1, c1);
        s = join(s0, s1);
        c = join(c0, c1);
    }
#endif
}

}  // namespace simd_math
}  // namespace detail
}  // namespace shader_math
