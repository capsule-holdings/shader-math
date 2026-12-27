// HLSL language surface.
//   operator* on matrices is COMPONENT-WISE (Hadamard); mul() is the linear
//   algebra product. Comparisons return bool vectors / bool matrices which are
//   not implicitly convertible to bool: reduce with all()/any(), exactly like
//   HLSL. Import with `using namespace hlsl;` (one language per scope).
#pragma once

#include <concepts>

#include "matrix.hpp"

namespace shader_math {
namespace hlsl {

// ---- type aliases -----------------------------------------------------------
// vector<T, N> (HLSL's template spelling; vector<float, 3> is float3)
template <class T = float, int N = 4>
using vector = detail::fvec<N, T, lang_tag>;

// One-component vectors (float1 ...): scalars spelled as vectors; see
// detail::fvec<1, T, Lg>
using float1 = vector<float, 1>;
using float2 = vector<float, 2>;
using float3 = vector<float, 3>;
using float4 = vector<float, 4>;
using double1 = vector<double, 1>;
using double2 = vector<double, 2>;
using double3 = vector<double, 3>;
using double4 = vector<double, 4>;
using bool1 = vector<bool, 1>;
using bool2 = detail::bvec<2, lang_tag>;
using bool3 = detail::bvec<3, lang_tag>;
using bool4 = detail::bvec<4, lang_tag>;

// 32-bit integer vectors: arithmetic wraps; x / 0, shifts by 32 or more and
// out-of-range float -> int conversions have defined results
// (docs/design/int_vectors.md)
static_assert(sizeof(int) == 4, "shader-math: int must be 32 bits");
using uint = unsigned int;
using dword = unsigned int;
using int1 = vector<int, 1>;
using int2 = vector<int, 2>;
using int3 = vector<int, 3>;
using int4 = vector<int, 4>;
using uint1 = vector<uint, 1>;
using uint2 = vector<uint, 2>;
using uint3 = vector<uint, 3>;
using uint4 = vector<uint, 4>;
// 16- and 64-bit integers (DXC: -enable-16bit-types for the 16-bit ones);
// 16-bit lanes compute in 32 bits and wrap, 64-bit lanes one at a time
using int16_t = std::int16_t;
using uint16_t = std::uint16_t;
using int64_t = std::int64_t;
using uint64_t = std::uint64_t;
using int16_t1 = vector<int16_t, 1>;
using int16_t2 = vector<int16_t, 2>;
using int16_t3 = vector<int16_t, 3>;
using int16_t4 = vector<int16_t, 4>;
using uint16_t1 = vector<uint16_t, 1>;
using uint16_t2 = vector<uint16_t, 2>;
using uint16_t3 = vector<uint16_t, 3>;
using uint16_t4 = vector<uint16_t, 4>;
using int64_t1 = vector<int64_t, 1>;
using int64_t2 = vector<int64_t, 2>;
using int64_t3 = vector<int64_t, 3>;
using int64_t4 = vector<int64_t, 4>;
using uint64_t1 = vector<uint64_t, 1>;
using uint64_t2 = vector<uint64_t, 2>;
using uint64_t3 = vector<uint64_t, 3>;
using uint64_t4 = vector<uint64_t, 4>;

// Half vectors (HLSL half). Language-level packing: sizeof(half3) == 8
// (4 x binary16), just as sizeof(float3) == 16 — language compatibility, not
// a GPU ABI. Absent entirely on compilers without a half scalar type.
#if defined(SHADER_MATH_HAS_HALF)
using half = detail::half_t;
using half1 = vector<half, 1>;
using half2 = vector<half, 2>;
using half3 = vector<half, 3>;
using half4 = vector<half, 4>;
#endif

using float1x1 = matrix<float, 1, 1>;
using float1x2 = matrix<float, 1, 2>;
using float1x3 = matrix<float, 1, 3>;
using float1x4 = matrix<float, 1, 4>;
using float2x1 = matrix<float, 2, 1>;
using float2x2 = matrix<float, 2, 2>;
using float2x3 = matrix<float, 2, 3>;
using float2x4 = matrix<float, 2, 4>;
using float3x1 = matrix<float, 3, 1>;
using float3x2 = matrix<float, 3, 2>;
using float3x3 = matrix<float, 3, 3>;
using float3x4 = matrix<float, 3, 4>;
using float4x1 = matrix<float, 4, 1>;
using float4x2 = matrix<float, 4, 2>;
using float4x3 = matrix<float, 4, 3>;
using float4x4 = matrix<float, 4, 4>;

using double1x1 = matrix<double, 1, 1>;
using double1x2 = matrix<double, 1, 2>;
using double1x3 = matrix<double, 1, 3>;
using double1x4 = matrix<double, 1, 4>;
using double2x1 = matrix<double, 2, 1>;
using double2x2 = matrix<double, 2, 2>;
using double2x3 = matrix<double, 2, 3>;
using double2x4 = matrix<double, 2, 4>;
using double3x1 = matrix<double, 3, 1>;
using double3x2 = matrix<double, 3, 2>;
using double3x3 = matrix<double, 3, 3>;
using double3x4 = matrix<double, 3, 4>;
using double4x1 = matrix<double, 4, 1>;
using double4x2 = matrix<double, 4, 2>;
using double4x3 = matrix<double, 4, 3>;
using double4x4 = matrix<double, 4, 4>;

// Half matrices (HLSL halfRxC); same ctor order and operator contract as
// floatRxC, half and float mix as for vectors.
#if defined(SHADER_MATH_HAS_HALF)
using half1x1 = matrix<detail::half_t, 1, 1>;
using half1x2 = matrix<detail::half_t, 1, 2>;
using half1x3 = matrix<detail::half_t, 1, 3>;
using half1x4 = matrix<detail::half_t, 1, 4>;
using half2x1 = matrix<detail::half_t, 2, 1>;
using half2x2 = matrix<detail::half_t, 2, 2>;
using half2x3 = matrix<detail::half_t, 2, 3>;
using half2x4 = matrix<detail::half_t, 2, 4>;
using half3x1 = matrix<detail::half_t, 3, 1>;
using half3x2 = matrix<detail::half_t, 3, 2>;
using half3x3 = matrix<detail::half_t, 3, 3>;
using half3x4 = matrix<detail::half_t, 3, 4>;
using half4x1 = matrix<detail::half_t, 4, 1>;
using half4x2 = matrix<detail::half_t, 4, 2>;
using half4x3 = matrix<detail::half_t, 4, 3>;
using half4x4 = matrix<detail::half_t, 4, 4>;
#endif

using bool1x1 = matrix<bool, 1, 1>;
using bool1x2 = matrix<bool, 1, 2>;
using bool1x3 = matrix<bool, 1, 3>;
using bool1x4 = matrix<bool, 1, 4>;
using bool2x1 = matrix<bool, 2, 1>;
using bool2x2 = matrix<bool, 2, 2>;
using bool2x3 = matrix<bool, 2, 3>;
using bool2x4 = matrix<bool, 2, 4>;
using bool3x1 = matrix<bool, 3, 1>;
using bool3x2 = matrix<bool, 3, 2>;
using bool3x3 = matrix<bool, 3, 3>;
using bool3x4 = matrix<bool, 3, 4>;
using bool4x1 = matrix<bool, 4, 1>;
using bool4x2 = matrix<bool, 4, 2>;
using bool4x3 = matrix<bool, 4, 3>;
using bool4x4 = matrix<bool, 4, 4>;

// Integer matrices (HLSL only; GLSL has none): the int / uint vector rules
// row by row, and mul / transpose as for float
using int1x1 = matrix<int, 1, 1>;
using int1x2 = matrix<int, 1, 2>;
using int1x3 = matrix<int, 1, 3>;
using int1x4 = matrix<int, 1, 4>;
using int2x1 = matrix<int, 2, 1>;
using int2x2 = matrix<int, 2, 2>;
using int2x3 = matrix<int, 2, 3>;
using int2x4 = matrix<int, 2, 4>;
using int3x1 = matrix<int, 3, 1>;
using int3x2 = matrix<int, 3, 2>;
using int3x3 = matrix<int, 3, 3>;
using int3x4 = matrix<int, 3, 4>;
using int4x1 = matrix<int, 4, 1>;
using int4x2 = matrix<int, 4, 2>;
using int4x3 = matrix<int, 4, 3>;
using int4x4 = matrix<int, 4, 4>;
using uint1x1 = matrix<uint, 1, 1>;
using uint1x2 = matrix<uint, 1, 2>;
using uint1x3 = matrix<uint, 1, 3>;
using uint1x4 = matrix<uint, 1, 4>;
using uint2x1 = matrix<uint, 2, 1>;
using uint2x2 = matrix<uint, 2, 2>;
using uint2x3 = matrix<uint, 2, 3>;
using uint2x4 = matrix<uint, 2, 4>;
using uint3x1 = matrix<uint, 3, 1>;
using uint3x2 = matrix<uint, 3, 2>;
using uint3x3 = matrix<uint, 3, 3>;
using uint3x4 = matrix<uint, 3, 4>;
using uint4x1 = matrix<uint, 4, 1>;
using uint4x2 = matrix<uint, 4, 2>;
using uint4x3 = matrix<uint, 4, 3>;
using uint4x4 = matrix<uint, 4, 4>;

// shared functions under hlsl:: names, for hlsl arguments only
SHADER_MATH_LANG_FORWARD(cross)
SHADER_MATH_LANG_FORWARD(dot)
SHADER_MATH_LANG_FORWARD(length)
SHADER_MATH_LANG_FORWARD(normalize)
SHADER_MATH_LANG_FORWARD(distance)
SHADER_MATH_LANG_FORWARD(reflect)
SHADER_MATH_LANG_FORWARD(refract)
SHADER_MATH_LANG_FORWARD(faceforward)
SHADER_MATH_LANG_FORWARD(abs)
SHADER_MATH_LANG_FORWARD(acos)
SHADER_MATH_LANG_FORWARD(asin)
SHADER_MATH_LANG_FORWARD(atan)
SHADER_MATH_LANG_FORWARD(cosh)
SHADER_MATH_LANG_FORWARD(degrees)
SHADER_MATH_LANG_FORWARD(radians)
SHADER_MATH_LANG_FORWARD(sinh)
SHADER_MATH_LANG_FORWARD(tanh)
SHADER_MATH_LANG_FORWARD(ceil)
SHADER_MATH_LANG_FORWARD(clamp)
SHADER_MATH_LANG_FORWARD(cos)
SHADER_MATH_LANG_FORWARD(exp)
SHADER_MATH_LANG_FORWARD(exp2)
SHADER_MATH_LANG_FORWARD(floor)
SHADER_MATH_LANG_FORWARD(log)
SHADER_MATH_LANG_FORWARD(log2)
SHADER_MATH_LANG_FORWARD(max)
SHADER_MATH_LANG_FORWARD(min)
SHADER_MATH_LANG_FORWARD(pow)
SHADER_MATH_LANG_FORWARD(sign)
SHADER_MATH_LANG_FORWARD(sin)
SHADER_MATH_LANG_FORWARD(smoothstep)
SHADER_MATH_LANG_FORWARD(sqrt)
SHADER_MATH_LANG_FORWARD(step)
SHADER_MATH_LANG_FORWARD(tan)
SHADER_MATH_LANG_FORWARD(trunc)

// int / uint and double arguments of HLSL's float-only functions convert to
// float (sqrt(int3), floor(double3), sin(double) are float), as DXC lowers
// them; functions that natively take integer or double arguments (abs, min,
// max, clamp, sign, dot, saturate, rcp, mad, fma) keep their type.
#define SM_HLSL_FLOAT_PROMOTE(name, impl)                                                 \
    template <class... As>                                                                \
        requires(detail::ArgsOf<lang_tag, As...> && (detail::FloatPromoteArg<As> || ...) && \
                 !requires(const As&... as) { ::shader_math::detail::impl(as...); } &&    \
                 requires(const As&... as) {                                              \
                     ::shader_math::detail::impl(::shader_math::detail::float_arg(as)...); \
                 })                                                                       \
    SHADER_MATH_INLINE auto name(const As&... as) {                                       \
        return ::shader_math::detail::impl(::shader_math::detail::float_arg(as)...);      \
    }
SM_HLSL_FLOAT_PROMOTE(cross, cross)
SM_HLSL_FLOAT_PROMOTE(length, length)
SM_HLSL_FLOAT_PROMOTE(normalize, normalize)
SM_HLSL_FLOAT_PROMOTE(distance, distance)
SM_HLSL_FLOAT_PROMOTE(reflect, reflect)
SM_HLSL_FLOAT_PROMOTE(refract, refract)
SM_HLSL_FLOAT_PROMOTE(faceforward, faceforward)
SM_HLSL_FLOAT_PROMOTE(acos, acos)
SM_HLSL_FLOAT_PROMOTE(asin, asin)
SM_HLSL_FLOAT_PROMOTE(atan, atan)
SM_HLSL_FLOAT_PROMOTE(cosh, cosh)
SM_HLSL_FLOAT_PROMOTE(degrees, degrees)
SM_HLSL_FLOAT_PROMOTE(radians, radians)
SM_HLSL_FLOAT_PROMOTE(sinh, sinh)
SM_HLSL_FLOAT_PROMOTE(tanh, tanh)
SM_HLSL_FLOAT_PROMOTE(ceil, ceil)
SM_HLSL_FLOAT_PROMOTE(cos, cos)
SM_HLSL_FLOAT_PROMOTE(exp, exp)
SM_HLSL_FLOAT_PROMOTE(exp2, exp2)
SM_HLSL_FLOAT_PROMOTE(floor, floor)
SM_HLSL_FLOAT_PROMOTE(log, log)
SM_HLSL_FLOAT_PROMOTE(log2, log2)
SM_HLSL_FLOAT_PROMOTE(pow, pow)
SM_HLSL_FLOAT_PROMOTE(sin, sin)
SM_HLSL_FLOAT_PROMOTE(smoothstep, smoothstep)
SM_HLSL_FLOAT_PROMOTE(sqrt, sqrt)
SM_HLSL_FLOAT_PROMOTE(step, step)
SM_HLSL_FLOAT_PROMOTE(tan, tan)
SM_HLSL_FLOAT_PROMOTE(trunc, trunc)
SM_HLSL_FLOAT_PROMOTE(round, round)
SM_HLSL_FLOAT_PROMOTE(frac, fract_impl)
SM_HLSL_FLOAT_PROMOTE(saturate, saturate_impl)
SM_HLSL_FLOAT_PROMOTE(rcp, rcp_impl)
SM_HLSL_FLOAT_PROMOTE(rsqrt, rsqrt_impl)
SM_HLSL_FLOAT_PROMOTE(log10, log10_impl)
SM_HLSL_FLOAT_PROMOTE(lerp, lerp_impl)
SM_HLSL_FLOAT_PROMOTE(atan2, atan2_impl)
SM_HLSL_FLOAT_PROMOTE(fmod, fmod_impl)
SM_HLSL_FLOAT_PROMOTE(ldexp, ldexp_impl)
#undef SM_HLSL_FLOAT_PROMOTE

}  // namespace hlsl
namespace detail {
// DXC classifies doubles after converting them to float, so a finite double
// that float cannot hold is infinite
template <int N, class T>
SHADER_MATH_INLINE auto classify_arg(const fvec<N, T, hlsl::lang_tag>& v) {
    if constexpr (std::is_same_v<T, double>)
        return fvec<N, float, hlsl::lang_tag>(v);
    else
        return v;
}
}  // namespace detail
namespace hlsl {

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
    requires(N >= 2 && !detail::is_int_elem_v<T>)
SHADER_MATH_INLINE detail::bvec<N, lang_tag> isnan(const vector<T, N>& v) {
    return detail::isnan(v);
}
template <class T, int N, int... Is>
    requires(sizeof...(Is) >= 2)
SHADER_MATH_INLINE auto isnan(const detail::swz<T, N, lang_tag, Is...>& s) {
    return detail::isnan(s);
}
template <class A>
    requires detail::FloatScalarCall<A>
SHADER_MATH_INLINE bool isnan(A a) {
    return detail::isnan(detail::lane1<detail::scalar_call_t<A>, lang_tag>(a))[0];
}
template <int N, class T>
    requires(N >= 2 && !detail::is_int_elem_v<T>)
SHADER_MATH_INLINE detail::bvec<N, lang_tag> isinf(const vector<T, N>& v) {
    return detail::isinf(detail::classify_arg(v));
}
template <class T, int N, int... Is>
    requires(sizeof...(Is) >= 2)
SHADER_MATH_INLINE auto isinf(const detail::swz<T, N, lang_tag, Is...>& s) {
    return detail::isinf(detail::classify_arg(detail::to_vec(s)));
}
template <class A>
    requires detail::FloatScalarCall<A>
SHADER_MATH_INLINE bool isinf(A a) {
    return detail::isinf(detail::classify_arg(detail::lane1<detail::scalar_call_t<A>, lang_tag>(a)))[0];
}
SHADER_MATH_INLINE float round(float a) {
    return detail::round_lane(a);
}
SHADER_MATH_INLINE float round(double a) {
    return detail::round_lane(static_cast<float>(a));
}
#if defined(SHADER_MATH_HAS_HALF)
SHADER_MATH_INLINE detail::half_t round(detail::half_t a) {
    return detail::round_lane(a);
}
#endif
template <class A>
    requires(detail::VecOf<A, lang_tag> && detail::GlslDoubleOrFloatVec<A>)
SHADER_MATH_INLINE auto round(const A& a) {
    return detail::round(a);
}
template <int N>
SHADER_MATH_INLINE bool all(const detail::bvec<N, lang_tag>& b) {
    return detail::all(b);
}
SHADER_MATH_INLINE bool all(bool b) {
    return b;
}
SHADER_MATH_INLINE bool any(bool b) {
    return b;
}
template <int N>
SHADER_MATH_INLINE bool any(const detail::bvec<N, lang_tag>& b) {
    return detail::any(b);
}
template <int R, int C>
SHADER_MATH_INLINE bool all(const matrix<bool, R, C>& b) {
    for (int r = 0; r < R; ++r)
        if (!all(b.row_[r])) return false;
    return true;
}
template <int R, int C>
SHADER_MATH_INLINE bool any(const matrix<bool, R, C>& b) {
    for (int r = 0; r < R; ++r)
        if (any(b.row_[r])) return true;
    return false;
}

// HLSL-only spellings (defined here, not in detail, so they never leak into
// glsl; the language tag makes ADL find them on hlsl vectors)
template <class... As>
    requires(detail::ArgsOf<lang_tag, As...> &&
             requires(const As&... as) { detail::lerp_impl(as...); })
SHADER_MATH_INLINE auto lerp(const As&... as) {
    return detail::lerp_impl(as...);
}
template <class A>
    requires(detail::VecOf<A, lang_tag> && detail::FloatVec<A>)
SHADER_MATH_INLINE auto saturate(const A& a) {
    return detail::saturate_impl(a);
}
template <class A>
    requires(detail::VecOf<A, lang_tag> && detail::NonDoubleFloatVec<A>)
SHADER_MATH_INLINE auto frac(const A& a) {
    return detail::fract_impl(a);
}
template <class A>
    requires(detail::VecOf<A, lang_tag> && detail::FloatVec<A>)
SHADER_MATH_INLINE auto rcp(const A& a) {
    return detail::rcp_impl(a);
}
template <class A>
    requires(detail::VecOf<A, lang_tag> && detail::NonDoubleFloatVec<A>)
SHADER_MATH_INLINE auto rsqrt(const A& a) {
    return detail::rsqrt_impl(a);
}
template <class A>
    requires(detail::VecOf<A, lang_tag> && detail::NonDoubleFloatVec<A>)
SHADER_MATH_INLINE auto log10(const A& a) {
    return detail::log10_impl(a);
}
template <class A, class B>
    requires(detail::ArgsOf<lang_tag, A, B> &&
             requires(const A& a, const B& b) { detail::ldexp_impl(a, b); })
SHADER_MATH_INLINE auto ldexp(const A& a, const B& b) {
    return detail::ldexp_impl(a, b);
}
template <class A, int N, class T>
    requires requires(const A& a, vector<T, N>& e) { detail::frexp_impl(a, e); }
SHADER_MATH_INLINE auto frexp(const A& a, vector<T, N>& e) {
    return detail::frexp_impl(a, e);
}
template <class A, int N, class U>
    requires(detail::VecOf<A, lang_tag> && (detail::DoubleVec<A> || detail::IntVec<A>) &&
             detail::vec_size_v<A> == N &&
             (std::is_same_v<U, float> || std::is_same_v<U, double>))
SHADER_MATH_INLINE vector<float, N> frexp(const A& a, vector<U, N>& e) {
    vector<float, N> fe;
    const vector<float, N> m = detail::frexp_impl(vector<float, N>(detail::to_vec(a)), fe);
    e = vector<U, N>(fe);
    return m;
}
template <class A, int N, class T>
    requires(detail::VecOf<A, lang_tag> && detail::NonDoubleFloatVec<A> &&
             std::is_same_v<detail::vec_t<A>, vector<T, N>>)
SHADER_MATH_INLINE vector<T, N> modf(const A& a, vector<T, N>& ip) {
    return detail::modf(a, ip);
}
template <class A, int N, class U>
    requires(detail::VecOf<A, lang_tag> && (detail::DoubleVec<A> || detail::IntVec<A>) &&
             detail::vec_size_v<A> == N &&
             (std::is_same_v<U, float> || std::is_same_v<U, double>))
SHADER_MATH_INLINE vector<float, N> modf(const A& a, vector<U, N>& ip) {
    vector<float, N> fip;
    const vector<float, N> fr = detail::modf(vector<float, N>(detail::to_vec(a)), fip);
    ip = vector<U, N>(fip);
    return fr;
}
// select(cond, a, b) (HLSL 2021): a where cond, else b; scalar a / b broadcast
template <int N, class A, class B>
    requires requires(const detail::bvec<N, lang_tag>& c, const A& a, const B& b) {
        detail::select_impl(c, a, b);
    }
SHADER_MATH_INLINE auto select(const detail::bvec<N, lang_tag>& c, const A& a, const B& b) {
    return detail::select_impl(c, a, b);
}
// dst(a, b) = (1, a.y * b.y, a.z, b.w): the distance vector of the
// fixed-function lighting model (float4 only, like HLSL)
template <class A, class B>
    requires(detail::SameVec<A, B> && detail::VecOf<A, lang_tag> && detail::vec_size_v<A> == 4)
SHADER_MATH_INLINE auto dst(const A& a0, const B& b0) {
    using T = detail::vec_elem_t<A>;
    const detail::vec_t<A> a = detail::to_vec(a0);
    const detail::vec_t<A> b = detail::to_vec(b0);
    return detail::vec_t<A>(T(1.0f), a[1] * b[1], a[2], b[3]);
}
// lit(n_dot_l, n_dot_h, m) = (1, diffuse, specular, 1): scalar inputs, like
// HLSL; specular is 0 when either dot product is negative
template <class S0, class S1, class S2>
    requires(std::is_arithmetic_v<S0> && std::is_arithmetic_v<S1> && std::is_arithmetic_v<S2>)
SHADER_MATH_INLINE float4 lit(S0 n_dot_l, S1 n_dot_h, S2 m) {
    const float l = static_cast<float>(n_dot_l);
    const float h = static_cast<float>(n_dot_h);
    const float diffuse = l < 0.0f ? 0.0f : l;
    const float specular = (l < 0.0f || h < 0.0f) ? 0.0f : std::pow(h, static_cast<float>(m));
    return float4(1.0f, diffuse, specular, 1.0f);
}
template <class A, class B>
    requires(detail::ArgsOf<lang_tag, A, B> &&
             requires(const A& y, const B& x) { detail::atan2_impl(y, x); })
SHADER_MATH_INLINE auto atan2(const A& y, const B& x) {
    return detail::atan2_impl(y, x);
}
template <class A, class B>
    requires(detail::ArgsOf<lang_tag, A, B> &&
             requires(const A& a, const B& b) { detail::fmod_impl(a, b); })
SHADER_MATH_INLINE auto fmod(const A& a, const B& b) {
    return detail::fmod_impl(a, b);
}
template <class A, class B, class C>
    requires(detail::ArgsOf<lang_tag, A, B, C> &&
             requires(const A& a, const B& b, const C& c) { detail::mad_impl(a, b, c); })
SHADER_MATH_INLINE auto mad(const A& a, const B& b, const C& c) {
    return detail::mad_impl(a, b, c);
}
// ... and on integers
template <class A, class B, class C>
    requires(detail::ArgsOf<lang_tag, A, B, C> && detail::IntVec<A> && detail::IntVec<B> &&
             detail::IntVec<C> && detail::vec_size_v<A> == detail::vec_size_v<B> &&
             detail::vec_size_v<A> == detail::vec_size_v<C>)
SHADER_MATH_INLINE auto mad(const A& a, const B& b, const C& c) {
    using M = detail::mixed3_t<A, B, C>;
    return M(detail::to_vec(a)) * M(detail::to_vec(b)) + M(detail::to_vec(c));
}
// fma(a, b, c): HLSL defines fma for double only (exact single rounding).
template <class A, class B, class C,
          int N = (detail::vec_size_v<A> > 0
                       ? detail::vec_size_v<A>
                       : (detail::vec_size_v<B> > 0 ? detail::vec_size_v<B>
                                                    : detail::vec_size_v<C>))>
    requires(N >= 2 && detail::ArgsOf<lang_tag, A, B, C> &&
             (detail::DoubleVec<A> || (!detail::VecLike<A> && detail::ScalarFor<A, double>)) &&
             (detail::DoubleVec<B> || (!detail::VecLike<B> && detail::ScalarFor<B, double>)) &&
             (detail::DoubleVec<C> || (!detail::VecLike<C> && detail::ScalarFor<C, double>)) &&
             (detail::vec_size_v<A> == 0 || detail::vec_size_v<A> == N) &&
             (detail::vec_size_v<B> == 0 || detail::vec_size_v<B> == N) &&
             (detail::vec_size_v<C> == 0 || detail::vec_size_v<C> == N))
SHADER_MATH_INLINE vector<double, N> fma(const A& a, const B& b, const C& c) {
    auto reg = [](const auto& x) {
        if constexpr (detail::VecLike<std::remove_cvref_t<decltype(x)>>)
            return detail::to_vec(x).q_;
        else
            return detail::dops::splat(static_cast<double>(x));
    };
    return vector<double, N>(detail::dops::fmadd(reg(a), reg(b), reg(c)));
}
template <class A, class B, class C>
    requires(detail::ScalarCall<A, B, C> &&
             std::is_same_v<detail::scalar_call_t<A, B, C>, double>)
SHADER_MATH_INLINE double fma(const A& a, const B& b, const C& c) {
    return std::fma(static_cast<double>(a), static_cast<double>(b), static_cast<double>(c));
}
// fvec / swz parameters for the same reason as detail::isnan (MSVC UCRT)
template <int N, class T>
    requires(N >= 2 && !detail::is_int_elem_v<T>)
SHADER_MATH_INLINE detail::bvec<N, lang_tag> isfinite(const vector<T, N>& v) {
    return detail::isfinite_impl(detail::classify_arg(v));
}
template <class T, int N, int... Is>
    requires(sizeof...(Is) >= 2 && !detail::is_int_elem_v<T>)
SHADER_MATH_INLINE auto isfinite(const detail::swz<T, N, lang_tag, Is...>& s) {
    return detail::isfinite_impl(detail::classify_arg(detail::to_vec(s)));
}
template <class A, int N, class T>
    requires requires(const A& a, vector<T, N>& s, vector<T, N>& c) {
        detail::sincos_impl(a, s, c);
    }
SHADER_MATH_INLINE void sincos(const A& a, vector<T, N>& s, vector<T, N>& c) {
    detail::sincos_impl(a, s, c);
}
template <class A, int N, class U>
    requires(detail::VecOf<A, lang_tag> && (detail::DoubleVec<A> || detail::IntVec<A>) &&
             detail::vec_size_v<A> == N &&
             (std::is_same_v<U, float> || std::is_same_v<U, double>))
SHADER_MATH_INLINE void sincos(const A& a, vector<U, N>& s, vector<U, N>& c) {
    vector<float, N> fs, fc;
    detail::sincos_impl(vector<float, N>(detail::to_vec(a)), fs, fc);
    s = vector<U, N>(fs);
    c = vector<U, N>(fc);
}

// isfinite on scalars (by value, see detail::isnan)
template <class A>
    requires detail::FloatScalarCall<A>
SHADER_MATH_INLINE bool isfinite(A a) {
    return isfinite(detail::lane1<detail::scalar_call_t<A>, lang_tag>(a))[0];
}

// all / any on numeric vectors, matrices and scalars: HLSL tests the
// components against zero (NaN counts as nonzero); GLSL takes bool vectors
// only, so these live here and not in detail
template <class A>
    requires detail::VecOf<A, lang_tag>
SHADER_MATH_INLINE bool all(const A& a) {
    return all(detail::bvec<detail::vec_size_v<A>, lang_tag>(a));
}
template <class A>
    requires detail::VecOf<A, lang_tag>
SHADER_MATH_INLINE bool any(const A& a) {
    return any(detail::bvec<detail::vec_size_v<A>, lang_tag>(a));
}
template <class A>
    requires detail::ScalarCall<A>
SHADER_MATH_INLINE bool all(A a) {
    using T = detail::scalar_call_t<A>;
    return static_cast<T>(a) != T(0.0f);
}
template <class A>
    requires detail::ScalarCall<A>
SHADER_MATH_INLINE bool any(A a) {
    return all(a);
}

// select(bool, a, b) with a vector operand: the condition applies to every
// component
template <class A, class B,
          int N = (detail::vec_size_v<A> > detail::vec_size_v<B> ? detail::vec_size_v<A>
                                                                  : detail::vec_size_v<B>)>
    requires(N >= 2 && requires(const detail::bvec<N, lang_tag>& c, const A& a, const B& b) {
        detail::select_impl(c, a, b);
    })
SHADER_MATH_INLINE auto select(bool c, const A& a, const B& b) {
    return detail::select_impl(detail::bvec<N, lang_tag>(c), a, b);
}

// scalar arguments (detail::ScalarCall): HLSL-only spellings
SHADER_MATH_SCALAR_FN3(lerp)
SHADER_MATH_SCALAR_FN1(saturate)
SHADER_MATH_SCALAR_FN1(frac)
SHADER_MATH_SCALAR_FN1(rcp)
SHADER_MATH_SCALAR_FN1(rsqrt)
SHADER_MATH_SCALAR_FN1(log10)
SHADER_MATH_SCALAR_FN2(atan2)
SHADER_MATH_SCALAR_FN2(fmod)
SHADER_MATH_SCALAR_FN2(ldexp)
SHADER_MATH_SCALAR_FN3(mad)
SHADER_MATH_INT_SCALAR_FNS
template <class A, class B, class C>
    requires detail::PlainInts<lang_tag, A, B, C>
SHADER_MATH_INLINE auto mad(const A& a, const B& b, const C& c) {
    // the widest type's unsigned arithmetic, which wraps
    using T = typename detail::common_elems<lang_tag, A, B, C>::type;
    using U = std::common_type_t<std::make_unsigned_t<T>, unsigned>;
    return static_cast<T>(static_cast<U>(static_cast<T>(a)) * static_cast<U>(static_cast<T>(b)) +
                          static_cast<U>(static_cast<T>(c)));
}
template <class A, class T>
    requires(detail::FloatScalarCall<A> && std::is_same_v<T, detail::scalar_call_t<A>> &&
             !std::is_same_v<T, double>)
SHADER_MATH_INLINE T modf(const A& a, T& ip) {
    return detail::modf_scalar(a, ip);
}
template <class A, class U>
    requires(!detail::VecLike<A> &&
             std::is_same_v<typename detail::scalar_value<std::remove_cvref_t<A>>::type, double> &&
             (std::is_same_v<U, float> || std::is_same_v<U, double>))
SHADER_MATH_INLINE float modf(const A& a, U& ip) {
    float fip = 0.0f;
    const float fr = detail::modf_scalar(static_cast<float>(static_cast<double>(a)), fip);
    ip = static_cast<U>(fip);
    return fr;
}
template <class A, class T>
    requires(detail::FloatScalarCall<A> && std::is_same_v<T, detail::scalar_call_t<A>> &&
             !std::is_same_v<T, double>)
SHADER_MATH_INLINE T frexp(const A& a, T& e) {
    vector<T, 2> ev;
    const T m = frexp(detail::lane1<T, lang_tag>(a), ev)[0];
    e = ev[0];
    return m;
}
template <class A, class U>
    requires(!detail::VecLike<A> &&
             std::is_same_v<typename detail::scalar_value<std::remove_cvref_t<A>>::type, double> &&
             (std::is_same_v<U, float> || std::is_same_v<U, double>))
SHADER_MATH_INLINE float frexp(const A& a, U& e) {
    float fe = 0.0f;
    const float m = frexp(static_cast<float>(static_cast<double>(a)), fe);
    e = static_cast<U>(fe);
    return m;
}
template <class A, class T>
    requires(detail::FloatScalarCall<A> && std::is_same_v<T, detail::scalar_call_t<A>> &&
             !std::is_same_v<T, double>)
SHADER_MATH_INLINE void sincos(const A& a, T& s, T& c) {
    vector<T, 2> sv, cv;
    sincos(detail::lane1<T, lang_tag>(a), sv, cv);
    s = sv[0];
    c = cv[0];
}
template <class A, class U>
    requires(!detail::VecLike<A> &&
             std::is_same_v<typename detail::scalar_value<std::remove_cvref_t<A>>::type, double> &&
             (std::is_same_v<U, float> || std::is_same_v<U, double>))
SHADER_MATH_INLINE void sincos(const A& a, U& s, U& c) {
    float fs = 0.0f, fc = 0.0f;
    sincos(static_cast<float>(static_cast<double>(a)), fs, fc);
    s = static_cast<U>(fs);
    c = static_cast<U>(fc);
}
template <class A, class B>
    requires detail::ScalarCall<A, B>
SHADER_MATH_INLINE auto select(bool c, const A& a, const B& b) {
    using T = detail::scalar_call_t<A, B>;
    return c ? static_cast<T>(a) : static_cast<T>(b);
}

// ---- component-wise matrix operators ----------------------------------------
// Same-shape matrices only; `float3x4 * float4x3` does not compile (use mul).
// A vector of the same component count (e.g. float1x3 + float3, float3 + float3x1)
// follows HLSL: the result takes the left operand's type.
#define SM_HLSL_MAT_BINOP(sym, fn)                                                       \
    template <int R, int C, class T>                                                     \
        requires(!std::is_same_v<T, bool>)                                               \
    SHADER_MATH_INLINE matrix<T, R, C> operator sym(const matrix<T, R, C>& a,            \
                                                    const matrix<T, R, C>& b) {          \
        matrix<T, R, C> o;                                                               \
        if constexpr (C == 1) {                                                          \
            for (int r = 0; r < R; ++r)                                                  \
                detail::hmat_row_out(                                                    \
                    o.row_[r], detail::hmat_row_in(a.row_[r]) sym detail::hmat_row_in(b.row_[r])); \
        } else {                                                                         \
            detail::regs_fill<R>(o.row_, [&](int r) {                                    \
                return detail::vops<T>::fn(a.row_[r].q_, b.row_[r].q_);                  \
            });                                                                          \
        }                                                                                \
        return o;                                                                        \
    }                                                                                    \
    template <int R, int C, class T, class S>                                            \
        requires(!std::is_same_v<T, bool> &&                                             \
                 detail::VecScalar<S, detail::hmat_row_op_t<C, T>>)                      \
    SHADER_MATH_INLINE matrix<T, R, C> operator sym(const matrix<T, R, C>& a, const S& s) { \
        matrix<T, R, C> o;                                                               \
        if constexpr (C == 1) {                                                          \
            for (int r = 0; r < R; ++r)                                                  \
                detail::hmat_row_out(o.row_[r], detail::hmat_row_in(a.row_[r]) sym s);   \
        } else {                                                                         \
            const auto sp = detail::vops<T>::splat(static_cast<T>(s));                   \
            detail::regs_fill<R>(o.row_,                                                 \
                                 [&](int r) { return detail::vops<T>::fn(a.row_[r].q_, sp); }); \
        }                                                                                \
        return o;                                                                        \
    }                                                                                    \
    template <int R, int C, class T, class S>                                            \
        requires(!std::is_same_v<T, bool> &&                                             \
                 detail::VecScalar<S, detail::hmat_row_op_t<C, T>>)                      \
    SHADER_MATH_INLINE matrix<T, R, C> operator sym(const S& s, const matrix<T, R, C>& b) { \
        matrix<T, R, C> o;                                                               \
        if constexpr (C == 1) {                                                          \
            for (int r = 0; r < R; ++r)                                                  \
                detail::hmat_row_out(o.row_[r], s sym detail::hmat_row_in(b.row_[r]));   \
        } else {                                                                         \
            const auto sp = detail::vops<T>::splat(static_cast<T>(s));                   \
            detail::regs_fill<R>(o.row_,                                                 \
                                 [&](int r) { return detail::vops<T>::fn(sp, b.row_[r].q_); }); \
        }                                                                                \
        return o;                                                                        \
    }                                                                                    \
    template <int R, int C, class T, class V>                                            \
        requires(!std::is_same_v<T, bool> && R * C >= 2 && R * C <= 4 &&                 \
                 detail::VecOf<V, lang_tag> && detail::vec_size_v<V> == R * C &&         \
                 std::is_same_v<detail::vec_elem_t<V>, T>)                               \
    SHADER_MATH_INLINE matrix<T, R, C> operator sym(const matrix<T, R, C>& a, const V& b) { \
        return a sym matrix<T, R, C>(detail::to_vec(b));                                 \
    }                                                                                    \
    template <int R, int C, class T, class V>                                            \
        requires(!std::is_same_v<T, bool> && R * C >= 2 && R * C <= 4 &&                 \
                 detail::VecOf<V, lang_tag> && detail::vec_size_v<V> == R * C &&         \
                 std::is_same_v<detail::vec_elem_t<V>, T>)                               \
    SHADER_MATH_INLINE auto operator sym(const V& a, const matrix<T, R, C>& b) {         \
        return detail::to_vec(a) sym vector<T, R * C>(b);                                 \
    }

SM_HLSL_MAT_BINOP(+, add)
SM_HLSL_MAT_BINOP(-, sub)
SM_HLSL_MAT_BINOP(*, mul)  // Hadamard, NOT the matrix product
SM_HLSL_MAT_BINOP(/, div)
#undef SM_HLSL_MAT_BINOP

template <int R, int C, class T>
    requires(!std::is_same_v<T, bool>)
SHADER_MATH_INLINE matrix<T, R, C> operator-(const matrix<T, R, C>& a) {
    matrix<T, R, C> o;
    if constexpr (C == 1) {
        for (int r = 0; r < R; ++r)
            detail::hmat_row_out(o.row_[r], -detail::hmat_row_in(a.row_[r]));
    } else {
        detail::regs_fill<R>(o.row_, [&](int r) { return detail::vops<T>::neg(a.row_[r].q_); });
    }
    return o;
}
template <int R, int C, class T>
SHADER_MATH_INLINE matrix<T, R, C> operator+(const matrix<T, R, C>& a) {
    return a;
}
template <int R, int C, class T>
    requires(!std::is_same_v<T, bool>)
SHADER_MATH_INLINE matrix<T, R, C>& operator++(matrix<T, R, C>& a) {
    a = a + T(1.0f);
    return a;
}
template <int R, int C, class T>
    requires(!std::is_same_v<T, bool>)
SHADER_MATH_INLINE matrix<T, R, C>& operator--(matrix<T, R, C>& a) {
    a = a - T(1.0f);
    return a;
}
template <int R, int C, class T>
    requires(!std::is_same_v<T, bool>)
SHADER_MATH_INLINE matrix<T, R, C> operator++(matrix<T, R, C>& a, int) {
    const matrix<T, R, C> old = a;
    a = a + T(1.0f);
    return old;
}
template <int R, int C, class T>
    requires(!std::is_same_v<T, bool>)
SHADER_MATH_INLINE matrix<T, R, C> operator--(matrix<T, R, C>& a, int) {
    const matrix<T, R, C> old = a;
    a = a - T(1.0f);
    return old;
}

#define SM_HLSL_MAT_COMPOUND(sym)                                                        \
    template <int R, int C, class T>                                                     \
        requires(!std::is_same_v<T, bool>)                                               \
    SHADER_MATH_INLINE matrix<T, R, C>& operator sym##=(matrix<T, R, C>& a,              \
                                                        const matrix<T, R, C>& b) {      \
        a = a sym b;                                                                     \
        return a;                                                                        \
    }                                                                                    \
    template <int R, int C, class T, class S>                                            \
        requires(!std::is_same_v<T, bool> &&                                             \
                 detail::VecScalar<S, detail::hmat_row_op_t<C, T>>)                      \
    SHADER_MATH_INLINE matrix<T, R, C>& operator sym##=(matrix<T, R, C>& a, const S& s) { \
        a = a sym s;                                                                     \
        return a;                                                                        \
    }                                                                                    \
    template <int R, int C, class T, class V>                                            \
        requires(!std::is_same_v<T, bool> && R * C >= 2 && R * C <= 4 &&                 \
                 detail::VecOf<V, lang_tag> && detail::vec_size_v<V> == R * C &&         \
                 std::is_same_v<detail::vec_elem_t<V>, T>)                               \
    SHADER_MATH_INLINE matrix<T, R, C>& operator sym##=(matrix<T, R, C>& a, const V& b) { \
        a = a sym b;                                                                     \
        return a;                                                                        \
    }                                                                                    \
    template <int N, int R, int C, class T>                                              \
        requires(!std::is_same_v<T, bool> && N >= 2 && R * C == N)                       \
    SHADER_MATH_INLINE vector<T, N>& operator sym##=(vector<T, N>& a,                    \
                                                     const matrix<T, R, C>& b) {         \
        a = a sym b;                                                                     \
        return a;                                                                        \
    }

