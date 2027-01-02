// SSE2 backend: freg/mreg/ops for x86/x64 (SSE2 is the x86-64 baseline).
// Included exclusively via <shader_math/simd.hpp>; do not include directly.
#pragma once

#if !defined(SHADER_MATH_SIMD_DISPATCH)
#  error "shader-math: include <shader_math/simd.hpp> instead of detail/simd_sse2.hpp"
#endif

#if defined(SHADER_MATH_HAS_FMA)
#  include "x86_vex.hpp"  // SSE2 + FMA3 (VEX)
#elif defined(SHADER_MATH_HAS_SSE41)
#  include <smmintrin.h>  // SSE2 + SSE4.1
#else
#  include <emmintrin.h>  // SSE2
#endif

#if !defined(SHADER_MATH_HAS_SSE41)
#  include <cmath>  // per-lane rounding: SSE2 has no roundps (that is SSE4.1)
#endif
#include <cstdint>
#include <type_traits>

namespace shader_math {
namespace detail {

using freg = __m128;
using mreg = __m128;  // comparison result masks live in float registers

// cvttps2dq for lanes that can be out of range, where it gives INT_MIN. gcc
// takes the result for INT_MAX where it knows the lane, as in int4(float4(1e10)),
// and uses the register for that constant elsewhere too.
SHADER_MATH_INLINE __m128i cvttps(__m128 v) {
#if defined(__GNUC__) && !defined(__clang__)
    __asm__("" : "+x"(v));
#endif
    return _mm_cvttps_epi32(v);
}

struct ops {
    static SHADER_MATH_INLINE freg zero() { return _mm_setzero_ps(); }
    static SHADER_MATH_INLINE freg splat(float s) { return _mm_set1_ps(s); }
    static SHADER_MATH_INLINE freg set(float x, float y, float z, float w) {
        return _mm_set_ps(w, z, y, x);
    }
    static SHADER_MATH_INLINE freg load4(const float* p) { return _mm_loadu_ps(p); }
    static SHADER_MATH_INLINE void store4(freg v, float* p) { _mm_storeu_ps(p, v); }
    static SHADER_MATH_INLINE float lane(freg v, int i) {
        float t[4];
        _mm_storeu_ps(t, v);
        return t[i];
    }
    template <int I>
    static SHADER_MATH_INLINE float lane_c(freg v) {
        return _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(I, I, I, I)));
    }
    template <int I>
    static SHADER_MATH_INLINE freg bcast(freg v) {
        return _mm_shuffle_ps(v, v, _MM_SHUFFLE(I, I, I, I));
    }

    static SHADER_MATH_INLINE freg cat_lo(freg a, freg b) { return _mm_movelh_ps(a, b); }
    static SHADER_MATH_INLINE freg cat_hi(freg a, freg b) { return _mm_movehl_ps(b, a); }
    static SHADER_MATH_INLINE freg even(freg a, freg b) {
        return _mm_shuffle_ps(a, b, _MM_SHUFFLE(2, 0, 2, 0));
    }
    static SHADER_MATH_INLINE freg odd(freg a, freg b) {
        return _mm_shuffle_ps(a, b, _MM_SHUFFLE(3, 1, 3, 1));
    }
    static SHADER_MATH_INLINE freg swap_pairs(freg a) {
        return _mm_shuffle_ps(a, a, _MM_SHUFFLE(2, 3, 0, 1));
    }
    static SHADER_MATH_INLINE freg swap_halves(freg a) {
        return _mm_shuffle_ps(a, a, _MM_SHUFFLE(1, 0, 3, 2));
    }
    static SHADER_MATH_INLINE freg yzx(freg a) { return _mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1)); }
    // (x + y) + (z + w)
    static SHADER_MATH_INLINE float sum4(freg v) {
        const freg pairs = _mm_add_ps(v, _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 3, 0, 1)));
        return _mm_cvtss_f32(_mm_add_ss(pairs, _mm_movehl_ps(pairs, pairs)));
    }

    static SHADER_MATH_INLINE freg add(freg a, freg b) { return _mm_add_ps(a, b); }
#if defined(_MSC_VER) && !defined(__clang__)
    // a + s for a scalar s (vec_operators.hpp). MSVC (19.44, 19.52) drops
    // _mm_add_ps(a, 0), so that -0 + 0 stays -0, and no pragma stops it.
    // a - (-s) is the same sum, and costs nothing more for a constant s.
    static SHADER_MATH_INLINE freg add_splat(freg a, float s) { return _mm_sub_ps(a, _mm_set1_ps(-s)); }
