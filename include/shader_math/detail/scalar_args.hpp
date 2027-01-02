// Shader functions on scalars, and the macros that put the shared functions
// under the names of a language namespace.
// Included exclusively via <shader_math/vector.hpp>; do not include directly.
#pragma once

#if !defined(SHADER_MATH_VECTOR_PARTS)
#  error "shader-math: include <shader_math/vector.hpp> instead of detail/scalar_args.hpp"
#endif

namespace shader_math {
namespace detail {

// ---- scalar arguments ---------------------------------------------------------
// Both languages apply their component-wise functions to scalars as well
// (max(dot(n, l), 0.0)). A scalar call has no vector argument and at least
// one float / half element: a float, a half, or a one-component swizzle or
// matrix element (v.x, m._11). The other arguments follow the vector-scalar
// operand rules (any arithmetic type or half next to float, exactly half
// next to half). The call runs the vector function on a one-lane splat, so scalars
// and vectors share every rounding and edge-case rule.
template <class S>
struct scalar_elem {
    using type = void;
};
template <>
struct scalar_elem<float> {
    using type = float;
};
template <>
struct scalar_elem<double> {
    using type = double;
};
#if defined(SHADER_MATH_HAS_HALF)
template <>
struct scalar_elem<half_t> {
    using type = half_t;
};
#endif
template <class T, int N, class Lg, int I>
struct scalar_elem<swz<T, N, Lg, I>> {
    using type = T;
};
#if defined(SHADER_MATH_NESTED_SWIZZLE)
template <class T, int N, class Lg, int J>
struct scalar_elem<nswz<T, N, Lg, J>> {
    using type = T;
};
#endif

// A non-literal double scalar (component proxy or double1) keeps double
// precision next to float, whereas a plain double literal (1.0) defers to any
// non-double scalar_elem (float, half, int component) so clamp(s, 0.0, 1.0),
// step(0.5, s) and max(1.0, s) stay float while max(1.0, 2.0) resolves to
// double.
template <class S>
inline constexpr bool is_double_proxy_v =
    !std::is_same_v<std::remove_cvref_t<S>, double> &&
    std::is_same_v<typename scalar_elem<std::remove_cvref_t<S>>::type, double>;

// Language tag carried by a scalar proxy (swz / fvec<1> / mswz), or void for
// plain C++ scalars.
template <class S>
struct scalar_lang {
    using type = void;
};
template <class T, int N, class Lg, int I>
struct scalar_lang<swz<T, N, Lg, I>> {
    using type = Lg;
};
template <class T, class Lg>
struct scalar_lang<fvec<1, T, Lg>> {
    using type = Lg;
};
#if defined(SHADER_MATH_NESTED_SWIZZLE)
template <class T, int N, class Lg, int J>
struct scalar_lang<nswz<T, N, Lg, J>> {
    using type = Lg;
};
#endif
template <class S>
inline constexpr bool is_glsl_proxy_v =
    std::is_same_v<typename scalar_lang<std::remove_cvref_t<S>>::type, glsl::lang_tag>;

template <class... S>
struct scalar_call_elem_plain {
    using type = void;
};
template <class S0, class... S>
struct scalar_call_elem_plain<S0, S...> {
    using U0 = std::remove_cvref_t<S0>;
    using first = typename scalar_elem<U0>::type;
    using rest = typename scalar_call_elem_plain<S...>::type;
    using type = std::conditional_t<
        std::is_void_v<first>, rest,
        std::conditional_t<std::is_same_v<U0, double> && !std::is_void_v<rest>, rest, first>>;
};
template <class... S>
struct scalar_call_lang {
    using type = glsl::lang_tag;
};
template <class S0, class... S>
struct scalar_call_lang<S0, S...> {
    using first = typename scalar_lang<std::remove_cvref_t<S0>>::type;
    using type = std::conditional_t<std::is_void_v<first>,
                                    typename scalar_call_lang<S...>::type, first>;
};
template <class... S>
using scalar_lang_t = typename scalar_call_lang<S...>::type;
// The language of the lanes a scalar call computes in: that of a proxy
// argument, and the internal vectors where every argument is a plain scalar
// (a program that includes one language's header has no vectors of the other)
template <class... S>
using scalar_lane_t = std::conditional_t<
    (std::is_void_v<typename scalar_lang<std::remove_cvref_t<S>>::type> && ...), lane_tag, scalar_lang_t<S...>>;
// Integer components and integer scalars compute in their common type, as the
// vectors do (min(iv.x, 2u) is a uint); T where an argument is no integer
template <class T, class... S>
struct scalar_call_ints {
    using type = T;
};
template <class T, class... S>
    requires(is_int_elem_v<T> && (is_int_scalar_v<typename scalar_value<std::remove_cvref_t<S>>::type> && ...))
struct scalar_call_ints<T, S...> {
    using Lg = scalar_lang_t<S...>;
    using type = typename common_elems<Lg, T, typename decltype(int_scalar_elem<S, T, Lg>())::type...>::type;
};
template <class... S>
struct scalar_call_elem {
    using plain = typename scalar_call_elem_plain<S...>::type;
    static constexpr bool any_float =
        (std::is_same_v<typename scalar_elem<std::remove_cvref_t<S>>::type, float> || ...);
    // half next to a double (a literal) or an integer stays half in HLSL. A
    // GLSL literal is a float, and an int converts to float there, not to half; a
    // 16-bit integer does convert to half.
    static constexpr bool glsl_half =
        is_half_elem_v<plain> && (is_glsl_proxy_v<S> || ...);
    static constexpr bool any_literal = (std::is_same_v<std::remove_cvref_t<S>, double> || ...);
    static constexpr bool any_int =
        ((std::is_integral_v<std::remove_cvref_t<S>> && sizeof(std::remove_cvref_t<S>) != 2) || ...);
    using type = std::conditional_t<
        (is_double_proxy_v<S> || ...), double,
        std::conditional_t<
            is_half_elem_v<plain> && (any_float || (glsl_half && (any_literal || any_int))),
            float, typename scalar_call_ints<plain, S...>::type>>;
};
template <class... S>
using scalar_call_t = typename scalar_call_elem<S...>::type;

template <class S, class T>
concept ScalarArgFor =
    std::is_same_v<typename scalar_elem<std::remove_cvref_t<S>>::type, T> ||
    ((std::is_same_v<T, float> || std::is_same_v<T, double>) &&
     is_half_elem_v<typename scalar_value<std::remove_cvref_t<S>>::type>) ||
    ((std::is_same_v<T, float> || is_half_elem_v<T>) &&
     std::is_arithmetic_v<std::remove_cvref_t<S>>) ||
    (std::is_same_v<T, double> &&
     std::is_arithmetic_v<typename scalar_value<std::remove_cvref_t<S>>::type> &&
     !std::is_same_v<typename scalar_value<std::remove_cvref_t<S>>::type, bool>) ||
    (is_int_elem_v<T> && is_int_scalar_v<typename scalar_value<std::remove_cvref_t<S>>::type>);
template <class... S>
concept ScalarCall = !std::is_void_v<scalar_call_t<S...>> &&
                     (ScalarArgFor<S, scalar_call_t<S...>> && ...);
// ... with a float / double / half element (the floating-point functions)
template <class... S>
concept FloatScalarCall = ScalarCall<S...> && !is_int_elem_v<scalar_call_t<S...>>;
// A 64-bit integer next to a floating-point number: a double in GLSL
template <class T>
inline constexpr bool is_int64_v = is_int_elem_v<T> && sizeof(T) == 8;
template <class... S>
inline constexpr bool int64_with_float_v =
    (is_int64_v<typename scalar_value<std::remove_cvref_t<S>>::type> || ...) &&
    !(is_int_elem_v<typename scalar_value<std::remove_cvref_t<S>>::type> && ...);
// ... of a function of Lg that is not pow or atan (see half_ambiguous_v)
template <class Lg, class... S>
concept FnScalars = !(is_glsl_v<Lg> || (is_glsl_proxy_v<S> || ...)) ||
                    (!half_ambiguous_v<S...> && !int64_with_float_v<S...>);
// Scalar call that keeps double in GLSL / plain-double calls, while HLSL
// double proxies defer to hlsl's float-lowering overloads.
template <class... S>
concept GlslDoubleOrFloatScalarCall =
    FloatScalarCall<S...> &&
    (!std::is_same_v<scalar_call_t<S...>, double> ||
     is_glsl_v<scalar_lang_t<S...>>);

// Lg is the language whose functions run on the lane: each language
// namespace uses its own tag (lang_tag, found unqualified by the macros
// below).
template <class T, class Lg, class S>
SHADER_MATH_INLINE fvec<2, T, Lg> lane1(const S& s) {
    return fvec<2, T, Lg>(static_cast<T>(s));
}
// lane1 for the element type of a scalar call on arguments S...
template <class Lg, class... S, class X>
SHADER_MATH_INLINE fvec<2, scalar_call_t<S...>, Lg> lane_of(const X& x) {
    return lane1<scalar_call_t<S...>, Lg>(x);
}
using lang_tag = hlsl::lang_tag;

// Scalars only, one of them a shader_scalar
template <class... As>
inline constexpr bool shader_scalars_v = (is_shader_scalar_v<As> || ...) && (CvtScalar<As, float> && ...);

// Plain C++ integers of the element types that convert to a common one in Lg
template <class Lg, class A, class... S>
concept PlainInts = is_int_elem_v<A> && (is_int_elem_v<S> && ...) &&
                    is_int_elem_v<typename common_elems<Lg, A, S...>::type>;
// sign gives an int in HLSL and the argument's type in GLSL
template <class Lg, class A>
using sign_elem_t = std::conditional_t<is_glsl_v<Lg>, A, std::int32_t>;

}  // namespace detail
}  // namespace shader_math

