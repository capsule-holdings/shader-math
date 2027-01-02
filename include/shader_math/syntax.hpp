// Opt-in: shader code that C++ has no syntax for. This header goes with the
// other includes; hlsl_syntax_begin.hpp / glsl_syntax_begin.hpp and
// syntax_end.hpp go around the shader code and redefine words in between.
//
// shader_float is what they put behind the keyword `float`: a class, because a
// C++ float cannot have s.xxx (or, in HLSL, s % t). Every operator and function
// takes it as one component, the way it takes v.x. shader_double is behind
// `double`. Both are a shader_scalar.
#pragma once

#include <concepts>
#include <cstddef>
#include <tuple>
#include <type_traits>
#include <utility>

#include "shader_math.hpp"

#define SHADER_MATH_SYNTAX 1

// gcc's -fsingle-precision-constant makes 1.0 a float, and `c ? s : 1.0` has no
// common type then
static_assert(sizeof(1.0) != sizeof(float),
              "shader-math: <shader_math/syntax.hpp> does not work with -fsingle-precision-constant");

namespace shader_math {
namespace detail {

// C++ gives `c ? a : b` a type only when exactly one side converts to the
// other. So 1.0 and v.x convert to a shader_float, and a shader_float converts
// to float but not to double or int. What operators and functions give for one
// is a shader_float again. `m[0][1] = s` and `c ? s : 1.0f` exclude each other:
// the second takes `c ? s : float(1.0f)`.
//
// `double` is a class too, because C++ cannot tell a double variable from the
// literal 1.0, which is a float next to a float. A plain double is always a
// literal here. What operators and functions give for a double is a
// shader_value: 1.0 does not convert to it, so that it can convert to double
// where 1.0 is the other side of a ?:. A variable needs `double d = 1.0;`, so
// it converts to a C++ double as an rvalue only: `double r = f(x);` of a C++
// caller works, and `c ? d : 1.0`.

template <class T, class Lg>
struct scalar_value<shader_scalar<T, Lg>> {
    using type = T;
};
template <class T, class Lg>
struct swz_elem<shader_scalar<T, Lg>> {
    using type = T;
};
template <class T, class Lg>
struct scalar_elem<shader_scalar<T, Lg>> {
    using type = T;
};
template <class T, class Lg>
struct scalar_lang<shader_scalar<T, Lg>> {
    using type = Lg;
};
template <class T, class Lg>
struct scalar_value<shader_value<T, Lg>> : scalar_value<shader_scalar<T, Lg>> {};
template <class T, class Lg>
struct scalar_value<shader_whole<T, Lg>> : scalar_value<shader_scalar<T, Lg>> {};
template <class T, class Lg>
struct swz_elem<shader_value<T, Lg>> : swz_elem<shader_scalar<T, Lg>> {};
template <class T, class Lg>
struct swz_elem<shader_whole<T, Lg>> : swz_elem<shader_scalar<T, Lg>> {};
template <class T, class Lg>
struct scalar_elem<shader_value<T, Lg>> : scalar_elem<shader_scalar<T, Lg>> {};
template <class T, class Lg>
struct scalar_elem<shader_whole<T, Lg>> : scalar_elem<shader_scalar<T, Lg>> {};
template <class T, class Lg>
struct scalar_lang<shader_value<T, Lg>> : scalar_lang<shader_scalar<T, Lg>> {};
template <class T, class Lg>
struct scalar_lang<shader_whole<T, Lg>> : scalar_lang<shader_scalar<T, Lg>> {};
template <class Lg>
using shader_float = shader_scalar<float, Lg>;
template <class Lg>
using shader_double = shader_scalar<double, Lg>;

// HLSL: a component of a bool vector (b.x, b[i]), which counts as 0 or 1
template <class S>
inline constexpr bool is_bool_comp_v = false;
template <>
inline constexpr bool is_bool_comp_v<bref<hlsl::lang_tag>> = true;
template <int N, int I>
inline constexpr bool is_bool_comp_v<bswz<N, I, hlsl::lang_tag>> = true;
// a scalar operand next to a shader_scalar: a number or a component
template <class S, class Lg>
concept ShaderOperand =
    (!is_shader_scalar_v<S> && CvtScalar<S, float> &&
     (std::is_arithmetic_v<S> || is_half_elem_v<S> || std::is_same_v<typename scalar_lang<S>::type, Lg>) &&
     (!is_glsl_v<Lg> || !std::is_same_v<typename scalar_value<S>::type, bool>)) ||
    (!is_glsl_v<Lg> && is_bool_comp_v<S>);
// The type two scalars compute in. A plain double is a literal like 0.5, which
// adapts to a half in HLSL and is a float in GLSL. A long double is the literal
// 0.5L, which HLSL takes for a double.
template <class S>
inline constexpr bool is_double_v = std::is_same_v<S, long double> ||
                                    (std::is_class_v<S> && std::is_same_v<typename scalar_value<S>::type, double>);
template <class S>
inline constexpr bool is_half_scalar_v = is_half_elem_v<S> || is_half_elem_v<typename scalar_value<S>::type>;
template <class S>
inline constexpr bool is_int16_scalar_v = std::is_same_v<typename scalar_value<S>::type, std::int16_t> || std::is_same_v<typename scalar_value<S>::type, std::uint16_t>;
template <class S>
inline constexpr bool is_int_operand_v = std::is_integral_v<S> || std::is_integral_v<typename scalar_value<S>::type>;
template <class S>
using half_of = std::conditional_t<is_half_elem_v<S>, std::type_identity<S>, scalar_value<S>>;
template <class A, class B, class Lg>
constexpr auto operand_type() {
    constexpr bool half_a = is_half_scalar_v<A>, half_b = is_half_scalar_v<B>;
    if constexpr (is_double_v<A> || is_double_v<B>)
        return std::type_identity<double>{};
    else if constexpr ((half_a && half_b) ||
                       ((half_a || half_b) && ((!is_glsl_v<Lg> && (std::is_same_v<A, double> || std::is_same_v<B, double>)) ||
                                               is_int_operand_v<A> || is_int_operand_v<B>)))
        return std::type_identity<typename std::conditional_t<half_a, half_of<A>, half_of<B>>::type>{};
    else
        return std::type_identity<float>{};
}
template <class A, class B, class Lg>
using operand_t = typename decltype(operand_type<A, B, Lg>())::type;
template <class T, class S, class Lg>
using shader_operand_t = operand_t<shader_scalar<T, Lg>, S, Lg>;
template <class T, class S, class Lg>
using shader_result_t = shader_value<shader_operand_t<T, S, Lg>, Lg>;
// a += b with a shader_scalar<T> on the left computes in a wider type than T.
// Its own operators do that; g++ 13 finds them ambiguous with those of hlsl.hpp.
template <class S, class T, class Lg>
constexpr bool assigns_wide() {
    if constexpr (is_shader_scalar_v<S> || ShaderOperand<S, Lg>)
        return !std::is_same_v<shader_operand_t<T, S, Lg>, T>;
    else
        return false;
}
template <class T, class B>
inline constexpr bool has_own_compound_v<shader_scalar<T, hlsl::lang_tag>, B> = assigns_wide<B, T, hlsl::lang_tag>();

// what a shader_scalar<T> converts to besides T
template <class S, class T>
concept ShaderTarget = (std::is_arithmetic_v<S> || is_half_elem_v<S>) && !std::is_same_v<S, T>;

// stands for a member of any type when the members of a struct are counted
struct any_member {
    template <class T>
    operator T() const;
};

template <class T, class Lg>
struct SHADER_MATH_MAY_ALIAS shader_scalar {
    union {
        T value_;
        swz<T, 1, Lg, 0> x, r;
        swz<T, 1, Lg, 0, 0> xx, rr;
        swz<T, 1, Lg, 0, 0, 0> xxx, rrr;
        swz<T, 1, Lg, 0, 0, 0, 0> xxxx, rrrr;
    };

    shader_scalar() = default;
    // the software half has a constructor
    shader_scalar()
        requires(!std::is_trivially_default_constructible_v<T>)
        : value_() {}
    // Trivial: MSVC evaluates the arguments of float3{f(s), f(s), f(s)} from
    // right to left when a class with a copy constructor of its own is passed by value
#if defined(_MSC_VER) && !defined(__clang__)
    shader_scalar(const shader_scalar&) = default;
#else  // g++ warns about the bounds of v[int(s)] with the trivial one
    constexpr shader_scalar(const shader_scalar& o) : value_(o.value_) {}
#endif
    constexpr shader_scalar& operator=(const shader_scalar& o) {
        value_ = o.value_;
        return *this;
    }
    constexpr shader_scalar(T v)
        requires(!(is_glsl_v<Lg> && is_half_elem_v<T>))
        : value_(v) {}
    // a template, which 0.5 does not convert for: `c ? h : 0.5` is a float in GLSL
    template <std::same_as<T> S>
        requires(is_glsl_v<Lg> && is_half_elem_v<T>)
    constexpr shader_scalar(S v) : value_(v) {}
    // GLSL has no implicit conversion from double to float, or from either to half
    // (to which only the 16-bit integers convert)
    template <class S>
        requires(!std::is_base_of_v<shader_scalar, S> && !std::is_same_v<S, T> && !std::is_same_v<S, any_member> && CvtScalar<S, T>)
    constexpr explicit(is_glsl_v<Lg> && !is_half_scalar_v<S> && ((is_half_elem_v<T> && !is_int16_scalar_v<S>) || (is_shader_scalar_v<S> && std::is_same_v<T, float>)))
        shader_scalar(const S& s)
        : value_(static_cast<T>(s)) {}
    // The first component of a vector: float(v), and in HLSL float f = v. From
    // a swizzle it takes the cast: f(v.xyz) of a function that has a float and
    // a float3 overload would be ambiguous.
    template <class V>
        requires(!is_glsl_v<Lg> && !CvtScalar<V, T> && requires(const V& v) { static_cast<T>(v); })
    SHADER_MATH_INLINE explicit(!is_fvec_v<V> && mat_size_v<V> == 0) shader_scalar(const V& v) : value_(static_cast<T>(v)) {}

    template <class V>
        requires(is_glsl_v<Lg> && !CvtScalar<V, T> && !std::is_arithmetic_v<V> &&
                 (requires(const V& v) { static_cast<T>(v[0]); } || requires(const V& v) { static_cast<T>(v[0][0]); } ||
                  VecLike<V>))
    SHADER_MATH_INLINE explicit shader_scalar(const V& v) : value_(first(v)) {}

