// GLSL language surface.
//   operator* is the linear algebra product (matrix*matrix, matrix*vector,
//   vector*matrix, scalar scaling). Component-wise multiply of matrices is
//   matrixCompMult(). == / != return a single bool; per-component comparisons
//   are equal()/lessThan()/... returning bvec. Relational operators (<, > ...)
//   are NOT defined for vectors, exactly like GLSL.
//   not(b) works through operator! (`not` is a C++ alternative token).
#pragma once

#include "detail/literals.hpp"
#include "matrix.hpp"

#define SM_STORE_LANG glsl::lang_tag
#define SM_STORE_SETS2 SM_SGEN2(x, y) SM_SGEN2(r, g) SM_SGEN2(s, t)
#define SM_STORE_SETS3 SM_SGEN3(x, y, z) SM_SGEN3(r, g, b) SM_SGEN3(s, t, p)
#define SM_STORE_SETS4 SM_SGEN4(x, y, z, w) SM_SGEN4(r, g, b, a) SM_SGEN4(s, t, p, q)
#include "detail/vec_store.hpp"

namespace shader_math {
namespace glsl {

// ---- type aliases -----------------------------------------------------------
using vec2 = detail::gvec<2>;
using vec3 = detail::gvec<3>;
using vec4 = detail::gvec<4>;
using f32vec2 = vec2;
using f32vec3 = vec3;
using f32vec4 = vec4;
using float32_t = float;
using float64_t = double;
using dvec2 = detail::gvec<2, double>;
using dvec3 = detail::gvec<3, double>;
using dvec4 = detail::gvec<4, double>;
using f64vec2 = dvec2;
using f64vec3 = dvec3;
using f64vec4 = dvec4;
using bvec2 = detail::bvec<2, lang_tag>;
using bvec3 = detail::bvec<3, lang_tag>;
using bvec4 = detail::bvec<4, lang_tag>;

// 32-bit integer vectors: arithmetic wraps; x / 0, shifts by 32 or more and
// out-of-range float -> int conversions have defined results
// (docs/design/int_vectors.md)
static_assert(sizeof(int) == 4, "shader-math: int must be 32 bits");
using uint = unsigned int;
using ivec2 = detail::gvec<2, int>;
using ivec3 = detail::gvec<3, int>;
using ivec4 = detail::gvec<4, int>;
using uvec2 = detail::gvec<2, uint>;
using uvec3 = detail::gvec<3, uint>;
using uvec4 = detail::gvec<4, uint>;
using int32_t = int;
using uint32_t = uint;
using i32vec2 = ivec2;
using i32vec3 = ivec3;
using i32vec4 = ivec4;
using u32vec2 = uvec2;
using u32vec3 = uvec3;
using u32vec4 = uvec4;
// 16- and 64-bit integers (GL_EXT_shader_explicit_arithmetic_types); 16-bit
// lanes compute in 32 bits and wrap, 64-bit lanes one at a time
using int16_t = std::int16_t;
using uint16_t = std::uint16_t;
using int64_t = std::int64_t;
using uint64_t = std::uint64_t;
using i16vec2 = detail::gvec<2, int16_t>;
using i16vec3 = detail::gvec<3, int16_t>;
using i16vec4 = detail::gvec<4, int16_t>;
using u16vec2 = detail::gvec<2, uint16_t>;
using u16vec3 = detail::gvec<3, uint16_t>;
using u16vec4 = detail::gvec<4, uint16_t>;
using i64vec2 = detail::gvec<2, int64_t>;
using i64vec3 = detail::gvec<3, int64_t>;
using i64vec4 = detail::gvec<4, int64_t>;
using u64vec2 = detail::gvec<2, uint64_t>;
using u64vec3 = detail::gvec<3, uint64_t>;
using u64vec4 = detail::gvec<4, uint64_t>;

// Half vectors (GLSL GL_EXT_shader_explicit_arithmetic_types float16_t /
// f16vecN). Language-level packing: sizeof(f16vec3) == 8 (4 x binary16),
// language compatibility, not a GPU ABI. Absent entirely on compilers
// without a half scalar type.
#if defined(SHADER_MATH_HAS_HALF)
using float16_t = detail::half_t;
using f16vec2 = detail::gvec<2, detail::half_t>;
using f16vec3 = detail::gvec<3, detail::half_t>;
using f16vec4 = detail::gvec<4, detail::half_t>;
#endif

using mat2 = matrix<2, 2>;
using mat3 = matrix<3, 3>;
using mat4 = matrix<4, 4>;
using mat2x2 = matrix<2, 2>;
using mat2x3 = matrix<2, 3>;
using mat2x4 = matrix<2, 4>;
using mat3x2 = matrix<3, 2>;
using mat3x3 = matrix<3, 3>;
using mat3x4 = matrix<3, 4>;
using mat4x2 = matrix<4, 2>;
using mat4x3 = matrix<4, 3>;
using mat4x4 = matrix<4, 4>;
using f32mat2 = mat2;
using f32mat3 = mat3;
using f32mat4 = mat4;
using f32mat2x2 = mat2x2;
using f32mat2x3 = mat2x3;
using f32mat2x4 = mat2x4;
using f32mat3x2 = mat3x2;
using f32mat3x3 = mat3x3;
using f32mat3x4 = mat3x4;
using f32mat4x2 = mat4x2;
using f32mat4x3 = mat4x3;
using f32mat4x4 = mat4x4;

using dmat2 = matrix<2, 2, double>;
using dmat3 = matrix<3, 3, double>;
using dmat4 = matrix<4, 4, double>;
using dmat2x2 = matrix<2, 2, double>;
using dmat2x3 = matrix<2, 3, double>;
using dmat2x4 = matrix<2, 4, double>;
using dmat3x2 = matrix<3, 2, double>;
using dmat3x3 = matrix<3, 3, double>;
using dmat3x4 = matrix<3, 4, double>;
using dmat4x2 = matrix<4, 2, double>;
using dmat4x3 = matrix<4, 3, double>;
using dmat4x4 = matrix<4, 4, double>;
using f64mat2 = dmat2;
using f64mat3 = dmat3;
using f64mat4 = dmat4;
using f64mat2x2 = dmat2x2;
using f64mat2x3 = dmat2x3;
using f64mat2x4 = dmat2x4;
using f64mat3x2 = dmat3x2;
using f64mat3x3 = dmat3x3;
using f64mat3x4 = dmat3x4;
using f64mat4x2 = dmat4x2;
using f64mat4x3 = dmat4x3;
using f64mat4x4 = dmat4x4;

// 1s and 2us (GL_EXT_shader_explicit_arithmetic_types), only after
// `using namespace shader_math::glsl::int16_literals;`: next to <chrono> 1s would
// be ambiguous or become an int16_t
namespace int16_literals {
SHADER_MATH_LITERALS_BEGIN
template <char... Cs>
    requires(detail::literal<Cs...>::is_uint16)
constexpr int16_t operator""s() {
    return static_cast<int16_t>(detail::literal<Cs...>::read_int());
}
template <char... Cs>
    requires(detail::literal<Cs...>::is_uint16)
constexpr uint16_t operator""us() {
    return static_cast<uint16_t>(detail::literal<Cs...>::read_int());
}
SHADER_MATH_LITERALS_END
}  // namespace int16_literals

// clang only accepts the suffixes of the standard library, so these work with
// gcc and MSVC alone: 1S, 2US, 1.5hf, and 1.5lf for a double
#if !defined(__clang__)
inline namespace literals {
SHADER_MATH_LITERALS_BEGIN
template <char... Cs>
    requires(detail::literal<Cs...>::is_uint16)
constexpr int16_t operator""S() {
    return static_cast<int16_t>(detail::literal<Cs...>::read_int());
}
template <char... Cs>
    requires(detail::literal<Cs...>::is_uint16)
constexpr uint16_t operator""uS() {
    return static_cast<uint16_t>(detail::literal<Cs...>::read_int());
}
template <char... Cs>
    requires(detail::literal<Cs...>::is_uint16)
constexpr uint16_t operator""Us() {
    return static_cast<uint16_t>(detail::literal<Cs...>::read_int());
}
template <char... Cs>
    requires(detail::literal<Cs...>::is_uint16)
constexpr uint16_t operator""US() {
    return static_cast<uint16_t>(detail::literal<Cs...>::read_int());
}
constexpr double operator""lf(long double v) { return static_cast<double>(v); }
constexpr double operator""LF(long double v) { return static_cast<double>(v); }
#if defined(SHADER_MATH_HAS_HALF)
template <char... Cs>
    requires detail::FloatLiteral<Cs...>
SHADER_MATH_INLINE detail::half_t operator""hf() {
    constexpr double v = detail::literal<Cs...>::read_float();
    return static_cast<detail::half_t>(v);
}
template <char... Cs>
    requires detail::FloatLiteral<Cs...>
SHADER_MATH_INLINE detail::half_t operator""HF() {
    constexpr double v = detail::literal<Cs...>::read_float();
    return static_cast<detail::half_t>(v);
}
#endif
SHADER_MATH_LITERALS_END
}  // namespace literals
#endif

// Half matrices (GLSL f16matCxR); non-square shape correspondence with the
// HLSL halfRxC aliases is the same as for float (f16mat4x3 == half3x4 math).
#if defined(SHADER_MATH_HAS_HALF)
using f16mat2 = matrix<2, 2, detail::half_t>;
using f16mat3 = matrix<3, 3, detail::half_t>;
using f16mat4 = matrix<4, 4, detail::half_t>;
using f16mat2x2 = matrix<2, 2, detail::half_t>;
using f16mat2x3 = matrix<2, 3, detail::half_t>;
using f16mat2x4 = matrix<2, 4, detail::half_t>;
using f16mat3x2 = matrix<3, 2, detail::half_t>;
using f16mat3x3 = matrix<3, 3, detail::half_t>;
using f16mat3x4 = matrix<3, 4, detail::half_t>;
using f16mat4x2 = matrix<4, 2, detail::half_t>;
using f16mat4x3 = matrix<4, 3, detail::half_t>;
using f16mat4x4 = matrix<4, 4, detail::half_t>;
#endif

// shared functions under glsl:: names, for glsl arguments only
SHADER_MATH_LANG_FORWARD(cross)
SHADER_MATH_LANG_FORWARD(dot)
SHADER_MATH_LANG_FORWARD(length)
SHADER_MATH_LANG_FORWARD_CALL(normalize)
SHADER_MATH_LANG_FORWARD(distance)
SHADER_MATH_LANG_FORWARD_CALL(reflect)
SHADER_MATH_LANG_FORWARD_CALL(refract)
SHADER_MATH_LANG_FORWARD_CALL(faceforward)
SHADER_MATH_LANG_FORWARD_FN_IF(abs, (!(std::is_unsigned_v<detail::num_elem_t<As>> || ...)))
SHADER_MATH_LANG_FORWARD_FN(acos)
SHADER_MATH_LANG_FORWARD_FN(asin)
SHADER_MATH_LANG_FORWARD_FN(atan)
SHADER_MATH_LANG_FORWARD_FN(cosh)
SHADER_MATH_LANG_FORWARD_FN(degrees)
SHADER_MATH_LANG_FORWARD(modf)
// an int / uint first argument converts to the type of the second
template <class A, int N, class T>
    requires(detail::VecOf<A, lang_tag> && detail::IntVec<A> && detail::vec_size_v<A> == N &&
             !detail::is_int_elem_v<T> &&
             detail::implicit_elem_v<detail::vec_elem_t<A>, T, lang_tag>)
SHADER_MATH_INLINE auto modf(const A& a, detail::gvec<N, T>& ip) {
    return detail::core::modf(detail::gvec<N, T>(detail::to_vec(a)), ip);
}
SHADER_MATH_LANG_FORWARD_FN(radians)
SHADER_MATH_LANG_FORWARD_FN(sinh)
SHADER_MATH_LANG_FORWARD_FN(tanh)
SHADER_MATH_LANG_FORWARD_FN(ceil)
SHADER_MATH_LANG_FORWARD_FN_IF(clamp, (detail::FnArgs<lang_tag, As...> && !detail::int16_ambiguous_v<As...>))
SHADER_MATH_LANG_FORWARD_FN(cos)
SHADER_MATH_LANG_FORWARD_FN(exp)
SHADER_MATH_LANG_FORWARD_FN(exp2)
SHADER_MATH_LANG_FORWARD_FN(floor)
SHADER_MATH_LANG_FORWARD_FN(log)
SHADER_MATH_LANG_FORWARD_FN(log2)
SHADER_MATH_LANG_FORWARD_FN_IF(max, (detail::FnArgs<lang_tag, As...> && !detail::int16_ambiguous_v<As...>))
SHADER_MATH_LANG_FORWARD_FN_IF(min, (detail::FnArgs<lang_tag, As...> && !detail::int16_ambiguous_v<As...>))
SHADER_MATH_LANG_FORWARD_FN_IF(pow, (!detail::HalfWithLiteral<std::remove_cvref_t<As>...>))
SHADER_MATH_LANG_FORWARD_FN_IF(sign, (!(std::is_unsigned_v<detail::num_elem_t<As>> || ...)))
SHADER_MATH_LANG_FORWARD_FN(sin)
SHADER_MATH_LANG_FORWARD_FN(smoothstep)
SHADER_MATH_LANG_FORWARD_FN(sqrt)
SHADER_MATH_LANG_FORWARD_FN(step)
SHADER_MATH_LANG_FORWARD_FN(tan)
SHADER_MATH_LANG_FORWARD_FN(trunc)

// 32-bit integer vectors convert to float in the functions that have no double
// overload (sin(ivec3)); in the others the call is ambiguous (sqrt(ivec3))
#define SM_GLSL_FLOAT_PROMOTE(name, impl)                                        \
    template <class A>                                                           \
        requires(detail::VecOf<A, lang_tag> && detail::is_int32_elem_v<detail::vec_elem_t<A>>) \
    SHADER_MATH_INLINE auto name(const A& a) {                                   \
        return ::shader_math::detail::core::impl(::shader_math::detail::float_arg(a)); \
    }
SM_GLSL_FLOAT_PROMOTE(radians, radians)
SM_GLSL_FLOAT_PROMOTE(degrees, degrees)
// (lazy_t: with a plain float the compiler would instantiate radians(float), and
// a vec2 with it, while it reads this file)
template <class A>
    requires(std::is_integral_v<A> && detail::is_int32_elem_v<A>)
SHADER_MATH_INLINE float radians(const A& a) {
    return ::shader_math::glsl::radians(static_cast<detail::lazy_t<float, A>>(a));
}
template <class A>
    requires(std::is_integral_v<A> && detail::is_int32_elem_v<A>)
SHADER_MATH_INLINE float degrees(const A& a) {
    return ::shader_math::glsl::degrees(static_cast<detail::lazy_t<float, A>>(a));
}
SM_GLSL_FLOAT_PROMOTE(sin, sin)
SM_GLSL_FLOAT_PROMOTE(cos, cos)
SM_GLSL_FLOAT_PROMOTE(tan, tan)
SM_GLSL_FLOAT_PROMOTE(asin, asin)
SM_GLSL_FLOAT_PROMOTE(acos, acos)
SM_GLSL_FLOAT_PROMOTE(atan, atan)
SM_GLSL_FLOAT_PROMOTE(sinh, sinh)
SM_GLSL_FLOAT_PROMOTE(cosh, cosh)
SM_GLSL_FLOAT_PROMOTE(tanh, tanh)
SM_GLSL_FLOAT_PROMOTE(asinh, asinh_impl)
SM_GLSL_FLOAT_PROMOTE(acosh, acosh_impl)
SM_GLSL_FLOAT_PROMOTE(atanh, atanh_impl)
SM_GLSL_FLOAT_PROMOTE(exp, exp)
SM_GLSL_FLOAT_PROMOTE(exp2, exp2)
SM_GLSL_FLOAT_PROMOTE(log, log)
SM_GLSL_FLOAT_PROMOTE(log2, log2)
#undef SM_GLSL_FLOAT_PROMOTE

// isnan / isinf / round / all / any have explicit signatures. The vector
// forms name the vector type because the MSVC UCRT declares unconstrained
// isnan(_Ty) / isinf(_Ty) templates that only a more specialized parameter
// beats (see detail::isnan). The scalar isnan / isinf take their argument by
// value so that against those templates the constraint decides; where the C
// library has a plain isnan(float) it wins, with the same result. Scalar
// round is a plain function: libc++ and MSVC declare ::round(float) (halves
// away from zero), which a template would quietly lose to; this way an
// unqualified round(x) is ambiguous there and qualified calls always resolve.
template <int N, class T>
    requires(!detail::is_int_elem_v<T>)
SHADER_MATH_INLINE detail::bvec<N, lang_tag> isnan(const detail::gvec<N, T>& v) {
    return detail::core::isnan(v);
}
template <class T, int N, int... Is>
    requires(sizeof...(Is) >= 2 && !detail::is_int_elem_v<T>)
SHADER_MATH_INLINE auto isnan(const detail::swz<T, N, lang_tag, Is...>& s) {
    return detail::core::isnan(s);
}
// 64-bit integers convert to double; named for the same templates
template <int N, class T>
    requires(detail::is_int_elem_v<T> && sizeof(T) == 8)
SHADER_MATH_INLINE detail::bvec<N, lang_tag> isnan(const detail::gvec<N, T>&) {
    return detail::bvec<N, lang_tag>(false);
}
template <class T, int N, int... Is>
    requires(sizeof...(Is) >= 2 && detail::is_int_elem_v<T> && sizeof(T) == 8)
SHADER_MATH_INLINE detail::bvec<sizeof...(Is), lang_tag> isnan(const detail::swz<T, N, lang_tag, Is...>&) {
    return detail::bvec<sizeof...(Is), lang_tag>(false);
}
template <class A>
    requires detail::FloatScalarCall<A>
SHADER_MATH_INLINE bool isnan(A a) {
    return detail::core::isnan(detail::lane1<detail::scalar_call_t<A>, lang_tag>(a))[0];
}
template <int N, class T>
    requires(!detail::is_int_elem_v<T>)
SHADER_MATH_INLINE detail::bvec<N, lang_tag> isinf(const detail::gvec<N, T>& v) {
    return detail::core::isinf(v);
}
template <class T, int N, int... Is>
    requires(sizeof...(Is) >= 2 && !detail::is_int_elem_v<T>)
SHADER_MATH_INLINE auto isinf(const detail::swz<T, N, lang_tag, Is...>& s) {
    return detail::core::isinf(s);
}
template <int N, class T>
    requires(detail::is_int_elem_v<T> && sizeof(T) == 8)
SHADER_MATH_INLINE detail::bvec<N, lang_tag> isinf(const detail::gvec<N, T>&) {
    return detail::bvec<N, lang_tag>(false);
}
template <class T, int N, int... Is>
    requires(sizeof...(Is) >= 2 && detail::is_int_elem_v<T> && sizeof(T) == 8)
SHADER_MATH_INLINE detail::bvec<sizeof...(Is), lang_tag> isinf(const detail::swz<T, N, lang_tag, Is...>&) {
    return detail::bvec<sizeof...(Is), lang_tag>(false);
}
template <class A>
    requires detail::FloatScalarCall<A>
SHADER_MATH_INLINE bool isinf(A a) {
    return detail::core::isinf(detail::lane1<detail::scalar_call_t<A>, lang_tag>(a))[0];
}
SHADER_MATH_INLINE float round(float a) {
    return detail::core::round_lane(a);
}
SHADER_MATH_INLINE double round(double a) {
    return detail::core::round_lane(a);
}
#if defined(SHADER_MATH_HAS_HALF)
SHADER_MATH_INLINE detail::half_t round(detail::half_t a) {
    return detail::core::round_lane(a);
}
#endif
template <class A>
    requires(detail::VecOf<A, lang_tag> && detail::GlslDoubleOrFloatVec<A>)
SHADER_MATH_INLINE auto round(const A& a) {
    return detail::core::round(a);
}
template <int N>
SHADER_MATH_INLINE bool all(const detail::bvec<N, lang_tag>& b) {
    return detail::core::all(b);
}
template <int N>
SHADER_MATH_INLINE bool any(const detail::bvec<N, lang_tag>& b) {
    return detail::core::any(b);
}
// swizzles of bool vectors (all(b.xy))
template <int M, int... Is>
SHADER_MATH_INLINE bool all(const detail::bswzn<M, lang_tag, Is...>& b) {
    return detail::core::all(detail::to_bvec(b));
}
template <int M, int... Is>
SHADER_MATH_INLINE bool any(const detail::bswzn<M, lang_tag, Is...>& b) {
    return detail::core::any(detail::to_bvec(b));
}

// GLSL-only spellings (defined here, not in detail, so they never leak into
// hlsl; the language tag makes ADL find them on glsl vectors)
template <class... As>
    requires(detail::ArgsOf<lang_tag, As...> &&
             requires(const As&... as) { detail::core::mix_impl(as...); })
SHADER_MATH_INLINE auto mix(const As&... as) {
    return detail::core::mix_impl(as...);
}
template <class A>
    requires(detail::VecOf<A, lang_tag> && detail::FloatVec<A>)
SHADER_MATH_INLINE auto fract(const A& a) {
    return detail::core::fract_impl(a);
}
template <class A>
    requires(detail::VecOf<A, lang_tag> && detail::FloatVec<A>)
SHADER_MATH_INLINE auto inversesqrt(const A& a) {
    return detail::core::rsqrt_impl(a);
}
template <class A>
    requires(detail::VecOf<A, lang_tag> && detail::FloatVec<A>)
SHADER_MATH_INLINE auto roundEven(const A& a) {
    return detail::core::round_even_impl(a);
}
template <class A>
    requires(detail::VecOf<A, lang_tag> && detail::NonDoubleFloatVec<A>)
SHADER_MATH_INLINE auto asinh(const A& a) {
    return detail::core::asinh_impl(a);
}
template <class A>
    requires(detail::VecOf<A, lang_tag> && detail::NonDoubleFloatVec<A>)
SHADER_MATH_INLINE auto acosh(const A& a) {
    return detail::core::acosh_impl(a);
}
template <class A>
    requires(detail::VecOf<A, lang_tag> && detail::NonDoubleFloatVec<A>)
SHADER_MATH_INLINE auto atanh(const A& a) {
    return detail::core::atanh_impl(a);
}
// mix(x, y, bvec): y where the selector is true, else x (no blending)
template <class A, class B, int N>
    requires(detail::VecLike<A> && detail::VecLike<B> && !detail::int16_ambiguous_v<A, B>) &&
            requires(const A& x, const B& y, const detail::bvec<N, lang_tag>& c) {
        detail::core::select_impl(c, y, x);
    }
SHADER_MATH_INLINE auto mix(const A& x, const B& y, const detail::bvec<N, lang_tag>& c) {
    return detail::core::select_impl(c, y, x);
}
template <class A, class B, int M, int... Is>
    requires(detail::VecLike<A> && detail::VecLike<B> && !detail::int16_ambiguous_v<A, B>) && requires(const A& x, const B& y,
                      const detail::bvec<static_cast<int>(sizeof...(Is)), lang_tag>& c) {
        detail::core::select_impl(c, y, x);
    }
SHADER_MATH_INLINE auto mix(const A& x, const B& y, const detail::bswzn<M, lang_tag, Is...>& c) {
    return detail::core::select_impl(detail::to_bvec(c), y, x);
}
// ... of bools
template <class A, class B, class C>
    requires(detail::BoolVecOf<A, lang_tag> && detail::BoolVecOf<B, lang_tag> && detail::BoolVecOf<C, lang_tag> &&
             detail::bvec_size_v<A> == detail::bvec_size_v<C> && detail::bvec_size_v<B> == detail::bvec_size_v<C>)
SHADER_MATH_INLINE auto mix(const A& x, const B& y, const C& c) {
    constexpr int n = detail::bvec_size_v<C>;
    using V = detail::gvec<n, int>;
    return detail::bvec<n, lang_tag>(detail::core::select_impl(
        detail::to_bvec(c), V(detail::to_bvec(y)), V(detail::to_bvec(x))));
}
// atan(y, x): GLSL spells the two-argument arctangent as an atan overload
template <class A, class B>
    requires(detail::ArgsOf<lang_tag, A, B> &&
             requires(const A& y, const B& x) { detail::core::atan2_impl(y, x); })
SHADER_MATH_INLINE auto atan(const A& y, const B& x) {
    return detail::core::atan2_impl(y, x);
}
template <class A, class B>
    requires(detail::ArgsOf<lang_tag, A, B> &&
             requires(const A& a, const B& b) { detail::core::mod_impl(a, b); })
SHADER_MATH_INLINE auto mod(const A& a, const B& b) {
    return detail::core::mod_impl(a, b);
}
template <class A, class B, class C>
    requires(detail::ArgsOf<lang_tag, A, B, C> &&
             requires(const A& a, const B& b, const C& c) { detail::core::mad_impl(a, b, c); })
SHADER_MATH_INLINE auto fma(const A& a, const B& b, const C& c) {
    return detail::core::mad_impl(a, b, c);
}

// frexp(x, out e): mantissa in [0.5, 1) with the sign of x, e as int (GLSL's
// int exponent; HLSL's frexp returns it as float)
template <class A, int N>
    requires(detail::VecOf<A, lang_tag> && detail::FloatVec<A> && detail::vec_size_v<A> == N)
SHADER_MATH_INLINE auto frexp(const A& a, detail::gvec<N, int>& e) {
    using T = detail::vec_elem_t<A>;
    const detail::vec_t<A> v = detail::to_vec(a);
    if constexpr (!std::is_same_v<T, double>) {
        detail::freg mr = detail::ops::zero();
        detail::ireg er = detail::iops::zero();
        if (detail::core::frexp_regs(detail::to_f32_regs<T>(v.q_), N, mr, er)) {
            e = detail::gvec<N, int>(er);
            return detail::vec_t<A>(detail::from_f32_regs<T>(mr));
        }
    }
    T m[4] = {T(0.0f), T(0.0f), T(0.0f), T(0.0f)};
    int ex[4] = {0, 0, 0, 0};
    for (int i = 0; i < N; ++i) {
        if constexpr (std::is_same_v<T, double>)
            m[i] = std::frexp(v[i], &ex[i]);
        else
            m[i] = static_cast<T>(std::frexp(static_cast<float>(v[i]), &ex[i]));
    }
    e = detail::gvec<N, int>(detail::vops<int>::load4(ex));
    return detail::vec_t<A>(detail::vops<T>::load4(m));
}
template <class A, class T = detail::scalar_call_t<A>>
    requires detail::FloatScalarCall<A>
SHADER_MATH_INLINE T frexp(const A& a, int& e) {
    if constexpr (std::is_same_v<T, double>)
        return std::frexp(static_cast<double>(a), &e);
    else
        return static_cast<T>(std::frexp(static_cast<float>(static_cast<T>(a)), &e));
}
// ldexp(x, e) = x * 2^e with an int exponent
template <class A, class B>
    requires(detail::VecOf<A, lang_tag> && detail::FloatVec<A> && detail::VecOf<B, lang_tag> &&
             detail::arg_elem_v<detail::vec_elem_t<B>, int, lang_tag> &&
             detail::vec_size_v<A> == detail::vec_size_v<B>)
SHADER_MATH_INLINE auto ldexp(const A& a, const B& b) {
    using T = detail::vec_elem_t<A>;
    const detail::vec_t<A> v = detail::to_vec(a);
    const detail::gvec<detail::vec_size_v<A>, int> e(detail::to_vec(b));
    const auto lanes = [&](auto f) {
        T r[4] = {T(0.0f), T(0.0f), T(0.0f), T(0.0f)};
        for (int i = 0; i < detail::vec_size_v<A>; ++i) r[i] = f(v[i], e[i]);
        return detail::vec_t<A>(detail::vops<T>::load4(r));
    };
    if constexpr (std::is_same_v<T, double>)
        return lanes([](double x, int k) { return std::ldexp(x, k); });
    else
#if defined(SHADER_MATH_ISA_SSE2) && !defined(__clang__)  // (which vectorizes the loop)
        return detail::vec_t<A>(detail::from_f32_regs<T>(detail::core::ldexp_regs(detail::to_f32_regs<T>(v.q_), e.q_)));
#else
        return lanes([](T x, int k) { return static_cast<T>(detail::core::ldexp_lane(static_cast<float>(x), k)); });
#endif
}
template <class A, class I, class T = detail::scalar_call_t<A>>
    requires(detail::FloatScalarCall<A> && detail::is_int_scalar_v<I>)
SHADER_MATH_INLINE T ldexp(const A& a, I e) {
    if constexpr (std::is_same_v<T, double>)
        return std::ldexp(static_cast<double>(a), static_cast<int>(e));
    else
        return static_cast<T>(detail::core::ldexp_lane(static_cast<float>(static_cast<T>(a)), static_cast<int>(e)));
}

// floatBitsToInt / floatBitsToUint / intBitsToFloat / uintBitsToFloat: the
// same bits as another 32-bit type; an argument converts to the type the
// function takes as GLSL converts implicitly (intBitsToFloat(i16vec3)); a plain
// double is a literal (floatBitsToInt(0.5))
#define SM_GLSL_BITCAST(name, From, U)                                                   \
    template <class A>                                                                   \
        requires(detail::VecOf<A, lang_tag> &&                                           \
                 detail::arg_elem_v<detail::vec_elem_t<A>, From, lang_tag>)               \
    SHADER_MATH_INLINE auto name(const A& a) {                                           \
        return detail::bitcast_vec<U>(detail::gvec<detail::vec_size_v<A>, From>(detail::to_vec(a))); \
    }                                                                                    \
    template <class S, class V = typename detail::scalar_value<std::remove_cvref_t<S>>::type> \
        requires(!detail::VecLike<S> && (detail::arg_elem_v<V, From, lang_tag> ||        \
                                         (std::is_same_v<V, double> && std::is_same_v<From, float>))) \
    SHADER_MATH_INLINE U name(const S& s) {                                              \
        return detail::bitcast_scalar<U>(static_cast<From>(static_cast<V>(s)));          \
    }
SM_GLSL_BITCAST(floatBitsToInt, float, int)
SM_GLSL_BITCAST(floatBitsToUint, float, uint)
SM_GLSL_BITCAST(intBitsToFloat, int, float)
SM_GLSL_BITCAST(uintBitsToFloat, uint, float)
#undef SM_GLSL_BITCAST

#if defined(SHADER_MATH_HAS_HALF)
// float16BitsToInt16 / float16BitsToUint16 / int16BitsToFloat16 /
// uint16BitsToFloat16 (GL_EXT_shader_explicit_arithmetic_types): the same
// bits as another 16-bit type. A plain int is taken for a 16-bit one, which C++
// promotes in every operation (int16BitsToFloat16(i >> 1))
#define SM_GLSL_BITCAST16(name, From, U)                                                 \
    template <class A>                                                                   \
        requires(detail::VecOf<A, lang_tag> &&                                           \
                 detail::arg_elem_v<detail::vec_elem_t<A>, From, lang_tag>)               \
    SHADER_MATH_INLINE auto name(const A& a) {                                           \
        return detail::map_int_lanes<U>(detail::gvec<detail::vec_size_v<A>, From>(detail::to_vec(a)), \
                                        [](From x) { return detail::bitcast_lane<U>(x); }); \
    }                                                                                    \
    template <class S, class V = typename detail::scalar_value<std::remove_cvref_t<S>>::type> \
        requires(!detail::VecLike<S> && (detail::arg_elem_v<V, From, lang_tag> ||        \
                                         (std::is_same_v<S, int> && detail::is_int_elem_v<From>))) \
    SHADER_MATH_INLINE U name(const S& s) {                                              \
        return detail::bitcast_lane<U>(static_cast<From>(static_cast<V>(s)));            \
    }
SM_GLSL_BITCAST16(float16BitsToInt16, float16_t, int16_t)
SM_GLSL_BITCAST16(float16BitsToUint16, float16_t, uint16_t)
SM_GLSL_BITCAST16(int16BitsToFloat16, int16_t, float16_t)
SM_GLSL_BITCAST16(uint16BitsToFloat16, uint16_t, float16_t)
// (glslang's other names for them)
SM_GLSL_BITCAST16(halfBitsToInt16, float16_t, int16_t)
SM_GLSL_BITCAST16(halfBitsToUint16, float16_t, uint16_t)
SM_GLSL_BITCAST16(int16BitsToHalf, int16_t, float16_t)
SM_GLSL_BITCAST16(uint16BitsToHalf, uint16_t, float16_t)
#undef SM_GLSL_BITCAST16
#endif

// doubleBitsToInt64 / doubleBitsToUint64 / int64BitsToDouble /
// uint64BitsToDouble (GL_EXT_shader_explicit_arithmetic_types): the same
// bits as another 64-bit type
#define SM_GLSL_BITCAST64(name, From, U)                                                       \
    template <class A>                                                                         \
        requires(detail::VecOf<A, lang_tag> &&                                                 \
                 detail::arg_elem_v<detail::vec_elem_t<A>, From, lang_tag>)                    \
    SHADER_MATH_INLINE auto name(const A& a) {                                                 \
        return detail::map_int_lanes<U>(                                                       \
            detail::gvec<detail::vec_size_v<A>, From>(detail::to_vec(a)),                      \
            [](From x) { return detail::bitcast_lane<U>(x); });                                \
    }                                                                                          \
    template <class S, class V = typename detail::scalar_value<std::remove_cvref_t<S>>::type>  \
        requires(!detail::VecLike<S> && detail::arg_elem_v<V, From, lang_tag>)                 \
    SHADER_MATH_INLINE U name(const S& s) {                                                    \
        return detail::bitcast_lane<U>(static_cast<From>(static_cast<V>(s)));                  \
    }
SM_GLSL_BITCAST64(doubleBitsToInt64, double, int64_t)
SM_GLSL_BITCAST64(doubleBitsToUint64, double, uint64_t)
SM_GLSL_BITCAST64(int64BitsToDouble, int64_t, double)
SM_GLSL_BITCAST64(uint64BitsToDouble, uint64_t, double)
#undef SM_GLSL_BITCAST64

// ---- integer functions (GLSL 8.8) -------------------------------------------
// bitCount / findMSB / findLSB take integers of 16, 32 and 64 bits and give a
// signed integer of the same width (findMSB on a signed integer: the highest
// bit that differs from the sign bit; -1 where there is no such bit).
// bitfieldReverse, bitfieldExtract and bitfieldInsert have int and uint
// overloads only: they keep a 32-bit type and take a 16-bit one as int, as
// GLSL converts it implicitly (offset and bits are int; a field outside the
// 32 bits, undefined in GLSL, is cut at bit 31 and negative values count as
// 0). uaddCarry / usubBorrow / umulExtended take uint, imulExtended int.
template <class A>
    requires(detail::VecOf<A, lang_tag> && detail::IntVec<A>)
SHADER_MATH_INLINE auto bitCount(const A& a) {
    using R = std::make_signed_t<detail::vec_elem_t<A>>;
    return detail::map_int_lanes<R>(a, detail::popcount_fn{});
}
template <class S, class V = typename detail::scalar_value<std::remove_cvref_t<S>>::type>
    requires detail::is_int_lane_scalar_v<S>
SHADER_MATH_INLINE auto bitCount(const S& s) {
    return static_cast<std::make_signed_t<V>>(detail::popcount_fn{}(static_cast<V>(s)));
}
template <class A>
    requires(detail::VecOf<A, lang_tag> && detail::IntVec<A>)
SHADER_MATH_INLINE auto findMSB(const A& a) {
    using R = std::make_signed_t<detail::vec_elem_t<A>>;
    return detail::map_int_lanes<R>(a, detail::high_fn{});
}
template <class S, class V = typename detail::scalar_value<std::remove_cvref_t<S>>::type>
    requires detail::is_int_lane_scalar_v<S>
SHADER_MATH_INLINE auto findMSB(const S& s) {
    return static_cast<std::make_signed_t<V>>(detail::high_fn{}(static_cast<V>(s)));
}
template <class A>
    requires(detail::VecOf<A, lang_tag> && detail::IntVec<A>)
SHADER_MATH_INLINE auto findLSB(const A& a) {
    using R = std::make_signed_t<detail::vec_elem_t<A>>;
    return detail::map_int_lanes<R>(a, detail::low_fn{});
}
template <class S, class V = typename detail::scalar_value<std::remove_cvref_t<S>>::type>
    requires detail::is_int_lane_scalar_v<S>
SHADER_MATH_INLINE auto findLSB(const S& s) {
    return static_cast<std::make_signed_t<V>>(detail::low_fn{}(static_cast<V>(s)));
}
template <class A, class T = detail::field_elem_t<lang_tag, detail::vec_elem_t<A>>>
    requires(detail::VecOf<A, lang_tag> && !std::is_void_v<T>)
SHADER_MATH_INLINE auto bitfieldReverse(const A& a) {
    return detail::map_int_lanes<T>(detail::gvec<detail::vec_size_v<A>, T>(detail::to_vec(a)),
                                    detail::reverse_fn{});
}
template <class S, class T = detail::field_elem_t<lang_tag, typename detail::scalar_value<std::remove_cvref_t<S>>::type>>
    requires(!detail::VecLike<S> && !std::is_void_v<T>)
SHADER_MATH_INLINE T bitfieldReverse(const S& s) {
    return detail::reverse_fn{}(static_cast<T>(s));
}
}  // namespace glsl
namespace detail {
// an argument GLSL converts to an int parameter: int or 16 bits
template <class A, class T = num_elem_t<A>>
concept GlslIntArg = !VecLike<A> && is_int_elem_v<T> && arg_elem_v<T, int, glsl::lang_tag>;
// The element types of a bitfield function on integers Es: the one it computes
// in (32 bits) and the one it returns. 16-bit integers have overloads of their
// own, taken when offset and bits are int16_t as well
template <class O, class B, class E, class... Es>
struct field_types {
    static constexpr bool narrow =
        sizeof(E) == 2 && (std::is_same_v<E, Es> && ...) && std::is_same_v<num_elem_t<O>, std::int16_t> &&
        std::is_same_v<num_elem_t<B>, std::int16_t>;
    using wide = field_elem_t<glsl::lang_tag, E, Es...>;
    using work = std::conditional_t<narrow && std::is_unsigned_v<E>, std::uint32_t, wide>;
    using result = std::conditional_t<narrow, E, wide>;
};
template <class O, class B, class... As>
concept GlslFieldArgs = GlslIntArg<O> && GlslIntArg<B> && ((is_num_v<num_elem_t<As>> && is_int_elem_v<num_elem_t<As>>) && ...) &&
                        !std::is_void_v<field_elem_t<glsl::lang_tag, num_elem_t<As>...>>;
}  // namespace detail
namespace glsl {
template <class A, class O, class B>
    requires(detail::VecOf<A, lang_tag> && detail::GlslFieldArgs<O, B, A>)
SHADER_MATH_INLINE auto bitfieldExtract(const A& a, const O& offset, const B& bits) {
    using F = detail::field_types<O, B, detail::vec_elem_t<A>>;
    using T = typename F::work;
    constexpr int n = detail::vec_size_v<A>;
    const int at = offset, count = bits;
    return detail::gvec<n, typename F::result>(detail::extract_vec(detail::gvec<n, T>(detail::to_vec(a)), at, count));
}
template <class S, class O, class B>
    requires(!detail::VecLike<S> && detail::GlslFieldArgs<O, B, S>)
SHADER_MATH_INLINE auto bitfieldExtract(const S& s, const O& offset, const B& bits) {
    using F = detail::field_types<O, B, detail::num_elem_t<S>>;
    return static_cast<typename F::result>(
        detail::extract_lane(static_cast<typename F::work>(s), static_cast<int>(offset), static_cast<int>(bits)));
}
template <class A, class I, class O, class B>
    requires(detail::VecOf<A, lang_tag> && detail::VecOf<I, lang_tag> &&
             detail::vec_size_v<A> == detail::vec_size_v<I> && detail::GlslFieldArgs<O, B, A, I>)
SHADER_MATH_INLINE auto bitfieldInsert(const A& base, const I& insert, const O& offset, const B& bits) {
    using F = detail::field_types<O, B, detail::vec_elem_t<A>, detail::vec_elem_t<I>>;
    using T = typename F::work;
    constexpr int n = detail::vec_size_v<A>;
    const detail::gvec<n, T> b(detail::to_vec(base));
    const detail::gvec<n, T> v(detail::to_vec(insert));
    const int at = offset, count = bits;
    return detail::gvec<n, typename F::result>(detail::insert_vec(b, v, at, count));
}
template <class S, class I, class O, class B>
    requires(!detail::VecLike<S> && !detail::VecLike<I> && detail::GlslFieldArgs<O, B, S, I>)
SHADER_MATH_INLINE auto bitfieldInsert(const S& base, const I& insert, const O& offset, const B& bits) {
    using F = detail::field_types<O, B, detail::num_elem_t<S>, detail::num_elem_t<I>>;
    using T = typename F::work;
    return static_cast<typename F::result>(detail::int_lane::insert(static_cast<T>(base), static_cast<T>(insert),
                                                                    static_cast<int>(offset), static_cast<int>(bits)));
}

// uaddCarry(x, y, out carry) = x + y modulo 2^32, carry 1 where it overflows;
// usubBorrow(x, y, out borrow) = x - y modulo 2^32, borrow 1 where x < y;
// umulExtended / imulExtended(x, y, out msb, out lsb): the 64-bit product
template <class A, class B>
    requires(detail::VecOf<A, lang_tag> && std::is_same_v<detail::vec_elem_t<A>, uint> && detail::SameVec<A, B>)
SHADER_MATH_INLINE auto uaddCarry(const A& x, const B& y, detail::vec_t<A>& carry) {
    const detail::vec_t<A> s = detail::to_vec(x) + detail::to_vec(y);
    carry = detail::vec_t<A>(lessThan(s, detail::to_vec(x)));
    return s;
}
template <class A, class B>
    requires(detail::VecOf<A, lang_tag> && std::is_same_v<detail::vec_elem_t<A>, uint> && detail::SameVec<A, B>)
SHADER_MATH_INLINE auto usubBorrow(const A& x, const B& y, detail::vec_t<A>& borrow) {
    // the difference first: borrow may be x or y
    const detail::vec_t<A> d = detail::to_vec(x) - detail::to_vec(y);
    borrow = detail::vec_t<A>(lessThan(x, y));
    return d;
}
template <class A, class B>
    requires(detail::VecOf<A, lang_tag> && std::is_same_v<detail::vec_elem_t<A>, uint> && detail::SameVec<A, B>)
SHADER_MATH_INLINE void umulExtended(const A& x, const B& y, detail::vec_t<A>& msb,
                                     detail::vec_t<A>& lsb) {
    detail::mul_extended(x, y, msb, lsb);
}
template <class A, class B>
    requires(detail::VecOf<A, lang_tag> && std::is_same_v<detail::vec_elem_t<A>, int> && detail::SameVec<A, B>)
SHADER_MATH_INLINE void imulExtended(const A& x, const B& y, detail::vec_t<A>& msb,
                                     detail::vec_t<A>& lsb) {
    detail::mul_extended(x, y, msb, lsb);
}
// scalar forms
template <class X, class Y>
    requires(detail::is_int32_scalar_v<X> && detail::is_int32_scalar_v<Y>)
SHADER_MATH_INLINE uint uaddCarry(const X& x0, const Y& y0, uint& carry) {
    const uint x = static_cast<uint>(x0);
    const uint y = static_cast<uint>(y0);
    const uint s = x + y;
    carry = s < x ? 1u : 0u;
    return s;
}
template <class X, class Y>
    requires(detail::is_int32_scalar_v<X> && detail::is_int32_scalar_v<Y>)
SHADER_MATH_INLINE uint usubBorrow(const X& x0, const Y& y0, uint& borrow) {
    const uint x = static_cast<uint>(x0);
    const uint y = static_cast<uint>(y0);
    borrow = x < y ? 1u : 0u;
    return x - y;
}
template <class X, class Y>
    requires(detail::is_int32_scalar_v<X> && detail::is_int32_scalar_v<Y>)
SHADER_MATH_INLINE void umulExtended(const X& x, const Y& y, uint& msb, uint& lsb) {
    const std::uint64_t p = static_cast<std::uint64_t>(static_cast<uint>(x)) * static_cast<uint>(y);
    msb = static_cast<uint>(p >> 32);
    lsb = static_cast<uint>(p);
}
template <class X, class Y>
    requires(std::is_same_v<typename detail::scalar_value<X>::type, int> &&
             std::is_same_v<typename detail::scalar_value<Y>::type, int>)
SHADER_MATH_INLINE void imulExtended(const X& x, const Y& y, int& msb, int& lsb) {
    const auto p = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<int>(x)) *
                                              static_cast<int>(y));
    msb = static_cast<int>(static_cast<uint>(p >> 32));
    lsb = static_cast<int>(static_cast<uint>(p));
}

}  // namespace glsl
namespace detail {
// round(clamp(v, 0, 1) * scale) and round(clamp(v, -1, 1) * scale), ties to
// even, 0 for NaN: int_lane::unorm / snorm on four lanes
SHADER_MATH_INLINE ireg quantize_unorm(freg v, float scale) {
    const freg one = ops::splat(1.0f);
    const freg c = ops::sel(ops::cmp_gt(v, ops::zero()), v, ops::zero());
    return iops::from_f32(ops::rnd_even(ops::mul(ops::sel(ops::cmp_gt(c, one), one, c), ops::splat(scale))));
}
SHADER_MATH_INLINE ireg quantize_snorm(freg v, float scale) {
    const freg one = ops::splat(1.0f);
    const freg low = ops::splat(-1.0f);
    const freg n = ops::sel(ops::cmp_eq(v, v), v, ops::zero());
    const freg c = ops::sel(ops::cmp_lt(n, low), low, ops::sel(ops::cmp_gt(n, one), one, n));
    return iops::from_f32(ops::rnd_even(ops::mul(c, ops::splat(scale))));
}
}  // namespace detail
namespace glsl {
// ---- packing (GLSL 8.4) ------------------------------------------------------
// packUnorm*: round(clamp(c, 0, 1) * (2^n - 1)); packSnorm*: round(clamp(c,
// -1, 1) * (2^(n-1) - 1)), ties to even; the first component in the low bits.
// unpack* divide back (Snorm clamped to -1). packHalf2x16 rounds to nearest
// even binary16.
template <class A>
    requires(detail::VecArg<A, float, 2, lang_tag>)
SHADER_MATH_INLINE uint packUnorm2x16(const A& a) {
    const detail::gvec<2, detail::lazy_t<float, A>> v = detail::to_vec(a);
    const auto q = detail::quantize_unorm(v.q_, 65535.0f);
    return detail::uops::template lane_c<0>(q) | (detail::uops::template lane_c<1>(q) << 16);
}
template <class A>
    requires(detail::VecArg<A, float, 2, lang_tag>)
SHADER_MATH_INLINE uint packSnorm2x16(const A& a) {
    const detail::gvec<2, detail::lazy_t<float, A>> v = detail::to_vec(a);
    const auto q = detail::quantize_snorm(v.q_, 32767.0f);
    return (detail::uops::template lane_c<0>(q) & 0xFFFFu) | (detail::uops::template lane_c<1>(q) << 16);
}
template <class A>
    requires(detail::VecArg<A, float, 4, lang_tag>)
SHADER_MATH_INLINE uint packUnorm4x8(const A& a) {
    const detail::gvec<4, detail::lazy_t<float, A>> v = detail::to_vec(a);
    uint t[4];
    detail::uops::store4(detail::quantize_unorm(v.q_, 255.0f), t);
    return t[0] | (t[1] << 8) | (t[2] << 16) | (t[3] << 24);
}
template <class A>
    requires(detail::VecArg<A, float, 4, lang_tag>)
SHADER_MATH_INLINE uint packSnorm4x8(const A& a) {
    const detail::gvec<4, detail::lazy_t<float, A>> v = detail::to_vec(a);
    uint t[4];
    detail::uops::store4(detail::quantize_snorm(v.q_, 127.0f), t);
    return (t[0] & 0xFFu) | ((t[1] & 0xFFu) << 8) | ((t[2] & 0xFFu) << 16) | (t[3] << 24);
}
template <class A>
    requires(detail::VecArg<A, float, 2, lang_tag>)
SHADER_MATH_INLINE uint packHalf2x16(const A& a) {
    const detail::gvec<2, detail::lazy_t<float, A>> v = detail::to_vec(a);
    const auto h = detail::half_lanes::from_f32(v.q_);
    return detail::uops::template lane_c<0>(h) | (detail::uops::template lane_c<1>(h) << 16);
}
template <class P>
    requires detail::ScalarArg<P, uint, lang_tag>
SHADER_MATH_INLINE detail::gvec<2, detail::lazy_t<float, P>> unpackUnorm2x16(const P& p0) {
    const auto p = static_cast<uint>(p0);
    return {static_cast<float>(p & 0xFFFFu) / 65535.0f, static_cast<float>(p >> 16) / 65535.0f};
}
template <class P>
    requires detail::ScalarArg<P, uint, lang_tag>
SHADER_MATH_INLINE detail::gvec<2, detail::lazy_t<float, P>> unpackSnorm2x16(const P& p0) {
    const auto p = static_cast<uint>(p0);
    auto f = [](uint h) {
        const float v = static_cast<float>(static_cast<std::int16_t>(static_cast<std::uint16_t>(h))) / 32767.0f;
        return v < -1.0f ? -1.0f : v;
    };
    return {f(p & 0xFFFFu), f(p >> 16)};
}
template <class P>
    requires detail::ScalarArg<P, uint, lang_tag>
SHADER_MATH_INLINE detail::gvec<4, detail::lazy_t<float, P>> unpackUnorm4x8(const P& p0) {
    const auto p = static_cast<uint>(p0);
    return {static_cast<float>(p & 0xFFu) / 255.0f, static_cast<float>((p >> 8) & 0xFFu) / 255.0f,
            static_cast<float>((p >> 16) & 0xFFu) / 255.0f, static_cast<float>(p >> 24) / 255.0f};
}
template <class P>
    requires detail::ScalarArg<P, uint, lang_tag>
SHADER_MATH_INLINE detail::gvec<4, detail::lazy_t<float, P>> unpackSnorm4x8(const P& p0) {
    const auto p = static_cast<uint>(p0);
    auto f = [](uint b) {
        const float v = static_cast<float>(static_cast<std::int8_t>(static_cast<std::uint8_t>(b))) / 127.0f;
        return v < -1.0f ? -1.0f : v;
    };
    return {f(p & 0xFFu), f((p >> 8) & 0xFFu), f((p >> 16) & 0xFFu), f(p >> 24)};
}
template <class P>
    requires detail::ScalarArg<P, uint, lang_tag>
SHADER_MATH_INLINE detail::gvec<2, detail::lazy_t<float, P>> unpackHalf2x16(const P& p0) {
    const auto p = static_cast<uint>(p0);
    return detail::gvec<2, detail::lazy_t<float, P>>(
        detail::half_lanes::to_f32(detail::uops::set(p & 0xFFFFu, p >> 16, 0u, 0u)));
}

// packInt2x16 / packUint2x16 / packInt4x16 / packUint4x16 / packInt2x32 /
// packUint2x32 / packFloat2x16 (GL_EXT_shader_explicit_arithmetic_types): the
// components' bits side by side, the first in the low bits; unpack* split
// them back
#define SM_GLSL_PACK(name, T, N, R)                                                      \
    template <class A>                                                                   \
        requires detail::VecArg<A, T, N, lang_tag>                                       \
    SHADER_MATH_INLINE R name(const A& a) {                                              \
        return detail::pack_lanes<R>(detail::gvec<N, detail::lazy_t<T, A>>(detail::to_vec(a))); \
    }
#define SM_GLSL_UNPACK(name, P, T, N)                                                    \
    template <class S>                                                                   \
        requires detail::ScalarArg<S, P, lang_tag>                                       \
    SHADER_MATH_INLINE detail::gvec<N, detail::lazy_t<T, S>> name(const S& s) {          \
        return detail::unpack_lanes<detail::lazy_t<T, S>, N, lang_tag>(static_cast<P>(s)); \
    }
SM_GLSL_PACK(packInt2x16, int16_t, 2, int)
SM_GLSL_PACK(packUint2x16, uint16_t, 2, uint)
SM_GLSL_PACK(packInt4x16, int16_t, 4, int64_t)
SM_GLSL_PACK(packUint4x16, uint16_t, 4, uint64_t)
SM_GLSL_PACK(packInt2x32, int, 2, int64_t)
SM_GLSL_PACK(packUint2x32, uint, 2, uint64_t)
SM_GLSL_UNPACK(unpackInt2x16, int, int16_t, 2)
SM_GLSL_UNPACK(unpackUint2x16, uint, uint16_t, 2)
SM_GLSL_UNPACK(unpackInt4x16, int64_t, int16_t, 4)
SM_GLSL_UNPACK(unpackUint4x16, uint64_t, uint16_t, 4)
SM_GLSL_UNPACK(unpackInt2x32, int64_t, int, 2)
SM_GLSL_UNPACK(unpackUint2x32, uint64_t, uint, 2)
#if defined(SHADER_MATH_HAS_HALF)
SM_GLSL_PACK(packFloat2x16, float16_t, 2, uint)
SM_GLSL_UNPACK(unpackFloat2x16, uint, float16_t, 2)
#endif
#undef SM_GLSL_PACK
#undef SM_GLSL_UNPACK
// pack32 / pack64 / unpack16 / unpack32: the same by the argument's type. (The
// ones with 8-bit types, pack16, unpack8 ..., are missing with the types.)
template <class A, class T = detail::vec_elem_t<A>>
    requires(detail::VecOf<A, lang_tag> && detail::vec_size_v<A> == 2 && detail::is_int_elem_v<T> &&
             sizeof(T) == 2)
SHADER_MATH_INLINE auto pack32(const A& a) {
    if constexpr (std::is_signed_v<T>)
        return ::shader_math::glsl::packInt2x16(a);
    else
        return ::shader_math::glsl::packUint2x16(a);
}
template <class A, class T = detail::vec_elem_t<A>>
    requires(detail::VecOf<A, lang_tag> && detail::is_int_elem_v<T> &&
             ((detail::vec_size_v<A> == 2 && sizeof(T) <= 4) || (detail::vec_size_v<A> == 4 && sizeof(T) == 2)))
SHADER_MATH_INLINE auto pack64(const A& a) {
    if constexpr (detail::vec_size_v<A> == 4 && std::is_signed_v<T>)
        return ::shader_math::glsl::packInt4x16(a);
    else if constexpr (detail::vec_size_v<A> == 4)
        return ::shader_math::glsl::packUint4x16(a);
    else if constexpr (std::is_same_v<T, uint>)
        return ::shader_math::glsl::packUint2x32(a);
    else
        return ::shader_math::glsl::packInt2x32(a);
}
template <class S, class V = typename detail::scalar_value<S>::type>
    requires(!detail::VecLike<S> && std::is_integral_v<V> && !std::is_same_v<V, bool>)
SHADER_MATH_INLINE auto unpack16(const S& s) {
    if constexpr (sizeof(V) == 8 && std::is_signed_v<V>)
        return ::shader_math::glsl::unpackInt4x16(static_cast<detail::lazy_t<int64_t, S>>(static_cast<V>(s)));
    else if constexpr (sizeof(V) == 8)
        return ::shader_math::glsl::unpackUint4x16(static_cast<detail::lazy_t<uint64_t, S>>(static_cast<V>(s)));
    else if constexpr (std::is_same_v<V, uint>)
        return ::shader_math::glsl::unpackUint2x16(static_cast<V>(s));
    else
        return ::shader_math::glsl::unpackInt2x16(static_cast<detail::lazy_t<int, S>>(static_cast<V>(s)));
}
template <class S, class V = typename detail::scalar_value<S>::type>
    requires(!detail::VecLike<S> && std::is_integral_v<V> && sizeof(V) == 8)
SHADER_MATH_INLINE auto unpack32(const S& s) {
    if constexpr (std::is_signed_v<V>)
        return ::shader_math::glsl::unpackInt2x32(static_cast<detail::lazy_t<int64_t, S>>(static_cast<V>(s)));
    else
        return ::shader_math::glsl::unpackUint2x32(static_cast<detail::lazy_t<uint64_t, S>>(static_cast<V>(s)));
}

// packDouble2x32 / unpackDouble2x32 (GLSL 8.4): low 32 bits in x, high in y
template <class A>
    requires detail::VecArg<A, uint, 2, lang_tag>
SHADER_MATH_INLINE double packDouble2x32(const A& a) {
    return detail::bitcast_lane<double>(
        detail::pack_lanes<uint64_t>(detail::gvec<2, detail::lazy_t<uint, A>>(detail::to_vec(a))));
}
template <class S>
    requires detail::ScalarArg<S, double, lang_tag>
SHADER_MATH_INLINE detail::gvec<2, detail::lazy_t<uint, S>> unpackDouble2x32(const S& s) {
    return detail::unpack_lanes<detail::lazy_t<uint, S>, 2, lang_tag>(
        detail::bitcast_lane<uint64_t>(static_cast<double>(s)));
}

// scalar arguments (detail::ScalarCall): GLSL-only spellings
SHADER_MATH_SCALAR_FN3_IF(mix, (detail::FnScalars<lang_tag, A, B, C> && !detail::BoolScalar<C>))
SHADER_MATH_SCALAR_FN1(fract)
SHADER_MATH_SCALAR_FN1(inversesqrt)
SHADER_MATH_SCALAR_FN1(roundEven)
SHADER_MATH_SCALAR_FN1_BY(asinh, asinh_impl_scalar)
SHADER_MATH_SCALAR_FN1_BY(acosh, acosh_impl_scalar)
SHADER_MATH_SCALAR_FN1_BY(atanh, atanh_impl_scalar)
SHADER_MATH_SCALAR_FN2_BY(atan, atan2_scalar, (!detail::HalfWithLiteral<A, B>))
template <class A, class T>
    requires requires(const A& a, T& ip) { detail::core::modf_scalar(a, ip); }
SHADER_MATH_INLINE T modf(const A& a, T& ip) {
    return detail::core::modf_scalar(a, ip);
}
// modf(v * 256.0, ip): C++ computes in double what GLSL computes in float
template <class A>
    requires std::is_same_v<A, double>
SHADER_MATH_INLINE float modf(const A& a, float& ip) {
    return detail::core::modf_scalar(static_cast<float>(a), ip);
}
SHADER_MATH_INT_SCALAR_FNS
#if defined(SHADER_MATH_HAS_HALF)
// a half scalar next to a literal or an int: these have no double overload to
// make it ambiguous, and compute in float
#define SM_GLSL_HALF_LITERAL(name)                                                \
    template <class A, class B>                                                   \
        requires(std::is_same_v<A, detail::half_t> && detail::HalfWithLiteral<detail::half_t, B>) \
    SHADER_MATH_INLINE float name(const A& a, const B& b) {                       \
        return ::shader_math::glsl::name(static_cast<detail::lazy_t<float, B>>(a), static_cast<float>(b)); \
    }                                                                             \
    template <class A, class B>                                                   \
        requires(std::is_same_v<B, detail::half_t> && detail::HalfWithLiteral<A, detail::half_t>) \
    SHADER_MATH_INLINE float name(const A& a, const B& b) {                       \
        return ::shader_math::glsl::name(static_cast<detail::lazy_t<float, A>>(a), static_cast<float>(b)); \
    }
SM_GLSL_HALF_LITERAL(pow)
SM_GLSL_HALF_LITERAL(atan)
#undef SM_GLSL_HALF_LITERAL
#endif
// radians(45.0), glsl::sin(v.x * 2.0), glsl::pow(1.0 - v.x, 5.0): a plain
// double is a literal or was computed with one, which GLSL reads as a float.
// These functions have no double form
#define SM_GLSL_LITERAL(name)                                    \
    template <class A>                                           \
        requires std::is_same_v<A, double>                       \
    SHADER_MATH_INLINE float name(const A& a) {                  \
        return ::shader_math::glsl::name(static_cast<detail::lazy_t<float, A>>(a)); \
    }
SM_GLSL_LITERAL(radians)
SM_GLSL_LITERAL(degrees)
SM_GLSL_LITERAL(sin)
SM_GLSL_LITERAL(cos)
SM_GLSL_LITERAL(tan)
SM_GLSL_LITERAL(asin)
SM_GLSL_LITERAL(acos)
SM_GLSL_LITERAL(atan)
SM_GLSL_LITERAL(sinh)
SM_GLSL_LITERAL(cosh)
SM_GLSL_LITERAL(tanh)
SM_GLSL_LITERAL(asinh)
SM_GLSL_LITERAL(acosh)
SM_GLSL_LITERAL(atanh)
SM_GLSL_LITERAL(exp)
SM_GLSL_LITERAL(exp2)
SM_GLSL_LITERAL(log)
SM_GLSL_LITERAL(log2)
#undef SM_GLSL_LITERAL
// ... nor for two plain numbers of which none is a float: literals and ints
// (atan(1, 1), pow(2.0, n)), which GLSL converts to float
template <class A, class B>
    requires((std::is_same_v<A, double> || detail::is_int_scalar_v<A>) &&
             (std::is_same_v<B, double> || detail::is_int_scalar_v<B>))
SHADER_MATH_INLINE float pow(const A& a, const B& b) {
    return ::shader_math::glsl::pow(static_cast<detail::lazy_t<float, A>>(a), static_cast<float>(b));
}
template <class A, class B>
    requires((std::is_same_v<A, double> || detail::is_int_scalar_v<A>) &&
             (std::is_same_v<B, double> || detail::is_int_scalar_v<B>))
SHADER_MATH_INLINE float atan(const A& y, const B& x) {
    return ::shader_math::glsl::atan(static_cast<detail::lazy_t<float, A>>(y), static_cast<float>(x));
}
SHADER_MATH_SCALAR_FN2_IF(mod, (detail::FnScalars<lang_tag, A, B>))
SHADER_MATH_SCALAR_FN3_IF(fma, (detail::FnScalars<lang_tag, A, B, C>))
// (only a bool selects: a half would convert to it)
template <class A, class B, class C>
    requires(detail::BoolScalar<C> && detail::ScalarCall<A, B> && detail::FnScalars<lang_tag, A, B> &&
             !detail::int16_ambiguous_v<A, B> &&
             !std::is_same_v<typename detail::scalar_value<A>::type, bool> &&
             !std::is_same_v<typename detail::scalar_value<B>::type, bool>)
SHADER_MATH_INLINE auto mix(const A& x, const B& y, const C& c) {
    using T = detail::scalar_call_t<A, B>;
    return c ? static_cast<T>(y) : static_cast<T>(x);
}
template <class A, class B, class C>
    requires(detail::BoolScalar<A> && detail::BoolScalar<B> && detail::BoolScalar<C>)
SHADER_MATH_INLINE bool mix(const A& x, const B& y, const C& c) {
    return c ? y : x;
}

// ---- components and swizzles ---------------------------------------------------
// C++ converts one component (v.x) and uses its own operators, which give an
// int for 16 bits and are ambiguous for half; these take over there. So they do
// where C++ leaves the result undefined and the vectors define it: overflow of
// an int, x / 0 and INT_MIN / -1 (which trap on x86), a shift beyond the width
}  // namespace glsl
namespace detail {
// an argument converted to element E
template <class E, class A>
SHADER_MATH_INLINE auto gconv(const A& a) {
    if constexpr (VecLike<A>)
        return gvec<vec_size_v<A>, E>(to_vec(a));
    else
        return elem_cast<E>(static_cast<num_elem_t<A>>(a));
}
// the element type of a scalar operand: a plain double is a literal, a float
template <class S>
using gscalar_t = std::conditional_t<std::is_same_v<S, double>, float, num_elem_t<S>>;
template <class S>
concept GlslComponent = !VecLike<S> && std::is_class_v<S> && !is_half_elem_v<S> &&
                        std::is_same_v<typename scalar_lang<S>::type, glsl::lang_tag>;
template <class S>
concept GlslShortComponent =
    GlslComponent<S> && is_num_v<num_elem_t<S>> && sizeof(num_elem_t<S>) == 2;
template <class S>
concept GlslScalar = GlslComponent<S> || std::is_arithmetic_v<S> || is_half_elem_v<S>;
template <class A, class B>
constexpr bool gcomponent_op() {
    // (the scalars of syntax.hpp have operators of their own)
    if constexpr (GlslScalar<A> && GlslScalar<B> && !is_shader_scalar_v<A> && !is_shader_scalar_v<B>) {
        if constexpr (GlslShortComponent<A> || GlslShortComponent<B> ||
                      ((GlslComponent<A> || GlslComponent<B>) &&
                       (is_half_elem_v<A> || is_half_elem_v<B>))) {
            using R = common_elem_t<gscalar_t<A>, gscalar_t<B>, glsl::lang_tag>;
            return !std::is_void_v<R> &&
                   (is_half_elem_v<num_elem_t<A>> || is_half_elem_v<num_elem_t<B>> ||
                    std::is_same_v<R, std::int16_t> || std::is_same_v<R, std::uint16_t>);
        }
    }
    return false;
}
template <class A, class B>
concept GlslShortOp = gcomponent_op<A, B>();
template <class A, class B>
concept GlslShortIntOp =
    GlslShortOp<A, B> && is_int_elem_v<gscalar_t<A>> && is_int_elem_v<gscalar_t<B>>;
// iv.x + k, uv.x * iv.y, iv.x / k: two integers of which one is a component
template <class A, class B>
constexpr bool gcomponent_int_op() {
    if constexpr (GlslScalar<A> && GlslScalar<B>)
        if constexpr ((GlslComponent<A> || GlslComponent<B>) && is_int_elem_v<gscalar_t<A>> &&
                      is_int_elem_v<gscalar_t<B>>)
            return !std::is_void_v<common_elem_t<gscalar_t<A>, gscalar_t<B>, glsl::lang_tag>>;
    return false;
}
template <class A, class B>
concept GlslIntOp = gcomponent_int_op<A, B>();
template <class A, class B>
concept GlslArith = GlslShortOp<A, B> || GlslIntOp<A, B>;
template <class A, class B>
using gshort_t = common_elem_t<gscalar_t<A>, gscalar_t<B>, glsl::lang_tag>;
}  // namespace detail
namespace glsl {
#define SM_GLSL_SHORT_OP(sym, cond, R)                                                   \
    template <class A, class B>                                                          \
        requires detail::cond<A, B>                                                      \
    SHADER_MATH_INLINE auto operator sym(const A& a, const B& b) {                       \
        using E = detail::gshort_t<A, B>;                                                \
        return static_cast<R>(detail::gconv<E>(a) sym detail::gconv<E>(b));              \
    }
// + - * / %: integers through the vector operators. (C++ would promote two
// 16-bit operands to int, where 65535 * 65535 overflows.)
#define SM_GLSL_SHORT_ARITH(sym, cond)                                                   \
    template <class A, class B>                                                          \
        requires detail::cond<A, B>                                                      \
    SHADER_MATH_INLINE auto operator sym(const A& a, const B& b) {                       \
        using E = detail::gshort_t<A, B>;                                                \
        return detail::lane_apply<E>(static_cast<E>(detail::gconv<E>(a)),                \
                                     static_cast<E>(detail::gconv<E>(b)), SHADER_MATH_LANE_OP(sym)); \
    }
SM_GLSL_SHORT_ARITH(+, GlslArith)
SM_GLSL_SHORT_ARITH(-, GlslArith)
SM_GLSL_SHORT_ARITH(*, GlslArith)
SM_GLSL_SHORT_ARITH(/, GlslArith)
SM_GLSL_SHORT_ARITH(%, GlslIntOp)
#undef SM_GLSL_SHORT_ARITH
SM_GLSL_SHORT_OP(&, GlslShortIntOp, E)
SM_GLSL_SHORT_OP(|, GlslShortIntOp, E)
SM_GLSL_SHORT_OP(^, GlslShortIntOp, E)
SM_GLSL_SHORT_OP(==, GlslShortOp, bool)
SM_GLSL_SHORT_OP(!=, GlslShortOp, bool)
SM_GLSL_SHORT_OP(<, GlslShortOp, bool)
SM_GLSL_SHORT_OP(<=, GlslShortOp, bool)
SM_GLSL_SHORT_OP(>, GlslShortOp, bool)
SM_GLSL_SHORT_OP(>=, GlslShortOp, bool)
#undef SM_GLSL_SHORT_OP
#if defined(SHADER_MATH_HAS_HALF)
// enable_if: clang 17 forms the operator before it checks the requires-clause, and
// one without a class or enumeration parameter is an error
#define SM_GLSL_HALF_COMPOUND(sym)                                                       \
    template <class B, class = std::enable_if_t<std::is_class_v<B>>>                     \
        requires(detail::GlslComponent<B> && detail::GlslShortOp<detail::half_t, B> &&   \
                 detail::is_half_elem_v<detail::gshort_t<detail::half_t, B>>)            \
    SHADER_MATH_INLINE detail::half_t& operator sym##=(detail::half_t& a, const B& b) {  \
        return a = a sym b;                                                              \
    }                                                                                    \
    template <class B, class = std::enable_if_t<std::is_class_v<B>>>                     \
        requires(detail::GlslComponent<B> &&                                             \
                 !detail::is_half_elem_v<detail::gshort_t<detail::half_t, B>>)           \
    detail::half_t& operator sym##=(detail::half_t& a, const B& b) = delete;
