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

#if defined(SHADER_MATH_HAS_D256) && defined(__GNUC__) && !defined(__clang__)
// gcc copies an array of four doubles through the stack; a vector stays in a
// register. Aligned to 16 bytes like the array, for the same layout everywhere.
struct alignas(16) dreg {
    typedef double lanes __attribute__((__vector_size__(32), __aligned__(16), __may_alias__));
    lanes v;
};
#else
struct alignas(16) dreg {
    double v[4];
};
#endif
SHADER_MATH_INLINE const double* data(const dreg& r) { return reinterpret_cast<const double*>(&r); }

// SHADER_MATH_DOUBLE_PACK: the operations work on whole registers. Not where MSVC
// loses lanes: 19.52 drops the low 32 bits of one in max(x, y), min, modf and
// asdouble of scalars, however the registers are made.
#if defined(SHADER_MATH_ISA_SSE2) && !defined(SHADER_MATH_MSVC_SLP_BUG)
#  define SHADER_MATH_DOUBLE_PACK 1
#endif
#if defined(SHADER_MATH_DOUBLE_PACK)
// The four lanes of a dreg in registers: one of 256 bits or two of 128. The
// operations load and store whole registers of one size, because a load that
// spans several smaller stores waits for them to reach the cache.
struct dpack {
#  if defined(SHADER_MATH_HAS_D256)
    vex::d256 q;
    SHADER_MATH_INLINE dpack(vex::d256 v) : q(v) {}
    SHADER_MATH_INLINE dpack(__m128d x, __m128d y) : q(vex::d_join(x, y)) {}
    static SHADER_MATH_INLINE dpack load(const double* p) { return {vex::d_load(p)}; }
    static SHADER_MATH_INLINE dpack splat(double s) { return {vex::d_splat(s)}; }
    static SHADER_MATH_INLINE dpack set(double x, double y, double z, double w) { return {vex::d_set(x, y, z, w)}; }
    SHADER_MATH_INLINE void store(double* p) const { vex::d_store(p, q); }
    friend SHADER_MATH_INLINE dpack operator+(dpack a, dpack b) { return {vex::d_add(a.q, b.q)}; }
    friend SHADER_MATH_INLINE dpack operator-(dpack a, dpack b) { return {vex::d_sub(a.q, b.q)}; }
    friend SHADER_MATH_INLINE dpack operator*(dpack a, dpack b) { return {vex::d_mul(a.q, b.q)}; }
    // gcc: not the xor, for the reason given in the float backend's neg
#    if defined(__GNUC__) && !defined(__clang__)
    friend SHADER_MATH_INLINE dpack operator-(dpack a) { return {-a.q}; }
#    else
    friend SHADER_MATH_INLINE dpack operator-(dpack a) { return a ^ splat(-0.0); }
#    endif
    friend SHADER_MATH_INLINE dpack operator/(dpack a, dpack b) { return {vex::d_div(a.q, b.q)}; }
    friend SHADER_MATH_INLINE dpack operator&(dpack a, dpack b) { return {vex::d_and(a.q, b.q)}; }
    friend SHADER_MATH_INLINE dpack operator|(dpack a, dpack b) { return {vex::d_or(a.q, b.q)}; }
    friend SHADER_MATH_INLINE dpack operator^(dpack a, dpack b) { return {vex::d_xor(a.q, b.q)}; }
    static SHADER_MATH_INLINE dpack andnot(dpack a, dpack b) { return {vex::d_andnot(a.q, b.q)}; }
    static SHADER_MATH_INLINE dpack sqrt(dpack a) { return {vex::d_sqrt(a.q)}; }
    static SHADER_MATH_INLINE dpack fma(dpack a, dpack b, dpack c) { return {vex::d_fmadd(a.q, b.q, c.q)}; }
    template <int M>
    static SHADER_MATH_INLINE dpack round(dpack a) { return {vex::d_round<M>(a.q)}; }
    static SHADER_MATH_INLINE dpack eq(dpack a, dpack b) { return {vex::d_cmp<0>(a.q, b.q)}; }  // _CMP_EQ_OQ
    static SHADER_MATH_INLINE dpack ne(dpack a, dpack b) { return {vex::d_cmp<4>(a.q, b.q)}; }  // _CMP_NEQ_UQ
    static SHADER_MATH_INLINE dpack lt(dpack a, dpack b) { return {vex::d_cmp<17>(a.q, b.q)}; }  // _CMP_LT_OQ
    static SHADER_MATH_INLINE dpack le(dpack a, dpack b) { return {vex::d_cmp<18>(a.q, b.q)}; }  // _CMP_LE_OQ
    static SHADER_MATH_INLINE dpack unord(dpack a) { return {vex::d_cmp<3>(a.q, a.q)}; }  // _CMP_UNORD_Q
    SHADER_MATH_INLINE __m128d lo() const { return vex::d_lo(q); }
    SHADER_MATH_INLINE __m128d hi() const { return vex::d_hi(q); }
#  else
    __m128d l, h;
    SHADER_MATH_INLINE dpack(__m128d x, __m128d y) : l(x), h(y) {}
    static SHADER_MATH_INLINE dpack load(const double* p) { return {_mm_loadu_pd(p), _mm_loadu_pd(p + 2)}; }
#    if defined(_MSC_VER) && !defined(__clang__)  // as integers, like d_splat and d_set
    static SHADER_MATH_INLINE __m128i bits(const double& s) { return _mm_loadl_epi64(reinterpret_cast<const __m128i*>(&s)); }
    static SHADER_MATH_INLINE __m128d pair(const double& x, const double& y) {
        return _mm_castsi128_pd(_mm_unpacklo_epi64(bits(x), bits(y)));
    }
    static SHADER_MATH_INLINE dpack splat(const double& s) { return {pair(s, s), pair(s, s)}; }
    static SHADER_MATH_INLINE dpack set(const double& x, const double& y, const double& z, const double& w) { return {pair(x, y), pair(z, w)}; }
#    else
    static SHADER_MATH_INLINE dpack splat(double s) { return {_mm_set1_pd(s), _mm_set1_pd(s)}; }
    static SHADER_MATH_INLINE dpack set(double x, double y, double z, double w) { return {_mm_set_pd(y, x), _mm_set_pd(w, z)}; }
#    endif
    SHADER_MATH_INLINE void store(double* p) const {
        _mm_storeu_pd(p, l);
        _mm_storeu_pd(p + 2, h);
    }
    friend SHADER_MATH_INLINE dpack operator+(dpack a, dpack b) { return {_mm_add_pd(a.l, b.l), _mm_add_pd(a.h, b.h)}; }
    friend SHADER_MATH_INLINE dpack operator-(dpack a, dpack b) { return {_mm_sub_pd(a.l, b.l), _mm_sub_pd(a.h, b.h)}; }
    friend SHADER_MATH_INLINE dpack operator*(dpack a, dpack b) { return {_mm_mul_pd(a.l, b.l), _mm_mul_pd(a.h, b.h)}; }
#    if defined(__GNUC__) && !defined(__clang__)
    friend SHADER_MATH_INLINE dpack operator-(dpack a) { return {-a.l, -a.h}; }
#    else
    friend SHADER_MATH_INLINE dpack operator-(dpack a) { return a ^ splat(-0.0); }
#    endif
    friend SHADER_MATH_INLINE dpack operator/(dpack a, dpack b) { return {_mm_div_pd(a.l, b.l), _mm_div_pd(a.h, b.h)}; }
    friend SHADER_MATH_INLINE dpack operator&(dpack a, dpack b) { return {_mm_and_pd(a.l, b.l), _mm_and_pd(a.h, b.h)}; }
    friend SHADER_MATH_INLINE dpack operator|(dpack a, dpack b) { return {_mm_or_pd(a.l, b.l), _mm_or_pd(a.h, b.h)}; }
    friend SHADER_MATH_INLINE dpack operator^(dpack a, dpack b) { return {_mm_xor_pd(a.l, b.l), _mm_xor_pd(a.h, b.h)}; }
    static SHADER_MATH_INLINE dpack andnot(dpack a, dpack b) { return {_mm_andnot_pd(a.l, b.l), _mm_andnot_pd(a.h, b.h)}; }
    static SHADER_MATH_INLINE dpack sqrt(dpack a) { return {_mm_sqrt_pd(a.l), _mm_sqrt_pd(a.h)}; }
#    if defined(SHADER_MATH_HAS_FMA)
    static SHADER_MATH_INLINE dpack fma(dpack a, dpack b, dpack c) {
        return {vex::fmadd(a.l, b.l, c.l), vex::fmadd(a.h, b.h, c.h)};
    }
#    endif
#    if defined(SHADER_MATH_HAS_SSE41)
    template <int M>
    static SHADER_MATH_INLINE dpack round(dpack a) { return {_mm_round_pd(a.l, M), _mm_round_pd(a.h, M)}; }
#    endif
    static SHADER_MATH_INLINE dpack eq(dpack a, dpack b) { return {_mm_cmpeq_pd(a.l, b.l), _mm_cmpeq_pd(a.h, b.h)}; }
    static SHADER_MATH_INLINE dpack ne(dpack a, dpack b) { return {_mm_cmpneq_pd(a.l, b.l), _mm_cmpneq_pd(a.h, b.h)}; }
    static SHADER_MATH_INLINE dpack lt(dpack a, dpack b) { return {_mm_cmplt_pd(a.l, b.l), _mm_cmplt_pd(a.h, b.h)}; }
    static SHADER_MATH_INLINE dpack le(dpack a, dpack b) { return {_mm_cmple_pd(a.l, b.l), _mm_cmple_pd(a.h, b.h)}; }
    static SHADER_MATH_INLINE dpack unord(dpack a) { return {_mm_cmpunord_pd(a.l, a.l), _mm_cmpunord_pd(a.h, a.h)}; }
    SHADER_MATH_INLINE __m128d lo() const { return l; }
    SHADER_MATH_INLINE __m128d hi() const { return h; }
#  endif
#  if defined(SHADER_MATH_HAS_D256) && defined(__GNUC__) && !defined(__clang__)
    SHADER_MATH_INLINE dpack(const dreg& r) : q(r.v) {}
    SHADER_MATH_INLINE operator dreg() const { return {q}; }
#  else
    SHADER_MATH_INLINE dpack(const dreg& r) : dpack(load(r.v)) {}
    SHADER_MATH_INLINE operator dreg() const {
        dreg r;
        store(r.v);
        return r;
    }
#  endif
    // m ? a : b, per lane; m is all ones or all zeros
    static SHADER_MATH_INLINE dpack pick(dpack m, dpack a, dpack b) { return (m & a) | andnot(m, b); }
};
#endif

