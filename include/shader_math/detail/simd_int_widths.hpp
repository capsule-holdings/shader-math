// 16-bit and 64-bit integer lanes, on top of the selected backend.
//   16-bit (int16_t / uint16_t): four lanes in 8 bytes, like half; every
//     operation widens to the 32-bit int_ops and wraps back to 16 bits.
//   64-bit (int64_t / uint64_t): four lanes in 32 bytes, one lane at a time
//     (correctness first; a SIMD form can replace it later).
// Results the shading languages leave undefined follow detail/int_lane.hpp at
// the lane's width: x / 0 and x % 0 give all bits set, MIN / -1 wraps, shift
// counts are taken modulo the width, float -> int saturates with NaN -> 0.
// Comparisons produce the shared 32-bit mask (mreg).
// Included exclusively via <shader_math/simd.hpp>; do not include directly.
#pragma once

#if !defined(SHADER_MATH_SIMD_DISPATCH)
#  error "shader-math: include <shader_math/simd.hpp> instead of detail/simd_int_widths.hpp"
#endif

#include <cstdint>
#include <limits>
#include <type_traits>

namespace shader_math {
namespace detail {

// ---- 16-bit lanes -------------------------------------------------------------
template <class T>
struct alignas(8) nreg {
    T v[4];
};

template <class T>
struct narrow_ops {
    static constexpr bool is_signed = std::is_signed_v<T>;
    using W = std::conditional_t<is_signed, std::int32_t, std::uint32_t>;
    using WO = int_ops<is_signed>;
    using reg = nreg<T>;

#if defined(SHADER_MATH_ISA_NEON)
    static SHADER_MATH_INLINE ireg widen(reg r) {
        if constexpr (is_signed)
            return vmovl_s16(vld1_s16(r.v));
        else
            return vreinterpretq_s32_u32(vmovl_u16(vld1_u16(r.v)));
    }
    static SHADER_MATH_INLINE reg narrow(ireg w) {
        reg r;
        if constexpr (is_signed)
            vst1_s16(r.v, vmovn_s32(w));
        else
            vst1_u16(r.v, vmovn_u32(vreinterpretq_u32_s32(w)));
        return r;
    }
#elif defined(SHADER_MATH_ISA_SSE2)
    static SHADER_MATH_INLINE ireg widen(reg r) {
        const __m128i v = _mm_loadl_epi64(reinterpret_cast<const __m128i*>(r.v));
        if constexpr (is_signed)
            return _mm_srai_epi32(_mm_unpacklo_epi16(v, v), 16);
        else
            return _mm_unpacklo_epi16(v, _mm_setzero_si128());
    }
    static SHADER_MATH_INLINE reg narrow(ireg w) {
        // sign-extended from 16 bits, so that the signed pack does not saturate
        const __m128i s = _mm_srai_epi32(_mm_slli_epi32(w, 16), 16);
        reg r;
        _mm_storel_epi64(reinterpret_cast<__m128i*>(r.v), _mm_packs_epi32(s, s));
        return r;
    }
#else
    static SHADER_MATH_INLINE ireg widen(reg r) {
        return WO::set(static_cast<W>(r.v[0]), static_cast<W>(r.v[1]), static_cast<W>(r.v[2]),
                       static_cast<W>(r.v[3]));
    }
    // modulo 2^16
    static SHADER_MATH_INLINE reg narrow(ireg w) {
        for (std::uint32_t& x : w.u) opaque(x);
        const auto cut = [](std::uint32_t x) { return static_cast<T>(static_cast<std::uint16_t>(x)); };
        return {{cut(w.u[0]), cut(w.u[1]), cut(w.u[2]), cut(w.u[3])}};
    }
#endif

    static SHADER_MATH_INLINE reg zero() { return {{T(0), T(0), T(0), T(0)}}; }
    static SHADER_MATH_INLINE reg splat(T s) { return set(s, s, s, s); }
    static SHADER_MATH_INLINE reg set(T x, T y, T z, T w) {
#if defined(SHADER_MATH_ISA_NEON) && defined(_MSC_VER) && !defined(__clang__)
        return pack_lanes16<reg>(static_cast<std::uint16_t>(x), static_cast<std::uint16_t>(y),
                                 static_cast<std::uint16_t>(z), static_cast<std::uint16_t>(w));
#else
        return {{x, y, z, w}};
#endif
    }
    static SHADER_MATH_INLINE reg load4(const T* p) { return set(p[0], p[1], p[2], p[3]); }
    static SHADER_MATH_INLINE void store4(reg r, T* p) {
        for (int i = 0; i < 4; ++i) p[i] = r.v[i];
    }
    static SHADER_MATH_INLINE T lane(reg r, int i) { return r.v[i]; }
    template <int I>
    static SHADER_MATH_INLINE T lane_c(reg r) {
        return r.v[I];
    }
    template <int I>
    static SHADER_MATH_INLINE reg bcast(reg r) {
        return splat(r.v[I]);
    }

#if defined(SHADER_MATH_ISA_SSE2)
    // SSE2 has 16-bit lanes of its own; the four are in the low half
    static SHADER_MATH_INLINE __m128i ld(reg r) { return _mm_loadl_epi64(reinterpret_cast<const __m128i*>(r.v)); }
    static SHADER_MATH_INLINE reg st(__m128i v) {
        reg r;
        _mm_storel_epi64(reinterpret_cast<__m128i*>(r.v), v);
        return r;
    }
    // a > b as a 32-bit mask; widened unsigned lanes compare as signed ones
    static SHADER_MATH_INLINE __m128i gt(reg a, reg b) {
        if constexpr (is_signed) {
            const __m128i m = _mm_cmpgt_epi16(ld(a), ld(b));
            return _mm_unpacklo_epi16(m, m);
        } else {
            return _mm_cmpgt_epi32(widen(a), widen(b));
        }
    }
    static SHADER_MATH_INLINE mreg wide_mask(__m128i m) { return _mm_castsi128_ps(_mm_unpacklo_epi16(m, m)); }
    static SHADER_MATH_INLINE __m128i flip(__m128i m) { return _mm_xor_si128(m, _mm_set1_epi32(-1)); }