// The deleted one: g++ would use its built-in _Float16 operator, which narrows
// f += h.x: h.x converts to float and to double, which leaves the built-in operators ambiguous
#define SM_GLSL_WIDER_COMPOUND(sym)                                                      \
    template <class A, class B, class = std::enable_if_t<std::is_class_v<B>>>            \
        requires(std::is_floating_point_v<A> && detail::GlslComponent<B> &&              \
                 detail::is_half_elem_v<detail::num_elem_t<B>>)                          \
    SHADER_MATH_INLINE A& operator sym##=(A& a, const B& b) {                            \
        return a = a sym static_cast<A>(b);                                              \
    }
SM_GLSL_WIDER_COMPOUND(+)
SM_GLSL_WIDER_COMPOUND(-)
SM_GLSL_WIDER_COMPOUND(*)
SM_GLSL_WIDER_COMPOUND(/)
#undef SM_GLSL_WIDER_COMPOUND
SM_GLSL_HALF_COMPOUND(+)
SM_GLSL_HALF_COMPOUND(-)
SM_GLSL_HALF_COMPOUND(*)
SM_GLSL_HALF_COMPOUND(/)
#undef SM_GLSL_HALF_COMPOUND
#endif
// i += iv.x: the number on the left takes the operator above (enable_if: see below)
#define SM_GLSL_INT_COMPOUND(sym)                                                        \
    template <class A, class B, class = std::enable_if_t<std::is_class_v<B>>>            \
        requires(detail::is_int_elem_v<A> && detail::GlslIntOp<A, B> &&                  \
                 std::is_same_v<detail::gshort_t<A, B>, A>)                              \
    SHADER_MATH_INLINE A& operator sym##=(A& a, const B& b) {                            \
        return a = a sym b;                                                              \
    }