SM_HLSL_MAT_COMPOUND(+)
SM_HLSL_MAT_COMPOUND(-)
SM_HLSL_MAT_COMPOUND(*)
SM_HLSL_MAT_COMPOUND(/)
#undef SM_HLSL_MAT_COMPOUND

// ---- integer matrices: bitwise operators and shifts, row by row -------------
#define SM_HLSL_IMAT_BINOP(sym)                                                          \
    template <int R, int C, class T, class B>                                            \
        requires(detail::is_int_elem_v<T> &&                                             \
                 (std::is_same_v<B, matrix<T, R, C>> || detail::is_int_scalar_v<B>))      \
    SHADER_MATH_INLINE auto operator sym(const matrix<T, R, C>& a, const B& b) {         \
        if constexpr (std::is_same_v<B, matrix<T, R, C>>) {                              \
            matrix<T, R, C> o;                                                           \
            for (int r = 0; r < R; ++r)                                                  \
                detail::hmat_row_out(                                                    \
                    o.row_[r], detail::hmat_row_in(a.row_[r]) sym detail::hmat_row_in(b.row_[r])); \
            return o;                                                                    \
        } else {                                                                         \
            detail::hmat_of_rows<R, C, decltype(detail::hmat_row_in(a.row_[0]) sym b)> o; \
            for (int r = 0; r < R; ++r)                                                  \
                detail::hmat_row_out(o.row_[r], detail::hmat_row_in(a.row_[r]) sym b);   \
            return o;                                                                    \
        }                                                                                \
    }                                                                                    \
    template <int R, int C, class T, class B>                                            \
        requires(detail::is_int_elem_v<T> && requires(const matrix<T, R, C>& a, const B& b) { \
            { a sym b } -> std::convertible_to<matrix<T, R, C>>;                         \
        })                                                                               \
    SHADER_MATH_INLINE matrix<T, R, C>& operator sym##=(matrix<T, R, C>& a, const B& b) { \
        a = a sym b;                                                                     \
        return a;                                                                        \
    }
