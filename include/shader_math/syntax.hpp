// Opt-in: shader code that C++ has no syntax for. This header goes with the
// other includes; hlsl_syntax_begin.hpp / glsl_syntax_begin.hpp and
// syntax_end.hpp go around the shader code and redefine words in between.
//
// shader_float is what they put behind the keyword `float`: a class, because a
// C++ float cannot have s.xxx (or, in HLSL, s % t). Every operator and function
// takes it as one component, the way it takes v.x.
#pragma once

#include <type_traits>

#include "shader_math.hpp"

#define SHADER_MATH_SYNTAX 1

// gcc's -fsingle-precision-constant makes 1.0 a float, and `c ? s : 1.0` has no
// common type then
static_assert(sizeof(1.0) != sizeof(float),
              "shader-math: <shader_math/syntax.hpp> does not work with -fsingle-precision-constant");

namespace shader_math {
namespace detail {

template <class Lg>
struct shader_float;
template <class S>
inline constexpr bool is_shader_float_v = false;
template <class Lg>
inline constexpr bool is_shader_float_v<shader_float<Lg>> = true;

template <class Lg>
struct scalar_value<shader_float<Lg>> {
    using type = float;
};
template <class Lg>
struct swz_elem<shader_float<Lg>> {
    using type = float;
};
template <class Lg>
struct scalar_elem<shader_float<Lg>> {
    using type = float;
};
template <class Lg>
struct scalar_lang<shader_float<Lg>> {
    using type = Lg;
};

// a scalar operand next to a shader_float: a number or a component
template <class S, class Lg>
concept ShaderOperand =
    !is_shader_float_v<S> && CvtScalar<S, float> &&
    (std::is_arithmetic_v<S> || is_half_elem_v<S> || std::is_same_v<typename scalar_lang<S>::type, Lg>) &&
    (!is_glsl_v<Lg> || !std::is_same_v<typename scalar_value<S>::type, bool>);
// a component of a double vector is a double; a plain double is a literal
template <class S, class Lg>
using shader_result_t =
    std::conditional_t<std::is_class_v<S> && std::is_same_v<typename scalar_value<S>::type, double>, double,
                       shader_float<Lg>>;
template <class S>
using shader_operand_t =
    std::conditional_t<std::is_class_v<S> && std::is_same_v<typename scalar_value<S>::type, double>, double, float>;

template <class Lg>
struct shader_float {
    union {
        float value_;
        swz<float, 1, Lg, 0> x, r;
        swz<float, 1, Lg, 0, 0> xx, rr;
        swz<float, 1, Lg, 0, 0, 0> xxx, rrr;
        swz<float, 1, Lg, 0, 0, 0, 0> xxxx, rrrr;
    };

    shader_float() = default;
    constexpr shader_float(const shader_float& o) : value_(o.value_) {}
    constexpr shader_float& operator=(const shader_float& o) {
        value_ = o.value_;
        return *this;
    }
    constexpr shader_float(float f) : value_(f) {}
    template <class S>
        requires(!is_shader_float_v<S> && !std::is_same_v<S, float> && CvtScalar<S, float>)
    constexpr shader_float(const S& s) : value_(static_cast<float>(s)) {}
    // float(v): the first component
    template <class V>
        requires(!is_glsl_v<Lg> && !CvtScalar<V, float> && requires(const V& v) { static_cast<float>(v); })
    SHADER_MATH_INLINE explicit shader_float(const V& v) : value_(static_cast<float>(v)) {}

    template <class V>
        requires(is_glsl_v<Lg> && !CvtScalar<V, float> && !std::is_arithmetic_v<V> &&
                 (requires(const V& v) { static_cast<float>(v[0]); } || requires(const V& v) { static_cast<float>(v[0][0]); } ||
                  VecLike<V>))
    SHADER_MATH_INLINE explicit shader_float(const V& v) : value_(first(v)) {}

    // Implicit to a float (m[0][1] = s) and, in HLSL, to the integers that no
    // literal has (uint u = s). To an int and a double it takes a cast: with an
    // implicit one, `c ? s : 1.0` and `c ? s : 0` would have no common type.
    template <class T>
        requires(std::is_arithmetic_v<T> || is_half_elem_v<T>)
    constexpr explicit(!(std::is_same_v<T, float> ||
                         (!is_glsl_v<Lg> && is_int_elem_v<T> && !std::is_same_v<T, int>)))
    operator T() const {
        if constexpr (is_int_elem_v<T>) {
            return int_lane::f2int<T>(value_);
        } else {
            return static_cast<T>(value_);
        }
    }

