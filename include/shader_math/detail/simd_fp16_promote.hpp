// Fallback half backend: hreg/hops for every host without the ARM FEAT_FP16
// vector ALU (x86 SSE2, scalar, pre-8.2 ARM). Each operation widens the four
// half lanes to f32, runs the float ops, and narrows back. This exists for
// expression compatibility, not speed; rounding matches neither a GPU half
// ALU nor ARM native fp16 (one extra f32 rounding per operation).
// Included exclusively via <shader_math/simd.hpp>; do not include directly.
#pragma once

#if !defined(SHADER_MATH_SIMD_DISPATCH)
#  error "shader-math: include <shader_math/simd.hpp> instead of detail/simd_fp16_promote.hpp"
#endif

#if defined(SHADER_MATH_HAS_F16C)
#  include "x86_vex.hpp"
#endif

namespace shader_math {
namespace detail {

#if defined(SHADER_MATH_ISA_SSE2) && defined(__x86_64__) && defined(__GNUC__) && !defined(__clang__)
// gcc moves an array of four 16-bit values lane by lane through the integer
// registers; a vector, here of the bits, stays in one register.
// The attribute on the struct as well: components are also written as half_t
// through the vector's union, and g++ 13 lost those writes without it.
struct __attribute__((__may_alias__)) alignas(8) hreg {
    typedef unsigned short lanes __attribute__((__vector_size__(8), __aligned__(8), __may_alias__));
    lanes h;
};
SHADER_MATH_INLINE half_t lane_of(const hreg& r, int i) {
    const unsigned short b = r.h[i];
    half_t x;
    __builtin_memcpy(&x, &b, sizeof x);
    return x;
}
#else
struct alignas(8) hreg {
    half_t h[4];
};
SHADER_MATH_INLINE half_t lane_of(const hreg& r, int i) { return r.h[i]; }
#endif

struct hops {
#if defined(SHADER_MATH_ISA_SSE2)
#  if defined(_MSC_VER) && defined(_M_X64) && !defined(__clang__)
    // through a general register: MSVC takes these through memory
    static SHADER_MATH_INLINE __m128i load(const hreg& a) { return _mm_cvtsi64_si128(__builtin_bit_cast(long long, a)); }
    static SHADER_MATH_INLINE hreg from_bits(__m128i v) { return __builtin_bit_cast(hreg, _mm_cvtsi128_si64(v)); }
#  else
    static SHADER_MATH_INLINE __m128i load(const hreg& a) { return _mm_loadl_epi64(reinterpret_cast<const __m128i*>(&a)); }
    static SHADER_MATH_INLINE hreg from_bits(__m128i v) {
        hreg r;
        _mm_storel_epi64(reinterpret_cast<__m128i*>(&r), v);
        return r;
    }
#  endif
#endif
#if defined(SHADER_MATH_HAS_F16C)
    // One instruction each way. vcvtps2ph with an explicit round-to-nearest-
    // even immediate gives the same bits as static_cast<half_t>(float).
    static SHADER_MATH_INLINE freg widen(hreg v) {
        freg f = vex::half_to_float(load(v));
#if defined(__clang__)
        // clang would compare the halves themselves, one by one with branches
        __asm__("" : "+x"(f));
#endif
        return f;
    }
    static SHADER_MATH_INLINE hreg narrow(freg f) {
        return from_bits(vex::float_to_half<_MM_FROUND_TO_NEAREST_INT>(f));
    }
#elif defined(SHADER_MATH_ISA_NEON) && defined(_MSC_VER) && !defined(__clang__)
    // MSVC's NEON vectors are untyped (__n64 / __n128), so the same FCVTL /
    // FCVTN conversions as below need no reinterpret
    static SHADER_MATH_INLINE freg widen(hreg v) {
        return vcvt_f32_f16(vld1_u16(reinterpret_cast<const uint16_t*>(v.h)));
    }
    static SHADER_MATH_INLINE hreg narrow(freg f) {
        hreg r;
        vst1_u16(reinterpret_cast<uint16_t*>(r.h), vcvt_f16_f32(f));
        return r;
    }
#elif defined(SHADER_MATH_ISA_NEON)
    // AArch64 without FEAT_FP16 arithmetic still has the half <-> single
    // conversions (FCVTL / FCVTN) in base Advanced SIMD: one instruction each
    // way, rounding per FPCR (round to nearest even by default), the same
    // bits as static_cast<half_t>(float).
    static SHADER_MATH_INLINE freg widen(hreg v) {
        return vcvt_f32_f16(vreinterpret_f16_u16(vld1_u16(reinterpret_cast<const uint16_t*>(v.h))));
    }
    static SHADER_MATH_INLINE hreg narrow(freg f) {
        hreg r;
        vst1_u16(reinterpret_cast<uint16_t*>(r.h), vreinterpret_u16_f16(vcvt_f16_f32(f)));
        return r;
    }
#elif defined(SHADER_MATH_ISA_SSE2)
    // SSE2 without F16C: compilers convert _Float16 one lane at a time through
    // runtime helpers, so convert all four lanes with integer bit operations.
    // Results match static_cast bit for bit except NaN payloads (a NaN stays
    // a NaN; narrow returns the canonical quiet NaN).
    static SHADER_MATH_INLINE freg widen(hreg v) {
        __m128i h = _mm_unpacklo_epi16(load(v), _mm_setzero_si128());
#if defined(__clang__)
        // clang would take the signs from an interleave with an undefined register,
        // and a loop then waited for what its previous pass had left there
        __asm__("" : "+x"(h));
#endif
        return sse2_half_to_float<false>(h);
    }
    static SHADER_MATH_INLINE hreg narrow(freg f) {
        const __m128i o = sse2_float_to_half<false, true>(f);
        return from_bits(_mm_packs_epi32(o, o));
    }
#else
    static SHADER_MATH_INLINE freg widen(hreg v) {
        return ops::set(static_cast<float>(v.h[0]), static_cast<float>(v.h[1]),
                        static_cast<float>(v.h[2]), static_cast<float>(v.h[3]));
    }
    static SHADER_MATH_INLINE hreg narrow(freg f) {
        float t[4];
        ops::store4(f, t);
        return {{static_cast<half_t>(t[0]), static_cast<half_t>(t[1]),
                 static_cast<half_t>(t[2]), static_cast<half_t>(t[3])}};
    }
#endif

