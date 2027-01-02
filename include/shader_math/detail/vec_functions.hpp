// Geometric and component-wise functions on vectors.
// Included exclusively via <shader_math/vector.hpp>; do not include directly.
#pragma once

#if !defined(SHADER_MATH_VECTOR_PARTS)
#  error "shader-math: include <shader_math/vector.hpp> instead of detail/vec_functions.hpp"
#endif

namespace shader_math {
namespace detail {

// ---- shared vector functions (same meaning in both languages) --------------
// They live in a namespace of their own, which argument-dependent lookup does
// not search: a call in shader code only sees the language's functions
// (hlsl::max, glsl::max), whose rules for mixed arguments differ. The hlsl
// ones convert their arguments first and then run these on glsl vectors.
namespace core {
// The square root without the library call that gcc and MSVC add to std::sqrt for
// negative numbers (errno)
SHADER_MATH_INLINE float root(float x) {
#if defined(SHADER_MATH_ISA_SSE2)
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x)));
#elif defined(SHADER_MATH_ISA_NEON)
    return vget_lane_f32(vsqrt_f32(vdup_n_f32(x)), 0);
#else
    return std::sqrt(x);
#endif
}
SHADER_MATH_INLINE double root(double x) {
#if defined(SHADER_MATH_DOUBLE_PACK)
    return _mm_cvtsd_f64(_mm_sqrt_pd(_mm_set1_pd(x)));
#elif defined(SHADER_MATH_ISA_NEON)
    return vget_lane_f64(vsqrt_f64(vdup_n_f64(x)), 0);
#else
    return std::sqrt(x);
#endif
}
// Half without an ALU for it: the geometric functions stay in float registers,
// where each step is rounded to half, rather than convert to and from the 16 bits
// around each. (_Float16 without one carries the excess precision of float through
// an expression, which a GPU and ARM do not.)
template <class T>
inline constexpr bool half_in_float = false;
#if defined(SHADER_MATH_HAS_HALF) && (defined(SHADER_MATH_ISA_SSE2) || defined(SHADER_MATH_ISA_NEON))
template <class T>
    requires(std::is_same_v<T, half_t> && requires { vops<T>::rounded(ops::zero()); })
inline constexpr bool half_in_float<T> = true;
#endif
template <class O>  // hops
struct half_steps {
    static SHADER_MATH_INLINE freg add(freg a, freg b) { return O::rounded(ops::add(a, b)); }
    static SHADER_MATH_INLINE freg sub(freg a, freg b) { return O::rounded(ops::sub(a, b)); }
    static SHADER_MATH_INLINE freg mul(freg a, freg b) { return O::rounded(ops::mul(a, b)); }
    static SHADER_MATH_INLINE freg div(freg a, freg b) { return O::rounded(ops::div(a, b)); }
    static SHADER_MATH_INLINE freg even(freg a, freg b) { return ops::even(a, b); }
    static SHADER_MATH_INLINE freg odd(freg a, freg b) { return ops::odd(a, b); }
    static SHADER_MATH_INLINE freg sqrt(freg a) { return O::rounded(ops::sqrt(a)); }
    // in every lane, the last addition not yet rounded (which leaves its sign)
    template <int N>
    static SHADER_MATH_INLINE freg raw_dot(freg a, freg b) { return O::template sum<N>(mul(a, b)); }
    template <int N>
    static SHADER_MATH_INLINE freg dot(freg a, freg b) { return O::rounded(raw_dot<N>(a, b)); }
};

template <class A, class B>
    requires SameFloatVec<A, B>