    static SHADER_MATH_INLINE reg add(reg a, reg b) { return st(_mm_add_epi16(ld(a), ld(b))); }
    static SHADER_MATH_INLINE reg sub(reg a, reg b) { return st(_mm_sub_epi16(ld(a), ld(b))); }
    static SHADER_MATH_INLINE reg mul(reg a, reg b) { return st(_mm_mullo_epi16(ld(a), ld(b))); }
    static SHADER_MATH_INLINE reg band(reg a, reg b) { return st(_mm_and_si128(ld(a), ld(b))); }
    static SHADER_MATH_INLINE reg bor(reg a, reg b) { return st(_mm_or_si128(ld(a), ld(b))); }
    static SHADER_MATH_INLINE reg bxor(reg a, reg b) { return st(_mm_xor_si128(ld(a), ld(b))); }
    static SHADER_MATH_INLINE reg min(reg a, reg b) {
        if constexpr (is_signed)
            return st(_mm_min_epi16(ld(a), ld(b)));
        else
            return st(_mm_sub_epi16(ld(a), _mm_subs_epu16(ld(a), ld(b))));
    }
    static SHADER_MATH_INLINE reg max(reg a, reg b) {
        if constexpr (is_signed)
            return st(_mm_max_epi16(ld(a), ld(b)));
        else
            return st(_mm_add_epi16(ld(b), _mm_subs_epu16(ld(a), ld(b))));
    }
    static SHADER_MATH_INLINE reg neg(reg a) { return st(_mm_sub_epi16(_mm_setzero_si128(), ld(a))); }
    static SHADER_MATH_INLINE reg bnot(reg a) { return st(flip(ld(a))); }
    static SHADER_MATH_INLINE reg abs(reg a) {
        if constexpr (is_signed)
            return st(_mm_max_epi16(ld(a), _mm_sub_epi16(_mm_setzero_si128(), ld(a))));
        else
            return a;
    }
    static SHADER_MATH_INLINE reg sel(mreg m, reg a, reg b) {
        const __m128i m32 = _mm_srai_epi32(_mm_castps_si128(m), 31);  // the sign, as lane_b reads it
        const __m128i m16 = _mm_packs_epi32(m32, m32);
        return st(_mm_or_si128(_mm_and_si128(m16, ld(a)), _mm_andnot_si128(m16, ld(b))));
    }
    static SHADER_MATH_INLINE mreg cmp_eq(reg a, reg b) { return wide_mask(_mm_cmpeq_epi16(ld(a), ld(b))); }
    static SHADER_MATH_INLINE mreg cmp_ne(reg a, reg b) { return wide_mask(flip(_mm_cmpeq_epi16(ld(a), ld(b)))); }
    static SHADER_MATH_INLINE mreg cmp_lt(reg a, reg b) { return _mm_castsi128_ps(gt(b, a)); }
    static SHADER_MATH_INLINE mreg cmp_le(reg a, reg b) { return _mm_castsi128_ps(flip(gt(a, b))); }
    static SHADER_MATH_INLINE mreg cmp_gt(reg a, reg b) { return _mm_castsi128_ps(gt(a, b)); }
    static SHADER_MATH_INLINE mreg cmp_ge(reg a, reg b) { return _mm_castsi128_ps(flip(gt(b, a))); }

    // Floats hold every quotient of 16-bit integers: the next one is at least
    // 2^-16 away in proportion, so scaling a up by 2^-20 changes no result,
    // and keeps exact quotients exact where the compiler multiplies by the
    // reciprocal (-ffast-math). x / 0 is all bits set, as for 32 bits.
    static SHADER_MATH_INLINE ireg quotient(ireg a, ireg b, ireg by_zero) {
        const __m128 x = _mm_mul_ps(_mm_cvtepi32_ps(a), _mm_set1_ps(1.0f + 0x1p-20f));
        return _mm_cvttps_epi32(_mm_div_ps(x, _mm_cvtepi32_ps(_mm_sub_epi32(b, by_zero))));
    }
    static SHADER_MATH_INLINE reg div(reg a, reg b) {
        const ireg x = widen(a), y = widen(b);
        if (WO::known(y)) return narrow(WO::div(x, y));
        const ireg by_zero = _mm_cmpeq_epi32(y, _mm_setzero_si128());
        return narrow(_mm_or_si128(quotient(x, y, by_zero), by_zero));
    }
    static SHADER_MATH_INLINE reg rem(reg a, reg b) {
        const ireg x = widen(a), y = widen(b);
        if (WO::known(y)) return narrow(WO::rem(x, y));
        const ireg by_zero = _mm_cmpeq_epi32(y, _mm_setzero_si128());
        const reg q = narrow(quotient(x, y, by_zero));
        return bor(sub(a, mul(q, b)), narrow(by_zero));
    }
#else
#define SM_NARROW_BIN(name)                                          \
    static SHADER_MATH_INLINE reg name(reg a, reg b) {               \
        return narrow(WO::name(widen(a), widen(b)));                 \
    }
    SM_NARROW_BIN(add)
    SM_NARROW_BIN(sub)
    SM_NARROW_BIN(mul)
    SM_NARROW_BIN(div)
    SM_NARROW_BIN(rem)
    SM_NARROW_BIN(band)
    SM_NARROW_BIN(bor)
    SM_NARROW_BIN(bxor)
#if defined(SHADER_MATH_ISA_NEON)
    // on the 16-bit lanes themselves: MSVC for ARM64 gets the signed minimum or
    // maximum of the widened lanes wrong once it is narrowed again
    static SHADER_MATH_INLINE reg min(reg a, reg b) {
        reg r;
        if constexpr (is_signed)
            vst1_s16(r.v, vmin_s16(vld1_s16(a.v), vld1_s16(b.v)));
        else
            vst1_u16(r.v, vmin_u16(vld1_u16(a.v), vld1_u16(b.v)));
        return r;
    }
    static SHADER_MATH_INLINE reg max(reg a, reg b) {
        reg r;
        if constexpr (is_signed)
            vst1_s16(r.v, vmax_s16(vld1_s16(a.v), vld1_s16(b.v)));
        else
            vst1_u16(r.v, vmax_u16(vld1_u16(a.v), vld1_u16(b.v)));
        return r;
    }
#else
    SM_NARROW_BIN(min)
    SM_NARROW_BIN(max)
#endif
#undef SM_NARROW_BIN
    static SHADER_MATH_INLINE reg neg(reg a) { return narrow(WO::neg(widen(a))); }
    static SHADER_MATH_INLINE reg bnot(reg a) { return narrow(WO::bnot(widen(a))); }
    static SHADER_MATH_INLINE reg abs(reg a) { return narrow(WO::abs(widen(a))); }
    static SHADER_MATH_INLINE reg sel(mreg m, reg a, reg b) {
        return narrow(WO::sel(m, widen(a), widen(b)));
    }