SM_HLSL_IMAT_BINOP(&)
SM_HLSL_IMAT_BINOP(|)
SM_HLSL_IMAT_BINOP(^)
SM_HLSL_IMAT_BINOP(<<)
SM_HLSL_IMAT_BINOP(>>)
#undef SM_HLSL_IMAT_BINOP
template <int R, int C, class T>
    requires detail::is_int_elem_v<T>
SHADER_MATH_INLINE matrix<T, R, C> operator~(const matrix<T, R, C>& a) {
    matrix<T, R, C> o;
    for (int r = 0; r < R; ++r) detail::hmat_row_out(o.row_[r], ~detail::hmat_row_in(a.row_[r]));
    return o;
}

// ---- mixed int / uint / float matrices: the common type, as for vectors -----
// (int3x3 + float3x3 is a float3x3, an int matrix with a floating-point
// scalar computes in float); compound assignment converts back implicitly
#define SM_HLSL_MIXED_MAT_BINOP(sym)                                                     \
    template <int R, int C, class T, class U>                                            \
        requires(!std::is_same_v<T, bool> && !std::is_same_v<U, bool> &&                 \
                 detail::MixedElems<T, U, lang_tag>)                                     \
    SHADER_MATH_INLINE auto operator sym(const matrix<T, R, C>& a, const matrix<U, R, C>& b) { \
        using E = detail::common_elem_t<T, U, lang_tag>;                                 \
        return matrix<E, R, C>(a) sym matrix<E, R, C>(b);                                \
    }                                                                                    \
    template <int R, int C, class T, class S>                                            \
        requires detail::FloatingScalar<detail::hmat_row_op_t<C, T>, S>                  \
    SHADER_MATH_INLINE auto operator sym(const matrix<T, R, C>& a, const S& s) {         \
        using E = detail::float_scalar_t<detail::hmat_row_op_t<C, T>, S>;                \
        return matrix<E, R, C>(a) sym static_cast<E>(s);                                 \
    }                                                                                    \
    template <int R, int C, class T, class S>                                            \
        requires detail::FloatingScalar<detail::hmat_row_op_t<C, T>, S>                  \
    SHADER_MATH_INLINE auto operator sym(const S& s, const matrix<T, R, C>& b) {         \
        using E = detail::float_scalar_t<detail::hmat_row_op_t<C, T>, S>;                \
        return static_cast<E>(s) sym matrix<E, R, C>(b);                                 \
    }                                                                                    \
    template <int R, int C, class T, class S>                                            \
        requires(!std::is_same_v<T, bool> &&                                             \
                 detail::PromotingScalar<S, detail::hmat_row_op_t<C, T>>)                \
    SHADER_MATH_INLINE auto operator sym(const matrix<T, R, C>& a, const S& s) {         \
        using E = detail::int_scalar_op_t<detail::hmat_row_op_t<C, T>, S>;               \
        return matrix<E, R, C>(a) sym static_cast<E>(s);                                 \
    }                                                                                    \
    template <int R, int C, class T, class S>                                            \
        requires(!std::is_same_v<T, bool> &&                                             \
                 detail::PromotingScalar<S, detail::hmat_row_op_t<C, T>>)                \
    SHADER_MATH_INLINE auto operator sym(const S& s, const matrix<T, R, C>& b) {         \
        using E = detail::int_scalar_op_t<detail::hmat_row_op_t<C, T>, S>;               \
        return static_cast<E>(s) sym matrix<E, R, C>(b);                                 \
    }                                                                                    \
    template <int R, int C, class T, class B>                                            \
        requires(!std::is_same_v<T, bool> &&                                             \
                 (detail::FloatingScalar<detail::hmat_row_op_t<C, T>, B> ||              \
                  detail::PromotingScalar<B, detail::hmat_row_op_t<C, T>> ||             \
                  requires { requires detail::MixedElems<T, typename B::elem_t, lang_tag>; }) && \
                 requires(const matrix<T, R, C>& a, const B& b) {                        \
                     { a sym b } -> std::convertible_to<matrix<T, R, C>>;                \
                 })                                                                      \
    SHADER_MATH_INLINE matrix<T, R, C>& operator sym##=(matrix<T, R, C>& a, const B& b) { \
        a = a sym b;                                                                     \
        return a;                                                                        \
    }
