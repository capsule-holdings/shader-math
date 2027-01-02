// Operators on vectors.
// Included exclusively via <shader_math/vector.hpp>; do not include directly.
#pragma once

#if !defined(SHADER_MATH_VECTOR_PARTS)
#  error "shader-math: include <shader_math/vector.hpp> instead of detail/vec_operators.hpp"
#endif

namespace shader_math {
namespace detail {

// a / s and a % s for a scalar s, which 64-bit integers have operations for
template <bool Rem, class T>
SHADER_MATH_INLINE vreg<T> divide_by(const vreg<T>& a, T s) {
    using O = vops<T>;
    if constexpr (requires { O::template divide_by<Rem>(a, s); })
        return O::template divide_by<Rem>(a, s);
    else if constexpr (Rem)
        return O::rem(a, O::splat(s));
    else
        return O::div(a, O::splat(s));
}
// a + s, and s + a with Swap, for a scalar s, which MSVC needs add_splat for
template <bool Swap, class T>
SHADER_MATH_INLINE vreg<T> add_scalar(const vreg<T>& a, T s) {
    using O = vops<T>;
    if constexpr (requires { O::add_splat(a, s); })
        return O::add_splat(a, s);
    else if constexpr (Swap)
        return O::add(O::splat(s), a);
    else
        return O::add(a, O::splat(s));
}
#define SM_BY_SPLAT(fn, a, s) vops<T>::fn(a, vops<T>::splat(s))
#define SM_BY_ADD(fn, a, s) add_scalar<false, T>(a, s)
#define SM_SPLAT_BY(fn, s, b) vops<T>::fn(vops<T>::splat(s), b)
#define SM_ADD_BY(fn, s, b) add_scalar<true, T>(b, s)
#define SM_BY_DIV(fn, a, s) divide_by<false, T>(a, s)
#define SM_BY_REM(fn, a, s) divide_by<true, T>(a, s)

// ---- component-wise vector operators (identical in HLSL and GLSL) ---------
#define SM_VEC_BINOP(sym, fn, by, from)                                                \
    template <class A, class B>                                                        \
        requires SameVec<A, B>                                                         \
    SHADER_MATH_INLINE auto operator sym(const A& a, const B& b) {                     \
        using T = vec_elem_t<A>;                                                       \
        return vec_t<A>(vops<T>::fn(to_vec(a).q_, to_vec(b).q_));                      \
    }                                                                                  \
    template <class A, class S>                                                        \
        requires VecScalar<S, A>                                                       \
    SHADER_MATH_INLINE auto operator sym(const A& a, const S& s)                       \
        SHADER_MATH_WARN_INT_CUT((int_cut_v<S, A> && SHADER_MATH_MAY_CUT(s))) {        \
        using T = vec_elem_t<A>;                                                       \
        return vec_t<A>(by(fn, to_vec(a).q_, static_cast<T>(s)));                      \
    }                                                                                  \
    template <class B, class S>                                                        \
        requires VecScalar<S, B>                                                       \
    SHADER_MATH_INLINE auto operator sym(const S& s, const B& b)                       \
        SHADER_MATH_WARN_INT_CUT((int_cut_v<S, B> && SHADER_MATH_MAY_CUT(s))) {        \
        using T = vec_elem_t<B>;                                                       \
        return vec_t<B>(from(fn, static_cast<T>(s), to_vec(b).q_));                    \
    }

SM_VEC_BINOP(+, add, SM_BY_ADD, SM_ADD_BY)
SM_VEC_BINOP(-, sub, SM_BY_SPLAT, SM_SPLAT_BY)
SM_VEC_BINOP(*, mul, SM_BY_SPLAT, SM_SPLAT_BY)
SM_VEC_BINOP(/, div, SM_BY_DIV, SM_SPLAT_BY)
#undef SM_VEC_BINOP
#undef SM_BY_ADD
#undef SM_ADD_BY
#undef SM_SPLAT_BY

template <class A>
    requires VecLike<A>
SHADER_MATH_INLINE auto operator-(const A& a) {
    using T = vec_elem_t<A>;
    return vec_t<A>(vops<T>::neg(to_vec(a).q_));
}
template <class A>
    requires VecLike<A>
SHADER_MATH_INLINE auto operator+(const A& a) {
    return vec_t<A>(to_vec(a));
}

// ++ / -- add or subtract 1 in every component (both languages)
template <int N, class T, class Lg>
    requires(N >= 2 && !std::is_same_v<T, bool>)
SHADER_MATH_INLINE fvec<N, T, Lg>& operator++(fvec<N, T, Lg>& a) {
    a = a + T(1.0f);
    return a;
}
template <int N, class T, class Lg>
    requires(N >= 2 && !std::is_same_v<T, bool>)
SHADER_MATH_INLINE fvec<N, T, Lg>& operator--(fvec<N, T, Lg>& a) {
    a = a - T(1.0f);
    return a;
}
template <int N, class T, class Lg>
    requires(N >= 2 && !std::is_same_v<T, bool>)
SHADER_MATH_INLINE fvec<N, T, Lg> operator++(fvec<N, T, Lg>& a, int) {
    const fvec<N, T, Lg> old = a;
    a = a + T(1.0f);
    return old;
}
template <int N, class T, class Lg>
    requires(N >= 2 && !std::is_same_v<T, bool>)
SHADER_MATH_INLINE fvec<N, T, Lg> operator--(fvec<N, T, Lg>& a, int) {
    const fvec<N, T, Lg> old = a;
    a = a - T(1.0f);
    return old;
}

#define SM_VEC_COMPOUND(sym)                                                            \
    template <int N, class T, class Lg, class B>                                        \
        requires(is_glsl_v<Lg> && SameVec<fvec<N, T, Lg>, B>)                           \
    SHADER_MATH_INLINE fvec<N, T, Lg>& operator sym##=(fvec<N, T, Lg>& a, const B& b) { \
        a = a sym b;                                                                    \
        return a;                                                                       \
    }                                                                                   \
    template <int N, class T, class Lg, class S>                                        \
        requires(is_glsl_v<Lg> && VecScalar<S, fvec<N, T, Lg>>)                         \
    SHADER_MATH_INLINE fvec<N, T, Lg>& operator sym##=(fvec<N, T, Lg>& a, const S& s) { \
        a = a sym s;                                                                    \
        return a;                                                                       \
    }