    template <class V>
    static SHADER_MATH_INLINE float first(const V& v) {
        if constexpr (VecLike<V>)
            return static_cast<float>(to_vec(v)[0]);
        else if constexpr (requires { static_cast<float>(v[0]); })
            return static_cast<float>(v[0]);
        else
            return static_cast<float>(v[0][0]);
    }

    constexpr shader_float operator+() const { return *this; }
    constexpr shader_float operator-() const { return -value_; }
    SHADER_MATH_INLINE shader_float& operator++() { return *this = value_ + 1.0f; }
    SHADER_MATH_INLINE shader_float& operator--() { return *this = value_ - 1.0f; }
    SHADER_MATH_INLINE shader_float operator++(int) {
        const float old = value_;
        value_ += 1.0f;
        return old;
    }
    SHADER_MATH_INLINE shader_float operator--(int) {
        const float old = value_;
        value_ -= 1.0f;
        return old;
    }

#define SM_SHADER_OP(sym)                                                                        \
    friend constexpr shader_float operator sym(shader_float a, shader_float b) {                 \
        return a.value_ sym b.value_;                                                            \
    }                                                                                            \
    template <class S>                                                                           \
        requires ShaderOperand<S, Lg>                                                            \
    friend constexpr shader_result_t<S, Lg> operator sym(const shader_float& a, const S& b) {    \
        return a.value_ sym static_cast<shader_operand_t<S>>(b);                                 \
    }                                                                                            \
    template <class S>                                                                           \
        requires ShaderOperand<S, Lg>                                                            \
    friend constexpr shader_result_t<S, Lg> operator sym(const S& a, const shader_float& b) {    \
        return static_cast<shader_operand_t<S>>(a) sym b.value_;                                 \
    }                                                                                            \
    SHADER_MATH_INLINE shader_float& operator sym##=(shader_float b) {                           \
        value_ = value_ sym b.value_;                                                            \
        return *this;                                                                            \
    }                                                                                            \
    /* a component or a variable of another type on the left */                                  \
    template <class S>                                                                           \
        requires(!std::is_class_v<S> && !std::is_const_v<S> && ShaderOperand<S, Lg> &&           \
                 !std::is_same_v<S, bool> && (!is_glsl_v<Lg> || std::is_floating_point_v<S>))    \
    friend SHADER_MATH_INLINE S& operator sym##=(S& a, const shader_float& b) {                  \
        return a = static_cast<S>(shader_float(static_cast<float>(a) sym b.value_));             \
    }
    SM_SHADER_OP(+)
    SM_SHADER_OP(-)
    SM_SHADER_OP(*)
    SM_SHADER_OP(/)
#undef SM_SHADER_OP

#define SM_SHADER_CMP(sym)                                                       \
    friend constexpr bool operator sym(shader_float a, shader_float b) {         \
        return a.value_ sym b.value_;                                            \
    }                                                                            \
    template <class S>                                                           \
        requires ShaderOperand<S, Lg>                                            \
    friend constexpr bool operator sym(const shader_float& a, const S& b) {      \
        return a.value_ sym static_cast<shader_operand_t<S>>(b);                 \
    }                                                                            \
    template <class S>                                                           \
        requires ShaderOperand<S, Lg>                                            \
    friend constexpr bool operator sym(const S& a, const shader_float& b) {      \
        return static_cast<shader_operand_t<S>>(a) sym b.value_;                 \
    }
    SM_SHADER_CMP(==)
    SM_SHADER_CMP(!=)
    SM_SHADER_CMP(<)
    SM_SHADER_CMP(<=)
    SM_SHADER_CMP(>)
    SM_SHADER_CMP(>=)
#undef SM_SHADER_CMP

    // HLSL s % t: fmod
    friend SHADER_MATH_INLINE shader_float operator%(shader_float a, shader_float b)
        requires(!is_glsl_v<Lg>)
    {
        return ::shader_math::hlsl::fmod(a.value_, b.value_);
    }
    template <class S>
        requires(!is_glsl_v<Lg> && ShaderOperand<S, Lg>)
    friend SHADER_MATH_INLINE shader_float operator%(const shader_float& a, const S& b) {
        return ::shader_math::hlsl::fmod(a.value_, static_cast<float>(b));
    }
    template <class S>
        requires(!is_glsl_v<Lg> && ShaderOperand<S, Lg>)
    friend SHADER_MATH_INLINE shader_float operator%(const S& a, const shader_float& b) {
        return ::shader_math::hlsl::fmod(static_cast<float>(a), b.value_);
    }
    SHADER_MATH_INLINE shader_float& operator%=(shader_float b)
        requires(!is_glsl_v<Lg>)
    {
        return *this = ::shader_math::hlsl::fmod(value_, b.value_);
    }
};

// `inout(T) p`: a reference
template <class T>
using shader_ref_t = T&;

}  // namespace detail

}  // namespace shader_math