// A shared function of detail under a language namespace's name, for that
// language's arguments only (hlsl::dot rejects glsl vectors). The enclosing
// namespace declares lang_tag. Unqualified calls also reach detail's own
// overloads through ADL; either one runs the same detail code.
#define SHADER_MATH_LANG_FORWARD(name)                                                   \
    SHADER_MATH_LANG_FORWARD_IF(name, (::shader_math::detail::FnArgs<lang_tag, As...>))
// ... under a condition on the arguments As
#define SHADER_MATH_LANG_FORWARD_IF(name, cond)                                          \
    template <class... As>                                                               \
        requires(cond && ::shader_math::detail::ArgsOf<lang_tag, std::remove_cvref_t<As>...> && \
                 requires(As&&... as) {                                                  \
                     ::shader_math::detail::core::name(static_cast<As&&>(as)...);              \
                 })                                                                      \
    SHADER_MATH_INLINE decltype(auto) name(As&&... as) {                                 \
        return ::shader_math::detail::core::name(static_cast<As&&>(as)...);                   \
    }

// ... with its constraints as a concept, name_call, which syntax.hpp narrows
#define SHADER_MATH_LANG_FORWARD_CALL(name)                                              \
    template <class... As>                                                               \
    concept name##_call = ::shader_math::detail::FnArgs<lang_tag, As...> &&              \
                          ::shader_math::detail::ArgsOf<lang_tag, std::remove_cvref_t<As>...> && \
                          requires(As&&... as) { ::shader_math::detail::core::name(static_cast<As&&>(as)...); }; \
    template <class... As>                                                               \
        requires name##_call<As...>                                                      \
    SHADER_MATH_INLINE decltype(auto) name(As&&... as) {                                 \
        return ::shader_math::detail::core::name(static_cast<As&&>(as)...);              \
    }