SHADER_MATH_INLINE vec_elem_t<A> dot(const A& a0, const B& b0) {
    constexpr int n = vec_size_v<A>;
    using T = vec_elem_t<A>;
    const vec_t<A> a = to_vec(a0);
    const vec_t<A> b = to_vec(b0);
    const vreg<T> products = vops<T>::mul(a.q_, b.q_);
    // four components are added in pairs, as dot_regs (matrix.hpp) does
    if constexpr (n == 4 && requires { vops<T>::sum4(products); }) {
        return vops<T>::sum4(products);
    } else if constexpr (requires { vops<T>::template sum_lanes<n>(products); }) {
        return vops<T>::template sum_lanes<n>(products);
    } else {
        T t[4];
        vops<T>::store4(products, t);
        const T xy = t[0] + t[1];
        if constexpr (n == 2) return xy;
        else if constexpr (n == 3) return xy + t[2];
        else {
            const T zw = t[2] + t[3];  // (a variable: see half_in_float)
            return xy + zw;
        }
    }
}
template <class A, class B>
    requires(FnMixedVec<A, B> && FloatVec<mixed_t<A, B>>)
SHADER_MATH_INLINE auto dot(const A& a, const B& b) {
    using M = mixed_t<A, B>;
    return dot(M(to_vec(a)), M(to_vec(b)));
}

template <class A, class B>
    requires(SameGlslDoubleOrFloatVec<A, B> && vec_size_v<A> == 3)
SHADER_MATH_INLINE auto cross(const A& a0, const B& b0) {
    const vec_t<A> a = to_vec(a0);
    const vec_t<A> b = to_vec(b0);
    using O = vops<vec_elem_t<A>>;
    if constexpr (std::is_same_v<vec_elem_t<A>, float> || (std::is_same_v<vec_elem_t<A>, double> && requires { O::yzx(a.q_); })) {
        // x y z of a x b = yzx(a * yzx(b) - yzx(a) * b): the same products and
        // differences as below, in registers
        return vec_t<A>(O::yzx(O::sub(O::mul(a.q_, O::yzx(b.q_)), O::mul(O::yzx(a.q_), b.q_))));
    } else if constexpr (half_in_float<vec_elem_t<A>>) {
        using H = half_steps<O>;
        const freg x = O::widen(a.q_), y = O::widen(b.q_);
        return vec_t<A>(O::narrow(ops::yzx(ops::sub(H::mul(x, ops::yzx(y)), H::mul(ops::yzx(x), y)))));
    } else {
        // Every product in a statement of its own: written as one expression,
        // a compiler that fuses within an expression rounds one product of each
        // pair and not the other, and cross(v, v) is no longer zero.
        const auto yz = a[1] * b[2], zy = a[2] * b[1];
        const auto zx = a[2] * b[0], xz = a[0] * b[2];
        const auto xy = a[0] * b[1], yx = a[1] * b[0];
        return vec_t<A>(yz - zy, zx - xz, xy - yx);
    }
}
template <class A, class B>
    requires(FnMixedVec<A, B> && vec_size_v<A> == 3 && GlslDoubleOrFloatVec<mixed_t<A, B>>)
SHADER_MATH_INLINE auto cross(const A& a, const B& b) {
    using M = mixed_t<A, B>;
    return cross(M(to_vec(a)), M(to_vec(b)));
}

template <class A>
    requires GlslDoubleOrFloatVec<A>
SHADER_MATH_INLINE vec_elem_t<A> length(const A& a) {
    using T = vec_elem_t<A>;
    if constexpr (half_in_float<T>) {
        const freg v = vops<T>::widen(to_vec(a).q_);
        return vops<T>::template lane_c<0>(vops<T>::narrow(ops::sqrt(half_steps<vops<T>>::template dot<vec_size_v<A>>(v, v))));
    } else if constexpr (std::is_same_v<T, double>) {
        return root(dot(a, a));
    } else {
        return static_cast<T>(root(static_cast<float>(dot(a, a))));
    }
}

template <class A>
    requires GlslDoubleOrFloatVec<A>
SHADER_MATH_INLINE auto normalize(const A& a) {
    using T = vec_elem_t<A>;
    const vec_t<A> v = to_vec(a);
    if constexpr (half_in_float<T>) {
        const freg f = vops<T>::widen(v.q_);
        return vec_t<A>(vops<T>::narrow(ops::div(f, half_steps<vops<T>>::sqrt(half_steps<vops<T>>::template dot<vec_size_v<A>>(f, f)))));
    } else {
        return v / length(v);
    }
}

