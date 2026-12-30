// Backend interface contracts.
//
// Every per-ISA implementation file (detail/simd_{neon,sse2,scalar}.hpp and
// detail/simd_fp16_{neon,promote}.hpp) must satisfy these concepts; the
// contract lives HERE, not implicitly copied across the implementations.
// simd.hpp static_asserts the selected backend against them right after
// inclusion, so a signature drift in any impl fails to compile even if no
// test happens to call the drifted function.
// Included exclusively via <shader_math/simd.hpp>; do not include directly.
#pragma once

#if !defined(SHADER_MATH_SIMD_DISPATCH)
#  error "shader-math: include <shader_math/simd.hpp> instead of detail/simd_concepts.hpp"
#endif

#include <concepts>

namespace shader_math {
namespace detail {

// Full 4-wide float backend: arithmetic, comparisons producing Mask, mask
// logic, and mask reductions.
template <class Ops, class Reg, class Mask, class T>
concept SimdFloatOps = requires(Reg r, Mask m, const T* cp, T* p, T s, int i, bool b) {
    { Ops::zero() } -> std::same_as<Reg>;
    { Ops::splat(s) } -> std::same_as<Reg>;
    { Ops::set(s, s, s, s) } -> std::same_as<Reg>;
    { Ops::load4(cp) } -> std::same_as<Reg>;
    { Ops::store4(r, p) } -> std::same_as<void>;
    { Ops::lane(r, i) } -> std::same_as<T>;
    { Ops::template lane_c<0>(r) } -> std::same_as<T>;
    { Ops::template bcast<0>(r) } -> std::same_as<Reg>;

    // lane moves that SSE2 and NEON each do in one instruction:
    // cat_lo (a0 a1 b0 b1), cat_hi (a2 a3 b2 b3), even (a0 a2 b0 b2),
    // odd (a1 a3 b1 b3), swap_pairs (a1 a0 a3 a2), swap_halves (a2 a3 a0 a1);
    // yzx (a1 a2 a0 and any lane 3) in one or two
    { Ops::cat_lo(r, r) } -> std::same_as<Reg>;
    { Ops::cat_hi(r, r) } -> std::same_as<Reg>;
    { Ops::even(r, r) } -> std::same_as<Reg>;
    { Ops::odd(r, r) } -> std::same_as<Reg>;
    { Ops::swap_pairs(r) } -> std::same_as<Reg>;
    { Ops::swap_halves(r) } -> std::same_as<Reg>;
    { Ops::yzx(r) } -> std::same_as<Reg>;

    { Ops::add(r, r) } -> std::same_as<Reg>;
    { Ops::sub(r, r) } -> std::same_as<Reg>;
    { Ops::mul(r, r) } -> std::same_as<Reg>;
    { Ops::div(r, r) } -> std::same_as<Reg>;
    { Ops::neg(r) } -> std::same_as<Reg>;
    { Ops::fmadd(r, r, r) } -> std::same_as<Reg>;
    { Ops::fnmadd(r, r, r) } -> std::same_as<Reg>;

    { Ops::abs(r) } -> std::same_as<Reg>;
    { Ops::min(r, r) } -> std::same_as<Reg>;
    { Ops::max(r, r) } -> std::same_as<Reg>;
    { Ops::sqrt(r) } -> std::same_as<Reg>;
    { Ops::rnd_floor(r) } -> std::same_as<Reg>;
    { Ops::rnd_ceil(r) } -> std::same_as<Reg>;
    { Ops::rnd_trunc(r) } -> std::same_as<Reg>;
    { Ops::rnd_even(r) } -> std::same_as<Reg>;
    { Ops::sel(m, r, r) } -> std::same_as<Reg>;

    { Ops::cmp_eq(r, r) } -> std::same_as<Mask>;
    { Ops::cmp_ne(r, r) } -> std::same_as<Mask>;
    { Ops::cmp_lt(r, r) } -> std::same_as<Mask>;
    { Ops::cmp_le(r, r) } -> std::same_as<Mask>;
    { Ops::cmp_gt(r, r) } -> std::same_as<Mask>;
    { Ops::cmp_ge(r, r) } -> std::same_as<Mask>;

    { Ops::m_and(m, m) } -> std::same_as<Mask>;
    { Ops::m_or(m, m) } -> std::same_as<Mask>;
    { Ops::m_xor(m, m) } -> std::same_as<Mask>;
    { Ops::m_not(m) } -> std::same_as<Mask>;

    { Ops::lane_b(m, i) } -> std::same_as<bool>;
    { Ops::all_n(m, i) } -> std::same_as<bool>;
    { Ops::any_n(m, i) } -> std::same_as<bool>;
};

// Half backend: same arithmetic surface; comparisons produce the SHARED
// 32-bit float mask (Mask = mreg, exact after widening to f32), and sel
// consumes that shared mask. No mask logic or reductions of its own --
// bvec keeps using the float ops.
template <class Ops, class Reg, class Mask, class T>
concept SimdHalfOps = requires(Reg r, Mask m, const T* cp, T* p, T s, int i) {
    { Ops::zero() } -> std::same_as<Reg>;
    { Ops::splat(s) } -> std::same_as<Reg>;
    { Ops::set(s, s, s, s) } -> std::same_as<Reg>;
    { Ops::load4(cp) } -> std::same_as<Reg>;
    { Ops::store4(r, p) } -> std::same_as<void>;
    { Ops::lane(r, i) } -> std::same_as<T>;
    { Ops::template lane_c<0>(r) } -> std::same_as<T>;
    { Ops::template bcast<0>(r) } -> std::same_as<Reg>;

    { Ops::add(r, r) } -> std::same_as<Reg>;
    { Ops::sub(r, r) } -> std::same_as<Reg>;
    { Ops::mul(r, r) } -> std::same_as<Reg>;
    { Ops::div(r, r) } -> std::same_as<Reg>;
    { Ops::neg(r) } -> std::same_as<Reg>;
    { Ops::fmadd(r, r, r) } -> std::same_as<Reg>;

    { Ops::abs(r) } -> std::same_as<Reg>;
    { Ops::min(r, r) } -> std::same_as<Reg>;
    { Ops::max(r, r) } -> std::same_as<Reg>;
    { Ops::sqrt(r) } -> std::same_as<Reg>;
    { Ops::rnd_floor(r) } -> std::same_as<Reg>;
    { Ops::rnd_ceil(r) } -> std::same_as<Reg>;
    { Ops::rnd_trunc(r) } -> std::same_as<Reg>;
    { Ops::rnd_even(r) } -> std::same_as<Reg>;
    { Ops::sel(m, r, r) } -> std::same_as<Reg>;

    { Ops::cmp_eq(r, r) } -> std::same_as<Mask>;
    { Ops::cmp_ne(r, r) } -> std::same_as<Mask>;
    { Ops::cmp_lt(r, r) } -> std::same_as<Mask>;
    { Ops::cmp_le(r, r) } -> std::same_as<Mask>;
    { Ops::cmp_gt(r, r) } -> std::same_as<Mask>;
    { Ops::cmp_ge(r, r) } -> std::same_as<Mask>;
};

// Integer lanes of any width: wrapping arithmetic, division and shifts with
// defined results for every input (detail/int_lane.hpp), comparisons
// producing the shared float Mask, and value conversions to and from the
// float register FReg. SimdIntOps (the 32-bit backend, signed and unsigned
// sharing Reg) adds the bit reinterpretation.
template <class Ops, class Reg, class Mask, class FReg, class T>
concept SimdIntLaneOps = requires(Reg r, Mask m, FReg f, const T* cp, T* p, T s, int i) {
    { Ops::zero() } -> std::same_as<Reg>;
    { Ops::splat(s) } -> std::same_as<Reg>;
    { Ops::set(s, s, s, s) } -> std::same_as<Reg>;
    { Ops::load4(cp) } -> std::same_as<Reg>;
    { Ops::store4(r, p) } -> std::same_as<void>;
    { Ops::lane(r, i) } -> std::same_as<T>;
    { Ops::template lane_c<0>(r) } -> std::same_as<T>;
    { Ops::template bcast<0>(r) } -> std::same_as<Reg>;

    { Ops::add(r, r) } -> std::same_as<Reg>;
    { Ops::sub(r, r) } -> std::same_as<Reg>;
    { Ops::mul(r, r) } -> std::same_as<Reg>;
    { Ops::div(r, r) } -> std::same_as<Reg>;
    { Ops::rem(r, r) } -> std::same_as<Reg>;
    { Ops::neg(r) } -> std::same_as<Reg>;
    { Ops::band(r, r) } -> std::same_as<Reg>;
    { Ops::bor(r, r) } -> std::same_as<Reg>;
    { Ops::bxor(r, r) } -> std::same_as<Reg>;
    { Ops::bnot(r) } -> std::same_as<Reg>;
    { Ops::shl(r, r) } -> std::same_as<Reg>;
    { Ops::shr(r, r) } -> std::same_as<Reg>;

    { Ops::abs(r) } -> std::same_as<Reg>;
    { Ops::min(r, r) } -> std::same_as<Reg>;
    { Ops::max(r, r) } -> std::same_as<Reg>;
    { Ops::sel(m, r, r) } -> std::same_as<Reg>;

    { Ops::cmp_eq(r, r) } -> std::same_as<Mask>;
    { Ops::cmp_ne(r, r) } -> std::same_as<Mask>;
    { Ops::cmp_lt(r, r) } -> std::same_as<Mask>;
    { Ops::cmp_le(r, r) } -> std::same_as<Mask>;
    { Ops::cmp_gt(r, r) } -> std::same_as<Mask>;
    { Ops::cmp_ge(r, r) } -> std::same_as<Mask>;

    { Ops::to_f32(r) } -> std::same_as<FReg>;
    { Ops::from_f32(f) } -> std::same_as<Reg>;
    { Ops::from_mask(m) } -> std::same_as<Reg>;
};
template <class Ops, class Reg, class Mask, class FReg, class T>
concept SimdIntOps = SimdIntLaneOps<Ops, Reg, Mask, FReg, T> && requires(Reg r, FReg f) {
    { Ops::bits_to_f32(r) } -> std::same_as<FReg>;
    { Ops::bits_from_f32(f) } -> std::same_as<Reg>;
};

}  // namespace detail
}  // namespace shader_math