SM_HLSL_MIXED_MAT_BINOP(+)
SM_HLSL_MIXED_MAT_BINOP(-)
SM_HLSL_MIXED_MAT_BINOP(*)
SM_HLSL_MIXED_MAT_BINOP(/)
#undef SM_HLSL_MIXED_MAT_BINOP

// ---- % on float vectors / matrices: fmod (trunc-based, sign of x) ----------
// HLSL defines % for floats; GLSL does not (its mod() is floor-based).
template <class A, class B>
    requires(detail::ArgsOf<lang_tag, A, B> &&
             requires(const A& a, const B& b) { detail::fmod_impl(a, b); })
SHADER_MATH_INLINE auto operator%(const A& a, const B& b) {
    return detail::fmod_impl(a, b);
}
template <class A, class B>
    requires(detail::MixedVec<A, B> && detail::VecOf<A, lang_tag> &&
             detail::NonDoubleFloatVec<detail::mixed_t<A, B>> &&
             !requires(const A& a, const B& b) { detail::fmod_impl(a, b); })
SHADER_MATH_INLINE auto operator%(const A& a, const B& b) {
    using M = detail::mixed_t<A, B>;
    return detail::fmod_impl(M(detail::to_vec(a)), M(detail::to_vec(b)));
}
// matrices: row by row (fmod on float rows, the truncating % on int rows;
// rejected for double, matching HLSL)
template <int R, int C, class T>
    requires(!std::is_same_v<T, bool> && !std::is_same_v<T, double>)
SHADER_MATH_INLINE matrix<T, R, C> operator%(const matrix<T, R, C>& a, const matrix<T, R, C>& b) {
    matrix<T, R, C> o;
    for (int r = 0; r < R; ++r)
        detail::hmat_row_out(o.row_[r],
                             detail::hmat_row_in(a.row_[r]) % detail::hmat_row_in(b.row_[r]));
    return o;
}
template <int R, int C, class T, class S>
    requires(!std::is_same_v<T, bool> && !std::is_same_v<T, double> && detail::AnyScalarOf<S, detail::hmat_row_op_t<C, T>>)
SHADER_MATH_INLINE auto operator%(const matrix<T, R, C>& a, const S& s) {
    detail::hmat_of_rows<R, C, decltype(detail::hmat_row_in(a.row_[0]) % s)> o;
    for (int r = 0; r < R; ++r) detail::hmat_row_out(o.row_[r], detail::hmat_row_in(a.row_[r]) % s);
    return o;
}
template <int N, class T, class B>
    requires(!detail::is_int_elem_v<T> && requires(const vector<T, N>& a, const B& b) {
        { a % b } -> std::same_as<vector<T, N>>;
    })
SHADER_MATH_INLINE vector<T, N>& operator%=(vector<T, N>& a, const B& b) {
    a = a % b;
    return a;
}
template <int R, int C, class T, class B>
    requires(!std::is_same_v<T, bool> && !std::is_same_v<T, double> &&
             requires(const matrix<T, R, C>& a, const B& b) {
                 { a % b } -> std::convertible_to<matrix<T, R, C>>;
             })
SHADER_MATH_INLINE matrix<T, R, C>& operator%=(matrix<T, R, C>& a, const B& b) {
    a = a % b;
    return a;
}

// operands of different widths: the longer one is truncated, as for + - * /
#define SM_HLSL_TRUNC_BINOP(sym)                                                         \
    template <class A, class B>                                                          \
        requires(detail::TruncVec<A, B> &&                                               \
                 requires(const detail::vec_t<A, detail::min_size_v<A, B>>& x,           \
                          const detail::vec_t<B, detail::min_size_v<A, B>>& y) { x sym y; }) \
    SHADER_MATH_INLINE auto operator sym(const A& a, const B& b) {                       \
        constexpr int M = detail::min_size_v<A, B>;                                      \
        return detail::cut_vec<M>(a) sym detail::cut_vec<M>(b);                          \
    }
SM_HLSL_TRUNC_BINOP(%)

// ---- comparisons: per-component results (HLSL semantics) --------------------
// `if (a == b)` does not compile (bvec has no bool conversion); use all()/any().
#define SM_HLSL_VEC_CMP(sym, fn)                                                         \
    template <class A, class B>                                                          \
        requires(detail::SameVec<A, B> && detail::VecOf<A, lang_tag>)                    \
    SHADER_MATH_INLINE auto operator sym(const A& a, const B& b) {                       \
        constexpr int n = detail::vec_size_v<A>;                                         \
        using T = detail::vec_elem_t<A>;                                                 \
        return detail::bvec<n, lang_tag>(                                                \
            detail::vops<T>::fn(detail::to_vec(a).q_, detail::to_vec(b).q_));            \
    }                                                                                    \
    template <class A, class S>                                                          \
        requires(detail::VecOf<A, lang_tag> && detail::VecScalar<S, A>)                  \
    SHADER_MATH_INLINE auto operator sym(const A& a, const S& s) {                       \
        constexpr int n = detail::vec_size_v<A>;                                         \
        using T = detail::vec_elem_t<A>;                                                 \
        return detail::bvec<n, lang_tag>(                                                \
            detail::vops<T>::fn(detail::to_vec(a).q_, detail::vops<T>::splat(static_cast<T>(s)))); \
    }                                                                                    \
    template <class B, class S>                                                          \
        requires(detail::VecOf<B, lang_tag> && detail::VecScalar<S, B>)                  \
    SHADER_MATH_INLINE auto operator sym(const S& s, const B& b) {                       \
        constexpr int n = detail::vec_size_v<B>;                                         \
        using T = detail::vec_elem_t<B>;                                                 \
        return detail::bvec<n, lang_tag>(                                                \
            detail::vops<T>::fn(detail::vops<T>::splat(static_cast<T>(s)), detail::to_vec(b).q_)); \
    }                                                                                    \
    template <class A, class B>                                                          \
        requires(detail::MixedVec<A, B> && detail::VecOf<A, lang_tag>)                   \
    SHADER_MATH_INLINE auto operator sym(const A& a, const B& b) {                       \
        using M = detail::mixed_t<A, B>;                                                 \
        return M(detail::to_vec(a)) sym M(detail::to_vec(b));                            \
    }                                                                                    \
    template <class A, class S>                                                          \
        requires(detail::VecOf<A, lang_tag> && detail::FloatingScalar<A, S>)             \
    SHADER_MATH_INLINE auto operator sym(const A& a, const S& s) {                       \
        return detail::float_scalar_vec_t<A, S>(detail::to_vec(a))                       \
            sym static_cast<detail::float_scalar_t<A, S>>(s);                            \
    }                                                                                    \
    template <class B, class S>                                                          \
        requires(detail::VecOf<B, lang_tag> && detail::FloatingScalar<B, S>)             \
    SHADER_MATH_INLINE auto operator sym(const S& s, const B& b) {                       \
        return static_cast<detail::float_scalar_t<B, S>>(s)                              \
            sym detail::float_scalar_vec_t<B, S>(detail::to_vec(b));                     \
    }                                                                                    \
    template <class A, class S>                                                          \
        requires(detail::VecOf<A, lang_tag> && detail::PromotingScalar<S, A>)            \
    SHADER_MATH_INLINE auto operator sym(const A& a, const S& s) {                       \
        using R = detail::int_scalar_op_t<A, S>;                                         \
        return detail::hvec<detail::vec_size_v<A>, R>(detail::to_vec(a)) sym static_cast<R>(s); \
    }                                                                                    \
    template <class B, class S>                                                          \
        requires(detail::VecOf<B, lang_tag> && detail::PromotingScalar<S, B>)            \
    SHADER_MATH_INLINE auto operator sym(const S& s, const B& b) {                       \
        using R = detail::int_scalar_op_t<B, S>;                                         \
        return static_cast<R>(s) sym detail::hvec<detail::vec_size_v<B>, R>(detail::to_vec(b)); \
    }                                                                                    \
    template <int R, int C, class T, class S>                                            \
        requires(!std::is_same_v<T, bool> && detail::AnyScalarOf<S, detail::hmat_row_op_t<C, T>>)                    \
    SHADER_MATH_INLINE matrix<bool, R, C> operator sym(const matrix<T, R, C>& a, const S& s) { \
        matrix<bool, R, C> o;                                                            \
        for (int r = 0; r < R; ++r)                                                      \
            detail::hmat_brow_out<C>(o.row_[r], detail::hmat_row_in(a.row_[r]) sym s);   \
        return o;                                                                        \
    }                                                                                    \
    template <int R, int C, class T, class S>                                            \
        requires(!std::is_same_v<T, bool> && detail::AnyScalarOf<S, detail::hmat_row_op_t<C, T>>)                    \
    SHADER_MATH_INLINE matrix<bool, R, C> operator sym(const S& s, const matrix<T, R, C>& b) { \
        matrix<bool, R, C> o;                                                            \
        for (int r = 0; r < R; ++r)                                                      \
            detail::hmat_brow_out<C>(o.row_[r], s sym detail::hmat_row_in(b.row_[r]));   \
        return o;                                                                        \
    }                                                                                    \
    template <int R, int C, class T>                                                     \
        requires(!std::is_same_v<T, bool>)                                               \
    SHADER_MATH_INLINE matrix<bool, R, C> operator sym(const matrix<T, R, C>& a,         \
                                                       const matrix<T, R, C>& b) {       \
        matrix<bool, R, C> o;                                                            \
        for (int r = 0; r < R; ++r)                                                      \
            detail::hmat_brow_out<C>(                                                    \
                o.row_[r], detail::hmat_row_in(a.row_[r]) sym detail::hmat_row_in(b.row_[r])); \
        return o;                                                                        \
    }                                                                                    \
    template <int R, int C, class T, class U>                                            \
        requires(!std::is_same_v<T, bool> && !std::is_same_v<U, bool> &&                 \
                 detail::MixedElems<T, U, lang_tag>)                                     \
    SHADER_MATH_INLINE matrix<bool, R, C> operator sym(const matrix<T, R, C>& a,         \
                                                       const matrix<U, R, C>& b) {       \
        using E = detail::common_elem_t<T, U, lang_tag>;                                 \
        return matrix<E, R, C>(a) sym matrix<E, R, C>(b);                                \
    }                                                                                    \
    template <int R, int C, class T, class V>                                            \
        requires(!std::is_same_v<T, bool> && R * C >= 2 && R * C <= 4 &&                 \
                 detail::VecOf<V, lang_tag> && detail::vec_size_v<V> == R * C &&         \
                 std::is_same_v<detail::vec_elem_t<V>, T>)                               \
    SHADER_MATH_INLINE matrix<bool, R, C> operator sym(const matrix<T, R, C>& a,         \
                                                       const V& b) {                     \
        return a sym matrix<T, R, C>(detail::to_vec(b));                                 \
    }                                                                                    \
    template <int R, int C, class T, class V>                                            \
        requires(!std::is_same_v<T, bool> && R * C >= 2 && R * C <= 4 &&                 \
                 detail::VecOf<V, lang_tag> && detail::vec_size_v<V> == R * C &&         \
                 std::is_same_v<detail::vec_elem_t<V>, T>)                               \
    SHADER_MATH_INLINE auto operator sym(const V& a, const matrix<T, R, C>& b) {         \
        return detail::to_vec(a) sym vector<T, R * C>(b);                                 \
    }

SM_HLSL_VEC_CMP(==, cmp_eq)
SM_HLSL_VEC_CMP(!=, cmp_ne)
SM_HLSL_VEC_CMP(<, cmp_lt)
SM_HLSL_VEC_CMP(<=, cmp_le)
SM_HLSL_VEC_CMP(>, cmp_gt)
SM_HLSL_VEC_CMP(>=, cmp_ge)
#undef SM_HLSL_VEC_CMP
SM_HLSL_TRUNC_BINOP(==)
SM_HLSL_TRUNC_BINOP(!=)
SM_HLSL_TRUNC_BINOP(<)
SM_HLSL_TRUNC_BINOP(<=)
SM_HLSL_TRUNC_BINOP(>)
SM_HLSL_TRUNC_BINOP(>=)
#undef SM_HLSL_TRUNC_BINOP

// bool-vector and bool-matrix logic (HLSL): !, ==, != are per-component
template <int N>
SHADER_MATH_INLINE detail::bvec<N, lang_tag> operator!(const detail::bvec<N, lang_tag>& a) {
    return detail::bvec<N, lang_tag>(detail::ops::m_not(a.m_));
}
template <int N>
SHADER_MATH_INLINE detail::bvec<N, lang_tag> operator==(const detail::bvec<N, lang_tag>& a,
                                                        const detail::bvec<N, lang_tag>& b) {
    return detail::bvec<N, lang_tag>(detail::ops::m_not(detail::ops::m_xor(a.m_, b.m_)));
}
template <int N>
SHADER_MATH_INLINE detail::bvec<N, lang_tag> operator!=(const detail::bvec<N, lang_tag>& a,
                                                        const detail::bvec<N, lang_tag>& b) {
    return detail::bvec<N, lang_tag>(detail::ops::m_xor(a.m_, b.m_));
}
template <int R, int C>
SHADER_MATH_INLINE matrix<bool, R, C> operator!(const matrix<bool, R, C>& a) {
    matrix<bool, R, C> o;
    for (int r = 0; r < R; ++r) {
        if constexpr (C == 1)
            o.row_[r] = vector<bool, 1>(!static_cast<bool>(a.row_[r]));
        else
            o.row_[r] = !a.row_[r];
    }
    return o;
}
template <int R, int C>
SHADER_MATH_INLINE matrix<bool, R, C> operator==(const matrix<bool, R, C>& a,
                                                 const matrix<bool, R, C>& b) {
    matrix<bool, R, C> o;
    for (int r = 0; r < R; ++r) {
        if constexpr (C == 1)
            o.row_[r] = vector<bool, 1>(static_cast<bool>(a.row_[r]) == static_cast<bool>(b.row_[r]));
        else
            o.row_[r] = (a.row_[r] == b.row_[r]);
    }
    return o;
}
template <int R, int C>
SHADER_MATH_INLINE matrix<bool, R, C> operator!=(const matrix<bool, R, C>& a,
                                                 const matrix<bool, R, C>& b) {
    matrix<bool, R, C> o;
    for (int r = 0; r < R; ++r) {
        if constexpr (C == 1)
            o.row_[r] = vector<bool, 1>(static_cast<bool>(a.row_[r]) != static_cast<bool>(b.row_[r]));
        else
            o.row_[r] = (a.row_[r] != b.row_[r]);
    }
    return o;
}

// ! on numeric vectors: true where the component is zero
template <class A>
    requires detail::VecOf<A, lang_tag>
SHADER_MATH_INLINE auto operator!(const A& a) {
    using T = detail::vec_elem_t<A>;
    return detail::bvec<detail::vec_size_v<A>, lang_tag>(
        detail::vops<T>::cmp_eq(detail::to_vec(a).q_, detail::vops<T>::zero()));
}

