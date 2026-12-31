// Opt-in: shader code that C++ has no syntax for. This header goes with the
// other includes; hlsl_syntax_begin.hpp / glsl_syntax_begin.hpp and
// syntax_end.hpp go around the shader code and redefine words in between.
//
// shader_float is what they put behind the keyword `float`: a class, because a
// C++ float cannot have s.xxx (or, in HLSL, s % t). Every operator and function
// takes it as one component, the way it takes v.x.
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

template <class V>
inline constexpr bool is_fvec_v = false;
template <int N, class T, class Lg>
inline constexpr bool is_fvec_v<fvec<N, T, Lg>> = true;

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

// HLSL: a component of a bool vector (b.x, b[i]), which counts as 0 or 1
template <class S>
inline constexpr bool is_bool_comp_v = false;
template <>
inline constexpr bool is_bool_comp_v<bref<hlsl::lang_tag>> = true;
template <int N, int I>
inline constexpr bool is_bool_comp_v<bswz<N, I, hlsl::lang_tag>> = true;
// a scalar operand next to a shader_float: a number or a component
template <class S, class Lg>
concept ShaderOperand =
    (!is_shader_float_v<S> && CvtScalar<S, float> &&
     (std::is_arithmetic_v<S> || is_half_elem_v<S> || std::is_same_v<typename scalar_lang<S>::type, Lg>) &&
     (!is_glsl_v<Lg> || !std::is_same_v<typename scalar_value<S>::type, bool>)) ||
    (!is_glsl_v<Lg> && is_bool_comp_v<S>);
// a component of a double vector is a double; a plain double is a literal
template <class S, class Lg>
using shader_result_t =
    std::conditional_t<std::is_class_v<S> && std::is_same_v<typename scalar_value<S>::type, double>, double,
                       shader_float<Lg>>;
template <class S>
using shader_operand_t =
    std::conditional_t<std::is_class_v<S> && std::is_same_v<typename scalar_value<S>::type, double>, double, float>;

// what a shader_float converts to besides float
template <class T>
concept ShaderTarget = (std::is_arithmetic_v<T> || is_half_elem_v<T>) && !std::is_same_v<T, float>;

// stands for a member of any type when the members of a struct are counted
struct any_member {
    template <class T>
    operator T() const;
};

template <class Lg>
struct SHADER_MATH_MAY_ALIAS shader_float {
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
        requires(!is_shader_float_v<S> && !std::is_same_v<S, float> && !std::is_same_v<S, any_member> && CvtScalar<S, float>)
    constexpr shader_float(const S& s) : value_(static_cast<float>(s)) {}
    // The first component of a vector: float(v), and in HLSL float f = v. From
    // a swizzle it takes the cast: f(v.xyz) of a function that has a float and
    // a float3 overload would be ambiguous.
    template <class V>
        requires(!is_glsl_v<Lg> && !CvtScalar<V, float> && requires(const V& v) { static_cast<float>(v); })
    SHADER_MATH_INLINE explicit(!is_fvec_v<V> && mat_size_v<V> == 0) shader_float(const V& v) : value_(static_cast<float>(v)) {}

    template <class V>
        requires(is_glsl_v<Lg> && !CvtScalar<V, float> && !std::is_arithmetic_v<V> &&
                 (requires(const V& v) { static_cast<float>(v[0]); } || requires(const V& v) { static_cast<float>(v[0][0]); } ||
                  VecLike<V>))
    SHADER_MATH_INLINE explicit shader_float(const V& v) : value_(first(v)) {}