    static SHADER_MATH_INLINE mreg cmp_eq(reg a, reg b) { return WO::cmp_eq(widen(a), widen(b)); }
    static SHADER_MATH_INLINE mreg cmp_ne(reg a, reg b) { return WO::cmp_ne(widen(a), widen(b)); }
    static SHADER_MATH_INLINE mreg cmp_lt(reg a, reg b) { return WO::cmp_lt(widen(a), widen(b)); }
    static SHADER_MATH_INLINE mreg cmp_le(reg a, reg b) { return WO::cmp_le(widen(a), widen(b)); }
    static SHADER_MATH_INLINE mreg cmp_gt(reg a, reg b) { return WO::cmp_gt(widen(a), widen(b)); }
    static SHADER_MATH_INLINE mreg cmp_ge(reg a, reg b) { return WO::cmp_ge(widen(a), widen(b)); }
#endif
    // the count modulo 16
    static SHADER_MATH_INLINE reg shl(reg a, reg n) {
        return narrow(WO::shl(widen(a), WO::band(widen(n), WO::splat(W(15)))));
    }
    static SHADER_MATH_INLINE reg shr(reg a, reg n) {
        return narrow(WO::shr(widen(a), WO::band(widen(n), WO::splat(W(15)))));
    }

    static SHADER_MATH_INLINE freg to_f32(reg a) { return WO::to_f32(widen(a)); }
    // saturates to the 16-bit range (the 32-bit conversion saturates to its own)
    static SHADER_MATH_INLINE reg from_f32(freg f) {
        const ireg w = WO::from_f32(f);
        return narrow(WO::min(WO::max(w, WO::splat(static_cast<W>(std::numeric_limits<T>::min()))),
                              WO::splat(static_cast<W>(std::numeric_limits<T>::max()))));
    }
    static SHADER_MATH_INLINE reg from_mask(mreg m) { return narrow(WO::from_mask(m)); }
};

// ---- 64-bit lanes -------------------------------------------------------------
template <class T>
struct alignas(16) wreg {
    T v[4];
};

#if defined(SHADER_MATH_ISA_SSE2) && (defined(__x86_64__) || defined(_M_X64))
// The four lanes as two registers. MSVC computes them one by one, and so does
// gcc where a mask is made or used; clang vectorizes all of it itself but the
// division. With AVX2, MSVC and gcc copy a wreg as one register, which would
// wait for two stores.
#  if !defined(__clang__)
#    define SHADER_MATH_WIDE_MASKS 1
#  endif
#  if defined(_MSC_VER) && !defined(__clang__)
#    define SHADER_MATH_WIDE_PACK 1  // the arithmetic as well
#  endif
struct lpack {
    __m128i l, h;
    template <class T>
    static SHADER_MATH_INLINE lpack load(const wreg<T>& r) {
#  if defined(SHADER_MATH_WIDE_PACK) && defined(SHADER_MATH_HAS_D256)
        const __m256i x = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(r.v));
        return {_mm256_castsi256_si128(x), _mm256_extracti128_si256(x, 1)};
#  else
        return {_mm_load_si128(reinterpret_cast<const __m128i*>(r.v)), _mm_load_si128(reinterpret_cast<const __m128i*>(r.v + 2))};
#  endif
    }
    template <class T>
    SHADER_MATH_INLINE operator wreg<T>() const {
        wreg<T> r;
#  if defined(SHADER_MATH_WIDE_PACK) && defined(SHADER_MATH_HAS_D256)
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(r.v), _mm256_inserti128_si256(_mm256_castsi128_si256(l), h, 1));
#  elif defined(__GNUC__) && !defined(__clang__) && defined(SHADER_MATH_HAS_D256)
        const vex::d256 x = vex::d_join(_mm_castsi128_pd(l), _mm_castsi128_pd(h));
        __builtin_memcpy(&r, &x, sizeof r);
#  else
        _mm_store_si128(reinterpret_cast<__m128i*>(r.v), l);
        _mm_store_si128(reinterpret_cast<__m128i*>(r.v + 2), h);
#  endif
        return r;
    }
};
SHADER_MATH_INLINE __m128i l_pair(std::int64_t x, std::int64_t y) {
    return _mm_unpacklo_epi64(_mm_cvtsi64_si128(x), _mm_cvtsi64_si128(y));
}
// the high half of each lane in both halves; the sign of each lane
SHADER_MATH_INLINE __m128i l_high(__m128i x) { return _mm_shuffle_epi32(x, _MM_SHUFFLE(3, 3, 1, 1)); }
SHADER_MATH_INLINE __m128i l_sign(__m128i x) { return _mm_srai_epi32(l_high(x), 31); }
// a < b in the high half of each lane: the high halves decide, and the low ones
// (unsigned) where the high ones are equal
template <bool Signed>
SHADER_MATH_INLINE __m128i l_less(__m128i a, __m128i b) {
    const __m128i bias = _mm_set_epi32(Signed ? 0 : INT32_MIN, INT32_MIN, Signed ? 0 : INT32_MIN, INT32_MIN);
#  if defined(SHADER_MATH_WIDE_PACK) && defined(SHADER_MATH_HAS_D256)
    if constexpr (!Signed) {
        a = _mm_xor_si128(a, _mm_slli_epi64(bias, 32));
        b = _mm_xor_si128(b, _mm_slli_epi64(bias, 32));
    }
    return _mm_cmpgt_epi64(b, a);
#  else
    a = _mm_xor_si128(a, bias);
    b = _mm_xor_si128(b, bias);
    const __m128i lt = _mm_cmpgt_epi32(b, a);
    return _mm_or_si128(lt, _mm_and_si128(_mm_cmpeq_epi32(a, b), _mm_shuffle_epi32(lt, _MM_SHUFFLE(2, 2, 0, 0))));
#  endif
}
SHADER_MATH_INLINE __m128i l_pick(__m128i m, __m128i a, __m128i b) {
    return _mm_or_si128(_mm_and_si128(m, a), _mm_andnot_si128(m, b));
}
SHADER_MATH_INLINE __m128i l_mul(__m128i a, __m128i b) {
    const __m128i mid = _mm_add_epi64(_mm_mul_epu32(_mm_srli_epi64(a, 32), b), _mm_mul_epu32(a, _mm_srli_epi64(b, 32)));
    return _mm_add_epi64(_mm_mul_epu32(a, b), _mm_slli_epi64(mid, 32));
}
#  if !defined(SHADER_MATH_FINITE_MATH) && !defined(__FAST_MATH__)
#    define SHADER_MATH_WIDE_DIV 1
#    if defined(__SSE4_1__) || (defined(_MSC_VER) && defined(SHADER_MATH_HAS_AVX))
#      define SHADER_MATH_WIDE_ROUND 1
#    endif
// a / b and a % b in double, for lanes that l_small finds small enough to be
// exact there. Such a quotient never rounds up to the next integer: for an
// a < k * b it is at most k - 1 / b, and half the distance of the doubles below
// k is less than 1 / b. All bits set for b = 0, as elsewhere.
// 2^52 plus an integer below it has that integer as its low bits; 2^51 more
// leaves room for negative ones.
template <bool Signed>
inline constexpr double l_magic = Signed ? 6755399441055744.0 : 4503599627370496.0;
template <bool Signed>
SHADER_MATH_INLINE __m128d l_to_double(__m128i x) {
    const __m128d magic = _mm_set1_pd(l_magic<Signed>);
    __m128d r = _mm_sub_pd(_mm_castsi128_pd(_mm_add_epi64(x, _mm_castpd_si128(magic))), magic);
#    if defined(__GNUC__)
    __asm__("" : "+x"(r));  // not folded with what follows (-fassociative-math)
#    endif
    return r;
}
// ... and back, from a double that is an integer
template <bool Signed>
SHADER_MATH_INLINE __m128i l_from_double(__m128d r) {
    const __m128d magic = _mm_set1_pd(l_magic<Signed>);
    return _mm_sub_epi64(_mm_castpd_si128(_mm_add_pd(r, magic)), _mm_castpd_si128(magic));
}
// from x = a, y = b and their quotient: the integer quotient, or the remainder
// (the product is as small as x: nothing rounds)
template <bool Signed, bool Rem>
SHADER_MATH_INLINE __m128i l_truncate(__m128d quotient, __m128d x, __m128d y) {
#    if defined(SHADER_MATH_WIDE_ROUND)
    const __m128d down = _mm_round_pd(quotient, _MM_FROUND_TO_ZERO | _MM_FROUND_NO_EXC);
    return l_from_double<Signed>(Rem ? _mm_sub_pd(x, _mm_mul_pd(down, y)) : down);
#    else
    const __m128d minus = _mm_set1_pd(-0.0), two52 = _mm_set1_pd(l_magic<false>);
    const __m128d size = Signed ? _mm_andnot_pd(minus, quotient) : quotient;
    // to the nearest integer, and one less where that is above
    __m128d near = _mm_add_pd(size, two52);
#      if defined(__GNUC__)
    __asm__("" : "+x"(near));  // as above
#      endif
    const __m128d n = _mm_sub_pd(near, two52), up = _mm_cmplt_pd(size, n);
    if constexpr (!Rem) {
        const __m128i q = _mm_add_epi64(_mm_xor_si128(_mm_castpd_si128(near), _mm_castpd_si128(two52)), _mm_castpd_si128(up));
        const __m128i s = l_sign(_mm_castpd_si128(quotient));
        return Signed ? _mm_sub_epi64(_mm_xor_si128(q, s), s) : q;
    } else {
        const __m128d below = _mm_sub_pd(n, _mm_and_pd(up, _mm_set1_pd(1.0)));
        const __m128d down = Signed ? _mm_or_pd(below, _mm_and_pd(quotient, minus)) : below;
        return l_from_double<Signed>(_mm_sub_pd(x, _mm_mul_pd(down, y)));
    }
#    endif
}
template <bool Signed, bool Rem>
SHADER_MATH_INLINE __m128i l_divide(__m128i a, __m128i b) {
    const __m128i e32 = _mm_cmpeq_epi32(b, _mm_setzero_si128());
    const __m128i none = _mm_and_si128(e32, _mm_shuffle_epi32(e32, _MM_SHUFFLE(2, 3, 0, 1)));
    const __m128d x = l_to_double<Signed>(a), y = l_to_double<Signed>(b);
    return _mm_or_si128(none, l_truncate<Signed, Rem>(_mm_div_pd(x, y), x, y));
}
// By one divisor for all lanes, with its reciprocal made a little too large:
// x / b is off by less than 1.5 * 2^-51 of itself and never too small, so that
// it reaches an integer k only for an x >= k * b, where x is below 2^50.
template <bool Signed, bool Rem>
SHADER_MATH_INLINE lpack l_divide_by(const lpack& a, double b) {
    const __m128d inverse = _mm_set1_pd(1.0 / b * 1.0000000000000002), y = _mm_set1_pd(b);
    const auto one = [&](__m128i v) {
        const __m128d x = l_to_double<Signed>(v);
        return l_truncate<Signed, Rem>(_mm_mul_pd(x, inverse), x, y);
    };
    return {one(a.l), one(a.h)};
}
// 0 if all of x is in [-2^(Bits - 1), 2^(Bits - 1)), or below 2^Bits without a sign
template <bool Signed, int Bits>
SHADER_MATH_INLINE __m128i l_high_bits(const lpack& x) {
    const __m128i half = _mm_set_epi32(1 << (Bits - 33), 0, 1 << (Bits - 33), 0);
    const auto from_0 = [&](__m128i v) { return Signed ? _mm_add_epi64(v, half) : v; };
    return _mm_srli_epi64(_mm_or_si128(from_0(x.l), from_0(x.h)), Bits);
}
SHADER_MATH_INLINE bool l_none(__m128i x) { return _mm_movemask_epi8(_mm_cmpeq_epi32(x, _mm_setzero_si128())) == 0xFFFF; }
template <bool Signed>
SHADER_MATH_INLINE bool l_small(const lpack& a, const lpack& b) {
    return l_none(_mm_or_si128(l_high_bits<Signed, 52>(a), l_high_bits<Signed, 52>(b)));
}
#  endif
// f(x, count), which shifts both lanes by one count, for the count of each lane
template <class F>
SHADER_MATH_INLINE __m128i l_shift(__m128i x, __m128i n, F f) {
    const __m128i c = _mm_and_si128(n, _mm_set_epi32(0, 63, 0, 63));
    return _mm_castpd_si128(_mm_shuffle_pd(_mm_castsi128_pd(f(x, c)), _mm_castsi128_pd(f(x, _mm_unpackhi_epi64(c, c))), 2));
}
#endif

