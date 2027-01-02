// AVX1 + FMA3 helpers: pack two 128-bit rows/columns of a float 4x4 matrix
// product into one YMM register. Everything here is AVX1 (VEX 256-bit float
// ops + vpermilps-immediate); the per-128-lane broadcast needs no AVX2
// (vpermps), because vpermilps applies the same immediate to both
// halves independently. Kernel-internal only: freg stays __m128, no public
// type changes width, 2x2 / 3x3 / non-square products keep the 128-bit path.
// Included exclusively via <shader_math/simd.hpp>; do not include directly.
#pragma once

#if !defined(SHADER_MATH_SIMD_DISPATCH)
#  error "shader-math: include <shader_math/simd.hpp> instead of detail/simd_avx.hpp"
#endif

#include "x86_vex.hpp"

namespace shader_math {
namespace detail {

struct avx2row {
    using dreg = vex::m256;  // [row r | row r+1] (or two columns for GLSL)

    static SHADER_MATH_INLINE dreg zero() { return dreg{}; }
    // pack two 128-bit registers into the low/high halves
    static SHADER_MATH_INLINE dreg pack(freg lo128, freg hi128) {
        return vex::pack(lo128, hi128);
    }
    static SHADER_MATH_INLINE freg lo(dreg v) { return vex::lo(v); }
    static SHADER_MATH_INLINE freg hi(dreg v) { return vex::hi(v); }
    // broadcast one 128-bit register to both halves
    static SHADER_MATH_INLINE dreg bcast128(freg r) {
        return vex::pack(r, r);
    }
    // broadcast lane J within each 128-bit half independently (the scalar
    // differs per packed row, hence per-lane, not cross-lane)
    template <int J>
    static SHADER_MATH_INLINE dreg bcast_per_lane(dreg v) {
        return vex::broadcast_per_half<J>(v);
    }
    static SHADER_MATH_INLINE dreg fmadd(dreg a, dreg b, dreg c) {
        return vex::fmadd(a, b, c);
    }
    static SHADER_MATH_INLINE dreg mul(dreg a, dreg b) { return vex::mul(a, b); }

    // Shared float 4x4 product kernel, two output registers per YMM:
    //   out[j], out[j+1] = sum_K bcast_per_lane<K>(pack(pk[j], pk[j+1]))
    //                            * bcast128(bc[K])
    // HLSL: pk = rows of a, bc = rows of b. GLSL: pk = columns of b,
    // bc = columns of a (the transpose symmetry swaps the roles). Same
    // operation sequence and rounding as the 128-bit fmadd path, so results
    // are bit-identical.
    // V is fvec<4> passed as a template parameter: this header is included
    // (via simd.hpp) before vector.hpp defines fvec, so the register arrays
    // of both matrix types can be handed over directly without a copy at the
    // call sites.
    template <class V>
    static SHADER_MATH_INLINE void mul4x4(const V* pk, const V* bc, V* out) {
        // written out: MSVC keeps a loop, and with it both matrices in memory
        const dreg b0 = bcast128(bc[0].q_), b1 = bcast128(bc[1].q_);
        const dreg b2 = bcast128(bc[2].q_), b3 = bcast128(bc[3].q_);
        const dreg p = pack(pk[0].q_, pk[1].q_), q = pack(pk[2].q_, pk[3].q_);
        dreg r = mul(bcast_per_lane<0>(p), b0), s = mul(bcast_per_lane<0>(q), b0);
        r = fmadd(bcast_per_lane<1>(p), b1, r);
        s = fmadd(bcast_per_lane<1>(q), b1, s);
        r = fmadd(bcast_per_lane<2>(p), b2, r);
        s = fmadd(bcast_per_lane<2>(q), b2, s);
        r = fmadd(bcast_per_lane<3>(p), b3, r);
        s = fmadd(bcast_per_lane<3>(q), b3, s);
        out[0] = V(lo(r));
        out[1] = V(hi(r));
        out[2] = V(lo(s));
        out[3] = V(hi(s));
    }
};

}  // namespace detail
}  // namespace shader_math