// scalar << vector / scalar >> vector (HLSL; GLSL needs a vector on the left)
template <class S, class B>
    requires(detail::VecOf<B, lang_tag> && detail::IntVec<B> && detail::is_int_scalar_v<S>)
SHADER_MATH_INLINE auto operator<<(const S& s, const B& n) {
    using T = detail::vec_elem_t<B>;
    return detail::vec_t<B>(static_cast<T>(s)) << n;
}
template <class S, class B>
    requires(detail::VecOf<B, lang_tag> && detail::IntVec<B> && detail::is_int_scalar_v<S>)
SHADER_MATH_INLINE auto operator>>(const S& s, const B& n) {
    using T = detail::vec_elem_t<B>;
    return detail::vec_t<B>(static_cast<T>(s)) >> n;
}

// dot on int / uint vectors (the float dot is the shared one)
template <class A, class B>
    requires(detail::VecOf<A, lang_tag> && detail::SameVec<A, B> && detail::IntVec<A>)
SHADER_MATH_INLINE auto dot(const A& a, const B& b) {
    return detail::idot(a, b);
}

// asint / asuint / asfloat: the same bits as another 32-bit type (float,
// int, uint vectors and scalars)
#define SM_HLSL_BITCAST(name, U)                                                         \
    template <class A>                                                                   \
        requires(detail::VecOf<A, lang_tag> &&                                           \
                 requires(const A& a) { detail::bitcast_vec<U>(a); })                    \
    SHADER_MATH_INLINE auto name(const A& a) {                                           \
        return detail::bitcast_vec<U>(a);                                                \
    }                                                                                    \
    template <class S>                                                                   \
        requires(!detail::VecLike<S> && detail::is_bits32_scalar_v<S>)                   \
    SHADER_MATH_INLINE U name(const S& s) {                                              \
        return detail::bitcast_scalar<U>(s);                                             \
    }
SM_HLSL_BITCAST(asint, int)
SM_HLSL_BITCAST(asuint, uint)
SM_HLSL_BITCAST(asfloat, float)
#undef SM_HLSL_BITCAST

// asdouble(lo, hi) and 3-arg asuint(d, out lo, out hi): reinterpret a 64-bit
// double as low and high 32-bit halves (uint or int, scalar or vector).
template <class Lo, class Hi>
    requires(detail::is_int32_scalar_v<Lo> && detail::is_int32_scalar_v<Hi>)
SHADER_MATH_INLINE double asdouble(const Lo& lo, const Hi& hi) {
    const std::uint64_t bits =
        static_cast<std::uint64_t>(static_cast<uint>(lo)) |
        (static_cast<std::uint64_t>(static_cast<uint>(hi)) << 32);
    return detail::bitcast_lane<double>(bits);
}
template <class Lo, class Hi>
    requires(detail::VecOf<Lo, lang_tag> && detail::VecOf<Hi, lang_tag> &&
             detail::Int32Vec<Lo> && detail::Int32Vec<Hi> &&
             detail::vec_size_v<Lo> == detail::vec_size_v<Hi>)
SHADER_MATH_INLINE auto asdouble(const Lo& lo0, const Hi& hi0) {
    constexpr int n = detail::vec_size_v<Lo>;
    const auto lo = detail::to_vec(lo0);
    const auto hi = detail::to_vec(hi0);
    double out[4] = {0.0, 0.0, 0.0, 0.0};
    for (int i = 0; i < n; ++i)
        out[i] = asdouble(static_cast<uint>(lo[i]), static_cast<uint>(hi[i]));
    return vector<double, n>(detail::dops::load4(out));
}
template <class D, class U>
    requires(!detail::VecLike<D> &&
             std::is_same_v<typename detail::scalar_value<std::remove_cvref_t<D>>::type, double> &&
             detail::is_int32_elem_v<U>)
SHADER_MATH_INLINE void asuint(const D& d0, U& lo, U& hi) {
    const std::uint64_t bits = detail::bitcast_lane<std::uint64_t>(static_cast<double>(d0));
    lo = static_cast<U>(static_cast<uint>(bits));
    hi = static_cast<U>(static_cast<uint>(bits >> 32));
}
template <class D, class U>
    requires(!detail::VecLike<D> &&
             std::is_same_v<typename detail::scalar_value<std::remove_cvref_t<D>>::type, double> &&
             detail::is_int32_elem_v<U>)
SHADER_MATH_INLINE void asuint(const D& d0, vector<U, 1>& lo, vector<U, 1>& hi) {
    U l = U(0), h = U(0);
    asuint(d0, l, h);
    lo = vector<U, 1>(l);
    hi = vector<U, 1>(h);
}
template <class D, int N, class U>
    requires(N >= 2 && detail::VecOf<D, lang_tag> &&
             std::is_same_v<detail::vec_elem_t<D>, double> && detail::vec_size_v<D> == N &&
             detail::is_int32_elem_v<U>)
SHADER_MATH_INLINE void asuint(const D& d0, vector<U, N>& lo, vector<U, N>& hi) {
    const auto d = detail::to_vec(d0);
    U l[4] = {U(0), U(0), U(0), U(0)};
    U h[4] = {U(0), U(0), U(0), U(0)};
    for (int i = 0; i < N; ++i) {
        const std::uint64_t bits = detail::bitcast_lane<std::uint64_t>(d[i]);
        l[i] = static_cast<U>(static_cast<uint>(bits));
        h[i] = static_cast<U>(static_cast<uint>(bits >> 32));
    }
    lo = vector<U, N>(detail::vops<U>::load4(l));
    hi = vector<U, N>(detail::vops<U>::load4(h));
}

// asint16 / asuint16 / asfloat16: the same bits as another 16-bit type
// (int16_t, uint16_t, half vectors and scalars)
#define SM_HLSL_BITCAST16(name, U)                                                       \
    template <class A>                                                                   \
        requires(detail::VecOf<A, lang_tag> && detail::is_bits16_v<detail::vec_elem_t<A>>) \
    SHADER_MATH_INLINE auto name(const A& a) {                                           \
        return detail::map_int_lanes<U>(a, [](auto x) { return detail::bitcast_lane<U>(x); }); \
    }                                                                                    \
    template <class S>                                                                   \
        requires(!detail::VecLike<S> &&                                                  \
                 detail::is_bits16_v<typename detail::scalar_value<std::remove_cvref_t<S>>::type>) \
    SHADER_MATH_INLINE U name(const S& s) {                                              \
        return detail::bitcast_lane<U>(                                                  \
            static_cast<typename detail::scalar_value<std::remove_cvref_t<S>>::type>(s)); \
    }
SM_HLSL_BITCAST16(asint16, int16_t)
SM_HLSL_BITCAST16(asuint16, uint16_t)
#if defined(SHADER_MATH_HAS_HALF)
SM_HLSL_BITCAST16(asfloat16, detail::half_t)
#endif
#undef SM_HLSL_BITCAST16

// countbits / firstbithigh / firstbitlow / reversebits on integer vectors and
// scalars of 16, 32 and 64 bits (a float or half argument converts to int, as
// in HLSL). countbits / firstbithigh / firstbitlow give uint; firstbithigh on
// a signed integer is the highest bit that differs from the sign bit, and
// both give 0xFFFFFFFF where there is no such bit. reversebits keeps the
// integer type.
#define SM_HLSL_BITFN(name, fn)                                                          \
    template <class A>                                                                   \
        requires detail::VecOf<A, lang_tag>                                              \
    SHADER_MATH_INLINE auto name(const A& a) {                                           \
        return detail::map_int_lanes<uint>(detail::bits_vec(a), detail::fn{});           \
    }                                                                                    \
    template <class S>                                                                   \
        requires detail::is_bits_scalar_v<S>                                             \
    SHADER_MATH_INLINE uint name(const S& s) {                                           \
        return detail::fn{}(detail::bits_scalar(s));                                     \
    }
SM_HLSL_BITFN(countbits, popcount_fn)
SM_HLSL_BITFN(firstbithigh, high_fn)
SM_HLSL_BITFN(firstbitlow, low_fn)
#undef SM_HLSL_BITFN
template <class A>
    requires detail::VecOf<A, lang_tag>
SHADER_MATH_INLINE auto reversebits(const A& a) {
    using T = detail::bits_elem_t<detail::vec_elem_t<A>>;
    return detail::map_int_lanes<T>(detail::bits_vec(a), detail::reverse_fn{});
}
template <class S>
    requires detail::is_bits_scalar_v<S>
SHADER_MATH_INLINE auto reversebits(const S& s) {
    return detail::reverse_fn{}(detail::bits_scalar(s));
}

// f32tof16 / f16tof32: the binary16 bits of a float in the low 16 bits of a
// uint (rounded to nearest even), and back from the low 16 bits; vectors and
// scalars
template <class A>
    requires(detail::VecOf<A, lang_tag> && std::is_same_v<detail::vec_elem_t<A>, float>)
SHADER_MATH_INLINE auto f32tof16(const A& a) {
    return detail::map_int_lanes<uint>(
        a, [](float x) { return static_cast<uint>(detail::half_bits::from_f32(x)); });
}
template <class S>
    requires(!detail::VecLike<S> && std::is_arithmetic_v<typename detail::scalar_value<std::remove_cvref_t<S>>::type> &&
             !std::is_same_v<typename detail::scalar_value<std::remove_cvref_t<S>>::type, bool>)
SHADER_MATH_INLINE uint f32tof16(const S& s) {
    using V = typename detail::scalar_value<std::remove_cvref_t<S>>::type;
    return detail::half_bits::from_f32(static_cast<float>(static_cast<V>(s)));
}
template <class A>
    requires(detail::VecOf<A, lang_tag> && detail::Int32Vec<A>)
SHADER_MATH_INLINE auto f16tof32(const A& a) {
    return detail::map_int_lanes<float>(a, [](auto x) {
        return detail::half_bits::to_f32(static_cast<unsigned short>(static_cast<uint>(x) & 0xFFFFu));
    });
}
template <class S>
    requires detail::is_int32_scalar_v<S>
SHADER_MATH_INLINE float f16tof32(const S& s) {
    return detail::half_bits::to_f32(static_cast<unsigned short>(static_cast<uint>(s) & 0xFFFFu));
}

// ---- mul: the 9 official overloads ------------------------------------------
// Operands whose inner dimensions differ are truncated to the smaller one, as
// DXC does (with a warning): mul(v4, m33) uses v4.xyz. See the end of the list.
template <class A, class B>
    requires detail::ScalarCall<A, B>
SHADER_MATH_INLINE auto mul(const A& a, const B& b) {
    using T = detail::scalar_call_t<A, B>;
    return static_cast<T>(static_cast<T>(a) * static_cast<T>(b));
}

template <class V, class S>
    requires(detail::VecOf<V, lang_tag> && detail::AnyScalarOf<S, V>)
SHADER_MATH_INLINE auto mul(const S& s, const V& v) {
    return s * detail::to_vec(v);
}
template <class V, class S>
    requires(detail::VecOf<V, lang_tag> && detail::AnyScalarOf<S, V>)
SHADER_MATH_INLINE auto mul(const V& v, const S& s) {
    return detail::to_vec(v) * s;
}
template <int R, int C, class T, class S>
    requires(!std::is_same_v<T, bool> && detail::AnyScalarOf<S, detail::hmat_row_op_t<C, T>> &&
             !(R == 1 && std::is_same_v<std::remove_cvref_t<S>, vector<T, 1>>))
SHADER_MATH_INLINE auto mul(const S& s, const matrix<T, R, C>& m) {
    return s * m;
}
template <int R, int C, class T, class S>
    requires(!std::is_same_v<T, bool> && detail::AnyScalarOf<S, detail::hmat_row_op_t<C, T>> &&
             !(C == 1 && std::is_same_v<std::remove_cvref_t<S>, vector<T, 1>>))
SHADER_MATH_INLINE auto mul(const matrix<T, R, C>& m, const S& s) {
    return m * s;
}

// vector x vector: equivalent to dot()
template <class A, class B>
    requires(detail::SameVec<A, B> && detail::VecOf<A, lang_tag>)
SHADER_MATH_INLINE detail::vec_elem_t<A> mul(const A& a, const B& b) {
    if constexpr (detail::IntVec<A>)
        return detail::idot(a, b);
    else
        return detail::dot(a, b);
}
template <class A, class B>
    requires(detail::MixedVec<A, B> && detail::VecOf<A, lang_tag>)
SHADER_MATH_INLINE auto mul(const A& a, const B& b) {
    using M = detail::mixed_t<A, B>;
    return mul(M(detail::to_vec(a)), M(detail::to_vec(b)));
}

// row vector x matrix
template <class V, int M, int N2, class T>
    requires(!std::is_same_v<T, bool> && std::is_same_v<detail::vec_t<V>, vector<T, M>>)
SHADER_MATH_INLINE vector<T, N2> mul(const V& v0, const matrix<T, M, N2>& m) {
    const vector<T, M> v = detail::to_vec(v0);
    if constexpr (M == 1 && N2 == 1) {
        return vector<T, 1>((detail::hvec<2, T>(v[0]) * detail::hvec<2, T>(m.row_[0][0]))[0]);
    } else if constexpr (M == 1) {
        return vector<T, N2>(detail::vops<T>::mul(detail::vops<T>::splat(v[0]), m.row_[0].q_));
    } else if constexpr (N2 == 1) {
        T t[4] = {T(0.0f), T(0.0f), T(0.0f), T(0.0f)};
        for (int k = 0; k < M; ++k) t[k] = m.row_[k][0];
        return vector<T, 1>(mul(v, vector<T, M>(detail::vops<T>::load4(t))));
    } else {
        return vector<T, N2>(detail::mad_accum<M>(v.q_, m.row_));
    }
}
template <class V, int M, int N2, class T>
    requires(!std::is_same_v<T, bool> && detail::VecOf<V, lang_tag> && detail::vec_size_v<V> == M &&
             detail::MixedElems<detail::vec_elem_t<V>, T, lang_tag>)
SHADER_MATH_INLINE auto mul(const V& v, const matrix<T, M, N2>& m) {
    using E = detail::common_elem_t<detail::vec_elem_t<V>, T, lang_tag>;
    return mul(vector<E, M>(detail::to_vec(v)), matrix<E, M, N2>(m));
}

// matrix x column vector
template <int M, int K, class T, class V>
    requires(!std::is_same_v<T, bool> && std::is_same_v<detail::vec_t<V>, vector<T, K>>)
SHADER_MATH_INLINE vector<T, M> mul(const matrix<T, M, K>& m, const V& v0) {
    const vector<T, K> v = detail::to_vec(v0);
    T t[4] = {T(0.0f), T(0.0f), T(0.0f), T(0.0f)};
    for (int r = 0; r < M; ++r) {
        if constexpr (K == 1)
            t[r] = (detail::hvec<2, T>(m.row_[r][0]) * detail::hvec<2, T>(v[0]))[0];
        else
            t[r] = mul(m.row_[r], v);
    }
    if constexpr (M == 1)
        return vector<T, 1>(t[0]);
    else
        return vector<T, M>(detail::vops<T>::load4(t));
}
template <int M, int K, class T, class V>
    requires(!std::is_same_v<T, bool> && detail::VecOf<V, lang_tag> && detail::vec_size_v<V> == K &&
             detail::MixedElems<T, detail::vec_elem_t<V>, lang_tag>)
SHADER_MATH_INLINE auto mul(const matrix<T, M, K>& m, const V& v) {
    using E = detail::common_elem_t<T, detail::vec_elem_t<V>, lang_tag>;
    return mul(matrix<E, M, K>(m), vector<E, K>(detail::to_vec(v)));
}

// matrix x matrix, with matching inner dimensions
template <int M, int K, int N2, class T>
    requires(!std::is_same_v<T, bool>)