template <class T>
struct wide_ops {
    static constexpr bool is_signed = std::is_signed_v<T>;
    using U = std::uint64_t;
    using reg = wreg<T>;

    static SHADER_MATH_INLINE U u(T x) { return static_cast<U>(x); }
    static SHADER_MATH_INLINE T t(U x) { return static_cast<T>(x); }
    template <class F>
    static SHADER_MATH_INLINE reg map(const reg& a, const reg& b, F f) {
#if defined(SHADER_MATH_WIDE_PACK)
        return set(f(a.v[0], b.v[0]), f(a.v[1], b.v[1]), f(a.v[2], b.v[2]), f(a.v[3], b.v[3]));
#else
        return {{f(a.v[0], b.v[0]), f(a.v[1], b.v[1]), f(a.v[2], b.v[2]), f(a.v[3], b.v[3])}};
#endif
    }
    template <class F>
    static SHADER_MATH_INLINE reg map(reg a, F f) {
        return {{f(a.v[0]), f(a.v[1]), f(a.v[2]), f(a.v[3])}};
    }
    template <class F>
    static SHADER_MATH_INLINE mreg mask(reg a, reg b, F f) {
        float m[4];
        for (int i = 0; i < 4; ++i) m[i] = f(a.v[i], b.v[i]) ? 1.0f : 0.0f;
        return ops::cmp_ne(ops::load4(m), ops::zero());
    }

#if defined(SHADER_MATH_WIDE_PACK)
    static SHADER_MATH_INLINE reg zero() { return lpack{_mm_setzero_si128(), _mm_setzero_si128()}; }
    static SHADER_MATH_INLINE reg splat(T s) {
        const __m128i x = l_pair(static_cast<std::int64_t>(s), static_cast<std::int64_t>(s));
        return lpack{x, x};
    }
    static SHADER_MATH_INLINE reg set(T x, T y, T z, T w) {
        return lpack{l_pair(static_cast<std::int64_t>(x), static_cast<std::int64_t>(y)),
                     l_pair(static_cast<std::int64_t>(z), static_cast<std::int64_t>(w))};
    }
    static SHADER_MATH_INLINE reg load4(const T* p) { return set(p[0], p[1], p[2], p[3]); }
    // from 32-bit lanes of type S
    template <class S>
    static SHADER_MATH_INLINE reg from_i32(ireg a) {
        const __m128i s = std::is_signed_v<S> ? _mm_srai_epi32(a, 31) : _mm_setzero_si128();
        return lpack{_mm_unpacklo_epi32(a, s), _mm_unpackhi_epi32(a, s)};
    }
#else
    static SHADER_MATH_INLINE reg zero() { return {{T(0), T(0), T(0), T(0)}}; }
    static SHADER_MATH_INLINE reg splat(T s) { return {{s, s, s, s}}; }
    static SHADER_MATH_INLINE reg set(T x, T y, T z, T w) { return {{x, y, z, w}}; }
    static SHADER_MATH_INLINE reg load4(const T* p) { return {{p[0], p[1], p[2], p[3]}}; }
#endif
    static SHADER_MATH_INLINE void store4(reg r, T* p) {
        for (int i = 0; i < 4; ++i) p[i] = r.v[i];
    }
    static SHADER_MATH_INLINE T lane(reg r, int i) { return r.v[i]; }
    template <int I>
    static SHADER_MATH_INLINE T lane_c(reg r) {
        return r.v[I];
    }
    template <int I>
    static SHADER_MATH_INLINE reg bcast(reg r) {
        return splat(r.v[I]);
    }

