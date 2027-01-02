// 64-bit IEEE double lanes (4 lanes in 32 bytes), on top of the selected
// backend's shared 32-bit comparison mask (mreg).
// Included exclusively via <shader_math/simd.hpp>; do not include directly.
#pragma once

#if !defined(SHADER_MATH_SIMD_DISPATCH)
#  error "shader-math: include <shader_math/simd.hpp> instead of detail/simd_double.hpp"
#endif

#include <cmath>

#if defined(SHADER_MATH_MSVC_SLP_BUG)
#  pragma float_control(push)
#  pragma float_control(precise, on)
#  pragma float_control(except, on)
#endif

namespace shader_math {
namespace detail {

struct alignas(16) dreg {
    double v[4];
};

struct dops {
    static SHADER_MATH_INLINE dreg zero() { return {{0.0, 0.0, 0.0, 0.0}}; }
    static SHADER_MATH_INLINE dreg splat(double s) { return {{s, s, s, s}}; }
    static SHADER_MATH_INLINE dreg set(double x, double y, double z, double w) {
        return {{x, y, z, w}};
    }
    static SHADER_MATH_INLINE dreg load4(const double* p) { return {{p[0], p[1], p[2], p[3]}}; }
    static SHADER_MATH_INLINE void store4(dreg r, double* p) {
        p[0] = r.v[0];
        p[1] = r.v[1];
        p[2] = r.v[2];
        p[3] = r.v[3];
    }
    static SHADER_MATH_INLINE double lane(dreg r, int i) { return r.v[i]; }
    template <int I>
    static SHADER_MATH_INLINE double lane_c(dreg r) {
        return r.v[I];
    }
    template <int I>
    static SHADER_MATH_INLINE dreg bcast(dreg r) {
        return splat(r.v[I]);
    }

#if defined(SHADER_MATH_ISA_NEON)
    // int_lane::f2int on four lanes: toward zero, NaN is 0, saturated
    template <class T>
    static SHADER_MATH_INLINE ireg to_i32(dreg a) {
        const float64x2_t lo = vld1q_f64(a.v), hi = vld1q_f64(a.v + 2);
        if constexpr (std::is_signed_v<T>)
            return vcombine_s32(vqmovn_s64(vcvtq_s64_f64(lo)), vqmovn_s64(vcvtq_s64_f64(hi)));
        else
            return vreinterpretq_s32_u32(vcombine_u32(vqmovn_u64(vcvtq_u64_f64(lo)), vqmovn_u64(vcvtq_u64_f64(hi))));
    }
#elif defined(SHADER_MATH_ISA_SSE2)
    // int_lane::f2int on four lanes: toward zero, NaN is 0, saturated. Limited
    // to the range first: nothing out of int's range is converted, which a
    // compiler that folds constants would be free to turn into anything.
    template <class T>
    static SHADER_MATH_INLINE ireg to_i32(dreg a) {
        const auto half = [](const double* p) {
            const __m128d v = _mm_loadu_pd(p);
            const __m128d x = _mm_and_pd(v, _mm_cmpord_pd(v, v));
            if constexpr (std::is_signed_v<T>) {
                return _mm_cvttpd_epi32(
                    _mm_min_pd(_mm_max_pd(x, _mm_set1_pd(-2147483648.0)), _mm_set1_pd(2147483647.0)));
            } else {
                // from 2^31 on, after a shift by 2^31 that is taken back in the sign bit
                const __m128d two31 = _mm_set1_pd(2147483648.0);
                const __m128d c = _mm_min_pd(_mm_max_pd(x, _mm_setzero_pd()), _mm_set1_pd(4294967295.0));
                const __m128d big = _mm_cmpge_pd(c, two31);
                const __m128i r = _mm_cvttpd_epi32(_mm_sub_pd(c, _mm_and_pd(big, two31)));
                const __m128i flip = _mm_shuffle_epi32(_mm_castpd_si128(big), _MM_SHUFFLE(3, 3, 2, 0));
                return _mm_xor_si128(r, _mm_and_si128(flip, _mm_set_epi32(0, 0, INT32_MIN, INT32_MIN)));
            }
        };
        return _mm_unpacklo_epi64(half(a.v), half(a.v + 2));
    }
#endif

