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