struct dops {
#if defined(SHADER_MATH_DOUBLE_PACK)
    static SHADER_MATH_INLINE dreg zero() { return dpack::splat(0.0); }
    static SHADER_MATH_INLINE dreg splat(double s) { return dpack::splat(s); }
    static SHADER_MATH_INLINE dreg set(double x, double y, double z, double w) { return dpack::set(x, y, z, w); }
    static SHADER_MATH_INLINE dreg load4(const double* p) { return dpack::load(p); }
    static SHADER_MATH_INLINE void store4(const dreg& r, double* p) { dpack(r).store(p); }
#else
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
#endif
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
        return _mm_unpacklo_epi64(half(data(a)), half(data(a) + 2));
    }
#endif

#if defined(SHADER_MATH_DOUBLE_PACK)
    static SHADER_MATH_INLINE dreg add(const dreg& a, const dreg& b) { return dpack(a) + dpack(b); }
    static SHADER_MATH_INLINE dreg sub(const dreg& a, const dreg& b) { return dpack(a) - dpack(b); }
    static SHADER_MATH_INLINE dreg mul(const dreg& a, const dreg& b) { return dpack(a) * dpack(b); }
    static SHADER_MATH_INLINE dreg div(const dreg& a, const dreg& b) { return dpack(a) / dpack(b); }
    static SHADER_MATH_INLINE dreg neg(const dreg& a) { return -dpack(a); }
