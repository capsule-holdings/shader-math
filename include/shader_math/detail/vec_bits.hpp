// Bit functions, bit casts and packing on vectors.
// Included exclusively via <shader_math/vector.hpp>; do not include directly.
#pragma once

#if !defined(SHADER_MATH_VECTOR_PARTS)
#  error "shader-math: include <shader_math/vector.hpp> instead of detail/vec_bits.hpp"
#endif

namespace shader_math {
namespace detail {

// f applied to each int / uint lane of a, giving R lanes (the bit functions)
template <class R, class A, class F>
SHADER_MATH_INLINE fvec<vec_size_v<A>, R, vec_lang_t<A>> map_int_lanes(const A& a, F f) {
    constexpr int n = vec_size_v<A>;
    const vec_t<A> v = to_vec(a);
    // on the register where the backend has the function for it
    if constexpr (is_int32_elem_v<vec_elem_t<A>> && is_int32_elem_v<R> &&
                  requires { F::template lanes<vops<vec_elem_t<A>>>(v.q_); }) {
        return fvec<n, R, vec_lang_t<A>>(F::template lanes<vops<vec_elem_t<A>>>(v.q_));
    } else {
#if defined(SHADER_MATH_ISA_NEON) && defined(_MSC_VER) && !defined(__clang__)
        // no array: see int_ops::set in simd_neon.hpp
        return fvec<n, R, vec_lang_t<A>>(vops<R>::set(static_cast<R>(f(v[0])), static_cast<R>(f(v[1])),
                                                      n > 2 ? static_cast<R>(f(v[n > 2 ? 2 : 0])) : R(0),
                                                      n > 3 ? static_cast<R>(f(v[n > 3 ? 3 : 0])) : R(0)));
#else
        R out[4] = {R(0), R(0), R(0), R(0)};
        for (int i = 0; i < n; ++i) out[i] = static_cast<R>(f(v[i]));
        return fvec<n, R, vec_lang_t<A>>(vops<R>::load4(out));
#endif
    }
}

// The argument of an HLSL bit function: int / uint lanes of any width as they
// are, float and half lanes converted to int (HLSL converts them implicitly;
// countbits(float3), and reversebits(float3) is an int3)
template <class T>
using bits_elem_t = std::conditional_t<is_int_elem_v<T>, T, std::int32_t>;
template <class A>
    requires VecLike<A>
SHADER_MATH_INLINE auto bits_vec(const A& a) {
    return fvec<vec_size_v<A>, bits_elem_t<vec_elem_t<A>>, vec_lang_t<A>>(to_vec(a));
}
// ... and of a scalar (an integer, a floating-point value, or one component):
// integers of 16 or 64 bits keep their width, other integers are 32-bit
template <class S>
inline constexpr bool is_bits_scalar_v =
    !VecLike<S> &&
    ((std::is_integral_v<typename scalar_value<std::remove_cvref_t<S>>::type> &&
      !std::is_same_v<typename scalar_value<std::remove_cvref_t<S>>::type, bool>) ||
     std::is_floating_point_v<typename scalar_value<std::remove_cvref_t<S>>::type>);
template <class S>
    requires is_bits_scalar_v<S>
SHADER_MATH_INLINE auto bits_scalar(const S& s) {
    using V = typename scalar_value<std::remove_cvref_t<S>>::type;
    const V v = static_cast<V>(s);
    if constexpr (std::is_floating_point_v<V>) {
        return elem_cast<std::int32_t>(static_cast<float>(v));
    } else {
        using W = std::conditional_t<sizeof(V) == 2, std::int16_t,
                                     std::conditional_t<sizeof(V) == 8, std::int64_t, std::int32_t>>;
        return static_cast<std::conditional_t<std::is_signed_v<V>, W, std::make_unsigned_t<W>>>(v);
    }
}

// Lanes of the bit functions (hlsl countbits / firstbithigh / firstbitlow /
// reversebits, glsl bitCount / findMSB / findLSB / bitfieldExtract ...), on
// integers of every width; lanes is the function on a register of 32-bit ones
struct popcount_fn {
    template <class O>
    static SHADER_MATH_INLINE auto lanes(ireg r) -> decltype(O::popcount(r)) {
        return O::popcount(r);
    }
    SHADER_MATH_INLINE std::uint32_t operator()(auto x) const {
        return int_lane::popcount(static_cast<std::make_unsigned_t<decltype(x)>>(x));
    }
};
// on signed integers, the highest bit that differs from the sign bit
struct high_fn {
    template <class O>
    static SHADER_MATH_INLINE auto lanes(ireg r) -> decltype(O::high_bit(r)) {
        return O::high_bit(r);
    }
    SHADER_MATH_INLINE std::int32_t operator()(auto x) const {
        if constexpr (std::is_signed_v<decltype(x)>)
            return int_lane::msb_s(x);
        else
            return int_lane::msb(x);
    }
};
struct low_fn {
    template <class O>
    static SHADER_MATH_INLINE auto lanes(ireg r) -> decltype(O::low_bit(r)) {
        return O::low_bit(r);
    }
    SHADER_MATH_INLINE std::int32_t operator()(auto x) const {
        return int_lane::lsb(static_cast<std::make_unsigned_t<decltype(x)>>(x));
    }
};
struct reverse_fn {
    template <class O>
    static SHADER_MATH_INLINE auto lanes(ireg r) -> decltype(O::reverse(r)) {
        return O::reverse(r);
    }
    SHADER_MATH_INLINE auto operator()(auto x) const {
        using T = decltype(x);
        return static_cast<T>(int_lane::reverse(static_cast<std::make_unsigned_t<T>>(x)));
    }
};
template <class T>
SHADER_MATH_INLINE T extract_lane(T x, int offset, int bits) {
    if constexpr (std::is_same_v<T, std::int32_t>)
        return int_lane::extract_s(x, offset, bits);
    else
        return int_lane::extract_u(x, offset, bits);
}
// ... and int_lane::insert, on every lane of vectors of 32-bit integers
template <int N, class T, class Lg>
SHADER_MATH_INLINE fvec<N, T, Lg> extract_vec(const fvec<N, T, Lg>& v, int offset, int bits) {
    using O = vops<T>;
    if constexpr (requires { O::shr_all(v.q_, offset); }) {
        int_lane::clamp_field(offset, bits);
        const ireg f = O::band(O::shr_all(v.q_, offset), O::splat(static_cast<T>(int_lane::low_mask(bits))));
        if constexpr (std::is_same_v<T, std::int32_t>) {
            const ireg sign = O::splat(static_cast<T>(bits == 0 ? 0u : 1u << (bits - 1)));
            return fvec<N, T, Lg>(O::sub(O::bxor(f, sign), sign));
        } else {
            return fvec<N, T, Lg>(f);
        }
    } else {
        return map_int_lanes<T>(v, [=](T x) { return extract_lane(x, offset, bits); });
    }
}
template <int N, class T, class Lg>
SHADER_MATH_INLINE fvec<N, T, Lg> insert_vec(const fvec<N, T, Lg>& base, const fvec<N, T, Lg>& v, int offset, int bits) {
    using O = vops<T>;
    if constexpr (requires { O::shl_all(v.q_, offset); }) {
        int_lane::clamp_field(offset, bits);
        const ireg m = O::splat(static_cast<T>(bits == 0 ? 0u : int_lane::low_mask(bits) << offset));
        return fvec<N, T, Lg>(O::bor(O::band(base.q_, O::bnot(m)), O::band(O::shl_all(v.q_, offset), m)));
    } else {
        T r[4] = {T(0), T(0), T(0), T(0)};
        for (int i = 0; i < N; ++i) r[i] = int_lane::insert(base[i], v[i], offset, bits);
        return fvec<N, T, Lg>(O::load4(r));
    }
}
// an int or uint scalar, or one component of an int / uint vector
template <class S>
inline constexpr bool is_int32_scalar_v =
    !VecLike<S> && is_int32_elem_v<typename scalar_value<std::remove_cvref_t<S>>::type>;
// ... of 16, 32 or 64 bits
template <class S>
inline constexpr bool is_int_lane_scalar_v =
    !VecLike<S> && is_int_elem_v<typename scalar_value<std::remove_cvref_t<S>>::type>;
// a scalar (or one component) and an N-component vector argument of language
// Lg where the function takes T
template <class S, class T, class Lg>
concept ScalarArg = !VecLike<S> && arg_elem_v<typename scalar_value<std::remove_cvref_t<S>>::type, T, Lg>;
template <class A, class T, int N, class Lg>
concept VecArg = VecOf<A, Lg> && vec_size_v<A> == N && arg_elem_v<vec_elem_t<A>, T, Lg>;
// the 64-bit products of int / uint lanes, split into high and low halves
template <class A, class B, class T = vec_elem_t<A>>
    requires(IntVec<A> && SameVec<A, B>)
SHADER_MATH_INLINE void mul_extended(const A& x, const B& y, vec_t<A>& msb, vec_t<A>& lsb) {
    using W = std::conditional_t<std::is_same_v<T, std::int32_t>, std::int64_t, std::uint64_t>;
    const vec_t<A> a = to_vec(x);
    const vec_t<A> b = to_vec(y);
    if constexpr (requires(ireg r) { vops<T>::mul_wide(r, r, r, r); }) {
        ireg h = vops<T>::zero(), l = vops<T>::zero();
        vops<T>::mul_wide(a.q_, b.q_, h, l);
        msb = vec_t<A>(h);
        lsb = vec_t<A>(l);
    } else {
        T hi[4] = {T(0), T(0), T(0), T(0)};
        T lo[4] = {T(0), T(0), T(0), T(0)};
        for (int i = 0; i < vec_size_v<A>; ++i) {
            const auto p = static_cast<std::uint64_t>(static_cast<W>(a[i]) * static_cast<W>(b[i]));
            hi[i] = static_cast<T>(static_cast<std::uint32_t>(p >> 32));
            lo[i] = static_cast<T>(static_cast<std::uint32_t>(p));
        }
        msb = vec_t<A>(vops<T>::load4(hi));
        lsb = vec_t<A>(vops<T>::load4(lo));
    }
}

// Integer, double and half arguments of an HLSL float-only function converted
// to float (sqrt(int3), floor(double3), sin(double), lerp(half3, half3,
// float); a call on half alone never gets here); other arguments as is.
template <class A>
concept FloatPromoteArg =
    IntVec<A> || DoubleVec<A> || HalfVec<A> ||
    (!VecLike<A> &&
     (std::is_same_v<typename scalar_value<std::remove_cvref_t<A>>::type, double> ||
      is_half_elem_v<typename scalar_value<std::remove_cvref_t<A>>::type> ||
      is_int_lane_scalar_v<A>));
template <class A>
    requires(!FloatPromoteArg<A>)
SHADER_MATH_INLINE const A& float_arg(const A& a) {
    return a;
}
template <class A>
    requires(IntVec<A> || DoubleVec<A> || HalfVec<A>)
SHADER_MATH_INLINE float_vec_t<A> float_arg(const A& a) {
    return float_vec_t<A>(to_vec(a));
}
template <class A>
    requires(!VecLike<A> && FloatPromoteArg<A>)
SHADER_MATH_INLINE float float_arg(const A& a) {
    return static_cast<float>(
        static_cast<typename scalar_value<std::remove_cvref_t<A>>::type>(a));
}

// ---- bit reinterpretation (hlsl asint / asuint / asfloat, glsl
// floatBitsToInt / floatBitsToUint / intBitsToFloat / uintBitsToFloat) -------
template <class T>
inline constexpr bool is_bits32_v = std::is_same_v<T, float> || is_int32_elem_v<T>;
template <class U, class A>
    requires(VecLike<A> && is_bits32_v<vec_elem_t<A>> && is_bits32_v<U>)
SHADER_MATH_INLINE auto bitcast_vec(const A& a) {
    using T = vec_elem_t<A>;
    using R = fvec<vec_size_v<A>, U, vec_lang_t<A>>;
    const auto q = to_vec(a).q_;
    if constexpr (std::is_same_v<T, U> || (is_int_elem_v<T> && is_int_elem_v<U>))
        return R(q);
    else if constexpr (std::is_same_v<U, float>)
        return R(vops<T>::bits_to_f32(q));
    else
        return R(vops<U>::bits_from_f32(q));
}
// a float, int or uint scalar, or one component of such a vector
template <class S>
inline constexpr bool is_bits32_scalar_v =
    is_bits32_v<typename scalar_value<std::remove_cvref_t<S>>::type>;
template <class U, class S>
    requires(is_bits32_scalar_v<S> && is_bits32_v<U>)
SHADER_MATH_INLINE U bitcast_scalar(const S& s) {
    const auto v = static_cast<typename scalar_value<std::remove_cvref_t<S>>::type>(s);
    U u;
    std::memcpy(&u, &v, sizeof(u));
    return u;
}
// one lane as another type of the same size (the 16-bit casts: hlsl asint16 /
// asuint16 / asfloat16, glsl float16BitsToInt16 ...)
template <class T>
inline constexpr bool is_bits16_v =
#if defined(SHADER_MATH_HAS_HALF)
    std::is_same_v<T, half_t> ||
#endif
    std::is_same_v<T, std::int16_t> || std::is_same_v<T, std::uint16_t>;
template <class U, class V>
    requires(sizeof(U) == sizeof(V))
SHADER_MATH_INLINE U bitcast_lane(const V& v) {
    U u;
    std::memcpy(&u, &v, sizeof(u));
#if defined(SHADER_MATH_ISA_SCALAR)
    if constexpr (std::is_floating_point_v<U>) opaque(u);
#endif
    return u;
}

// The lanes of v side by side in an integer R, the first in the low bits
// (glsl packInt2x16, packFloat2x16 ...), and back
template <class R, int N, class T, class Lg>
SHADER_MATH_INLINE R pack_lanes(const fvec<N, T, Lg>& v) {
    using U = std::make_unsigned_t<R>;
    using B = std::conditional_t<sizeof(T) == 2, std::uint16_t, std::uint32_t>;
    U r = 0u;
    for (int i = 0; i < N; ++i) r |= static_cast<U>(bitcast_lane<B>(v[i])) << (i * 8 * sizeof(T));
    return static_cast<R>(r);
}
template <class T, int N, class Lg, class P>
SHADER_MATH_INLINE fvec<N, T, Lg> unpack_lanes(P p) {
    using B = std::conditional_t<sizeof(T) == 2, std::uint16_t, std::uint32_t>;
    const auto u = static_cast<std::make_unsigned_t<P>>(p);
    T t[4] = {T(0), T(0), T(0), T(0)};
    for (int i = 0; i < N; ++i) t[i] = bitcast_lane<T>(static_cast<B>(u >> (i * 8 * sizeof(T))));
    return fvec<N, T, Lg>(vops<T>::load4(t));
}

}  // namespace detail
}  // namespace shader_math
