// 4-wide SIMD abstraction: NEON / SSE2 / scalar.
// All higher-level algorithms are written once against `ops`; this file only
// dispatches to the per-ISA implementation selected by config.hpp. Intrinsics
// live in the detail/simd_*.hpp implementation files, and the interface every
// implementation must provide is the concepts in detail/simd_concepts.hpp
// (statically checked below).
#pragma once

#include "config.hpp"

#define SHADER_MATH_SIMD_DISPATCH 1

#include "detail/simd_concepts.hpp"
#include "detail/int_lane.hpp"
#include "detail/half_bits.hpp"

#if defined(SHADER_MATH_ISA_NEON)
#  include "detail/simd_neon.hpp"
#elif defined(SHADER_MATH_ISA_SSE2)
#  include "detail/simd_sse2.hpp"
#else
#  include "detail/simd_scalar.hpp"
#endif
#include "detail/half_lanes.hpp"

// AVX1+FMA3 two-row packing for the float 4x4 matrix product. Kernel-internal
// only: freg stays __m128 and no public type changes width.
#if defined(SHADER_MATH_ISA_SSE2) && defined(SHADER_MATH_HAS_FMA) && defined(SHADER_MATH_HAS_AVX)
#  include "detail/simd_avx.hpp"
#  define SHADER_MATH_HAS_AVX_2ROW 1
#endif

// Half (binary16) layer: scalar type + 4-wide hreg/hops. Native 16-bit lanes
// only on ARM FEAT_FP16; everywhere else lanes are widened to f32.
#if defined(SHADER_MATH_HAS_HALF)
#  include "detail/half_type.hpp"
#  if defined(SHADER_MATH_HAS_FP16)
#    include "detail/simd_fp16_neon.hpp"
#  else
#    include "detail/simd_fp16_promote.hpp"
#  endif
#endif

// 16- and 64-bit integer lanes, on the selected backend's 32-bit and float ops
#include "detail/simd_int_widths.hpp"
// 64-bit IEEE double lanes, sharing the backend's 32-bit comparison mask
#include "detail/simd_double.hpp"
// sin, exp, pow and the like on the float lanes; the scalar backend calls libm
#if !defined(SHADER_MATH_ISA_SCALAR)
#  include "detail/simd_math.hpp"
#  define SHADER_MATH_HAS_SIMD_MATH 1
#  if defined(SHADER_MATH_HAS_HALF) && !defined(_M_FP_FAST)  // (each step has to round as written)
#    include "detail/half_math.hpp"
#    define SHADER_MATH_HAS_HALF_MATH 1
#  endif
#endif

// Contract check: the selected backend must satisfy the full interface,
// whether or not every function is currently used somewhere.
// GCC/Clang attach __vector_size__ to __m128 / float32x4_t; passing them as
// template arguments is still correct but trips -Wignored-attributes.
#if defined(__GNUC__)
#  pragma GCC diagnostic push
#  pragma GCC diagnostic ignored "-Wignored-attributes"
#endif
namespace shader_math {
namespace detail {
static_assert(SimdFloatOps<ops, freg, mreg, float>,
              "shader-math: the selected float backend does not satisfy SimdFloatOps");
static_assert(SimdIntOps<iops, ireg, mreg, freg, std::int32_t>,
              "shader-math: the selected int backend does not satisfy SimdIntOps");
static_assert(SimdIntOps<uops, ireg, mreg, freg, std::uint32_t>,
              "shader-math: the selected uint backend does not satisfy SimdIntOps");
static_assert(SimdIntLaneOps<narrow_ops<std::int16_t>, nreg<std::int16_t>, mreg, freg, std::int16_t> &&
              SimdIntLaneOps<narrow_ops<std::uint16_t>, nreg<std::uint16_t>, mreg, freg, std::uint16_t>);
static_assert(SimdIntLaneOps<wide_ops<std::int64_t>, wreg<std::int64_t>, mreg, freg, std::int64_t> &&
              SimdIntLaneOps<wide_ops<std::uint64_t>, wreg<std::uint64_t>, mreg, freg, std::uint64_t>);
static_assert(SimdHalfOps<dops, dreg, mreg, double>,
              "shader-math: the double backend does not satisfy SimdHalfOps");
#if defined(SHADER_MATH_HAS_HALF)
static_assert(SimdHalfOps<hops, hreg, mreg, half_t>,
              "shader-math: the selected half backend does not satisfy SimdHalfOps");
#endif
}  // namespace detail
}  // namespace shader_math
#if defined(__GNUC__)
#  pragma GCC diagnostic pop
#endif

#undef SHADER_MATH_SIMD_DISPATCH