#endif
    static SHADER_MATH_INLINE freg sub(freg a, freg b) { return _mm_sub_ps(a, b); }
    static SHADER_MATH_INLINE freg mul(freg a, freg b) { return _mm_mul_ps(a, b); }
    static SHADER_MATH_INLINE freg div(freg a, freg b) { return _mm_div_ps(a, b); }
    // IEEE negate (sign-bit flip): -(+0) = -0
    static SHADER_MATH_INLINE freg neg(freg a) {
#if defined(__GNUC__) && !defined(__clang__)
        // Not the xor below: gcc turns x == (x ^ c) into c == 0, which holds for
        // c = -0.0 as a float, so that v == -v is true for every v (13, 14).
        return -a;
#else
        return _mm_xor_ps(a, _mm_set1_ps(-0.0f));
#endif
    }
#if !defined(__GNUC__) || defined(__clang__)  // (gcc: see neg)
    // m ? a : -a
    static SHADER_MATH_INLINE freg neg_unless(mreg m, freg a) {
        return _mm_xor_ps(a, _mm_andnot_ps(m, _mm_set1_ps(-0.0f)));
    }
#endif
    // a*b + c: single rounding with FMA3, two roundings on plain SSE2
    static SHADER_MATH_INLINE freg fmadd(freg a, freg b, freg c) {
#if defined(SHADER_MATH_HAS_FMA)
        return vex::fmadd(a, b, c);
#else
        return _mm_add_ps(_mm_mul_ps(a, b), c);
#endif
    }
    // c - a*b, rounded like fmadd
    static SHADER_MATH_INLINE freg fnmadd(freg a, freg b, freg c) {
#if defined(SHADER_MATH_HAS_FMA)
        return vex::fnmadd(a, b, c);
#else
        return _mm_sub_ps(c, _mm_mul_ps(a, b));
#endif
    }
    // c - a*b rounded once: without FMA3 in double, where the product is exact
    static SHADER_MATH_INLINE freg fnmadd_once(freg a, freg b, freg c) {
#if defined(SHADER_MATH_HAS_FMA)
        return vex::fnmadd(a, b, c);
#else
        const auto half = [](freg a2, freg b2, freg c2) {
            return _mm_cvtpd_ps(_mm_sub_pd(_mm_cvtps_pd(c2), _mm_mul_pd(_mm_cvtps_pd(a2), _mm_cvtps_pd(b2))));
        };
        return _mm_movelh_ps(half(a, b, c), half(_mm_movehl_ps(a, a), _mm_movehl_ps(b, b), _mm_movehl_ps(c, c)));
#endif
    }

    static SHADER_MATH_INLINE freg abs(freg a) {
        return _mm_andnot_ps(_mm_set1_ps(-0.0f), a);
    }
    // min / max ignore a NaN operand (IEEE minNum / maxNum), as D3D defines
    // them: minps / maxps already return b when a is NaN, and b is replaced
    // by a where b is NaN.
    static SHADER_MATH_INLINE freg min(freg a, freg b) {
        const freg b_nan = _mm_cmpunord_ps(b, b);
        return _mm_or_ps(_mm_and_ps(b_nan, a), _mm_andnot_ps(b_nan, _mm_min_ps(a, b)));
    }
    static SHADER_MATH_INLINE freg max(freg a, freg b) {
        const freg b_nan = _mm_cmpunord_ps(b, b);
        return _mm_or_ps(_mm_and_ps(b_nan, a), _mm_andnot_ps(b_nan, _mm_max_ps(a, b)));
    }
    static SHADER_MATH_INLINE freg sqrt(freg a) { return _mm_sqrt_ps(a); }

#if defined(SHADER_MATH_HAS_SSE41)
    // Rounding with SSE4.1 roundps. _MM_FROUND_NO_EXC: no inexact
    // exception, matching std::floor / ceil / trunc.
    static SHADER_MATH_INLINE freg rnd_floor(freg v) {
        return _mm_round_ps(v, _MM_FROUND_TO_NEG_INF | _MM_FROUND_NO_EXC);
    }
    static SHADER_MATH_INLINE freg rnd_ceil(freg v) {
        return _mm_round_ps(v, _MM_FROUND_TO_POS_INF | _MM_FROUND_NO_EXC);
    }
    static SHADER_MATH_INLINE freg rnd_trunc(freg v) {
        return _mm_round_ps(v, _MM_FROUND_TO_ZERO | _MM_FROUND_NO_EXC);
    }
    // Ties to even regardless of MXCSR (the libm path uses nearbyint under
    // the default FE_TONEAREST, which gives the same results).
    static SHADER_MATH_INLINE freg rnd_even(freg v) {
        return _mm_round_ps(v, _MM_FROUND_TO_NEAREST_INT | _MM_FROUND_NO_EXC);
    }