#else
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
#endif
    // a*b + c: one rounding with FMA, two without, like the float backends
    static SHADER_MATH_INLINE dreg fmadd(const dreg& a, const dreg& b, const dreg& c) {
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
    static SHADER_MATH_INLINE dreg fused(const dreg& a, const dreg& b, const dreg& c) {
#if defined(SHADER_MATH_ISA_NEON)
        return fmadd(a, b, c);
#elif defined(SHADER_MATH_DOUBLE_PACK) && defined(SHADER_MATH_HAS_FMA)
        // the instruction itself: not every compiler inlines std::fma
        return dpack::fma(a, b, c);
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

#if defined(SHADER_MATH_DOUBLE_PACK) && (defined(SHADER_MATH_HAS_FMA) || !defined(SHADER_MATH_FUSES))
    // coeff[0] * regs[0] + ... + coeff[K - 1] * regs[K - 1], with the steps and the
    // rounding of mul and fmadd; the sum stays in registers
    template <int K, class V>
    static SHADER_MATH_INLINE dreg combine(const dreg& coeff, const V* regs) {
        const auto step = [&](int i, dpack acc) {
#  if defined(SHADER_MATH_HAS_FMA)
            return dpack::fma(dpack::splat(coeff.v[i]), regs[i].q_, acc);
#  else
            return dpack::splat(coeff.v[i]) * regs[i].q_ + acc;
#  endif
        };
        dpack acc = dpack::splat(coeff.v[0]) * regs[0].q_;
        if constexpr (K > 1) acc = step(1, acc);
        if constexpr (K > 2) acc = step(2, acc);
        if constexpr (K > 3) acc = step(3, acc);
        return acc;
    }
#endif

#if defined(SHADER_MATH_ISA_NEON)
    // The sums of the first K lanes of a, b, c and d; four lanes are added in
    // pairs, (x + y) + (z + w).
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
#elif defined(SHADER_MATH_DOUBLE_PACK)
    template <int K>
    static SHADER_MATH_INLINE dreg sums(const dreg& a, const dreg& b, const dreg& c, const dreg& d) {
        const auto two = [](const dpack& p, const dpack& q) {
            const __m128d pl = p.lo(), ql = q.lo();
            __m128d s = _mm_add_pd(_mm_unpacklo_pd(pl, ql), _mm_unpackhi_pd(pl, ql));
            if constexpr (K > 2) {
                const __m128d ph = p.hi(), qh = q.hi();
                if constexpr (K == 3) s = _mm_add_pd(s, _mm_unpacklo_pd(ph, qh));
                else s = _mm_add_pd(s, _mm_add_pd(_mm_unpacklo_pd(ph, qh), _mm_unpackhi_pd(ph, qh)));
            }
            return s;
        };
        return dpack(two(a, b), two(c, d));
    }
    // lane J of a, b, c and d
    template <int J>
    static SHADER_MATH_INLINE dreg column(const dreg& a, const dreg& b, const dreg& c, const dreg& d) {
        const auto two = [](const dpack& p, const dpack& q) {
            const __m128d x = J < 2 ? p.lo() : p.hi(), y = J < 2 ? q.lo() : q.hi();
            return J % 2 == 0 ? _mm_unpacklo_pd(x, y) : _mm_unpackhi_pd(x, y);
        };
        return dpack(two(a, b), two(c, d));
    }
#  if defined(_MSC_VER) && !defined(__clang__)
    // (y, z, x, w), for cross (gcc and clang do as well from the lanes)
    static SHADER_MATH_INLINE dreg yzx(const dreg& a) {
#    if defined(SHADER_MATH_HAS_D256)
        return dpack(_mm256_permute4x64_pd(dpack(a).q, _MM_SHUFFLE(3, 0, 2, 1)));
#    else
        const dpack p = a;
        return dpack(_mm_shuffle_pd(p.l, p.h, 1), _mm_shuffle_pd(p.l, p.h, 2));
#    endif
    }
#  endif
    static SHADER_MATH_INLINE dreg from_f32(freg a) {
#  if defined(SHADER_MATH_HAS_D256)
        return dpack(vex::d_from_f32(a));
#  else
        return dpack(_mm_cvtps_pd(a), _mm_cvtps_pd(_mm_movehl_ps(a, a)));
#  endif
    }
    static SHADER_MATH_INLINE freg to_f32(const dreg& a) {
#  if defined(SHADER_MATH_HAS_D256) && !defined(__clang__)  // (slower in clang's 4x4 determinant)
        return vex::d_to_f32(dpack(a).q);
#  else
        const dpack p = a;
        return _mm_movelh_ps(_mm_cvtpd_ps(p.lo()), _mm_cvtpd_ps(p.hi()));
#  endif
    }
#endif

#if defined(SHADER_MATH_DOUBLE_PACK)
    static SHADER_MATH_INLINE dreg abs(const dreg& a) { return dpack::andnot(dpack::splat(-0.0), a); }
    static SHADER_MATH_INLINE dreg sqrt(const dreg& a) { return dpack::sqrt(a); }
#endif
#if defined(SHADER_MATH_DOUBLE_PACK) && defined(SHADER_MATH_HAS_SSE41)
    static SHADER_MATH_INLINE dreg rnd_floor(const dreg& a) { return dpack::round<_MM_FROUND_TO_NEG_INF | _MM_FROUND_NO_EXC>(a); }
    static SHADER_MATH_INLINE dreg rnd_ceil(const dreg& a) { return dpack::round<_MM_FROUND_TO_POS_INF | _MM_FROUND_NO_EXC>(a); }
    static SHADER_MATH_INLINE dreg rnd_trunc(const dreg& a) { return dpack::round<_MM_FROUND_TO_ZERO | _MM_FROUND_NO_EXC>(a); }
    static SHADER_MATH_INLINE dreg rnd_even(const dreg& a) { return dpack::round<_MM_FROUND_TO_NEAREST_INT | _MM_FROUND_NO_EXC>(a); }
#endif
#define SM_DOUBLE_MAP1(name, expr)                                                   \
    static SHADER_MATH_INLINE dreg name(dreg a) {                                    \
        auto f = [](double x) { return expr; };                                      \
        return {{f(a.v[0]), f(a.v[1]), f(a.v[2]), f(a.v[3])}};                       \
    }
#if !defined(SHADER_MATH_DOUBLE_PACK)
    SM_DOUBLE_MAP1(abs, std::fabs(x))
    SM_DOUBLE_MAP1(sqrt, std::sqrt(x))
#endif
#if !defined(SHADER_MATH_DOUBLE_PACK) || !defined(SHADER_MATH_HAS_SSE41)
    SM_DOUBLE_MAP1(rnd_floor, std::floor(x))
    SM_DOUBLE_MAP1(rnd_ceil, std::ceil(x))
    SM_DOUBLE_MAP1(rnd_trunc, std::trunc(x))
    SM_DOUBLE_MAP1(rnd_even, std::nearbyint(x))  // assumes default FE_TONEAREST
#endif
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
#elif defined(SHADER_MATH_DOUBLE_PACK)
    static SHADER_MATH_INLINE dreg min(const dreg& a, const dreg& b) {
        const dpack x = a, y = b;
        return dpack::pick(dpack::lt(x, y) | dpack::unord(y), x, y);
    }
    static SHADER_MATH_INLINE dreg max(const dreg& a, const dreg& b) {
        const dpack x = a, y = b;
        return dpack::pick(dpack::lt(y, x) | dpack::unord(y), x, y);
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
    static SHADER_MATH_INLINE dreg sel(mreg m, const dreg& a, const dreg& b) {
#if defined(SHADER_MATH_DOUBLE_PACK) && defined(SHADER_MATH_HAS_D256)
        return dpack(vex::d_sel(_mm_castps_si128(m), dpack(a).q, dpack(b).q));
#elif defined(SHADER_MATH_DOUBLE_PACK)
        // each lane of the mask (its sign, as lane_b reads it) twice, for a double
        const __m128i s = _mm_srai_epi32(_mm_castps_si128(m), 31);
        const dpack w(_mm_castsi128_pd(_mm_unpacklo_epi32(s, s)), _mm_castsi128_pd(_mm_unpackhi_epi32(s, s)));
        return dpack::pick(w, a, b);
#elif defined(SHADER_MATH_ISA_SSE2)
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

#if defined(SHADER_MATH_DOUBLE_PACK)
    // one half of each 64-bit mask
    static SHADER_MATH_INLINE mreg mask(dpack m) {
        return _mm_shuffle_ps(_mm_castpd_ps(m.lo()), _mm_castpd_ps(m.hi()), _MM_SHUFFLE(2, 0, 2, 0));
    }
    static SHADER_MATH_INLINE mreg cmp_eq(const dreg& a, const dreg& b) { return mask(dpack::eq(a, b)); }
    static SHADER_MATH_INLINE mreg cmp_ne(const dreg& a, const dreg& b) { return mask(dpack::ne(a, b)); }
    static SHADER_MATH_INLINE mreg cmp_lt(const dreg& a, const dreg& b) { return mask(dpack::lt(a, b)); }
    static SHADER_MATH_INLINE mreg cmp_le(const dreg& a, const dreg& b) { return mask(dpack::le(a, b)); }
    static SHADER_MATH_INLINE mreg cmp_gt(const dreg& a, const dreg& b) { return mask(dpack::lt(b, a)); }
    static SHADER_MATH_INLINE mreg cmp_ge(const dreg& a, const dreg& b) { return mask(dpack::le(b, a)); }
#else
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
#endif
};

}  // namespace detail
}  // namespace shader_math

#if defined(SHADER_MATH_MSVC_SLP_BUG)
#  pragma float_control(pop)
#endif