SM_VEC_COMPOUND(+)
SM_VEC_COMPOUND(-)
SM_VEC_COMPOUND(*)
SM_VEC_COMPOUND(/)
#undef SM_VEC_COMPOUND

// ---- mixed int / uint / float operands (both languages) ---------------------
// Both operands convert to common_elem_t (int3 + float3 is a float3, int3 +
// uint3 a uint3); an int / uint vector with a floating-point scalar computes
// in float (int3 * 2.5). Compound assignment keeps the left operand's type,
// so it needs the language's implicit conversion back (HLSL int3 += float3
// truncates; GLSL ivec3 += vec3 does not compile).
template <class A, class B>
concept MixedVec = VecOf<A, glsl::lang_tag> && VecLike<B> && (vec_size_v<A> == vec_size_v<B>) &&
                   std::is_same_v<vec_lang_t<A>, vec_lang_t<B>> &&
                   MixedElems<vec_elem_t<A>, vec_elem_t<B>, vec_lang_t<A>>;
template <class A, class B>
using mixed_t = fvec<vec_size_v<A>, common_elem_t<vec_elem_t<A>, vec_elem_t<B>, vec_lang_t<A>>,
                     vec_lang_t<A>>;
template <class A, class B, class C>
using common3_elem_t =
    typename common_elems<vec_lang_t<A>, vec_elem_t<A>, vec_elem_t<B>, vec_elem_t<C>>::type;