    // Templates, because operator float() would go on to a double and leave
    // `c ? f(x) : 1.0` without a type.
    template <std::same_as<float> T>
    constexpr operator T() const {
        return value_;
    }
    // HLSL: implicit to every other type (half h = s, uint u = s) but the two
    // that unsuffixed literals have, for `c ? s : 1.0` and `c ? s : 0`.
    template <ShaderTarget T>
    constexpr explicit(is_glsl_v<Lg> || std::is_same_v<T, int> || std::is_same_v<T, double>) operator T() const {
        return to<T>();
    }
    template <class T>
    constexpr T to() const {
        if constexpr (is_int_elem_v<T>)
            return int_lane::f2int<T>(value_);
        else
            return static_cast<T>(value_);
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

    // HLSL f = v.xyz: the first component
    template <class V>
        requires(!is_glsl_v<Lg> && !CvtScalar<V, float> && requires(const V& v) { static_cast<float>(v); })
    SHADER_MATH_INLINE shader_float& operator=(const V& v) {
        value_ = static_cast<float>(v);
        return *this;
    }

    constexpr shader_float<Lg> operator+() const { return value_; }
    constexpr shader_float<Lg> operator-() const { return -value_; }
    SHADER_MATH_INLINE shader_float& operator++() { return *this = value_ + 1.0f; }
    SHADER_MATH_INLINE shader_float& operator--() { return *this = value_ - 1.0f; }
    SHADER_MATH_INLINE shader_float<Lg> operator++(int) {
        const float old = value_;
        value_ += 1.0f;
        return old;
    }
    SHADER_MATH_INLINE shader_float<Lg> operator--(int) {
        const float old = value_;
        value_ -= 1.0f;
        return old;
    }

#define SM_SHADER_ASSIGN(sym)                                          \
    SHADER_MATH_INLINE shader_float& operator sym##=(shader_float b) { \
        value_ = value_ sym b.value_;                                  \
        return *this;                                                  \
    }
    SM_SHADER_ASSIGN(+)
    SM_SHADER_ASSIGN(-)
    SM_SHADER_ASSIGN(*)
    SM_SHADER_ASSIGN(/)
#undef SM_SHADER_ASSIGN
    SHADER_MATH_INLINE shader_float& operator%=(shader_float b)
        requires(!is_glsl_v<Lg>)
    {
        value_ = ::shader_math::hlsl::fmod(value_, b.value_);
        return *this;
    }
};

#define SM_SHADER_OP(sym)                                                                           \
    template <class Lg>                                                                             \
    constexpr shader_float<Lg> operator sym(const shader_float<Lg>& a, const shader_float<Lg>& b) { \
        return a.value_ sym b.value_;                                                               \
    }                                                                                               \
    template <class Lg, ShaderOperand<Lg> S>                                                        \
    constexpr shader_result_t<S, Lg> operator sym(const shader_float<Lg>& a, const S& b) {          \
        return a.value_ sym static_cast<shader_operand_t<S>>(b);                                    \
    }                                                                                               \
    template <class Lg, ShaderOperand<Lg> S>                                                        \
    constexpr shader_result_t<S, Lg> operator sym(const S& a, const shader_float<Lg>& b) {          \
        return static_cast<shader_operand_t<S>>(a) sym b.value_;                                    \
    }                                                                                               \
    /* a component or a variable of another type on the left */                                     \
    template <class Lg, ShaderOperand<Lg> S>                                                        \
        requires(!std::is_class_v<S> && !std::is_const_v<S> &&                                      \
                 !std::is_same_v<S, bool> && (!is_glsl_v<Lg> || std::is_floating_point_v<S>))       \
    SHADER_MATH_INLINE S& operator sym##=(S& a, const shader_float<Lg>& b) {                        \
        /* a double on the left stays a double */                                                   \
        if constexpr (std::is_same_v<S, double>)                                                    \
            return a = a sym static_cast<double>(b.value_);                                         \
        else                                                                                        \
            return a = static_cast<S>(shader_float<Lg>(static_cast<float>(a) sym b.value_));        \
    }
SM_SHADER_OP(+)
SM_SHADER_OP(-)
SM_SHADER_OP(*)
SM_SHADER_OP(/)
#undef SM_SHADER_OP

#define SM_SHADER_CMP(sym)                                                              \
    template <class Lg>                                                                 \
    constexpr bool operator sym(const shader_float<Lg>& a, const shader_float<Lg>& b) { \
        return a.value_ sym b.value_;                                                   \
    }                                                                                   \
    template <class Lg, ShaderOperand<Lg> S>                                            \
    constexpr bool operator sym(const shader_float<Lg>& a, const S& b) {                \
        return a.value_ sym static_cast<shader_operand_t<S>>(b);                        \
    }                                                                                   \
    template <class Lg, ShaderOperand<Lg> S>                                            \
    constexpr bool operator sym(const S& a, const shader_float<Lg>& b) {                \
        return static_cast<shader_operand_t<S>>(a) sym b.value_;                        \
    }