// ---- component-wise functions (same meaning in both languages) --------------
// abs / min / max / clamp take every vector kind; sign takes float, double,
// half and int vectors (as in both languages, not uint)
template <class A>
    requires VecLike<A>
SHADER_MATH_INLINE auto abs(const A& a) {
    using T = vec_elem_t<A>;
    return vec_t<A>(vops<T>::abs(to_vec(a).q_));
}
// Language-specific spellings (hlsl lerp/frac/rcp/rsqrt/saturate, glsl
// mix/fract/inversesqrt/roundEven) forward to the *_impl cores below from
// their own namespaces so they never leak across languages via ADL.

#define SM_VEC_UNARY_FN(name, fn)                                    \
    template <class A>                                               \
        requires GlslDoubleOrFloatVec<A>                             \
    SHADER_MATH_INLINE auto name(const A& a) {                       \
        using T = vec_elem_t<A>;                                     \
        return vec_t<A>(vops<T>::fn(to_vec(a).q_));                  \
    }

SM_VEC_UNARY_FN(sqrt, sqrt)
SM_VEC_UNARY_FN(floor, rnd_floor)
SM_VEC_UNARY_FN(ceil, rnd_ceil)
SM_VEC_UNARY_FN(trunc, rnd_trunc)
// round sends halves to even, as DXC compiles HLSL round (Round_ne in DXIL,
// RoundEven in SPIR-V). GLSL leaves the halfway direction to the
// implementation, so glsl::round is roundEven too.
SM_VEC_UNARY_FN(round, rnd_even)
SM_VEC_UNARY_FN(round_even_impl, rnd_even)  // glsl::roundEven
#undef SM_VEC_UNARY_FN

#define SM_VEC_MINMAX_FN(name)                                                 \
    template <class A, class B>                                                \
        requires SameVec<A, B>                                                 \
    SHADER_MATH_INLINE auto name(const A& a, const B& b) {                     \
        using T = vec_elem_t<A>;                                               \
        return vec_t<A>(vops<T>::name(to_vec(a).q_, to_vec(b).q_));            \
    }                                                                          \
    template <class A, class B>                                                \
        requires FnMixedVec<A, B>                                              \
    SHADER_MATH_INLINE auto name(const A& a, const B& b) {                     \
        using M = mixed_t<A, B>;                                               \
        return name(M(to_vec(a)), M(to_vec(b)));                               \
    }                                                                          \
    template <class A, class S>                                                \
        requires FnVecScalar<S, A>                                             \
    SHADER_MATH_INLINE auto name(const A& a, const S& s) {                     \
        using T = vec_elem_t<A>;                                               \
        return vec_t<A>(                                                       \
            vops<T>::name(to_vec(a).q_, vops<T>::splat(static_cast<T>(s))));   \
    }                                                                          \
    template <class A, class S>                                                \
        requires PromotingScalar<S, A>                                         \
    SHADER_MATH_INLINE auto name(const A& a, const S& s) {                     \
        using R = int_scalar_op_t<A, S>;                                       \
        return name(fvec<vec_size_v<A>, R, vec_lang_t<A>>(to_vec(a)), static_cast<R>(s)); \
    }

SM_VEC_MINMAX_FN(min)
SM_VEC_MINMAX_FN(max)
#undef SM_VEC_MINMAX_FN

// sign: -1 / 0 / +1 as the same vector type in both languages (HLSL's int
// return type is intentionally not replicated). sign(NaN) == 0.
template <class A>
    requires(VecLike<A> && !std::is_same_v<vec_elem_t<A>, std::uint32_t>)
SHADER_MATH_INLINE auto sign(const A& a) {
    using T = vec_elem_t<A>;
    const auto v = to_vec(a).q_;
    const auto zero = vops<T>::zero();
    const auto one = vops<T>::splat(T(1.0f));
    return vec_t<A>(vops<T>::sub(vops<T>::sel(vops<T>::cmp_gt(v, zero), one, zero),
                                   vops<T>::sel(vops<T>::cmp_lt(v, zero), one, zero)));
}