template <class A, class B, class C>
concept MixedVec3 =
    VecOf<A, glsl::lang_tag> && VecLike<B> && VecLike<C> && vec_size_v<A> == vec_size_v<B> &&
    vec_size_v<A> == vec_size_v<C> && std::is_same_v<vec_lang_t<A>, vec_lang_t<B>> &&
    std::is_same_v<vec_lang_t<A>, vec_lang_t<C>> &&
    !(std::is_same_v<vec_elem_t<A>, vec_elem_t<B>> &&
      std::is_same_v<vec_elem_t<A>, vec_elem_t<C>>) &&
    !std::is_void_v<common3_elem_t<A, B, C>>;
// T, dependent on Arg: a function template whose body names a vector type of its
// own (gvec<4, uint16_t>) instantiates it, swizzles included, wherever the header
// is read. With gvec<4, lazy_t<uint16_t, A>> only a call does.
template <class T, class Arg>
struct lazy {
    using type = T;
};
template <class T, class Arg>
using lazy_t = typename lazy<T, Arg>::type;
// GLSL functions with float and double overloads: a half argument converts to
// either, so half next to float or a 32- / 64-bit integer is ambiguous
// (max(vec3, f16vec3)). The operators, pow and atan take it.
template <class A>
struct num_elem {
    using type = typename scalar_value<std::remove_cvref_t<A>>::type;
};
template <class A>
    requires(vec_size_v<A> >= 2)
struct num_elem<A> {
    using type = vec_elem_t<A>;
};
template <class A>
using num_elem_t = typename num_elem<A>::type;
template <class A>
inline constexpr bool is_vague_with_half_v =
    std::is_same_v<num_elem_t<A>, float> ||
    (std::is_integral_v<num_elem_t<A>> && sizeof(num_elem_t<A>) >= 4) ||
    std::is_same_v<std::remove_cvref_t<A>, double>;  // a literal: float in GLSL
// ... unless an argument is a double, no literal: then all convert to double
template <class A>
inline constexpr bool is_typed_double_v =
    std::is_same_v<num_elem_t<A>, double> && !std::is_same_v<std::remove_cvref_t<A>, double>;
template <class... As>
inline constexpr bool half_ambiguous_v = (is_half_elem_v<num_elem_t<As>> || ...) &&
                                         (is_vague_with_half_v<As> || ...) && !(is_typed_double_v<As> || ...);
// plain half and literal (or 32- / 64-bit integer) scalars, nothing else
template <class... As>
concept HalfWithLiteral =
    half_ambiguous_v<As...> && ((is_half_elem_v<As> || std::is_same_v<As, double> ||
                                 (std::is_integral_v<As> && sizeof(As) >= 4)) && ...);
// arguments of an integer overload that both fit equally well: int16_t with
// uint16_t converts to int and to uint16_t
template <class... As>
inline constexpr bool int16_ambiguous_v =
    ((is_int_elem_v<num_elem_t<As>> && sizeof(num_elem_t<As>) == 2) && ...) &&
    (std::is_signed_v<num_elem_t<As>> || ...) && (std::is_unsigned_v<num_elem_t<As>> || ...);
// a 64-bit integer next to float or half: the functions convert both to double
template <class... As>
inline constexpr bool double_only_v =
    ((is_int_elem_v<num_elem_t<As>> && sizeof(num_elem_t<As>) == 8) || ...) &&
    ((std::is_same_v<num_elem_t<As>, float> || is_half_elem_v<num_elem_t<As>>) || ...);