SM_SHADER_CMP(==)
SM_SHADER_CMP(!=)
SM_SHADER_CMP(<)
SM_SHADER_CMP(<=)
SM_SHADER_CMP(>)
SM_SHADER_CMP(>=)
#undef SM_SHADER_CMP

// HLSL s % t: fmod. A template, so that nothing converts to a shader_float for it.
template <std::same_as<hlsl::lang_tag> Lg>
SHADER_MATH_INLINE shader_float<Lg> operator%(const shader_float<Lg>& a, const shader_float<Lg>& b) {
    return ::shader_math::hlsl::fmod(a.value_, b.value_);
}
template <std::same_as<hlsl::lang_tag> Lg, ShaderOperand<Lg> S>
SHADER_MATH_INLINE shader_float<Lg> operator%(const shader_float<Lg>& a, const S& b) {
    return ::shader_math::hlsl::fmod(a.value_, static_cast<float>(b));
}
template <std::same_as<hlsl::lang_tag> Lg, ShaderOperand<Lg> S>
SHADER_MATH_INLINE shader_float<Lg> operator%(const S& a, const shader_float<Lg>& b) {
    return ::shader_math::hlsl::fmod(static_cast<float>(a), b.value_);
}

// v.x binds to a shader_float& (inout float s)
static_assert(sizeof(shader_float<hlsl::lang_tag>) == sizeof(float) &&
              alignof(shader_float<hlsl::lang_tag>) == alignof(float));

// What a function gives for a shader_float is one as well, so that
// saturate(s).xxx, max(s, t) % 1.0 and c ? s : max(s, t) work
template <class Lg, class R>
constexpr auto shader_result(const R& r) {
    if constexpr (std::is_same_v<R, float>)
        return shader_float<Lg>(r);
    else
        return r;
}
// The library's own functions get it as a component, the way v.x arrives
template <class S>
    requires(!is_shader_float_v<S>)
