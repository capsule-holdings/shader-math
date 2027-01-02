// Scalar reference backend: 4-wide freg/mreg/ops without intrinsics
// (RISC-V and anything without NEON/SSE2, or SHADER_MATH_FORCE_SCALAR).
// Included exclusively via <shader_math/simd.hpp>; do not include directly.
#pragma once

#if !defined(SHADER_MATH_SIMD_DISPATCH)
#  error "shader-math: include <shader_math/simd.hpp> instead of detail/simd_scalar.hpp"
#endif

#include <cmath>
#include <cstdint>
#include <cstring>
#include <type_traits>

#if defined(SHADER_MATH_MSVC_SLP_BUG)
#  pragma float_control(push)
#  pragma float_control(precise, on)
#  pragma float_control(except, on)
#endif

namespace shader_math {
namespace detail {

// Hides from the optimizer where a value comes from. Compilers rewrite the
// lanes of this backend by rules that do not hold for them:
// - gcc vectorizes them, and then x == (x ^ c) turns into c == 0 for floats
//   too (simd_sse2.hpp, neg);
// - gcc 14 takes a negation that is cut to 16 bits for one of shorts, which
//   cannot overflow;
// - MSVC for ARM64 gets (x & c) < x wrong (after_and).
template <class T>
SHADER_MATH_INLINE T after_and(T x) {
#if defined(_MSC_VER) && !defined(__clang__) && defined(_M_ARM64)
    volatile T hidden = x;
    return hidden;
#else
    return x;
#endif
}

struct alignas(16) freg {
    float f[4];
};
struct alignas(16) mreg {
    unsigned m[4];
};

struct ops {
    static SHADER_MATH_INLINE freg zero() { return {{0.0f, 0.0f, 0.0f, 0.0f}}; }
    static SHADER_MATH_INLINE freg splat(float s) { return {{s, s, s, s}}; }
    static SHADER_MATH_INLINE freg set(float x, float y, float z, float w) {
        return {{x, y, z, w}};
    }
    static SHADER_MATH_INLINE freg load4(const float* p) { return {{p[0], p[1], p[2], p[3]}}; }
    static SHADER_MATH_INLINE void store4(freg v, float* p) {
        p[0] = v.f[0];
        p[1] = v.f[1];
        p[2] = v.f[2];
        p[3] = v.f[3];
    }
    static SHADER_MATH_INLINE float lane(freg v, int i) { return v.f[i]; }
    template <int I>
    static SHADER_MATH_INLINE float lane_c(freg v) { return v.f[I]; }
    template <int I>
    static SHADER_MATH_INLINE freg bcast(freg v) { return splat(v.f[I]); }

    static SHADER_MATH_INLINE freg cat_lo(freg a, freg b) {
        return {{a.f[0], a.f[1], b.f[0], b.f[1]}};
    }
    static SHADER_MATH_INLINE freg cat_hi(freg a, freg b) {
        return {{a.f[2], a.f[3], b.f[2], b.f[3]}};
    }
    static SHADER_MATH_INLINE freg even(freg a, freg b) {
        return {{a.f[0], a.f[2], b.f[0], b.f[2]}};
    }
    static SHADER_MATH_INLINE freg odd(freg a, freg b) {
        return {{a.f[1], a.f[3], b.f[1], b.f[3]}};
    }
    static SHADER_MATH_INLINE freg swap_pairs(freg a) {
        return {{a.f[1], a.f[0], a.f[3], a.f[2]}};
    }
    static SHADER_MATH_INLINE freg swap_halves(freg a) {
        return {{a.f[2], a.f[3], a.f[0], a.f[1]}};
    }
    static SHADER_MATH_INLINE freg yzx(freg a) { return {{a.f[1], a.f[2], a.f[0], a.f[3]}}; }