// ... for a function that syntax.hpp overloads for scalar calls with a
// shader_scalar: As&& would be the better match for a variable
#define SHADER_MATH_LANG_FORWARD_FN(name) \
    SHADER_MATH_LANG_FORWARD_FN_IF(name, (::shader_math::detail::FnArgs<lang_tag, As...>))
#define SHADER_MATH_LANG_FORWARD_FN_IF(name, cond) \
    SHADER_MATH_LANG_FORWARD_IF(name, (cond && !::shader_math::detail::shader_scalars_v<std::remove_cvref_t<As>...>))

// Scalar overloads of a component-wise function `name` that has vector
// overloads in the enclosing namespace, which declares lang_tag.
#define SHADER_MATH_SCALAR_LANE(T_, x) ::shader_math::detail::lane1<T_, lang_tag>(x)
// The overloads exist only where the vector function takes the element type
// (sqrt(v.x) on an int vector does not compile, like sqrt on an int vector).
#define SHADER_MATH_SCALAR_FN1(name)                                                  \
    template <class A>                                                                \
        requires(::shader_math::detail::ScalarCall<A> && requires(const A& a) {       \
            name(::shader_math::detail::lane_of<lang_tag, A>(a)); \
        })                                                                            \
    SHADER_MATH_INLINE auto name(const A& a) {                                        \
        using T_ = ::shader_math::detail::scalar_call_t<A>;                           \
        return name(SHADER_MATH_SCALAR_LANE(T_, a))[0];                               \
    }