    // wrapping arithmetic in unsigned 64 bits
#if defined(SHADER_MATH_WIDE_PACK)
    template <class F>
    static SHADER_MATH_INLINE reg each(const reg& a, F f) {
        const lpack x = lpack::load(a);
        return lpack{f(x.l), f(x.h)};
    }
    template <class F>
    static SHADER_MATH_INLINE reg each(const reg& a, const reg& b, F f) {
        const lpack x = lpack::load(a), y = lpack::load(b);
        return lpack{f(x.l, y.l), f(x.h, y.h)};
    }
#define SM_WIDE_BIN(name, expr)                                                       \
    static SHADER_MATH_INLINE reg name(const reg& a, const reg& b) {                  \
        return each(a, b, [](__m128i x, __m128i y) { return expr; });                 \
    }
    SM_WIDE_BIN(add, _mm_add_epi64(x, y))
    SM_WIDE_BIN(sub, _mm_sub_epi64(x, y))
    SM_WIDE_BIN(mul, l_mul(x, y))
    SM_WIDE_BIN(band, _mm_and_si128(x, y))
    SM_WIDE_BIN(bor, _mm_or_si128(x, y))
    SM_WIDE_BIN(bxor, _mm_xor_si128(x, y))
    SM_WIDE_BIN(min, l_pick(l_high(l_less<is_signed>(x, y)), x, y))
    SM_WIDE_BIN(max, l_pick(l_high(l_less<is_signed>(y, x)), x, y))
    // the count modulo 64; >> is arithmetic on signed lanes (C++20)
    SM_WIDE_BIN(shl, l_shift(x, y, [](__m128i v, __m128i c) { return _mm_sll_epi64(v, c); }))
#undef SM_WIDE_BIN
    static SHADER_MATH_INLINE reg shr(const reg& a, const reg& n) {
        return each(a, n, [](__m128i x, __m128i c) {
            const auto right = [](__m128i v, __m128i k) { return _mm_srl_epi64(v, k); };
            if constexpr (is_signed) {
                const __m128i s = l_sign(x);
                return _mm_xor_si128(l_shift(_mm_xor_si128(x, s), c, right), s);
            } else {
                return l_shift(x, c, right);
            }
        });
    }
    static SHADER_MATH_INLINE reg neg(const reg& a) {
        return each(a, [](__m128i x) { return _mm_sub_epi64(_mm_setzero_si128(), x); });
    }
    static SHADER_MATH_INLINE reg bnot(const reg& a) {
        return each(a, [](__m128i x) { return _mm_xor_si128(x, _mm_set1_epi32(-1)); });
    }
    static SHADER_MATH_INLINE reg abs(const reg& a) {
        if constexpr (is_signed)
            return each(a, [](__m128i x) { return _mm_sub_epi64(_mm_xor_si128(x, l_sign(x)), l_sign(x)); });
        else
            return a;
    }
#else
    static SHADER_MATH_INLINE reg add(reg a, reg b) { return map(a, b, [](T x, T y) { return t(u(x) + u(y)); }); }
    static SHADER_MATH_INLINE reg sub(reg a, reg b) { return map(a, b, [](T x, T y) { return t(u(x) - u(y)); }); }
    static SHADER_MATH_INLINE reg mul(reg a, reg b) { return map(a, b, [](T x, T y) { return t(u(x) * u(y)); }); }
    static SHADER_MATH_INLINE reg neg(reg a) { return map(a, [](T x) { return t(U(0) - u(x)); }); }
#endif
#if defined(SHADER_MATH_WIDE_DIV)
    // a divisor that gcc knows, for which it multiplies
    static SHADER_MATH_INLINE bool known([[maybe_unused]] const reg& b) {
#  if defined(__GNUC__)
        return __builtin_constant_p(b.v[0]) && __builtin_constant_p(b.v[1]);
#  else
        return false;
#  endif
    }
#endif
#if defined(SHADER_MATH_WIDE_DIV) && (defined(SHADER_MATH_WIDE_ROUND) || defined(_MSC_VER))
    // a / s and a % s. (With SSE2 alone, gcc and clang do better with the lanes'
    // multiplication for a constant, and no worse with the division for others.)
    template <bool Rem>
    static SHADER_MATH_INLINE reg divide_by(reg a, T s) {
        constexpr T limit = T(1) << 50;
        bool small = s != T(0) && s < limit;
        if constexpr (is_signed) small = small && s > -limit;
        if (small) {
            const lpack x = lpack::load(a);
            if (l_none(l_high_bits<is_signed, is_signed ? 51 : 50>(x)))
                return l_divide_by<is_signed, Rem>(x, static_cast<double>(s));
        }
        return Rem ? rem(a, splat(s)) : div(a, splat(s));
    }
#endif
    static SHADER_MATH_INLINE reg div(reg a, reg b) {
#if defined(SHADER_MATH_WIDE_DIV)
        if (!known(b)) {
            const lpack x = lpack::load(a), y = lpack::load(b);
            if (l_small<is_signed>(x, y))
                return lpack{l_divide<is_signed, false>(x.l, y.l), l_divide<is_signed, false>(x.h, y.h)};
        }
#endif
        return map(a, b, [](T x, T y) -> T {
            if (y == T(0)) return t(~U(0));
            if constexpr (is_signed)
                if (y == T(-1)) return t(U(0) - u(x));
            return static_cast<T>(x / y);
        });
    }
    static SHADER_MATH_INLINE reg rem(reg a, reg b) {
#if defined(SHADER_MATH_WIDE_DIV)
        if (!known(b)) {
            const lpack x = lpack::load(a), y = lpack::load(b);
            if (l_small<is_signed>(x, y))
                return lpack{l_divide<is_signed, true>(x.l, y.l), l_divide<is_signed, true>(x.h, y.h)};
        }
#endif
        return map(a, b, [](T x, T y) -> T {
            if (y == T(0)) return t(~U(0));
            if constexpr (is_signed)
                if (y == T(-1)) return T(0);
            return static_cast<T>(x % y);
        });
    }
#if !defined(SHADER_MATH_WIDE_PACK)
#if defined(SHADER_MATH_ISA_SCALAR)
    static SHADER_MATH_INLINE reg band(reg a, reg b) { return map(a, b, [](T x, T y) { return after_and(t(u(x) & u(y))); }); }
#else
    static SHADER_MATH_INLINE reg band(reg a, reg b) { return map(a, b, [](T x, T y) { return t(u(x) & u(y)); }); }
#endif
    static SHADER_MATH_INLINE reg bor(reg a, reg b) { return map(a, b, [](T x, T y) { return t(u(x) | u(y)); }); }
    static SHADER_MATH_INLINE reg bxor(reg a, reg b) { return map(a, b, [](T x, T y) { return t(u(x) ^ u(y)); }); }
    static SHADER_MATH_INLINE reg bnot(reg a) { return map(a, [](T x) { return t(~u(x)); }); }
    // the count modulo 64; >> is arithmetic on signed lanes (C++20)
    static SHADER_MATH_INLINE reg shl(reg a, reg n) {
        return map(a, n, [](T x, T c) { return t(u(x) << (u(c) & 63u)); });
    }
    static SHADER_MATH_INLINE reg shr(reg a, reg n) {
        return map(a, n, [](T x, T c) { return static_cast<T>(x >> (u(c) & 63u)); });
    }
    static SHADER_MATH_INLINE reg abs(reg a) {
        return map(a, [](T x) {
            if constexpr (is_signed)
                return x < T(0) ? t(U(0) - u(x)) : x;
            else
                return x;
        });
    }
    static SHADER_MATH_INLINE reg min(reg a, reg b) { return map(a, b, [](T x, T y) { return x < y ? x : y; }); }
    static SHADER_MATH_INLINE reg max(reg a, reg b) { return map(a, b, [](T x, T y) { return x > y ? x : y; }); }
#endif
    static SHADER_MATH_INLINE reg sel(mreg m, const reg& a, const reg& b) {
#if defined(SHADER_MATH_WIDE_MASKS)
        const __m128i s = _mm_srai_epi32(_mm_castps_si128(m), 31);
        const lpack x = lpack::load(a), y = lpack::load(b);
        return lpack{l_pick(_mm_unpacklo_epi32(s, s), x.l, y.l), l_pick(_mm_unpackhi_epi32(s, s), x.h, y.h)};
#elif defined(SHADER_MATH_ISA_SSE2)
        // each lane of the mask (its sign, as lane_b reads it) twice, for 64 bits
        const __m128i s = _mm_srai_epi32(_mm_castps_si128(m), 31);
        const __m128i w[2] = {_mm_unpacklo_epi32(s, s), _mm_unpackhi_epi32(s, s)};
        reg r;
        for (int i = 0; i < 2; ++i) {
            const __m128i x = _mm_loadu_si128(reinterpret_cast<const __m128i*>(a.v + 2 * i));
            const __m128i y = _mm_loadu_si128(reinterpret_cast<const __m128i*>(b.v + 2 * i));
            _mm_storeu_si128(reinterpret_cast<__m128i*>(r.v + 2 * i),
                             _mm_or_si128(_mm_and_si128(w[i], x), _mm_andnot_si128(w[i], y)));
        }
        return r;
#else
        return {{ops::lane_b(m, 0) ? a.v[0] : b.v[0], ops::lane_b(m, 1) ? a.v[1] : b.v[1],
                 ops::lane_b(m, 2) ? a.v[2] : b.v[2], ops::lane_b(m, 3) ? a.v[3] : b.v[3]}};
#endif
    }

#if defined(SHADER_MATH_WIDE_MASKS)
    // the odd (high) halves of the masks of a and b's lanes, as 32-bit ones
    template <class F>
    static SHADER_MATH_INLINE __m128i halves(const reg& a, const reg& b, F f) {
        const lpack x = lpack::load(a), y = lpack::load(b);
        return _mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(f(x.l, y.l)), _mm_castsi128_ps(f(x.h, y.h)),
                                               _MM_SHUFFLE(3, 1, 3, 1)));
    }
    static SHADER_MATH_INLINE __m128i less(const reg& a, const reg& b) {
        return halves(a, b, [](__m128i x, __m128i y) { return l_less<is_signed>(x, y); });
    }
    static SHADER_MATH_INLINE __m128i equal(const reg& a, const reg& b) {
        return halves(a, b, [](__m128i x, __m128i y) {
            const __m128i e = _mm_cmpeq_epi32(x, y);
            return _mm_and_si128(e, _mm_slli_epi64(e, 32));
        });
    }
    static SHADER_MATH_INLINE mreg yes(__m128i m) { return _mm_castsi128_ps(m); }
    static SHADER_MATH_INLINE mreg no(__m128i m) { return _mm_castsi128_ps(_mm_xor_si128(m, _mm_set1_epi32(-1))); }
    static SHADER_MATH_INLINE mreg cmp_eq(const reg& a, const reg& b) { return yes(equal(a, b)); }
    static SHADER_MATH_INLINE mreg cmp_ne(const reg& a, const reg& b) { return no(equal(a, b)); }
    static SHADER_MATH_INLINE mreg cmp_lt(const reg& a, const reg& b) { return yes(less(a, b)); }
    static SHADER_MATH_INLINE mreg cmp_le(const reg& a, const reg& b) { return no(less(b, a)); }
    static SHADER_MATH_INLINE mreg cmp_gt(const reg& a, const reg& b) { return yes(less(b, a)); }
    static SHADER_MATH_INLINE mreg cmp_ge(const reg& a, const reg& b) { return no(less(a, b)); }