    static SHADER_MATH_INLINE freg add(freg a, freg b) {
        return {{a.f[0] + b.f[0], a.f[1] + b.f[1], a.f[2] + b.f[2], a.f[3] + b.f[3]}};
    }
    static SHADER_MATH_INLINE freg sub(freg a, freg b) {
        return {{a.f[0] - b.f[0], a.f[1] - b.f[1], a.f[2] - b.f[2], a.f[3] - b.f[3]}};
    }
    static SHADER_MATH_INLINE freg mul(freg a, freg b) {
        return {{a.f[0] * b.f[0], a.f[1] * b.f[1], a.f[2] * b.f[2], a.f[3] * b.f[3]}};
    }
    // Unused lanes of an N < 4 vector divide 0 / 0 by design (their value is
    // unspecified); MSVC's optimizer reports the folded constant as C4723.
#if defined(_MSC_VER)
#  pragma warning(push)
#  pragma warning(disable : 4723)
#endif
    static SHADER_MATH_INLINE freg div(freg a, freg b) {
        return {{a.f[0] / b.f[0], a.f[1] / b.f[1], a.f[2] / b.f[2], a.f[3] / b.f[3]}};
    }
#if defined(_MSC_VER)
#  pragma warning(pop)
#endif
    static SHADER_MATH_INLINE freg neg(freg a) { return {{-a.f[0], -a.f[1], -a.f[2], -a.f[3]}}; }
    // a*b + c: rounded once where the target has the instruction, like the
    // SIMD backend there
    static SHADER_MATH_INLINE freg fmadd(freg a, freg b, freg c) {
#if defined(SHADER_MATH_FUSES)
        return {{std::fma(a.f[0], b.f[0], c.f[0]), std::fma(a.f[1], b.f[1], c.f[1]),
                 std::fma(a.f[2], b.f[2], c.f[2]), std::fma(a.f[3], b.f[3], c.f[3])}};
#else
        return {{a.f[0] * b.f[0] + c.f[0], a.f[1] * b.f[1] + c.f[1], a.f[2] * b.f[2] + c.f[2],
                 a.f[3] * b.f[3] + c.f[3]}};
#endif
    }
    // c - a*b
    static SHADER_MATH_INLINE freg fnmadd(freg a, freg b, freg c) {
#if defined(SHADER_MATH_FUSES)
        return {{std::fma(-a.f[0], b.f[0], c.f[0]), std::fma(-a.f[1], b.f[1], c.f[1]),
                 std::fma(-a.f[2], b.f[2], c.f[2]), std::fma(-a.f[3], b.f[3], c.f[3])}};
#else
        return {{c.f[0] - a.f[0] * b.f[0], c.f[1] - a.f[1] * b.f[1], c.f[2] - a.f[2] * b.f[2],
                 c.f[3] - a.f[3] * b.f[3]}};
#endif
    }

#define SHADER_MATH_SCALAR_MAP1(name, expr)                                          \
    static SHADER_MATH_INLINE freg name(freg a) {                                    \
        auto f = [](float x) { return expr; };                                       \
        return {{f(a.f[0]), f(a.f[1]), f(a.f[2]), f(a.f[3])}};                       \
    }
    SHADER_MATH_SCALAR_MAP1(abs, std::fabs(x))
    SHADER_MATH_SCALAR_MAP1(sqrt, std::sqrt(x))
    SHADER_MATH_SCALAR_MAP1(rnd_floor, std::floor(x))
    SHADER_MATH_SCALAR_MAP1(rnd_ceil, std::ceil(x))
    SHADER_MATH_SCALAR_MAP1(rnd_trunc, std::trunc(x))
    SHADER_MATH_SCALAR_MAP1(rnd_even, std::nearbyint(x))  // assumes default FE_TONEAREST
#undef SHADER_MATH_SCALAR_MAP1

    // min / max ignore a NaN operand (IEEE minNum / maxNum), as D3D defines them
    static SHADER_MATH_INLINE float min1(float a, float b) { return b != b ? a : (a < b ? a : b); }
    static SHADER_MATH_INLINE float max1(float a, float b) { return b != b ? a : (a > b ? a : b); }
    static SHADER_MATH_INLINE freg min(freg a, freg b) {
        return {{min1(a.f[0], b.f[0]), min1(a.f[1], b.f[1]), min1(a.f[2], b.f[2]),
                 min1(a.f[3], b.f[3])}};
    }
    static SHADER_MATH_INLINE freg max(freg a, freg b) {
        return {{max1(a.f[0], b.f[0]), max1(a.f[1], b.f[1]), max1(a.f[2], b.f[2]),
                 max1(a.f[3], b.f[3])}};
    }

    // m ? a : b, per lane
    static SHADER_MATH_INLINE freg sel(mreg m, freg a, freg b) {
        return {{m.m[0] ? a.f[0] : b.f[0], m.m[1] ? a.f[1] : b.f[1],
                 m.m[2] ? a.f[2] : b.f[2], m.m[3] ? a.f[3] : b.f[3]}};
    }

#define SHADER_MATH_SCALAR_CMP(name, op)                                             \
    static SHADER_MATH_INLINE mreg name(freg a, freg b) {                            \
        return {{a.f[0] op b.f[0] ? 0xFFFFFFFFu : 0u, a.f[1] op b.f[1] ? 0xFFFFFFFFu : 0u, \
                 a.f[2] op b.f[2] ? 0xFFFFFFFFu : 0u, a.f[3] op b.f[3] ? 0xFFFFFFFFu : 0u}}; \
    }
    SHADER_MATH_SCALAR_CMP(cmp_eq, ==)
    SHADER_MATH_SCALAR_CMP(cmp_ne, !=)
    SHADER_MATH_SCALAR_CMP(cmp_lt, <)
    SHADER_MATH_SCALAR_CMP(cmp_le, <=)
    SHADER_MATH_SCALAR_CMP(cmp_gt, >)
    SHADER_MATH_SCALAR_CMP(cmp_ge, >=)
#undef SHADER_MATH_SCALAR_CMP