    static SHADER_MATH_INLINE dreg add(dreg a, dreg b) {
        return {{a.v[0] + b.v[0], a.v[1] + b.v[1], a.v[2] + b.v[2], a.v[3] + b.v[3]}};
    }
    static SHADER_MATH_INLINE dreg sub(dreg a, dreg b) {
        return {{a.v[0] - b.v[0], a.v[1] - b.v[1], a.v[2] - b.v[2], a.v[3] - b.v[3]}};
    }
    static SHADER_MATH_INLINE dreg mul(dreg a, dreg b) {
        return {{a.v[0] * b.v[0], a.v[1] * b.v[1], a.v[2] * b.v[2], a.v[3] * b.v[3]}};
    }
    // Unused lanes of an N < 4 vector divide 0 / 0 by design (their value is
    // unspecified); MSVC's optimizer reports the folded constant as C4723.
#if defined(_MSC_VER)
#  pragma warning(push)
#  pragma warning(disable : 4723)
#endif
    static SHADER_MATH_INLINE dreg div(dreg a, dreg b) {
        return {{a.v[0] / b.v[0], a.v[1] / b.v[1], a.v[2] / b.v[2], a.v[3] / b.v[3]}};
    }
#if defined(_MSC_VER)
#  pragma warning(pop)
#endif
    static SHADER_MATH_INLINE dreg neg(dreg a) { return {{-a.v[0], -a.v[1], -a.v[2], -a.v[3]}}; }
    // a*b + c: one rounding with FMA, two without, like the float backends
    static SHADER_MATH_INLINE dreg fmadd(dreg a, dreg b, dreg c) {
#if defined(SHADER_MATH_ISA_NEON)
        dreg r;
        for (int i = 0; i < 4; i += 2)
            vst1q_f64(r.v + i, vfmaq_f64(vld1q_f64(c.v + i), vld1q_f64(a.v + i), vld1q_f64(b.v + i)));
        return r;
#elif defined(SHADER_MATH_FUSES)
        return fused(a, b, c);
#else
        return add(mul(a, b), c);
#endif
    }
    // a*b + c rounded once on every backend (the mad / fma functions); a call
    // to libm per lane where there is no FMA
    static SHADER_MATH_INLINE dreg fused(dreg a, dreg b, dreg c) {
#if defined(SHADER_MATH_ISA_NEON)
        return fmadd(a, b, c);
#elif defined(SHADER_MATH_ISA_SSE2) && defined(SHADER_MATH_HAS_FMA)
        // the instruction itself: not every compiler inlines std::fma
        dreg r;
        for (int i = 0; i < 4; i += 2)
            _mm_storeu_pd(r.v + i, vex::fmadd(_mm_loadu_pd(a.v + i), _mm_loadu_pd(b.v + i), _mm_loadu_pd(c.v + i)));
        return r;
#else
        return {{std::fma(a.v[0], b.v[0], c.v[0]), std::fma(a.v[1], b.v[1], c.v[1]),
                 std::fma(a.v[2], b.v[2], c.v[2]), std::fma(a.v[3], b.v[3], c.v[3])}};
#endif
    }

#if defined(SHADER_MATH_ISA_SSE2) && (defined(SHADER_MATH_HAS_FMA) || !defined(SHADER_MATH_FUSES))
    // coeff[0] * regs[0] + ... + coeff[K - 1] * regs[K - 1], with the steps and the
    // rounding of mul and fmadd. In registers: between those functions gcc and
    // MSVC write four doubles one by one and read them back in pairs, which stalls.
    template <int K, class V>
    static SHADER_MATH_INLINE dreg combine(const dreg& coeff, const V* regs) {
        dreg r;
#  if defined(SHADER_MATH_HAS_D256)
        vex::d256 acc = vex::d_mul(vex::d_splat(coeff.v[0]), vex::d_load(regs[0].q_.v));
        if constexpr (K > 1) acc = vex::d_fmadd(vex::d_splat(coeff.v[1]), vex::d_load(regs[1].q_.v), acc);
        if constexpr (K > 2) acc = vex::d_fmadd(vex::d_splat(coeff.v[2]), vex::d_load(regs[2].q_.v), acc);
        if constexpr (K > 3) acc = vex::d_fmadd(vex::d_splat(coeff.v[3]), vex::d_load(regs[3].q_.v), acc);
        vex::d_store(r.v, acc);
#  else
        const auto step = [](__m128d a, __m128d b, __m128d c) {
#    if defined(SHADER_MATH_HAS_FMA)
            return vex::fmadd(a, b, c);
#    else
            return _mm_add_pd(_mm_mul_pd(a, b), c);
#    endif
        };
        const __m128d c0 = _mm_set1_pd(coeff.v[0]);
        __m128d lo = _mm_mul_pd(c0, _mm_loadu_pd(regs[0].q_.v)), hi = _mm_mul_pd(c0, _mm_loadu_pd(regs[0].q_.v + 2));
        if constexpr (K > 1) {
            const __m128d c = _mm_set1_pd(coeff.v[1]);
            lo = step(c, _mm_loadu_pd(regs[1].q_.v), lo);
            hi = step(c, _mm_loadu_pd(regs[1].q_.v + 2), hi);
        }
        if constexpr (K > 2) {
            const __m128d c = _mm_set1_pd(coeff.v[2]);
            lo = step(c, _mm_loadu_pd(regs[2].q_.v), lo);
            hi = step(c, _mm_loadu_pd(regs[2].q_.v + 2), hi);
        }
        if constexpr (K > 3) {
            const __m128d c = _mm_set1_pd(coeff.v[3]);
            lo = step(c, _mm_loadu_pd(regs[3].q_.v), lo);
            hi = step(c, _mm_loadu_pd(regs[3].q_.v + 2), hi);
        }
        _mm_storeu_pd(r.v, lo);
        _mm_storeu_pd(r.v + 2, hi);
#  endif
        return r;
    }
#endif

#if defined(SHADER_MATH_ISA_NEON)
    // The sums of the first K lanes of a, b, c and d; four lanes are added in
    // pairs, (x + y) + (z + w). (On x86, compilers do as well from dot.)
    template <int K>
    static SHADER_MATH_INLINE dreg sums(const dreg& a, const dreg& b, const dreg& c, const dreg& d) {
        const auto two = [](const dreg& p, const dreg& q) {
            float64x2_t s = vpaddq_f64(vld1q_f64(p.v), vld1q_f64(q.v));
            if constexpr (K == 3) s = vaddq_f64(s, vzip1q_f64(vld1q_f64(p.v + 2), vld1q_f64(q.v + 2)));
            if constexpr (K == 4) s = vaddq_f64(s, vpaddq_f64(vld1q_f64(p.v + 2), vld1q_f64(q.v + 2)));
            return s;
        };
        dreg r;
        vst1q_f64(r.v, two(a, b));
        vst1q_f64(r.v + 2, two(c, d));
        return r;
    }
#endif

#define SM_DOUBLE_MAP1(name, expr)                                                   \
    static SHADER_MATH_INLINE dreg name(dreg a) {                                    \
        auto f = [](double x) { return expr; };                                      \
        return {{f(a.v[0]), f(a.v[1]), f(a.v[2]), f(a.v[3])}};                       \
    }
    SM_DOUBLE_MAP1(abs, std::fabs(x))
    SM_DOUBLE_MAP1(sqrt, std::sqrt(x))
    SM_DOUBLE_MAP1(rnd_floor, std::floor(x))
    SM_DOUBLE_MAP1(rnd_ceil, std::ceil(x))
    SM_DOUBLE_MAP1(rnd_trunc, std::trunc(x))
    SM_DOUBLE_MAP1(rnd_even, std::nearbyint(x))  // assumes default FE_TONEAREST
#undef SM_DOUBLE_MAP1