    // Templates, because operator float() would go on to a double and leave
    // `c ? f(x) : 1.0` without a type.
    template <std::same_as<T> S>
        requires(!std::is_same_v<T, double>)
    constexpr operator S() const {
        return value_;
    }
    template <std::same_as<T> S>
        requires std::is_same_v<T, double>
    constexpr operator S() && {
        return value_;
    }
    template <std::same_as<T> S>
        requires std::is_same_v<T, double>
    constexpr explicit operator S() const& {
        return value_;
    }
    // HLSL: implicit to every other type (half h = s, uint u = s) but the two
    // that unsuffixed literals have, for `c ? s : 1.0` and `c ? s : 0`, and
    // long double, for std::sqrt(s).
    template <ShaderTarget<T> S>
        requires(!(is_half_elem_v<T> && std::is_same_v<S, float>))
    constexpr explicit(is_glsl_v<Lg> || std::is_same_v<S, int> || std::is_same_v<S, float> || std::is_same_v<S, double> ||
                       std::is_same_v<S, long double>)
    operator S() const {
        return to<S>();
    }
    // v[0] = h with a float vector, and C++ functions, as a shader_float does
    template <std::same_as<float> S>
        requires is_half_elem_v<T>
    constexpr operator S() const {
        return static_cast<float>(value_);
    }
    template <class S>
    constexpr S to() const {
        if constexpr (is_int_elem_v<S>)
            return int_lane::f2int<S>(static_cast<std::conditional_t<std::is_same_v<T, double>, double, float>>(value_));
        else
            return static_cast<S>(value_);
    }

    template <class V>
    static SHADER_MATH_INLINE T first(const V& v) {
        if constexpr (VecLike<V>)
            return static_cast<T>(to_vec(v)[0]);
        else if constexpr (requires { static_cast<T>(v[0]); })
            return static_cast<T>(v[0]);
        else
            return static_cast<T>(v[0][0]);
    }

    // HLSL f = v.xyz: the first component
    template <class V>
        requires(!is_glsl_v<Lg> && !CvtScalar<V, T> && requires(const V& v) { static_cast<T>(v); })
    SHADER_MATH_INLINE shader_scalar& operator=(const V& v) {
        value_ = static_cast<T>(v);
        return *this;
    }

    constexpr shader_value<T, Lg> operator+() const { return shader_value<T, Lg>(value_); }
    constexpr shader_value<T, Lg> operator-() const { return shader_value<T, Lg>(-value_); }
    SHADER_MATH_INLINE shader_scalar& operator++() { return *this = value_ + T(1); }
    SHADER_MATH_INLINE shader_scalar& operator--() { return *this = value_ - T(1); }
    SHADER_MATH_INLINE shader_value<T, Lg> operator++(int) {
        const T old = value_;
        value_ += T(1);
        return shader_value<T, Lg>(old);
    }
    SHADER_MATH_INLINE shader_value<T, Lg> operator--(int) {
        const T old = value_;
        value_ -= T(1);
        return shader_value<T, Lg>(old);
    }

#define SM_SHADER_ASSIGN(sym)                                            \
    SHADER_MATH_INLINE shader_scalar& operator sym##=(shader_scalar b) { \
        value_ = value_ sym b.value_;                                    \
        return *this;                                                    \
    }
// HLSL: a half and a float compute in float, and the result is a half
#define SM_SHADER_ASSIGN_WIDE(sym)                                                    \
    template <class S>                                                                \
        requires(!is_glsl_v<Lg> && assigns_wide<S, T, Lg>())                          \
    SHADER_MATH_INLINE shader_scalar& operator sym##=(const S& b) {                   \
        value_ = static_cast<T>((*this sym b).value_);                                \
        return *this;                                                                 \
    }
    SM_SHADER_ASSIGN(+)
    SM_SHADER_ASSIGN(-)
    SM_SHADER_ASSIGN(*)
    SM_SHADER_ASSIGN(/)
    SM_SHADER_ASSIGN_WIDE(+)
    SM_SHADER_ASSIGN_WIDE(-)
    SM_SHADER_ASSIGN_WIDE(*)
    SM_SHADER_ASSIGN_WIDE(/)
    SM_SHADER_ASSIGN_WIDE(%)
#undef SM_SHADER_ASSIGN
#undef SM_SHADER_ASSIGN_WIDE
    SHADER_MATH_INLINE shader_scalar& operator%=(shader_scalar b)
        requires(!is_glsl_v<Lg> && !std::is_same_v<T, double>)
    {
        value_ = ::shader_math::hlsl::fmod(value_, b.value_);
        return *this;
    }
};

// c ? v.x : h is a float, and c ? f : d.x a double: see cuts_v
template <class U, class T>
inline constexpr bool cuts_v<shader_scalar<U, hlsl::lang_tag>, T, hlsl::lang_tag> =
    (std::is_same_v<T, double> && !std::is_same_v<U, double>) || (std::is_same_v<T, float> && is_half_elem_v<U>);
template <class U, class T>
inline constexpr bool cuts_v<shader_value<U, hlsl::lang_tag>, T, hlsl::lang_tag> = cuts_v<shader_scalar<U, hlsl::lang_tag>, T, hlsl::lang_tag>;
template <class U, class T>
inline constexpr bool cuts_v<shader_whole<U, hlsl::lang_tag>, T, hlsl::lang_tag> = cuts_v<shader_scalar<U, hlsl::lang_tag>, T, hlsl::lang_tag>;
template <class U>
inline constexpr bool cuts_v<shader_scalar<U, glsl::lang_tag>, double, glsl::lang_tag> = !std::is_same_v<U, double>;
template <class U>
inline constexpr bool cuts_v<shader_value<U, glsl::lang_tag>, double, glsl::lang_tag> = !std::is_same_v<U, double>;

// What an operator or a function gives. Its own type, because the other side of
// a ?: converts to it, but not a C++ value of the type T, to which it converts.
template <class T, class Lg>
struct SHADER_MATH_MAY_ALIAS shader_value : shader_scalar<T, Lg> {
    constexpr explicit shader_value(T v) : shader_scalar<T, Lg>(v) {}
    template <class S>
        requires(!std::is_same_v<S, T> && !std::is_base_of_v<shader_scalar<T, Lg>, S> && !std::is_same_v<S, any_member> &&
                 !(!std::is_same_v<T, double> && is_shader_scalar_v<S>) && CvtScalar<S, T>)
    constexpr shader_value(const S& s) : shader_scalar<T, Lg>(static_cast<T>(s)) {}
    // c ? a * b : ints would take the type of ints: see cuts_v
    template <class V>
        requires cuts_v<V, T, Lg>
    shader_value(const V&) : shader_scalar<T, Lg>(T(0)) {
        static_assert(!cuts_v<V, T, Lg>, "shader-math: the sides of this ?: have different types");
    }
};

// HLSL's floor, ceil, round and trunc, and what + - * / and the functions give
// for them and literals: `int i = floor(s) + 1;` is common, so these convert to
// int. The others need int(s), because `c ? s : 0` has no type otherwise.
template <class T, class Lg>
struct SHADER_MATH_MAY_ALIAS shader_whole : shader_value<T, Lg> {
    using shader_value<T, Lg>::shader_value;
    // all of them, because this one hides those of shader_scalar
    template <class S>
        requires(std::is_arithmetic_v<S> || is_half_elem_v<S>)
    constexpr explicit(std::is_same_v<S, double> || std::is_same_v<S, long double>) operator S() const {
        return this->template to<S>();
    }
    constexpr shader_whole operator-() const { return shader_whole(-this->value_); }
};
template <class S>
inline constexpr bool is_whole_v = false;
template <class T, class Lg>
inline constexpr bool is_whole_v<shader_whole<T, Lg>> = true;
// a float or a half; a double has no int of its own
template <class Lg, class R>
constexpr auto whole_value(const R& r) {
    if constexpr (std::is_same_v<R, double>)
        return shader_value<R, Lg>(r);
    else
        return shader_whole<R, Lg>(r);
}
template <class S>
concept WholeOperand = std::is_arithmetic_v<S> && !std::is_same_v<S, bool>;

#define SM_WHOLE_OP(sym)                                                                      \
    template <class T, class U, class Lg>                                                     \
    constexpr auto operator sym(const shader_whole<T, Lg>& a, const shader_whole<U, Lg>& b) { \
        return whole_value<Lg>(a.value_ sym b.value_);                                        \
    }                                                                                         \
    template <class T, class Lg, WholeOperand S>                                              \
    constexpr auto operator sym(const shader_whole<T, Lg>& a, const S& b) {                   \
        using E = shader_operand_t<T, S, Lg>;                                                 \
        return whole_value<Lg>(static_cast<E>(a.value_) sym static_cast<E>(b));               \
    }                                                                                         \
    template <class T, class Lg, WholeOperand S>                                              \
    constexpr auto operator sym(const S& a, const shader_whole<T, Lg>& b) {                   \
        using E = shader_operand_t<T, S, Lg>;                                                 \
        return whole_value<Lg>(static_cast<E>(a) sym static_cast<E>(b.value_));               \
    }
SM_WHOLE_OP(+)
SM_WHOLE_OP(-)
SM_WHOLE_OP(*)
SM_WHOLE_OP(/)
#undef SM_WHOLE_OP

#define SM_SHADER_OP(sym)                                                                                          \
    template <class T, class U, class Lg>                                                                          \
    constexpr auto operator sym(const shader_scalar<T, Lg>& a, const shader_scalar<U, Lg>& b) {                    \
        return shader_value<decltype(T() + U()), Lg>(a.value_ sym b.value_);                                       \
    }                                                                                                              \
    template <class T, class Lg, ShaderOperand<Lg> S>                                                              \
    constexpr shader_result_t<T, S, Lg> operator sym(const shader_scalar<T, Lg>& a, const S& b) {                  \
        using E = shader_operand_t<T, S, Lg>;                                                                      \
        return shader_value<E, Lg>(static_cast<E>(a.value_) sym static_cast<E>(b));                                \
    }                                                                                                              \
    template <class T, class Lg, ShaderOperand<Lg> S>                                                              \
    constexpr shader_result_t<T, S, Lg> operator sym(const S& a, const shader_scalar<T, Lg>& b) {                  \
        using E = shader_operand_t<T, S, Lg>;                                                                      \
        return shader_value<E, Lg>(static_cast<E>(a) sym static_cast<E>(b.value_));                                \
    }                                                                                                              \
    /* v[i] of a double vector, which is no literal: those are no lvalues */                                       \
    template <class T, class Lg>                                                                                   \
        requires(!std::is_same_v<T, double>)                                                                       \
    constexpr shader_value<double, Lg> operator sym(const shader_scalar<T, Lg>& a, double& b) {                    \
        return shader_value<double, Lg>(a.value_ sym b);                                                           \
    }                                                                                                              \
    template <class T, class Lg>                                                                                   \
        requires(!std::is_same_v<T, double>)                                                                       \
    constexpr shader_value<double, Lg> operator sym(double& a, const shader_scalar<T, Lg>& b) {                    \
        return shader_value<double, Lg>(a sym b.value_);                                                           \
    }                                                                                                              \
    /* a component or a variable of another type on the left */                                                    \
    template <class T, class Lg, ShaderOperand<Lg> S>                                                              \
        requires(!std::is_class_v<S> && !std::is_const_v<S> &&                                                     \
                 !std::is_same_v<S, bool> && (!is_glsl_v<Lg> || std::is_floating_point_v<S> || is_half_elem_v<S>)) \
    SHADER_MATH_INLINE S& operator sym##=(S& a, const shader_scalar<T, Lg>& b) {                                   \
        /* a double on the left stays a double */                                                                  \
        if constexpr (std::is_same_v<S, double>)                                                                   \
            return a = a sym static_cast<double>(b.value_);                                                        \
        else                                                                                                       \
            return a = static_cast<S>(shader_scalar<shader_operand_t<T, S, Lg>, Lg>(a sym b));                     \
    }