#else
    // Rounding: the SSE2 baseline has no packed rounding instruction (roundps
    // is SSE4.1). Lanes below 2^23 go through an int, which keeps no sign for
    // zero, so v's sign is put back; larger ones, infinities and NaN have no
    // fraction and stay as they are.
    static SHADER_MATH_INLINE freg rnd_from(freg v, freg rounded) {
        const freg sign = _mm_set1_ps(-0.0f);
        const mreg fraction = _mm_cmplt_ps(_mm_andnot_ps(sign, v), _mm_set1_ps(8388608.0f));
        return sel(fraction, _mm_or_ps(rounded, _mm_and_ps(sign, v)), v);
    }
    static SHADER_MATH_INLINE freg rnd_floor(freg v) {
        const freg t = _mm_cvtepi32_ps(cvttps(v));
        return rnd_from(v, _mm_sub_ps(t, _mm_and_ps(_mm_cmpgt_ps(t, v), _mm_set1_ps(1.0f))));
    }
    static SHADER_MATH_INLINE freg rnd_ceil(freg v) {
        const freg t = _mm_cvtepi32_ps(cvttps(v));
        return rnd_from(v, _mm_add_ps(t, _mm_and_ps(_mm_cmplt_ps(t, v), _mm_set1_ps(1.0f))));
    }
    static SHADER_MATH_INLINE freg rnd_trunc(freg v) {
        return rnd_from(v, _mm_cvtepi32_ps(cvttps(v)));
    }
    // in MXCSR's rounding mode, by default to nearest with ties to even
    static SHADER_MATH_INLINE freg rnd_even(freg v) {
        return rnd_from(v, _mm_cvtepi32_ps(_mm_cvtps_epi32(v)));
    }
#endif

    // m ? a : b, per lane
    static SHADER_MATH_INLINE freg sel(mreg m, freg a, freg b) {
        return _mm_or_ps(_mm_and_ps(m, a), _mm_andnot_ps(m, b));
    }

    static SHADER_MATH_INLINE mreg cmp_eq(freg a, freg b) { return _mm_cmpeq_ps(a, b); }
    static SHADER_MATH_INLINE mreg cmp_ne(freg a, freg b) { return _mm_cmpneq_ps(a, b); }
    static SHADER_MATH_INLINE mreg cmp_lt(freg a, freg b) { return _mm_cmplt_ps(a, b); }
    static SHADER_MATH_INLINE mreg cmp_le(freg a, freg b) { return _mm_cmple_ps(a, b); }
    static SHADER_MATH_INLINE mreg cmp_gt(freg a, freg b) { return _mm_cmpgt_ps(a, b); }
    static SHADER_MATH_INLINE mreg cmp_ge(freg a, freg b) { return _mm_cmpge_ps(a, b); }

    static SHADER_MATH_INLINE mreg m_and(mreg a, mreg b) { return _mm_and_ps(a, b); }
    static SHADER_MATH_INLINE mreg m_or(mreg a, mreg b) { return _mm_or_ps(a, b); }
    static SHADER_MATH_INLINE mreg m_xor(mreg a, mreg b) { return _mm_xor_ps(a, b); }
    static SHADER_MATH_INLINE mreg m_not(mreg a) {
        return _mm_xor_ps(a, _mm_cmpeq_ps(_mm_setzero_ps(), _mm_setzero_ps()));
    }

    static SHADER_MATH_INLINE bool lane_b(mreg m, int i) {
        return ((_mm_movemask_ps(m) >> i) & 1) != 0;
    }
    static SHADER_MATH_INLINE bool all_n(mreg m, int n) {
        const int bits = (1 << n) - 1;
        return (_mm_movemask_ps(m) & bits) == bits;
    }
    static SHADER_MATH_INLINE bool any_n(mreg m, int n) {
        const int bits = (1 << n) - 1;
        return (_mm_movemask_ps(m) & bits) != 0;
    }
};

// 32-bit integer lanes, signed (iops) or unsigned (uops), in one register type
using ireg = __m128i;

template <bool Signed>
struct int_ops {
    using T = std::conditional_t<Signed, std::int32_t, std::uint32_t>;

