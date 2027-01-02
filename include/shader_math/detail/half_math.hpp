// Transcendental functions of halves, computed on four float lanes. The functions
// of one argument give, for all 65536 halves and with or without FMA, the value of
// simd_math.hpp, a float with almost no error, rounded to half (and the one tangent
// that rounding twice got wrong, of 29856). atan2 stays within 0.501 ulp.
// Included exclusively via <shader_math/simd.hpp>; do not include directly.
#pragma once

#if !defined(SHADER_MATH_SIMD_DISPATCH)
#  error "shader-math: include <shader_math/simd.hpp> instead of detail/half_math.hpp"
#endif

namespace shader_math {
namespace detail {
namespace half_math {

SHADER_MATH_INLINE freg num(float s) { return ops::splat(s); }
// A step that -ffast-math must not merge with the next
SHADER_MATH_INLINE freg keep(freg v) {
#if (defined(__GNUC__) || defined(__clang__)) && !defined(SHADER_MATH_HAS_FMA) && defined(SHADER_MATH_ISA_SSE2)
    __asm__("" : "+x"(v));
#endif
    return v;
}
// c - a * b
SHADER_MATH_INLINE freg less(freg c, freg a, float b) { return keep(ops::fnmadd(a, num(b), c)); }

#if defined(SHADER_MATH_ISA_SSE2)
SHADER_MATH_INLINE ireg nearest(freg v) { return _mm_cvtps_epi32(v); }
// v within -limit and limit; a NaN stays one
SHADER_MATH_INLINE freg within(float limit, freg v) { return _mm_max_ps(num(-limit), _mm_min_ps(num(limit), v)); }
template <int N>
SHADER_MATH_INLINE ireg shl(ireg v) { return _mm_slli_epi32(v, N); }
template <int N>
SHADER_MATH_INLINE ireg shr(ireg v) { return _mm_srai_epi32(v, N); }
#else
SHADER_MATH_INLINE ireg nearest(freg v) { return vcvtnq_s32_f32(v); }
SHADER_MATH_INLINE freg within(float limit, freg v) { return vmaxq_f32(num(-limit), vminq_f32(num(limit), v)); }
template <int N>
SHADER_MATH_INLINE ireg shl(ireg v) { return vshlq_n_s32(v, N); }
template <int N>
SHADER_MATH_INLINE ireg shr(ireg v) { return vshrq_n_s32(v, N); }
#endif

// The sign bits of v, and m with them (m is not negative, or has the same sign)
SHADER_MATH_INLINE ireg sign_bits(freg v) { return iops::band(iops::bits_from_f32(v), iops::splat(INT32_MIN)); }
SHADER_MATH_INLINE freg with_sign(freg m, freg v) { return iops::bits_to_f32(iops::bor(iops::bits_from_f32(m), sign_bits(v))); }
SHADER_MATH_INLINE freg flip(freg m, ireg signs) { return iops::bits_to_f32(iops::bxor(iops::bits_from_f32(m), signs)); }
// v * 2^n where that is a normal number. (The n of a NaN is 0, or INT32_MIN,
// whose low bits are: the NaN stays one.)
SHADER_MATH_INLINE freg scale(freg v, ireg n) { return iops::bits_to_f32(iops::add(iops::bits_from_f32(v), shl<23>(n))); }

#if !defined(SHADER_MATH_ISA_NEON) && !defined(SHADER_MATH_HAS_FMA)
// c0 + c1 * x + c2 * x^2 + ... by pairs and fours, as in simd_math.hpp
template <int N>
SHADER_MATH_INLINE freg poly(freg x, const float (&c)[N]) {
    static_assert(N == 3 || (N >= 5 && N <= 9));
    const auto pair = [&](int i) { return ops::fmadd(num(c[i + 1]), x, num(c[i])); };
    const freg x2 = ops::mul(x, x);
    if constexpr (N == 3) {
        return ops::fmadd(x2, num(c[2]), pair(0));
    } else {
        const freg x4 = ops::mul(x2, x2), low = ops::fmadd(x2, pair(2), pair(0));
        if constexpr (N == 5) return ops::fmadd(x4, num(c[4]), low);
        else if constexpr (N == 6) return ops::fmadd(x4, pair(4), low);
        else if constexpr (N == 7) return ops::fmadd(x4, ops::fmadd(x2, num(c[6]), pair(4)), low);
        else {
            const freg eight = ops::fmadd(x4, ops::fmadd(x2, pair(6), pair(4)), low);
            if constexpr (N == 8) return eight;
            else return ops::fmadd(ops::mul(x4, x4), num(c[8]), eight);
        }
    }
}
#else
template <int N, int I = 0>
SHADER_MATH_INLINE freg poly(freg x, const float (&c)[N]) {
    if constexpr (I == N - 1) return num(c[I]);
    else return ops::fmadd(poly<N, I + 1>(x, c), x, num(c[I]));
}
#endif
// x + x^3 * (c0 + c1 * x^2 + ...), for z = x^2
template <int N>
SHADER_MATH_INLINE freg odd_poly(freg x, freg z, const float (&c)[N]) { return ops::fmadd(ops::mul(x, z), poly(z, c), x); }

// ---- exp and its relatives ---------------------------------------------------
SHADER_MATH_INLINE freg exp(freg x) {
    static constexpr float c[] = {0.5f, 0.166665182f, 0.0416662022f, 0.00836902484f, 0.00139507244f};
    const freg in = within(20.0f, x);
    const ireg n = nearest(ops::mul(in, num(1.44269504f)));
    const freg nf = iops::to_f32(n);
    const freg r = less(less(in, nf, 0.693145752f), nf, 1.42860677e-06f);
    const freg e = ops::add(ops::fmadd(ops::mul(r, r), poly(r, c), r), num(1.0f));
    return scale(e, n);
}
SHADER_MATH_INLINE freg exp2(freg x) {
    static constexpr float c[] = {0.693147182f, 0.240226507f, 0.055503279f, 0.00961800385f, 0.00134002732f, 0.000154761874f};
    const freg in = within(30.0f, x);
    const ireg n = nearest(in);
    const freg f = ops::sub(in, iops::to_f32(n));
    return scale(ops::fmadd(f, poly(f, c), num(1.0f)), n);
}
SHADER_MATH_INLINE freg sinh(freg x) {
    static constexpr float c[] = {0.166667178f, 0.00833021104f, 0.000203774049f};
    const freg a = ops::abs(x), e = ops::mul(exp(a), num(0.5f));
    const freg large = ops::sub(e, ops::div(num(0.25f), e));
    return with_sign(ops::sel(ops::cmp_lt(a, num(1.0f)), odd_poly(a, ops::mul(a, a), c), large), x);
}
SHADER_MATH_INLINE freg cosh(freg x) {
    const freg e = ops::mul(exp(ops::abs(x)), num(0.5f));
    return ops::add(e, ops::div(num(0.25f), e));
}
SHADER_MATH_INLINE freg tanh(freg x) {
    static constexpr float c[] = {-0.333333164f, 0.133327201f, -0.0538948029f, 0.0214594398f, -0.00766923232f, 0.00174414518f};
    const freg a = ops::abs(x), one = num(1.0f), e = exp(ops::add(a, a));
    const freg large = ops::sub(one, ops::div(num(2.0f), ops::add(e, one)));
    return with_sign(ops::sel(ops::cmp_lt(a, num(0.75f)), odd_poly(a, ops::mul(a, a), c), large), x);
}

// ---- logarithms, for 0 < x < infinity ----------------------------------------
// x = (1 + f) * 2^e, 1 + f from sqrt(0.5) to sqrt(2); f is exact
SHADER_MATH_INLINE freg split(freg x, freg& e) {
    const ireg bits = iops::bits_from_f32(x);
    const ireg k = shr<23>(iops::sub(bits, iops::splat(0x3F3504F3)));
    e = iops::to_f32(k);
    return ops::sub(iops::bits_to_f32(iops::sub(bits, shl<23>(k))), num(1.0f));
}
SHADER_MATH_INLINE freg log(freg x) {
    static constexpr float c[] = {-0.499999911f, 0.333339512f, -0.250017554f, 0.199620724f,
                                  -0.165705115f, 0.149179816f, -0.143075004f, 0.0873479173f};
    freg e;
    const freg f = split(x, e);
    const freg low = ops::fmadd(e, num(1.42860677e-06f), ops::mul(ops::mul(f, f), poly(f, c)));
    return ops::fmadd(e, num(0.693145752f), ops::add(low, f));
}
SHADER_MATH_INLINE freg log2(freg x) {
    static constexpr float c[] = {1.44269502f, -0.721347332f, 0.480910629f, -0.360703677f, 0.287916243f,
                                  -0.238944888f, 0.215715736f, -0.207269296f, 0.125836104f};
    freg e;
    const freg f = split(x, e);
    return ops::fmadd(f, poly(f, c), e);
}
SHADER_MATH_INLINE freg log10(freg x) {
    static constexpr float c[] = {0.434294462f, -0.217147186f, 0.144768536f, -0.108582631f, 0.0866714269f,
                                  -0.0719295815f, 0.0649369061f, -0.0623942763f, 0.037880443f};
    freg e;
    const freg f = split(x, e);
    return ops::fmadd(e, num(0.301025390625f), ops::fmadd(f, poly(f, c), ops::mul(e, num(4.60503898e-06f))));
}

// ---- trigonometric functions -------------------------------------------------
// x = n * pi/2 + r with |r| <= pi/4. The parts of pi/2 are rounded down, so that
// r is -0 for an x of -0; without FMA they are so short that n times the first
// three is exact.
SHADER_MATH_INLINE ireg reduce(freg x, freg& r) {
    const ireg n = nearest(ops::mul(x, num(0.636619772f)));
    const freg f = iops::to_f32(n);
#if defined(SHADER_MATH_ISA_NEON) || defined(SHADER_MATH_HAS_FMA)
    r = less(less(less(x, f, 1.57079625f), f, 7.54978942e-08f), f, 5.39030253e-15f);
#else
    r = less(less(less(less(x, f, 1.5703125f), f, 0.000482559204f), f, 1.2665987e-06f), f, 9.92093518e-10f);
#endif
    return n;
}
// The sine and the cosine of x, but for the sign and, where n is odd, exchanged
SHADER_MATH_INLINE ireg sin_cos(freg x, freg& s, freg& c) {
    static constexpr float cs[] = {-0.166666552f, 0.008332178f, -0.000195172979f};
    static constexpr float cc[] = {0.0416666456f, -0.00138873677f, 2.44384501e-05f};
    freg r;
    const ireg n = reduce(x, r);
    const freg z = ops::mul(r, r);
    s = with_sign(odd_poly(r, z, cs), r);
    c = ops::fmadd(ops::mul(z, z), poly(z, cc), ops::fnmadd(z, num(0.5f), num(1.0f)));
    return n;
}
SHADER_MATH_INLINE mreg is_odd(ireg n) { return iops::cmp_ne(iops::band(n, iops::splat(1)), iops::zero()); }
// bit 1 of n as a sign
SHADER_MATH_INLINE ireg bit1_sign(ireg n) { return iops::band(shl<30>(n), iops::splat(INT32_MIN)); }
SHADER_MATH_INLINE void sincos(freg x, freg& s, freg& c) {
    freg s0, c0;
    const ireg n = sin_cos(x, s0, c0);
    const mreg odd = is_odd(n);
    s = flip(ops::sel(odd, c0, s0), bit1_sign(n));
    c = flip(ops::sel(odd, s0, c0), bit1_sign(iops::add(n, iops::splat(1))));
}
SHADER_MATH_INLINE freg sin(freg x) {
    freg s, c;
    sincos(x, s, c);
    return s;
}
SHADER_MATH_INLINE freg cos(freg x) {
    freg s, c;
    sincos(x, s, c);
    return c;
}
SHADER_MATH_INLINE freg tan(freg x) {
    freg s, c;
    const ireg n = sin_cos(x, s, c);
    const mreg odd = is_odd(n);
    return flip(ops::div(ops::sel(odd, c, s), ops::sel(odd, s, c)), shl<31>(n));
}

inline constexpr float half_pi = 1.57079637f, half_pi_rest = -4.37113883e-08f;  // pi/2 as a sum
// atan for 0 <= t <= 1
SHADER_MATH_INLINE freg atan_poly(freg t) {
    static constexpr float c[] = {-0.333331704f, 0.199941382f, -0.142142072f, 0.106789343f,
                                  -0.0758056417f, 0.0435533784f, -0.0165810809f, 0.00297456468f};
    return odd_poly(t, ops::mul(t, t), c);
}
SHADER_MATH_INLINE freg atan(freg x) {
    freg a = ops::abs(x);
    const freg one = num(1.0f);
#if defined(SHADER_MATH_FINITE_MATH)
    a = within(65536.0f, a);  // (the compiler may divide by an estimate, which fails for infinity)
#endif
    const mreg big = ops::cmp_gt(a, one);
    const freg p = atan_poly(ops::div(ops::sel(big, num(-1.0f), a), ops::sel(big, a, one)));
    return with_sign(ops::sel(big, ops::add(keep(ops::add(p, num(half_pi_rest))), num(half_pi)), p), x);
}
// The angle of the point (x, y); NaN for two zeros and two infinities
SHADER_MATH_INLINE freg atan2(freg y, freg x) {
    const freg ay = ops::abs(y), ax = ops::abs(x);
    const mreg steep = ops::cmp_gt(ay, ax);
    const freg p = atan_poly(ops::div(ops::sel(steep, ax, ay), ops::sel(steep, ay, ax)));
    // p, pi/2 - p, pi/2 + p or pi - p: k * pi/2 and p with the sign of (steep != (x < 0))
    const freg right = iops::bits_to_f32(iops::band(iops::from_mask(ops::cmp_lt(x, ops::zero())), iops::bits_from_f32(num(2.0f))));
    const freg k = ops::sel(steep, num(1.0f), right);
    const freg q = flip(p, iops::bxor(iops::band(iops::from_mask(steep), iops::splat(INT32_MIN)), sign_bits(x)));
    const freg r = ops::fmadd(k, num(half_pi), keep(ops::fmadd(k, num(half_pi_rest), q)));
    return flip(r, sign_bits(y));
}
// asin of a = |x| up to 0.5, or beyond it half of acos(a)
SHADER_MATH_INLINE freg asin_part(freg a, mreg beyond) {
    static constexpr float c[] = {0.166667566f, 0.074952364f, 0.045477096f, 0.0241476055f, 0.0422185585f};
    const freg z = ops::sel(beyond, ops::mul(ops::sub(num(1.0f), a), num(0.5f)), ops::mul(a, a));
    return odd_poly(ops::sel(beyond, ops::sqrt(z), a), z, c);
}
SHADER_MATH_INLINE freg asin(freg x) {
    const freg a = ops::abs(x);
    const mreg beyond = ops::cmp_gt(a, num(0.5f));
    const freg p = asin_part(a, beyond);
    return with_sign(ops::sel(beyond, ops::fnmadd(num(2.0f), p, num(half_pi)), p), x);
}
SHADER_MATH_INLINE freg acos(freg x) {
    const freg a = ops::abs(x);
    const mreg beyond = ops::cmp_gt(a, num(0.5f));
    const freg p = flip(asin_part(a, beyond), sign_bits(x));
    const freg base = iops::bits_to_f32(iops::band(iops::from_mask(ops::cmp_lt(x, ops::zero())), iops::bits_from_f32(num(3.14159274f))));
    return ops::sel(beyond, ops::add(base, ops::add(p, p)), ops::sub(num(half_pi), p));
}

}  // namespace half_math
}  // namespace detail
}  // namespace shader_math
