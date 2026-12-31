// vec_traits of vectors and swizzles, and the concepts the operators and
// functions select their arguments with.
// Included exclusively via <shader_math/vector.hpp>; do not include directly.
#pragma once

#if !defined(SHADER_MATH_VECTOR_PARTS)
#  error "shader-math: include <shader_math/vector.hpp> instead of detail/vec_traits.hpp"
#endif

namespace shader_math {
namespace detail {

// ---- vec_traits / concepts -------------------------------------------------
template <int N, class T, class Lg>
    requires(!std::is_same_v<T, bool> || N == 1)  // bvec_traits has the others
struct vec_traits<fvec<N, T, Lg>> {
    static constexpr int size = N;
    using elem = T;
    using lang = Lg;
    static SHADER_MATH_INLINE const fvec<N, T, Lg>& get(const fvec<N, T, Lg>& v) { return v; }
};
template <class T, int N, class Lg, int... Is>
    requires(sizeof...(Is) >= 2)
struct vec_traits<swz<T, N, Lg, Is...>> {
    static constexpr int size = static_cast<int>(sizeof...(Is));
    using elem = T;
    using lang = Lg;
    static SHADER_MATH_INLINE fvec<size, T, Lg> get(const swz<T, N, Lg, Is...>& s) {
        return fvec<size, T, Lg>(s);
    }
};
#if defined(SHADER_MATH_NESTED_SWIZZLE)
template <class T, int N, class Lg, int... Is>
    requires(sizeof...(Is) >= 2)
struct vec_traits<nswz<T, N, Lg, Is...>> {
    static constexpr int size = static_cast<int>(sizeof...(Is));
    using elem = T;
    using lang = Lg;
    static SHADER_MATH_INLINE fvec<size, T, Lg> get(const nswz<T, N, Lg, Is...>& s) {
        return fvec<size, T, Lg>(s);
    }
};
#endif

template <class V>
concept VecLike = (vec_size_v<V> >= 2);
// A vector (or swizzle) of language Lg
template <class V, class Lg>
concept VecOf = VecLike<V> && std::is_same_v<vec_lang_t<V>, Lg>;
// Every vector operand belongs to language Lg (scalar operands are free)
template <class Lg, class... As>
concept ArgsOf = ((!VecLike<As> || std::is_same_v<vec_lang_t<As>, Lg>) && ...);
// Same width, element type and language: half and float vectors, and hlsl
// and glsl vectors, never mix implicitly (convert explicitly instead).
template <class A, class B>
concept SameVec = VecLike<A> && VecLike<B> && (vec_size_v<A> == vec_size_v<B>) &&
                  std::is_same_v<vec_elem_t<A>, vec_elem_t<B>> &&
                  std::is_same_v<vec_lang_t<A>, vec_lang_t<B>>;
// float / double / half vectors (the floating-point functions) and int / uint
// vectors (the integer operators)
template <class V>
concept FloatVec = VecLike<V> && !is_int_elem_v<vec_elem_t<V>>;
template <class V>
concept DoubleVec = VecLike<V> && std::is_same_v<vec_elem_t<V>, double>;
template <class V>
concept NonDoubleFloatVec = FloatVec<V> && !std::is_same_v<vec_elem_t<V>, double>;
// Functions that compute natively in double in GLSL, while HLSL lowers double
// arguments through float.
template <class V>
concept GlslDoubleOrFloatVec =
    FloatVec<V> && (!std::is_same_v<vec_elem_t<V>, double> || is_glsl_v<vec_lang_t<V>>);
template <class V>
concept IntVec = VecLike<V> && is_int_elem_v<vec_elem_t<V>>;
template <class V>
concept Int32Vec = VecLike<V> && is_int32_elem_v<vec_elem_t<V>>;
template <class A, class B>
concept SameFloatVec = SameVec<A, B> && FloatVec<A>;
template <class A, class B>
concept SameNonDoubleFloatVec = SameVec<A, B> && NonDoubleFloatVec<A>;
template <class A, class B>
concept SameGlslDoubleOrFloatVec = SameVec<A, B> && GlslDoubleOrFloatVec<A>;
// a float vector of N components (the packing functions)
template <class A, int N>
concept FloatVecN = VecLike<A> && std::is_same_v<vec_elem_t<A>, float> && vec_size_v<A> == N;

// Scalar operand rules for vector-scalar operators:
//   float vectors:  any arithmetic scalar (int / double literals keep working)
//                   but a component of a double vector, which is no literal
//   double vectors: any arithmetic scalar except bool (and components)
//   half vectors:   half; other scalars by language (half_scalar_t below)
//   int / uint vectors: any integer scalar but bool (int3 * 2.5f fails)
//   all:            a single-component swizzle of the same element type
template <class S>
struct swz_elem {
    using type = void;
};
template <class T, int N, class Lg, int I>
struct swz_elem<swz<T, N, Lg, I>> {
    using type = T;
};
template <class T, class Lg>
struct swz_elem<fvec<1, T, Lg>> {
    using type = T;
};
#if defined(SHADER_MATH_NESTED_SWIZZLE)
template <class T, int N, class Lg, int J>
struct swz_elem<nswz<T, N, Lg, J>> {
    using type = T;
};
#endif
template <class S>
inline constexpr bool is_int_scalar_v =
    std::is_integral_v<std::remove_cvref_t<S>> && !std::is_same_v<std::remove_cvref_t<S>, bool>;
// (a scalar here is a number, one component of a vector or matrix, or a
// one-component vector, taken by its value type)
template <class S, class T>
concept ScalarFor =
    std::is_same_v<std::remove_cvref_t<S>, T> ||
    ((std::is_same_v<T, float> || std::is_same_v<T, double>) &&
     is_half_elem_v<typename scalar_value<std::remove_cvref_t<S>>::type>) ||
    (std::is_same_v<T, float> &&
     std::is_arithmetic_v<typename scalar_value<std::remove_cvref_t<S>>::type> &&
     !(std::is_class_v<std::remove_cvref_t<S>> &&
       std::is_same_v<typename scalar_value<std::remove_cvref_t<S>>::type, double>)) ||
    (std::is_same_v<T, double> &&
     std::is_arithmetic_v<typename scalar_value<std::remove_cvref_t<S>>::type> &&
     !std::is_same_v<typename scalar_value<std::remove_cvref_t<S>>::type, bool>) ||
    (is_int_elem_v<T> && is_int_scalar_v<typename scalar_value<std::remove_cvref_t<S>>::type>) ||
    std::is_same_v<typename swz_elem<std::remove_cvref_t<S>>::type, T>;
template <class T, int N, class Lg, int I>
struct scalar_value<swz<T, N, Lg, I>> {
    using type = T;
};
template <class T, class Lg>
struct scalar_value<fvec<1, T, Lg>> {
    using type = T;
};
#if defined(SHADER_MATH_NESTED_SWIZZLE)
template <class T, int N, class Lg, int J>
struct scalar_value<nswz<T, N, Lg, J>> {
    using type = T;
};
#endif

// The type an integer scalar has next to an integer vector of T, in language
// Lg. GLSL types every integer (2 is an int, 2u a uint, one component its
// vector's element). HLSL types 2u as a uint and a component as its element,
// but an unsuffixed literal takes the vector's type, so a plain int counts as
// a T (an int variable cannot be told apart from the literal).
template <class S, class T, class Lg>
constexpr auto int_scalar_elem() {
    using V = typename scalar_value<std::remove_cvref_t<S>>::type;
    if constexpr (!std::is_integral_v<V> || std::is_same_v<V, bool>) {
        return std::type_identity<void>{};
    } else if constexpr (!is_glsl_v<Lg> && std::is_same_v<std::remove_cvref_t<S>, int>) {
        return std::type_identity<T>{};
    } else {
        using W = std::conditional_t<sizeof(V) == 2, std::int16_t,
                                     std::conditional_t<sizeof(V) == 8, std::int64_t, std::int32_t>>;
        return std::type_identity<std::conditional_t<std::is_signed_v<V>, W, std::make_unsigned_t<W>>>{};
    }
}
// The element type an integer vector A and integer scalars S... compute in:
// their common type (GLSL i16vec3 * 2 is an ivec3, HLSL and GLSL int3 * 2u a
// uint3, clamp(ivec3, 0, 5u) a uvec3); void where there is none
template <class Lg, class T, class... Us>
struct common_elems {
    using type = T;
};
template <class Lg, class T, class U, class... Us>
struct common_elems<Lg, T, U, Us...> : common_elems<Lg, common_elem_t<T, U, Lg>, Us...> {};
template <class A, class... S>
using int_scalar_op_t =
    typename common_elems<vec_lang_t<A>, vec_elem_t<A>,
                          typename decltype(int_scalar_elem<S, vec_elem_t<A>, vec_lang_t<A>>())::type...>::type;
// The element type a half vector and a scalar S compute in, in language Lg.
// float gives float (half3 * 2.0f is a float3). An unsuffixed literal takes
// the vector's type in HLSL, so a double or signed integer counts as half (a
// variable cannot be told apart from the literal); GLSL's 2.0 is a float.
// Other scalars follow common_elem_t; void where nothing fits.
template <class S, class Lg>
constexpr auto half_scalar_elem() {
#if defined(SHADER_MATH_HAS_HALF)
    using V = typename scalar_value<std::remove_cvref_t<S>>::type;
    constexpr bool number = std::is_arithmetic_v<std::remove_cvref_t<S>>;
    if constexpr (is_half_elem_v<V>) {
        return std::type_identity<half_t>{};
    } else if constexpr (!std::is_arithmetic_v<V>) {
        return std::type_identity<void>{};
    } else if constexpr (std::is_same_v<V, bool>) {
        return std::type_identity<std::conditional_t<is_glsl_v<Lg>, void, half_t>>{};
    } else if constexpr (std::is_integral_v<V>) {
        return std::type_identity<
            common_elem_t<half_t, typename decltype(int_scalar_elem<S, half_t, Lg>())::type, Lg>>{};
    } else if constexpr (number && !std::is_same_v<V, float>) {
        return std::type_identity<std::conditional_t<is_glsl_v<Lg>, float, half_t>>{};
    } else {
        return std::type_identity<common_elem_t<half_t, V, Lg>>{};
    }
#else
    return std::type_identity<void>{};
#endif
}
template <class S, class Lg>
using half_scalar_t = typename decltype(half_scalar_elem<S, Lg>())::type;
template <class A>
concept HalfVec = VecLike<A> && is_half_elem_v<vec_elem_t<A>>;
// A scalar argument of a function whose vectors are A
template <class S, class A>
concept ScalarOf = VecLike<A> &&
                   !(is_glsl_v<vec_lang_t<A>> &&
                     std::is_same_v<typename scalar_value<std::remove_cvref_t<S>>::type, bool>) && (ScalarFor<S, vec_elem_t<A>> ||
                                  (HalfVec<A> && is_half_elem_v<half_scalar_t<S, vec_lang_t<A>>>));
// A scalar operand that keeps vector A's type, and integer scalars that take
// it to another element type
template <class S, class A>
concept VecScalar = ScalarOf<S, A> &&
                    (!IntVec<A> || std::is_same_v<int_scalar_op_t<A, S>, vec_elem_t<A>>);
// An int next to an HLSL vector of 16-bit integers, whose type it takes
template <class S, class A>
inline constexpr bool int_cut_v = false;
template <class A>
    requires(IntVec<A> && !is_glsl_v<vec_lang_t<A>>)
inline constexpr bool int_cut_v<int, A> = sizeof(vec_elem_t<A>) == 2;
template <class S>
constexpr bool beyond_16_bits(const S& k) {
    if constexpr (std::is_same_v<S, int>)
        return k < -32768 || k > 65535;
    else
        return false;
}
template <class A, class... S>
concept PromotingScalars = IntVec<A> && VecOf<A, glsl::lang_tag> && !std::is_void_v<int_scalar_op_t<A, S...>> &&
                           !std::is_same_v<int_scalar_op_t<A, S...>, vec_elem_t<A>>;
template <class S, class A>
concept PromotingScalar = PromotingScalars<A, S>;

}  // namespace detail
}  // namespace shader_math
