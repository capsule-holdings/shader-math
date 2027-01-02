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
        else return xy + (t[2] + t[3]);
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
    if constexpr (std::is_same_v<T, double>)
        return std::sqrt(dot(a, a));
    else
        return static_cast<T>(std::sqrt(static_cast<float>(dot(a, a))));
}

template <class A>
    requires GlslDoubleOrFloatVec<A>
SHADER_MATH_INLINE auto normalize(const A& a) {
    const vec_t<A> v = to_vec(a);
    return v / length(v);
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

template <class A, class B, class C>
    requires(SameVec<A, B> && SameVec<A, C>)
SHADER_MATH_INLINE auto clamp(const A& x, const B& lo, const C& hi) {
    using T = vec_elem_t<A>;
    return vec_t<A>(
        vops<T>::min(vops<T>::max(to_vec(x).q_, to_vec(lo).q_), to_vec(hi).q_));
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
    return vec_t<A>(vops<T>::min(
        vops<T>::max(to_vec(x).q_, vops<T>::splat(static_cast<T>(lo))),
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
    return vec_t<A>(vops<T>::min(vops<T>::max(to_vec(a).q_, vops<T>::zero()),
                                   vops<T>::splat(T(1.0f))));
}

// hlsl::lerp: a + t*(b - a), the form DXC emits for DXIL; fmadd path (rounding
// differs with FMA). Double arguments lower through float in hlsl.hpp.
template <class A, class B, class C>
    requires(SameNonDoubleFloatVec<A, B> && SameVec<A, C>)
SHADER_MATH_INLINE auto lerp_impl(const A& a, const B& b, const C& t) {
    using T = vec_elem_t<A>;
    const auto av = to_vec(a).q_;
    return vec_t<A>(vops<T>::fmadd(to_vec(t).q_, vops<T>::sub(to_vec(b).q_, av), av));
}
template <class A, class B, class S>
    requires(SameNonDoubleFloatVec<A, B> && FnScalarOf<S, A>)
SHADER_MATH_INLINE auto lerp_impl(const A& a, const B& b, const S& t) {
    using T = vec_elem_t<A>;
    const auto av = to_vec(a).q_;
    return vec_t<A>(vops<T>::fmadd(vops<T>::splat(static_cast<T>(t)),
                                     vops<T>::sub(to_vec(b).q_, av), av));
}

// glsl::mix: x * (1 - a) + y * a, the formula GLSL defines mix by. Exact at
// both ends (mix(x, y, 1) = y even when |x| is much larger than |y|).
template <class T>
SHADER_MATH_INLINE vreg<T> mix_core(vreg<T> x, vreg<T> y, vreg<T> a) {
    return vops<T>::add(vops<T>::mul(x, vops<T>::sub(vops<T>::splat(T(1.0f)), a)),
                        vops<T>::mul(y, a));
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
    const vreg<T> d = vops<T>::div(vops<T>::sub(x, lo), vops<T>::sub(hi, lo));
    const vreg<T> t =
        vops<T>::min(vops<T>::max(d, vops<T>::zero()), vops<T>::splat(T(1.0f)));
    // t*t*(3 - 2t)
    return vops<T>::mul(vops<T>::mul(t, t),
                        vops<T>::fmadd(vops<T>::splat(T(-2.0f)), t, vops<T>::splat(T(3.0f))));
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
    return vec_t<A>(vops<T>::sub(v, vops<T>::rnd_floor(v)));
}

// hlsl::rcp: exact 1/x (the approximate rcpps is NOT used: its precision is
// implementation-defined even across GPUs, which would make results
// impossible to cross-check)
template <class A>
    requires FloatVec<A>
SHADER_MATH_INLINE auto rcp_impl(const A& a) {
    using T = vec_elem_t<A>;
    return vec_t<A>(vops<T>::div(vops<T>::splat(T(1.0f)), to_vec(a).q_));
}

// hlsl::rsqrt / glsl::inversesqrt: exact 1/sqrt(x) (rsqrtps not used, as above)
template <class A>
    requires GlslDoubleOrFloatVec<A>
SHADER_MATH_INLINE auto rsqrt_impl(const A& a) {
    using T = vec_elem_t<A>;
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
    return i - nv * (T(2.0f) * dot(nv, i));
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
    const T d = dot(nv, i);
    const T k = T(1.0f) - eta * eta * (T(1.0f) - d * d);
    if (k < T(0.0f)) return vec_t<A>();
    if constexpr (std::is_same_v<T, double>)
        return i * eta - nv * (eta * d + std::sqrt(k));
    else
        return i * eta - nv * (eta * d + static_cast<T>(std::sqrt(static_cast<float>(k))));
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
    return dot(nref, i) < T(0.0f) ? nv : -nv;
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