SHADER_MATH_INLINE matrix<T, M, N2> mul(const matrix<T, M, K>& a, const matrix<T, K, N2>& b) {
    matrix<T, M, N2> o;
    if constexpr (K == 1 && N2 == 1) {
        for (int r = 0; r < M; ++r)
            o.row_[r][0] = (detail::hvec<2, T>(a.row_[r][0]) * detail::hvec<2, T>(b.row_[0][0]))[0];
    } else if constexpr (K == 1) {
        for (int r = 0; r < M; ++r)
            o.row_[r] = vector<T, N2>(
                detail::vops<T>::mul(detail::vops<T>::splat(a.row_[r][0]), b.row_[0].q_));
    } else if constexpr (N2 == 1) {
        T t[4] = {T(0.0f), T(0.0f), T(0.0f), T(0.0f)};
        for (int k = 0; k < K; ++k) t[k] = b.row_[k][0];
        const vector<T, K> bcol(detail::vops<T>::load4(t));
        for (int r = 0; r < M; ++r) o.row_[r][0] = mul(a.row_[r], bcol);
    } else {
        for (int r = 0; r < M; ++r)
            o.row_[r] = vector<T, N2>(detail::mad_accum<K>(a.row_[r].q_, b.row_));
    }
    return o;
}
template <int M, int K, int N2, class T, class U>
    requires(!std::is_same_v<T, bool> && !std::is_same_v<U, bool> &&
             detail::MixedElems<T, U, lang_tag>)
SHADER_MATH_INLINE auto mul(const matrix<T, M, K>& a, const matrix<U, K, N2>& b) {
    using E = detail::common_elem_t<T, U, lang_tag>;
    return mul(matrix<E, M, K>(a), matrix<E, K, N2>(b));
}

// Different inner dimensions: the longer side is truncated to the shorter
template <class A, class B>
    requires detail::TruncVec<A, B>
SHADER_MATH_INLINE auto mul(const A& a, const B& b) {
    constexpr int K = detail::min_size_v<A, B>;
    return mul(detail::cut_vec<K>(a), detail::cut_vec<K>(b));
}
template <class V, int M, int N2, class T>
    requires(!std::is_same_v<T, bool> && detail::VecOf<V, lang_tag> && M >= 2 &&
             detail::vec_size_v<V> != M)
SHADER_MATH_INLINE auto mul(const V& v, const matrix<T, M, N2>& m) {
    constexpr int K = detail::vec_size_v<V> < M ? detail::vec_size_v<V> : M;
    return mul(detail::cut_vec<K>(v), matrix<T, K, N2>(m));
}
template <int M, int K0, class T, class V>
    requires(!std::is_same_v<T, bool> && detail::VecOf<V, lang_tag> && K0 >= 2 &&
             detail::vec_size_v<V> != K0)
SHADER_MATH_INLINE auto mul(const matrix<T, M, K0>& m, const V& v) {
    constexpr int K = detail::vec_size_v<V> < K0 ? detail::vec_size_v<V> : K0;
    return mul(matrix<T, M, K>(m), detail::cut_vec<K>(v));
}
template <int M, int K1, int K2, int N2, class T, class U>
    requires(!std::is_same_v<T, bool> && !std::is_same_v<U, bool> && K1 != K2)
SHADER_MATH_INLINE auto mul(const matrix<T, M, K1>& a, const matrix<U, K2, N2>& b) {
    constexpr int K = K1 < K2 ? K1 : K2;
    return mul(matrix<T, M, K>(a), matrix<U, K, N2>(b));
}

#if defined(SHADER_MATH_HAS_AVX_2ROW)
// float 4x4 product on the shared YMM kernel (AVX1 + FMA3, bit-identical to
// the 128-bit path); this non-template overload simply wins overload
// resolution when available.
SHADER_MATH_INLINE matrix<float, 4, 4> mul(const matrix<float, 4, 4>& a, const matrix<float, 4, 4>& b) {
    matrix<float, 4, 4> o;
    detail::avx2row::mul4x4(a.row_, b.row_, o.row_);
    return o;
}
#endif

// all / any on numeric matrices: every / some element is nonzero
template <int R, int C, class T>
    requires(!std::is_same_v<T, bool>)
SHADER_MATH_INLINE bool all(const matrix<T, R, C>& m) {
    for (int r = 0; r < R; ++r)
        if (!all(detail::hmat_row_in(m.row_[r]))) return false;
    return true;
}
template <int R, int C, class T>
    requires(!std::is_same_v<T, bool>)
SHADER_MATH_INLINE bool any(const matrix<T, R, C>& m) {
    for (int r = 0; r < R; ++r)
        if (any(detail::hmat_row_in(m.row_[r]))) return true;
    return false;
}

// ---- transpose / determinant / inverse ---------------------------------------
template <int R, int C, class T>
SHADER_MATH_INLINE matrix<T, C, R> transpose(const matrix<T, R, C>& m) {
    matrix<T, C, R> o;
    if constexpr (std::is_same_v<T, bool>) {
        for (int r = 0; r < R; ++r)
            for (int c = 0; c < C; ++c) o.row_[c][r] = static_cast<bool>(m.row_[r][c]);
    } else {
        detail::transpose_regs<R, C>(m.row_, o.row_);
    }
    return o;
}

template <int R, int C, class T>
    requires(!std::is_same_v<T, bool>)
SHADER_MATH_INLINE auto determinant(const matrix<T, R, C>& m) {
    if constexpr (R != C)  // cut to a square one, as HLSL does
        return determinant(matrix<T, (R < C ? R : C), (R < C ? R : C)>(m));
    else if constexpr (detail::is_int_elem_v<T> || std::is_same_v<T, double>)  // converted to float, as HLSL does
        return detail::det_regs<R>(matrix<float, R, C>(m).row_);
    else
        return detail::det_regs<R>(m.row_);
}


// ---- component-wise intrinsics on matrices ----------------------------------
// HLSL applies its component-wise intrinsics to matrices too; GLSL's generic
// functions take genType (scalars / vectors) only, so these exist in hlsl
// alone. Each row goes through the vector intrinsic of the same name; an
// overload exists only where the row function does, and the result element is
// the row result's (sqrt(int3x3) is a float3x3, as in HLSL).
#define SM_HLSL_MAT_UNARY(name)                                                       \
    template <int R, int C, class T>                                                  \
        requires(!std::is_same_v<T, bool> &&                                          \
                 requires(const detail::hmat_row_op_t<C, T>& v) { name(v); })         \
    SHADER_MATH_INLINE auto name(const matrix<T, R, C>& m) {                          \
        detail::hmat_of_rows<R, C, decltype(name(detail::hmat_row_in(m.row_[0])))> o; \
        for (int r = 0; r < R; ++r)                                                   \
            detail::hmat_row_out(o.row_[r], name(detail::hmat_row_in(m.row_[r])));    \
        return o;                                                                     \
    }
SM_HLSL_MAT_UNARY(abs)
SM_HLSL_MAT_UNARY(sign)
SM_HLSL_MAT_UNARY(floor)
SM_HLSL_MAT_UNARY(ceil)
SM_HLSL_MAT_UNARY(trunc)
SM_HLSL_MAT_UNARY(round)
SM_HLSL_MAT_UNARY(frac)
SM_HLSL_MAT_UNARY(saturate)
SM_HLSL_MAT_UNARY(sqrt)
SM_HLSL_MAT_UNARY(rsqrt)
SM_HLSL_MAT_UNARY(rcp)
SM_HLSL_MAT_UNARY(exp)
SM_HLSL_MAT_UNARY(exp2)
SM_HLSL_MAT_UNARY(log)
SM_HLSL_MAT_UNARY(log10)
SM_HLSL_MAT_UNARY(log2)
SM_HLSL_MAT_UNARY(sin)
SM_HLSL_MAT_UNARY(cos)
SM_HLSL_MAT_UNARY(tan)
SM_HLSL_MAT_UNARY(asin)
SM_HLSL_MAT_UNARY(acos)
SM_HLSL_MAT_UNARY(atan)
SM_HLSL_MAT_UNARY(sinh)
SM_HLSL_MAT_UNARY(cosh)
SM_HLSL_MAT_UNARY(tanh)
SM_HLSL_MAT_UNARY(radians)
SM_HLSL_MAT_UNARY(degrees)
#undef SM_HLSL_MAT_UNARY

// matrix (op) matrix of the same shape, and matrix (op) scalar
#define SM_HLSL_MAT_BINARY(name)                                                      \
    template <int R, int C, class T>                                                  \
        requires(!std::is_same_v<T, bool> &&                                          \
                 requires(const detail::hmat_row_op_t<C, T>& v) { name(v, v); })      \
    SHADER_MATH_INLINE auto name(const matrix<T, R, C>& a, const matrix<T, R, C>& b) { \
        detail::hmat_of_rows<R, C, decltype(name(detail::hmat_row_in(a.row_[0]),      \
                                                 detail::hmat_row_in(b.row_[0])))>    \
            o;                                                                        \
        for (int r = 0; r < R; ++r)                                                   \
            detail::hmat_row_out(                                                     \
                o.row_[r], name(detail::hmat_row_in(a.row_[r]), detail::hmat_row_in(b.row_[r]))); \
        return o;                                                                     \
    }                                                                                 \
    template <int R, int C, class T, class S>                                         \
        requires(!std::is_same_v<T, bool> && detail::AnyScalarOf<S, detail::hmat_row_op_t<C, T>> &&               \
                 requires(const detail::hmat_row_op_t<C, T>& v, const S& s) {         \
                     name(v, s);                                                      \
                 })                                                                   \
    SHADER_MATH_INLINE auto name(const matrix<T, R, C>& a, const S& s) {              \
        detail::hmat_of_rows<R, C, decltype(name(detail::hmat_row_in(a.row_[0]), s))> o; \
        for (int r = 0; r < R; ++r)                                                   \
            detail::hmat_row_out(o.row_[r], name(detail::hmat_row_in(a.row_[r]), s)); \
        return o;                                                                     \
    }
SM_HLSL_MAT_BINARY(min)
SM_HLSL_MAT_BINARY(max)
SM_HLSL_MAT_BINARY(pow)
SM_HLSL_MAT_BINARY(fmod)
SM_HLSL_MAT_BINARY(ldexp)
#undef SM_HLSL_MAT_BINARY

template <int R, int C, class T>
    requires(!std::is_same_v<T, bool> &&
             requires(const detail::hmat_row_op_t<C, T>& v) { atan2(v, v); })
SHADER_MATH_INLINE auto atan2(const matrix<T, R, C>& y, const matrix<T, R, C>& x) {
    detail::hmat_of_rows<R, C, decltype(atan2(detail::hmat_row_in(y.row_[0]),
                                              detail::hmat_row_in(x.row_[0])))>
        o;
    for (int r = 0; r < R; ++r)
        detail::hmat_row_out(
            o.row_[r], atan2(detail::hmat_row_in(y.row_[r]), detail::hmat_row_in(x.row_[r])));
    return o;
}

// step(edge, x): edge-first, so the scalar form is (scalar, matrix)
template <int R, int C, class T>
    requires(!std::is_same_v<T, bool> &&
             requires(const detail::hmat_row_op_t<C, T>& v) { step(v, v); })
SHADER_MATH_INLINE auto step(const matrix<T, R, C>& edge, const matrix<T, R, C>& x) {
    detail::hmat_of_rows<R, C, decltype(step(detail::hmat_row_in(edge.row_[0]),
                                             detail::hmat_row_in(x.row_[0])))>
        o;
    for (int r = 0; r < R; ++r)
        detail::hmat_row_out(
            o.row_[r], step(detail::hmat_row_in(edge.row_[r]), detail::hmat_row_in(x.row_[r])));
    return o;
}
template <int R, int C, class T, class S>
    requires(!std::is_same_v<T, bool> && detail::AnyScalarOf<S, detail::hmat_row_op_t<C, T>> &&
             requires(const detail::hmat_row_op_t<C, T>& v, const S& s) { step(s, v); })
SHADER_MATH_INLINE auto step(const S& edge, const matrix<T, R, C>& x) {
    detail::hmat_of_rows<R, C, decltype(step(edge, detail::hmat_row_in(x.row_[0])))> o;
    for (int r = 0; r < R; ++r)
        detail::hmat_row_out(o.row_[r], step(edge, detail::hmat_row_in(x.row_[r])));
    return o;
}

template <int R, int C, class T>
    requires(!std::is_same_v<T, bool> &&
             requires(const detail::hmat_row_op_t<C, T>& v) { lerp(v, v, v); })
SHADER_MATH_INLINE auto lerp(const matrix<T, R, C>& a, const matrix<T, R, C>& b,
                             const matrix<T, R, C>& t) {
    detail::hmat_of_rows<R, C, decltype(lerp(detail::hmat_row_in(a.row_[0]),
                                             detail::hmat_row_in(b.row_[0]),
                                             detail::hmat_row_in(t.row_[0])))>
        o;
    for (int r = 0; r < R; ++r)
        detail::hmat_row_out(o.row_[r],
                             lerp(detail::hmat_row_in(a.row_[r]), detail::hmat_row_in(b.row_[r]),
                                  detail::hmat_row_in(t.row_[r])));
    return o;
}
template <int R, int C, class T, class S>
    requires(!std::is_same_v<T, bool> && detail::AnyScalarOf<S, detail::hmat_row_op_t<C, T>> &&
             requires(const detail::hmat_row_op_t<C, T>& v, const S& s) { lerp(v, v, s); })
SHADER_MATH_INLINE auto lerp(const matrix<T, R, C>& a, const matrix<T, R, C>& b, const S& t) {
    detail::hmat_of_rows<R, C, decltype(lerp(detail::hmat_row_in(a.row_[0]),
                                             detail::hmat_row_in(b.row_[0]), t))>
        o;
    for (int r = 0; r < R; ++r)
        detail::hmat_row_out(
            o.row_[r], lerp(detail::hmat_row_in(a.row_[r]), detail::hmat_row_in(b.row_[r]), t));
    return o;
}

template <int R, int C, class T>
    requires(!std::is_same_v<T, bool>)
SHADER_MATH_INLINE matrix<T, R, C> clamp(const matrix<T, R, C>& x, const matrix<T, R, C>& lo,
                                         const matrix<T, R, C>& hi) {
    matrix<T, R, C> o;
    for (int r = 0; r < R; ++r)
        detail::hmat_row_out(o.row_[r],
                             clamp(detail::hmat_row_in(x.row_[r]), detail::hmat_row_in(lo.row_[r]),
                                   detail::hmat_row_in(hi.row_[r])));
    return o;
}
template <int R, int C, class T, class SL, class SH>
    requires(!std::is_same_v<T, bool> && detail::AnyScalarOf<SL, detail::hmat_row_op_t<C, T>> && detail::AnyScalarOf<SH, detail::hmat_row_op_t<C, T>>)
SHADER_MATH_INLINE auto clamp(const matrix<T, R, C>& x, const SL& lo, const SH& hi) {
    detail::hmat_of_rows<R, C, decltype(clamp(detail::hmat_row_in(x.row_[0]), lo, hi))> o;
    for (int r = 0; r < R; ++r)
        detail::hmat_row_out(o.row_[r], clamp(detail::hmat_row_in(x.row_[r]), lo, hi));
    return o;
}

template <int R, int C, class T>
    requires(!std::is_same_v<T, bool> &&
             requires(const detail::hmat_row_op_t<C, T>& v) { smoothstep(v, v, v); })