SM_GLSL_INT_COMPOUND(+)
SM_GLSL_INT_COMPOUND(-)
SM_GLSL_INT_COMPOUND(*)
SM_GLSL_INT_COMPOUND(/)
SM_GLSL_INT_COMPOUND(%)
#undef SM_GLSL_INT_COMPOUND
template <class A>
    requires(detail::GlslShortComponent<A> || detail::GlslIntOp<A, A>)
SHADER_MATH_INLINE auto operator-(const A& a) {
    using E = detail::num_elem_t<A>;
    if constexpr (detail::is_int_elem_v<E>)
        return static_cast<E>(detail::lane_apply<E>(E(0), static_cast<E>(a), SHADER_MATH_LANE_OP(-)));
    else
        return static_cast<E>(-static_cast<E>(a));
}
template <class A>
    requires detail::GlslShortComponent<A>
SHADER_MATH_INLINE auto operator+(const A& a) {
    return static_cast<detail::num_elem_t<A>>(a);
}
template <class A, class E = detail::num_elem_t<A>>
    requires(detail::GlslShortComponent<A> && detail::is_int_elem_v<E>)
SHADER_MATH_INLINE auto operator~(const A& a) {
    return static_cast<E>(~static_cast<E>(a));
}
// v.x << n has the type of v.x whatever the count is
#define SM_GLSL_SHORT_SHIFT(sym)                                                         \
    template <class A, class B, class E = detail::num_elem_t<A>>                         \
        requires((detail::GlslComponent<A> || detail::GlslComponent<B>) &&               \
                 detail::GlslScalar<A> && detail::is_int_elem_v<E> &&                    \
                 detail::GlslScalar<B> && detail::is_int_elem_v<detail::num_elem_t<B>>)  \
    SHADER_MATH_INLINE E operator sym(const A& a, const B& n) {                          \
        const detail::gvec<2, E> v(static_cast<E>(a));                                   \
        return (v sym detail::gvec<2, E>(detail::gconv<E>(n)))[0];                       \
    }