template <class T>
SHADER_MATH_INLINE vreg<T> clamp_core(vreg<T> x, vreg<T> lo, vreg<T> hi) {
    using O = vops<T>;
    if constexpr (half_in_float<T>)
        return O::narrow(ops::min(ops::max(O::widen(x), O::widen(lo)), O::widen(hi)));
    else
        return O::min(O::max(x, lo), hi);
}
template <class A, class B, class C>
    requires(SameVec<A, B> && SameVec<A, C>)
SHADER_MATH_INLINE auto clamp(const A& x, const B& lo, const C& hi) {
    using T = vec_elem_t<A>;
    return vec_t<A>(
        clamp_core<T>(to_vec(x).q_, to_vec(lo).q_, to_vec(hi).q_));
}
template <class A, class B, class C>
    requires FnMixedVec3<A, B, C>
SHADER_MATH_INLINE auto clamp(const A& x, const B& lo, const C& hi) {
    using M = mixed3_t<A, B, C>;
    return clamp(M(to_vec(x)), M(to_vec(lo)), M(to_vec(hi)));
}
template <class A, class SL, class SH>
    requires(FnVecScalar<SL, A> && FnVecScalar<SH, A>)
SHADER_MATH_INLINE auto clamp(const A& x, const SL& lo, const SH& hi) {
    using T = vec_elem_t<A>;
    return vec_t<A>(clamp_core<T>(to_vec(x).q_, vops<T>::splat(static_cast<T>(lo)),
                                  vops<T>::splat(static_cast<T>(hi))));
}
template <class A, class SL, class SH>
    requires(FnScalarOf<SL, A> && FnScalarOf<SH, A> && PromotingScalars<A, SL, SH>)
SHADER_MATH_INLINE auto clamp(const A& x, const SL& lo, const SH& hi) {
    using R = int_scalar_op_t<A, SL, SH>;
    return clamp(fvec<vec_size_v<A>, R, vec_lang_t<A>>(to_vec(x)), static_cast<R>(lo), static_cast<R>(hi));
}

// hlsl::saturate (GLSL has no saturate; use clamp(x, 0.0, 1.0))
template <class A>
    requires FloatVec<A>
SHADER_MATH_INLINE auto saturate_impl(const A& a) {
    using T = vec_elem_t<A>;
    if constexpr (half_in_float<T>)
        return vec_t<A>(vops<T>::narrow(ops::min(ops::max(vops<T>::widen(to_vec(a).q_), ops::zero()), ops::splat(1.0f))));
    else
        return vec_t<A>(vops<T>::min(vops<T>::max(to_vec(a).q_, vops<T>::zero()),
                                     vops<T>::splat(T(1.0f))));
}

// hlsl::lerp: a + t*(b - a), the form DXC emits for DXIL; fmadd path (rounding
// differs with FMA). Double arguments lower through float in hlsl.hpp.
template <class T>
SHADER_MATH_INLINE vreg<T> lerp_core(vreg<T> a, vreg<T> b, vreg<T> t) {
    using O = vops<T>;
    if constexpr (half_in_float<T>) {
        const freg x = O::widen(a);
        return O::narrow(ops::fmadd(O::widen(t), half_steps<O>::sub(O::widen(b), x), x));
    } else {
        return O::fmadd(t, O::sub(b, a), a);
    }
}
template <class A, class B, class C>
    requires(SameNonDoubleFloatVec<A, B> && SameVec<A, C>)
SHADER_MATH_INLINE auto lerp_impl(const A& a, const B& b, const C& t) {
    using T = vec_elem_t<A>;
    return vec_t<A>(lerp_core<T>(to_vec(a).q_, to_vec(b).q_, to_vec(t).q_));
}
template <class A, class B, class S>
    requires(SameNonDoubleFloatVec<A, B> && FnScalarOf<S, A>)