    static SHADER_MATH_INLINE mreg m_and(mreg a, mreg b) {
        return {{a.m[0] & b.m[0], a.m[1] & b.m[1], a.m[2] & b.m[2], a.m[3] & b.m[3]}};
    }
    static SHADER_MATH_INLINE mreg m_or(mreg a, mreg b) {
        return {{a.m[0] | b.m[0], a.m[1] | b.m[1], a.m[2] | b.m[2], a.m[3] | b.m[3]}};
    }
    static SHADER_MATH_INLINE mreg m_xor(mreg a, mreg b) {
        return {{a.m[0] ^ b.m[0], a.m[1] ^ b.m[1], a.m[2] ^ b.m[2], a.m[3] ^ b.m[3]}};
    }
    static SHADER_MATH_INLINE mreg m_not(mreg a) {
        return {{~a.m[0], ~a.m[1], ~a.m[2], ~a.m[3]}};
    }

    static SHADER_MATH_INLINE bool lane_b(mreg m, int i) { return m.m[i] != 0u; }
    static SHADER_MATH_INLINE bool all_n(mreg m, int n) {
        for (int i = 0; i < n; ++i)
            if (m.m[i] == 0u) return false;
        return true;
    }
    static SHADER_MATH_INLINE bool any_n(mreg m, int n) {
        for (int i = 0; i < n; ++i)
            if (m.m[i] != 0u) return true;
        return false;
    }
};

// 32-bit integer lanes, signed (iops) or unsigned (uops), in one register
// type. Lanes are stored unsigned: + - * wrap without signed overflow.
struct alignas(16) ireg {
    std::uint32_t u[4];
};

template <bool Signed>
struct int_ops {
    using T = std::conditional_t<Signed, std::int32_t, std::uint32_t>;

    static SHADER_MATH_INLINE ireg zero() { return {{0u, 0u, 0u, 0u}}; }
    static SHADER_MATH_INLINE ireg splat(T s) {
        const auto v = static_cast<std::uint32_t>(s);
        return {{v, v, v, v}};
    }
    static SHADER_MATH_INLINE ireg set(T x, T y, T z, T w) {
        return {{static_cast<std::uint32_t>(x), static_cast<std::uint32_t>(y),
                 static_cast<std::uint32_t>(z), static_cast<std::uint32_t>(w)}};
    }
    static SHADER_MATH_INLINE ireg load4(const T* p) { return set(p[0], p[1], p[2], p[3]); }
    static SHADER_MATH_INLINE void store4(ireg v, T* p) {
        p[0] = static_cast<T>(v.u[0]);
        p[1] = static_cast<T>(v.u[1]);
        p[2] = static_cast<T>(v.u[2]);
        p[3] = static_cast<T>(v.u[3]);
    }
    static SHADER_MATH_INLINE T lane(ireg v, int i) { return static_cast<T>(v.u[i]); }
    template <int I>
    static SHADER_MATH_INLINE T lane_c(ireg v) {
        return static_cast<T>(v.u[I]);
    }
    template <int I>
    static SHADER_MATH_INLINE ireg bcast(ireg v) {
        return {{v.u[I], v.u[I], v.u[I], v.u[I]}};
    }

#define SM_SCALAR_IMAP2(name, expr)                                                     \
    static SHADER_MATH_INLINE ireg name(ireg a, ireg b) {                               \
        auto f = [](std::uint32_t x, std::uint32_t y) -> std::uint32_t { return expr; }; \
        return {{f(a.u[0], b.u[0]), f(a.u[1], b.u[1]), f(a.u[2], b.u[2]),               \
                 f(a.u[3], b.u[3])}};                                                   \
    }
    SM_SCALAR_IMAP2(add, x + y)
    SM_SCALAR_IMAP2(sub, x - y)
    SM_SCALAR_IMAP2(mul, x * y)
    SM_SCALAR_IMAP2(band, after_and(x & y))
    SM_SCALAR_IMAP2(bor, x | y)
    SM_SCALAR_IMAP2(bxor, x ^ y)
    SM_SCALAR_IMAP2(shl, int_lane::shl(x, y))
    SM_SCALAR_IMAP2(div, Signed ? static_cast<std::uint32_t>(int_lane::sdiv(
                                      static_cast<std::int32_t>(x), static_cast<std::int32_t>(y)))
                                : int_lane::udiv(x, y))
    SM_SCALAR_IMAP2(rem, Signed ? static_cast<std::uint32_t>(int_lane::srem(
                                      static_cast<std::int32_t>(x), static_cast<std::int32_t>(y)))
                                : int_lane::urem(x, y))
    SM_SCALAR_IMAP2(shr, Signed ? static_cast<std::uint32_t>(
                                      int_lane::shr_s(static_cast<std::int32_t>(x), y))
                                : int_lane::shr_u(x, y))
    SM_SCALAR_IMAP2(min, static_cast<T>(x) < static_cast<T>(y) ? x : y)
    SM_SCALAR_IMAP2(max, static_cast<T>(x) > static_cast<T>(y) ? x : y)
#undef SM_SCALAR_IMAP2