template <class Lg, class... As>
concept FnArgs = !is_glsl_v<Lg> || (!half_ambiguous_v<As...> && !double_only_v<As...>);
template <class A, class B>
concept FnMixedVec = MixedVec<A, B> && FnArgs<vec_lang_t<A>, A, B>;
template <class A, class B, class C>
concept FnMixedVec3 = MixedVec3<A, B, C> && FnArgs<vec_lang_t<A>, A, B, C>;
template <class S, class A>
concept FnScalarOf = ScalarOf<S, A> && FnArgs<vec_lang_t<A>, A, S>;
template <class S, class A>
concept FnVecScalar = VecScalar<S, A> && FnArgs<vec_lang_t<A>, A, S>;
template <class A, class B, class C>
using mixed3_t = fvec<vec_size_v<A>, common3_elem_t<A, B, C>, vec_lang_t<A>>;
template <class A>
using float_vec_t = fvec<vec_size_v<A>, float, vec_lang_t<A>>;
template <class A, class S>
constexpr auto float_scalar_elem() {
    using V = typename scalar_value<std::remove_cvref_t<S>>::type;
    if constexpr (std::is_same_v<V, double> && std::is_class_v<std::remove_cvref_t<S>>) {
        // one component of a double vector is no literal
        return std::type_identity<
            std::conditional_t<std::is_same_v<vec_elem_t<A>, double>, void, double>>{};
    } else if constexpr (HalfVec<A>) {
        using R = half_scalar_t<S, vec_lang_t<A>>;
        return std::type_identity<std::conditional_t<is_half_elem_v<R>, void, R>>{};
    } else if constexpr (!IntVec<A>) {
        return std::type_identity<void>{};
    } else if constexpr (is_half_elem_v<V>) {
        return std::type_identity<common_elem_t<vec_elem_t<A>, V, vec_lang_t<A>>>{};
    } else if constexpr (std::is_same_v<V, double> && sizeof(vec_elem_t<A>) == 8) {
        // no literal: i64vec3 * 1.5 does not compile in GLSL, only a double does
        return std::type_identity<double>{};
    } else {
        return std::type_identity<
            std::conditional_t<std::is_floating_point_v<V> &&
                                   implicit_elem_v<vec_elem_t<A>, float, vec_lang_t<A>>,
                               float, void>>{};
    }
}
// The floating-point element type an int / uint or half vector A takes on next
// to the scalar S (int3 * 2.5, half3 * 2.0f); void where it keeps its own
template <class A, class S>
using float_scalar_t = typename decltype(float_scalar_elem<A, S>())::type;
template <class A, class S>
using float_scalar_vec_t = fvec<vec_size_v<A>, float_scalar_t<A, S>, vec_lang_t<A>>;
template <class A, class S>
concept FloatingScalar = VecOf<A, glsl::lang_tag> && !VecLike<S> && !std::is_void_v<float_scalar_t<A, S>>;
// any scalar vector A takes next to it, keeping its element type or not
template <class S, class A>
concept AnyScalarOf = ScalarOf<S, A> || FloatingScalar<A, S>;
#define SM_MIXED_BINOP(sym)                                                         \
    template <class A, class B>                                                     \
        requires MixedVec<A, B>                                                     \
    SHADER_MATH_INLINE auto operator sym(const A& a, const B& b) {                  \
        using R = mixed_t<A, B>;                                                    \
        return R(to_vec(a)) sym R(to_vec(b));                                       \
    }                                                                               \
    template <class A, class S>                                                     \
        requires FloatingScalar<A, S>                                               \
    SHADER_MATH_INLINE auto operator sym(const A& a, const S& s) {                  \
        return float_scalar_vec_t<A, S>(to_vec(a)) sym static_cast<float_scalar_t<A, S>>(s); \
    }                                                                               \
    template <class B, class S>                                                     \
        requires FloatingScalar<B, S>                                               \
    SHADER_MATH_INLINE auto operator sym(const S& s, const B& b) {                  \
        return static_cast<float_scalar_t<B, S>>(s) sym float_scalar_vec_t<B, S>(to_vec(b)); \
    }                                                                               \
    template <class A, class S>                                                     \
        requires PromotingScalar<S, A>                                              \
    SHADER_MATH_INLINE auto operator sym(const A& a, const S& s) {                  \
        using R = int_scalar_op_t<A, S>;                                            \
        return fvec<vec_size_v<A>, R, vec_lang_t<A>>(to_vec(a)) sym static_cast<R>(s); \
    }                                                                               \
    template <class B, class S>                                                     \
        requires PromotingScalar<S, B>                                              \
    SHADER_MATH_INLINE auto operator sym(const S& s, const B& b) {                  \
        using R = int_scalar_op_t<B, S>;                                            \
        return static_cast<R>(s) sym fvec<vec_size_v<B>, R, vec_lang_t<B>>(to_vec(b)); \
    }                                                                               \
    template <int N, class T, class Lg, class B>                                    \
        requires((MixedVec<fvec<N, T, Lg>, B> || FloatingScalar<fvec<N, T, Lg>, B>    || \
                  PromotingScalar<B, fvec<N, T, Lg>>) &&                            \
                 requires(const fvec<N, T, Lg>& a, const B& b) {                    \
                     { a sym b } -> std::convertible_to<fvec<N, T, Lg>>;            \
                 })                                                                 \
    SHADER_MATH_INLINE fvec<N, T, Lg>& operator sym##=(fvec<N, T, Lg>& a, const B& b) { \
        a = a sym b;                                                                \
        return a;                                                                   \
    }
