// sin, exp, pow and the like on vectors.
// Included exclusively via <shader_math/vector.hpp>; do not include directly.
#pragma once

#if !defined(SHADER_MATH_VECTOR_PARTS)
#  error "shader-math: include <shader_math/vector.hpp> instead of detail/vec_transcendental.hpp"
#endif

namespace shader_math {
namespace detail {

namespace core {

// ---- transcendental functions -----------------------------------------------
// detail/simd_math.hpp for three and four lanes on the SIMD backends, libm
// otherwise and for the few arguments simd_math leaves out. half computes in f32 and narrows.
template <int N, class T, class Lg, class F>
SHADER_MATH_INLINE fvec<N, T, Lg> map_lanes(const fvec<N, T, Lg>& v, F&& f) {
    float t[4];
    ops::store4(to_f32_regs<T>(v.q_), t);
    for (int i = 0; i < 4; ++i) t[i] = i < N ? f(t[i]) : 0.0f;
    return fvec<N, T, Lg>(from_f32_regs<T>(ops::load4(t)));
}
template <int N, class T, class Lg, class F>
SHADER_MATH_INLINE fvec<N, T, Lg> map_lanes2(const fvec<N, T, Lg>& a, const fvec<N, T, Lg>& b,
                                             F&& f) {
    float ta[4];
    float tb[4];
    ops::store4(to_f32_regs<T>(a.q_), ta);
    ops::store4(to_f32_regs<T>(b.q_), tb);
    for (int i = 0; i < 4; ++i) ta[i] = i < N ? f(ta[i], tb[i]) : 0.0f;
    return fvec<N, T, Lg>(from_f32_regs<T>(ops::load4(ta)));
}

// fn(v): simd_math's kernel where all lanes r meet the condition, and libm lane
// by lane where one does not.

// fn_scalar(a), for a float or a half: the kernel, or an expression of the float x
#define SM_SCALAR_FN(fn, scalar_simd, lane)                                                \
      template <class T>                                                                   \
      SHADER_MATH_INLINE T fn##_scalar(T a) {                                              \
          const float x = scalar_to_f32(a);                                                \
          if constexpr (scalar_simd)                                                       \
              return scalar_from_f32<T>(fn(fvec<2, float, lane_tag>(x))[0]);               \
          else                                                                             \
              return scalar_from_f32<T>(lane);                                             \
      }
#if defined(SHADER_MATH_HAS_SIMD_MATH)
template <int N>
inline constexpr int simd_lanes = N == 2 ? 2 : 4;
// Most functions of a scalar are faster as one call of libm. The kernels are for
// those that Microsoft's library or glibc takes longer for, or both do; Apple's is
// fast throughout.
#  if defined(__APPLE__)
inline constexpr bool ms_simd = false, gnu_simd = false, both_simd = false;
#  elif defined(_MSC_VER)
inline constexpr bool ms_simd = true, gnu_simd = false, both_simd = true;
#  else
inline constexpr bool ms_simd = false, gnu_simd = true, both_simd = true;
#  endif
// name_kernel<N, T>(r): the first N lanes as floats, to be rounded to T
#  if defined(SHADER_MATH_HAS_HALF_MATH)
template <class T>
inline constexpr bool half_kernels = is_half_elem_v<T>;
#    define SM_KERNEL(name)                                                                \
        template <int N, class T>                                                          \
        SHADER_MATH_INLINE freg name##_kernel(freg r) {                                    \
            if constexpr (half_kernels<T>) return half_math::name(r);                      \
            else return simd_math::name##_regs<simd_lanes<N>>(r);                          \
        }
#  else
template <class T>
inline constexpr bool half_kernels = false;
#    define SM_KERNEL(name)                                                                \
        template <int N, class T>                                                          \
        SHADER_MATH_INLINE freg name##_kernel(freg r) { return simd_math::name##_regs<simd_lanes<N>>(r); }
#  endif
SM_KERNEL(exp) SM_KERNEL(exp2) SM_KERNEL(log) SM_KERNEL(log2) SM_KERNEL(log10)
SM_KERNEL(sin) SM_KERNEL(cos) SM_KERNEL(tan) SM_KERNEL(asin) SM_KERNEL(acos) SM_KERNEL(atan)
SM_KERNEL(sinh) SM_KERNEL(cosh) SM_KERNEL(tanh)
#  undef SM_KERNEL
template <int N, class T>
SHADER_MATH_INLINE freg asinh_kernel(freg r) { return simd_math::asinh_regs<simd_lanes<N>>(r); }
template <int N, class T>
SHADER_MATH_INLINE freg acosh_kernel(freg r) { return simd_math::acosh_regs<simd_lanes<N>>(r); }
template <int N, class T>
SHADER_MATH_INLINE freg atanh_kernel(freg r) { return simd_math::atanh_regs<simd_lanes<N>>(r); }
SHADER_MATH_INLINE mreg lanes_between(freg lo, freg r, freg hi) {
    return ops::m_and(ops::cmp_lt(lo, r), ops::cmp_lt(r, hi));
}
// positive and finite; |r| < limit
SHADER_MATH_INLINE mreg lanes_positive(freg r) {
    return ops::m_and(ops::cmp_lt(ops::zero(), r), ops::cmp_le(r, ops::splat(std::numeric_limits<float>::max())));
}
SHADER_MATH_INLINE mreg lanes_below(freg r, float limit) { return ops::cmp_lt(ops::abs(r), ops::splat(limit)); }
#  define SM_VEC_LIBM_FN_N(fn, name, condition, scalar_simd)                               \
      template <class A>                                                                   \
          requires NonDoubleFloatVec<A>                                                    \
      SHADER_MATH_INLINE auto fn(const A& a) {                                             \
          using T = vec_elem_t<A>;                                                         \
          constexpr int N = vec_size_v<A>;                                                 \
          const vec_t<A> v = to_vec(a);                                                    \
          [[maybe_unused]] const auto libm = [](float x) { return std::name(x); };         \
          const freg r = to_f32_regs<T>(v.q_);                                             \
          condition                                                                        \
          return vec_t<A>(from_f32_regs<T>(name##_kernel<N, T>(r)));                       \
      }                                                                                    \
      SM_SCALAR_FN(fn, scalar_simd, std::name(x))
#else
#  define SM_VEC_LIBM_FN_N(fn, name, condition, scalar_simd)                               \
      template <class A>                                                                   \
          requires NonDoubleFloatVec<A>                                                    \
      SHADER_MATH_INLINE auto fn(const A& a) {                                             \
          const vec_t<A> v = to_vec(a);                                                    \
          return map_lanes(v, [](float x) { return std::name(x); });                       \
      }                                                                                    \
      SM_SCALAR_FN(fn, false, std::name(x))
#endif
#define SM_VEC_LIBM_FN(fn, name, condition) SM_VEC_LIBM_FN_N(fn, name, condition, false)
#define SM_ALWAYS
#define SM_WHERE(mask) \
    if (!ops::all_n(mask, N)) return map_lanes(v, libm); else
#define SM_POSITIVE SM_WHERE(lanes_positive(r))
#define SM_BELOW(limit) SM_WHERE(lanes_below(r, limit))

SM_VEC_LIBM_FN(exp, exp, SM_ALWAYS)
SM_VEC_LIBM_FN_N(exp2, exp2, SM_ALWAYS, ms_simd)
SM_VEC_LIBM_FN(sin, sin, SM_BELOW(simd_math::reduce_max))
SM_VEC_LIBM_FN(cos, cos, SM_BELOW(simd_math::reduce_max))
SM_VEC_LIBM_FN_N(tan, tan, SM_BELOW(simd_math::reduce_max), gnu_simd)
SM_VEC_LIBM_FN(asin, asin, SM_ALWAYS)
SM_VEC_LIBM_FN(acos, acos, SM_ALWAYS)
SM_VEC_LIBM_FN(atan, atan, SM_ALWAYS)
SM_VEC_LIBM_FN_N(sinh, sinh, SM_ALWAYS, both_simd)
SM_VEC_LIBM_FN_N(cosh, cosh, SM_ALWAYS, both_simd)
SM_VEC_LIBM_FN_N(tanh, tanh, SM_ALWAYS, gnu_simd)
// language-specific cores (exposed under their names by hlsl.hpp / glsl.hpp only)
SM_VEC_LIBM_FN_N(asinh_impl, asinh, SM_BELOW(1e30f), both_simd)  // glsl::asinh
#if defined(SHADER_MATH_HAS_SIMD_MATH) && !defined(SHADER_MATH_FINITE_MATH)
// The functions with arguments that shaders do pass and that Microsoft's library
// takes long for: log of 0 and below, acosh below 1, atanh of 1 and more. Such lanes are set
// here, and the kernel gets an argument it takes in their place.
inline constexpr float inf_f = std::numeric_limits<float>::infinity();
inline constexpr float nan_f = std::numeric_limits<float>::quiet_NaN();
SHADER_MATH_INLINE freg log_edges(freg r) {
    const freg inf = ops::splat(inf_f);
    return ops::sel(ops::cmp_eq(r, ops::zero()), ops::neg(inf), ops::sel(ops::cmp_eq(r, inf), inf, ops::splat(nan_f)));
}
SHADER_MATH_INLINE freg acosh_edges(freg r) {
    const freg inf = ops::splat(inf_f);
    return ops::sel(ops::cmp_eq(r, inf), inf, ops::splat(nan_f));
}
SHADER_MATH_INLINE freg atanh_edges(freg r) {
    const freg one = ops::splat(1.0f), inf = ops::splat(inf_f);
    return ops::sel(ops::cmp_eq(r, one), inf, ops::sel(ops::cmp_eq(r, ops::neg(one)), ops::neg(inf), ops::splat(nan_f)));
}
#  define SM_VEC_EDGE_FN(fn, name, inside, safe, edges, scalar_simd, lane)                 \
      template <class A>                                                                   \
          requires NonDoubleFloatVec<A>                                                    \
      SHADER_MATH_INLINE auto fn(const A& a) {                                             \
          using T = vec_elem_t<A>;                                                         \
          constexpr int N = vec_size_v<A>;                                                 \
          const vec_t<A> v = to_vec(a);                                                    \
          const freg r = to_f32_regs<T>(v.q_);                                             \
          const mreg in = inside;                                                          \
          if (ops::all_n(in, N)) return vec_t<A>(from_f32_regs<T>(name##_kernel<N, T>(r)));\
          const freg o = name##_kernel<N, T>(ops::sel(in, r, ops::splat(safe)));           \
          return vec_t<A>(from_f32_regs<T>(ops::sel(in, o, edges(r))));                    \
      }                                                                                    \
      SM_SCALAR_FN(fn, scalar_simd, lane)
#  define SM_LOG_LANE(name) (x > 0.0f ? std::name(x) : (x == 0.0f ? -inf_f : nan_f))
SM_VEC_EDGE_FN(log, log, lanes_positive(r), 1.0f, log_edges, false, SM_LOG_LANE(log))
SM_VEC_EDGE_FN(log2, log2, lanes_positive(r), 1.0f, log_edges, ms_simd, SM_LOG_LANE(log2))
SM_VEC_EDGE_FN(log10_impl, log10, lanes_positive(r), 1.0f, log_edges, gnu_simd, SM_LOG_LANE(log10))  // hlsl::log10
SM_VEC_EDGE_FN(acosh_impl, acosh, lanes_between(ops::splat(0.99999994f), r, ops::splat(inf_f)), 1.0f,  // glsl::acosh
               acosh_edges, both_simd, (x < 1.0f ? nan_f : std::acosh(x)))
SM_VEC_EDGE_FN(atanh_impl, atanh, lanes_below(r, 1.0f), 0.0f, atanh_edges, both_simd,  // glsl::atanh
               (std::fabs(x) > 1.0f ? nan_f : std::atanh(x)))
#  undef SM_VEC_EDGE_FN
#  undef SM_LOG_LANE
#else
SM_VEC_LIBM_FN(log, log, SM_POSITIVE)
SM_VEC_LIBM_FN_N(log2, log2, SM_POSITIVE, ms_simd)
SM_VEC_LIBM_FN_N(log10_impl, log10, SM_POSITIVE, gnu_simd)
SM_VEC_LIBM_FN_N(acosh_impl, acosh, SM_WHERE(lanes_between(ops::splat(0.99999994f), r, ops::splat(1e30f))), both_simd)
SM_VEC_LIBM_FN_N(atanh_impl, atanh, SM_BELOW(1.0f), both_simd)
#endif
#undef SM_SCALAR_FN
#undef SM_ALWAYS
#undef SM_WHERE
#undef SM_POSITIVE
#undef SM_BELOW
#undef SM_VEC_LIBM_FN
#undef SM_VEC_LIBM_FN_N

// pow(x, y) as shaders compute it, exp2(y * log2(x)): NaN for a negative x or
// a NaN, and the sign of a zero x is dropped. DXC compiles the constant
// exponent 2 to x * x, which takes any x; here a variable 2 does so as well.
SHADER_MATH_INLINE float pow_lane(float x, float y) {
    if (y == 2.0f) return x * x;
    if (!(x >= 0.0f) || y != y) return std::numeric_limits<float>::quiet_NaN();
#if !defined(SHADER_MATH_FINITE_MATH)
    // (Microsoft's library takes long for an infinite result)
    if (x == 0.0f) return y > 0.0f ? 0.0f : (y < 0.0f ? std::numeric_limits<float>::infinity() : 1.0f);
#endif
    return std::pow(std::fabs(x), y);
}
#if defined(SHADER_MATH_HAS_SIMD_MATH)
template <int N, class T, class Lg>
SHADER_MATH_INLINE fvec<N, T, Lg> pow_simd(const fvec<N, T, Lg>& a, const fvec<N, T, Lg>& b) {
    constexpr int M = simd_lanes<N>;
    const freg x = to_f32_regs<T>(a.q_), y = to_f32_regs<T>(b.q_);
    const mreg finite = ops::cmp_le(ops::abs(y), ops::splat(std::numeric_limits<float>::max()));
    if (ops::all_n(ops::m_and(lanes_positive(x), finite), N)) {
        // x * x for the exponent 2, as pow_lane has it
        const freg r = ops::sel(ops::cmp_eq(y, ops::splat(2.0f)), ops::mul(x, x), simd_math::pow_regs<M>(x, y));
        return fvec<N, T, Lg>(from_f32_regs<T>(r));
    }
#  if !defined(SHADER_MATH_FINITE_MATH)
    const mreg zero = ops::cmp_eq(x, ops::zero());
    if (ops::all_n(ops::m_and(ops::m_or(lanes_positive(x), zero), finite), N)) {
        const freg one = ops::splat(1.0f);
        const freg r = ops::sel(ops::cmp_eq(y, ops::splat(2.0f)), ops::mul(x, x),
                                simd_math::pow_regs<M>(ops::sel(zero, one, x), y));
        const freg of_zero = ops::sel(ops::cmp_gt(y, ops::zero()), ops::zero(),
                                      ops::sel(ops::cmp_lt(y, ops::zero()), ops::splat(std::numeric_limits<float>::infinity()), one));
        return fvec<N, T, Lg>(from_f32_regs<T>(ops::sel(zero, of_zero, r)));
    }
#  endif
    return map_lanes2(a, b, [](float s, float t) { return pow_lane(s, t); });
}
#endif
template <class T>
SHADER_MATH_INLINE T pow_scalar(T x, T y) {
    return scalar_from_f32<T>(pow_lane(scalar_to_f32_shared(x), scalar_to_f32_shared(y)));
}
template <class A, class B>
    requires SameNonDoubleFloatVec<A, B>
SHADER_MATH_INLINE auto pow(const A& a, const B& b) {
    const vec_t<A> av = to_vec(a);
    const vec_t<A> bv = to_vec(b);
#if defined(SHADER_MATH_HAS_SIMD_MATH)
    return pow_simd(av, bv);
#else
    return map_lanes2(av, bv, [](float s, float t) { return pow_lane(s, t); });
#endif
}
// GLSL's pow and atan have no scalar second argument, and no double overload
// to make half next to float ambiguous
template <class A, class B>
concept GlslMixedFloatVec = MixedVec<A, B> && is_glsl_v<vec_lang_t<A>> &&
                            NonDoubleFloatVec<mixed_t<A, B>>;
template <class A, class B>
    requires GlslMixedFloatVec<A, B>
SHADER_MATH_INLINE auto pow(const A& a, const B& b) {
    using M = mixed_t<A, B>;
    return pow(M(to_vec(a)), M(to_vec(b)));
}
template <class A, class S>
    requires(NonDoubleFloatVec<A> && !is_glsl_v<vec_lang_t<A>> && ScalarOf<S, A>)
SHADER_MATH_INLINE auto pow(const A& a, const S& s) {
    return pow(a, vec_t<A>(static_cast<vec_elem_t<A>>(s)));
}

// x * 2^e, rounded once like std::ldexp: the product is exact as a double
SHADER_MATH_INLINE float ldexp_lane(float x, int e) {
    const int k = e < -1000 ? -1000 : (e > 1000 ? 1000 : e);
    const auto bits = static_cast<std::uint64_t>(k + 1023) << 52;
    double p;
    std::memcpy(&p, &bits, sizeof(p));
    return static_cast<float>(static_cast<double>(x) * p);
}

#if defined(SHADER_MATH_ISA_SSE2) && !defined(__clang__)
SHADER_MATH_INLINE freg ldexp_regs(freg x, ireg e) {
    const ireg k = iops::min(iops::max(e, iops::splat(-1000)), iops::splat(1000));
    const __m128i high = _mm_slli_epi32(_mm_add_epi32(k, _mm_set1_epi32(1023)), 20), zero = _mm_setzero_si128();
    const __m128d lo = _mm_mul_pd(_mm_cvtps_pd(x), _mm_castsi128_pd(_mm_unpacklo_epi32(zero, high)));
    const __m128d hi = _mm_mul_pd(_mm_cvtps_pd(_mm_movehl_ps(x, x)), _mm_castsi128_pd(_mm_unpackhi_epi32(zero, high)));
    return _mm_movelh_ps(_mm_cvtpd_ps(lo), _mm_cvtpd_ps(hi));
}
#endif

// hlsl::ldexp(x, e) = x * 2^e with a float exponent
template <class A, class B>
    requires SameNonDoubleFloatVec<A, B>
SHADER_MATH_INLINE auto ldexp_impl(const A& a, const B& b) {
    const vec_t<A> av = to_vec(a);
    const vec_t<A> bv = to_vec(b);
    using T = vec_elem_t<A>;
    return vec_t<A>(from_f32_regs<T>(ops::mul(to_f32_regs<T>(av.q_), to_f32_regs<T>(exp2(bv).q_))));
}

// std::frexp on lanes that are normal numbers or zeros (false otherwise)
SHADER_MATH_INLINE bool frexp_regs(freg x, int n, freg& m, ireg& e) {
    const ireg u = iops::bits_from_f32(x);
    const ireg a = iops::band(u, iops::splat(INT32_MAX));
    const mreg zero = iops::cmp_eq(a, iops::zero());
    const mreg normal = ops::m_and(iops::cmp_ge(a, iops::splat(0x00800000)), iops::cmp_lt(a, iops::splat(0x7F800000)));
    if (!ops::all_n(iops::cmp_ne(iops::bor(iops::from_mask(zero), iops::from_mask(normal)), iops::zero()), n))
        return false;
    // the exponent bits, read as a float: 2^23 times the biased exponent
    const ireg biased = iops::from_f32(ops::mul(iops::to_f32(iops::band(a, iops::splat(0x7F800000))),
                                                ops::splat(1.0f / 8388608.0f)));
    e = iops::sel(zero, iops::zero(), iops::sub(biased, iops::splat(126)));
    m = iops::bits_to_f32(iops::sel(
        zero, u, iops::bor(iops::band(u, iops::splat(static_cast<int>(0x807FFFFFu))), iops::splat(0x3F000000))));
    return true;
}

// The mantissa's bits under the exponent of 0.5, which is how DXC lowers frexp
// to DXIL: no sign, and 0.5 for an infinity
SHADER_MATH_INLINE float frexp_lane(float x, float& e) {
    uint32_t bits;
    std::memcpy(&bits, &x, sizeof(bits));
    const uint32_t exponent = (bits >> 23) & 0xFFu;
    if (exponent == 0u) {  // zero, and the denormals that a shader may flush to it
        int k = 0;
        const float m = std::fabs(std::frexp(x, &k));
        e = static_cast<float>(k);
        return m;
    }
    e = static_cast<float>(static_cast<int>(exponent) - 126);
    bits = (bits & 0x007FFFFFu) | 0x3F000000u;
    std::memcpy(&x, &bits, sizeof(x));
    return x;
}
// hlsl::frexp(x, out e): mantissa of |x| in [0.5, 1), e as float
template <class A, int N, class T, class Lg>
    requires(NonDoubleFloatVec<A> && std::is_same_v<vec_t<A>, fvec<N, T, Lg>>)
SHADER_MATH_INLINE fvec<N, T, Lg> frexp_impl(const A& a, fvec<N, T, Lg>& e) {
    freg mr = ops::zero();
    ireg er = iops::zero();
    if (frexp_regs(to_f32_regs<T>(to_vec(a).q_), N, mr, er)) {
        e = fvec<N, T, Lg>(from_f32_regs<T>(iops::to_f32(er)));
        return fvec<N, T, Lg>(from_f32_regs<T>(ops::abs(mr)));
    }
    T in[4];
    vops<T>::store4(to_vec(a).q_, in);
    T m[4] = {T(0.0f), T(0.0f), T(0.0f), T(0.0f)};
    T ex[4] = {T(0.0f), T(0.0f), T(0.0f), T(0.0f)};
    for (int i = 0; i < N; ++i) {
        float k = 0.0f;
        m[i] = static_cast<T>(frexp_lane(static_cast<float>(in[i]), k));
        ex[i] = static_cast<T>(k);
    }
    e = fvec<N, T, Lg>(vops<T>::load4(ex));
    return fvec<N, T, Lg>(vops<T>::load4(m));
}

#if defined(SHADER_MATH_HAS_SIMD_MATH)
// std::atan2 on the first N lanes; false when one is NaN, as it is for two
// zeros and for two infinities, which are left to the caller
template <int N, class T>
SHADER_MATH_INLINE bool atan2_regs(freg y, freg x, freg& r) {
#  if defined(SHADER_MATH_HAS_HALF_MATH)
    if constexpr (half_kernels<T>) r = half_math::atan2(y, x);
    else
#  endif
    r = simd_math::atan2_regs<simd_lanes<N>>(y, x);
#if defined(SHADER_MATH_FINITE_MATH)
    // the compiler takes r == r for true
    return !ops::any_n(
        lanes_abs_bits<float>(r, fbits_t<float>(inf_bits<float> + 1), std::numeric_limits<fbits_t<float>>::max()), N);
#else
    return ops::all_n(ops::cmp_eq(r, r), N);
#endif
}
#endif

// DXC lowers atan2 to DXIL as atan(y / x) and a quadrant chosen with y >= 0 and
// x == 0: a y of -0 counts as positive, two zeros give pi/2, two infinities NaN
SHADER_MATH_INLINE float atan2_dxil_lane(float y, float x) {
    if (y == 0.0f && x <= 0.0f) return x == 0.0f ? 1.57079633f : 3.14159265f;
#if !defined(SHADER_MATH_FINITE_MATH)
    if (std::isinf(y) && std::isinf(x)) return std::numeric_limits<float>::quiet_NaN();
#endif
    return std::atan2(y, x);
}
// a y of -0 becomes +0 where x < 0 (not by adding 0, which MSVC drops)
SHADER_MATH_INLINE freg positive_zero(freg y, freg x) {
    const freg zero = ops::zero();
    return ops::sel(ops::m_and(ops::cmp_lt(x, zero), ops::cmp_eq(y, zero)), zero, y);
}
template <class A, class B>
    requires SameNonDoubleFloatVec<A, B>
SHADER_MATH_INLINE auto atan2_dxil_impl(const A& y, const B& x) {
    const vec_t<A> yv = to_vec(y);
    const vec_t<A> xv = to_vec(x);
#if defined(SHADER_MATH_HAS_SIMD_MATH)
    using T = vec_elem_t<A>;
    const freg yr = to_f32_regs<T>(yv.q_), xr = to_f32_regs<T>(xv.q_);
    freg r = ops::zero();
    if (atan2_regs<vec_size_v<A>, T>(positive_zero(yr, xr), xr, r))
        return vec_t<A>(from_f32_regs<T>(r));
#endif
    return map_lanes2(yv, xv, [](float a, float b) { return atan2_dxil_lane(a, b); });
}

template <class T>
SHADER_MATH_INLINE T atan2_dxil_scalar(T y, T x) {
#if defined(SHADER_MATH_HAS_SIMD_MATH)
    if constexpr (both_simd)
        if constexpr (half_kernels<T>) {  // rather than packed as halves
            const float fy = scalar_to_f32_shared(y), fx = scalar_to_f32_shared(x);
            freg r = ops::zero();
            if (atan2_regs<4, T>(positive_zero(ops::splat(fy), ops::splat(fx)), ops::splat(fx), r)) return scalar_from_f32<T>(ops::lane(r, 0));
            return scalar_from_f32<T>(atan2_dxil_lane(fy, fx));
        } else {
            return atan2_dxil_impl(fvec<2, T, lane_tag>(y), fvec<2, T, lane_tag>(x))[0];
        }
    else
#endif
        return scalar_from_f32<T>(atan2_dxil_lane(scalar_to_f32(y), scalar_to_f32(x)));
}

// glsl::atan(y, x): note the y-first argument order
template <class A, class B>
    requires SameNonDoubleFloatVec<A, B>
SHADER_MATH_INLINE auto atan2_impl(const A& y, const B& x) {
    const vec_t<A> yv = to_vec(y);
    const vec_t<A> xv = to_vec(x);
#if defined(SHADER_MATH_HAS_SIMD_MATH)
    using T = vec_elem_t<A>;
    freg r = ops::zero();
    if (atan2_regs<vec_size_v<A>, T>(to_f32_regs<T>(yv.q_), to_f32_regs<T>(xv.q_), r))
        return vec_t<A>(from_f32_regs<T>(r));
#endif
    return map_lanes2(yv, xv, [](float a, float b) { return std::atan2(a, b); });
}
template <class T>
SHADER_MATH_INLINE T atan2_scalar(T y, T x) {
#if defined(SHADER_MATH_HAS_SIMD_MATH)
    if constexpr (both_simd)
        if constexpr (half_kernels<T>) {  // rather than packed as halves
            const float fy = scalar_to_f32_shared(y), fx = scalar_to_f32_shared(x);
            freg r = ops::zero();
            if (atan2_regs<4, T>(ops::splat(fy), ops::splat(fx), r)) return scalar_from_f32<T>(ops::lane(r, 0));
            return scalar_from_f32<T>(std::atan2(fy, fx));
        } else {
            return atan2_impl(fvec<2, T, lane_tag>(y), fvec<2, T, lane_tag>(x))[0];
        }
    else
#endif
        return scalar_from_f32<T>(std::atan2(scalar_to_f32(y), scalar_to_f32(x)));
}

template <class A, class B>
    requires GlslMixedFloatVec<A, B>
SHADER_MATH_INLINE auto atan2_impl(const A& y, const B& x) {
    using M = mixed_t<A, B>;
    return atan2_impl(M(to_vec(y)), M(to_vec(x)));
}

#if !defined(SHADER_MATH_ISA_SCALAR)
#  define SM_FMOD_REGS 1
// std::fmod on the lanes of a register, exact while |a / b| < 2^23 and b is
// finite (false otherwise). a - q * b is representable for q = trunc(a / b), so
// fnmadd_once is exact; the division may round up to the next integer,
// which leaves the wrong sign and is undone by one b.
SHADER_MATH_INLINE bool fmod_regs(freg a, freg b, int n, freg& r) {
    const freg zero = ops::zero();
    const freg d = ops::div(a, b);
    const freg ab = ops::abs(b);
    if (!ops::all_n(ops::m_and(ops::cmp_lt(ops::abs(d), ops::splat(8388608.0f)),
                               ops::cmp_le(ab, ops::splat(std::numeric_limits<float>::max()))),
                    n))
        return false;
    const freg m = ops::fnmadd_once(ops::rnd_trunc(d), b, a);
    const mreg neg = ops::cmp_lt(a, zero);
    // on |a|, so that one comparison finds the lanes to correct
    const freg p = ops::sel(neg, ops::neg(m), m);
    freg q = ops::abs(ops::sel(ops::cmp_lt(p, zero), ops::add(p, ab), p));
#if defined(SHADER_MATH_FINITE_MATH)
    // clang for x86 divides by way of a reciprocal, and a / a can be below 1
    q = ops::sel(ops::cmp_le(ab, q), ops::sub(q, ab), q);
#endif
    r = iops::bits_to_f32(iops::bor(iops::bits_from_f32(q),
                                    iops::band(iops::bits_from_f32(a), iops::splat(INT32_MIN))));
    return true;
}
#endif
// hlsl::fmod: x - y * trunc(x / y), sign of x (std::fmod, exact)
template <class A, class B>
    requires SameNonDoubleFloatVec<A, B>
SHADER_MATH_INLINE auto fmod_impl(const A& a, const B& b) {
    const vec_t<A> av = to_vec(a);
    const vec_t<A> bv = to_vec(b);
#if defined(SM_FMOD_REGS)
    using T = vec_elem_t<A>;
    freg r = ops::zero();
    if (fmod_regs(to_f32_regs<T>(av.q_), to_f32_regs<T>(bv.q_), vec_size_v<A>, r))
        return vec_t<A>(from_f32_regs<T>(r));
#  undef SM_FMOD_REGS
#endif
    return map_lanes2(av, bv, [](float x, float y) { return std::fmod(x, y); });
}
template <class A, class S>
    requires(NonDoubleFloatVec<A> && FnScalarOf<S, A>)
SHADER_MATH_INLINE auto fmod_impl(const A& a, const S& s) {
    using T = vec_elem_t<A>;
    return fmod_impl(a, vec_t<A>(static_cast<T>(s)));
}

// glsl::mod: x - y * floor(x / y), sign of y (the GLSL definition, evaluated
// as written; differs from hlsl::fmod for operands of opposite sign)
template <class T>
SHADER_MATH_INLINE vreg<T> mod_core(vreg<T> x, vreg<T> y) {
    using O = vops<T>;
    if constexpr (half_in_float<T>) {
        using H = half_steps<O>;
        const freg a = O::widen(x), b = O::widen(y);
        const freg m = H::sub(a, H::mul(b, ops::rnd_floor(H::div(a, b))));
#if defined(SHADER_MATH_FINITE_MATH)
        return O::narrow(ops::sel(ops::cmp_le(ops::abs(b), ops::abs(m)), ops::sub(m, b), m));
#else
        return O::narrow(m);
#endif
    } else {
    const vreg<T> r = O::sub(x, O::mul(y, O::rnd_floor(O::div(x, y))));
#if defined(SHADER_MATH_FINITE_MATH)
    // as in fmod_regs
    return O::sel(O::cmp_le(O::abs(y), O::abs(r)), O::sub(r, y), r);
#else
    return r;
#endif
    }
}
template <class A, class B>
    requires SameFloatVec<A, B>
SHADER_MATH_INLINE auto mod_impl(const A& a, const B& b) {
    using T = vec_elem_t<A>;
    return vec_t<A>(mod_core<T>(to_vec(a).q_, to_vec(b).q_));
}
template <class A, class B>
    requires(FnMixedVec<A, B> && FloatVec<mixed_t<A, B>>)
SHADER_MATH_INLINE auto mod_impl(const A& a, const B& b) {
    using M = mixed_t<A, B>;
    return mod_impl(M(to_vec(a)), M(to_vec(b)));
}
template <class A, class S>
    requires(FloatVec<A> && FnScalarOf<S, A>)
SHADER_MATH_INLINE auto mod_impl(const A& a, const S& s) {
    using T = vec_elem_t<A>;
    return vec_t<A>(mod_core<T>(to_vec(a).q_, vops<T>::splat(static_cast<T>(s))));
}

// hlsl::mad / glsl::fma: a * b + c through ops::fmadd (fused where the
// backend has FMA; double always uses std::fma)
template <class A, class B, class C>
    requires(SameFloatVec<A, B> && SameVec<A, C>)
SHADER_MATH_INLINE auto mad_impl(const A& a, const B& b, const C& c) {
    using T = vec_elem_t<A>;
    if constexpr (std::is_same_v<T, double>)
        return vec_t<A>(vops<T>::fused(to_vec(a).q_, to_vec(b).q_, to_vec(c).q_));
    else
        return vec_t<A>(vops<T>::fmadd(to_vec(a).q_, to_vec(b).q_, to_vec(c).q_));
}
template <class A, class B, class C>
    requires(FnMixedVec3<A, B, C> && FloatVec<mixed3_t<A, B, C>>)
SHADER_MATH_INLINE auto mad_impl(const A& a, const B& b, const C& c) {
    using M = mixed3_t<A, B, C>;
    return mad_impl(M(to_vec(a)), M(to_vec(b)), M(to_vec(c)));
}

template <class A>
    requires NonDoubleFloatVec<A>
SHADER_MATH_INLINE auto radians(const A& a) {
    using T = vec_elem_t<A>;
    if constexpr (half_in_float<T>)  // by the constant as a half
        return vec_t<A>(vops<T>::narrow(ops::mul(vops<T>::widen(to_vec(a).q_), ops::splat(0.0174560546875f))));
    else
        return to_vec(a) * T(0.017453292519943295f);
}
template <class A>
    requires NonDoubleFloatVec<A>
SHADER_MATH_INLINE auto degrees(const A& a) {
    using T = vec_elem_t<A>;
    if constexpr (half_in_float<T>)
        return vec_t<A>(vops<T>::narrow(ops::mul(vops<T>::widen(to_vec(a).q_), ops::splat(57.28125f))));
    else
        return to_vec(a) * T(57.29577951308232f);
}

// modf(x, out ip): fractional part with the sign of x; ip = integer part.
// std::modf per lane, so +-inf gives a +-0 fraction rather than NaN.
template <class A, int N, class T, class Lg>
    requires(GlslDoubleOrFloatVec<A> && std::is_same_v<vec_t<A>, fvec<N, T, Lg>>)
SHADER_MATH_INLINE fvec<N, T, Lg> modf(const A& a, fvec<N, T, Lg>& ip) {
    if constexpr (!std::is_same_v<T, double>) {
        const freg x = to_f32_regs<T>(to_vec(a).q_);
        const freg whole = ops::rnd_trunc(x);
        // x - x is NaN for an infinity; the fraction is then 0
#if defined(SHADER_MATH_FINITE_MATH)
        const mreg inf = lanes_abs_bits<float>(x, inf_bits<float>, inf_bits<float>);
#else
        const mreg inf = ops::cmp_eq(ops::abs(x), ops::splat(std::numeric_limits<float>::infinity()));
#endif
        const freg fr = ops::sel(inf, ops::zero(), ops::sub(x, whole));
        const ireg sign = iops::band(iops::bits_from_f32(x), iops::splat(INT32_MIN));
        ip = fvec<N, T, Lg>(from_f32_regs<T>(whole));
        return fvec<N, T, Lg>(from_f32_regs<T>(iops::bits_to_f32(
            iops::bor(sign, iops::band(iops::bits_from_f32(fr), iops::splat(INT32_MAX))))));
    } else {
        double in[4];
        dops::store4(to_vec(a).q_, in);
        double fr[4] = {0.0, 0.0, 0.0, 0.0};
        double ir[4] = {0.0, 0.0, 0.0, 0.0};
        for (int i = 0; i < N; ++i) fr[i] = std::modf(in[i], &ir[i]);
        ip = fvec<N, T, Lg>(dops::load4(ir));
        return fvec<N, T, Lg>(dops::load4(fr));
    }
}

// hlsl::sincos(x, out s, out c)
template <class A, int N, class T, class Lg>
    requires(NonDoubleFloatVec<A> && std::is_same_v<vec_t<A>, fvec<N, T, Lg>>)
SHADER_MATH_INLINE void sincos_impl(const A& a, fvec<N, T, Lg>& s, fvec<N, T, Lg>& c) {
#if defined(SHADER_MATH_HAS_SIMD_MATH)
    const freg r = to_f32_regs<T>(to_vec(a).q_);
    if (ops::all_n(lanes_below(r, simd_math::reduce_max), N)) {
        freg sr = ops::zero(), cr = ops::zero();
#  if defined(SHADER_MATH_HAS_HALF_MATH)
        if constexpr (half_kernels<T>) half_math::sincos(r, sr, cr);
        else
#  endif
        simd_math::sincos_regs<simd_lanes<N>>(r, sr, cr);
        s = fvec<N, T, Lg>(from_f32_regs<T>(sr));
        c = fvec<N, T, Lg>(from_f32_regs<T>(cr));
        return;
    }
#endif
    const vec_t<A> v = to_vec(a);  // s or c can be a
    s = sin(v);
    c = cos(v);
}

}  // namespace core

}  // namespace detail
}  // namespace shader_math