// ... where core has a path of its own for a scalar. It computes in the type of
// the vector function's result: sin of an int is a float, and in HLSL of a double
#define SHADER_MATH_SCALAR_FN1_BY(name, scalar)                                       \
    template <class A>                                                                \
        requires(::shader_math::detail::ScalarCall<A> && requires(const A& a) {       \
            name(::shader_math::detail::lane_of<lang_tag, A>(a)); \
        })                                                                            \
    SHADER_MATH_INLINE auto name(const A& a) {                                        \
        using T_ = std::remove_cvref_t<decltype(                                      \
            name(::shader_math::detail::lane_of<lang_tag, A>(a))[0])>;                \
        return ::shader_math::detail::core::scalar<T_>(static_cast<T_>(a));           \
    }
// min / max / clamp / sign on plain C++ integers (max(int, int)): a call with
// a vector, a component or a floating-point argument takes the other overloads
#define SHADER_MATH_INT_SCALAR_FNS                                                              \
    template <class A, class B>                                                                 \
        requires ::shader_math::detail::PlainInts<lang_tag, A, B>                               \
    SHADER_MATH_INLINE auto min(const A& a, const B& b) {                                       \
        using T_ = ::shader_math::detail::common_elem_t<A, B, lang_tag>;                        \
        return static_cast<T_>(b) < static_cast<T_>(a) ? static_cast<T_>(b) : static_cast<T_>(a); \
    }                                                                                           \
    template <class A, class B>                                                                 \
        requires ::shader_math::detail::PlainInts<lang_tag, A, B>                               \
    SHADER_MATH_INLINE auto max(const A& a, const B& b) {                                       \
        using T_ = ::shader_math::detail::common_elem_t<A, B, lang_tag>;                        \
        return static_cast<T_>(a) < static_cast<T_>(b) ? static_cast<T_>(b) : static_cast<T_>(a); \
    }                                                                                           \
    template <class A, class B, class C>                                                        \
        requires ::shader_math::detail::PlainInts<lang_tag, A, B, C>                            \
    SHADER_MATH_INLINE auto clamp(const A& x, const B& lo, const C& hi) {                       \
        return min(max(x, lo), hi);                                                             \
    }                                                                                           \
    template <class A>                                                                          \
        requires(::shader_math::detail::PlainInts<lang_tag, A> && std::is_signed_v<A>)          \
    SHADER_MATH_INLINE auto sign(const A& a) {                                                  \
        return static_cast<::shader_math::detail::sign_elem_t<lang_tag, A>>((a > 0) - (a < 0)); \
    }