#else
    static SHADER_MATH_INLINE mreg cmp_eq(reg a, reg b) { return mask(a, b, [](T x, T y) { return x == y; }); }
    static SHADER_MATH_INLINE mreg cmp_ne(reg a, reg b) { return mask(a, b, [](T x, T y) { return x != y; }); }
    static SHADER_MATH_INLINE mreg cmp_lt(reg a, reg b) { return mask(a, b, [](T x, T y) { return x < y; }); }
    static SHADER_MATH_INLINE mreg cmp_le(reg a, reg b) { return mask(a, b, [](T x, T y) { return x <= y; }); }
    static SHADER_MATH_INLINE mreg cmp_gt(reg a, reg b) { return mask(a, b, [](T x, T y) { return x > y; }); }
    static SHADER_MATH_INLINE mreg cmp_ge(reg a, reg b) { return mask(a, b, [](T x, T y) { return x >= y; }); }
#endif

    static SHADER_MATH_INLINE freg to_f32(reg a) {
        // gcc's vectorizer converts the low 32 bits alone of an unsigned x whose
        // last bit it knows, as in float4(u << 3)
#if defined(SHADER_MATH_ISA_SSE2) && defined(__GNUC__) && !defined(__clang__)
        if constexpr (!is_signed) return _mm_movelh_ps(to_f32(load2(a.v)), to_f32(load2(a.v + 2)));
#else
        if constexpr (!is_signed)
            for (T& x : a.v) opaque(x);
#endif
        return ops::set(static_cast<float>(a.v[0]), static_cast<float>(a.v[1]),
                        static_cast<float>(a.v[2]), static_cast<float>(a.v[3]));
    }