SHADER_MATH_INLINE const S& shader_arg(const S& s) {
    return s;
}
template <class Lg>
SHADER_MATH_INLINE const swz<float, 1, Lg, 0>& shader_arg(const shader_float<Lg>& s) {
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
#define SM_MEMBERS(N, ...)            \
    if constexpr (n == N) {           \
        const auto& [__VA_ARGS__] = v; \
        return std::tie(__VA_ARGS__); \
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

// The scalar functions with a shader_float in at least one place. HLSL's floor,
// ceil, round and trunc still give a float: int i = floor(s) is common, and a
// shader_float needs int(s).
#define SM_SYNTAX_BODY1(name)                                                 \
    {                                                                         \
        return detail::shader_result<Lg>(SM_NS::name(detail::shader_arg(a))); \
    }
#define SM_SYNTAX_FN1(name)              \
    template <std::same_as<lang_tag> Lg> \
    SHADER_MATH_INLINE auto name(const detail::shader_float<Lg>& a) SM_SYNTAX_BODY1(name)
#define SM_SYNTAX_BODY2(name)                                                                        \
    {                                                                                                \
        return detail::shader_result<Lg>(SM_NS::name(detail::shader_arg(a), detail::shader_arg(b))); \
    }
#define SM_SYNTAX_FN2(name)                                                                                                  \
    template <std::same_as<lang_tag> Lg>                                                                                     \
    SHADER_MATH_INLINE auto name(const detail::shader_float<Lg>& a, const detail::shader_float<Lg>& b) SM_SYNTAX_BODY2(name) \
    template <std::same_as<lang_tag> Lg, detail::ShaderOperand<Lg> A>                                                        \
    SHADER_MATH_INLINE auto name(const A& a, const detail::shader_float<Lg>& b) SM_SYNTAX_BODY2(name)                        \
    template <std::same_as<lang_tag> Lg, detail::ShaderOperand<Lg> B>                                                        \
    SHADER_MATH_INLINE auto name(const detail::shader_float<Lg>& a, const B& b) SM_SYNTAX_BODY2(name)
#define SM_SYNTAX_BODY3(name)                                                                                               \
    {                                                                                                                       \
        return detail::shader_result<Lg>(SM_NS::name(detail::shader_arg(a), detail::shader_arg(b), detail::shader_arg(c))); \
    }
#define SM_SYNTAX_FN3(name)                                                                                                                                     \
    template <std::same_as<lang_tag> Lg>                                                                                                                        \
    SHADER_MATH_INLINE auto name(const detail::shader_float<Lg>& a, const detail::shader_float<Lg>& b, const detail::shader_float<Lg>& c) SM_SYNTAX_BODY3(name) \
    template <std::same_as<lang_tag> Lg, detail::ShaderOperand<Lg> A>                                                                                           \
    SHADER_MATH_INLINE auto name(const A& a, const detail::shader_float<Lg>& b, const detail::shader_float<Lg>& c) SM_SYNTAX_BODY3(name)                        \
    template <std::same_as<lang_tag> Lg, detail::ShaderOperand<Lg> B>                                                                                           \
    SHADER_MATH_INLINE auto name(const detail::shader_float<Lg>& a, const B& b, const detail::shader_float<Lg>& c) SM_SYNTAX_BODY3(name)                        \
    template <std::same_as<lang_tag> Lg, detail::ShaderOperand<Lg> A, detail::ShaderOperand<Lg> B>                                                              \
    SHADER_MATH_INLINE auto name(const A& a, const B& b, const detail::shader_float<Lg>& c) SM_SYNTAX_BODY3(name)                                               \
    template <std::same_as<lang_tag> Lg, detail::ShaderOperand<Lg> C>                                                                                           \
    SHADER_MATH_INLINE auto name(const detail::shader_float<Lg>& a, const detail::shader_float<Lg>& b, const C& c) SM_SYNTAX_BODY3(name)                        \
    template <std::same_as<lang_tag> Lg, detail::ShaderOperand<Lg> A, detail::ShaderOperand<Lg> C>                                                              \
    SHADER_MATH_INLINE auto name(const A& a, const detail::shader_float<Lg>& b, const C& c) SM_SYNTAX_BODY3(name)                                               \
    template <std::same_as<lang_tag> Lg, detail::ShaderOperand<Lg> B, detail::ShaderOperand<Lg> C>                                                              \
    SHADER_MATH_INLINE auto name(const detail::shader_float<Lg>& a, const B& b, const C& c) SM_SYNTAX_BODY3(name)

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

// <arm_neon.h> has a global float16_t as well, so between the headers the name
// is a macro for one of these. They are members of hlsl and glsl for the
// qualified hlsl::float16_t.
#if defined(SHADER_MATH_HAS_HALF)
namespace hlsl {
using sm_hlsl_float16 = float16_t;
}
namespace glsl {
using sm_glsl_float16 = float16_t;
}
#endif

// What the begin headers put behind `inout float3 p` and `out float s`: a name
// of these namespaces, sm_hlsl_inout::float3, which is the reference float3&.
// A keyword cannot be qualified, so float, int, bool and double become the
// names of syntax_names first.
namespace detail::syntax_names {
using sm_hlsl_float = shader_float<hlsl::lang_tag>;
using sm_glsl_float = shader_float<glsl::lang_tag>;
using sm_plain_float = float;
#if defined(SHADER_MATH_HAS_HALF)
using hlsl::sm_hlsl_float16;
using glsl::sm_glsl_float16;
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
template <class T>
using sm_elem = std::conditional_t<is_shader_float_v<T>, float, T>;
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

#define SM_IO(T) using T = SM_NS::T&;
#define SM_IO_VEC(T) SM_IO(T##1) SM_IO(T##2) SM_IO(T##3) SM_IO(T##4)
#define SM_IO_ROW(T) SM_IO(T##x1) SM_IO(T##x2) SM_IO(T##x3) SM_IO(T##x4)
#define SM_IO_MAT(T) SM_IO_ROW(T##1) SM_IO_ROW(T##2) SM_IO_ROW(T##3) SM_IO_ROW(T##4)
namespace detail::hlsl_inout {
#define SM_NS ::shader_math::hlsl
using sm_hlsl_float = syntax_names::sm_hlsl_float&;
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
using sm_hlsl_float16 = SM_NS::float16_t&;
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
using sm_glsl_float16 = SM_NS::float16_t&;
#endif
#undef SM_NS
}  // namespace detail::glsl_inout
#undef SM_IO
#undef SM_IO_VEC
#undef SM_IO_ROW
#undef SM_IO_COL
#undef SM_IO_MAT

}  // namespace shader_math