    static SHADER_MATH_INLINE hreg zero() {
#if defined(SHADER_MATH_ISA_SSE2) && defined(__GNUC__)
        return from_bits(_mm_setzero_si128());
#else
        // (MSVC drops this one where the lanes are written later)
        const half_t z = static_cast<half_t>(0.0f);
        return {{z, z, z, z}};
#endif
    }
    static SHADER_MATH_INLINE hreg splat(half_t s) {
#if defined(SHADER_MATH_ISA_SSE2) && defined(_MSC_VER) && !defined(__clang__)
        return from_bits(_mm_shufflelo_epi16(_mm_cvtsi32_si128(s.bits_), 0));
#elif defined(SHADER_MATH_ISA_SSE2) && defined(SHADER_MATH_HALF_IS_FLOAT16) && !defined(SHADER_MATH_HAS_F16C)
        // through an integer: compilers load a _Float16 into one lane of an old
        // register, and a loop waits for that
        unsigned bits = __builtin_bit_cast(unsigned short, s);
        if (!__builtin_constant_p(bits)) __asm__("" : "+r"(bits));
        return from_bits(_mm_shufflelo_epi16(_mm_cvtsi32_si128(static_cast<int>(bits)), 0));
#else
        return set(s, s, s, s);
#endif
    }
    static SHADER_MATH_INLINE hreg set(half_t x, half_t y, half_t z, half_t w) {
#if defined(SHADER_MATH_ISA_NEON) && defined(_MSC_VER) && !defined(__clang__)
        return pack_lanes16<hreg>(x.bits_, y.bits_, z.bits_, w.bits_);
#elif defined(SHADER_MATH_ISA_SSE2) && defined(_MSC_VER) && defined(_M_X64) && !defined(__clang__)
        // (a load of the lanes just stored would wait for the stores)
        const auto pair = [](half_t a, half_t b) { return a.bits_ | static_cast<unsigned>(b.bits_) << 16; };
        return __builtin_bit_cast(hreg, pair(x, y) | static_cast<unsigned long long>(pair(z, w)) << 32);
#elif defined(SHADER_MATH_ISA_SSE2) && defined(__x86_64__) && defined(__GNUC__) && !defined(__clang__)
        const half_t t[4] = {x, y, z, w};
        unsigned short b[4];
        __builtin_memcpy(b, t, sizeof b);
        hreg r;
        r.h = hreg::lanes{b[0], b[1], b[2], b[3]};
        return r;
#else
        return {{x, y, z, w}};
#endif
    }
    static SHADER_MATH_INLINE hreg load4(const half_t* p) { return set(p[0], p[1], p[2], p[3]); }
    static SHADER_MATH_INLINE void store4(hreg v, half_t* p) {
        for (int i = 0; i < 4; ++i) p[i] = lane_of(v, i);
    }
    static SHADER_MATH_INLINE half_t lane(hreg v, int i) { return lane_of(v, i); }
    template <int I>
    static SHADER_MATH_INLINE half_t lane_c(hreg v) { return lane_of(v, I); }
    template <int I>
    static SHADER_MATH_INLINE hreg bcast(hreg v) { return splat(lane_of(v, I)); }