SM_MIXED_BINOP(+)
SM_MIXED_BINOP(-)
SM_MIXED_BINOP(*)
SM_MIXED_BINOP(/)
#undef SM_MIXED_BINOP

// ---- integer operators (int / uint vectors, both languages) ----------------
// % truncates like / (the sign follows the dividend); x / 0, x % 0 and
// INT_MIN / -1 have the results of detail/int_lane.hpp
#define SM_INT_BINOP(sym, fn, by)                                                      \
    template <class A, class B>                                                        \
        requires(SameVec<A, B> && IntVec<A>)                                           \
    SHADER_MATH_INLINE auto operator sym(const A& a, const B& b) {                     \
        using T = vec_elem_t<A>;                                                       \
        return vec_t<A>(vops<T>::fn(to_vec(a).q_, to_vec(b).q_));                      \
    }                                                                                  \
    template <class A, class S>                                                        \
        requires(IntVec<A> && VecScalar<S, A>)                                         \
    SHADER_MATH_INLINE auto operator sym(const A& a, const S& s)                       \
        SHADER_MATH_WARN_INT_CUT((int_cut_v<S, A> && SHADER_MATH_MAY_CUT(s))) {        \
        using T = vec_elem_t<A>;                                                       \
        return vec_t<A>(by(fn, to_vec(a).q_, static_cast<T>(s)));                      \
    }                                                                                  \
    template <class B, class S>                                                        \
        requires(IntVec<B> && VecScalar<S, B>)                                         \
    SHADER_MATH_INLINE auto operator sym(const S& s, const B& b)                       \
        SHADER_MATH_WARN_INT_CUT((int_cut_v<S, B> && SHADER_MATH_MAY_CUT(s))) {        \
        using T = vec_elem_t<B>;                                                       \
        return vec_t<B>(vops<T>::fn(vops<T>::splat(static_cast<T>(s)), to_vec(b).q_)); \
    }