#if defined(SHADER_MATH_ISA_SSE2) && defined(__GNUC__) && !defined(__clang__)
    static SHADER_MATH_INLINE __m128i load2(const T* p) { return _mm_loadu_si128(reinterpret_cast<const __m128i*>(p)); }
    // Two unsigned lanes to float, without gcc's conversion. Through double: where that is not exact, from 2^53 on, the last
    // 11 bits are first made one that says whether any was set. The double is
    // exact then, and rounds to the float that the integer would.
    static SHADER_MATH_INLINE __m128 to_f32(__m128i v) {
        const auto from_u32 = [](__m128i x) {
            return _mm_add_pd(_mm_cvtepi32_pd(_mm_xor_si128(x, _mm_set1_epi32(INT32_MIN))), _mm_set1_pd(2147483648.0));
        };
        const __m128i low = _mm_set1_epi64x(0x7ff);
        const __m128i sticky = _mm_andnot_si128(low, _mm_or_si128(v, _mm_add_epi64(_mm_and_si128(v, low), low)));
        const __m128i exact = _mm_shuffle_epi32(_mm_cmpeq_epi32(_mm_srli_epi64(v, 53), _mm_setzero_si128()),
                                                _MM_SHUFFLE(2, 2, 0, 0));
        const __m128i x = _mm_or_si128(_mm_and_si128(exact, v), _mm_andnot_si128(exact, sticky));
        const __m128d hi = from_u32(_mm_shuffle_epi32(x, _MM_SHUFFLE(3, 3, 3, 1)));
        const __m128d lo = from_u32(_mm_shuffle_epi32(x, _MM_SHUFFLE(3, 3, 2, 0)));
        return _mm_cvtpd_ps(_mm_add_pd(_mm_mul_pd(hi, _mm_set1_pd(4294967296.0)), lo));
    }