SM_GLSL_SHORT_SHIFT(<<)
SM_GLSL_SHORT_SHIFT(>>)
#undef SM_GLSL_SHORT_SHIFT

// the integer compound assignments on swizzles (v.xy <<= 2, v.x |= m)
#define SM_GLSL_SWZ_COMPOUND(sym)                                                        \
    template <class T, int N, int... Is, class B>                                        \
        requires(detail::is_int_elem_v<T> && sizeof...(Is) >= 2 &&                       \
                 requires(const detail::gvec<static_cast<int>(sizeof...(Is)), T>& a, const B& b) { \
                     { a sym b } -> std::convertible_to<detail::gvec<static_cast<int>(sizeof...(Is)), T>>; \
                 })                                                                      \
    SHADER_MATH_INLINE auto& operator sym##=(detail::swz<T, N, lang_tag, Is...>& a, const B& b) { \
        a = detail::to_vec(a) sym b;                                                     \
        return a;                                                                        \
    }                                                                                    \
    template <class T, int N, int I, class B>                                            \
        requires(detail::is_int_elem_v<T> && !detail::VecLike<B> &&                      \
                 requires(const detail::gvec<2, T>& a, const B& b) {                     \
                     { a sym b } -> std::convertible_to<detail::gvec<2, T>>;             \
                 })                                                                      \
    SHADER_MATH_INLINE auto& operator sym##=(detail::swz<T, N, lang_tag, I>& a, const B& b) { \
        a = detail::gvec<2, T>(detail::gvec<2, T>(static_cast<T>(a)) sym b)[0];          \
        return a;                                                                        \
    }