SM_SHADER_OP(+)
SM_SHADER_OP(-)
SM_SHADER_OP(*)
SM_SHADER_OP(/)
#undef SM_SHADER_OP

#define SM_SHADER_CMP(sym)                                                                      \
    template <class T, class U, class Lg>                                                       \
    constexpr bool operator sym(const shader_scalar<T, Lg>& a, const shader_scalar<U, Lg>& b) { \
        return a.value_ sym b.value_;                                                           \
    }                                                                                           \
    template <class T, class Lg, ShaderOperand<Lg> S>                                           \
    constexpr bool operator sym(const shader_scalar<T, Lg>& a, const S& b) {                    \
        using E = shader_operand_t<T, S, Lg>;                                                   \
        return static_cast<E>(a.value_) sym static_cast<E>(b);                                  \
    }                                                                                           \
    template <class T, class Lg, ShaderOperand<Lg> S>                                           \
    constexpr bool operator sym(const S& a, const shader_scalar<T, Lg>& b) {                    \
        using E = shader_operand_t<T, S, Lg>;                                                   \
        return static_cast<E>(a) sym static_cast<E>(b.value_);                                  \
    }                                                                                           \
    template <class T, class Lg>                                                                \
        requires(!std::is_same_v<T, double>)                                                    \
    constexpr bool operator sym(const shader_scalar<T, Lg>& a, double& b) {                     \
        return a.value_ sym b;                                                                  \
    }                                                                                           \
    template <class T, class Lg>                                                                \
        requires(!std::is_same_v<T, double>)                                                    \
    constexpr bool operator sym(double& a, const shader_scalar<T, Lg>& b) {                     \
        return a sym b.value_;                                                                  \
    }
SM_SHADER_CMP(==)
SM_SHADER_CMP(!=)
SM_SHADER_CMP(<)
SM_SHADER_CMP(<=)
SM_SHADER_CMP(>)
SM_SHADER_CMP(>=)
#undef SM_SHADER_CMP

// HLSL s % t: fmod. Templates, so that nothing converts to a shader_float for it.
template <class T, class U, std::same_as<hlsl::lang_tag> Lg>
    requires(!std::is_same_v<T, double> && !std::is_same_v<U, double>)
SHADER_MATH_INLINE auto operator%(const shader_scalar<T, Lg>& a, const shader_scalar<U, Lg>& b) {
    using E = operand_t<shader_scalar<T, Lg>, shader_scalar<U, Lg>, Lg>;
    return shader_value<E, Lg>(::shader_math::hlsl::fmod(static_cast<E>(a.value_), static_cast<E>(b.value_)));
}
template <class T, std::same_as<hlsl::lang_tag> Lg, ShaderOperand<Lg> S>
    requires(!is_double_v<S> && !std::is_same_v<T, double>)
SHADER_MATH_INLINE auto operator%(const shader_scalar<T, Lg>& a, const S& b) {
    using E = shader_operand_t<T, S, Lg>;
    return shader_value<E, Lg>(::shader_math::hlsl::fmod(static_cast<E>(a.value_), static_cast<E>(b)));
}
template <class T, std::same_as<hlsl::lang_tag> Lg, ShaderOperand<Lg> S>
    requires(!is_double_v<S> && !std::is_same_v<T, double>)
SHADER_MATH_INLINE auto operator%(const S& a, const shader_scalar<T, Lg>& b) {
    using E = shader_operand_t<T, S, Lg>;
    return shader_value<E, Lg>(::shader_math::hlsl::fmod(static_cast<E>(a), static_cast<E>(b.value_)));
}

// v.x binds to a shader_float& (inout float s)
static_assert(sizeof(shader_float<hlsl::lang_tag>) == sizeof(float) &&
              alignof(shader_float<hlsl::lang_tag>) == alignof(float));
static_assert(sizeof(shader_double<hlsl::lang_tag>) == sizeof(double) &&
              alignof(shader_double<hlsl::lang_tag>) == alignof(double));

// What a function gives for a shader_float is one as well, so that
// saturate(s).xxx, max(s, t) % 1.0 and c ? s : max(s, t) work
template <class Lg, class R>
constexpr auto shader_result(const R& r) {
    if constexpr (std::is_same_v<R, float> || std::is_same_v<R, double> || is_half_elem_v<R>)
        return shader_value<R, Lg>(r);
    else
        return r;
}
// The library's own functions get it as a component, the way v.x arrives
template <class S>
    requires(!is_shader_scalar_v<S>)
SHADER_MATH_INLINE const S& shader_arg(const S& s) {
    return s;
}
template <class T, class Lg>
SHADER_MATH_INLINE const swz<T, 1, Lg, 0>& shader_arg(const shader_scalar<T, Lg>& s) {
    return s.x;
}

// GLSL bool(v): the first component of a vector or matrix. The library has no
// conversion for it, because `if (v)` would compile then.
template <class V>
constexpr bool shader_bool(const V& v) {
    if constexpr (requires { static_cast<bool>(v); })
        return static_cast<bool>(v);
    else if constexpr (requires { static_cast<bool>(v[0]); })
        return static_cast<bool>(v[0]);
    else
        return static_cast<bool>(v[0][0]);
}

// GLSL a == b for structs: member by member
template <class T, int... Is>
constexpr bool has_members(std::integer_sequence<int, Is...>) {
    return requires { T{(static_cast<void>(Is), any_member{})...}; };
}
template <class T, int N = 16>
constexpr int member_count() {
    if constexpr (N == 0 || has_members<T>(std::make_integer_sequence<int, N>{}))
        return N;
    else
        return member_count<T, N - 1>();
}
template <class T>
concept ShaderStruct = std::is_class_v<T> && std::is_aggregate_v<T> && !std::is_empty_v<T> && !VecLike<T>;

template <ShaderStruct T>
constexpr auto members_of(const T& v) {
    constexpr int n = member_count<T>();
    static_assert(0 < n && n < 16, "shader-math: == of a struct works for up to 15 members");
#define SM_MEMBERS(N, ...)             \
    if constexpr (n == N) {            \
        const auto& [__VA_ARGS__] = v; \
        return std::tie(__VA_ARGS__);  \
    }
    SM_MEMBERS(1, m0)
    SM_MEMBERS(2, m0, m1)
    SM_MEMBERS(3, m0, m1, m2)
    SM_MEMBERS(4, m0, m1, m2, m3)
    SM_MEMBERS(5, m0, m1, m2, m3, m4)
    SM_MEMBERS(6, m0, m1, m2, m3, m4, m5)
    SM_MEMBERS(7, m0, m1, m2, m3, m4, m5, m6)
    SM_MEMBERS(8, m0, m1, m2, m3, m4, m5, m6, m7)
    SM_MEMBERS(9, m0, m1, m2, m3, m4, m5, m6, m7, m8)
    SM_MEMBERS(10, m0, m1, m2, m3, m4, m5, m6, m7, m8, m9)
    SM_MEMBERS(11, m0, m1, m2, m3, m4, m5, m6, m7, m8, m9, m10)
    SM_MEMBERS(12, m0, m1, m2, m3, m4, m5, m6, m7, m8, m9, m10, m11)
    SM_MEMBERS(13, m0, m1, m2, m3, m4, m5, m6, m7, m8, m9, m10, m11, m12)
    SM_MEMBERS(14, m0, m1, m2, m3, m4, m5, m6, m7, m8, m9, m10, m11, m12, m13)
    SM_MEMBERS(15, m0, m1, m2, m3, m4, m5, m6, m7, m8, m9, m10, m11, m12, m13, m14)
#undef SM_MEMBERS
}
template <ShaderStruct T>
constexpr bool same_members(const T& a, const T& b);
template <class T>
constexpr bool same_member(const T& a, const T& b) {
    if constexpr (ShaderStruct<T>)
        return same_members(a, b);
    else
        return static_cast<bool>(a == b);
}
template <ShaderStruct T>
constexpr bool same_members(const T& a, const T& b) {
    const auto x = members_of(a), y = members_of(b);
    return [&]<std::size_t... Is>(std::index_sequence<Is...>) {
        return (same_member(std::get<Is>(x), std::get<Is>(y)) && ...);
    }(std::make_index_sequence<std::tuple_size_v<decltype(x)>>{});
}

}  // namespace detail

// The scalar functions with a shader_scalar in at least one place
#define SM_SYNTAX_BODY1(name)                                                 \
    {                                                                         \
        return detail::shader_result<Lg>(SM_NS::name(detail::shader_arg(a))); \
    }
#define SM_SYNTAX_FN1(name)                       \
    template <class T, std::same_as<lang_tag> Lg> \
    SHADER_MATH_INLINE auto name(const detail::shader_scalar<T, Lg>& a) SM_SYNTAX_BODY1(name)
#define SM_SYNTAX_BODY2(name)                                                                        \
    {                                                                                                \
        return detail::shader_result<Lg>(SM_NS::name(detail::shader_arg(a), detail::shader_arg(b))); \
    }
