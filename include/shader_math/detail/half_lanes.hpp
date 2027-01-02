// Four binary16 <-> float conversions at once, the half as the low 16 bits of
// a 32-bit integer lane (packHalf2x16, f32tof16 and their inverses). The same
// bits as half_bits, with the conversion instruction where there is one.
// Included exclusively via <shader_math/simd.hpp>; do not include directly.
#pragma once

#if !defined(SHADER_MATH_SIMD_DISPATCH)
#  error "shader-math: include <shader_math/simd.hpp> instead of detail/half_lanes.hpp"
#endif

#if defined(SHADER_MATH_HAS_F16C)
#  include "x86_vex.hpp"
#endif

namespace shader_math {
namespace detail {

#if defined(SHADER_MATH_ISA_SSE2) && !defined(SHADER_MATH_HAS_F16C)
// Four conversions with integer instructions, the half as the low 16 bits of a
// 32-bit lane: the bits of half_bits, or with KeepNan = false one NaN for all.
template <bool KeepNan>
SHADER_MATH_INLINE __m128 sse2_half_to_float(__m128i h) {
    // The exponent moves by 127 - 15. A subnormal half becomes 2^-14 * (1 + m),
    // and the subtraction of 2^-14 is exact: no subnormal float on the way.
    const __m128i expmant = _mm_and_si128(h, _mm_set1_epi32(0x7FFF));
    const __m128i sign = _mm_slli_epi32(_mm_xor_si128(h, expmant), 16);
    const __m128i small = _mm_cmpgt_epi32(_mm_set1_epi32(0x0400), expmant);
    const __m128i moved = _mm_add_epi32(_mm_slli_epi32(expmant, 13), _mm_set1_epi32(112 << 23));
    const __m128 f = _mm_sub_ps(_mm_castsi128_ps(_mm_add_epi32(moved, _mm_and_si128(small, _mm_set1_epi32(1 << 23)))),
                                _mm_castsi128_ps(_mm_and_si128(small, _mm_set1_epi32(113 << 23))));
    __m128i top = _mm_and_si128(_mm_cmpgt_epi32(expmant, _mm_set1_epi32(0x7BFF)), _mm_set1_epi32(255 << 23));
    if constexpr (KeepNan)  // quiet, as the hardware conversion gives
        top = _mm_or_si128(top, _mm_and_si128(_mm_cmpgt_epi32(expmant, _mm_set1_epi32(0x7C00)), _mm_set1_epi32(1 << 22)));
    return _mm_or_ps(f, _mm_castsi128_ps(_mm_or_si128(sign, top)));
}
// Rounds to nearest even. The sign is the high 17 bits of a lane, or with
// Packed = false bit 15 alone.
template <bool KeepNan, bool Packed = false>
SHADER_MATH_INLINE __m128i sse2_float_to_half(__m128 f) {
    const __m128i bits = _mm_castps_si128(f);
    const __m128i a = _mm_and_si128(bits, _mm_set1_epi32(0x7FFFFFFF));
    // 2^16 and more are infinite, as is a NaN here
    const __m128 c = _mm_min_ps(_mm_castsi128_ps(a), _mm_set1_ps(65536.0f));
    // The exponent e, at least -14 for the subnormal halves. In c + 1.5 * 2^(e+13)
    // the last bit counts as that of the half, and the FPU rounds to it.
    const __m128i e = _mm_max_epi16(_mm_and_si128(_mm_castps_si128(c), _mm_set1_epi32(255 << 23)), _mm_set1_epi32((127 - 14) << 23));
    constexpr int magic = (13 << 23) + (1 << 22);
    const __m128i r = _mm_castps_si128(_mm_add_ps(c, _mm_castsi128_ps(_mm_add_epi32(e, _mm_set1_epi32(magic)))));
    // (e + 14) * 2^10 and the mantissa with its leading 1, which makes the exponent
    // e + 15; a subnormal has no leading 1, a mantissa rounded up to 2^11 carries
    __m128i h = _mm_add_epi32(_mm_sub_epi32(r, e), _mm_srli_epi32(e, 13));
    h = _mm_sub_epi32(h, _mm_set1_epi32(magic + ((127 - 14) << 10)));
    __m128i nan = _mm_set1_epi32(0x0200);
    if constexpr (KeepNan) nan = _mm_or_si128(nan, _mm_and_si128(_mm_srli_epi32(a, 13), _mm_set1_epi32(0x3FF)));
    h = _mm_or_si128(h, _mm_and_si128(_mm_cmpgt_epi32(a, _mm_set1_epi32(255 << 23)), nan));
    const __m128i sign = _mm_xor_si128(bits, a);
    return _mm_or_si128(h, Packed ? _mm_srai_epi32(sign, 16) : _mm_srli_epi32(sign, 16));
}
#endif

struct half_lanes {
#if defined(SHADER_MATH_ISA_NEON) && defined(_MSC_VER) && !defined(__clang__)
    // MSVC's NEON vectors are untyped, so no reinterpret is needed
    static SHADER_MATH_INLINE freg to_f32(ireg h) {
        return vcvt_f32_f16(vmovn_u32(vreinterpretq_u32_s32(h)));
    }
    static SHADER_MATH_INLINE ireg from_f32(freg f) {
        return vreinterpretq_s32_u32(vmovl_u16(vcvt_f16_f32(f)));
    }
#elif defined(SHADER_MATH_ISA_NEON)
    static SHADER_MATH_INLINE freg to_f32(ireg h) {
        return vcvt_f32_f16(vreinterpret_f16_u16(vmovn_u32(vreinterpretq_u32_s32(h))));
    }
    static SHADER_MATH_INLINE ireg from_f32(freg f) {
        return vreinterpretq_s32_u32(vmovl_u16(vreinterpret_u16_f16(vcvt_f16_f32(f))));
    }
#elif defined(SHADER_MATH_HAS_F16C)
    // (a CPU with F16C has SSE4.1)
    static SHADER_MATH_INLINE freg to_f32(ireg h) {
        const __m128i low = _mm_and_si128(h, _mm_set1_epi32(0xFFFF));
        return vex::half_to_float(_mm_packus_epi32(low, low));
    }
    static SHADER_MATH_INLINE ireg from_f32(freg f) {
        return _mm_cvtepu16_epi32(vex::float_to_half<_MM_FROUND_TO_NEAREST_INT>(f));
    }
#elif defined(SHADER_MATH_ISA_SSE2)
    static SHADER_MATH_INLINE freg to_f32(ireg h) {
        return sse2_half_to_float<true>(_mm_and_si128(h, _mm_set1_epi32(0xFFFF)));
    }
    static SHADER_MATH_INLINE ireg from_f32(freg f) { return sse2_float_to_half<true>(f); }
#else
    static SHADER_MATH_INLINE freg to_f32(ireg h) {
        std::uint32_t in[4];
        float out[4];
        uops::store4(h, in);
        for (int i = 0; i < 4; ++i)
            out[i] = half_bits::to_f32(static_cast<unsigned short>(in[i] & 0xFFFFu));
        return ops::load4(out);
    }
    static SHADER_MATH_INLINE ireg from_f32(freg f) {
        float in[4];
        std::uint32_t out[4];
        ops::store4(f, in);
        for (int i = 0; i < 4; ++i) out[i] = half_bits::from_f32(in[i]);
        return uops::load4(out);
    }
#endif
    // f32tof16 as D3D12 computes it (half_to_bits_toward_zero)
    static SHADER_MATH_INLINE ireg from_f32_toward_zero(freg f) {
#if defined(SHADER_MATH_HAS_F16C) && !defined(SHADER_MATH_ISA_NEON)
        const ireg h = _mm_cvtepu16_epi32(vex::float_to_half<_MM_FROUND_TO_ZERO>(f));
#else
        const ireg n = from_f32(f);
        // the mask of the lanes that were rounded up is -1
        const ireg h = iops::add(n, iops::from_mask(ops::cmp_gt(ops::abs(to_f32(n)), ops::abs(f))));
#endif
        return iops::bor(h, iops::band(iops::from_mask(ops::cmp_ne(f, f)), iops::splat(0x3FF)));
    }
};

}  // namespace detail
}  // namespace shader_math