SM_INT_BINOP(%, rem, SM_BY_REM)
SM_INT_BINOP(&, band, SM_BY_SPLAT)
SM_INT_BINOP(|, bor, SM_BY_SPLAT)
SM_INT_BINOP(^, bxor, SM_BY_SPLAT)
#undef SM_INT_BINOP
#undef SM_BY_SPLAT
#undef SM_BY_DIV
#undef SM_BY_REM
// int with uint: both convert to uint
#define SM_MIXED_INT_BINOP(sym)                                                     \
    template <class A, class B>                                                     \
        requires(MixedVec<A, B> && IntVec<A> && IntVec<B>)                          \
    SHADER_MATH_INLINE auto operator sym(const A& a, const B& b) {                  \
        using R = mixed_t<A, B>;                                                    \
        return R(to_vec(a)) sym R(to_vec(b));                                       \
    }                                                                               \
    template <class A, class S>                                                     \
        requires PromotingScalar<S, A>                                              \
    SHADER_MATH_INLINE auto operator sym(const A& a, const S& s) {                  \
        using R = int_scalar_op_t<A, S>;                                            \
        return fvec<vec_size_v<A>, R, vec_lang_t<A>>(to_vec(a)) sym static_cast<R>(s); \
    }                                                                               \
    template <class B, class S>                                                     \
        requires PromotingScalar<S, B>                                              \
    SHADER_MATH_INLINE auto operator sym(const S& s, const B& b) {                  \
        using R = int_scalar_op_t<B, S>;                                            \
        return static_cast<R>(s) sym fvec<vec_size_v<B>, R, vec_lang_t<B>>(to_vec(b)); \
    }
SM_MIXED_INT_BINOP(%)
SM_MIXED_INT_BINOP(&)
SM_MIXED_INT_BINOP(|)
SM_MIXED_INT_BINOP(^)
#undef SM_MIXED_INT_BINOP

template <class A>
    requires IntVec<A>
SHADER_MATH_INLINE auto operator~(const A& a) {
    using T = vec_elem_t<A>;
    return vec_t<A>(vops<T>::bnot(to_vec(a).q_));
}

// << / >>: the result has the left operand's type; the count is a vector of
// the same width and language (integers of any size) or an integer scalar,
// taken modulo the size in bits. >> is arithmetic on int, logical on uint.
template <class A, class B>
concept ShiftCount = IntVec<A> && is_glsl_v<vec_lang_t<A>> && IntVec<B> && vec_size_v<A> == vec_size_v<B> &&
                     std::is_same_v<vec_lang_t<A>, vec_lang_t<B>>;
#define SM_INT_SHIFT(sym, fn)                                                          \
    template <class A, class B>                                                        \
        requires ShiftCount<A, B>                                                      \
    SHADER_MATH_INLINE auto operator sym(const A& a, const B& n) {                     \
        using T = vec_elem_t<A>;                                                       \
        return vec_t<A>(vops<T>::fn(to_vec(a).q_, vec_t<A>(to_vec(n)).q_));             \
    }                                                                                  \
    template <class A, class S>                                                        \
        requires(IntVec<A> && is_glsl_v<vec_lang_t<A>> && !VecLike<S> && is_int_elem_v<num_elem_t<S>>) \
    SHADER_MATH_INLINE auto operator sym(const A& a, const S& n) {                     \
        using T = vec_elem_t<A>;                                                       \
        return vec_t<A>(vops<T>::fn(to_vec(a).q_, vops<T>::splat(static_cast<T>(n)))); \
    }
SM_INT_SHIFT(<<, shl)
SM_INT_SHIFT(>>, shr)
#undef SM_INT_SHIFT

#define SM_INT_COMPOUND(sym)                                                            \
    template <int N, class T, class Lg, class B>                                        \
        requires(is_glsl_v<Lg> && is_int_elem_v<T> && requires(const fvec<N, T, Lg>& a, const B& b) { \
            { a sym b } -> std::convertible_to<fvec<N, T, Lg>>;                         \
        })                                                                              \
    SHADER_MATH_INLINE fvec<N, T, Lg>& operator sym##=(fvec<N, T, Lg>& a, const B& b) { \
        a = a sym b;                                                                    \
        return a;                                                                       \
    }
SM_INT_COMPOUND(%)
SM_INT_COMPOUND(&)
SM_INT_COMPOUND(|)
SM_INT_COMPOUND(^)
SM_INT_COMPOUND(<<)
SM_INT_COMPOUND(>>)
#undef SM_INT_COMPOUND

}  // namespace detail
}  // namespace shader_math