#define SM_SYNTAX_FN2(name)                                                                                                            \
    template <class TA, class TB, std::same_as<lang_tag> Lg>                                                                           \
    SHADER_MATH_INLINE auto name(const detail::shader_scalar<TA, Lg>& a, const detail::shader_scalar<TB, Lg>& b) SM_SYNTAX_BODY2(name) \
    template <class TA, std::same_as<lang_tag> Lg, detail::ShaderOperand<Lg> B>                                                        \
    SHADER_MATH_INLINE auto name(const detail::shader_scalar<TA, Lg>& a, const B& b) SM_SYNTAX_BODY2(name)                             \
    template <class TB, std::same_as<lang_tag> Lg, detail::ShaderOperand<Lg> A>                                                        \
    SHADER_MATH_INLINE auto name(const A& a, const detail::shader_scalar<TB, Lg>& b) SM_SYNTAX_BODY2(name)
#define SM_SYNTAX_BODY3(name)                                                                                               \
    {                                                                                                                       \
        return detail::shader_result<Lg>(SM_NS::name(detail::shader_arg(a), detail::shader_arg(b), detail::shader_arg(c))); \
    }
#define SM_SYNTAX_FN3(name)                                                                                                                                                    \
    template <class TA, class TB, class TC, std::same_as<lang_tag> Lg>                                                                                                         \
    SHADER_MATH_INLINE auto name(const detail::shader_scalar<TA, Lg>& a, const detail::shader_scalar<TB, Lg>& b, const detail::shader_scalar<TC, Lg>& c) SM_SYNTAX_BODY3(name) \
    template <class TA, class TB, std::same_as<lang_tag> Lg, detail::ShaderOperand<Lg> C>                                                                                      \
    SHADER_MATH_INLINE auto name(const detail::shader_scalar<TA, Lg>& a, const detail::shader_scalar<TB, Lg>& b, const C& c) SM_SYNTAX_BODY3(name)                             \
    template <class TA, class TC, std::same_as<lang_tag> Lg, detail::ShaderOperand<Lg> B>                                                                                      \
    SHADER_MATH_INLINE auto name(const detail::shader_scalar<TA, Lg>& a, const B& b, const detail::shader_scalar<TC, Lg>& c) SM_SYNTAX_BODY3(name)                             \
    template <class TB, class TC, std::same_as<lang_tag> Lg, detail::ShaderOperand<Lg> A>                                                                                      \
    SHADER_MATH_INLINE auto name(const A& a, const detail::shader_scalar<TB, Lg>& b, const detail::shader_scalar<TC, Lg>& c) SM_SYNTAX_BODY3(name)                             \
    template <class TA, std::same_as<lang_tag> Lg, detail::ShaderOperand<Lg> B, detail::ShaderOperand<Lg> C>                                                                   \
    SHADER_MATH_INLINE auto name(const detail::shader_scalar<TA, Lg>& a, const B& b, const C& c) SM_SYNTAX_BODY3(name)                                                         \
    template <class TB, std::same_as<lang_tag> Lg, detail::ShaderOperand<Lg> A, detail::ShaderOperand<Lg> C>                                                                   \
    SHADER_MATH_INLINE auto name(const A& a, const detail::shader_scalar<TB, Lg>& b, const C& c) SM_SYNTAX_BODY3(name)                                                         \
    template <class TC, std::same_as<lang_tag> Lg, detail::ShaderOperand<Lg> A, detail::ShaderOperand<Lg> B>                                                                   \
    SHADER_MATH_INLINE auto name(const A& a, const B& b, const detail::shader_scalar<TC, Lg>& c) SM_SYNTAX_BODY3(name)

namespace hlsl {
#define SM_NS ::shader_math::hlsl
SM_SYNTAX_FN1(abs) SM_SYNTAX_FN1(acos) SM_SYNTAX_FN1(asin) SM_SYNTAX_FN1(atan) SM_SYNTAX_FN1(cos)
SM_SYNTAX_FN1(cosh) SM_SYNTAX_FN1(degrees) SM_SYNTAX_FN1(exp) SM_SYNTAX_FN1(exp2)
SM_SYNTAX_FN1(frac) SM_SYNTAX_FN1(log) SM_SYNTAX_FN1(log10) SM_SYNTAX_FN1(log2)
SM_SYNTAX_FN1(radians) SM_SYNTAX_FN1(rcp) SM_SYNTAX_FN1(rsqrt) SM_SYNTAX_FN1(saturate)
SM_SYNTAX_FN1(sin) SM_SYNTAX_FN1(sinh) SM_SYNTAX_FN1(sqrt) SM_SYNTAX_FN1(tan) SM_SYNTAX_FN1(tanh)
SM_SYNTAX_FN2(atan2) SM_SYNTAX_FN2(fmod) SM_SYNTAX_FN2(ldexp) SM_SYNTAX_FN2(max) SM_SYNTAX_FN2(min)
SM_SYNTAX_FN2(pow) SM_SYNTAX_FN2(step)
SM_SYNTAX_FN3(clamp) SM_SYNTAX_FN3(lerp) SM_SYNTAX_FN3(mad) SM_SYNTAX_FN3(smoothstep)
#undef SM_NS
}  // namespace hlsl

namespace glsl {
#define SM_NS ::shader_math::glsl
SM_SYNTAX_FN1(abs) SM_SYNTAX_FN1(acos) SM_SYNTAX_FN1(acosh) SM_SYNTAX_FN1(asin)
SM_SYNTAX_FN1(asinh) SM_SYNTAX_FN1(atan) SM_SYNTAX_FN1(atanh) SM_SYNTAX_FN1(ceil)
SM_SYNTAX_FN1(cos) SM_SYNTAX_FN1(cosh) SM_SYNTAX_FN1(degrees) SM_SYNTAX_FN1(exp)
SM_SYNTAX_FN1(exp2) SM_SYNTAX_FN1(floor) SM_SYNTAX_FN1(fract) SM_SYNTAX_FN1(inversesqrt)
SM_SYNTAX_FN1(log) SM_SYNTAX_FN1(log2) SM_SYNTAX_FN1(radians) SM_SYNTAX_FN1(round)
SM_SYNTAX_FN1(roundEven) SM_SYNTAX_FN1(sign) SM_SYNTAX_FN1(sin) SM_SYNTAX_FN1(sinh)
SM_SYNTAX_FN1(sqrt) SM_SYNTAX_FN1(tan) SM_SYNTAX_FN1(tanh) SM_SYNTAX_FN1(trunc)
SM_SYNTAX_FN2(atan) SM_SYNTAX_FN2(max) SM_SYNTAX_FN2(min) SM_SYNTAX_FN2(mod) SM_SYNTAX_FN2(pow)
SM_SYNTAX_FN2(step)
SM_SYNTAX_FN3(clamp) SM_SYNTAX_FN3(fma) SM_SYNTAX_FN3(mix) SM_SYNTAX_FN3(smoothstep)
#undef SM_NS
}  // namespace glsl

#undef SM_SYNTAX_FN1
#undef SM_SYNTAX_FN2
#undef SM_SYNTAX_FN3
#undef SM_SYNTAX_BODY1
#undef SM_SYNTAX_BODY2
#undef SM_SYNTAX_BODY3

// Between the headers half is a class as well (and so is 0.5h), and the names are macros
// for these. They are members of hlsl and glsl for the qualified hlsl::float16_t, and
// so that a shader can have its own `typedef float half;`. (<arm_neon.h> has a
// global float16_t.)
#if defined(SHADER_MATH_HAS_HALF)
namespace hlsl {
using sm_plain_hlsl_float16 = float16_t;
using sm_hlsl_float16 = detail::shader_scalar<half, lang_tag>;
using sm_hlsl_half = sm_hlsl_float16;
using sm_hlsl_min16float = sm_hlsl_float16;
using sm_hlsl_min10float = sm_hlsl_float16;
}  // namespace hlsl
namespace glsl {
using sm_plain_glsl_float16 = float16_t;
using sm_glsl_float16 = detail::shader_scalar<float16_t, lang_tag>;
}  // namespace glsl
#endif