#define SHADER_MATH_SCALAR_FN2(name) SHADER_MATH_SCALAR_FN2_IF(name, true)
#define SHADER_MATH_SCALAR_FN2_IF(name, cond) \
    template <class A, class B>                                                         \
        requires(::shader_math::detail::ScalarCall<A, B> && cond && requires(const A& a, const B& b) { \
            name(::shader_math::detail::lane_of<lang_tag, A, B>(a),  \
                 ::shader_math::detail::lane_of<lang_tag, A, B>(b)); \
        })                                                                              \
    SHADER_MATH_INLINE auto name(const A& a, const B& b) {                              \
        using T_ = ::shader_math::detail::scalar_call_t<A, B>;                          \
        return name(SHADER_MATH_SCALAR_LANE(T_, a), SHADER_MATH_SCALAR_LANE(T_, b))[0]; \
    }
#define SHADER_MATH_SCALAR_FN2_BY(name, scalar, cond)                                   \
    template <class A, class B>                                                         \
        requires(::shader_math::detail::ScalarCall<A, B> && cond && requires(const A& a, const B& b) { \
            name(::shader_math::detail::lane_of<lang_tag, A, B>(a),  \
                 ::shader_math::detail::lane_of<lang_tag, A, B>(b)); \
        })                                                                              \
    SHADER_MATH_INLINE auto name(const A& a, const B& b) {                              \
        using T_ = std::remove_cvref_t<decltype(                                        \
            name(::shader_math::detail::lane_of<lang_tag, A, B>(a),                     \
                 ::shader_math::detail::lane_of<lang_tag, A, B>(b))[0])>;               \
        return ::shader_math::detail::core::scalar<T_>(static_cast<T_>(a), static_cast<T_>(b)); \
    }
#define SHADER_MATH_SCALAR_FN3(name) SHADER_MATH_SCALAR_FN3_IF(name, true)
#define SHADER_MATH_SCALAR_FN3_IF(name, cond) \
    template <class A, class B, class C>                                              \
        requires(::shader_math::detail::ScalarCall<A, B, C> && cond &&                        \
                 requires(const A& a, const B& b, const C& c) {                       \
                     name(::shader_math::detail::lane_of<lang_tag, A, B, C>(a), \
                          ::shader_math::detail::lane_of<lang_tag, A, B, C>(b), \
                          ::shader_math::detail::lane_of<lang_tag, A, B, C>(c)); \
                 })                                                                   \
    SHADER_MATH_INLINE auto name(const A& a, const B& b, const C& c) {                \
        using T_ = ::shader_math::detail::scalar_call_t<A, B, C>;                     \
        return name(SHADER_MATH_SCALAR_LANE(T_, a), SHADER_MATH_SCALAR_LANE(T_, b),   \
                    SHADER_MATH_SCALAR_LANE(T_, c))[0];                               \
    }