SHADER_MATH_INLINE auto smoothstep(const matrix<T, R, C>& lo, const matrix<T, R, C>& hi,
                                   const matrix<T, R, C>& x) {
    detail::hmat_of_rows<R, C, decltype(smoothstep(detail::hmat_row_in(lo.row_[0]),
                                                   detail::hmat_row_in(hi.row_[0]),
                                                   detail::hmat_row_in(x.row_[0])))>
        o;
    for (int r = 0; r < R; ++r)
        detail::hmat_row_out(o.row_[r],
                             smoothstep(detail::hmat_row_in(lo.row_[r]),
                                        detail::hmat_row_in(hi.row_[r]),
                                        detail::hmat_row_in(x.row_[r])));
    return o;
}
template <int R, int C, class T, class SL, class SH>
    requires(!std::is_same_v<T, bool> && detail::AnyScalarOf<SL, detail::hmat_row_op_t<C, T>> && detail::AnyScalarOf<SH, detail::hmat_row_op_t<C, T>> &&
             requires(const detail::hmat_row_op_t<C, T>& v, const SL& sl, const SH& sh) {
                 smoothstep(sl, sh, v);
             })
SHADER_MATH_INLINE auto smoothstep(const SL& lo, const SH& hi, const matrix<T, R, C>& x) {
    detail::hmat_of_rows<R, C, decltype(smoothstep(lo, hi, detail::hmat_row_in(x.row_[0])))> o;
    for (int r = 0; r < R; ++r)
        detail::hmat_row_out(o.row_[r], smoothstep(lo, hi, detail::hmat_row_in(x.row_[r])));
    return o;
}

template <int R, int C, class T>
    requires(!std::is_same_v<T, bool> &&
             requires(const detail::hmat_row_op_t<C, T>& v) { mad(v, v, v); })
SHADER_MATH_INLINE matrix<T, R, C> mad(const matrix<T, R, C>& a, const matrix<T, R, C>& b,
                                       const matrix<T, R, C>& c) {
    matrix<T, R, C> o;
    for (int r = 0; r < R; ++r)
        detail::hmat_row_out(o.row_[r],
                             mad(detail::hmat_row_in(a.row_[r]), detail::hmat_row_in(b.row_[r]),
                                 detail::hmat_row_in(c.row_[r])));
    return o;
}
template <int R, int C>
SHADER_MATH_INLINE matrix<double, R, C> fma(const matrix<double, R, C>& a,
                                            const matrix<double, R, C>& b,
                                            const matrix<double, R, C>& c) {
    matrix<double, R, C> o;
    for (int r = 0; r < R; ++r)
        detail::hmat_row_out(o.row_[r],
                             fma(detail::hmat_row_in(a.row_[r]), detail::hmat_row_in(b.row_[r]),
                                 detail::hmat_row_in(c.row_[r])));
    return o;
}

// classification -> boolRxC
#define SM_HLSL_MAT_CLASSIFY(name)                                                    \
    template <int R, int C, class T>                                                  \
        requires(!std::is_same_v<T, bool> &&                                          \
                 requires(const detail::hmat_row_op_t<C, T>& v) { name(v); })         \
    SHADER_MATH_INLINE matrix<bool, R, C> name(const matrix<T, R, C>& m) {            \
        matrix<bool, R, C> o;                                                         \
        for (int r = 0; r < R; ++r)                                                   \
            detail::hmat_brow_out<C>(o.row_[r], name(detail::hmat_row_in(m.row_[r]))); \
        return o;                                                                     \
    }
SM_HLSL_MAT_CLASSIFY(isnan)
SM_HLSL_MAT_CLASSIFY(isinf)
SM_HLSL_MAT_CLASSIFY(isfinite)
#undef SM_HLSL_MAT_CLASSIFY


// ---- arguments of other widths, element types and kinds ---------------------
// HLSL converts every argument of an intrinsic to one type: vectors and
// matrices are cut to the smallest shape, scalars are splatted, a bool counts
// as an int. The overloads above take the calls that need none of this; the
// ones here bring the rest into that form and call them.
}  // namespace hlsl
namespace detail {

template <class V>
struct hmat_shape {
    static constexpr int rows = 0, cols = 0;
    using elem = void;
};
template <class T, int R, int C>
struct hmat_shape<hlsl::matrix<T, R, C>> {
    static constexpr int rows = R, cols = C;
    using elem = T;
};
template <class A>
using hshape = hmat_shape<std::remove_cvref_t<A>>;
template <class A>
inline constexpr bool is_hmat_v = hshape<A>::rows > 0;

// The components of an argument as a vector: 0 for scalars and matrices
template <class A>
inline constexpr int width_v = vec_size_v<A> >= 2 ? vec_size_v<A> : bvec_size_v<A>;
template <class A>
concept HlslVecArg = VecOf<A, hlsl::lang_tag> || BoolVecOf<A, hlsl::lang_tag>;
template <class A>
concept HlslScalarArg = !HlslVecArg<A> && !is_hmat_v<A> &&
                        (is_num_v<num_elem_t<A>> || std::is_same_v<num_elem_t<A>, bool>);

// The type an argument contributes: void for the ones that adapt to the
// others (bools, and int and double scalars, which are taken for literals)
template <class A>
struct strong_elem {
    static constexpr auto pick() {
        if constexpr (is_hmat_v<A>) {
            using T = typename hshape<A>::elem;
            return std::type_identity<std::conditional_t<std::is_same_v<T, bool>, void, T>>{};
        } else if constexpr (vec_size_v<A> >= 2) {
            return std::type_identity<vec_elem_t<A>>{};
        } else if constexpr (bvec_size_v<A> >= 2) {
            return std::type_identity<void>{};
        } else {
            using T = num_elem_t<A>;
            return std::type_identity<
                std::conditional_t<std::is_same_v<T, bool> || std::is_same_v<T, int> ||
                                       std::is_same_v<T, double>,
                                   void, T>>{};
        }
    }
    using type = typename decltype(pick())::type;
};
template <class A>
inline constexpr bool is_double_scalar_v = false;
template <HlslScalarArg A>
inline constexpr bool is_double_scalar_v<A> = std::is_same_v<num_elem_t<A>, double>;
template <class... Ts>
struct strong_common {
    using type = void;
};
template <class T, class... Ts>
struct strong_common<T, Ts...> {
    using rest = typename strong_common<Ts...>::type;
    static constexpr auto pick() {
        if constexpr (std::is_void_v<T>)
            return std::type_identity<rest>{};
        else if constexpr (std::is_void_v<rest>)
            return std::type_identity<T>{};
        else
            return std::type_identity<common_elem_t<T, rest, hlsl::lang_tag>>{};
    }
    using type = typename decltype(pick())::type;
};
// The element type of the call: float for integers next to a double literal
template <class... As>
struct norm_elem {
    using strong = typename strong_common<typename strong_elem<As>::type...>::type;
    static constexpr bool literal = (is_double_scalar_v<As> || ...);
    static constexpr auto pick() {
        if constexpr (std::is_void_v<strong>)
            return std::type_identity<std::conditional_t<literal, float, int>>{};
        else if constexpr (is_int_elem_v<strong> && literal)
            return std::type_identity<float>{};
        else
            return std::type_identity<strong>{};
    }
    using type = typename decltype(pick())::type;
};
template <class... As>
using norm_elem_t = typename norm_elem<As...>::type;

template <class... As>
constexpr int min_width() {
    int n = 5;
    ((n = (width_v<As> >= 2 && width_v<As> < n) ? width_v<As> : n), ...);
    return n;
}
template <class... As>
constexpr int min_rows() {
    int n = 5;
    ((n = (is_hmat_v<As> && hshape<As>::rows < n) ? hshape<As>::rows : n), ...);
    return n;
}
template <class... As>
constexpr int min_cols() {
    int n = 5;
    ((n = (is_hmat_v<As> && hshape<As>::cols < n) ? hshape<As>::cols : n), ...);
    return n;
}

// Vectors (at least one) and scalars that are not already of one type
template <class... As>
concept NormVecArgs = (HlslVecArg<As> || ...) && ((HlslVecArg<As> || HlslScalarArg<As>) && ...) &&
                      ((BoolVecOf<As, hlsl::lang_tag> || ...) || (HlslScalarArg<As> || ...) ||
                       !((width_v<As> == min_width<As...>()) && ...));
// Matrices (at least one) and scalars, likewise
template <class... As>
concept NormMatArgs = (is_hmat_v<As> || ...) && ((is_hmat_v<As> || HlslScalarArg<As>) && ...);
template <class A>
inline constexpr bool is_bool_hmat_v = std::is_same_v<typename hshape<A>::elem, bool>;
// The operands of an operator: here one shape has to contain the other
// (float2x3 + float3x2 is an error, though max(float2x3, float3x2) is not)
template <class A, class B>
concept NormMatOps =
    NormMatArgs<A, B> && (is_bool_hmat_v<A> || is_bool_hmat_v<B> ||
                          std::is_same_v<A, bool> || std::is_same_v<B, bool> ||
                          (is_hmat_v<A> && is_hmat_v<B> &&
                           !(hshape<A>::rows == hshape<B>::rows && hshape<A>::cols == hshape<B>::cols))) &&
    (!is_hmat_v<A> || !is_hmat_v<B> ||
     (hshape<A>::rows <= hshape<B>::rows && hshape<A>::cols <= hshape<B>::cols) ||
     (hshape<A>::rows >= hshape<B>::rows && hshape<A>::cols >= hshape<B>::cols));
template <class A, class B>
using norm_mat_t = hlsl::matrix<norm_elem_t<A, B>, min_rows<A, B>(), min_cols<A, B>()>;
// ... and for vectors; an int vector takes a bool scalar too
template <class A, class B>
concept NormVecOps =
    NormVecArgs<A, B> && (BoolVecOf<A, hlsl::lang_tag> || BoolVecOf<B, hlsl::lang_tag> ||
                          (IntVec<A> && std::is_same_v<std::remove_cvref_t<B>, bool>) ||
                          (IntVec<B> && std::is_same_v<std::remove_cvref_t<A>, bool>));

template <class E, int N, class A>
SHADER_MATH_INLINE hvec<N, E> norm_vec(const A& a) {
    if constexpr (VecOf<A, hlsl::lang_tag>)
        return hvec<N, E>(cut_vec<N>(a));
    else if constexpr (BoolVecOf<A, hlsl::lang_tag>)
        return hvec<N, E>(bvec<N, hlsl::lang_tag>(to_bvec(a)));
    else
        return hvec<N, E>(static_cast<E>(static_cast<num_elem_t<A>>(a)));
}
template <class E, int R, int C, class A>
SHADER_MATH_INLINE hlsl::matrix<E, R, C> norm_mat(const A& a) {
    if constexpr (is_hmat_v<A>) {
        hlsl::matrix<E, R, C> o;
        for (int r = 0; r < R; ++r)
            for (int c = 0; c < C; ++c) {
                if constexpr (std::is_same_v<typename hshape<A>::elem, bool>)
                    o.row_[r][c] = static_cast<bool>(a.row_[r][c]) ? E(1.0f) : E(0.0f);
                else
                    o.row_[r][c] = elem_cast<E>(a.row_[r][c]);
            }
        return o;
    } else {
        return hlsl::matrix<E, R, C>(static_cast<E>(static_cast<num_elem_t<A>>(a)));
    }
}

}  // namespace detail
namespace hlsl {

#define SM_HLSL_NORM_FN(name)                                                             \
    template <class... As>                                                                \
        requires(detail::NormVecArgs<As...> &&                                            \
                 !requires(const As&... as) { ::shader_math::hlsl::name(as...); } &&      \
                 requires(const As&... as) {                                              \
                     ::shader_math::hlsl::name(                                           \
                         detail::norm_vec<detail::norm_elem_t<As...>, detail::min_width<As...>()>( \
                             as)...);                                                     \
                 })                                                                       \
    SHADER_MATH_INLINE auto name(const As&... as) {                                       \
        return ::shader_math::hlsl::name(                                                 \
            detail::norm_vec<detail::norm_elem_t<As...>, detail::min_width<As...>()>(as)...); \
    }
#define SM_HLSL_NORM_MAT_FN(name)                                                         \
    template <class... As>                                                                \
        requires(detail::NormMatArgs<As...> &&                                            \
                 (sizeof...(As) >= 2 || (detail::is_bool_hmat_v<As> || ...)) &&           \
                 !requires(const As&... as) { ::shader_math::hlsl::name(as...); } &&      \
                 requires(const As&... as) {                                              \
                     ::shader_math::hlsl::name(                                           \
                         detail::norm_mat<detail::norm_elem_t<As...>, detail::min_rows<As...>(), \
                                          detail::min_cols<As...>()>(as)...);             \
                 })                                                                       \
    SHADER_MATH_INLINE auto name(const As&... as) {                                       \
        return ::shader_math::hlsl::name(                                                 \
            detail::norm_mat<detail::norm_elem_t<As...>, detail::min_rows<As...>(),       \
                             detail::min_cols<As...>()>(as)...);                          \
    }
SM_HLSL_NORM_FN(abs)
SM_HLSL_NORM_FN(reversebits)
SM_HLSL_NORM_FN(firstbitlow)
SM_HLSL_NORM_FN(firstbithigh)
SM_HLSL_NORM_FN(dst)
SM_HLSL_NORM_FN(countbits)
SM_HLSL_NORM_FN(acos)
SM_HLSL_NORM_FN(asin)
SM_HLSL_NORM_FN(atan)
SM_HLSL_NORM_FN(atan2)
SM_HLSL_NORM_FN(ceil)
SM_HLSL_NORM_FN(clamp)
SM_HLSL_NORM_FN(cos)
SM_HLSL_NORM_FN(cosh)
SM_HLSL_NORM_FN(cross)
SM_HLSL_NORM_FN(degrees)
SM_HLSL_NORM_FN(distance)
SM_HLSL_NORM_FN(dot)
SM_HLSL_NORM_FN(exp)
SM_HLSL_NORM_FN(exp2)
SM_HLSL_NORM_FN(faceforward)
SM_HLSL_NORM_FN(floor)
SM_HLSL_NORM_FN(fmod)
SM_HLSL_NORM_FN(frac)
SM_HLSL_NORM_FN(ldexp)
SM_HLSL_NORM_FN(length)
SM_HLSL_NORM_FN(lerp)
SM_HLSL_NORM_FN(log)
SM_HLSL_NORM_FN(log10)
SM_HLSL_NORM_FN(log2)
SM_HLSL_NORM_FN(mad)
SM_HLSL_NORM_FN(max)
SM_HLSL_NORM_FN(min)
SM_HLSL_NORM_FN(normalize)
SM_HLSL_NORM_FN(pow)
SM_HLSL_NORM_FN(radians)
SM_HLSL_NORM_FN(rcp)
SM_HLSL_NORM_FN(reflect)
SM_HLSL_NORM_FN(round)
SM_HLSL_NORM_FN(rsqrt)
SM_HLSL_NORM_FN(saturate)
SM_HLSL_NORM_FN(sign)
SM_HLSL_NORM_FN(sin)
SM_HLSL_NORM_FN(sinh)
SM_HLSL_NORM_FN(smoothstep)
SM_HLSL_NORM_FN(sqrt)
SM_HLSL_NORM_FN(step)
SM_HLSL_NORM_FN(tan)
SM_HLSL_NORM_FN(tanh)
SM_HLSL_NORM_FN(trunc)
SM_HLSL_NORM_MAT_FN(abs)
SM_HLSL_NORM_MAT_FN(acos)
SM_HLSL_NORM_MAT_FN(asin)
SM_HLSL_NORM_MAT_FN(atan)
SM_HLSL_NORM_MAT_FN(atan2)
SM_HLSL_NORM_MAT_FN(ceil)
SM_HLSL_NORM_MAT_FN(clamp)
SM_HLSL_NORM_MAT_FN(cos)
SM_HLSL_NORM_MAT_FN(cosh)
SM_HLSL_NORM_MAT_FN(degrees)
SM_HLSL_NORM_MAT_FN(exp)
SM_HLSL_NORM_MAT_FN(exp2)
SM_HLSL_NORM_MAT_FN(floor)
SM_HLSL_NORM_MAT_FN(fmod)
SM_HLSL_NORM_MAT_FN(frac)
SM_HLSL_NORM_MAT_FN(lerp)
SM_HLSL_NORM_MAT_FN(log)
SM_HLSL_NORM_MAT_FN(log10)
SM_HLSL_NORM_MAT_FN(log2)
SM_HLSL_NORM_MAT_FN(mad)
SM_HLSL_NORM_MAT_FN(max)
SM_HLSL_NORM_MAT_FN(min)
SM_HLSL_NORM_MAT_FN(pow)
SM_HLSL_NORM_MAT_FN(radians)
SM_HLSL_NORM_MAT_FN(rcp)
SM_HLSL_NORM_MAT_FN(round)
SM_HLSL_NORM_MAT_FN(rsqrt)
SM_HLSL_NORM_MAT_FN(saturate)
SM_HLSL_NORM_MAT_FN(sign)
SM_HLSL_NORM_MAT_FN(sin)
SM_HLSL_NORM_MAT_FN(sinh)
SM_HLSL_NORM_MAT_FN(smoothstep)
SM_HLSL_NORM_MAT_FN(sqrt)
SM_HLSL_NORM_MAT_FN(step)
SM_HLSL_NORM_MAT_FN(tan)
SM_HLSL_NORM_MAT_FN(tanh)
SM_HLSL_NORM_MAT_FN(trunc)
#undef SM_HLSL_NORM_FN
#undef SM_HLSL_NORM_MAT_FN

// cross takes the first three components of longer vectors
template <class A, class B>
    requires((detail::NormVecArgs<A, B> || (detail::HlslVecArg<A> && detail::HlslVecArg<B>)) &&
             detail::min_width<A, B>() == 4)
SHADER_MATH_INLINE auto cross(const A& a, const B& b) {
    using E = detail::norm_elem_t<A, B>;
    return ::shader_math::hlsl::cross(detail::norm_vec<E, 3>(a), detail::norm_vec<E, 3>(b));
}
// the classification functions convert integers and bools to float (the
// parameters name the types because of the MSVC UCRT, see detail::isnan)
#define SM_HLSL_NORM_CLASSIFY(name)                                                       \
    template <int N, class T>                                                             \
        requires(N >= 2 && detail::is_int_elem_v<T>)                                      \
    SHADER_MATH_INLINE detail::bvec<N, lang_tag> name(const vector<T, N>& v) {            \
        return ::shader_math::hlsl::name(vector<float, N>(v));                            \
    }                                                                                     \
    template <class T, int N, int... Is>                                                  \
        requires(sizeof...(Is) >= 2 && detail::is_int_elem_v<T>)                          \
    SHADER_MATH_INLINE auto name(const detail::swz<T, N, lang_tag, Is...>& s) {           \
        return ::shader_math::hlsl::name(detail::to_vec(s));                              \
    }                                                                                     \
    template <int N>                                                                      \
    SHADER_MATH_INLINE detail::bvec<N, lang_tag> name(const detail::bvec<N, lang_tag>& b) { \
        return ::shader_math::hlsl::name(vector<float, N>(b));                            \
    }                                                                                     \
    template <int N, int... Is>                                                           \
    SHADER_MATH_INLINE auto name(const detail::bswzn<N, lang_tag, Is...>& b) {            \
        return ::shader_math::hlsl::name(detail::to_bvec(b));                             \
    }                                                                                     \
    template <int R, int C>                                                               \
    SHADER_MATH_INLINE matrix<bool, R, C> name(const matrix<bool, R, C>& m) {             \
        return ::shader_math::hlsl::name(matrix<float, R, C>(m));                         \
    }
SM_HLSL_NORM_CLASSIFY(isnan)
SM_HLSL_NORM_CLASSIFY(isinf)
SM_HLSL_NORM_CLASSIFY(isfinite)
#undef SM_HLSL_NORM_CLASSIFY
template <class A, int N, class T>
    requires((detail::BoolVecOf<A, lang_tag> ? detail::width_v<A> >= N
                                             : detail::width_v<A> > N) &&
             detail::HlslVecArg<A> && !detail::is_int_elem_v<T> && !std::is_same_v<T, double>)
SHADER_MATH_INLINE void sincos(const A& a, vector<T, N>& s, vector<T, N>& c) {
    detail::sincos_impl(detail::norm_vec<T, N>(a), s, c);
}
// refract keeps its scalar eta
template <class A, class B, class S>
    requires(detail::NormVecArgs<A, B> && detail::HlslScalarArg<S> &&
             !requires(const A& i, const B& n, const S& eta) {
                 ::shader_math::hlsl::refract(i, n, eta);
             })
SHADER_MATH_INLINE auto refract(const A& i, const B& n, const S& eta) {
    constexpr int N = detail::min_width<A, B>();
    using E = detail::norm_elem_t<A, B, S>;
    using F = std::conditional_t<detail::is_half_elem_v<E>, E, float>;
    return ::shader_math::hlsl::refract(detail::norm_vec<F, N>(i), detail::norm_vec<F, N>(n),
                                        static_cast<F>(static_cast<detail::num_elem_t<S>>(eta)));
}

// select with a numeric condition, or with operands of other widths
template <class M, class A, class B>
    requires(detail::HlslVecArg<M> &&
             ((detail::HlslVecArg<A> || detail::HlslScalarArg<A>) &&
              (detail::HlslVecArg<B> || detail::HlslScalarArg<B>)) &&
             !requires(const M& c, const A& a, const B& b) {
                 ::shader_math::hlsl::select(c, a, b);
             })
SHADER_MATH_INLINE auto select(const M& c, const A& a, const B& b) {
    constexpr int N = detail::min_width<M, A, B>();
    using E = detail::norm_elem_t<A, B>;
    const detail::bvec<detail::width_v<M>, lang_tag> cond(c);
    return detail::select_impl(detail::bvec<N, lang_tag>(cond), detail::norm_vec<E, N>(a),
                               detail::norm_vec<E, N>(b));
}

template <class M, class A, class B>
    requires(detail::is_hmat_v<M> && detail::NormMatArgs<M, A, B> &&
             (detail::is_hmat_v<A> || detail::is_hmat_v<B>))
SHADER_MATH_INLINE auto select(const M& c, const A& a, const B& b) {
    constexpr int R = detail::min_rows<M, A, B>();
    constexpr int C = detail::min_cols<M, A, B>();
    using E = detail::norm_elem_t<A, B>;
    const matrix<bool, R, C> cond = c;
    const auto x = detail::norm_mat<E, R, C>(a);
    auto o = detail::norm_mat<E, R, C>(b);
    for (int i = 0; i < R; ++i)
        for (int j = 0; j < C; ++j)
            if (static_cast<bool>(cond.row_[i][j])) o.row_[i][j] = x.row_[i][j];
    return o;
}

// mul with a bool vector or matrix: an int one
template <class A, class B>
    requires((detail::BoolVecOf<A, lang_tag> || detail::is_bool_hmat_v<A> ||
              detail::BoolVecOf<B, lang_tag> || detail::is_bool_hmat_v<B>) &&
             (detail::HlslVecArg<A> || detail::HlslScalarArg<A> || detail::is_hmat_v<A>) &&
             (detail::HlslVecArg<B> || detail::HlslScalarArg<B> || detail::is_hmat_v<B>))
SHADER_MATH_INLINE auto mul(const A& a, const B& b) {
    auto num = [](const auto& x) {
        using X = std::remove_cvref_t<decltype(x)>;
        if constexpr (detail::BoolVecOf<X, lang_tag>)
            return vector<int, detail::bvec_size_v<X>>(detail::to_bvec(x));
        else if constexpr (detail::is_bool_hmat_v<X>)
            return matrix<int, X::rows_v, X::cols_v>(x);
        else
            return x;
    };
    return ::shader_math::hlsl::mul(num(a), num(b));
}

// all / any on swizzles of bool vectors
template <int M, int... Is>
SHADER_MATH_INLINE bool all(const detail::bswzn<M, lang_tag, Is...>& b) {
    return detail::all(detail::to_bvec(b));
}
template <int M, int... Is>
SHADER_MATH_INLINE bool any(const detail::bswzn<M, lang_tag, Is...>& b) {
    return detail::any(detail::to_bvec(b));
}

// Operators with a bool vector on either side compute on 0 and 1, and so do
// those on matrices of nested shapes or with a bool matrix
#define SM_HLSL_NORM_BINOP(sym)                                                           \
    template <class A, class B>                                                           \
        requires(detail::NormVecOps<A, B> &&                                              \
                 requires(const detail::hvec<detail::min_width<A, B>(), detail::norm_elem_t<A, B>>& v) { \
                     v sym v;                                                             \
                 })                                                                       \
    SHADER_MATH_INLINE auto operator sym(const A& a, const B& b) {                        \
        constexpr int N = detail::min_width<A, B>();                                      \
        using E = detail::norm_elem_t<A, B>;                                              \
        return detail::norm_vec<E, N>(a) sym detail::norm_vec<E, N>(b);                   \
    }                                                                                     \
    template <class A, class B>                                                           \
        requires(detail::NormMatOps<A, B> &&                                              \
                 requires(const detail::norm_mat_t<A, B>& v) { v sym v; })                \
    SHADER_MATH_INLINE auto operator sym(const A& a, const B& b) {                        \
        using M = detail::norm_mat_t<A, B>;                                               \
        return detail::norm_mat<typename M::elem_t, M::rows_v, M::cols_v>(a)              \
            sym detail::norm_mat<typename M::elem_t, M::rows_v, M::cols_v>(b);            \
    }
SM_HLSL_NORM_BINOP(+)
SM_HLSL_NORM_BINOP(-)
SM_HLSL_NORM_BINOP(*)
SM_HLSL_NORM_BINOP(/)
SM_HLSL_NORM_BINOP(%)
SM_HLSL_NORM_BINOP(&)
SM_HLSL_NORM_BINOP(|)
SM_HLSL_NORM_BINOP(^)
SM_HLSL_NORM_BINOP(<<)
SM_HLSL_NORM_BINOP(>>)
SM_HLSL_NORM_BINOP(==)
SM_HLSL_NORM_BINOP(!=)
SM_HLSL_NORM_BINOP(<)
SM_HLSL_NORM_BINOP(<=)
SM_HLSL_NORM_BINOP(>)
SM_HLSL_NORM_BINOP(>=)
#undef SM_HLSL_NORM_BINOP

// (float swizzles have their own members for + - * /; a second candidate would
// be ambiguous with gcc 13)
#define SM_HLSL_NORM_COMPOUND(sym, swizzles)                                              \
    template <class A, class B>                                                           \
        requires(detail::VecOf<A, lang_tag> && detail::BoolVecOf<B, lang_tag> &&          \
                 (swizzles || std::is_same_v<A, detail::vec_t<A>>) &&                     \
                 detail::bvec_size_v<B> >= detail::vec_size_v<A> &&                       \
                 requires(A& a, const B& b) { a = detail::vec_t<A>(a sym b); })           \
    SHADER_MATH_INLINE A& operator sym##=(A& a, const B& b) {                             \
        a = detail::vec_t<A>(a sym b);                                                    \
        return a;                                                                         \
    }                                                                                     \
    template <class T, int R, int C, class U, int R2, int C2>                             \
        requires(!std::is_same_v<T, bool> && R2 >= R && C2 >= C &&                        \
                 (R2 != R || C2 != C || std::is_same_v<U, bool>) &&                       \
                 requires(const matrix<T, R, C>& a, const matrix<U, R2, C2>& b) { a sym b; }) \
    SHADER_MATH_INLINE matrix<T, R, C>& operator sym##=(matrix<T, R, C>& a,               \
                                                        const matrix<U, R2, C2>& b) {     \
        a = matrix<T, R, C>(a sym b);                                                     \
        return a;                                                                         \
    }