// What the begin headers put behind `inout float3 p` and `out float s`: a name
// of these namespaces, sm_hlsl_inout::float3, which is the reference float3&.
// A keyword cannot be qualified, so float, int, bool and double become the
// names of syntax_names first.
namespace detail::syntax_names {
using sm_hlsl_float = shader_float<hlsl::lang_tag>;
using sm_glsl_float = shader_float<glsl::lang_tag>;
using sm_plain_float = float;
using sm_hlsl_double = shader_double<hlsl::lang_tag>;
using sm_glsl_double = shader_double<glsl::lang_tag>;
#if defined(SHADER_MATH_HAS_HALF)
using hlsl::sm_hlsl_float16;
using hlsl::sm_plain_hlsl_float16;
using glsl::sm_glsl_float16;
using glsl::sm_plain_glsl_float16;
// 0.5h is such a half, too: C++ computes its own _Float16 and a literal in
// double (1.0 / 0.1h). More constrained than hlsl's own, which a using-directive
// can bring into the same scope.
#define SM_HALF_LITERAL(name, Lg)                                                  \
    template <char... Cs>                                                          \
        requires ShaderFloatLiteral<Cs...>                                         \
    SHADER_MATH_INLINE shader_value<half_t, Lg::lang_tag> name() {                 \
        constexpr double v = detail::literal<Cs...>::read_float();                 \
        return shader_value<half_t, Lg::lang_tag>(static_cast<half_t>(v));         \
    }
SHADER_MATH_LITERALS_BEGIN
namespace hlsl_literals {
SM_HALF_LITERAL(operator""h, hlsl)
#if !defined(__clang__)
SM_HALF_LITERAL(operator""H, hlsl)
#endif
}  // namespace hlsl_literals
#if !defined(__clang__)
namespace glsl_literals {
SM_HALF_LITERAL(operator""hf, glsl)
SM_HALF_LITERAL(operator""HF, glsl)
}  // namespace glsl_literals
#endif
SHADER_MATH_LITERALS_END
#undef SM_HALF_LITERAL
#endif
using sm_int = int;
using sm_bool = bool;
using sm_double = double;
namespace sm_hlsl_unsigned {  // unsigned int
using sm_int = unsigned;
}
// vector<float, 3>: the element type is the C++ float. Such a parameter does
// not deduce T, which takes SHADER_MATH_SYNTAX_PLAIN_FLOAT.
template <ShaderStruct T>
constexpr bool operator==(const T& a, const T& b) {
    return same_members(a, b);
}
// + - * / and comparisons on components: C++ gives a plain float or double for
// v.x * v.y and for v.x * 0.1, which it computes in double. The next operator
// would take the double for a literal. Found by name only where the headers are
// used, so that other code keeps its float and double.
template <class S>
concept ScalarComp = std::is_class_v<S> && !is_shader_scalar_v<S> && !is_fvec_v<S> && CvtScalar<S, double> &&
                     !std::is_void_v<typename scalar_lang<S>::type>;
template <class S>
concept DoubleComp = ScalarComp<S> && std::is_same_v<typename scalar_value<S>::type, double>;
template <class S>
concept FloatComp = ScalarComp<S> && std::is_same_v<typename scalar_value<S>::type, float>;
// an integer next to a literal like 0.5
template <class S>
concept IntComp = ScalarComp<S> && std::is_integral_v<typename scalar_value<S>::type> &&
                  !(is_glsl_v<typename scalar_lang<S>::type> && sizeof(typename scalar_value<S>::type) == 8);
template <class S>
concept HalfComp = ScalarComp<S> && is_half_elem_v<typename scalar_value<S>::type>;
// Functions, so that each is one atomic constraint: clang takes minutes to
// compare an || of many &&s with another.
template <class A, class B>
constexpr bool double_comps() {
    return (DoubleComp<A> && ShaderOperand<B, typename scalar_lang<A>::type>) ||
           (DoubleComp<B> && ShaderOperand<A, typename scalar_lang<B>::type>) ||
           (ScalarComp<A> && std::is_same_v<B, long double>) || (ScalarComp<B> && std::is_same_v<A, long double>);
}
template <class A, class B>
concept DoubleComps = double_comps<A, B>();
template <class A, class B>
constexpr bool float_comps_of() {
    return !DoubleComps<A, B> &&
           ((FloatComp<A> && ShaderOperand<B, typename scalar_lang<A>::type>) ||
            (FloatComp<B> && ShaderOperand<A, typename scalar_lang<B>::type>) ||
            (IntComp<A> && std::is_floating_point_v<B>) || (IntComp<B> && std::is_floating_point_v<A>));
}
template <class A, class B>
concept FloatComps = float_comps_of<A, B>();
// these compute as the operators of the language do, which give a plain half or float
template <class A, class B>
constexpr bool half_comps() {
    return !DoubleComps<A, B> && !FloatComps<A, B> && (HalfComp<A> || HalfComp<B>) &&
           (GlslArith<A, B> || HlslArith<A, B>);
}
template <class A, class B>
concept HalfComps = half_comps<A, B>();
template <class T, class A, class B>
using comps_t = shader_value<T, typename std::conditional_t<ScalarComp<A>, scalar_lang<A>, scalar_lang<B>>::type>;
// The others are for the pairs that the operators of a language take as well
// (a half scalar and v.x), where they are the more constrained ones.
#define SM_COMP_OP(sym, cond, T)                                          \
    template <class A, class B>                                           \
        requires cond<A, B>                                               \
    constexpr comps_t<T, A, B> operator sym(const A& a, const B& b) {     \
        return comps_t<T, A, B>(static_cast<T>(a) sym static_cast<T>(b)); \
    }                                                                     \
    template <class A, class B>                                           \
        requires(cond<A, B> && GlslArith<A, B>)                           \
    constexpr comps_t<T, A, B> operator sym(const A& a, const B& b) {     \
        return comps_t<T, A, B>(static_cast<T>(a) sym static_cast<T>(b)); \
    }                                                                     \
    template <class A, class B>                                           \
        requires(cond<A, B> && HlslArith<A, B>)                           \
    constexpr comps_t<T, A, B> operator sym(const A& a, const B& b) {     \
        return comps_t<T, A, B>(static_cast<T>(a) sym static_cast<T>(b)); \
    }
#define SM_COMP_OPS(cond, T) \
    SM_COMP_OP(+, cond, T)   \
    SM_COMP_OP(-, cond, T)   \
    SM_COMP_OP(*, cond, T)   \
    SM_COMP_OP(/, cond, T)
SM_COMP_OPS(DoubleComps, double)
template <DoubleComp A>
constexpr comps_t<double, A, A> operator-(const A& a) {
    return comps_t<double, A, A>(-static_cast<double>(a));
}
template <DoubleComp A>
constexpr comps_t<double, A, A> operator+(const A& a) {
    return comps_t<double, A, A>(static_cast<double>(a));
}
// not with SHADER_MATH_SYNTAX_PLAIN_FLOAT
namespace float_comps {
SM_COMP_OPS(FloatComps, float)
template <FloatComp A>
constexpr comps_t<float, A, A> operator-(const A& a) {
    return comps_t<float, A, A>(-static_cast<float>(a));
}
template <FloatComp A>
constexpr comps_t<float, A, A> operator+(const A& a) {
    return comps_t<float, A, A>(static_cast<float>(a));
}
// more constrained than those of the languages
#define SM_HALF_UNOP(sym)                                                           \
    template <HalfComp A>                                                           \
        requires GlslShortComponent<A>                                              \
    SHADER_MATH_INLINE auto operator sym(const A& a) {                              \
        return shader_result<glsl::lang_tag>(::shader_math::glsl::operator sym(a)); \
    }                                                                               \
    template <HalfComp A>                                                           \
        requires HlslUnary<A>                                                       \
    SHADER_MATH_INLINE auto operator sym(const A& a) {                              \
        return shader_result<hlsl::lang_tag>(::shader_math::hlsl::operator sym(a)); \
    }
SM_HALF_UNOP(-)
SM_HALF_UNOP(+)
#undef SM_HALF_UNOP
#define SM_HALF_OP(sym)                                                                \
    template <class A, class B>                                                        \
        requires(HalfComps<A, B> && GlslArith<A, B>)                                   \
    SHADER_MATH_INLINE auto operator sym(const A& a, const B& b) {                     \
        return shader_result<glsl::lang_tag>(::shader_math::glsl::operator sym(a, b)); \
    }                                                                                  \
    template <class A, class B>                                                        \
        requires(HalfComps<A, B> && HlslArith<A, B>)                                   \
    SHADER_MATH_INLINE auto operator sym(const A& a, const B& b) {                     \
        return shader_result<hlsl::lang_tag>(::shader_math::hlsl::operator sym(a, b)); \
    }
SM_HALF_OP(+)
SM_HALF_OP(-)
SM_HALF_OP(*)
SM_HALF_OP(/)
#undef SM_HALF_OP
// v.x next to v[i] of a double vector, which is no literal. D is always double:
// with double& there, clang before 21 makes operator==(double&, const long
// double&) of `v.x == 0.1L` before it looks at the constraint, which is an error.
#define SM_COMP_DOUBLE(sym, ...)                                \
    template <class A, class D>                                 \
        requires(FloatComp<A> && std::is_same_v<D, double>)     \
    constexpr __VA_ARGS__ operator sym(const A& a, D& b) {      \
        return __VA_ARGS__(static_cast<double>(a) sym b);       \
    }                                                           \
    template <class D, class A>                                 \
        requires(FloatComp<A> && std::is_same_v<D, double>)     \
    constexpr __VA_ARGS__ operator sym(D& a, const A& b) {      \
        return __VA_ARGS__(a sym static_cast<double>(b));       \
    }
SM_COMP_DOUBLE(+, comps_t<double, A, A>)
SM_COMP_DOUBLE(-, comps_t<double, A, A>)
SM_COMP_DOUBLE(*, comps_t<double, A, A>)
SM_COMP_DOUBLE(/, comps_t<double, A, A>)
// v.x < 0.1: C++ compares with the double 0.1. (A component of a half vector
// and a literal are for the operators of the languages.)
template <class A, class B>
constexpr bool comp_literal() {
    return ((FloatComp<A> || HalfComp<A> || IntComp<A>) && std::is_floating_point_v<B>) ||
           ((FloatComp<B> || HalfComp<B> || IntComp<B>) && std::is_floating_point_v<A>) ||
           (DoubleComp<A> && std::is_same_v<B, long double>) || (DoubleComp<B> && std::is_same_v<A, long double>);
}
template <class A, class B>
concept CompLiteral = comp_literal<A, B>();
#define SM_COMP_CMP(sym)                                                                                             \
    template <class A, class B>                                                                                      \
        requires(CompLiteral<A, B> && !HlslOp<A, B> && !GlslShortOp<A, B>)                                                                 \
    constexpr bool operator sym(const A& a, const B& b) {                                                            \
        using E = operand_t<A, B, typename std::conditional_t<ScalarComp<A>, scalar_lang<A>, scalar_lang<B>>::type>; \
        return static_cast<E>(a) sym static_cast<E>(b);                                                              \
    }                                                                                                                \
    SM_COMP_DOUBLE(sym, bool)
SM_COMP_CMP(==)
SM_COMP_CMP(!=)
SM_COMP_CMP(<)
SM_COMP_CMP(<=)
SM_COMP_CMP(>)
SM_COMP_CMP(>=)
#undef SM_COMP_CMP
#undef SM_COMP_DOUBLE
}  // namespace float_comps
#undef SM_COMP_OPS
#undef SM_COMP_OP
template <class T>
using sm_elem = typename std::conditional_t<is_shader_scalar_v<T>, scalar_value<T>, std::type_identity<T>>::type;
template <class T = float, int N = 4>
using sm_hlsl_vector = hlsl::vector<sm_elem<T>, N>;
template <class T = float, int R = 4, int C = 4>
using sm_hlsl_matrix = hlsl::matrix<sm_elem<T>, R, C>;
// length(v) where `length` is a macro for this name (SHADER_MATH_SYNTAX_LENGTH_MEMBER)
template <class V>
SHADER_MATH_INLINE auto sm_syntax_length(const V& v) {
    return shader_result<glsl::lang_tag>(glsl::length(v));
}
}  // namespace detail::syntax_names