#endif
#if defined(SHADER_MATH_ISA_SSE2) && (defined(__x86_64__) || defined(_M_X64))
    // int_lane::f2int on two lanes; nothing out of range is converted, whose
    // result a compiler that folds constants gets wrong
    static SHADER_MATH_INLINE __m128i from_f64(__m128d v) {
        const auto cut = [](__m128d x) {
            return _mm_unpacklo_epi64(_mm_cvtsi64_si128(_mm_cvttsd_si64(x)),
                                      _mm_cvtsi64_si128(_mm_cvttsd_si64(_mm_unpackhi_pd(x, x))));
        };
        const __m128d two63 = _mm_set1_pd(9223372036854775808.0);
        if constexpr (is_signed) {
            const __m128d big = _mm_cmpge_pd(v, two63);
            // 0 for a NaN and for the big lanes, at least -2^63 for the others
            const __m128d x = _mm_max_pd(_mm_andnot_pd(big, _mm_and_pd(v, _mm_cmpord_pd(v, v))),
                                         _mm_set1_pd(-9223372036854775808.0));
            return _mm_or_si128(cut(x), _mm_srli_epi64(_mm_castpd_si128(big), 1));  // 0 | INT64_MAX
        } else {
            const __m128d p = _mm_max_pd(v, _mm_setzero_pd());  // 0 for a NaN
            const __m128d over = _mm_cmpge_pd(p, _mm_set1_pd(18446744073709551616.0));
            const __m128d x = _mm_andnot_pd(over, p), big = _mm_cmpge_pd(x, two63);
            const __m128i r = _mm_xor_si128(cut(_mm_sub_pd(x, _mm_and_pd(big, two63))),
                                            _mm_slli_epi64(_mm_castpd_si128(big), 63));
            return _mm_or_si128(r, _mm_castpd_si128(over));
        }
    }
    static SHADER_MATH_INLINE reg from_f64(const double* p) {
        return from_f64(_mm_loadu_pd(p), _mm_loadu_pd(p + 2));
    }
    static SHADER_MATH_INLINE reg from_f64(__m128d a, __m128d b) {
        reg r;
        _mm_storeu_si128(reinterpret_cast<__m128i*>(r.v), from_f64(a));
        _mm_storeu_si128(reinterpret_cast<__m128i*>(r.v + 2), from_f64(b));
        return r;
    }
    static SHADER_MATH_INLINE reg from_f32(freg f) {
        return from_f64(_mm_cvtps_pd(f), _mm_cvtps_pd(_mm_movehl_ps(f, f)));
    }
#else
    static SHADER_MATH_INLINE reg from_f32(freg f) {
        float in[4];
        ops::store4(f, in);
        return {{int_lane::f2int<T>(in[0]), int_lane::f2int<T>(in[1]), int_lane::f2int<T>(in[2]),
                 int_lane::f2int<T>(in[3])}};
    }
#endif
#if defined(SHADER_MATH_WIDE_MASKS)
    static SHADER_MATH_INLINE reg from_mask(mreg m) {
        const __m128i s = _mm_srai_epi32(_mm_castps_si128(m), 31);
        return lpack{_mm_unpacklo_epi32(s, s), _mm_unpackhi_epi32(s, s)};
    }
#else
    static SHADER_MATH_INLINE reg from_mask(mreg m) {
        return {{ops::lane_b(m, 0) ? t(~U(0)) : T(0), ops::lane_b(m, 1) ? t(~U(0)) : T(0),
                 ops::lane_b(m, 2) ? t(~U(0)) : T(0), ops::lane_b(m, 3) ? t(~U(0)) : T(0)}};
    }
#endif
};

}  // namespace detail
}  // namespace shader_math