    // min / max ignore a NaN operand (IEEE minNum / maxNum), as D3D defines them
    static SHADER_MATH_INLINE double min1(double a, double b) { return b != b ? a : (a < b ? a : b); }
    static SHADER_MATH_INLINE double max1(double a, double b) { return b != b ? a : (a > b ? a : b); }
#if defined(SHADER_MATH_ISA_NEON)
    static SHADER_MATH_INLINE dreg min(dreg a, dreg b) {
        dreg r;
        for (int i = 0; i < 4; i += 2) {
            const float64x2_t x = vld1q_f64(a.v + i), y = vld1q_f64(b.v + i);
            vst1q_f64(r.v + i, vbslq_f64(vorrq_u64(vcltq_f64(x, y), nan_lanes(y)), x, y));
        }
        return r;
    }
    static SHADER_MATH_INLINE dreg max(dreg a, dreg b) {
        dreg r;
        for (int i = 0; i < 4; i += 2) {
            const float64x2_t x = vld1q_f64(a.v + i), y = vld1q_f64(b.v + i);
            vst1q_f64(r.v + i, vbslq_f64(vorrq_u64(vcgtq_f64(x, y), nan_lanes(y)), x, y));
        }
        return r;
    }
    // the lanes that are NaN
    static SHADER_MATH_INLINE uint64x2_t nan_lanes(float64x2_t v) {
        return vreinterpretq_u64_u32(vmvnq_u32(vreinterpretq_u32_u64(vceqq_f64(v, v))));
    }
#elif defined(SHADER_MATH_ISA_SSE2)
    static SHADER_MATH_INLINE dreg min(dreg a, dreg b) {
        dreg r;
        for (int i = 0; i < 4; i += 2) {
            const __m128d x = _mm_loadu_pd(a.v + i), y = _mm_loadu_pd(b.v + i);
            const __m128d m = _mm_or_pd(_mm_cmplt_pd(x, y), _mm_cmpunord_pd(y, y));
            _mm_storeu_pd(r.v + i, _mm_or_pd(_mm_and_pd(m, x), _mm_andnot_pd(m, y)));
        }
        return r;
    }
    static SHADER_MATH_INLINE dreg max(dreg a, dreg b) {
        dreg r;
        for (int i = 0; i < 4; i += 2) {
            const __m128d x = _mm_loadu_pd(a.v + i), y = _mm_loadu_pd(b.v + i);
            const __m128d m = _mm_or_pd(_mm_cmpgt_pd(x, y), _mm_cmpunord_pd(y, y));
            _mm_storeu_pd(r.v + i, _mm_or_pd(_mm_and_pd(m, x), _mm_andnot_pd(m, y)));
        }
        return r;
    }
#else
    static SHADER_MATH_INLINE dreg min(dreg a, dreg b) {
        return {{min1(a.v[0], b.v[0]), min1(a.v[1], b.v[1]), min1(a.v[2], b.v[2]),
                 min1(a.v[3], b.v[3])}};
    }
    static SHADER_MATH_INLINE dreg max(dreg a, dreg b) {
        return {{max1(a.v[0], b.v[0]), max1(a.v[1], b.v[1]), max1(a.v[2], b.v[2]),
                 max1(a.v[3], b.v[3])}};
    }
#endif