// Functions of components alone, max(v.x, v.y), give a plain float or double,
// and so do those of a shader_value, for which the overloads above are no exact
// match. What follows would be computed in double, or take a double for a
// literal. Between the headers these come first: they give a shader_value.
// A literal is a plain double or integer: float and half never are, and neither
// is a double lvalue. A using-directive brings them, so that a shader can use
// their names for its own variables and functions.
namespace detail {
template <class A, class Lg>
concept ValueArg = is_whole_v<std::remove_cvref_t<A>> ||
                   std::is_same_v<std::remove_cvref_t<A>, shader_value<typename scalar_value<std::remove_cvref_t<A>>::type, Lg>>;
template <class A, class Lg>
concept CompArg = ValueArg<A, Lg> || std::is_same_v<A, double&> || std::is_same_v<std::remove_cvref_t<A>, float> ||
                  is_half_elem_v<std::remove_cvref_t<A>> ||
                  (syntax_names::ScalarComp<std::remove_cvref_t<A>> &&
                   std::is_same_v<typename scalar_lang<std::remove_cvref_t<A>>::type, Lg>);
template <class Lg, class... As>
concept CompFnArgs = (CompArg<As, Lg> || ...) &&
                     ((is_shader_scalar_v<std::remove_cvref_t<As>> || ShaderOperand<std::remove_cvref_t<As>, Lg>) && ...);
// for the names that the C library has as well: with v[i] and literals alone,
// its overloads are as good
template <class Lg, class... As>
concept CompFnArgsC = CompFnArgs<Lg, As...> && (std::is_class_v<std::remove_cvref_t<As>> || ...);
template <class A>
constexpr decltype(auto) comp_value(const A& a) {
    if constexpr (std::is_same_v<typename scalar_value<A>::type, double>)
        return shader_double<typename scalar_lang<A>::type>(static_cast<double>(a));
    else
        return (a);
}
// A is what A&& deduces
template <class Lg, class A>
constexpr decltype(auto) comp_arg(const std::remove_reference_t<A>& a) {
    using V = std::remove_cvref_t<A>;
    if constexpr (std::is_same_v<A, double&>)
        return shader_double<Lg>(a);
    else if constexpr (ValueArg<A, Lg>)
        return static_cast<const shader_scalar<typename scalar_value<V>::type, Lg>&>(a);
    else if constexpr (std::is_class_v<V> && !is_shader_scalar_v<V>)
        return comp_value(a);
    else
        return (a);
}
template <class Lg, class... As, class R>
constexpr auto shader_fn_result(const R& r) {
    // floor(s) and literals: see shader_whole
    if constexpr ((is_whole_v<std::remove_cvref_t<As>> || ...) &&
                  ((is_whole_v<std::remove_cvref_t<As>> || std::is_arithmetic_v<std::remove_cvref_t<As>>) && ...) &&
                  (std::is_same_v<typename scalar_value<R>::type, float> || is_half_elem_v<typename scalar_value<R>::type>))
        return shader_whole<typename scalar_value<R>::type, Lg>(static_cast<typename scalar_value<R>::type>(r));
    else
        return shader_result<Lg>(r);
}
// an argument that is no literal
template <class A>
inline constexpr bool is_typed_v = std::is_lvalue_reference_v<A> || !std::is_arithmetic_v<std::remove_cvref_t<A>>;
template <class R>
concept FloatOrDouble = std::is_same_v<R, float> || std::is_same_v<R, double> || is_half_elem_v<R>;
}  // namespace detail
// The first takes every call with an argument that is not const, the others the
// const ones, for which the overloads of the language are as good as A&&.
#define SM_COMP_FN1(name)                                                            \
    template <class A>                                                               \
        requires CompFnArgs<lang_tag, A>                                             \
    SHADER_MATH_INLINE auto name(A&& a) {                                            \
        return shader_fn_result<lang_tag, A>(SM_NS::name(comp_arg<lang_tag, A>(a))); \
    }                                                                                \
    template <class T, int N, int I>                                                 \
    SHADER_MATH_INLINE auto name(const swz<T, N, lang_tag, I>& a) {                  \
        return shader_fn_result<lang_tag>(SM_NS::name(comp_value(a)));               \
    }
#define SM_COMP_FN2(name) SM_COMP_FN2_IF(name, CompFnArgs)
#define SM_COMP_FN2_IF(name, cond)                                                                                \
    template <class A, class B>                                                                                   \
        requires cond<lang_tag, A, B>                                                                             \
    SHADER_MATH_INLINE auto name(A&& a, B&& b) {                                                                  \
        return shader_fn_result<lang_tag, A, B>(SM_NS::name(comp_arg<lang_tag, A>(a), comp_arg<lang_tag, B>(b))); \
    }                                                                                                             \
    template <class T, int N, int I, class U, int M, int J>                                                       \
    SHADER_MATH_INLINE auto name(const swz<T, N, lang_tag, I>& a, const swz<U, M, lang_tag, J>& b) {              \
        return shader_fn_result<lang_tag>(SM_NS::name(comp_value(a), comp_value(b)));                             \
    }
#define SM_COMP_FN3(name) SM_COMP_FN3_IF(name, CompFnArgs)
#define SM_COMP_FN3_IF(name, cond)                                                                                                             \
    template <class A, class B, class C>                                                                                                       \
        requires cond<lang_tag, A, B, C>                                                                                                       \
    SHADER_MATH_INLINE auto name(A&& a, B&& b, C&& c) {                                                                                        \
        return shader_fn_result<lang_tag, A, B, C>(SM_NS::name(comp_arg<lang_tag, A>(a), comp_arg<lang_tag, B>(b), comp_arg<lang_tag, C>(c))); \
    }                                                                                                                                          \
    template <class T, int N, int I, class U, int M, int J, class V, int L, int K>                                                             \
    SHADER_MATH_INLINE auto name(const swz<T, N, lang_tag, I>& a, const swz<U, M, lang_tag, J>& b, const swz<V, L, lang_tag, K>& c) {          \
        return shader_fn_result<lang_tag>(SM_NS::name(comp_value(a), comp_value(b), comp_value(c)));                                           \
    }
// what gives a plain float or double for other arguments, one of them no literal
#define SM_COMP_RESULT(name) SM_COMP_RESULT_IF(name, (is_typed_v<As> || ...))
#define SM_COMP_RESULT_IF(name, ...)                        \
    template <class... As>                                  \
        requires((__VA_ARGS__) && requires(As&&... as) {    \
            { SM_NS::name(as...) } -> FloatOrDouble;        \
        })                                                  \
    SHADER_MATH_INLINE auto name(As&&... as) {              \
        return shader_result<lang_tag>(SM_NS::name(as...)); \
    }
// For const arguments (a parameter `const float3 v`, `static const float s`) the
// overloads of the language are more specialized than As&&. In HLSL, where each
// name has one, these have its parameters and more constraints.
#define SM_CONST_RESULT1(name, cond)                    \
    template <class A>                                  \
        requires(cond<A> && requires(const A& a) {      \
            { SM_NS::name(a) } -> FloatOrDouble;        \
        })                                              \
    SHADER_MATH_INLINE auto name(const A& a) {          \
        return shader_result<lang_tag>(SM_NS::name(a)); \
    }
#define SM_CONST_RESULT(name, cond, ...)                                \
    template <class... As>                                              \
        requires(cond<__VA_ARGS__ As...> && requires(const As&... as) { \
            { SM_NS::name(as...) } -> FloatOrDouble;                    \
        })                                                              \
    SHADER_MATH_INLINE auto name(const As&... as) {                     \
        return shader_result<lang_tag>(SM_NS::name(as...));             \
    }
#define SM_CONST_RESULT_OUT(name)                                   \
    template <class A, class O>                                     \
        requires(HlslOutCall<A, O> && requires(const A& a, O&& o) { \
            { SM_NS::name(a, o) } -> FloatOrDouble;                 \
        })                                                          \
    SHADER_MATH_INLINE auto name(const A& a, O&& o) {               \
        return shader_result<lang_tag>(SM_NS::name(a, o));          \
    }
// In GLSL a name has several, and these are more specialized than each: S is a
// variable, V a component, B anything
#define SM_KIND_T_B(n) class B##n
#define SM_KIND_A_B(n) const B##n&
#define SM_KIND_T_S(n) class T##n
#define SM_KIND_A_S(n) const shader_scalar<T##n, lang_tag>&
#define SM_KIND_T_V(n) class T##n, int N##n, int I##n
#define SM_KIND_A_V(n) const swz<T##n, N##n, lang_tag, I##n>&
#define SM_CONST1_K(name, k)                            \
    template <SM_KIND_T_##k(1)>                         \
    SHADER_MATH_INLINE auto name(SM_KIND_A_##k(1) a) {  \
        return shader_result<lang_tag>(SM_NS::name(a)); \
    }
// the language's own take As&&
#define SM_FORWARD_RESULT(name)                                      \
    template <class... As>                                           \
        requires(SM_NS::name##_call<As...> && requires(As&&... as) { \
            { SM_NS::name(as...) } -> FloatOrDouble;                 \
        })                                                           \
    SHADER_MATH_INLINE auto name(As&&... as) {                       \
        return shader_result<lang_tag>(SM_NS::name(as...));          \
    }
