// Declarations every other part of the vector types builds on: the language
// tags, the register and operations of each element type, the rules for element
// types that meet in one expression, and constructor arguments.
// Included exclusively via <shader_math/vector.hpp>; do not include directly.
#pragma once

#if !defined(SHADER_MATH_VECTOR_PARTS)
#  error "shader-math: include <shader_math/vector.hpp> instead of detail/vec_base.hpp"
#endif

namespace shader_math {
namespace hlsl {
struct lang_tag {};
}
namespace glsl {
struct lang_tag {};
}
namespace detail {

template <int N, class T, class Lg>
struct fvec;
// the vector of bools (HLSL's vector<bool, 3> is bool3)
template <int N, class Lg>
    requires(N >= 2)
struct fvec<N, bool, Lg>;
template <int N, class Lg>
using bvec = fvec<N, bool, Lg>;
template <int N, class T = float>
using hvec = fvec<N, T, hlsl::lang_tag>;
template <int N, class T = float>
using gvec = fvec<N, T, glsl::lang_tag>;
// The vectors the hlsl functions compute on: they follow the GLSL rules (no
// implicit splat or truncation) and have no swizzle members, which would cost
// front-end time in every translation unit that calls one.
struct lane_tag {};
template <int N, class T = float>
using lvec = fvec<N, T, lane_tag>;
template <class Lg>
inline constexpr bool is_glsl_v = std::is_same_v<Lg, glsl::lang_tag> || std::is_same_v<Lg, lane_tag>;

// Element type -> register type / ops implementation.
template <class T>
struct vops_for;
template <>
struct vops_for<float> {
    using ops_t = ops;
    using reg = freg;
};
template <>
struct vops_for<double> {
    using ops_t = dops;
    using reg = dreg;
};
#if defined(SHADER_MATH_HAS_HALF)
template <>
struct vops_for<half_t> {
    using ops_t = hops;
    using reg = hreg;
};
#endif
template <>
struct vops_for<std::int32_t> {
    using ops_t = iops;
    using reg = ireg;
};
template <>
struct vops_for<std::uint32_t> {
    using ops_t = uops;
    using reg = ireg;
};
template <>
struct vops_for<std::int16_t> {
    using ops_t = narrow_ops<std::int16_t>;
    using reg = nreg<std::int16_t>;
};
template <>
struct vops_for<std::uint16_t> {
    using ops_t = narrow_ops<std::uint16_t>;
    using reg = nreg<std::uint16_t>;
};
template <>
struct vops_for<std::int64_t> {
    using ops_t = wide_ops<std::int64_t>;
    using reg = wreg<std::int64_t>;
};
template <>
struct vops_for<std::uint64_t> {
    using ops_t = wide_ops<std::uint64_t>;
    using reg = wreg<std::uint64_t>;
};
template <class T>
using vops = typename vops_for<T>::ops_t;
template <class T>
using vreg = typename vops_for<T>::reg;

// Element kinds: the floating-point functions take float, double and half
// vectors, the integer operators and bit functions the int / uint vectors of
// 16, 32 and 64 bits (docs/design/int_vectors.md); each bit cast and packing
// function takes the width it reinterprets
template <class T>
inline constexpr bool is_half_elem_v =
#if defined(SHADER_MATH_HAS_HALF)
    std::is_same_v<T, half_t>;
#else
    false;
#endif
// the class type standing in for half on compilers without _Float16
template <class T>
inline constexpr bool is_soft_half_v = is_half_elem_v<T> && std::is_class_v<T>;
template <class T>
inline constexpr bool is_int32_elem_v =
    std::is_same_v<T, std::int32_t> || std::is_same_v<T, std::uint32_t>;
template <class T>
inline constexpr bool is_int_elem_v =
    is_int32_elem_v<T> || std::is_same_v<T, std::int16_t> || std::is_same_v<T, std::uint16_t> ||
    std::is_same_v<T, std::int64_t> || std::is_same_v<T, std::uint64_t>;

// Implicit conversions between the integer, half, float and double element
// types, per language: HLSL converts between any of them either way; GLSL
// widens only (to an integer of more bits or of the same bits unsigned, to
// half from 16-bit integers, to float from half and from 32-bit or narrower
// integers, and to double from any of them). bool converts implicitly in HLSL
// only (the bvec constructors).
template <class T>
inline constexpr bool is_num32_v = std::is_same_v<T, float> || is_int32_elem_v<T>;
template <class T>
inline constexpr bool is_num_v =
    std::is_same_v<T, float> || std::is_same_v<T, double> || is_half_elem_v<T> || is_int_elem_v<T>;
template <class U, class T, class Lg>
constexpr bool implicit_elem() {
    if constexpr (std::is_same_v<U, T> || !is_num_v<U> || !is_num_v<T>) {
        return false;
    } else if constexpr (is_glsl_v<Lg>) {
        if constexpr (std::is_same_v<U, double>)
            return false;
        else if constexpr (std::is_same_v<T, double>)
            return true;
        else if constexpr (std::is_same_v<U, float>)
            return false;
        else if constexpr (is_half_elem_v<U>)
            return std::is_same_v<T, float>;
        else if constexpr (is_half_elem_v<T>)
            return sizeof(U) == 2;
        else if constexpr (std::is_same_v<T, float>)
            return sizeof(U) <= 4;
        else
            return sizeof(T) > sizeof(U) ||
                   (sizeof(T) == sizeof(U) && std::is_signed_v<U> && std::is_unsigned_v<T>);
    } else {
        return true;
    }
}
template <class U, class T, class Lg>
inline constexpr bool implicit_elem_v = implicit_elem<U, T, Lg>();
// a function argument of element U where the function takes T
template <class U, class T, class Lg>
inline constexpr bool arg_elem_v = std::is_same_v<U, T> || implicit_elem_v<U, T, Lg>;
// The 32-bit integer a GLSL bitfield function (bitfieldExtract / Insert /
// Reverse, which have int and uint overloads only) computes in for arguments
// of elements Us: int when they all convert to int (glslang takes int for
// uint16 as well), else uint when they all convert to uint; void when neither
template <class Lg, class... Us>
struct field_elem {
    using type =
        std::conditional_t<(arg_elem_v<Us, std::int32_t, Lg> && ...), std::int32_t,
                           std::conditional_t<(arg_elem_v<Us, std::uint32_t, Lg> && ...), std::uint32_t, void>>;
};
template <class Lg, class... Us>
using field_elem_t = typename field_elem<Lg, Us...>::type;
// The type mixed operands compute in: HLSL takes float when either is float,
// half for half with an integer of any width, else the wider integer, unsigned
// when either is (uint16 + int is a uint);
// GLSL converts one to the other implicitly (uint16 + int is an int, int64 +
// float does not compile). void where there is none.
template <class A, class B, class Lg>
struct common_elem {
    using type = void;
};
template <class A, class B, class Lg>
    requires(is_num_v<A> && is_num_v<B>)
struct common_elem<A, B, Lg> {
    static constexpr auto pick() {
        if constexpr (std::is_same_v<A, B>) {
            return std::type_identity<A>{};
        } else if constexpr (is_glsl_v<Lg>) {
            if constexpr (implicit_elem_v<A, B, Lg>)
                return std::type_identity<B>{};
            else if constexpr (implicit_elem_v<B, A, Lg>)
                return std::type_identity<A>{};
            else
                return std::type_identity<void>{};
        } else if constexpr (std::is_same_v<A, double> || std::is_same_v<B, double>) {
            return std::type_identity<double>{};
        } else if constexpr (std::is_same_v<A, float> || std::is_same_v<B, float>) {
            return std::type_identity<float>{};
        } else if constexpr (is_half_elem_v<A> || is_half_elem_v<B>) {
            // the other one is an integer
            return std::type_identity<std::conditional_t<is_half_elem_v<A>, A, B>>{};
        } else {
            constexpr std::size_t w = sizeof(A) > sizeof(B) ? sizeof(A) : sizeof(B);
            constexpr bool u = std::is_unsigned_v<A> || std::is_unsigned_v<B>;
            using S = std::conditional_t<w == 2, std::int16_t,
                                         std::conditional_t<w == 4, std::int32_t, std::int64_t>>;
            return std::type_identity<std::conditional_t<u, std::make_unsigned_t<S>, S>>{};
        }
    }
    using type = typename decltype(pick())::type;
};
template <class A, class B, class Lg>
using common_elem_t = typename common_elem<A, B, Lg>::type;
// two different element types among the integers and float that combine in
// language Lg (mixed operands)
template <class T, class U, class Lg>
concept MixedElems = !std::is_same_v<T, U> && is_num_v<T> && is_num_v<U> &&
                     !std::is_void_v<common_elem_t<T, U, Lg>>;

// The value type of one constructor argument: itself, or the element type of
// a one-component swizzle (specialized after the swizzle types)
template <class U>
struct scalar_value {
    using type = U;
};
// One component converted for a constructor: float / double -> int / uint
// truncates, with NaN and out-of-range values given by int_lane::f2int (a
// plain static_cast is undefined there)
template <class T, class U>
SHADER_MATH_INLINE T elem_cast(const U& u) {
    using V = typename scalar_value<std::remove_cvref_t<U>>::type;
    if constexpr (is_int_elem_v<T> && !std::is_integral_v<V>) {
        if constexpr (std::is_same_v<V, double> || std::is_same_v<V, long double>)
            return int_lane::f2int<T>(static_cast<double>(static_cast<V>(u)));
        else
            return int_lane::f2int<T>(static_cast<float>(static_cast<V>(u)));
    } else {
        return static_cast<T>(u);
    }
}

// Four lanes of float, half or an integer type through float. A half or a
// 16-bit integer converts to float exactly; an integer beyond float's 24 bits
// is beyond half's range too, so rounding twice gives the same half.
template <class T>
SHADER_MATH_INLINE freg to_f32_regs(const vreg<T>& r) {
    if constexpr (std::is_same_v<T, float>)
        return r;
    else if constexpr (is_int_elem_v<T>)
        return vops<T>::to_f32(r);
    else
        return vops<T>::widen(r);
}

#if defined(SHADER_MATH_FINITE_MATH)
// Lanes whose absolute value has bits in [lo, hi], given for float or, with
// T = double, for double. An integer comparison, which the compiler keeps where
// it takes `x == inf` for false; half lanes are widened, which is exact.
template <class T, class B>
SHADER_MATH_INLINE mreg lanes_abs_bits(const vreg<T>& r, B lo, B hi) {
    using O = vops<B>;
    if constexpr (std::is_same_v<T, double>) {
        B t[4];
        static_assert(sizeof t == sizeof r);
        std::memcpy(t, &r, sizeof t);
        const auto a = O::band(O::load4(t), O::splat(std::numeric_limits<B>::max()));
        return ops::m_and(O::cmp_ge(a, O::splat(lo)), O::cmp_le(a, O::splat(hi)));
    } else {
        const auto a = O::band(O::bits_from_f32(to_f32_regs<T>(r)), O::splat(std::numeric_limits<B>::max()));
        return ops::m_and(O::cmp_ge(a, O::splat(lo)), O::cmp_le(a, O::splat(hi)));
    }
}
template <class T>
using fbits_t = std::conditional_t<std::is_same_v<T, double>, std::int64_t, std::int32_t>;
template <class T>
inline constexpr fbits_t<T> inf_bits = 0x7F800000;
template <>
inline constexpr std::int64_t inf_bits<double> = 0x7FF0000000000000;
// the smallest normal value
template <class T>
inline constexpr fbits_t<T> min_bits = sizeof(T) == 2 ? 0x38800000 : 0x00800000;
template <>
inline constexpr std::int64_t min_bits<double> = 0x0010000000000000;
#endif
template <class T>
SHADER_MATH_INLINE vreg<T> from_f32_regs(freg f) {
    if constexpr (std::is_same_v<T, float>)
        return f;
    else if constexpr (is_int_elem_v<T>)
        return vops<T>::from_f32(f);
    else
        return vops<T>::narrow(f);
}

// One float or half to float and back. Without F16C compilers convert a _Float16 by
// a call of their runtime library, which takes longer than most functions here (but
// which keeps a NaN under -ffast-math).
template <class T>
SHADER_MATH_INLINE float scalar_to_f32(T a) {
#if defined(SHADER_MATH_HALF_IS_FLOAT16) && defined(SHADER_MATH_ISA_SSE2) && !defined(SHADER_MATH_HAS_F16C) && \
    !defined(SHADER_MATH_FINITE_MATH)
    if constexpr (is_half_elem_v<T>)
        return _mm_cvtss_f32(sse2_half_to_float<true>(_mm_cvtsi32_si128(__builtin_bit_cast(unsigned short, a))));
    else
#endif
        return static_cast<float>(a);
}
// The same for a float that is used in several places. There clang keeps the half in
// an xmm register, which it loads over an old value: a loop then waits for that.
template <class T>
SHADER_MATH_INLINE float scalar_to_f32_shared(T a) {
#if defined(SHADER_MATH_HALF_IS_FLOAT16) && defined(SHADER_MATH_ISA_SSE2) && defined(__clang__) && \
    !defined(SHADER_MATH_FINITE_MATH)
    if constexpr (is_half_elem_v<T>) {
        unsigned bits = __builtin_bit_cast(unsigned short, a);
        __asm__("" : "+r"(bits));
        const __m128i h = _mm_cvtsi32_si128(static_cast<int>(bits));
#  if defined(SHADER_MATH_HAS_F16C)
        return _mm_cvtss_f32(vex::half_to_float(h));
#  else
        return _mm_cvtss_f32(sse2_half_to_float<true>(h));
#  endif
    } else
#endif
        return scalar_to_f32(a);
}
template <class T>
SHADER_MATH_INLINE T scalar_from_f32(float f) {
#if defined(SHADER_MATH_HALF_IS_FLOAT16) && defined(SHADER_MATH_ISA_SSE2) && !defined(SHADER_MATH_HAS_F16C) && \
    !defined(SHADER_MATH_FINITE_MATH)
    if constexpr (is_half_elem_v<T>)
        return __builtin_bit_cast(T, static_cast<unsigned short>(_mm_cvtsi128_si32(sse2_float_to_half<true>(_mm_set_ss(f)))));
    else
#endif
    {
#if defined(__GNUC__) && !defined(__clang__) && defined(__ARM_FEATURE_FP16_SCALAR_ARITHMETIC)
        // gcc (13 to 15) crashes where it joins this with the lane of a register f comes from
        if constexpr (is_half_elem_v<T>) __asm__("" : "+w"(f));
#endif
        return static_cast<T>(f);
    }
}

// Vector-like operands (vectors and swizzles of two or more components) are
// described by vec_traits; its specializations follow the types below.
template <class V>
struct vec_traits {
    static constexpr int size = 0;
    using lang = void;
};
template <class V>
inline constexpr int vec_size_v = vec_traits<std::remove_cvref_t<V>>::size;

// Matrices as component-list arguments (GLSL vec4(s, m2), HLSL
// float3x3(m2, ...)): mat_traits gives their components in the language's
// constructor order (hlsl row by row, glsl column by column). Specialized for
// both matrix types in matrix.hpp.
template <class M>
struct mat_traits {
    static constexpr int size = 0;
};
template <class M>
inline constexpr int mat_size_v = mat_traits<std::remove_cvref_t<M>>::size;

// Whether HLSL converts matrix M to a vector of N components implicitly
template <class M, int N>
inline constexpr bool mat_to_vec = false;

// Bool vectors and their swizzles of two or more components (b.xy)
template <int M, class Lg, int... Is>
struct bswzn;
template <class V>
struct bvec_traits {
    static constexpr int size = 0;
    using lang = void;
};
template <int N, class Lg>
    requires(N >= 2)
struct bvec_traits<bvec<N, Lg>> {
    static constexpr int size = N;
    using lang = Lg;
};
template <int M, class Lg, int... Is>
struct bvec_traits<bswzn<M, Lg, Is...>> {
    static constexpr int size = static_cast<int>(sizeof...(Is));
    using lang = Lg;
};
template <class V>
inline constexpr int bvec_size_v = bvec_traits<std::remove_cvref_t<V>>::size;
template <class V>
using bvec_lang_t = typename bvec_traits<std::remove_cvref_t<V>>::lang;
template <class V, class Lg>
concept BoolVecOf = bvec_size_v<V> >= 2 && std::is_same_v<bvec_lang_t<V>, Lg>;
template <class V>
SHADER_MATH_INLINE bvec<bvec_size_v<V>, bvec_lang_t<V>> to_bvec(const V& v) {
    return v;
}

// Constructor/assignment scalar rule: anything explicitly convertible to the
// element type is accepted and converted (HLSL/GLSL constructors convert).
// This is intentionally looser than the operator rule (ScalarFor below):
// half3 h(1.0f, 2.0f, 3.0f) works, half3 * 2.0f does not. Note that on GCC
// float -> _Float16 is not an implicit conversion (C++23 extended
// floating-point rank rules), so plain `T` parameters would reject floats.
// Vectors and matrices are no scalars here, though they convert to one
// explicitly.
template <class S, class T>
concept CvtScalar = vec_size_v<S> < 2 && bvec_size_v<S> < 2 && mat_size_v<S> < 2 && requires(const S& s) { static_cast<T>(s); };
// The scalars a vector converts to explicitly. Not bool: `if (a)` has to stay
// an error, and it uses the explicit conversions.
template <class S>
concept VecToScalar = std::is_same_v<S, float> || std::is_same_v<S, double> || is_int_elem_v<S> ||
                      (is_half_elem_v<S> && !is_soft_half_v<S>);
// How v.x converts. C++ makes `c ? v.x : 1` an int when v.x converts to int, and
// the value is cut without a word. So a component of a floating or 64-bit type
// converts implicitly to its own type only, and explicitly (int(v.x)) to the
// rest; the other integers convert to every number type.
template <class T>
inline constexpr bool comp_converts_v = is_int_elem_v<T> && sizeof(T) <= 4;
template <class S, class T>
concept CompToScalar =
    !comp_converts_v<T> && (std::is_same_v<S, T> || std::is_same_v<S, bool> || (VecToScalar<S> && (!is_soft_half_v<T> || is_int_elem_v<S>)));
// ... and implicitly. half to float and double as well: `c ? h.x : 1.0` needs one of
// them, as the operator ?: of C++ does not know half.
template <class S, class T>
concept CompWidens = std::is_same_v<S, T> || (is_half_elem_v<T> && std::is_floating_point_v<S>);
// HLSL vectors that an element T converts to implicitly and that cannot hold it.
// C++ would give `c ? v.xy : ints` their type and cut the values. The proxies
// declare a conversion back from them, which is an error to use: as both ways
// exist, C++ rejects the ?:. (A deleted one would not count for clang.)
template <class V, class T, class Lg>
inline constexpr bool cuts_v = false;
template <int N, class U, class T>
inline constexpr bool cuts_v<fvec<N, U, hlsl::lang_tag>, T, hlsl::lang_tag> = !std::is_same_v<common_elem_t<T, U, hlsl::lang_tag>, U>;
template <int N, class T>
inline constexpr bool cuts_v<bvec<N, hlsl::lang_tag>, T, hlsl::lang_tag> = true;
// ... and scalars next to one component (c ? i.x : b is an int). Not uint next to
// an int, because literals are ints: `c ? u.x : 0`.
template <class T>
inline constexpr bool cuts_v<bool, T, hlsl::lang_tag> = comp_converts_v<T> && !std::is_same_v<T, bool>;
template <class T>
inline constexpr bool cuts_v<std::int16_t, T, hlsl::lang_tag> = comp_converts_v<T> && sizeof(T) == 4;
template <class T>
inline constexpr bool cuts_v<std::uint16_t, T, hlsl::lang_tag> = comp_converts_v<T> && sizeof(T) == 4;
// Assignment to one component (v.x = s): what the constructors accept, but
// GLSL has no implicit float or bool -> int conversion (ivec.x = 2.5 fails),
// and none from uint to int (ivec.x = 2u fails; uvec.x = 2 converts)
template <class V, class T>
inline constexpr bool unsigned_to_signed_v =
    std::is_unsigned_v<V> && std::is_signed_v<T> && sizeof(T) >= 4 && sizeof(V) >= sizeof(T);
template <class S, class T, class Lg>
concept CompAssign =
    CvtScalar<S, T> &&
    (!is_glsl_v<Lg> || !is_int_elem_v<T> ||
     (std::is_integral_v<typename scalar_value<std::remove_cvref_t<S>>::type> &&
      !std::is_same_v<typename scalar_value<std::remove_cvref_t<S>>::type, bool> &&
      !unsigned_to_signed_v<typename scalar_value<std::remove_cvref_t<S>>::type, T>));

template <class V>
using vec_elem_t = typename vec_traits<std::remove_cvref_t<V>>::elem;
template <class V>
using vec_lang_t = typename vec_traits<std::remove_cvref_t<V>>::lang;

template <class V>
inline constexpr bool is_fvec_v = false;
template <int N, class T, class Lg>
inline constexpr bool is_fvec_v<fvec<N, T, Lg>> = true;
// HLSL cuts a wider vector short. From a swizzle or element list only casts and
// assignments do (a2 = v.xyz): with an implicit conversion hash(v.xyz) would be
// ambiguous for a function overloaded for float2 and float3.
template <class V, int N, class Lg>
concept CutProxy = std::is_same_v<Lg, hlsl::lang_tag> && !is_fvec_v<V> &&
                   (((vec_size_v<V> > N) && std::is_same_v<vec_lang_t<V>, Lg>) || (BoolVecOf<V, Lg> && (bvec_size_v<V> > N)));

// The vector type a vector-like operand (vector or swizzle) computes in;
// M overrides the width
template <class V, int M = vec_size_v<V>>
using vec_t = fvec<M, vec_elem_t<V>, vec_lang_t<V>>;
// V is a vector or swizzle computing as W (false for scalars)
template <class V, class W>
constexpr bool vec_is() {
    if constexpr (vec_size_v<V> >= 2) {
        return std::is_same_v<vec_t<V>, W>;
    } else {
        return false;
    }
}

template <class V>
SHADER_MATH_INLINE decltype(auto) to_vec(const V& t) {
    return vec_traits<std::remove_cvref_t<V>>::get(t);
}


// Component-list constructors (GLSL vec3(v2, w2) / mat2(v4), HLSL
// float2x2(v2, 3.0, 4.0)): the components an argument contributes, -1 when it
// is not a scalar, a vector of language Lg whose elements convert to T
// (constructors convert: float4(v2, h2) mixes float and half), or, where Mat
// allows it, such a matrix
template <class T, class Lg, bool Mat, class A>
constexpr int ctor_arg_size() {
    if constexpr (vec_size_v<A> >= 2) {
        return CvtScalar<vec_elem_t<A>, T> && std::is_same_v<vec_lang_t<A>, Lg>
                   ? vec_size_v<A>
                   : -1;
    } else if constexpr (bvec_size_v<A> >= 2) {
        return std::is_same_v<bvec_lang_t<A>, Lg> ? bvec_size_v<A> : -1;
    } else if constexpr (mat_size_v<A> > 0) {
        using MT = mat_traits<std::remove_cvref_t<A>>;
        return Mat && CvtScalar<typename MT::elem, T> && std::is_same_v<typename MT::lang, Lg>
                   ? MT::size
                   : -1;
    } else {
        return CvtScalar<A, T> ? 1 : -1;
    }
}
// 1: the arguments supply exactly Need components; 2: more, every argument
// contributing and only the last one cut short (the GLSL rule); 0: neither
template <int Need, class T, class Lg, bool Mat, class... As>
constexpr int ctor_fill() {
    if constexpr (sizeof...(As) == 0) {
        return 0;
    } else {
        constexpr int sizes[] = {ctor_arg_size<T, Lg, Mat, As>()...};
        int total = 0;
        for (int n : sizes) {
            if (n < 0) return 0;
            total += n;
        }
        if (total == Need) return 1;
        return total > Need && total - sizes[sizeof...(As) - 1] < Need ? 2 : 0;
    }
}
// At least one vector argument (all-scalar lists have their own constructors)
template <class... As>
inline constexpr bool any_vector_arg = ((vec_size_v<As> >= 2 || bvec_size_v<As> >= 2) || ...);
template <class... As>
inline constexpr bool any_matrix_arg = ((mat_size_v<As> > 0) || ...);
// A vector or matrix argument whose element type is not T
template <class T, class A>
constexpr bool foreign_elem() {
    if constexpr (vec_size_v<A> >= 2) {
        return !std::is_same_v<vec_elem_t<A>, T>;
    } else if constexpr (bvec_size_v<A> >= 2) {
        return true;
    } else if constexpr (mat_size_v<A> > 0) {
        return !std::is_same_v<typename mat_traits<std::remove_cvref_t<A>>::elem, T>;
    } else {
        return false;
    }
}
template <class T, class... As>
inline constexpr bool any_foreign_elem = (foreign_elem<T, As>() || ...);
// The first n components of the arguments, in order
template <class T, class A>
SHADER_MATH_INLINE void put_components(T* out, int& k, int n, const A& a) {
    if constexpr (vec_size_v<A> >= 2) {
#if defined(SHADER_MATH_ISA_NEON) && defined(_MSC_VER) && !defined(__clang__)
        // A 16-bit integer converted lane by lane: with /GL, MSVC for ARM64
        // (seen in 19.52) reads it as 32 bits, so convert the whole register
        constexpr bool whole = is_int_elem_v<vec_elem_t<A>> && sizeof(vec_elem_t<A>) == 2;
        const fvec<vec_size_v<A>, std::conditional_t<whole, T, vec_elem_t<A>>, vec_lang_t<A>> v(to_vec(a));
#else
        const auto v = to_vec(a);
#endif
        for (int i = 0; i < vec_size_v<A> && k < n; ++i) out[k++] = elem_cast<T>(v[i]);
    } else if constexpr (bvec_size_v<A> >= 2) {
        const auto v = to_bvec(a);
        for (int i = 0; i < bvec_size_v<A> && k < n; ++i) out[k++] = v[i] ? T(1.0f) : T(0.0f);
    } else if constexpr (mat_size_v<A> > 0) {
        using MT = mat_traits<std::remove_cvref_t<A>>;
        for (int i = 0; i < MT::size && k < n; ++i) out[k++] = elem_cast<T>(MT::at(a, i));
    } else if (k < n) {
        out[k++] = elem_cast<T>(a);
    }
}
template <class T, class... As>
SHADER_MATH_INLINE void gather_components(T* out, int n, const As&... as) {
    int k = 0;
    (put_components<T>(out, k, n, as), ...);
}

// f(a, b) on one component (v.x += s, v.x++, m._11--). Integers compute in
// the vector operators, which wrap and define the division (no overflow that
// C++ leaves undefined, no trap); the others compute directly.
template <class T, class F>
SHADER_MATH_INLINE T lane_apply(const T& a, const T& b, F f) {
    if constexpr (is_int_elem_v<T>)
        return f(fvec<2, T, lane_tag>(a), fvec<2, T, lane_tag>(b))[0];
    else
        return static_cast<T>(f(a, b));
}
#define SHADER_MATH_LANE_OP(sym) [](const auto& x_, const auto& y_) { return x_ sym y_; }

}  // namespace detail
}  // namespace shader_math