SM_GLSL_SWZ_COMPOUND(%)
SM_GLSL_SWZ_COMPOUND(&)
SM_GLSL_SWZ_COMPOUND(|)
SM_GLSL_SWZ_COMPOUND(^)
SM_GLSL_SWZ_COMPOUND(<<)
SM_GLSL_SWZ_COMPOUND(>>)
#undef SM_GLSL_SWZ_COMPOUND
template <int M, int... Is>
SHADER_MATH_INLINE auto operator+(const detail::bswzn<M, lang_tag, Is...>& b) {
    return detail::to_bvec(b);
}

// ---- arguments of different types -----------------------------------------------
// GLSL converts arguments implicitly to the one overload they all fit. The
// functions above cover the calls whose arguments have a common type; the
// rest (a 64-bit integer, which only fits the double overload, or half next
// to an int) are resolved here.
}  // namespace glsl
namespace detail {
template <class E>
struct gfn_type {
    using type = E;
};
// The element type of the overload a call takes: double with a double or a
// 64-bit integer (functions without a double overload do not compile), and
// for half next to a 32-bit integer; half for half and 16-bit integers;
// float for float next to anything narrower. void where the call is ambiguous
// (half next to float, integers only) or does not fit. Functions with integer
// overloads (min) take integers in their common type.
enum class gfn { no_double, with_double, with_ints };
template <gfn Kind, class... As>
constexpr auto gfn_elem() {
    constexpr bool num = (is_num_v<num_elem_t<As>> && ...);
    // a plain double is taken for a literal, a float in GLSL
    constexpr bool d =
        ((std::is_same_v<num_elem_t<As>, double> && !std::is_same_v<As, double>) || ...);
    constexpr bool i64 = ((is_int_elem_v<num_elem_t<As>> && sizeof(num_elem_t<As>) == 8) || ...);
    constexpr bool i32 = (is_int32_elem_v<num_elem_t<As>> || ...);
    constexpr bool h = (is_half_elem_v<num_elem_t<As>> || ...);
    constexpr bool f =
        ((std::is_same_v<num_elem_t<As>, float> || std::is_same_v<As, double>) || ...);
    if constexpr (!num)
        return gfn_type<void>{};
    else if constexpr (Kind == gfn::with_ints && !d && !f && !h)
        return gfn_type<std::conditional_t<
            int16_ambiguous_v<As...>, void,
            typename common_elems<glsl::lang_tag, num_elem_t<As>...>::type>>{};
    else if constexpr (d || i64)
        return gfn_type<std::conditional_t<Kind != gfn::no_double, double, void>>{};
    else if constexpr (Kind == gfn::no_double && (f || i32))
        return gfn_type<float>{};
    else if constexpr (h && f)
        return gfn_type<void>{};
    else if constexpr (h && i32)
        return gfn_type<double>{};
    else if constexpr (f)
        return gfn_type<float>{};
#if defined(SHADER_MATH_HAS_HALF)
    else if constexpr (h)
        return gfn_type<half_t>{};
#endif
    else
        return gfn_type<void>{};
}
// the type frexp and ldexp convert a 16- or 64-bit integer to (float for the
// former where the compiler has no half type)
#if defined(SHADER_MATH_HAS_HALF)
template <class T>
using gint_float_t = std::conditional_t<sizeof(T) == 8, double, half_t>;
#else
template <class T>
using gint_float_t = std::conditional_t<sizeof(T) == 8, double, float>;
#endif
template <gfn Kind, class... As>
using gfn_elem_t = typename decltype(gfn_elem<Kind, As...>())::type;
// the scalar calls the overloads for one element type take
template <gfn Kind, class... As>
inline constexpr bool gfn_plain_v =
    Kind == gfn::with_ints ? ScalarCall<As...> && FnScalars<glsl::lang_tag, As...>
    : Kind == gfn::with_double ? FloatScalarCall<As...> && FnScalars<glsl::lang_tag, As...>
                               : FloatScalarCall<As...>;
template <class A>
concept GlslNumArg =
    mat_size_v<A> == 0 && bvec_size_v<A> == 0 &&
    (VecLike<A> ? VecOf<A, glsl::lang_tag>
                : !std::is_same_v<typename scalar_lang<A>::type, hlsl::lang_tag>);
template <class... As>
concept GlslNumArgs = (GlslNumArg<As> && ...);
// ... not plain C++ numbers only (left to the C library's functions)
template <class... As>
concept GlslMixed = GlslNumArgs<As...> && (!std::is_arithmetic_v<As> || ...);
}  // namespace detail
namespace glsl {
#define SM_GLSL_RESOLVED(name, impl, count, kind)                                  \
    template <class... As, class E = detail::gfn_elem_t<detail::gfn::kind, As...>>              \
        requires(sizeof...(As) == count && !std::is_void_v<E> && detail::GlslMixed<As...> && \
                 (detail::VecLike<As> || ...) &&                                         \
                 !requires(const As&... as) { detail::core::impl(as...); } &&            \
                 requires(const As&... as) { detail::core::impl(detail::gconv<E>(as)...); }) \
    SHADER_MATH_INLINE auto name(const As&... as) {                                      \
        return detail::core::impl(detail::gconv<E>(as)...);                              \
    }
// ... and on scalars. Half next to an int is left out: the double it gives
// would convert to float silently, which GLSL does not allow (float r =
// max(half, 1)).
#define SM_GLSL_RESOLVED_SCALARS(name, count, kind, Args)                                \
    template <class... As, class E = detail::gfn_elem_t<detail::gfn::kind, As...>>              \
        requires(sizeof...(As) == count && !std::is_void_v<E> &&                         \
                 !(detail::VecLike<As> || ...) && detail::Args<As...> &&                 \
                 !detail::gfn_plain_v<detail::gfn::kind, As...> &&                       \
                 (detail::gfn::kind == detail::gfn::no_double || !detail::half_ambiguous_v<As...>)) \
    SHADER_MATH_INLINE E name(const As&... as) {                                         \
        return ::shader_math::glsl::name(detail::gconv<E>(as)...);                       \
    }
#define SM_GLSL_RESOLVE(name, impl, count, kind) \
    SM_GLSL_RESOLVED(name, impl, count, kind)    \
    SM_GLSL_RESOLVED_SCALARS(name, count, kind, GlslNumArgs)
SM_GLSL_RESOLVE(min, min, 2, with_ints)
SM_GLSL_RESOLVE(max, max, 2, with_ints)
SM_GLSL_RESOLVE(clamp, clamp, 3, with_ints)
SM_GLSL_RESOLVE(mix, mix_impl, 3, with_double)
SM_GLSL_RESOLVE(step, step, 2, with_double)
SM_GLSL_RESOLVE(smoothstep, smoothstep, 3, with_double)
SM_GLSL_RESOLVE(mod, mod_impl, 2, with_double)
SM_GLSL_RESOLVED(fma, mad_impl, 3, with_double)
SM_GLSL_RESOLVED_SCALARS(fma, 3, with_double, GlslMixed)
SM_GLSL_RESOLVE(dot, dot, 2, with_double)
SM_GLSL_RESOLVE(distance, distance, 2, with_double)
SM_GLSL_RESOLVE(reflect, reflect, 2, with_double)
SM_GLSL_RESOLVE(refract, refract, 3, with_double)
SM_GLSL_RESOLVE(faceforward, faceforward, 3, with_double)
SM_GLSL_RESOLVED(cross, cross, 2, with_double)
SM_GLSL_RESOLVED(pow, pow, 2, no_double)
SM_GLSL_RESOLVED_SCALARS(pow, 2, no_double, GlslMixed)
SM_GLSL_RESOLVED(atan, atan2_impl, 2, no_double)
SM_GLSL_RESOLVED_SCALARS(atan, 2, no_double, GlslMixed)
SM_GLSL_RESOLVE(length, length, 1, with_double)
SM_GLSL_RESOLVE(normalize, normalize, 1, with_double)
SM_GLSL_RESOLVED(sqrt, sqrt, 1, with_double)
SM_GLSL_RESOLVED_SCALARS(sqrt, 1, with_double, GlslMixed)
SM_GLSL_RESOLVE(inversesqrt, rsqrt_impl, 1, with_double)
SM_GLSL_RESOLVED(floor, floor, 1, with_double)
SM_GLSL_RESOLVED_SCALARS(floor, 1, with_double, GlslMixed)
SM_GLSL_RESOLVED(ceil, ceil, 1, with_double)
SM_GLSL_RESOLVED_SCALARS(ceil, 1, with_double, GlslMixed)
SM_GLSL_RESOLVED(trunc, trunc, 1, with_double)
SM_GLSL_RESOLVED_SCALARS(trunc, 1, with_double, GlslMixed)
SM_GLSL_RESOLVED(round, round, 1, with_double)
SM_GLSL_RESOLVED_SCALARS(round, 1, with_double, GlslMixed)
SM_GLSL_RESOLVE(roundEven, round_even_impl, 1, with_double)
SM_GLSL_RESOLVE(fract, fract_impl, 1, with_double)
SM_GLSL_RESOLVED(isnan, isnan, 1, with_double)
SM_GLSL_RESOLVED_SCALARS(isnan, 1, with_double, GlslMixed)
SM_GLSL_RESOLVED(isinf, isinf, 1, with_double)
SM_GLSL_RESOLVED_SCALARS(isinf, 1, with_double, GlslMixed)
#undef SM_GLSL_RESOLVE
#undef SM_GLSL_RESOLVED
#undef SM_GLSL_RESOLVED_SCALARS
// round of one component (libc++'s ::round(float) and ::round(double) would
// make it ambiguous with the plain functions above)
template <class A, class E = detail::num_elem_t<A>>
    requires(detail::GlslComponent<A> && detail::is_num_v<E> && !detail::is_int_elem_v<E>)
SHADER_MATH_INLINE E round(const A& a) {
    return detail::core::round_lane(static_cast<E>(a));
}
// mix(x, y, bvec) of types without a common one (see gfn_elem)
template <class A, class B, class C, class E = detail::gfn_elem_t<detail::gfn::with_ints, A, B>>
    requires(detail::VecOf<A, lang_tag> && detail::VecOf<B, lang_tag> && detail::BoolVecOf<C, lang_tag> &&
             detail::vec_size_v<A> == detail::vec_size_v<B> &&
             detail::vec_size_v<A> == detail::bvec_size_v<C> && !std::is_void_v<E> &&
             !detail::SameVec<A, B> && !detail::FnMixedVec<A, B>)
SHADER_MATH_INLINE auto mix(const A& x, const B& y, const C& c) {
    return detail::core::select_impl(detail::to_bvec(c), detail::gconv<E>(y), detail::gconv<E>(x));
}
// ... and of scalars (half next to an int is left out, see above)
template <class A, class B, class C, class E = detail::gfn_elem_t<detail::gfn::with_ints, A, B>>
    requires(detail::BoolScalar<C> && !detail::VecLike<A> && !detail::VecLike<B> && detail::GlslNumArgs<A, B> &&
             !std::is_void_v<E> &&
             !(detail::ScalarCall<A, B> && detail::FnScalars<lang_tag, A, B>) &&
             !detail::half_ambiguous_v<A, B> && !detail::int16_ambiguous_v<A, B>)
SHADER_MATH_INLINE E mix(const A& x, const B& y, const C& c) {
    return c ? static_cast<E>(y) : static_cast<E>(x);
}
// modf into a swizzle or component
template <class A, class O, class E = detail::num_elem_t<O>>
    requires((detail::VecOf<O, lang_tag> || detail::GlslComponent<std::remove_cvref_t<O>> ||
              (detail::GlslScalar<std::remove_cvref_t<O>> && detail::is_int_elem_v<detail::num_elem_t<A>>)) &&
             std::is_lvalue_reference_v<O&&> && !std::is_const_v<std::remove_reference_t<O>> &&
             !std::is_same_v<std::remove_cvref_t<O>, detail::gvec<(detail::VecLike<O> ? detail::vec_size_v<O> : 2), E>> &&
             detail::ArgsOf<lang_tag, A> && detail::vec_size_v<A> == detail::vec_size_v<O> &&
             detail::is_num_v<E> && !detail::is_int_elem_v<E> &&
             detail::arg_elem_v<detail::num_elem_t<A>, E, lang_tag> &&
             (std::is_same_v<detail::num_elem_t<A>, E> || detail::is_int_elem_v<detail::num_elem_t<A>>))
SHADER_MATH_INLINE auto modf(const A& a, O&& ip) {
    constexpr int n = detail::VecLike<A> ? detail::vec_size_v<A> : 2;
    detail::gvec<n, E> whole;
    const auto part = detail::core::modf(detail::gvec<n, E>(detail::gconv<E>(a)), whole);
    if constexpr (detail::VecLike<A>) {
        ip = whole;
        return part;
    } else {
        ip = static_cast<E>(whole[0]);
        return static_cast<E>(part[0]);
    }
}
// frexp with an exponent of any type an int converts to; x may be an integer that fits one
// overload only: 64 bits for double, 16 bits (with a 16-bit or half e) for half
template <class A, class O, class T = detail::num_elem_t<A>, class E = detail::num_elem_t<O>>
    requires(detail::VecOf<A, lang_tag> && detail::VecOf<O, lang_tag> &&
             detail::vec_size_v<A> == detail::vec_size_v<O> && !std::is_const_v<std::remove_reference_t<O>> &&
             !(detail::FloatVec<A> && std::is_same_v<std::remove_cvref_t<O>, detail::gvec<detail::vec_size_v<A>, int>>) &&
             (std::is_same_v<E, int> || detail::implicit_elem_v<int, E, lang_tag> ||
              sizeof(E) == 2) &&
             (std::is_same_v<T, float> || std::is_same_v<T, double> || sizeof(T) == 8
                  ? sizeof(E) >= 4
                  : sizeof(T) == 2 && (sizeof(E) == 2 || (detail::is_half_elem_v<T> && std::is_same_v<E, int>))))
SHADER_MATH_INLINE auto frexp(const A& a, O&& e) {
    constexpr int n = detail::vec_size_v<A>;
    detail::gvec<n, int> ex;
    if constexpr (!detail::is_int_elem_v<T>) {
        const auto m = ::shader_math::glsl::frexp(a, ex);
        e = detail::gvec<n, E>(ex);
        return m;
    } else {
        const auto m = ::shader_math::glsl::frexp(
            detail::gconv<detail::gint_float_t<T>>(a), ex);
        e = detail::gvec<n, E>(ex);
        return m;
    }
}
template <class A, class O, class T = detail::num_elem_t<A>, class E = detail::num_elem_t<O>>
    requires(detail::GlslScalar<A> && detail::GlslScalar<std::remove_cvref_t<O>> &&
             std::is_lvalue_reference_v<O&&> && !std::is_const_v<std::remove_reference_t<O>> &&
             !(detail::FloatScalarCall<A> && std::is_same_v<std::remove_cvref_t<O>, int>) &&
             detail::is_num_v<T> && detail::is_num_v<E> &&
             requires(const detail::gvec<2, T>& x, detail::gvec<2, E>& e) { ::shader_math::glsl::frexp(x, e); })
SHADER_MATH_INLINE auto frexp(const A& a, O&& e) {
    detail::gvec<2, E> ex;
    const auto m = ::shader_math::glsl::frexp(detail::gvec<2, T>(static_cast<T>(a)), ex);
    e = static_cast<E>(ex[0]);
    return static_cast<detail::num_elem_t<decltype(m)>>(m[0]);
}
// ldexp likewise
template <class A, class B, class T = detail::num_elem_t<A>, class E = detail::num_elem_t<B>>
    requires(detail::VecOf<A, lang_tag> && detail::VecOf<B, lang_tag> &&
             detail::vec_size_v<A> == detail::vec_size_v<B> && detail::is_int_elem_v<T> &&
             ((sizeof(T) == 8 && detail::arg_elem_v<E, int, lang_tag>) ||
              (sizeof(T) == 2 && std::is_same_v<E, int16_t>)))
SHADER_MATH_INLINE auto ldexp(const A& a, const B& b) {
    return ::shader_math::glsl::ldexp(
        detail::gconv<detail::gint_float_t<T>>(a), b);
}

// abs and sign keep signed integers; an unsigned one converts to int from 16
// bits and to double from 64 (from 32 bits the call is ambiguous)
#define SM_GLSL_UNSIGNED(name)                                                           \
    template <class A, class T = detail::num_elem_t<A>>                                  \
        requires(detail::GlslNumArg<A> && std::is_unsigned_v<T> && detail::is_int_elem_v<T> && sizeof(T) != 4) \
    SHADER_MATH_INLINE auto name(const A& a) {                                           \
        using E = std::conditional_t<sizeof(T) == 2, int, double>;                       \
        if constexpr (detail::VecLike<A>)                                                \
            return ::shader_math::detail::core::name(detail::gconv<E>(a));               \
        else                                                                             \
            return static_cast<E>(::shader_math::detail::core::name(detail::gvec<2, E>(detail::gconv<E>(a)))[0]); \
    }
SM_GLSL_UNSIGNED(abs)
SM_GLSL_UNSIGNED(sign)
#undef SM_GLSL_UNSIGNED

// ---- component-wise matrix operators (+ - / and scalar forms) ---------------
// a half matrix with a float scalar computes in float (f16mat3 * 2.0 is a mat3)
#define SM_GLSL_MAT_FLOAT_SCALAR(sym)                                                    \
    template <int Cn, int Rn, class T, class S>                                          \
        requires detail::FloatingScalar<detail::gvec<Rn, T>, S>                          \
    SHADER_MATH_INLINE auto operator sym(const matrix<Cn, Rn, T>& a, const S& s) {       \
        using E = detail::float_scalar_t<detail::gvec<Rn, T>, S>;                        \
        return matrix<Cn, Rn, E>(a) sym static_cast<E>(s);                               \
    }                                                                                    \
    template <int Cn, int Rn, class T, class S>                                          \
        requires detail::FloatingScalar<detail::gvec<Rn, T>, S>                          \
    SHADER_MATH_INLINE auto operator sym(const S& s, const matrix<Cn, Rn, T>& b) {       \
        using E = detail::float_scalar_t<detail::gvec<Rn, T>, S>;                        \
        return static_cast<E>(s) sym matrix<Cn, Rn, E>(b);                               \
    }
#define SM_GLSL_MAT_BINOP(sym, fn)                                                       \
    template <int Cn, int Rn, class T>                                                   \
    SHADER_MATH_INLINE matrix<Cn, Rn, T> operator sym(const matrix<Cn, Rn, T>& a,        \
                                                      const matrix<Cn, Rn, T>& b) {      \
        matrix<Cn, Rn, T> o;                                                             \
        detail::regs_fill<Cn>(o.col_, [&](int c) {                                       \
            return detail::vops<T>::fn(a.col_[c].q_, b.col_[c].q_);                      \
        });                                                                              \
        return o;                                                                        \
    }                                                                                    \
    template <int Cn, int Rn, class T, class U>                                          \
        requires detail::MixedElems<T, U, lang_tag>                                      \
    SHADER_MATH_INLINE auto operator sym(const matrix<Cn, Rn, T>& a,                     \
                                         const matrix<Cn, Rn, U>& b) {                   \
        using E = detail::common_elem_t<T, U, lang_tag>;                                 \
        return matrix<Cn, Rn, E>(a) sym matrix<Cn, Rn, E>(b);                            \
    }                                                                                    \
    template <int Cn, int Rn, class T, class S>                                          \
        requires detail::ScalarOf<S, detail::gvec<Rn, T>>                                                 \
    SHADER_MATH_INLINE matrix<Cn, Rn, T> operator sym(const matrix<Cn, Rn, T>& a,        \
                                                      const S& s) {                     \
        matrix<Cn, Rn, T> o;                                                             \
        const auto sp = detail::vops<T>::splat(static_cast<T>(s));                       \
        detail::regs_fill<Cn>(o.col_,                                                    \
                              [&](int c) { return detail::vops<T>::fn(a.col_[c].q_, sp); }); \
        return o;                                                                        \
    }                                                                                    \
    template <int Cn, int Rn, class T, class S>                                          \
        requires detail::ScalarOf<S, detail::gvec<Rn, T>>                                                 \
    SHADER_MATH_INLINE matrix<Cn, Rn, T> operator sym(const S& s,                        \
                                                      const matrix<Cn, Rn, T>& b) {     \
        matrix<Cn, Rn, T> o;                                                             \
        const auto sp = detail::vops<T>::splat(static_cast<T>(s));                       \
        detail::regs_fill<Cn>(o.col_,                                                    \
                              [&](int c) { return detail::vops<T>::fn(sp, b.col_[c].q_); }); \
        return o;                                                                        \
    }                                                                                    \
    SM_GLSL_MAT_FLOAT_SCALAR(sym)

SM_GLSL_MAT_BINOP(+, add)
SM_GLSL_MAT_BINOP(-, sub)
SM_GLSL_MAT_BINOP(/, div)
#undef SM_GLSL_MAT_BINOP

template <int Cn, int Rn, class T>
SHADER_MATH_INLINE matrix<Cn, Rn, T> operator-(const matrix<Cn, Rn, T>& a) {
    matrix<Cn, Rn, T> o;
    detail::regs_fill<Cn>(o.col_, [&](int c) { return detail::vops<T>::neg(a.col_[c].q_); });
    return o;
}
template <int Cn, int Rn, class T>
SHADER_MATH_INLINE matrix<Cn, Rn, T> operator+(const matrix<Cn, Rn, T>& a) {
    return a;
}
template <int Cn, int Rn, class T>
SHADER_MATH_INLINE matrix<Cn, Rn, T>& operator++(matrix<Cn, Rn, T>& a) {
    a = a + T(1.0f);
    return a;
}
template <int Cn, int Rn, class T>
SHADER_MATH_INLINE matrix<Cn, Rn, T>& operator--(matrix<Cn, Rn, T>& a) {
    a = a - T(1.0f);
    return a;
}
template <int Cn, int Rn, class T>
SHADER_MATH_INLINE matrix<Cn, Rn, T> operator++(matrix<Cn, Rn, T>& a, int) {
    const matrix<Cn, Rn, T> old = a;
    a = a + T(1.0f);
    return old;
}
template <int Cn, int Rn, class T>
SHADER_MATH_INLINE matrix<Cn, Rn, T> operator--(matrix<Cn, Rn, T>& a, int) {
    const matrix<Cn, Rn, T> old = a;
    a = a - T(1.0f);
    return old;
}

// ---- operator*: linear algebra (GLSL semantics) ------------------------------
// matrix * matrix: inner dimensions must match (enforced by the signature).
template <int C1, int R1, int C2, class T>
SHADER_MATH_INLINE matrix<C2, R1, T> operator*(const matrix<C1, R1, T>& a,
                                               const matrix<C2, C1, T>& b) {
    matrix<C2, R1, T> o;
    if constexpr (detail::converts_first_v<T>)
        detail::half_mad_rows<C1, C2>(b.col_, a.col_, o.col_);
    else
        detail::each_row<C2>([&](int j) { o.col_[j] = detail::gvec<R1, T>(detail::mad_accum<C1>(b.col_[j].q_, a.col_)); });
    return o;
}
template <int C1, int R1, int C2, class T, class U>
    requires detail::MixedElems<T, U, lang_tag>
SHADER_MATH_INLINE auto operator*(const matrix<C1, R1, T>& a, const matrix<C2, C1, U>& b) {
    using E = detail::common_elem_t<T, U, lang_tag>;
    return matrix<C1, R1, E>(a) * matrix<C2, C1, E>(b);
}

#if defined(SHADER_MATH_HAS_AVX_2ROW)
// float mat4 product on the shared YMM kernel (AVX1 + FMA3, bit-identical to
// the 128-bit path). Columns swap roles versus HLSL: pack b's columns,
// broadcast a's columns.
SHADER_MATH_INLINE matrix<4, 4> operator*(const matrix<4, 4>& a, const matrix<4, 4>& b) {
    matrix<4, 4> o;
    detail::avx2row::mul4x4(b.col_, a.col_, o.col_);
    return o;
}
#endif

// matrix * column vector
template <int Cn, int Rn, class T, class V>
    requires std::is_same_v<detail::vec_t<V>, detail::gvec<Cn, T>>
SHADER_MATH_INLINE detail::gvec<Rn, T> operator*(const matrix<Cn, Rn, T>& m, const V& v0) {
    const detail::gvec<Cn, T> v = detail::to_vec(v0);
    return detail::gvec<Rn, T>(detail::mad_accum<Cn>(v.q_, m.col_));
}
template <int Cn, int Rn, class T, class V>
    requires(detail::VecOf<V, lang_tag> && detail::vec_size_v<V> == Cn &&
             detail::MixedElems<T, detail::vec_elem_t<V>, lang_tag>)
SHADER_MATH_INLINE auto operator*(const matrix<Cn, Rn, T>& m, const V& v) {
    using E = detail::common_elem_t<T, detail::vec_elem_t<V>, lang_tag>;
    return matrix<Cn, Rn, E>(m) * detail::gvec<Cn, E>(detail::to_vec(v));
}

// row vector * matrix
template <class V, int Cn, int Rn, class T>
    requires std::is_same_v<detail::vec_t<V>, detail::gvec<Rn, T>>
SHADER_MATH_INLINE detail::gvec<Cn, T> operator*(const V& v0, const matrix<Cn, Rn, T>& m) {
    const detail::gvec<Rn, T> v = detail::to_vec(v0);
    return detail::gvec<Cn, T>(detail::dot_regs<Rn, Cn>(m.col_, v));
}
template <class V, int Cn, int Rn, class T>
    requires(detail::VecOf<V, lang_tag> && detail::vec_size_v<V> == Rn &&
             detail::MixedElems<detail::vec_elem_t<V>, T, lang_tag>)
SHADER_MATH_INLINE auto operator*(const V& v, const matrix<Cn, Rn, T>& m) {
    using E = detail::common_elem_t<detail::vec_elem_t<V>, T, lang_tag>;
    return detail::gvec<Rn, E>(detail::to_vec(v)) * matrix<Cn, Rn, E>(m);
}

// scalar scaling
template <int Cn, int Rn, class T, class S>
    requires detail::ScalarOf<S, detail::gvec<Rn, T>>
SHADER_MATH_INLINE matrix<Cn, Rn, T> operator*(const matrix<Cn, Rn, T>& a, const S& s) {
    matrix<Cn, Rn, T> o;
    const auto sp = detail::vops<T>::splat(static_cast<T>(s));
    detail::regs_fill<Cn>(o.col_, [&](int c) { return detail::vops<T>::mul(a.col_[c].q_, sp); });
    return o;
}
template <int Cn, int Rn, class T, class S>
    requires detail::ScalarOf<S, detail::gvec<Rn, T>>
SHADER_MATH_INLINE matrix<Cn, Rn, T> operator*(const S& s, const matrix<Cn, Rn, T>& b) {
    return b * s;
}
SM_GLSL_MAT_FLOAT_SCALAR(*)
#undef SM_GLSL_MAT_FLOAT_SCALAR

// v *= m is v = v * m, which keeps v's width only for a square m
template <int N, class T>
SHADER_MATH_INLINE detail::gvec<N, T>& operator*=(detail::gvec<N, T>& v,
                                                 const matrix<N, N, T>& m) {
    v = v * m;
    return v;
}
template <int N, class T, class U>
    requires detail::implicit_elem_v<U, T, lang_tag>
SHADER_MATH_INLINE detail::gvec<N, T>& operator*=(detail::gvec<N, T>& v,
                                                 const matrix<N, N, U>& m) {
    v = v * matrix<N, N, T>(m);
    return v;
}

// compound assignment
template <int Cn, int Rn, class T>
SHADER_MATH_INLINE matrix<Cn, Rn, T>& operator+=(matrix<Cn, Rn, T>& a,
                                                 const matrix<Cn, Rn, T>& b) {
    a = a + b;
    return a;
}
template <int Cn, int Rn, class T, class U>
    requires detail::implicit_elem_v<U, T, lang_tag>
SHADER_MATH_INLINE matrix<Cn, Rn, T>& operator+=(matrix<Cn, Rn, T>& a,
                                                 const matrix<Cn, Rn, U>& b) {
    a = a + matrix<Cn, Rn, T>(b);
    return a;
}
template <int Cn, int Rn, class T>
SHADER_MATH_INLINE matrix<Cn, Rn, T>& operator-=(matrix<Cn, Rn, T>& a,
                                                 const matrix<Cn, Rn, T>& b) {
    a = a - b;
    return a;
}
template <int Cn, int Rn, class T, class U>
    requires detail::implicit_elem_v<U, T, lang_tag>
SHADER_MATH_INLINE matrix<Cn, Rn, T>& operator-=(matrix<Cn, Rn, T>& a,
                                                 const matrix<Cn, Rn, U>& b) {
    a = a - matrix<Cn, Rn, T>(b);
    return a;
}
template <int Cn, int Rn, class T>
SHADER_MATH_INLINE matrix<Cn, Rn, T>& operator/=(matrix<Cn, Rn, T>& a,
                                                 const matrix<Cn, Rn, T>& b) {
    a = a / b;
    return a;
}
template <int Cn, int Rn, class T, class U>
    requires detail::implicit_elem_v<U, T, lang_tag>
SHADER_MATH_INLINE matrix<Cn, Rn, T>& operator/=(matrix<Cn, Rn, T>& a,
                                                 const matrix<Cn, Rn, U>& b) {
    a = a / matrix<Cn, Rn, T>(b);
    return a;
}
// m *= n requires the product to keep m's shape, i.e. square n (GLSL rule)
template <int Cn, int Rn, class T>
SHADER_MATH_INLINE matrix<Cn, Rn, T>& operator*=(matrix<Cn, Rn, T>& a,
                                                 const matrix<Cn, Cn, T>& b) {
    a = a * b;
    return a;
}
template <int Cn, int Rn, class T, class U>
    requires detail::implicit_elem_v<U, T, lang_tag>
SHADER_MATH_INLINE matrix<Cn, Rn, T>& operator*=(matrix<Cn, Rn, T>& a,
                                                 const matrix<Cn, Cn, U>& b) {
    a = a * matrix<Cn, Cn, T>(b);
    return a;
}
template <int Cn, int Rn, class T, class S>
    requires detail::ScalarOf<S, detail::gvec<Rn, T>>
SHADER_MATH_INLINE matrix<Cn, Rn, T>& operator+=(matrix<Cn, Rn, T>& a, const S& s) {
    a = a + s;
    return a;
}
template <int Cn, int Rn, class T, class S>
    requires detail::ScalarOf<S, detail::gvec<Rn, T>>
SHADER_MATH_INLINE matrix<Cn, Rn, T>& operator-=(matrix<Cn, Rn, T>& a, const S& s) {
    a = a - s;
    return a;
}
template <int Cn, int Rn, class T, class S>
    requires detail::ScalarOf<S, detail::gvec<Rn, T>>
SHADER_MATH_INLINE matrix<Cn, Rn, T>& operator*=(matrix<Cn, Rn, T>& a, const S& s) {
    a = a * s;
    return a;
}
template <int Cn, int Rn, class T, class S>
    requires detail::ScalarOf<S, detail::gvec<Rn, T>>
SHADER_MATH_INLINE matrix<Cn, Rn, T>& operator/=(matrix<Cn, Rn, T>& a, const S& s) {
    a = a / s;
    return a;
}

// ---- == / != : single bool (GLSL semantics) ----------------------------------
template <class A, class B>
    requires(detail::SameVec<A, B> && detail::VecOf<A, lang_tag>)
SHADER_MATH_INLINE bool operator==(const A& a, const B& b) {
    constexpr int n = detail::vec_size_v<A>;
    using T = detail::vec_elem_t<A>;
    return detail::ops::all_n(detail::vops<T>::cmp_eq(detail::to_vec(a).q_, detail::to_vec(b).q_),
                              n);
}
template <class A, class B>
    requires(detail::MixedVec<A, B> && detail::VecOf<A, lang_tag>)
SHADER_MATH_INLINE bool operator==(const A& a, const B& b) {
    using M = detail::mixed_t<A, B>;
    return M(detail::to_vec(a)) == M(detail::to_vec(b));
}
template <class A, class B>
    requires((detail::SameVec<A, B> || detail::MixedVec<A, B>) && detail::VecOf<A, lang_tag>)
SHADER_MATH_INLINE bool operator!=(const A& a, const B& b) {
    return !(a == b);
}
template <int Cn, int Rn, class T>
SHADER_MATH_INLINE bool operator==(const matrix<Cn, Rn, T>& a, const matrix<Cn, Rn, T>& b) {
    // the columns' masks together, and one test (no branch per column)
    auto m = detail::vops<T>::cmp_eq(a.col_[0].q_, b.col_[0].q_);
    for (int c = 1; c < Cn; ++c) m = detail::ops::m_and(m, detail::vops<T>::cmp_eq(a.col_[c].q_, b.col_[c].q_));
    return detail::ops::all_n(m, Rn);
}
template <int Cn, int Rn, class T, class U>
    requires detail::MixedElems<T, U, lang_tag>
SHADER_MATH_INLINE bool operator==(const matrix<Cn, Rn, T>& a, const matrix<Cn, Rn, U>& b) {
    using E = detail::common_elem_t<T, U, lang_tag>;
    return matrix<Cn, Rn, E>(a) == matrix<Cn, Rn, E>(b);
}
template <int Cn, int Rn, class T>
SHADER_MATH_INLINE bool operator!=(const matrix<Cn, Rn, T>& a, const matrix<Cn, Rn, T>& b) {
    return !(a == b);
}
template <int Cn, int Rn, class T, class U>
    requires detail::MixedElems<T, U, lang_tag>
SHADER_MATH_INLINE bool operator!=(const matrix<Cn, Rn, T>& a, const matrix<Cn, Rn, U>& b) {
    return !(a == b);
}
template <int N>
SHADER_MATH_INLINE bool operator==(const detail::bvec<N, lang_tag>& a,
                                   const detail::bvec<N, lang_tag>& b) {
    for (int i = 0; i < N; ++i)
        if (a[i] != b[i]) return false;
    return true;
}
template <int N>
SHADER_MATH_INLINE bool operator!=(const detail::bvec<N, lang_tag>& a,
                                   const detail::bvec<N, lang_tag>& b) {
    return !(a == b);
}
template <class A, class B>
    requires(detail::BoolVecOf<A, lang_tag> && detail::BoolVecOf<B, lang_tag> &&
             detail::bvec_size_v<A> == detail::bvec_size_v<B>)
SHADER_MATH_INLINE bool operator==(const A& a, const B& b) {
    return detail::to_bvec(a) == detail::to_bvec(b);
}
template <class A, class B>
    requires(detail::BoolVecOf<A, lang_tag> && detail::BoolVecOf<B, lang_tag> &&
             detail::bvec_size_v<A> == detail::bvec_size_v<B>)
SHADER_MATH_INLINE bool operator!=(const A& a, const B& b) {
    return !(detail::to_bvec(a) == detail::to_bvec(b));
}

// ---- per-component comparison functions (GLSL 8.7) ---------------------------
#define SM_GLSL_CMP_FN(name, fn)                                                         \
    template <class A, class B>                                                          \
        requires(detail::SameVec<A, B> && detail::VecOf<A, lang_tag>)                    \
    SHADER_MATH_INLINE auto name(const A& a, const B& b) {                               \
        constexpr int n = detail::vec_size_v<A>;                                         \
        using T = detail::vec_elem_t<A>;                                                 \
        return detail::bvec<n, lang_tag>(                                                \
            detail::vops<T>::fn(detail::to_vec(a).q_, detail::to_vec(b).q_));            \
    }                                                                                    \
    template <class A, class B>                                                          \
        requires(detail::FnMixedVec<A, B> && detail::VecOf<A, lang_tag> &&               \
                 !detail::int16_ambiguous_v<A, B>)                                       \
    SHADER_MATH_INLINE auto name(const A& a, const B& b) {                               \
        using M = detail::mixed_t<A, B>;                                                 \
        return name(M(detail::to_vec(a)), M(detail::to_vec(b)));                         \
    }                                                                                    \
    template <class A, class B>                                                          \
        requires(detail::VecOf<A, lang_tag> && detail::VecOf<B, lang_tag> &&             \
                 detail::vec_size_v<A> == detail::vec_size_v<B> && !detail::SameVec<A, B> && \
                 !detail::FnMixedVec<A, B> &&                                            \
                 std::is_same_v<detail::gfn_elem_t<detail::gfn::with_double, A, B>, double>)                 \
    SHADER_MATH_INLINE auto name(const A& a, const B& b) {                               \
        using M = detail::gvec<detail::vec_size_v<A>, double>;                           \
        return name(M(detail::to_vec(a)), M(detail::to_vec(b)));                         \
    }

SM_GLSL_CMP_FN(equal, cmp_eq)
SM_GLSL_CMP_FN(notEqual, cmp_ne)
SM_GLSL_CMP_FN(lessThan, cmp_lt)
SM_GLSL_CMP_FN(lessThanEqual, cmp_le)
SM_GLSL_CMP_FN(greaterThan, cmp_gt)
SM_GLSL_CMP_FN(greaterThanEqual, cmp_ge)
#undef SM_GLSL_CMP_FN
// equal / notEqual on bool vectors
template <class A, class B>
    requires(detail::BoolVecOf<A, lang_tag> && detail::BoolVecOf<B, lang_tag> &&
             detail::bvec_size_v<A> == detail::bvec_size_v<B>)
SHADER_MATH_INLINE auto notEqual(const A& a, const B& b) {
    return detail::bvec<detail::bvec_size_v<A>, lang_tag>(
        detail::ops::m_xor(detail::to_bvec(a).m_, detail::to_bvec(b).m_));
}
template <class A, class B>
    requires(detail::BoolVecOf<A, lang_tag> && detail::BoolVecOf<B, lang_tag> &&
             detail::bvec_size_v<A> == detail::bvec_size_v<B>)
SHADER_MATH_INLINE auto equal(const A& a, const B& b) {
    return detail::bvec<detail::bvec_size_v<A>, lang_tag>(
        detail::ops::m_not(notEqual(a, b).m_));
}

// GLSL not(bvec). C++ reads `not(b)` as `!(b)`, so the operator below makes it
// work, at the price of accepting !b, which GLSL rejects. not_ is the older name.
template <int N>
SHADER_MATH_INLINE detail::bvec<N, lang_tag> not_(const detail::bvec<N, lang_tag>& a) {
    return detail::bvec<N, lang_tag>(detail::ops::m_not(a.m_));
}
template <int M, int... Is>
SHADER_MATH_INLINE auto not_(const detail::bswzn<M, lang_tag, Is...>& a) {
    return not_(detail::to_bvec(a));
}
// With SHADER_MATH_NO_OPERATOR_NAMES there is a real not(b) below and no !b.
#if !defined(SHADER_MATH_NO_OPERATOR_NAMES)
template <class B>
    requires detail::BoolVecOf<B, lang_tag>
SHADER_MATH_INLINE auto operator!(const B& b) {
    return not_(b);
}
#endif

// ---- matrix functions (GLSL 8.6) ----------------------------------------------
template <int Cn, int Rn, class T>
SHADER_MATH_INLINE matrix<Cn, Rn, T> matrixCompMult(const matrix<Cn, Rn, T>& a,
                                                    const matrix<Cn, Rn, T>& b) {
    matrix<Cn, Rn, T> o;
    detail::regs_fill<Cn>(
        o.col_, [&](int c) { return detail::vops<T>::mul(a.col_[c].q_, b.col_[c].q_); });
    return o;
}
template <int Cn, int Rn, class T, class U>
    requires(detail::MixedElems<T, U, lang_tag> && !detail::half_ambiguous_v<T, U>)
SHADER_MATH_INLINE auto matrixCompMult(const matrix<Cn, Rn, T>& a, const matrix<Cn, Rn, U>& b) {
    using E = detail::common_elem_t<T, U, lang_tag>;
    return matrixCompMult(matrix<Cn, Rn, E>(a), matrix<Cn, Rn, E>(b));
}

// outerProduct(c, r): c is a column (Rx1), r is a row (1xC) -> matCxR
template <class A, class B>
    requires(detail::VecOf<A, lang_tag> && detail::VecOf<B, lang_tag> && detail::FloatVec<A> &&
             std::is_same_v<detail::vec_elem_t<A>, detail::vec_elem_t<B>>)
SHADER_MATH_INLINE matrix<detail::vec_size_v<B>, detail::vec_size_v<A>, detail::vec_elem_t<A>>
outerProduct(const A& c0, const B& r0) {
    constexpr int RR = detail::vec_size_v<A>;
    constexpr int CC = detail::vec_size_v<B>;
    using T = detail::vec_elem_t<A>;
    const detail::gvec<RR, T> c = detail::to_vec(c0);
    const detail::gvec<CC, T> r = detail::to_vec(r0);
    matrix<CC, RR, T> o;
    detail::regs_fill<CC>(o.col_, [&](int j) {
        return detail::vops<T>::mul(c.q_, detail::vops<T>::splat(r[j]));
    });
    return o;
}
template <class A, class B>
    requires(detail::VecOf<A, lang_tag> && detail::VecOf<B, lang_tag> &&
             detail::MixedElems<detail::vec_elem_t<A>, detail::vec_elem_t<B>, lang_tag> &&
             detail::FnArgs<lang_tag, A, B> &&
             !detail::is_int_elem_v<
                 detail::common_elem_t<detail::vec_elem_t<A>, detail::vec_elem_t<B>, lang_tag>>)
SHADER_MATH_INLINE auto outerProduct(const A& c, const B& r) {
    using E = detail::common_elem_t<detail::vec_elem_t<A>, detail::vec_elem_t<B>, lang_tag>;
    return outerProduct(detail::gvec<detail::vec_size_v<A>, E>(detail::to_vec(c)),
                        detail::gvec<detail::vec_size_v<B>, E>(detail::to_vec(r)));
}
template <class A, class B, class E = detail::gfn_elem_t<detail::gfn::with_double, A, B>>
    requires(detail::VecOf<A, lang_tag> && detail::VecOf<B, lang_tag> && !std::is_void_v<E> &&
             (std::is_void_v<detail::common_elem_t<detail::vec_elem_t<A>, detail::vec_elem_t<B>, lang_tag>> ||
              detail::is_int_elem_v<
                  detail::common_elem_t<detail::vec_elem_t<A>, detail::vec_elem_t<B>, lang_tag>>))
SHADER_MATH_INLINE auto outerProduct(const A& c, const B& r) {
    return outerProduct(detail::gconv<E>(c), detail::gconv<E>(r));
}

template <int Cn, int Rn, class T>
SHADER_MATH_INLINE matrix<Rn, Cn, T> transpose(const matrix<Cn, Rn, T>& m) {
    matrix<Rn, Cn, T> o;
    detail::transpose_regs<Cn, Rn>(m.col_, o.col_);
    return o;
}

template <int Cn, int Rn, class T>
SHADER_MATH_INLINE T determinant(const matrix<Cn, Rn, T>& m) {
    static_assert(Cn == Rn, "shader-math: determinant requires a square matrix");
    // Column-major pack; det(A) == det(A^T) so the row-major core applies as-is.
    return detail::det_regs<Cn>(m.col_);
}

// GLSL official inverse(). Singular input yields inf/NaN (undefined in GLSL).
// True fp16 inputs underflow/overflow much sooner than float; keep half
// matrices well conditioned.
template <int Cn, int Rn, class T>
SHADER_MATH_INLINE matrix<Cn, Rn, T> inverse(const matrix<Cn, Rn, T>& m) {
    static_assert(Cn == Rn, "shader-math: inverse requires a square matrix");
    // The packed array is column-major = row-major of A^T. The core returns
    // inv(A^T) = inv(A)^T in row-major, which is inv(A) in column-major.
    matrix<Cn, Rn, T> o;
    detail::inv_regs<Cn>(m.col_, o.col_);
    return o;
}

// not(b), which is the operator ! in C++. With -fno-operator-names (gcc, clang)
// it is an ordinary name; the preprocessor cannot see that flag, so it takes
// the macro as well.
#if defined(SHADER_MATH_NO_OPERATOR_NAMES)
template <class B>
    requires(detail::bvec_size_v<B> >= 2)
SHADER_MATH_INLINE auto not(const B& b) {
    return not_(b);
}
#endif

}  // namespace glsl
}  // namespace shader_math