    static SHADER_MATH_INLINE ireg neg(ireg a) {
        return {{0u - a.u[0], 0u - a.u[1], 0u - a.u[2], 0u - a.u[3]}};
    }
    static SHADER_MATH_INLINE ireg bnot(ireg a) { return {{~a.u[0], ~a.u[1], ~a.u[2], ~a.u[3]}}; }
    // abs(INT_MIN) wraps to INT_MIN; unsigned lanes are returned unchanged
    static SHADER_MATH_INLINE ireg abs(ireg a) {
        if constexpr (Signed) {
            auto f = [](std::uint32_t x) { return x >> 31 ? 0u - x : x; };
            return {{f(a.u[0]), f(a.u[1]), f(a.u[2]), f(a.u[3])}};
        } else {
            return a;
        }
    }

    // m ? a : b, per lane
    static SHADER_MATH_INLINE ireg sel(mreg m, ireg a, ireg b) {
        return {{m.m[0] ? a.u[0] : b.u[0], m.m[1] ? a.u[1] : b.u[1], m.m[2] ? a.u[2] : b.u[2],
                 m.m[3] ? a.u[3] : b.u[3]}};
    }

#define SM_SCALAR_ICMP(name, op)                                                         \
    static SHADER_MATH_INLINE mreg name(ireg a, ireg b) {                                \
        auto f = [](std::uint32_t x, std::uint32_t y) {                                  \
            return static_cast<T>(x) op static_cast<T>(y) ? 0xFFFFFFFFu : 0u;           \
        };                                                                               \
        return {{f(a.u[0], b.u[0]), f(a.u[1], b.u[1]), f(a.u[2], b.u[2]), f(a.u[3], b.u[3])}}; \
    }
    SM_SCALAR_ICMP(cmp_eq, ==)
    SM_SCALAR_ICMP(cmp_ne, !=)
    SM_SCALAR_ICMP(cmp_lt, <)
    SM_SCALAR_ICMP(cmp_le, <=)
    SM_SCALAR_ICMP(cmp_gt, >)
    SM_SCALAR_ICMP(cmp_ge, >=)
#undef SM_SCALAR_ICMP

    // value conversions (rounding to nearest; the reverse truncates, see
    // int_lane::f2i / f2u for NaN and out-of-range inputs)
    static SHADER_MATH_INLINE freg to_f32(ireg a) {
        auto f = [](std::uint32_t x) { return static_cast<float>(static_cast<T>(x)); };
        return {{f(a.u[0]), f(a.u[1]), f(a.u[2]), f(a.u[3])}};
    }
    static SHADER_MATH_INLINE ireg from_f32(freg v) {
        auto f = [](float x) {
            if constexpr (Signed)
                return static_cast<std::uint32_t>(int_lane::f2i(x));
            else
                return int_lane::f2u(x);
        };
        return {{f(v.f[0]), f(v.f[1]), f(v.f[2]), f(v.f[3])}};
    }
    // bit reinterpretation (asfloat / asint, floatBitsToInt ...)
    static SHADER_MATH_INLINE freg bits_to_f32(ireg a) {
        freg r;
        std::memcpy(&r, &a, sizeof(r));
        for (float& f : r.f) opaque(f);
        return r;
    }
    static SHADER_MATH_INLINE ireg bits_from_f32(freg v) {
        ireg r;
        std::memcpy(&r, &v, sizeof(r));
        return r;
    }
    // a comparison mask as lanes of all bits set / zero
    static SHADER_MATH_INLINE ireg from_mask(mreg m) { return {{m.m[0], m.m[1], m.m[2], m.m[3]}}; }
};
using iops = int_ops<true>;
using uops = int_ops<false>;

}  // namespace detail
}  // namespace shader_math

#if defined(SHADER_MATH_MSVC_SLP_BUG)
#  pragma float_control(pop)
#endif