    static SHADER_MATH_INLINE ireg zero() { return _mm_setzero_si128(); }
    static SHADER_MATH_INLINE ireg splat(T s) { return _mm_set1_epi32(static_cast<int>(s)); }
    static SHADER_MATH_INLINE ireg set(T x, T y, T z, T w) {
        return _mm_setr_epi32(static_cast<int>(x), static_cast<int>(y), static_cast<int>(z),
                              static_cast<int>(w));
    }
    static SHADER_MATH_INLINE ireg load4(const T* p) {
        return _mm_loadu_si128(reinterpret_cast<const __m128i*>(p));
    }
    static SHADER_MATH_INLINE void store4(ireg v, T* p) {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(p), v);
    }
    static SHADER_MATH_INLINE T lane(ireg v, int i) {
        T t[4];
        store4(v, t);
        return t[i];
    }
    template <int I>
    static SHADER_MATH_INLINE T lane_c(ireg v) {
        return static_cast<T>(_mm_cvtsi128_si32(_mm_shuffle_epi32(v, _MM_SHUFFLE(I, I, I, I))));
    }
    template <int I>
    static SHADER_MATH_INLINE ireg bcast(ireg v) {
        return _mm_shuffle_epi32(v, _MM_SHUFFLE(I, I, I, I));
    }

    static SHADER_MATH_INLINE ireg even(ireg a, ireg b) {
        return _mm_castps_si128(ops::even(_mm_castsi128_ps(a), _mm_castsi128_ps(b)));
    }
    static SHADER_MATH_INLINE ireg odd(ireg a, ireg b) {
        return _mm_castps_si128(ops::odd(_mm_castsi128_ps(a), _mm_castsi128_ps(b)));
    }
    static SHADER_MATH_INLINE ireg add(ireg a, ireg b) { return _mm_add_epi32(a, b); }
    static SHADER_MATH_INLINE ireg sub(ireg a, ireg b) { return _mm_sub_epi32(a, b); }
    static SHADER_MATH_INLINE ireg neg(ireg a) { return _mm_sub_epi32(_mm_setzero_si128(), a); }
    static SHADER_MATH_INLINE ireg mul(ireg a, ireg b) {
#if defined(SHADER_MATH_HAS_SSE41)
        return _mm_mullo_epi32(a, b);
#else
        // SSE2 multiplies lanes 0 / 2 into 64-bit products; the low halves
        // of the even and odd products interleave back into place
        const __m128i even = _mm_mul_epu32(a, b);
        const __m128i odd = _mm_mul_epu32(_mm_srli_epi64(a, 32), _mm_srli_epi64(b, 32));
        return _mm_unpacklo_epi32(_mm_shuffle_epi32(even, _MM_SHUFFLE(0, 0, 2, 0)),
                                  _mm_shuffle_epi32(odd, _MM_SHUFFLE(0, 0, 2, 0)));
#endif
    }
    // SSE has no integer division, and doubles hold every quotient of 32-bit
    // integers. A divisor the compiler knows is divided by one lane at a time,
    // which it turns into a multiplication.
    static SHADER_MATH_INLINE ireg div(ireg a, ireg b) {
        if (known(b)) return lanes_div(a, b);
        const ireg by_zero = _mm_cmpeq_epi32(b, _mm_setzero_si128());
        return _mm_or_si128(quotient(a, b, by_zero), by_zero);
    }
    static SHADER_MATH_INLINE ireg rem(ireg a, ireg b) {
        if (known(b)) return lanes_rem(a, b);
        const ireg by_zero = _mm_cmpeq_epi32(b, _mm_setzero_si128());
        return _mm_or_si128(sub(a, mul(quotient(a, b, by_zero), b)), by_zero);
    }
    // a / s and a % s. For |s| > 1 every quotient is an int, so that it takes one
    // multiplication in double; scaled up as in quotient below.
    template <bool Rem>
    static SHADER_MATH_INLINE ireg divide_by(ireg a, T s) {
#if defined(__clang__)
        // (clang finds an integer multiplication for a constant)
        if (__builtin_constant_p(s)) return Rem ? rem(a, splat(s)) : div(a, splat(s));
#endif
        if (s == T(0)) return splat(static_cast<T>(-1));
        if (s == T(1)) return Rem ? zero() : a;
        if constexpr (Signed)
            if (s == T(-1)) return Rem ? zero() : neg(a);
        const double inverse = (1.0 + 0x1p-45) / static_cast<double>(s);
        // unsigned ones through a shift by 2^31
        const ireg x = Signed ? a : _mm_xor_si128(a, _mm_set1_epi32(INT32_MIN));
#if defined(SHADER_MATH_HAS_D256)
        const vex::d256 wide = vex::d_from_i32(x), by = vex::d_splat(inverse);
        const ireg q = vex::d_truncate(vex::d_mul(Signed ? wide : vex::d_add(wide, vex::d_splat(2147483648.0)), by));
#else
        const auto two = [&](ireg v) {
            const __m128d wide = _mm_cvtepi32_pd(v);
            return _mm_cvttpd_epi32(
                _mm_mul_pd(Signed ? wide : _mm_add_pd(wide, _mm_set1_pd(2147483648.0)), _mm_set1_pd(inverse)));
        };
        const ireg q = _mm_unpacklo_epi64(two(x), two(_mm_unpackhi_epi64(x, x)));
#endif
        return Rem ? sub(a, mul(q, splat(s))) : q;
    }
    static SHADER_MATH_INLINE bool known(ireg b) {
#if defined(__GNUC__) || defined(__clang__)
        const T x = lane_c<0>(b), y = lane_c<1>(b), z = lane_c<2>(b), w = lane_c<3>(b);
        return __builtin_constant_p(x) && __builtin_constant_p(y) && __builtin_constant_p(z) &&
               __builtin_constant_p(w);
#else
        (void)b;
        return false;
#endif
    }
    // a / b toward zero, and a where b is zero. The next quotient is at least
    // 2^-32 away in proportion, so scaling a up by 2^-45 changes no result; it
    // keeps exact quotients exact where the compiler multiplies by the
    // reciprocal instead (-ffast-math).
    static SHADER_MATH_INLINE ireg quotient(ireg a, ireg b, ireg by_zero) {
        const ireg d = _mm_sub_epi32(b, by_zero);
        const __m128d scale = _mm_set1_pd(1.0 + 0x1p-45);
        const __m128d two31 = _mm_set1_pd(2147483648.0);
        // the two low lanes as doubles; unsigned ones through a shift by 2^31
        const auto wide = [&](__m128i v) {
            if constexpr (Signed) {
                return _mm_cvtepi32_pd(v);
            } else {
                return _mm_add_pd(_mm_cvtepi32_pd(_mm_xor_si128(v, _mm_set1_epi32(INT32_MIN))), two31);
            }
        };
        const auto q = [&](__m128i x, __m128i y) {
            const __m128d t = _mm_div_pd(_mm_mul_pd(wide(x), scale), wide(y));
            // Quotients from 2^31 on (unsigned ones, and INT_MIN / -1, which wraps
            // to INT_MIN) convert after a shift by 2^31, taken back in the sign
            // bit: nothing out of int's range is converted, which a compiler
            // that folds constants would be free to turn into anything.
            const __m128d big = _mm_cmpge_pd(t, two31);
            const __m128i r = _mm_cvttpd_epi32(_mm_sub_pd(t, _mm_and_pd(big, two31)));
            const __m128i flip = _mm_shuffle_epi32(_mm_castpd_si128(big), _MM_SHUFFLE(3, 3, 2, 0));
            return _mm_xor_si128(r, _mm_and_si128(flip, _mm_set_epi32(0, 0, INT32_MIN, INT32_MIN)));
        };
        return _mm_unpacklo_epi64(q(a, d), q(_mm_unpackhi_epi64(a, a), _mm_unpackhi_epi64(d, d)));
    }
    static SHADER_MATH_INLINE ireg lanes_div(ireg a, ireg b) {
        T x[4], y[4];
        store4(a, x);
        store4(b, y);
        if constexpr (Signed)
            return set(int_lane::sdiv(x[0], y[0]), int_lane::sdiv(x[1], y[1]),
                       int_lane::sdiv(x[2], y[2]), int_lane::sdiv(x[3], y[3]));
        else
            return set(int_lane::udiv(x[0], y[0]), int_lane::udiv(x[1], y[1]),
                       int_lane::udiv(x[2], y[2]), int_lane::udiv(x[3], y[3]));
    }
    static SHADER_MATH_INLINE ireg lanes_rem(ireg a, ireg b) {
        T x[4], y[4];
        store4(a, x);
        store4(b, y);
        if constexpr (Signed)
            return set(int_lane::srem(x[0], y[0]), int_lane::srem(x[1], y[1]),
                       int_lane::srem(x[2], y[2]), int_lane::srem(x[3], y[3]));
        else
            return set(int_lane::urem(x[0], y[0]), int_lane::urem(x[1], y[1]),
                       int_lane::urem(x[2], y[2]), int_lane::urem(x[3], y[3]));
    }

    static SHADER_MATH_INLINE ireg band(ireg a, ireg b) { return _mm_and_si128(a, b); }
    static SHADER_MATH_INLINE ireg bor(ireg a, ireg b) { return _mm_or_si128(a, b); }
    static SHADER_MATH_INLINE ireg bxor(ireg a, ireg b) { return _mm_xor_si128(a, b); }
    static SHADER_MATH_INLINE ireg bnot(ireg a) {
        return _mm_xor_si128(a, _mm_cmpeq_epi32(a, a));
    }
    // per-lane shift counts (SSE2 shifts every lane by one count): one lane
    // at a time
    static SHADER_MATH_INLINE ireg shl(ireg a, ireg n) {
#if defined(SHADER_MATH_HAS_LANE_SHIFTS)
        // the count modulo 32, as int_lane has it (the instruction gives 0 from 32 on)
        return vex::sllv(a, _mm_and_si128(n, _mm_set1_epi32(31)));
#else
#if !defined(__clang__)  // (which finds a form of its own for the lanes)
        if (!known(n)) return shift_each(n, [a](__m128i c) { return _mm_sll_epi32(a, c); });
#endif
        std::uint32_t x[4], c[4];
        _mm_storeu_si128(reinterpret_cast<__m128i*>(x), a);
        _mm_storeu_si128(reinterpret_cast<__m128i*>(c), n);
        return _mm_setr_epi32(static_cast<int>(int_lane::shl(x[0], c[0])),
                              static_cast<int>(int_lane::shl(x[1], c[1])),
                              static_cast<int>(int_lane::shl(x[2], c[2])),
                              static_cast<int>(int_lane::shl(x[3], c[3])));
#endif
    }
    static SHADER_MATH_INLINE ireg shr(ireg a, ireg n) {
#if defined(SHADER_MATH_HAS_LANE_SHIFTS)
        const __m128i c = _mm_and_si128(n, _mm_set1_epi32(31));
        if constexpr (Signed)
            return vex::srav(a, c);
        else
            return vex::srlv(a, c);
#else
#if !defined(__clang__)
        if (!known(n))
            return shift_each(n, [a](__m128i c) {
                if constexpr (Signed)
                    return _mm_sra_epi32(a, c);
                else
                    return _mm_srl_epi32(a, c);
            });
#endif
        T x[4];
        std::uint32_t c[4];
        store4(a, x);
        _mm_storeu_si128(reinterpret_cast<__m128i*>(c), n);
        if constexpr (Signed)
            return set(int_lane::shr_s(x[0], c[0]), int_lane::shr_s(x[1], c[1]),
                       int_lane::shr_s(x[2], c[2]), int_lane::shr_s(x[3], c[3]));
        else
            return set(int_lane::shr_u(x[0], c[0]), int_lane::shr_u(x[1], c[1]),
                       int_lane::shr_u(x[2], c[2]), int_lane::shr_u(x[3], c[3]));
#endif
    }

    // one count from 0 to 32 for all lanes, without sign
    static SHADER_MATH_INLINE ireg shl_all(ireg a, int n) { return _mm_sll_epi32(a, _mm_cvtsi32_si128(n)); }
    static SHADER_MATH_INLINE ireg shr_all(ireg a, int n) { return _mm_srl_epi32(a, _mm_cvtsi32_si128(n)); }

    // int_lane's bit functions on four lanes
    static SHADER_MATH_INLINE ireg popcount(ireg x) {
        const __m128i n4 = _mm_set1_epi8(0x0F);
#if defined(SHADER_MATH_HAS_SSE41)
        const __m128i count = _mm_setr_epi8(0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4);
        x = _mm_add_epi8(_mm_shuffle_epi8(count, _mm_and_si128(x, n4)),
                         _mm_shuffle_epi8(count, _mm_and_si128(_mm_srli_epi16(x, 4), n4)));
#else
        x = _mm_sub_epi8(x, _mm_and_si128(_mm_srli_epi16(x, 1), _mm_set1_epi8(0x55)));
        const __m128i n2 = _mm_set1_epi8(0x33);
        x = _mm_add_epi8(_mm_and_si128(x, n2), _mm_and_si128(_mm_srli_epi16(x, 2), n2));
        x = _mm_and_si128(_mm_add_epi8(x, _mm_srli_epi16(x, 4)), n4);
#endif
        // the sum of the four bytes
        x = _mm_add_epi16(_mm_srli_epi16(x, 8), _mm_and_si128(x, _mm_set1_epi16(0x00FF)));
        return _mm_madd_epi16(x, _mm_set1_epi16(1));
    }
    static SHADER_MATH_INLINE ireg reverse(ireg x) {
        const __m128i n4 = _mm_set1_epi8(0x0F);
#if defined(SHADER_MATH_HAS_SSE41)
        const __m128i low = _mm_setr_epi8(0, 8, 4, 12, 2, 10, 6, 14, 1, 9, 5, 13, 3, 11, 7, 15);
        x = _mm_or_si128(_mm_slli_epi16(_mm_shuffle_epi8(low, _mm_and_si128(x, n4)), 4),
                         _mm_shuffle_epi8(low, _mm_and_si128(_mm_srli_epi16(x, 4), n4)));
        return _mm_shuffle_epi8(x, _mm_setr_epi8(3, 2, 1, 0, 7, 6, 5, 4, 11, 10, 9, 8, 15, 14, 13, 12));
#else
        const __m128i n1 = _mm_set1_epi8(0x55), n2 = _mm_set1_epi8(0x33);
        x = _mm_or_si128(_mm_and_si128(_mm_srli_epi16(x, 1), n1), _mm_slli_epi16(_mm_and_si128(x, n1), 1));
        x = _mm_or_si128(_mm_and_si128(_mm_srli_epi16(x, 2), n2), _mm_slli_epi16(_mm_and_si128(x, n2), 2));
        x = _mm_or_si128(_mm_and_si128(_mm_srli_epi16(x, 4), n4), _mm_slli_epi16(_mm_and_si128(x, n4), 4));
        x = _mm_or_si128(_mm_srli_epi16(x, 8), _mm_slli_epi16(x, 8));
        return _mm_or_si128(_mm_srli_epi32(x, 16), _mm_slli_epi32(x, 16));
#endif
    }
    // the highest bit, in signed lanes the highest that differs from the sign;
    // -1 where there is none
    static SHADER_MATH_INLINE ireg high_bit(ireg x) {
        if constexpr (Signed) x = _mm_xor_si128(x, _mm_srai_epi32(x, 31));
        // without the bit below it, so that the conversion does not round up
        return exponent(_mm_andnot_si128(_mm_srli_epi32(x, 1), x));
    }
    static SHADER_MATH_INLINE ireg low_bit(ireg x) {
        return exponent(_mm_and_si128(x, _mm_sub_epi32(_mm_setzero_si128(), x)));
    }
    // the 64-bit products, as their high and low halves
    static SHADER_MATH_INLINE void mul_wide(ireg a, ireg b, ireg& hi, ireg& lo) {
        const __m128i even = _mm_mul_epu32(a, b);
        const __m128i odd = _mm_mul_epu32(_mm_srli_epi64(a, 32), _mm_srli_epi64(b, 32));
        lo = _mm_unpacklo_epi32(_mm_shuffle_epi32(even, _MM_SHUFFLE(0, 0, 2, 0)),
                                _mm_shuffle_epi32(odd, _MM_SHUFFLE(0, 0, 2, 0)));
        hi = _mm_unpacklo_epi32(_mm_shuffle_epi32(even, _MM_SHUFFLE(0, 0, 3, 1)),
                                _mm_shuffle_epi32(odd, _MM_SHUFFLE(0, 0, 3, 1)));
        if constexpr (Signed)
            hi = _mm_sub_epi32(hi, _mm_add_epi32(_mm_and_si128(_mm_srai_epi32(a, 31), b),
                                                 _mm_and_si128(_mm_srai_epi32(b, 31), a)));
    }

    // m ? a : b, per lane
    static SHADER_MATH_INLINE ireg sel(mreg m, ireg a, ireg b) {
        const __m128i mi = _mm_castps_si128(m);
        return _mm_or_si128(_mm_and_si128(mi, a), _mm_andnot_si128(mi, b));
    }

    static SHADER_MATH_INLINE mreg cmp_eq(ireg a, ireg b) {
        return _mm_castsi128_ps(_mm_cmpeq_epi32(a, b));
    }
    static SHADER_MATH_INLINE mreg cmp_ne(ireg a, ireg b) {
        const __m128i eq = _mm_cmpeq_epi32(a, b);
        return _mm_castsi128_ps(_mm_xor_si128(eq, _mm_cmpeq_epi32(eq, eq)));
    }
    static SHADER_MATH_INLINE mreg cmp_gt(ireg a, ireg b) { return _mm_castsi128_ps(gt(a, b)); }
    static SHADER_MATH_INLINE mreg cmp_lt(ireg a, ireg b) { return _mm_castsi128_ps(gt(b, a)); }
    static SHADER_MATH_INLINE mreg cmp_ge(ireg a, ireg b) {
        const __m128i lt = gt(b, a);
        return _mm_castsi128_ps(_mm_xor_si128(lt, _mm_cmpeq_epi32(lt, lt)));
    }
    static SHADER_MATH_INLINE mreg cmp_le(ireg a, ireg b) {
        const __m128i g = gt(a, b);
        return _mm_castsi128_ps(_mm_xor_si128(g, _mm_cmpeq_epi32(g, g)));
    }

    static SHADER_MATH_INLINE ireg min(ireg a, ireg b) {
#if defined(SHADER_MATH_HAS_SSE41)
        if constexpr (Signed)
            return _mm_min_epi32(a, b);
        else
            return _mm_min_epu32(a, b);
#else
        const __m128i g = gt(a, b);
        return _mm_or_si128(_mm_and_si128(g, b), _mm_andnot_si128(g, a));
#endif
    }
    static SHADER_MATH_INLINE ireg max(ireg a, ireg b) {
#if defined(SHADER_MATH_HAS_SSE41)
        if constexpr (Signed)
            return _mm_max_epi32(a, b);
        else
            return _mm_max_epu32(a, b);
#else
        const __m128i g = gt(a, b);
        return _mm_or_si128(_mm_and_si128(g, a), _mm_andnot_si128(g, b));
#endif
    }
    // abs(INT_MIN) wraps to INT_MIN; unsigned lanes are returned unchanged
    static SHADER_MATH_INLINE ireg abs(ireg a) {
        if constexpr (Signed) {
#if defined(SHADER_MATH_HAS_SSE41)
#if defined(_MSC_VER) && !defined(__clang__)
            // MSVC (seen in 19.52) drops both of _mm_abs_epi32(_mm_abs_epi32(a))
            return _mm_max_epi32(a, _mm_sub_epi32(_mm_setzero_si128(), a));
#else
            return _mm_abs_epi32(a);
#endif
#else
            const __m128i s = _mm_srai_epi32(a, 31);
            return _mm_sub_epi32(_mm_xor_si128(a, s), s);
#endif
        } else {
            return a;
        }
    }

    // value conversions (rounding to nearest; the reverse truncates, see
    // int_lane::f2i / f2u for NaN and out-of-range inputs)
    static SHADER_MATH_INLINE freg to_f32(ireg a) {
        if constexpr (Signed) {
            return _mm_cvtepi32_ps(a);
        } else {
            // both 16-bit halves convert exactly; the one add rounds once
            const __m128 hi = _mm_cvtepi32_ps(_mm_srli_epi32(a, 16));
            const __m128 lo = _mm_cvtepi32_ps(_mm_and_si128(a, _mm_set1_epi32(0xFFFF)));
            return _mm_add_ps(_mm_mul_ps(hi, _mm_set1_ps(65536.0f)), lo);
        }
    }
    static SHADER_MATH_INLINE ireg from_f32(freg f) {
        if constexpr (Signed) {
            // cvttps2dq gives INT_MIN for NaN and out-of-range lanes, which is
            // already right for large negative ones
            const __m128i t = cvttps(f);
            const __m128i big = _mm_castps_si128(_mm_cmpge_ps(f, _mm_set1_ps(2147483648.0f)));
            const __m128i nan = _mm_castps_si128(_mm_cmpunord_ps(f, f));
            // t is INT_MIN in the big lanes: all bits flipped, it is INT_MAX
            return _mm_andnot_si128(nan, _mm_xor_si128(t, big));
        } else {
            // maxps returns its second operand for a NaN: NaN and negative
            // lanes become 0. Lanes at or above 2^31 convert after
            // subtracting 2^31, which the xor adds back.
            const __m128 c = _mm_max_ps(f, _mm_setzero_ps());
            const __m128 two31 = _mm_set1_ps(2147483648.0f);
            const __m128 high = _mm_cmpge_ps(c, two31);
            const __m128i t = cvttps(_mm_sub_ps(c, _mm_and_ps(high, two31)));
            const __m128i r = _mm_xor_si128(
                t, _mm_and_si128(_mm_castps_si128(high), _mm_set1_epi32(INT32_MIN)));
            const __m128i sat = _mm_castps_si128(_mm_cmpge_ps(c, _mm_set1_ps(4294967296.0f)));
            return _mm_or_si128(r, sat);
        }
    }
    // bit reinterpretation (asfloat / asint, floatBitsToInt ...)
    static SHADER_MATH_INLINE freg bits_to_f32(ireg a) { return _mm_castsi128_ps(a); }
    static SHADER_MATH_INLINE ireg bits_from_f32(freg f) { return _mm_castps_si128(f); }
    // a comparison mask as lanes of all bits set / zero
    static SHADER_MATH_INLINE ireg from_mask(mreg m) { return _mm_castps_si128(m); }