SHADER_MATH_INLINE auto lerp_impl(const A& a, const B& b, const S& t) {
    using T = vec_elem_t<A>;
    return vec_t<A>(lerp_core<T>(to_vec(a).q_, to_vec(b).q_, vops<T>::splat(static_cast<T>(t))));
}

// glsl::mix: x * (1 - a) + y * a, the formula GLSL defines mix by. Exact at
// both ends (mix(x, y, 1) = y even when |x| is much larger than |y|).
template <class T>
SHADER_MATH_INLINE vreg<T> mix_core(vreg<T> x, vreg<T> y, vreg<T> a) {
    using O = vops<T>;
    if constexpr (half_in_float<T>) {
        using H = half_steps<O>;
        const freg t = O::widen(a), rest = H::sub(ops::splat(1.0f), t);
        return O::narrow(ops::add(H::mul(O::widen(x), rest), H::mul(O::widen(y), t)));
    } else {
        return O::add(O::mul(x, O::sub(O::splat(T(1.0f)), a)), O::mul(y, a));
    }
}
template <class A, class B, class C>
    requires(SameFloatVec<A, B> && SameVec<A, C>)
SHADER_MATH_INLINE auto mix_impl(const A& x, const B& y, const C& a) {
    using T = vec_elem_t<A>;
    return vec_t<A>(mix_core<T>(to_vec(x).q_, to_vec(y).q_, to_vec(a).q_));
}
template <class A, class B, class C>
    requires(FnMixedVec3<A, B, C> && FloatVec<mixed3_t<A, B, C>>)
SHADER_MATH_INLINE auto mix_impl(const A& x, const B& y, const C& a) {
    using M = mixed3_t<A, B, C>;
    return mix_impl(M(to_vec(x)), M(to_vec(y)), M(to_vec(a)));
}
template <class A, class B, class S>
    requires(SameFloatVec<A, B> && FnScalarOf<S, A>)
SHADER_MATH_INLINE auto mix_impl(const A& x, const B& y, const S& a) {
    using T = vec_elem_t<A>;
    return vec_t<A>(
        mix_core<T>(to_vec(x).q_, to_vec(y).q_, vops<T>::splat(static_cast<T>(a))));
}
template <class A, class B, class S>
    requires(FnMixedVec<A, B> && FloatVec<mixed_t<A, B>> &&
             FnScalarOf<S, mixed_t<A, B>>)
SHADER_MATH_INLINE auto mix_impl(const A& x, const B& y, const S& a) {
    using M = mixed_t<A, B>;
    return mix_impl(M(to_vec(x)), M(to_vec(y)), a);
}

// step(edge, x): x < edge ? 0 : 1 (note the edge-first argument order), so 1
// when either is NaN, as DXC and glslang compile it
template <class A, class B>
    requires SameGlslDoubleOrFloatVec<A, B>
SHADER_MATH_INLINE auto step(const A& edge, const B& x) {
    using T = vec_elem_t<A>;
    return vec_t<A>(vops<T>::sel(vops<T>::cmp_lt(to_vec(x).q_, to_vec(edge).q_), vops<T>::zero(),
                                 vops<T>::splat(T(1.0f))));
}
template <class A, class B>
    requires(FnMixedVec<A, B> && GlslDoubleOrFloatVec<mixed_t<A, B>>)
SHADER_MATH_INLINE auto step(const A& edge, const B& x) {
    using M = mixed_t<A, B>;
    return step(M(to_vec(edge)), M(to_vec(x)));
}
template <class S, class B>
    requires(GlslDoubleOrFloatVec<B> && FnScalarOf<S, B>)
SHADER_MATH_INLINE auto step(const S& edge, const B& x) {
    using T = vec_elem_t<B>;
    return vec_t<B>(
        vops<T>::sel(vops<T>::cmp_lt(to_vec(x).q_, vops<T>::splat(static_cast<T>(edge))),
                     vops<T>::zero(), vops<T>::splat(T(1.0f))));
}