    // m ? a : b, per lane
    static SHADER_MATH_INLINE dreg sel(mreg m, dreg a, dreg b) {
#if defined(SHADER_MATH_ISA_SSE2)
        // each lane of the mask (its sign, as lane_b reads it) twice, for a double
        const __m128i s = _mm_srai_epi32(_mm_castps_si128(m), 31);
        const __m128d w[2] = {_mm_castsi128_pd(_mm_unpacklo_epi32(s, s)), _mm_castsi128_pd(_mm_unpackhi_epi32(s, s))};
        dreg r;
        for (int i = 0; i < 2; ++i)
            _mm_storeu_pd(r.v + 2 * i, _mm_or_pd(_mm_and_pd(w[i], _mm_loadu_pd(a.v + 2 * i)),
                                                 _mm_andnot_pd(w[i], _mm_loadu_pd(b.v + 2 * i))));
        return r;
#else
        return {{ops::lane_b(m, 0) ? a.v[0] : b.v[0], ops::lane_b(m, 1) ? a.v[1] : b.v[1],
                 ops::lane_b(m, 2) ? a.v[2] : b.v[2], ops::lane_b(m, 3) ? a.v[3] : b.v[3]}};
#endif
    }

    template <class F>
    static SHADER_MATH_INLINE mreg mask(dreg a, dreg b, F f) {
        float m[4];
        for (int i = 0; i < 4; ++i) m[i] = f(a.v[i], b.v[i]) ? 1.0f : 0.0f;
        return ops::cmp_ne(ops::load4(m), ops::zero());
    }
    static SHADER_MATH_INLINE mreg cmp_eq(dreg a, dreg b) {
        return mask(a, b, [](double x, double y) { return x == y; });
    }
    static SHADER_MATH_INLINE mreg cmp_ne(dreg a, dreg b) {
        return mask(a, b, [](double x, double y) { return x != y; });
    }
    static SHADER_MATH_INLINE mreg cmp_lt(dreg a, dreg b) {
        return mask(a, b, [](double x, double y) { return x < y; });
    }
    static SHADER_MATH_INLINE mreg cmp_le(dreg a, dreg b) {
        return mask(a, b, [](double x, double y) { return x <= y; });
    }
    static SHADER_MATH_INLINE mreg cmp_gt(dreg a, dreg b) {
        return mask(a, b, [](double x, double y) { return x > y; });
    }
    static SHADER_MATH_INLINE mreg cmp_ge(dreg a, dreg b) {
        return mask(a, b, [](double x, double y) { return x >= y; });
    }
};

}  // namespace detail
}  // namespace shader_math

#if defined(SHADER_MATH_MSVC_SLP_BUG)
#  pragma float_control(pop)
#endif