SM_HLSL_NORM_COMPOUND(+, false)
SM_HLSL_NORM_COMPOUND(-, false)
SM_HLSL_NORM_COMPOUND(*, false)
SM_HLSL_NORM_COMPOUND(/, false)
SM_HLSL_NORM_COMPOUND(%, true)
SM_HLSL_NORM_COMPOUND(&, true)
SM_HLSL_NORM_COMPOUND(|, true)
SM_HLSL_NORM_COMPOUND(^, true)
SM_HLSL_NORM_COMPOUND(<<, true)
SM_HLSL_NORM_COMPOUND(>>, true)
#undef SM_HLSL_NORM_COMPOUND

template <class A>
    requires detail::BoolVecOf<A, lang_tag>
SHADER_MATH_INLINE vector<int, detail::bvec_size_v<A>> operator-(const A& a) {
    return -vector<int, detail::bvec_size_v<A>>(detail::to_bvec(a));
}
template <class A>
    requires detail::BoolVecOf<A, lang_tag>
SHADER_MATH_INLINE vector<int, detail::bvec_size_v<A>> operator+(const A& a) {
    return vector<int, detail::bvec_size_v<A>>(detail::to_bvec(a));
}
template <class A>
    requires detail::BoolVecOf<A, lang_tag>
SHADER_MATH_INLINE vector<int, detail::bvec_size_v<A>> operator~(const A& a) {
    return ~vector<int, detail::bvec_size_v<A>>(detail::to_bvec(a));
}
template <int M, int... Is>
SHADER_MATH_INLINE auto operator!(const detail::bswzn<M, lang_tag, Is...>& a) {
    return !detail::to_bvec(a);
}
template <int R, int C, class T>
    requires(!std::is_same_v<T, bool>)
SHADER_MATH_INLINE matrix<bool, R, C> operator!(const matrix<T, R, C>& a) {
    return a == T(0.0f);
}
template <int R, int C>
SHADER_MATH_INLINE matrix<int, R, C> operator-(const matrix<bool, R, C>& a) {
    return -matrix<int, R, C>(a);
}
template <int R, int C>
SHADER_MATH_INLINE matrix<int, R, C> operator~(const matrix<bool, R, C>& a) {
    return ~matrix<int, R, C>(a);
}
template <int R, int C>
SHADER_MATH_INLINE float determinant(const matrix<bool, R, C>& m) {
    return determinant(matrix<float, R, C>(m));
}

// b &= c, b |= c, b ^= c on bool vectors
#define SM_HLSL_BOOL_COMPOUND(sym, fn)                                                    \
    template <int N, class B>                                                             \
        requires(detail::BoolVecOf<B, lang_tag> && detail::bvec_size_v<B> >= N)           \
    SHADER_MATH_INLINE detail::bvec<N, lang_tag>& operator sym(detail::bvec<N, lang_tag>& a, \
                                                               const B& b) {              \
        a.m_ = detail::ops::fn(a.m_, detail::to_bvec(b).m_);                              \
        return a;                                                                         \
    }
SM_HLSL_BOOL_COMPOUND(&=, m_and)
SM_HLSL_BOOL_COMPOUND(|=, m_or)
SM_HLSL_BOOL_COMPOUND(^=, m_xor)
#undef SM_HLSL_BOOL_COMPOUND

}  // namespace hlsl

// ---- extensions: in neither language ----------------------------------------
// Only reachable qualified (shader_math::ext::inverse(m)), so shader code that
// uses them does not compile by accident.
namespace ext {

// Inverse of an hlsl matrix (HLSL has no inverse; glsl::inverse is GLSL's
// own). Singular input yields inf/NaN components (no exceptions), matching
// shader-style arithmetic. True fp16 inputs underflow/overflow much sooner
// than float; keep half matrices well conditioned.
template <int R, int C, class T>
    requires(!std::is_same_v<T, bool> && !detail::is_int_elem_v<T>)
SHADER_MATH_INLINE hlsl::matrix<T, R, C> inverse(const hlsl::matrix<T, R, C>& m) {
    static_assert(R == C, "shader-math: inverse requires a square matrix");
    hlsl::matrix<T, R, C> o;
    detail::inv_regs<R>(m.row_, o.row_);
    return o;
}

}  // namespace ext
}  // namespace shader_math