namespace shader_math {
namespace detail {

namespace core {
// Shared scalar overloads preserve the language tag of any proxy
// argument (defaulting to glsl::lang_tag for plain scalars so double calls
// work in GLSL while HLSL double proxies route through hlsl's float-lowering).
#define SM_DETAIL_SCALAR_FN1(name)                                                           \
    template <class A>                                                                       \
        requires(ScalarCall<A> && requires(const A& a) {                                     \
            name(lane_of<scalar_lane_t<A>, A>(a));                                           \
        })                                                                                   \
    SHADER_MATH_INLINE auto name(const A& a) {                                               \
        return name(lane1<scalar_call_t<A>, scalar_lane_t<A>>(a))[0];                        \
    }
#define SM_DETAIL_SCALAR_FN2(name, cond)                                                           \
    template <class A, class B>                                                              \
        requires(ScalarCall<A, B> && cond && requires(const A& a, const B& b) {                      \
            name(lane_of<scalar_lane_t<A, B>, A, B>(a),                                      \
                 lane_of<scalar_lane_t<A, B>, A, B>(b));                                     \
        })                                                                                   \
    SHADER_MATH_INLINE auto name(const A& a, const B& b) {                                   \
        using T_ = scalar_call_t<A, B>;                                                      \
        using Lg_ = scalar_lane_t<A, B>;                                                     \
        return name(lane1<T_, Lg_>(a), lane1<T_, Lg_>(b))[0];                                \
    }
#define SM_DETAIL_SCALAR_FN3(name, cond)                                                           \
    template <class A, class B, class C>                                                     \
        requires(ScalarCall<A, B, C> && cond && requires(const A& a, const B& b, const C& c) {       \
            name(lane_of<scalar_lane_t<A, B, C>, A, B, C>(a),                                \
                 lane_of<scalar_lane_t<A, B, C>, A, B, C>(b),                                \
                 lane_of<scalar_lane_t<A, B, C>, A, B, C>(c));                               \
        })                                                                                   \
    SHADER_MATH_INLINE auto name(const A& a, const B& b, const C& c) {                       \
        using T_ = scalar_call_t<A, B, C>;                                                   \
        using Lg_ = scalar_lane_t<A, B, C>;                                                  \
        return name(lane1<T_, Lg_>(a), lane1<T_, Lg_>(b), lane1<T_, Lg_>(c))[0];             \
    }

SM_DETAIL_SCALAR_FN1(abs)
SM_DETAIL_SCALAR_FN1(ceil)
SM_DETAIL_SCALAR_FN1(degrees)
SM_DETAIL_SCALAR_FN1(floor)
SM_DETAIL_SCALAR_FN1(radians)
SM_DETAIL_SCALAR_FN1(sign)
SM_DETAIL_SCALAR_FN1(sqrt)
SM_DETAIL_SCALAR_FN1(trunc)
// The transcendental functions have a path of their own for a scalar
#define SM_DETAIL_SCALAR_LIBM(name)                                                          \
    template <class A>                                                                       \
        requires(ScalarCall<A> && requires(const A& a) {                                     \
            name(lane_of<scalar_lane_t<A>, A>(a));                                           \
        })                                                                                   \
    SHADER_MATH_INLINE auto name(const A& a) {                                               \
        using T_ = std::remove_cvref_t<decltype(name(lane_of<scalar_lane_t<A>, A>(a))[0])>;  \
        return name##_scalar<T_>(static_cast<T_>(a));                                        \
    }
SM_DETAIL_SCALAR_LIBM(acos)
SM_DETAIL_SCALAR_LIBM(asin)
SM_DETAIL_SCALAR_LIBM(atan)
SM_DETAIL_SCALAR_LIBM(cos)
SM_DETAIL_SCALAR_LIBM(cosh)
SM_DETAIL_SCALAR_LIBM(exp)
SM_DETAIL_SCALAR_LIBM(exp2)
SM_DETAIL_SCALAR_LIBM(log)
SM_DETAIL_SCALAR_LIBM(log2)
SM_DETAIL_SCALAR_LIBM(sin)
SM_DETAIL_SCALAR_LIBM(sinh)
SM_DETAIL_SCALAR_LIBM(tan)
SM_DETAIL_SCALAR_LIBM(tanh)
#undef SM_DETAIL_SCALAR_LIBM
template <class A, class B>
    requires(ScalarCall<A, B> && requires(const A& a, const B& b) {
        pow(lane_of<scalar_lane_t<A, B>, A, B>(a), lane_of<scalar_lane_t<A, B>, A, B>(b));
    })
SHADER_MATH_INLINE auto pow(const A& a, const B& b) {
    using T = std::remove_cvref_t<decltype(
        pow(lane_of<scalar_lane_t<A, B>, A, B>(a), lane_of<scalar_lane_t<A, B>, A, B>(b))[0])>;
    return pow_scalar<T>(static_cast<T>(a), static_cast<T>(b));
}
SM_DETAIL_SCALAR_FN2(max, (FnScalars<hlsl::lang_tag, A, B>))
SM_DETAIL_SCALAR_FN2(min, (FnScalars<hlsl::lang_tag, A, B>))
SM_DETAIL_SCALAR_FN2(step, (FnScalars<hlsl::lang_tag, A, B>))
SM_DETAIL_SCALAR_FN3(clamp, (FnScalars<hlsl::lang_tag, A, B, C>))
SM_DETAIL_SCALAR_FN3(smoothstep, (FnScalars<hlsl::lang_tag, A, B, C>))
#undef SM_DETAIL_SCALAR_FN1
#undef SM_DETAIL_SCALAR_FN2
#undef SM_DETAIL_SCALAR_FN3

// Scalar round of the language namespaces (round(float) / round(half) /
// round(double) live there, not here: a second, identical overload in detail
// would make a call on a component (round(v.x)) ambiguous through ADL). On
// the register directly: a vector here would be instantiated by every
// translation unit that includes the library.
template <class T>
SHADER_MATH_INLINE T round_lane(T a) {
    T t[4];
    vops<T>::store4(vops<T>::rnd_even(vops<T>::splat(a)), t);
    return t[0];
}

// geometric functions on scalars (one-component vectors)
// whether a function of one half computes in float, each step rounded, rather than
// with the half type, whose every operation converts (two or three calls without F16C)
#if defined(SHADER_MATH_HAS_HALF) && defined(SHADER_MATH_ISA_SSE2)
template <class T>
inline constexpr bool half_scalar_in_float = is_half_elem_v<T>;
#else
template <class T>
inline constexpr bool half_scalar_in_float = false;
#endif
// ... and where the plain expression is no faster: with F16C on gcc, and on clang,
// which turns a loop of it into vectors
#if (defined(__GNUC__) || defined(__clang__)) && defined(SHADER_MATH_HAS_F16C)
template <class T>
inline constexpr bool half_scalar_steps = false;
#else
template <class T>
inline constexpr bool half_scalar_steps = half_scalar_in_float<T>;
#endif
template <class A, class B>
    requires(FloatScalarCall<A, B> && FnScalars<hlsl::lang_tag, A, B>)
SHADER_MATH_INLINE auto dot(const A& a, const B& b) {
    using T = scalar_call_t<A, B>;
    if constexpr (half_scalar_in_float<T>)
        return scalar_from_f32<T>(scalar_to_f32(static_cast<T>(a)) * scalar_to_f32(static_cast<T>(b)));
    else
        return static_cast<T>(static_cast<T>(a) * static_cast<T>(b));
}
template <class A>
    requires GlslDoubleOrFloatScalarCall<A>
SHADER_MATH_INLINE auto length(const A& a) {
    return abs(a);
}
template <class A, class B>
    requires(GlslDoubleOrFloatScalarCall<A, B> && FnScalars<hlsl::lang_tag, A, B>)
SHADER_MATH_INLINE auto distance(const A& a, const B& b) {
    using T = scalar_call_t<A, B>;
    if constexpr (half_scalar_in_float<T>)
        return scalar_from_f32<T>(std::fabs(scalar_to_f32(static_cast<T>(a)) - scalar_to_f32(static_cast<T>(b))));
    else
        return abs(static_cast<T>(static_cast<T>(a) - static_cast<T>(b)));
}
// normalize / reflect / refract / faceforward compute in scalars: on a splat
// lane the vector forms would count the value once per lane
template <class A>
    requires GlslDoubleOrFloatScalarCall<A>
SHADER_MATH_INLINE auto normalize(const A& a) {
    using T = scalar_call_t<A>;
    const T v = static_cast<T>(a);
    if constexpr (half_scalar_in_float<T>) {
        const float f = scalar_to_f32(v);
        return scalar_from_f32<T>(f / std::fabs(f));
    } else {
        return static_cast<T>(v / abs(v));
    }
}
template <class A, class B>
    requires(GlslDoubleOrFloatScalarCall<A, B> && FnScalars<hlsl::lang_tag, A, B>)
SHADER_MATH_INLINE auto reflect(const A& i0, const B& n0) {
    using T = scalar_call_t<A, B>;
    const T i = static_cast<T>(i0);
    const T n = static_cast<T>(n0);
    if constexpr (half_scalar_steps<T>) {
        using H = half_steps<vops<T>>;
        const freg x = ops::splat(scalar_to_f32(i)), y = ops::splat(scalar_to_f32(n));
        const freg d = H::mul(y, x);
        return scalar_from_f32<T>(ops::lane(ops::sub(x, H::mul(y, H::add(d, d))), 0));
    } else if constexpr (is_half_elem_v<T>) {  // (each step in half, as in refract)
        const T d = n * i, c = d + d, nc = n * c;
        return static_cast<T>(i - nc);
    } else {
        return static_cast<T>(i - n * (T(2.0f) * (n * i)));
    }
}
template <class A, class B, class S>
    requires(GlslDoubleOrFloatScalarCall<A, B, S> && FnScalars<hlsl::lang_tag, A, B, S>)
SHADER_MATH_INLINE auto refract(const A& i0, const B& n0, const S& eta0) {
    using T = scalar_call_t<A, B, S>;
    const T i = static_cast<T>(i0);
    const T n = static_cast<T>(n0);
    const T eta = static_cast<T>(eta0);
    if constexpr (half_scalar_in_float<T>) {
        using H = half_steps<vops<T>>;
        const freg x = ops::splat(scalar_to_f32(i)), y = ops::splat(scalar_to_f32(n)), e = ops::splat(scalar_to_f32(eta));
        const freg one = ops::splat(1.0f), d = H::mul(y, x);
        const freg k = H::sub(one, H::mul(H::mul(e, e), H::sub(one, H::mul(d, d))));
        if (ops::lane(k, 0) < 0.0f) return T(0.0f);
        const freg c = H::add(H::mul(e, d), H::sqrt(k));
        return scalar_from_f32<T>(ops::lane(ops::sub(H::mul(x, e), H::mul(y, c)), 0));
    } else {
        const T d = n * i;
        if constexpr (is_half_elem_v<T>) {
            // a variable for each step: within an expression _Float16 may keep the
            // excess precision of float, which a GPU does not
            const T dd = d * d, ee = eta * eta, rest = T(1.0f) - dd, er = ee * rest, k = T(1.0f) - er;
            if (k < T(0.0f)) return T(0.0f);
            const T root = static_cast<T>(std::sqrt(static_cast<float>(k)));
            const T ed = eta * d, c = ed + root, ie = i * eta, nc = n * c;
            return static_cast<T>(ie - nc);
        } else {
            const T k = T(1.0f) - eta * eta * (T(1.0f) - d * d);
            if (k < T(0.0f)) return T(0.0f);
            if constexpr (std::is_same_v<T, double>)
                return i * eta - n * (eta * d + std::sqrt(k));
            else {
                const T root = static_cast<T>(std::sqrt(static_cast<float>(k)));
                return static_cast<T>(i * eta - n * (eta * d + root));
            }
        }
    }
}
template <class A, class B, class C>
    requires(GlslDoubleOrFloatScalarCall<A, B, C> && FnScalars<hlsl::lang_tag, A, B, C>)
SHADER_MATH_INLINE auto faceforward(const A& n0, const B& i, const C& nref) {
    using T = scalar_call_t<A, B, C>;
    const T n = static_cast<T>(n0);
    if constexpr (half_scalar_steps<T>) {
        const freg p = ops::splat(scalar_to_f32(static_cast<T>(nref)) * scalar_to_f32(static_cast<T>(i)));
        return ops::lane(vops<T>::rounded(p), 0) < 0.0f ? n : -n;
    } else {
        const T p = static_cast<T>(nref) * static_cast<T>(i);  // (a variable, as in refract)
        return static_cast<T>(p < T(0.0f) ? n : -n);
    }
}
// modf(x, out ip); under its own name, because ADL would find a modf here next
// to the language's own (v.x and the software half are types of detail)
template <class A, class T>
    requires(GlslDoubleOrFloatScalarCall<A> && std::is_same_v<T, scalar_call_t<A>>)
SHADER_MATH_INLINE T modf_scalar(const A& a, T& ip) {
    lvec<2, T> whole;
    const T fr = modf(lane1<T, lane_tag>(a), whole)[0];
    ip = whole[0];
    return fr;
}

}  // namespace core
}  // namespace detail
}  // namespace shader_math