    // a float rounded to half, as a float
#if defined(SHADER_MATH_HAS_F16C)
    static SHADER_MATH_INLINE freg rounded(freg f) {
        return vex::half_to_float(vex::float_to_half<_MM_FROUND_TO_NEAREST_INT>(f));
    }
#elif defined(SHADER_MATH_ISA_SSE2) && !defined(_M_FP_FAST)
    static SHADER_MATH_INLINE freg rounded(freg f) {
        // Adding 1.5 * 2^(e+13) to f of exponent e leaves the ten mantissa bits
        // of a half. e is at least -14, for the subnormal halves, and at most 16,
        // from where on all are infinite.
        const __m128i expo = _mm_and_si128(_mm_castps_si128(f), _mm_set1_epi32(255 << 23));
        const __m128i e = _mm_min_epi16(_mm_max_epi16(expo, _mm_set1_epi32((127 - 14) << 23)), _mm_set1_epi32((127 + 16) << 23));
        const freg magic = _mm_castsi128_ps(_mm_add_epi32(e, _mm_set1_epi32((13 << 23) + (1 << 22))));
        // (each step as written, also with -ffast-math)
        freg r = keep(_mm_add_ps(f, magic));
        r = keep(_mm_sub_ps(r, magic));
        // 2^16 and more overflow, the rest returns
        r = _mm_mul_ps(keep(_mm_mul_ps(r, _mm_set1_ps(0x1p112f))), _mm_set1_ps(0x1p-112f));
        return _mm_or_ps(r, _mm_and_ps(f, _mm_set1_ps(-0.0f)));  // the sign of a zero
    }
    static SHADER_MATH_INLINE freg keep(freg v) {
#  if defined(__GNUC__)
        __asm__("" : "+x"(v));
#  endif
        return v;
    }
#else
    static SHADER_MATH_INLINE freg rounded(freg f) { return widen(narrow(f)); }
#endif
#if defined(SHADER_MATH_ISA_SSE2) || defined(SHADER_MATH_ISA_NEON)
    // The sum of the first N lanes in every lane, four in pairs, (x + y) + (z + w);
    // every addition rounds to half but the last one, which is left to the caller.
    template <int N>
    static SHADER_MATH_INLINE freg sum(freg f) {
        if constexpr (N == 2) {
            return ops::add(ops::bcast<0>(f), ops::bcast<1>(f));
        } else {
            const freg pairs = rounded(ops::add(f, ops::swap_pairs(f)));  // x + y in lanes 0, 1; z + w in 2, 3
            if constexpr (N == 3) return ops::add(ops::bcast<0>(pairs), ops::bcast<2>(f));
            else return ops::add(pairs, ops::swap_halves(pairs));
        }
    }
#endif

    static SHADER_MATH_INLINE hreg add(hreg a, hreg b) {
        return narrow(ops::add(widen(a), widen(b)));
    }
    static SHADER_MATH_INLINE hreg sub(hreg a, hreg b) {
        return narrow(ops::sub(widen(a), widen(b)));
    }
    static SHADER_MATH_INLINE hreg mul(hreg a, hreg b) {
        return narrow(ops::mul(widen(a), widen(b)));
    }
    static SHADER_MATH_INLINE hreg div(hreg a, hreg b) {
        return narrow(ops::div(widen(a), widen(b)));
    }
    static SHADER_MATH_INLINE hreg fmadd(hreg a, hreg b, hreg c) {
        return narrow(ops::fmadd(widen(a), widen(b), widen(c)));
    }

#if defined(SHADER_MATH_ISA_SSE2)
    // In registers: without F16C, compilers call a library function for each
    // scalar conversion, and with it gcc adds in float and rounds once
    // (-fexcess-precision=fast), unlike clang and ARM.
    template <int N>
    static SHADER_MATH_INLINE half_t sum_lanes(hreg a) { return lane_of(narrow(sum<N>(widen(a))), 0); }