// smoothstep(lo, hi, x): undefined for lo == hi (division by zero)
template <class T>
SHADER_MATH_INLINE vreg<T> smoothstep_core(vreg<T> lo, vreg<T> hi, vreg<T> x) {
    using O = vops<T>;
    // t*t*(3 - 2t)
    if constexpr (half_in_float<T>) {
        using H = half_steps<O>;
        const freg from = O::widen(lo);
        const freg d = H::div(H::sub(O::widen(x), from), H::sub(O::widen(hi), from));
        const freg t = ops::min(ops::max(d, ops::zero()), ops::splat(1.0f));
        return O::narrow(ops::mul(H::mul(t, t), O::rounded(ops::fmadd(ops::splat(-2.0f), t, ops::splat(3.0f)))));
    } else {
        const vreg<T> d = O::div(O::sub(x, lo), O::sub(hi, lo));
        const vreg<T> t = O::min(O::max(d, O::zero()), O::splat(T(1.0f)));
        return O::mul(O::mul(t, t), O::fmadd(O::splat(T(-2.0f)), t, O::splat(T(3.0f))));
    }
}
template <class A, class B, class C>
    requires(SameGlslDoubleOrFloatVec<A, B> && SameVec<A, C>)
SHADER_MATH_INLINE auto smoothstep(const A& lo, const B& hi, const C& x) {
    using T = vec_elem_t<A>;
    return vec_t<A>(smoothstep_core<T>(to_vec(lo).q_, to_vec(hi).q_, to_vec(x).q_));
}
template <class A, class B, class C>
    requires(FnMixedVec3<A, B, C> && GlslDoubleOrFloatVec<mixed3_t<A, B, C>>)
SHADER_MATH_INLINE auto smoothstep(const A& lo, const B& hi, const C& x) {
    using M = mixed3_t<A, B, C>;
    return smoothstep(M(to_vec(lo)), M(to_vec(hi)), M(to_vec(x)));
}
template <class SL, class SH, class C>
    requires(GlslDoubleOrFloatVec<C> && FnScalarOf<SL, C> && FnScalarOf<SH, C>)
SHADER_MATH_INLINE auto smoothstep(const SL& lo, const SH& hi, const C& x) {
    using T = vec_elem_t<C>;
    return vec_t<C>(smoothstep_core<T>(vops<T>::splat(static_cast<T>(lo)),
                                         vops<T>::splat(static_cast<T>(hi)), to_vec(x).q_));
}

// hlsl::frac / glsl::fract: x - floor(x)
template <class A>
    requires GlslDoubleOrFloatVec<A>
SHADER_MATH_INLINE auto fract_impl(const A& a) {
    using T = vec_elem_t<A>;
    const auto v = to_vec(a).q_;
    if constexpr (half_in_float<T>) {
        const freg f = vops<T>::widen(v);
        return vec_t<A>(vops<T>::narrow(ops::sub(f, ops::rnd_floor(f))));
    } else {
        return vec_t<A>(vops<T>::sub(v, vops<T>::rnd_floor(v)));
    }
}

// hlsl::rcp: exact 1/x (the approximate rcpps is NOT used: its precision is
// implementation-defined even across GPUs, which would make results
// impossible to cross-check)
template <class A>
    requires FloatVec<A>
SHADER_MATH_INLINE auto rcp_impl(const A& a) {
    using T = vec_elem_t<A>;
    if constexpr (half_in_float<T>)  // (the constant as a float, here and below)
        return vec_t<A>(vops<T>::narrow(ops::div(ops::splat(1.0f), vops<T>::widen(to_vec(a).q_))));
    else
        return vec_t<A>(vops<T>::div(vops<T>::splat(T(1.0f)), to_vec(a).q_));
}

// hlsl::rsqrt / glsl::inversesqrt: exact 1/sqrt(x) (rsqrtps not used, as above)
template <class A>
    requires GlslDoubleOrFloatVec<A>