private:
    // log2 of lanes with one bit set (two next to each other at most), from the
    // exponent of a float; bit 31 converts as a negative number. -1 for 0.
    static SHADER_MATH_INLINE ireg exponent(ireg x) {
        const __m128i e = _mm_srli_epi32(_mm_castps_si128(_mm_cvtepi32_ps(x)), 23);
        // (on 16-bit lanes: SSE2 has no 32-bit minimum)
        return _mm_max_epi16(_mm_sub_epi32(_mm_min_epi16(e, _mm_set1_epi32(127 + 31)), _mm_set1_epi32(127)),
                             _mm_set1_epi32(-1));
    }
    // f(count), which shifts all lanes by one count, for the count of each lane
    template <class F>
    static SHADER_MATH_INLINE ireg shift_each(ireg n, F f) {
        const __m128i c = _mm_and_si128(n, _mm_set1_epi32(31));
        const __m128i s0 = f(_mm_and_si128(c, _mm_setr_epi32(-1, 0, 0, 0))), s1 = f(_mm_srli_epi64(c, 32));
        const __m128i s2 = f(_mm_unpackhi_epi32(c, _mm_setzero_si128())), s3 = f(_mm_srli_si128(c, 12));
        return _mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(_mm_unpacklo_epi64(s0, s1)),
                                               _mm_castsi128_ps(_mm_unpackhi_epi64(s2, s3)), _MM_SHUFFLE(3, 0, 3, 0)));
    }
    // a > b; unsigned lanes compare as signed after flipping the sign bit
    static SHADER_MATH_INLINE __m128i gt(ireg a, ireg b) {
        if constexpr (Signed) {
            return _mm_cmpgt_epi32(a, b);
        } else {
            const __m128i bias = _mm_set1_epi32(INT32_MIN);
            return _mm_cmpgt_epi32(_mm_xor_si128(a, bias), _mm_xor_si128(b, bias));
        }
    }
};
using iops = int_ops<true>;
using uops = int_ops<false>;

}  // namespace detail
}  // namespace shader_math