    // lane J of a, b, c and d
    template <int J>
    static SHADER_MATH_INLINE hreg column(hreg a, hreg b, hreg c, hreg d) {
        const __m128i ab = _mm_unpacklo_epi16(load(a), load(b)), cd = _mm_unpacklo_epi16(load(c), load(d));
        const __m128i two = J < 2 ? _mm_unpacklo_epi32(ab, cd) : _mm_unpackhi_epi32(ab, cd);
        return from_bits(J % 2 == 0 ? two : _mm_unpackhi_epi64(two, two));
    }
#endif

#define SHADER_MATH_HP_UNARY(name, fn)                             \
    static SHADER_MATH_INLINE hreg name(hreg a) {                  \
        return narrow(ops::fn(widen(a)));                          \
    }
    SHADER_MATH_HP_UNARY(sqrt, sqrt)
    SHADER_MATH_HP_UNARY(rnd_floor, rnd_floor)
    SHADER_MATH_HP_UNARY(rnd_ceil, rnd_ceil)
    SHADER_MATH_HP_UNARY(rnd_trunc, rnd_trunc)
    SHADER_MATH_HP_UNARY(rnd_even, rnd_even)
#undef SHADER_MATH_HP_UNARY

    static SHADER_MATH_INLINE hreg min(hreg a, hreg b) {
        return narrow(ops::min(widen(a), widen(b)));
    }
    static SHADER_MATH_INLINE hreg max(hreg a, hreg b) {
        return narrow(ops::max(widen(a), widen(b)));
    }
#if defined(SHADER_MATH_ISA_SSE2)
    // on the bits, without a conversion
    static SHADER_MATH_INLINE hreg sel(mreg m, hreg a, hreg b) {
        const __m128i m32 = _mm_castps_si128(m), m16 = _mm_packs_epi32(m32, m32);
        return from_bits(_mm_or_si128(_mm_and_si128(m16, load(a)), _mm_andnot_si128(m16, load(b))));
    }
    // m ? a : -a
    static SHADER_MATH_INLINE hreg neg_unless(mreg m, hreg a) {
        const __m128i m32 = _mm_castps_si128(m);
        return from_bits(_mm_xor_si128(load(a), _mm_andnot_si128(_mm_packs_epi32(m32, m32), _mm_set1_epi16(INT16_MIN))));
    }
    static SHADER_MATH_INLINE hreg neg(hreg a) { return from_bits(_mm_xor_si128(load(a), _mm_set1_epi16(INT16_MIN))); }
    static SHADER_MATH_INLINE hreg abs(hreg a) { return from_bits(_mm_and_si128(load(a), _mm_set1_epi16(INT16_MAX))); }
#else
    // m ? a : b with the shared 32-bit mask (selection is exact via f32)
    static SHADER_MATH_INLINE hreg sel(mreg m, hreg a, hreg b) {
        return narrow(ops::sel(m, widen(a), widen(b)));
    }
    // m ? a : -a
    static SHADER_MATH_INLINE hreg neg_unless(mreg m, hreg a) { return sel(m, a, neg(a)); }
    static SHADER_MATH_INLINE hreg neg(hreg a) { return narrow(ops::neg(widen(a))); }
    static SHADER_MATH_INLINE hreg abs(hreg a) { return narrow(ops::abs(widen(a))); }
#endif

    // Comparisons via f32 are exact for every pair of half values.
    static SHADER_MATH_INLINE mreg cmp_eq(hreg a, hreg b) { return ops::cmp_eq(widen(a), widen(b)); }
    static SHADER_MATH_INLINE mreg cmp_ne(hreg a, hreg b) { return ops::cmp_ne(widen(a), widen(b)); }
    static SHADER_MATH_INLINE mreg cmp_lt(hreg a, hreg b) { return ops::cmp_lt(widen(a), widen(b)); }
    static SHADER_MATH_INLINE mreg cmp_le(hreg a, hreg b) { return ops::cmp_le(widen(a), widen(b)); }
    static SHADER_MATH_INLINE mreg cmp_gt(hreg a, hreg b) { return ops::cmp_gt(widen(a), widen(b)); }
    static SHADER_MATH_INLINE mreg cmp_ge(hreg a, hreg b) { return ops::cmp_ge(widen(a), widen(b)); }
};

}  // namespace detail
}  // namespace shader_math