SHADER_MATH_INLINE auto rsqrt_impl(const A& a) {
    using T = vec_elem_t<A>;
    if constexpr (half_in_float<T>)
        return vec_t<A>(vops<T>::narrow(ops::div(ops::splat(1.0f), half_steps<vops<T>>::sqrt(vops<T>::widen(to_vec(a).q_)))));
    else
        return vec_t<A>(vops<T>::div(vops<T>::splat(T(1.0f)), vops<T>::sqrt(to_vec(a).q_)));
}

// ---- geometric functions (same meaning in both languages) ------------------
template <class A, class B>
    requires SameGlslDoubleOrFloatVec<A, B>
SHADER_MATH_INLINE vec_elem_t<A> distance(const A& a, const B& b) {
    return length(to_vec(a) - to_vec(b));
}
template <class A, class B>
    requires(FnMixedVec<A, B> && GlslDoubleOrFloatVec<mixed_t<A, B>>)
SHADER_MATH_INLINE auto distance(const A& a, const B& b) {
    using M = mixed_t<A, B>;
    return distance(M(to_vec(a)), M(to_vec(b)));
}

// reflect(i, n) = i - 2 * dot(n, i) * n   (n is expected to be normalized)
template <class A, class B>
    requires SameGlslDoubleOrFloatVec<A, B>
SHADER_MATH_INLINE auto reflect(const A& i0, const B& n0) {
    using T = vec_elem_t<A>;
    const auto i = to_vec(i0);
    const auto nv = to_vec(n0);
    if constexpr (half_in_float<T>) {
        using H = half_steps<vops<T>>;
        const freg x = vops<T>::widen(i.q_), n = vops<T>::widen(nv.q_);
        const freg d = H::template dot<vec_size_v<A>>(n, x);
        return vec_t<A>(vops<T>::narrow(ops::sub(x, H::mul(n, H::add(d, d)))));
    } else {
        return i - nv * (T(2.0f) * dot(nv, i));
    }
}
template <class A, class B>
    requires(FnMixedVec<A, B> && GlslDoubleOrFloatVec<mixed_t<A, B>>)
SHADER_MATH_INLINE auto reflect(const A& i, const B& n) {
    using M = mixed_t<A, B>;
    return reflect(M(to_vec(i)), M(to_vec(n)));
}

// refract(i, n, eta): zero vector on total internal reflection (k < 0)
template <class A, class B, class S>
    requires(SameGlslDoubleOrFloatVec<A, B> && FnScalarOf<S, A>)
SHADER_MATH_INLINE auto refract(const A& i0, const B& n0, const S& eta0) {
    using T = vec_elem_t<A>;
    const vec_t<A> i = to_vec(i0);
    const vec_t<A> nv = to_vec(n0);
    const T eta = static_cast<T>(eta0);
    if constexpr (half_in_float<T>) {
        using H = half_steps<vops<T>>;
        const freg x = vops<T>::widen(i.q_), n = vops<T>::widen(nv.q_), e = vops<T>::widen(vops<T>::splat(eta));
        const freg one = ops::splat(1.0f), d = H::template dot<vec_size_v<A>>(n, x);
        // d * d, d * eta, eta * d and eta * eta
        const freg ddee = ops::even(d, e), p = H::mul(ddee, ops::even(ddee, ddee));
        const freg k = H::sub(one, H::mul(ops::bcast<3>(p), H::sub(one, ops::bcast<0>(p))));
        if (ops::lane_c<0>(k) < 0.0f) return vec_t<A>();
        const freg c = H::add(ops::bcast<1>(p), H::sqrt(k));
        return vec_t<A>(vops<T>::narrow(ops::sub(H::mul(x, e), H::mul(n, c))));
    } else if constexpr (is_half_elem_v<T>) {
        // a variable for each step, so that none is fused or skips its rounding
        const T d = dot(nv, i);
        const T dd = d * d, ee = eta * eta, rest = T(1.0f) - dd, er = ee * rest, k = T(1.0f) - er;
        if (k < T(0.0f)) return vec_t<A>();
        const T ed = eta * d, c = ed + static_cast<T>(std::sqrt(static_cast<float>(k)));
        return i * eta - nv * c;
    } else {
        const T d = dot(nv, i);
        const T k = T(1.0f) - eta * eta * (T(1.0f) - d * d);
        if (k < T(0.0f)) return vec_t<A>();
        if constexpr (std::is_same_v<T, double>)
            return i * eta - nv * (eta * d + std::sqrt(k));
        else
            return i * eta - nv * (eta * d + static_cast<T>(std::sqrt(static_cast<float>(k))));
    }
}
template <class A, class B, class S>
    requires(FnMixedVec<A, B> && GlslDoubleOrFloatVec<mixed_t<A, B>> &&
             FnScalarOf<S, mixed_t<A, B>>)