// modf(x, out ip), frexp(x, out e), ldexp(x, e)
#define SM_CONST_LAST(name, k, O)                                         \
    template <SM_KIND_T_##k(1), class B>                                  \
        requires requires(SM_KIND_A_##k(1) a, O b) { SM_NS::name(a, b); } \
    SHADER_MATH_INLINE auto name(SM_KIND_A_##k(1) a, O b) {               \
        return shader_result<lang_tag>(SM_NS::name(a, b));                \
    }
// mix(x, y, a bool)
#define SM_CONST_MIX(k, l)                                                            \
    template <SM_KIND_T_##k(1), SM_KIND_T_##l(2), class C>                            \
        requires requires(SM_KIND_A_##k(1) a, SM_KIND_A_##l(2) b, const C& c) {       \
            { SM_NS::mix(a, b, c) } -> FloatOrDouble;                                 \
        }                                                                             \
    SHADER_MATH_INLINE auto mix(SM_KIND_A_##k(1) a, SM_KIND_A_##l(2) b, const C& c) { \
        return shader_result<lang_tag>(SM_NS::mix(a, b, c));                          \
    }
// intBitsToFloat(i), asfloat(u) of a const variable
#define SM_CONST_BITS(name, I) \
    SHADER_MATH_INLINE auto name(const I& a) { return shader_result<lang_tag>(SM_NS::name(a)); }
// m._12 of a const matrix
#define SM_ELEM_FN1(name)                                              \
    template <class T, int R, int C, int I, int J>                     \
    SHADER_MATH_INLINE auto name(const mswz<T, R, C, I, J>& a) {       \
        return shader_fn_result<lang_tag>(SM_NS::name(comp_value(a))); \
    }
// HLSL floor, ceil, round, trunc
#define SM_WHOLE_FN(name)                                                               \
    template <class A>                                                                  \
        requires(CompFnArgs<lang_tag, A> || is_shader_scalar_v<std::remove_cvref_t<A>>) \
    SHADER_MATH_INLINE auto name(A&& a) {                                               \
        return whole_result(SM_NS::name(comp_arg<lang_tag, A>(a)));                     \
    }                                                                                   \
    template <class T, int N, int I>                                                    \
    SHADER_MATH_INLINE auto name(const swz<T, N, lang_tag, I>& a) {                     \
        return whole_result(SM_NS::name(comp_value(a)));                                \
    }                                                                                   \
    template <class T, int R, int C, int I, int J>                                      \
    SHADER_MATH_INLINE auto name(const mswz<T, R, C, I, J>& a) {                        \
        return whole_result(SM_NS::name(comp_value(a)));                                \
    }                                                                                   \
    template <class T>                                                                  \
    SHADER_MATH_INLINE auto name(const shader_scalar<T, lang_tag>& a) {                 \
        return whole_result(SM_NS::name(a));                                            \
    }
// Of integers and literals alone: the C library's pow would be chosen for
// pow(i, 2.0), which computes in double. No templates, because those of the C++
// library are as good. In HLSL the result converts to int, as what floor gives.
// (sin(i) ... are plain functions of hlsl, which these cannot precede.)
// With an element of a vector (pow(v[0], 2)) the result is that of an operator.
#define SM_INT_FN1_OF(name, A) \
    SHADER_MATH_INLINE int_fn_result name(A a) { return int_fn_result(SM_NS::name(static_cast<float>(a))); }
#define SM_INT_FN1(name) SM_INT_FN1_OF(name, int) SM_INT_FN1_OF(name, unsigned)
#define SM_INT_FN2_OF(name, A, B)                                                        \
    SHADER_MATH_INLINE int_fn_result name(A a, B b) {                                    \
        return int_fn_result(SM_NS::name(static_cast<float>(a), static_cast<float>(b))); \
    }
#define SM_INT_FN2(name)                                                       \
    SM_INT_FN2_OF(name, int, int) SM_INT_FN2_OF(name, int, unsigned)           \
    SM_INT_FN2_OF(name, unsigned, int) SM_INT_FN2_OF(name, unsigned, unsigned) \
    SM_INT_FN2_OF(name, int, double) SM_INT_FN2_OF(name, double, int)          \
    SM_INT_FN2_OF(name, unsigned, double) SM_INT_FN2_OF(name, double, unsigned)
#define SM_ELEM_FN2_OF(name, A, B)                                                       \
    SHADER_MATH_INLINE shader_value<float, lang_tag> name(A a, B b) {                    \
        return shader_value<float, lang_tag>(SM_NS::name(static_cast<float>(a), static_cast<float>(b))); \
    }
#define SM_ELEM_FN2(name)                                                       \
    SM_ELEM_FN2_OF(name, float, int) SM_ELEM_FN2_OF(name, int, float)           \
    SM_ELEM_FN2_OF(name, float, unsigned) SM_ELEM_FN2_OF(name, unsigned, float) \
    SM_ELEM_FN2_OF(name, float, double) SM_ELEM_FN2_OF(name, double, float)
namespace detail::hlsl_comp_fns {
#define SM_NS ::shader_math::hlsl
using lang_tag = hlsl::lang_tag;
template <class R>
constexpr auto whole_result(const R& r) {
    if constexpr (std::is_same_v<R, float> || is_half_elem_v<R>)
        return shader_whole<R, lang_tag>(r);
    else
        return shader_result<lang_tag>(r);
}
SM_COMP_FN1(abs) SM_COMP_FN1(acos) SM_COMP_FN1(asin) SM_COMP_FN1(atan) SM_COMP_FN1(cos)
SM_COMP_FN1(cosh) SM_COMP_FN1(degrees) SM_COMP_FN1(exp) SM_COMP_FN1(exp2) SM_COMP_FN1(frac)
SM_COMP_FN1(log) SM_COMP_FN1(log10) SM_COMP_FN1(log2) SM_COMP_FN1(radians) SM_COMP_FN1(rcp)
SM_COMP_FN1(rsqrt) SM_COMP_FN1(saturate) SM_COMP_FN1(sin) SM_COMP_FN1(sinh) SM_COMP_FN1(sqrt)
SM_COMP_FN1(tan) SM_COMP_FN1(tanh)
SM_WHOLE_FN(ceil) SM_WHOLE_FN(floor) SM_WHOLE_FN(round) SM_WHOLE_FN(trunc)
SM_COMP_FN2_IF(atan2, CompFnArgsC) SM_COMP_FN2_IF(fmod, CompFnArgsC) SM_COMP_FN2_IF(ldexp, CompFnArgsC) SM_COMP_FN2(max) SM_COMP_FN2(min)
SM_COMP_FN2_IF(pow, CompFnArgsC) SM_COMP_FN2(step)
SM_COMP_FN3(clamp) SM_COMP_FN3(lerp) SM_COMP_FN3(mad) SM_COMP_FN3(smoothstep)
using int_fn_result = shader_whole<float, lang_tag>;
SM_INT_FN1(degrees) SM_INT_FN1(radians) SM_INT_FN1(rcp) SM_INT_FN1(rsqrt) SM_INT_FN1(saturate)
SM_INT_FN2(atan2) SM_INT_FN2(fmod) SM_INT_FN2(pow) SM_INT_FN2(step)
SM_ELEM_FN2(atan2) SM_ELEM_FN2(fmod) SM_ELEM_FN2(pow)
// not (double, int), which the C library has
SM_INT_FN2_OF(ldexp, int, int) SM_INT_FN2_OF(ldexp, int, unsigned) SM_INT_FN2_OF(ldexp, int, double)
SM_INT_FN2_OF(ldexp, unsigned, int) SM_INT_FN2_OF(ldexp, unsigned, unsigned) SM_INT_FN2_OF(ldexp, unsigned, double)
SM_INT_FN2_OF(ldexp, double, unsigned)
SM_COMP_RESULT_IF(asdouble, sizeof...(As) == 2)
SM_COMP_RESULT_IF(asfloat, sizeof...(As) == 1) SM_COMP_RESULT_IF(f16tof32, sizeof...(As) == 1)
SM_COMP_RESULT(fma) SM_COMP_RESULT(mul) SM_COMP_RESULT(select)
SM_COMP_RESULT(modf) SM_COMP_RESULT(frexp)
SM_ELEM_FN1(abs) SM_ELEM_FN1(acos) SM_ELEM_FN1(asin) SM_ELEM_FN1(atan) SM_ELEM_FN1(cos)
SM_ELEM_FN1(cosh) SM_ELEM_FN1(degrees) SM_ELEM_FN1(exp) SM_ELEM_FN1(exp2) SM_ELEM_FN1(frac)
SM_ELEM_FN1(log) SM_ELEM_FN1(log10) SM_ELEM_FN1(log2) SM_ELEM_FN1(radians) SM_ELEM_FN1(rcp)
SM_ELEM_FN1(rsqrt) SM_ELEM_FN1(saturate) SM_ELEM_FN1(sin) SM_ELEM_FN1(sinh) SM_ELEM_FN1(sqrt)
SM_ELEM_FN1(tan) SM_ELEM_FN1(tanh)
#if defined(SHADER_MATH_HAS_HALF)
SM_COMP_RESULT_IF(asfloat16, sizeof...(As) == 1) SM_CONST_RESULT1(asfloat16, HlslBits16Call)
#endif
SM_CONST_RESULT1(asfloat, HlslBits32Call) SM_CONST_RESULT1(f16tof32, HlslCall)
SM_CONST_RESULT(asdouble, HlslCallOf, 2,) SM_CONST_RESULT(fma, HlslFmaCall, )
SM_CONST_RESULT_OUT(modf) SM_CONST_RESULT_OUT(frexp)
template <class A, class B>
    requires(HlslArg<A> && HlslArg<B> && (std::is_class_v<A> || std::is_class_v<B>) && requires(const A& a, const B& b) {
        { hlsl::mul(a, b) } -> FloatOrDouble;
    })
SHADER_MATH_INLINE auto mul(const A& a, const B& b) {
    return shader_result<lang_tag>(hlsl::mul(a, b));
}
template <class M, class A, class B>
    requires(HlslSelectCall<M, A, B> && (std::is_class_v<A> || std::is_class_v<B>) && requires(const M& c, const A& a, const B& b) {
        { hlsl::select(c, a, b) } -> FloatOrDouble;
    })
SHADER_MATH_INLINE auto select(const M& c, const A& a, const B& b) {
    return shader_result<lang_tag>(hlsl::select(c, a, b));
}
template <int N, FloatOrDouble T>
SHADER_MATH_INLINE auto determinant(const hlsl::matrix<T, N, N>& m) {
    return shader_result<lang_tag>(hlsl::determinant(m));
}
#undef SM_NS
}  // namespace detail::hlsl_comp_fns
namespace detail::glsl_comp_fns {
#define SM_NS ::shader_math::glsl
using lang_tag = glsl::lang_tag;
SM_COMP_FN1(abs) SM_COMP_FN1(acos) SM_COMP_FN1(acosh) SM_COMP_FN1(asin) SM_COMP_FN1(asinh)
SM_COMP_FN1(atan) SM_COMP_FN1(atanh) SM_COMP_FN1(ceil) SM_COMP_FN1(cos) SM_COMP_FN1(cosh)
SM_COMP_FN1(degrees) SM_COMP_FN1(exp) SM_COMP_FN1(exp2) SM_COMP_FN1(floor) SM_COMP_FN1(fract)
SM_COMP_FN1(inversesqrt) SM_COMP_FN1(log) SM_COMP_FN1(log2) SM_COMP_FN1(radians) SM_COMP_FN1(round)
SM_COMP_FN1(roundEven) SM_COMP_FN1(sign) SM_COMP_FN1(sin) SM_COMP_FN1(sinh) SM_COMP_FN1(sqrt)
SM_COMP_FN1(tan) SM_COMP_FN1(tanh) SM_COMP_FN1(trunc)
SM_COMP_FN2(atan) SM_COMP_FN2(max) SM_COMP_FN2(min) SM_COMP_FN2(mod) SM_COMP_FN2_IF(pow, CompFnArgsC) SM_COMP_FN2(step)
SM_COMP_FN3(clamp) SM_COMP_FN3_IF(fma, CompFnArgsC) SM_COMP_FN3(mix) SM_COMP_FN3(smoothstep)
using int_fn_result = shader_value<float, lang_tag>;
SM_INT_FN1(acos) SM_INT_FN1(acosh) SM_INT_FN1(asin) SM_INT_FN1(asinh) SM_INT_FN1(atan)
SM_INT_FN1(atanh) SM_INT_FN1(ceil) SM_INT_FN1(cos) SM_INT_FN1(cosh) SM_INT_FN1(degrees)
SM_INT_FN1(exp) SM_INT_FN1(exp2) SM_INT_FN1(floor) SM_INT_FN1(fract) SM_INT_FN1(inversesqrt)
SM_INT_FN1(log) SM_INT_FN1(log2) SM_INT_FN1(radians) SM_INT_FN1(round) SM_INT_FN1(roundEven)
SM_INT_FN1(sin) SM_INT_FN1(sinh) SM_INT_FN1(sqrt) SM_INT_FN1(tan) SM_INT_FN1(tanh) SM_INT_FN1(trunc)
SM_INT_FN2(atan) SM_INT_FN2(mod) SM_INT_FN2(pow) SM_INT_FN2(step)
SM_ELEM_FN2(pow) // the others are templates, and the C++ library has no such one
// a 16-bit integer: pow(2.0, i16), where the C++ library's template is as good
#define SM_POW16_OF(S, A) SM_INT_FN2_OF(pow, S, A) SM_INT_FN2_OF(pow, A, S)
#define SM_POW16(S) SM_POW16_OF(S, int) SM_POW16_OF(S, unsigned) SM_POW16_OF(S, double)
SM_POW16(std::int16_t) SM_POW16(std::uint16_t)
#undef SM_POW16
#undef SM_POW16_OF
SM_COMP_RESULT(mix) SM_COMP_RESULT(modf) SM_COMP_RESULT(frexp) SM_COMP_RESULT(ldexp)
SM_FORWARD_RESULT(normalize) SM_FORWARD_RESULT(reflect) SM_FORWARD_RESULT(refract) SM_FORWARD_RESULT(faceforward)
SM_CONST_LAST(ldexp, S, B) SM_CONST_LAST(ldexp, V, B)
SM_CONST_LAST(modf, S, B&) SM_CONST_LAST(modf, V, B&) SM_CONST_LAST(frexp, S, B&) SM_CONST_LAST(frexp, V, B&)
// next to frexp(x, int&) of the language
template <class T>
SHADER_MATH_INLINE auto frexp(const shader_scalar<T, lang_tag>& a, int& e) {
    return shader_result<lang_tag>(glsl::frexp(a, e));
}
template <class T, int N, int I>
SHADER_MATH_INLINE auto frexp(const swz<T, N, lang_tag, I>& a, int& e) {
    return shader_result<lang_tag>(glsl::frexp(a, e));
}
SM_CONST_MIX(S, S) SM_CONST_MIX(S, V) SM_CONST_MIX(V, S) SM_CONST_MIX(V, V)
SM_CONST_MIX(S, B) SM_CONST_MIX(V, B) SM_CONST_MIX(B, S) SM_CONST_MIX(B, V)
SM_CONST_BITS(intBitsToFloat, int) SM_CONST_BITS(uintBitsToFloat, int) SM_CONST_BITS(uintBitsToFloat, unsigned)
SM_CONST1_K(intBitsToFloat, V) SM_CONST1_K(uintBitsToFloat, V)
#if defined(SHADER_MATH_HAS_HALF)
SM_COMP_RESULT_IF(int16BitsToFloat16, sizeof...(As) == 1) SM_COMP_RESULT_IF(uint16BitsToFloat16, sizeof...(As) == 1)
SM_CONST_BITS(int16BitsToFloat16, std::int16_t) SM_CONST_BITS(uint16BitsToFloat16, std::uint16_t)
SM_CONST1_K(int16BitsToFloat16, V) SM_CONST1_K(uint16BitsToFloat16, V)
#endif
template <class A>
    requires(VecArg<A, unsigned, 2, lang_tag> && !std::is_arithmetic_v<A>)
SHADER_MATH_INLINE auto packDouble2x32(const A& a) {
    return shader_result<lang_tag>(glsl::packDouble2x32(a));
}
SM_COMP_RESULT_IF(packDouble2x32, sizeof...(As) == 1)
SM_COMP_RESULT_IF(intBitsToFloat, sizeof...(As) == 1)
SM_COMP_RESULT_IF(uintBitsToFloat, sizeof...(As) == 1)
template <int N, FloatOrDouble T>
SHADER_MATH_INLINE auto determinant(const glsl::matrix<N, N, T>& m) {
    return shader_result<lang_tag>(glsl::determinant(m));
}
#undef SM_NS
}  // namespace detail::glsl_comp_fns
#undef SM_COMP_FN1
#undef SM_COMP_FN2
#undef SM_COMP_FN2_IF
#undef SM_COMP_FN3
#undef SM_COMP_FN3_IF
#undef SM_COMP_RESULT
#undef SM_COMP_RESULT_IF
#undef SM_WHOLE_FN
#undef SM_CONST_RESULT1
#undef SM_CONST_RESULT
#undef SM_CONST_RESULT_OUT
#undef SM_KIND_T_B
#undef SM_KIND_A_B
#undef SM_KIND_T_S
#undef SM_KIND_A_S
#undef SM_KIND_T_V
#undef SM_KIND_A_V
#undef SM_CONST1_K
#undef SM_FORWARD_RESULT
#undef SM_CONST_LAST
#undef SM_CONST_MIX
#undef SM_CONST_BITS
#undef SM_ELEM_FN1
#undef SM_INT_FN1
#undef SM_INT_FN1_OF
#undef SM_INT_FN2
#undef SM_INT_FN2_OF
#undef SM_ELEM_FN2
#undef SM_ELEM_FN2_OF

#define SM_IO(T) using T = SM_NS::T&;
#define SM_IO_VEC(T) SM_IO(T##1) SM_IO(T##2) SM_IO(T##3) SM_IO(T##4)
#define SM_IO_ROW(T) SM_IO(T##x1) SM_IO(T##x2) SM_IO(T##x3) SM_IO(T##x4)
#define SM_IO_MAT(T) SM_IO_ROW(T##1) SM_IO_ROW(T##2) SM_IO_ROW(T##3) SM_IO_ROW(T##4)
namespace detail::hlsl_inout {
#define SM_NS ::shader_math::hlsl
using sm_hlsl_float = syntax_names::sm_hlsl_float&;
using sm_hlsl_double = syntax_names::sm_hlsl_double&;
using sm_plain_float = float&;
using sm_int = int&;
using sm_bool = bool&;
using sm_double = double&;
namespace sm_hlsl_unsigned {
using sm_int = unsigned&;
}
template <class T = float, int N = 4>
using vector = hlsl::vector<T, N>&;
template <class T = float, int R = 4, int C = 4>
using matrix = hlsl::matrix<T, R, C>&;
template <class T = float, int N = 4>
using sm_hlsl_vector = syntax_names::sm_hlsl_vector<T, N>&;
template <class T = float, int R = 4, int C = 4>
using sm_hlsl_matrix = syntax_names::sm_hlsl_matrix<T, R, C>&;
SM_IO_VEC(float) SM_IO_VEC(double) SM_IO_VEC(bool) SM_IO(uint) SM_IO(dword) SM_IO_VEC(int)
SM_IO_VEC(uint) SM_IO(int16_t) SM_IO(uint16_t) SM_IO(int64_t) SM_IO(uint64_t) SM_IO_VEC(int16_t)
SM_IO_VEC(uint16_t) SM_IO_VEC(int64_t) SM_IO_VEC(uint64_t) SM_IO(float32_t) SM_IO_VEC(float32_t)
SM_IO(float64_t) SM_IO_VEC(float64_t) SM_IO(int32_t) SM_IO_VEC(int32_t) SM_IO(uint32_t)
SM_IO_VEC(uint32_t) SM_IO_VEC(dword) SM_IO(min16int) SM_IO_VEC(min16int) SM_IO(min12int)
SM_IO_VEC(min12int) SM_IO(min16uint) SM_IO_VEC(min16uint) SM_IO_MAT(float) SM_IO_MAT(double)
SM_IO_MAT(bool) SM_IO_MAT(int) SM_IO_MAT(uint) SM_IO_MAT(float32_t) SM_IO_MAT(float64_t)
SM_IO_MAT(int32_t) SM_IO_MAT(uint32_t) SM_IO_MAT(dword) SM_IO(uint8_t4_packed)
SM_IO(int8_t4_packed)
#if defined(SHADER_MATH_HAS_HALF)
SM_IO(half) SM_IO_VEC(half) SM_IO(float16_t) SM_IO_VEC(float16_t) SM_IO(min16float)
SM_IO_VEC(min16float) SM_IO(min10float) SM_IO_VEC(min10float) SM_IO_MAT(half) SM_IO_MAT(float16_t)
SM_IO_MAT(min16float) SM_IO_MAT(min10float)
using sm_plain_hlsl_float16 = SM_NS::float16_t&;
using sm_hlsl_float16 = SM_NS::sm_hlsl_float16&;
using sm_hlsl_half = SM_NS::sm_hlsl_half&;
using sm_hlsl_min16float = SM_NS::sm_hlsl_half&;
using sm_hlsl_min10float = SM_NS::sm_hlsl_half&;
#endif
#undef SM_NS
}  // namespace detail::hlsl_inout

#undef SM_IO_VEC
#undef SM_IO_MAT
#define SM_IO_VEC(T) SM_IO(T##2) SM_IO(T##3) SM_IO(T##4)
#define SM_IO_COL(T) SM_IO(T) SM_IO(T##x2) SM_IO(T##x3) SM_IO(T##x4)
#define SM_IO_MAT(T) SM_IO_COL(T##2) SM_IO_COL(T##3) SM_IO_COL(T##4)
namespace detail::glsl_inout {
#define SM_NS ::shader_math::glsl
using sm_glsl_float = syntax_names::sm_glsl_float&;
using sm_glsl_double = syntax_names::sm_glsl_double&;
using sm_plain_float = float&;
using sm_int = int&;
using sm_bool = bool&;
using sm_double = double&;
SM_IO_VEC(vec) SM_IO_VEC(f32vec) SM_IO(float32_t) SM_IO(float64_t) SM_IO_VEC(dvec)
SM_IO_VEC(f64vec) SM_IO_VEC(bvec) SM_IO(uint) SM_IO_VEC(ivec) SM_IO_VEC(uvec) SM_IO(int32_t)
SM_IO(uint32_t) SM_IO_VEC(i32vec) SM_IO_VEC(u32vec) SM_IO(int16_t) SM_IO(uint16_t) SM_IO(int64_t)
SM_IO(uint64_t) SM_IO_VEC(i16vec) SM_IO_VEC(u16vec) SM_IO_VEC(i64vec) SM_IO_VEC(u64vec)
SM_IO_MAT(mat) SM_IO_MAT(f32mat) SM_IO_MAT(dmat) SM_IO_MAT(f64mat)
#if defined(SHADER_MATH_HAS_HALF)
SM_IO(float16_t) SM_IO_VEC(f16vec) SM_IO_MAT(f16mat)
using sm_plain_glsl_float16 = SM_NS::float16_t&;
using sm_glsl_float16 = SM_NS::sm_glsl_float16&;
#endif
#undef SM_NS
}  // namespace detail::glsl_inout
#undef SM_IO
#undef SM_IO_VEC
#undef SM_IO_ROW
#undef SM_IO_COL
#undef SM_IO_MAT

}  // namespace shader_math