SHADER_MATH_INLINE auto refract(const A& i, const B& n, const S& eta) {
    using M = mixed_t<A, B>;
    return refract(M(to_vec(i)), M(to_vec(n)), eta);
}

// faceforward(n, i, nref) = dot(nref, i) < 0 ? n : -n
template <class A, class B, class C>
    requires(SameGlslDoubleOrFloatVec<A, B> && SameVec<A, C>)
SHADER_MATH_INLINE auto faceforward(const A& n0, const B& i, const C& nref) {
    using T = vec_elem_t<A>;
    const auto nv = to_vec(n0);
    using O = vops<T>;
    if constexpr (half_in_float<T>) {
        const freg d = half_steps<O>::template raw_dot<vec_size_v<A>>(O::widen(to_vec(nref).q_), O::widen(to_vec(i).q_));
        return vec_t<A>(O::neg_unless(ops::cmp_lt(d, ops::zero()), nv.q_));
    } else {
        const T d = dot(nref, i);
#if defined(SHADER_MATH_ISA_SSE2)
        // a mask where the compiler would branch on the sign, which a processor
        // often cannot predict (clang selects by itself, for float from AVX on)
#  if !defined(__clang__)
        constexpr bool by_mask = true;
#  elif !defined(SHADER_MATH_HAS_AVX)
        constexpr bool by_mask = std::is_same_v<T, float>;
#  else
        constexpr bool by_mask = false;
#  endif
        if constexpr (by_mask) {
            const auto m = O::cmp_lt(O::splat(d), O::zero());
            if constexpr (requires { O::neg_unless(m, nv.q_); }) return vec_t<A>(O::neg_unless(m, nv.q_));
            else return vec_t<A>(O::sel(m, nv.q_, O::neg(nv.q_)));
        }
        else
#endif
        return d < T(0.0f) ? nv : -nv;
    }
}
template <class A, class B, class C>
    requires(FnMixedVec3<A, B, C> && GlslDoubleOrFloatVec<mixed3_t<A, B, C>>)
SHADER_MATH_INLINE auto faceforward(const A& n, const B& i, const C& nref) {
    using M = mixed3_t<A, B, C>;
    return faceforward(M(to_vec(n)), M(to_vec(i)), M(to_vec(nref)));
}

// int / uint dot product (HLSL only; GLSL's dot takes floats): the sum wraps
// like the vector arithmetic
template <class A, class B>
    requires(SameVec<A, B> && IntVec<A>)
SHADER_MATH_INLINE vec_elem_t<A> idot(const A& a0, const B& b0) {
    constexpr int n = vec_size_v<A>;
    using T = vec_elem_t<A>;
    T t[4];
    vops<T>::store4(vops<T>::mul(to_vec(a0).q_, to_vec(b0).q_), t);
    using S = std::conditional_t<(sizeof(T) > 4), std::uint64_t, std::uint32_t>;
    S s = 0u;
    for (int i = 0; i < n; ++i) s += static_cast<S>(static_cast<std::make_unsigned_t<T>>(t[i]));
    return static_cast<T>(s);
}

}  // namespace core

}  // namespace detail
}  // namespace shader_math
