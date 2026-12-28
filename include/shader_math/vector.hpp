// Vector types of both language namespaces.
//   detail::fvec<N, T, Lg> is one template for both languages; Lg is the
//   language tag (hlsl::lang_tag / glsl::lang_tag), so hlsl::float3 and
//   glsl::vec3 are distinct types with the same layout and arithmetic.
//   The tag also makes the language namespace an associated namespace: a
//   language's operators and functions are found by ADL on its own vectors
//   only. Conversion between the languages is explicit.
//   bvec<N, Lg> is the comparison-result type (mask register, no arithmetic);
//   it is shared by float and half vectors (half comparisons widen to f32).
// Full swizzle support via proxy members (read: implicit conversion,
// write: constrained operator=; duplicate/out-of-range writes do not compile).
// Storage is always a 4-lane register. Lanes >= N are unspecified (splats,
// scalar operands and division leave arbitrary values, NaN included), so
// every operation must read lanes [0, N) only (tests/test_pad_lanes.cpp).
#pragma once

#include <cmath>
#include <concepts>
#include <cstdint>
#include <cstring>
#include <initializer_list>
#include <limits>
#include <type_traits>
#include <utility>

#include "simd.hpp"

#if defined(min) || defined(max)
#  error "shader-math: min/max are defined as macros (windows.h?); define NOMINMAX first"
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
template <int N, class Lg>
struct bvec;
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
template <class T>
SHADER_MATH_INLINE vreg<T> from_f32_regs(freg f) {
    if constexpr (std::is_same_v<T, float>)
        return f;
    else if constexpr (is_int_elem_v<T>)
        return vops<T>::from_f32(f);
    else
        return vops<T>::narrow(f);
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
// Assignment to one component (v.x = s): what the constructors accept, but
// GLSL has no implicit float or bool -> int conversion (ivec.x = 2.5 fails)
template <class S, class T, class Lg>
concept CompAssign =
    CvtScalar<S, T> &&
    (!is_glsl_v<Lg> || !is_int_elem_v<T> ||
     (std::is_integral_v<typename scalar_value<std::remove_cvref_t<S>>::type> &&
      !std::is_same_v<typename scalar_value<std::remove_cvref_t<S>>::type, bool>));

template <class V>
using vec_elem_t = typename vec_traits<std::remove_cvref_t<V>>::elem;
template <class V>
using vec_lang_t = typename vec_traits<std::remove_cvref_t<V>>::lang;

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
        const auto v = to_vec(a);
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

template <int... Is>
constexpr bool swz_unique() {
    constexpr int n = static_cast<int>(sizeof...(Is));
    const int a[n] = {Is...};
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            if (a[i] == a[j]) return false;
    return true;
}

// c ? v.xy : v.yx. The two proxies are different types, and ?: needs exactly
// one of them to convert to the other: to the one whose repeated lanes the
// other repeats too, and to the later (width, lanes) if both ways would do.
template <int... Is>
struct lane_list {};
template <int... Is, int... Js>
constexpr bool swz_fits(lane_list<Is...>, lane_list<Js...>) {
    constexpr int n = static_cast<int>(sizeof...(Is));
    const int a[n] = {Is...}, b[n] = {Js...};
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            if (b[i] == b[j] && a[i] != a[j]) return false;
    return true;
}
template <int... Is, int... Js>
constexpr bool swz_converts(int from, lane_list<Is...> is, int to, lane_list<Js...> js) {
    if (!swz_fits(is, js)) return false;
    if (!swz_fits(js, is)) return true;
    constexpr int n = static_cast<int>(sizeof...(Is));
    const int a[n] = {Is...}, b[n] = {Js...};
    if (from != to) return from < to;
    for (int i = 0; i < n; ++i)
        if (a[i] != b[i]) return a[i] < b[i];
    return false;
}

// ---- swizzles of swizzles (v.xy.yx), opt-in -------------------------------
// GLSL / HLSL read any swizzle of a swizzle. Here the nested members exist
// only under SHADER_MATH_NESTED_SWIZZLE, and only on 2- and 3-component
// swizzles: they multiply the member count of every vector type (about 2x the
// front-end time of a TU that includes the library), and on 4-component ones
// another order of magnitude. Write vec4(v.wzyx).xy there.
#if defined(SHADER_MATH_NESTED_SWIZZLE)

// Read-only proxy for a nested swizzle; Js are lanes of the original
// register, already composed. Assignment is deleted: a trivial copy would
// overwrite the whole register.
template <class T, int N, class Lg, int... Js>
struct SHADER_MATH_MAY_ALIAS nswz {
    static constexpr int K = static_cast<int>(sizeof...(Js));
    T d[N == 1 ? 1 : 4];

    nswz() = default;
    nswz(const nswz&) = default;
    nswz& operator=(const nswz&) = delete;

    SHADER_MATH_INLINE operator T() const
        requires(K == 1 && comp_converts_v<T>)
    {
        constexpr int j[] = {Js...};
        return d[j[0]];
    }
    template <class S>
        requires(K == 1 && CompToScalar<S, T>)
    SHADER_MATH_INLINE explicit(!CompWidens<S, T>) operator S() const {
        constexpr int j[] = {Js...};
        return elem_cast<S>(d[j[0]]);
    }
    SHADER_MATH_INLINE operator fvec<(K >= 2 ? K : 2), T, Lg>() const
        requires(K >= 2)
    {
        return fvec<(K >= 2 ? K : 2), T, Lg>(d[Js]...);
    }
    SHADER_MATH_INLINE T operator[](int i) const
        requires(K >= 2)
    {
        constexpr int j[] = {Js...};
        return d[j[i]];
    }
};

// Storage of a swizzle proxy: the register bytes it overlays, plus the nested
// members of 2- and 3-component swizzles. I0, I1 (, I2) are the register
// lanes of the enclosing swizzle; the members name them directly, since an
// array lookup there costs a constant evaluation per member (tens of
// thousands per TU).
template <int M, class T, int N, class Lg, int... Is>
struct SHADER_MATH_MAY_ALIAS swz_store {
    T d[N == 1 ? 1 : 4];
};

#  define SM_NW1(name, i0) ::shader_math::detail::nswz<T, N, Lg, I##i0> name;
#  define SM_NW2(name, i0, i1) ::shader_math::detail::nswz<T, N, Lg, I##i0, I##i1> name;
#  define SM_NW3(name, i0, i1, i2) \
      ::shader_math::detail::nswz<T, N, Lg, I##i0, I##i1, I##i2> name;
#  define SM_NW4(name, i0, i1, i2, i3) \
      ::shader_math::detail::nswz<T, N, Lg, I##i0, I##i1, I##i2, I##i3> name;
// two-letter set (L0, L1); the parameters never share a spelling with the
// pasted letters, which arrive as arguments
#  define SM_NA2_2(pre, i0, L0, L1) SM_NW2(pre##L0, i0, 0) SM_NW2(pre##L1, i0, 1)
#  define SM_NA2_3(pre, i0, i1, L0, L1) SM_NW3(pre##L0, i0, i1, 0) SM_NW3(pre##L1, i0, i1, 1)
#  define SM_NA2_P3(pre, i0, L0, L1) \
      SM_NA2_3(pre##L0, i0, 0, L0, L1) SM_NA2_3(pre##L1, i0, 1, L0, L1)
#  define SM_NA2_4(pre, i0, i1, i2, L0, L1) \
      SM_NW4(pre##L0, i0, i1, i2, 0) SM_NW4(pre##L1, i0, i1, i2, 1)
#  define SM_NA2_P4(pre, i0, i1, L0, L1) \
      SM_NA2_4(pre##L0, i0, i1, 0, L0, L1) SM_NA2_4(pre##L1, i0, i1, 1, L0, L1)
#  define SM_NA2_C4(pre, i0, L0, L1) \
      SM_NA2_P4(pre##L0, i0, 0, L0, L1) SM_NA2_P4(pre##L1, i0, 1, L0, L1)
#  define SM_NGEN2(L0, L1)                                \
      SM_NW1(L0, 0) SM_NW1(L1, 1)                         \
      SM_NA2_2(L0, 0, L0, L1) SM_NA2_2(L1, 1, L0, L1)     \
      SM_NA2_P3(L0, 0, L0, L1) SM_NA2_P3(L1, 1, L0, L1)   \
      SM_NA2_C4(L0, 0, L0, L1) SM_NA2_C4(L1, 1, L0, L1)
// three-letter set (L0, L1, L2)
#  define SM_NA3_2(pre, i0, L0, L1, L2) \
      SM_NW2(pre##L0, i0, 0) SM_NW2(pre##L1, i0, 1) SM_NW2(pre##L2, i0, 2)
#  define SM_NA3_3(pre, i0, i1, L0, L1, L2) \
      SM_NW3(pre##L0, i0, i1, 0) SM_NW3(pre##L1, i0, i1, 1) SM_NW3(pre##L2, i0, i1, 2)
#  define SM_NA3_P3(pre, i0, L0, L1, L2)                                        \
      SM_NA3_3(pre##L0, i0, 0, L0, L1, L2) SM_NA3_3(pre##L1, i0, 1, L0, L1, L2) \
      SM_NA3_3(pre##L2, i0, 2, L0, L1, L2)
#  define SM_NA3_4(pre, i0, i1, i2, L0, L1, L2)                     \
      SM_NW4(pre##L0, i0, i1, i2, 0) SM_NW4(pre##L1, i0, i1, i2, 1) \
      SM_NW4(pre##L2, i0, i1, i2, 2)
#  define SM_NA3_P4(pre, i0, i1, L0, L1, L2)                                            \
      SM_NA3_4(pre##L0, i0, i1, 0, L0, L1, L2) SM_NA3_4(pre##L1, i0, i1, 1, L0, L1, L2) \
      SM_NA3_4(pre##L2, i0, i1, 2, L0, L1, L2)
#  define SM_NA3_C4(pre, i0, L0, L1, L2)                                          \
      SM_NA3_P4(pre##L0, i0, 0, L0, L1, L2) SM_NA3_P4(pre##L1, i0, 1, L0, L1, L2) \
      SM_NA3_P4(pre##L2, i0, 2, L0, L1, L2)
#  define SM_NGEN3(L0, L1, L2)                                                             \
      SM_NW1(L0, 0) SM_NW1(L1, 1) SM_NW1(L2, 2)                                            \
      SM_NA3_2(L0, 0, L0, L1, L2) SM_NA3_2(L1, 1, L0, L1, L2) SM_NA3_2(L2, 2, L0, L1, L2)  \
      SM_NA3_P3(L0, 0, L0, L1, L2) SM_NA3_P3(L1, 1, L0, L1, L2)                            \
      SM_NA3_P3(L2, 2, L0, L1, L2)                                                         \
      SM_NA3_C4(L0, 0, L0, L1, L2) SM_NA3_C4(L1, 1, L0, L1, L2)                            \
      SM_NA3_C4(L2, 2, L0, L1, L2)
// one component: v.x.xxx
template <class T, int N, class Lg, int I0>
struct SHADER_MATH_MAY_ALIAS swz_store<1, T, N, Lg, I0> {
    union {
        T d[N == 1 ? 1 : 4];
        SM_NW1(x, 0) SM_NW2(xx, 0, 0) SM_NW3(xxx, 0, 0, 0) SM_NW4(xxxx, 0, 0, 0, 0)
        SM_NW1(r, 0) SM_NW2(rr, 0, 0) SM_NW3(rrr, 0, 0, 0) SM_NW4(rrrr, 0, 0, 0, 0)
    };
};
template <class T, int N, class Lg, int I0, int I1>
struct SHADER_MATH_MAY_ALIAS swz_store<2, T, N, Lg, I0, I1> {
    union {
        T d[N == 1 ? 1 : 4];
        SM_NGEN2(x, y) SM_NGEN2(r, g)
    };
};
template <class T, int N, class Lg, int I0, int I1, int I2>
struct SHADER_MATH_MAY_ALIAS swz_store<3, T, N, Lg, I0, I1, I2> {
    union {
        T d[N == 1 ? 1 : 4];
        SM_NGEN3(x, y, z) SM_NGEN3(r, g, b)
    };
};
template <class T, int N, int I0, int I1>
struct SHADER_MATH_MAY_ALIAS swz_store<2, T, N, glsl::lang_tag, I0, I1> {
    using Lg = glsl::lang_tag;
    union {
        T d[N == 1 ? 1 : 4];
        SM_NGEN2(x, y) SM_NGEN2(r, g) SM_NGEN2(s, t)
    };
};
template <class T, int N, int I0, int I1, int I2>
struct SHADER_MATH_MAY_ALIAS swz_store<3, T, N, glsl::lang_tag, I0, I1, I2> {
    using Lg = glsl::lang_tag;
    union {
        T d[N == 1 ? 1 : 4];
        SM_NGEN3(x, y, z) SM_NGEN3(r, g, b) SM_NGEN3(s, t, p)
    };
};
#  undef SM_NW1
#  undef SM_NW2
#  undef SM_NW3
#  undef SM_NW4
#  undef SM_NA2_2
#  undef SM_NA2_3
#  undef SM_NA2_P3
#  undef SM_NA2_4
#  undef SM_NA2_P4
#  undef SM_NA2_C4
#  undef SM_NGEN2
#  undef SM_NA3_2
#  undef SM_NA3_3
#  undef SM_NA3_P3
#  undef SM_NA3_4
#  undef SM_NA3_P4
#  undef SM_NA3_C4
#  undef SM_NGEN3
#endif

// The float of the opt-in syntax headers (syntax.hpp)
template <class Lg>
struct shader_float;
template <class S>
inline constexpr bool is_shader_float_v = false;
template <class Lg>
inline constexpr bool is_shader_float_v<shader_float<Lg>> = true;

// Swizzle proxy. Lives inside fvec's union; d overlays the register storage.
// T = element type, N = parent vector width, Lg = language tag,
// Is... = selected component indices.
template <class T, int N, class Lg, int... Is>
struct SHADER_MATH_MAY_ALIAS swz
#if defined(SHADER_MATH_NESTED_SWIZZLE)
    : swz_store<static_cast<int>(sizeof...(Is)), T, N, Lg, Is...>
#endif
{
    static constexpr int M = static_cast<int>(sizeof...(Is));
    static constexpr int idx[M] = {Is...};
    static constexpr bool writable = swz_unique<Is...>();
#if defined(SHADER_MATH_NESTED_SWIZZLE)
    using swz_store<M, T, N, Lg, Is...>::d;
#else
    T d[N == 1 ? 1 : 4];
#endif

    // Trivial copy (a proxy passed by value, e.g. float3(v.x, v.y, v.z)) is
    // declared explicitly because the copy assignment below is user-defined.
    swz() = default;
    swz(const swz&) = default;
    // ---- reads --------------------------------------------------------
    SHADER_MATH_INLINE operator T() const
        requires(M == 1 && comp_converts_v<T>)
    {
        return d[idx[0]];
    }
    // f(v.x) for an inout / out parameter: void f(float& s)
    // (or shader_float&, which float is between the syntax headers)
    SHADER_MATH_INLINE operator T&() &
        requires(M == 1 && writable && comp_converts_v<T>)
    {
        return d[idx[0]];
    }
    template <class S>
        requires(M == 1 && writable && !comp_converts_v<T> &&
                 (std::is_same_v<S, T> || (std::is_same_v<S, shader_float<Lg>> && std::is_same_v<T, float>)))
    SHADER_MATH_INLINE operator S&() & {
        return reinterpret_cast<S&>(d[idx[0]]);
    }
    // the software half converts to float itself; a cast of the proxy would
    // need two user-defined conversions
    template <class F>
        requires(M == 1 && is_soft_half_v<T> && std::is_floating_point_v<F>)
    SHADER_MATH_INLINE explicit operator F() const {
        return static_cast<F>(static_cast<float>(d[idx[0]]));
    }
    // Width is clamped in the *declaration* so that fvec<1, ...> is never named:
    // MSVC instantiates member declaration types while building the enclosing
    // class, which would trip fvec's width static_assert for M == 1 swizzles.
    // The requires-clause still limits the operator to M >= 2.
    SHADER_MATH_INLINE operator fvec<(M >= 2 ? M : 2), T, Lg>() const
        requires(M >= 2)
    {
        return fvec<(M >= 2 ? M : 2), T, Lg>(d[Is]...);
    }

    // the other swizzle of a ?:
    template <int N2, int... Js>
        requires(M >= 2 && sizeof...(Js) == sizeof...(Is) &&
                 swz_converts(N, lane_list<Is...>{}, N2, lane_list<Js...>{}))
    SHADER_MATH_INLINE operator swz<T, N2, Lg, Js...>() const {
        swz<T, N2, Lg, Js...> r{};
        ((r.d[Js] = d[Is]), ...);
        return r;
    }

    // the first component (float(v.zyx)), as for vectors; of a single floating
    // component, the value itself implicitly and int(v.x) explicitly
    template <class S>
        requires(M >= 2 ? VecToScalar<S> : CompToScalar<S, T>)
    SHADER_MATH_INLINE explicit(M >= 2 || !CompWidens<S, T>) operator S() const {
        return elem_cast<S>(d[idx[0]]);
    }

    // v.zyx[i]
    SHADER_MATH_INLINE T operator[](int i) const
        requires(M >= 2)
    {
        return d[idx[i]];
    }
    SHADER_MATH_INLINE T& operator[](int i)
        requires(M >= 2 && writable)
    {
        return d[idx[i]];
    }

    // ---- writes (constraint-based: misuse is a compile error) ----------
    template <class S>
        requires(M == 1 && writable && CompAssign<S, T, Lg>)
    SHADER_MATH_INLINE swz& operator=(const S& s) {
        d[idx[0]] = elem_cast<T>(s);
        return *this;
    }
    // HLSL: the first component of a vector or matrix
    template <class S>
        requires(M == 1 && writable && !is_glsl_v<Lg> && (ctor_arg_size<T, Lg, true, S>() > 1))
    SHADER_MATH_INLINE swz& operator=(const S& s) {
        int k = 0;
        put_components<T>(&d[idx[0]], k, 1, s);
        return *this;
    }
    SHADER_MATH_INLINE swz& operator=(const fvec<(M >= 2 ? M : 2), T, Lg>& v)
        requires(M >= 2 && writable)
    {
        T t[4];
        vops<T>::store4(v.q_, t);
        int k = 0;
        ((d[Is] = t[k++]), ...);
        return *this;
    }
    SHADER_MATH_INLINE swz& operator=(const swz& o)
        requires(writable)
    {
        if constexpr (M == 1) {
            d[idx[0]] = o.d[idx[0]];
        } else {
            *this = fvec<M, T, Lg>(o);  // gather first: handles aliasing (v.xy = v.yx)
        }
        return *this;
    }
    template <int N2, int... Js>
    SHADER_MATH_INLINE swz& operator=(const swz<T, N2, Lg, Js...>& o)
        requires(static_cast<int>(sizeof...(Js)) == M && M >= 2 && writable)
    {
        return *this = fvec<M, T, Lg>(o);
    }

    // ---- compound assignment (HLSL: the operators of hlsl.hpp) ---------
#define SM_SWZ_COMPOUND(sym)                                     \
    template <class S>                                           \
        requires(is_glsl_v<Lg> && M == 1 && writable && CompAssign<S, T, Lg>) \
    SHADER_MATH_INLINE swz& operator sym##=(const S& s) {        \
        d[idx[0]] sym## = elem_cast<T>(s);                       \
        return *this;                                            \
    }                                                            \
    template <class V>                                           \
    SHADER_MATH_INLINE swz& operator sym##=(const V& v)          \
        requires(is_glsl_v<Lg> && M >= 2 && writable)            \
    {                                                            \
        *this = fvec<M, T, Lg>(*this) sym v;                     \
        return *this;                                            \
    }

    SM_SWZ_COMPOUND(+)
    SM_SWZ_COMPOUND(-)
    SM_SWZ_COMPOUND(*)
    SM_SWZ_COMPOUND(/)
#undef SM_SWZ_COMPOUND

    // ++ / -- add or subtract 1 in the selected components (v.x++, v.xy++)
#define SM_SWZ_STEP(sym)                                         \
    SHADER_MATH_INLINE swz& operator sym##sym()                  \
        requires writable                                        \
    {                                                            \
        *this sym## = T(1.0f);                                   \
        return *this;                                            \
    }                                                            \
    SHADER_MATH_INLINE auto operator sym##sym(int)               \
        requires writable                                        \
    {                                                            \
        if constexpr (M == 1) {                                  \
            const T old = d[idx[0]];                             \
            d[idx[0]] = old sym T(1.0f);                         \
            return old;                                          \
        } else {                                                 \
            const fvec<M, T, Lg> old(*this);                     \
            *this = old sym T(1.0f);                             \
            return old;                                          \
        }                                                        \
    }
    SM_SWZ_STEP(+)
    SM_SWZ_STEP(-)
#undef SM_SWZ_STEP
};

// ---- swizzle member generation ------------------------------------------
// A vector of width K declares every swizzle of 1 to 4 components over its
// first K letters of each set (xyzw, rgba and, for glsl, stpq), so a
// component past the width (float2(...).z) is not a member at all. Swizzles
// that select the same lanes share one proxy type, whichever set names them.
// The letters arrive as arguments L0..; the parameters (pre, i0..i2, L0..L3)
// never share a spelling with them.
#define SM_SW1(name, i0) ::shader_math::detail::swz<T, N, Lg, i0> name;
#define SM_SW2(name, i0, i1) ::shader_math::detail::swz<T, N, Lg, i0, i1> name;
#define SM_SW3(name, i0, i1, i2) ::shader_math::detail::swz<T, N, Lg, i0, i1, i2> name;
#define SM_SW4(name, i0, i1, i2, i3) ::shader_math::detail::swz<T, N, Lg, i0, i1, i2, i3> name;

#define SM_S2_R2(pre, i0, L0, L1) \
    SM_SW2(pre##L0, i0, 0)        \
    SM_SW2(pre##L1, i0, 1)
#define SM_S2_R3(pre, i0, i1, L0, L1) \
    SM_SW3(pre##L0, i0, i1, 0)        \
    SM_SW3(pre##L1, i0, i1, 1)
#define SM_S2_P3(pre, i0, L0, L1)    \
    SM_S2_R3(pre##L0, i0, 0, L0, L1) \
    SM_S2_R3(pre##L1, i0, 1, L0, L1)
#define SM_S2_R4(pre, i0, i1, i2, L0, L1) \
    SM_SW4(pre##L0, i0, i1, i2, 0)        \
    SM_SW4(pre##L1, i0, i1, i2, 1)
#define SM_S2_P4(pre, i0, i1, L0, L1)    \
    SM_S2_R4(pre##L0, i0, i1, 0, L0, L1) \
    SM_S2_R4(pre##L1, i0, i1, 1, L0, L1)
#define SM_S2_C4(pre, i0, L0, L1)    \
    SM_S2_P4(pre##L0, i0, 0, L0, L1) \
    SM_S2_P4(pre##L1, i0, 1, L0, L1)
#define SM_SGEN2(L0, L1)    \
    SM_SW1(L0, 0)           \
    SM_SW1(L1, 1)           \
    SM_S2_R2(L0, 0, L0, L1) \
    SM_S2_R2(L1, 1, L0, L1) \
    SM_S2_P3(L0, 0, L0, L1) \
    SM_S2_P3(L1, 1, L0, L1) \
    SM_S2_C4(L0, 0, L0, L1) \
    SM_S2_C4(L1, 1, L0, L1)

#define SM_S3_R2(pre, i0, L0, L1, L2) \
    SM_SW2(pre##L0, i0, 0)            \
    SM_SW2(pre##L1, i0, 1)            \
    SM_SW2(pre##L2, i0, 2)
#define SM_S3_R3(pre, i0, i1, L0, L1, L2) \
    SM_SW3(pre##L0, i0, i1, 0)            \
    SM_SW3(pre##L1, i0, i1, 1)            \
    SM_SW3(pre##L2, i0, i1, 2)
#define SM_S3_P3(pre, i0, L0, L1, L2)    \
    SM_S3_R3(pre##L0, i0, 0, L0, L1, L2) \
    SM_S3_R3(pre##L1, i0, 1, L0, L1, L2) \
    SM_S3_R3(pre##L2, i0, 2, L0, L1, L2)
#define SM_S3_R4(pre, i0, i1, i2, L0, L1, L2) \
    SM_SW4(pre##L0, i0, i1, i2, 0)            \
    SM_SW4(pre##L1, i0, i1, i2, 1)            \
    SM_SW4(pre##L2, i0, i1, i2, 2)
#define SM_S3_P4(pre, i0, i1, L0, L1, L2)    \
    SM_S3_R4(pre##L0, i0, i1, 0, L0, L1, L2) \
    SM_S3_R4(pre##L1, i0, i1, 1, L0, L1, L2) \
    SM_S3_R4(pre##L2, i0, i1, 2, L0, L1, L2)
#define SM_S3_C4(pre, i0, L0, L1, L2)    \
    SM_S3_P4(pre##L0, i0, 0, L0, L1, L2) \
    SM_S3_P4(pre##L1, i0, 1, L0, L1, L2) \
    SM_S3_P4(pre##L2, i0, 2, L0, L1, L2)
#define SM_SGEN3(L0, L1, L2)    \
    SM_SW1(L0, 0)               \
    SM_SW1(L1, 1)               \
    SM_SW1(L2, 2)               \
    SM_S3_R2(L0, 0, L0, L1, L2) \
    SM_S3_R2(L1, 1, L0, L1, L2) \
    SM_S3_R2(L2, 2, L0, L1, L2) \
    SM_S3_P3(L0, 0, L0, L1, L2) \
    SM_S3_P3(L1, 1, L0, L1, L2) \
    SM_S3_P3(L2, 2, L0, L1, L2) \
    SM_S3_C4(L0, 0, L0, L1, L2) \
    SM_S3_C4(L1, 1, L0, L1, L2) \
    SM_S3_C4(L2, 2, L0, L1, L2)

#define SM_S4_R2(pre, i0, L0, L1, L2, L3) \
    SM_SW2(pre##L0, i0, 0)                \
    SM_SW2(pre##L1, i0, 1)                \
    SM_SW2(pre##L2, i0, 2)                \
    SM_SW2(pre##L3, i0, 3)
#define SM_S4_R3(pre, i0, i1, L0, L1, L2, L3) \
    SM_SW3(pre##L0, i0, i1, 0)                \
    SM_SW3(pre##L1, i0, i1, 1)                \
    SM_SW3(pre##L2, i0, i1, 2)                \
    SM_SW3(pre##L3, i0, i1, 3)
#define SM_S4_P3(pre, i0, L0, L1, L2, L3)    \
    SM_S4_R3(pre##L0, i0, 0, L0, L1, L2, L3) \
    SM_S4_R3(pre##L1, i0, 1, L0, L1, L2, L3) \
    SM_S4_R3(pre##L2, i0, 2, L0, L1, L2, L3) \
    SM_S4_R3(pre##L3, i0, 3, L0, L1, L2, L3)
#define SM_S4_R4(pre, i0, i1, i2, L0, L1, L2, L3) \
    SM_SW4(pre##L0, i0, i1, i2, 0)                \
    SM_SW4(pre##L1, i0, i1, i2, 1)                \
    SM_SW4(pre##L2, i0, i1, i2, 2)                \
    SM_SW4(pre##L3, i0, i1, i2, 3)
#define SM_S4_P4(pre, i0, i1, L0, L1, L2, L3)    \
    SM_S4_R4(pre##L0, i0, i1, 0, L0, L1, L2, L3) \
    SM_S4_R4(pre##L1, i0, i1, 1, L0, L1, L2, L3) \
    SM_S4_R4(pre##L2, i0, i1, 2, L0, L1, L2, L3) \
    SM_S4_R4(pre##L3, i0, i1, 3, L0, L1, L2, L3)
#define SM_S4_C4(pre, i0, L0, L1, L2, L3)    \
    SM_S4_P4(pre##L0, i0, 0, L0, L1, L2, L3) \
    SM_S4_P4(pre##L1, i0, 1, L0, L1, L2, L3) \
    SM_S4_P4(pre##L2, i0, 2, L0, L1, L2, L3) \
    SM_S4_P4(pre##L3, i0, 3, L0, L1, L2, L3)
#define SM_SGEN4(L0, L1, L2, L3)    \
    SM_SW1(L0, 0)                   \
    SM_SW1(L1, 1)                   \
    SM_SW1(L2, 2)                   \
    SM_SW1(L3, 3)                   \
    SM_S4_R2(L0, 0, L0, L1, L2, L3) \
    SM_S4_R2(L1, 1, L0, L1, L2, L3) \
    SM_S4_R2(L2, 2, L0, L1, L2, L3) \
    SM_S4_R2(L3, 3, L0, L1, L2, L3) \
    SM_S4_P3(L0, 0, L0, L1, L2, L3) \
    SM_S4_P3(L1, 1, L0, L1, L2, L3) \
    SM_S4_P3(L2, 2, L0, L1, L2, L3) \
    SM_S4_P3(L3, 3, L0, L1, L2, L3) \
    SM_S4_C4(L0, 0, L0, L1, L2, L3) \
    SM_S4_C4(L1, 1, L0, L1, L2, L3) \
    SM_S4_C4(L2, 2, L0, L1, L2, L3) \
    SM_S4_C4(L3, 3, L0, L1, L2, L3)

// ---- fvec -----------------------------------------------------------------
// The register and the swizzle members share one union, so each language's
// swizzle set lives in the storage specialization for its tag. The copy
// operations are user-provided: implicit ones would make the compiler resolve
// the copy operations of every swizzle member (front-end time).
template <int N, class T, class Lg>
struct fvec_store;
#define SM_FVEC_STORE(W, LANG, MEMBERS)                                     \
    template <class T>                                                      \
    struct fvec_store<W, T, LANG> {                                         \
        static constexpr int N = W;                                         \
        using Lg = LANG;                                                    \
        union {                                                             \
            vreg<T> q_;                                                     \
            T comp_[4];                                                     \
            MEMBERS                                                         \
        };                                                                  \
        SHADER_MATH_INLINE explicit fvec_store(vreg<T> r) : q_(r) {}        \
        SHADER_MATH_INLINE fvec_store(const fvec_store& o) : q_(o.q_) {}    \
        SHADER_MATH_INLINE fvec_store& operator=(const fvec_store& o) {     \
            q_ = o.q_;                                                      \
            return *this;                                                   \
        }                                                                   \
    };
SM_FVEC_STORE(2, hlsl::lang_tag, SM_SGEN2(x, y) SM_SGEN2(r, g))
SM_FVEC_STORE(3, hlsl::lang_tag, SM_SGEN3(x, y, z) SM_SGEN3(r, g, b))
SM_FVEC_STORE(4, hlsl::lang_tag, SM_SGEN4(x, y, z, w) SM_SGEN4(r, g, b, a))
SM_FVEC_STORE(2, lane_tag, )
SM_FVEC_STORE(3, lane_tag, )
SM_FVEC_STORE(4, lane_tag, )
SM_FVEC_STORE(2, glsl::lang_tag, SM_SGEN2(x, y) SM_SGEN2(r, g) SM_SGEN2(s, t))
SM_FVEC_STORE(3, glsl::lang_tag, SM_SGEN3(x, y, z) SM_SGEN3(r, g, b) SM_SGEN3(s, t, p))
SM_FVEC_STORE(4, glsl::lang_tag,
              SM_SGEN4(x, y, z, w) SM_SGEN4(r, g, b, a) SM_SGEN4(s, t, p, q))
#undef SM_FVEC_STORE

template <int N, class T, class Lg>
struct fvec : fvec_store<N, T, Lg> {
    static_assert(N >= 2 && N <= 4, "shader-math: vector width must be 2..4");
    static constexpr int size_v = N;
    using elem_t = T;
    using lang_t = Lg;
    using ops_t = vops<T>;
    using reg_t = vreg<T>;
    using store_t = fvec_store<N, T, Lg>;
    using store_t::comp_;
    using store_t::q_;

    SHADER_MATH_INLINE fvec() : store_t(ops_t::zero()) {}
    SHADER_MATH_INLINE fvec(const fvec& o) : store_t(o.q_) {}
    SHADER_MATH_INLINE fvec& operator=(const fvec& o) {
        q_ = o.q_;
        return *this;
    }
    SHADER_MATH_INLINE explicit fvec(reg_t r) : store_t(r) {}
    // A scalar converts implicitly in HLSL (float3 v = 1.0f) and only
    // through a constructor in GLSL (vec3(1.0))
    template <class S>
        requires CvtScalar<S, T>
    SHADER_MATH_INLINE explicit(is_glsl_v<Lg>) fvec(const S& s)
        : store_t(ops_t::splat(elem_cast<T>(s))) {}

    template <class X, class Y>
        requires(N == 2 && CvtScalar<X, T> && CvtScalar<Y, T>)
    SHADER_MATH_INLINE fvec(X x, Y y)
        : store_t(ops_t::set(elem_cast<T>(x), elem_cast<T>(y), T(0.0f), T(0.0f))) {}
    template <class X, class Y, class Z>
        requires(N == 3 && CvtScalar<X, T> && CvtScalar<Y, T> && CvtScalar<Z, T>)
    SHADER_MATH_INLINE fvec(X x, Y y, Z z)
        : store_t(
              ops_t::set(elem_cast<T>(x), elem_cast<T>(y), elem_cast<T>(z), T(0.0f))) {}
    template <class X, class Y, class Z, class W>
        requires(N == 4 && CvtScalar<X, T> && CvtScalar<Y, T> && CvtScalar<Z, T> &&
                 CvtScalar<W, T>)
    SHADER_MATH_INLINE fvec(X x, Y y, Z z, W w)
        : store_t(ops_t::set(elem_cast<T>(x), elem_cast<T>(y), elem_cast<T>(z),
                             elem_cast<T>(w))) {}

    // composite constructors (HLSL/GLSL: concatenate vectors and scalars). The
    // vector is deduced: a `const fvec<2, T, Lg>&` parameter would also take a
    // wider one through HLSL's implicit truncation (float3(s, v3) is an error)
    template <class V, class Z>
        requires(N == 3 && vec_is<V, fvec<2, T, Lg>>() && CvtScalar<Z, T>)
    SHADER_MATH_INLINE fvec(const V& v, Z z) : fvec(to_vec(v)[0], to_vec(v)[1], z) {}
    template <class X, class V>
        requires(N == 3 && CvtScalar<X, T> && vec_is<V, fvec<2, T, Lg>>())
    SHADER_MATH_INLINE fvec(X x, const V& v) : fvec(x, to_vec(v)[0], to_vec(v)[1]) {}
    template <class V, class Z, class W>
        requires(N == 4 && vec_is<V, fvec<2, T, Lg>>() && CvtScalar<Z, T> && CvtScalar<W, T>)
    SHADER_MATH_INLINE fvec(const V& v, Z z, W w) : fvec(to_vec(v)[0], to_vec(v)[1], z, w) {}
    template <class X, class V, class W>
        requires(N == 4 && CvtScalar<X, T> && vec_is<V, fvec<2, T, Lg>>() && CvtScalar<W, T>)
    SHADER_MATH_INLINE fvec(X x, const V& v, W w) : fvec(x, to_vec(v)[0], to_vec(v)[1], w) {}
    template <class X, class Y, class V>
        requires(N == 4 && CvtScalar<X, T> && CvtScalar<Y, T> && vec_is<V, fvec<2, T, Lg>>())
    SHADER_MATH_INLINE fvec(X x, Y y, const V& v) : fvec(x, y, to_vec(v)[0], to_vec(v)[1]) {}
    template <class V, class U>
        requires(N == 4 && vec_is<V, fvec<2, T, Lg>>() && vec_is<U, fvec<2, T, Lg>>())
    SHADER_MATH_INLINE fvec(const V& v, const U& u)
        : fvec(to_vec(v)[0], to_vec(v)[1], to_vec(u)[0], to_vec(u)[1]) {}
    template <class V, class W>
        requires(N == 4 && vec_is<V, fvec<3, T, Lg>>() && CvtScalar<W, T>)
    SHADER_MATH_INLINE fvec(const V& v, W w)
        : fvec(to_vec(v)[0], to_vec(v)[1], to_vec(v)[2], w) {}
    template <class X, class V>
        requires(N == 4 && CvtScalar<X, T> && vec_is<V, fvec<3, T, Lg>>())
    SHADER_MATH_INLINE fvec(X x, const V& v)
        : fvec(x, to_vec(v)[0], to_vec(v)[1], to_vec(v)[2]) {}

    // Exact component lists with a vector of another element type
    // (float4(v2, h2)); the same-type lists have the constructors above
    template <class... As>
        requires(sizeof...(As) >= 2 && ctor_fill<N, T, Lg, false, As...>() == 1 &&
                 any_foreign_elem<T, As...>)
    SHADER_MATH_INLINE fvec(const As&... as) : store_t(gathered(as...)) {}
    // ... and, in HLSL, with a matrix (float4(s, m13))
    template <class... As>
        requires(!is_glsl_v<Lg> && sizeof...(As) >= 2 && any_matrix_arg<As...> &&
                 ctor_fill<N, T, Lg, true, As...>() == 1)
    SHADER_MATH_INLINE fvec(const As&... as) : store_t(gathered(as...)) {}

    // GLSL component lists longer than N (vec3(v2, w2), vec4(s, v4),
    // vec4(s, m2)): every argument contributes, the last one may be cut short
    template <class... As>
        requires(is_glsl_v<Lg> && sizeof...(As) >= 2 &&
                 ctor_fill<N, T, Lg, true, As...>() == 2)
    SHADER_MATH_INLINE explicit fvec(const As&... as) : store_t(gathered(as...)) {}

    // Truncation to the first N components: implicit in HLSL (float3 v = v4,
    // with any element type), a constructor in GLSL (vec3(v4)). Separate
    // overloads for vectors and swizzles, which do not deduce as an fvec.
    template <int N2, class U>
        requires(!is_glsl_v<Lg> && (N2 > N) && arg_elem_v<U, T, Lg>)
    SHADER_MATH_INLINE fvec(const fvec<N2, U, Lg>& o) : store_t(cut(o)) {}
    template <int N2, class U>
        requires(is_glsl_v<Lg> && (N2 > N) && CvtScalar<U, T>)
    SHADER_MATH_INLINE explicit fvec(const fvec<N2, U, Lg>& o) : store_t(cut(o)) {}
    template <class U, int M, int... Is>
        requires(!is_glsl_v<Lg> && (static_cast<int>(sizeof...(Is)) > N) && arg_elem_v<U, T, Lg>)
    SHADER_MATH_INLINE fvec(const swz<U, M, Lg, Is...>& s)
        : store_t(cut(fvec<static_cast<int>(sizeof...(Is)), U, Lg>(s))) {}
    template <class U, int M, int... Is>
        requires(is_glsl_v<Lg> && (static_cast<int>(sizeof...(Is)) > N) && CvtScalar<U, T>)
    SHADER_MATH_INLINE explicit fvec(const swz<U, M, Lg, Is...>& s)
        : store_t(cut(fvec<static_cast<int>(sizeof...(Is)), U, Lg>(s))) {}

    // conversion to another element type or to the other language's vector of
    // the same width: implicit where the language converts implicitly
    // (implicit_elem_v: HLSL int <-> float, GLSL int -> float ...), explicit
    // otherwise (GLSL float -> half, the other language). Two constrained
    // constructors rather than explicit(cond): Apple Clang 21 crashes deducing
    // `vector r = v;` through the alias template with a conditional explicit.
    template <class U, class Lg2>
        requires(std::is_same_v<Lg2, Lg> && implicit_elem_v<U, T, Lg>)
    SHADER_MATH_INLINE fvec(const fvec<N, U, Lg2>& o) : store_t(convert(o)) {}
    template <class U, class Lg2>
        requires((!std::is_same_v<U, T> || !std::is_same_v<Lg2, Lg>) &&
                 !(std::is_same_v<Lg2, Lg> && implicit_elem_v<U, T, Lg>))
    SHADER_MATH_INLINE explicit fvec(const fvec<N, U, Lg2>& o) : store_t(convert(o)) {}
    // conversion from a bool vector: 1 where true, 0 where false; implicit in
    // HLSL (float3 v = b, also from a wider one), a constructor in GLSL (vec3(b))
    template <int M>
        requires(!is_glsl_v<Lg> && M >= N)
    SHADER_MATH_INLINE fvec(const bvec<M, Lg>& b)
        : store_t(ops_t::sel(b.m_, ops_t::splat(T(1.0f)), ops_t::zero())) {}
    template <int M>
        requires(is_glsl_v<Lg> && M >= N)
    SHADER_MATH_INLINE explicit fvec(const bvec<M, Lg>& b)
        : store_t(ops_t::sel(b.m_, ops_t::splat(T(1.0f)), ops_t::zero())) {}
    template <int M, int... Is>
        requires(!is_glsl_v<Lg> && static_cast<int>(sizeof...(Is)) >= N)
    SHADER_MATH_INLINE fvec(const bswzn<M, Lg, Is...>& b) : fvec(to_bvec(b)) {}
    template <int M, int... Is>
        requires(is_glsl_v<Lg> && static_cast<int>(sizeof...(Is)) >= N)
    SHADER_MATH_INLINE explicit fvec(const bswzn<M, Lg, Is...>& b) : fvec(to_bvec(b)) {}
    // HLSL converts a matrix to the vector of as many components, row by row
    // (float4 v = m22), and one of a single row or column to a shorter one
    template <class A>
        requires(!is_glsl_v<Lg> && mat_size_v<A> >= N && mat_to_vec<A, N>)
    SHADER_MATH_INLINE fvec(const A& m) : store_t(gathered(m)) {}
    // ... and from a swizzle of the other element type or language
    // (half4(f.wzyx)): the proxy cannot deduce U through the overload above
    template <class U, int M, class Lg2, int... Is>
        requires(sizeof...(Is) == N && std::is_same_v<Lg2, Lg> && implicit_elem_v<U, T, Lg>)
    SHADER_MATH_INLINE fvec(const swz<U, M, Lg2, Is...>& s) : fvec(fvec<N, U, Lg2>(s)) {}
    template <class U, int M, class Lg2, int... Is>
        requires((!std::is_same_v<U, T> || !std::is_same_v<Lg2, Lg>) && sizeof...(Is) == N &&
                 !(std::is_same_v<Lg2, Lg> && implicit_elem_v<U, T, Lg>))
    SHADER_MATH_INLINE explicit fvec(const swz<U, M, Lg2, Is...>& s)
        : fvec(fvec<N, U, Lg2>(s)) {}

    // The first component: float(v), and HLSL's (float)v. HLSL also converts
    // implicitly (float s = v), which is left out on purpose: C functions such
    // as fabs(v) would then compile and use one component.
    template <class S>
        requires VecToScalar<S>
    SHADER_MATH_INLINE explicit operator S() const {
        return elem_cast<S>(comp_[0]);
    }

    // GLSL v.length(): the number of components
    static constexpr int length()
        requires is_glsl_v<Lg>
    {
        return N;
    }
#if defined(SHADER_MATH_SYNTAX_LENGTH_MEMBER)
    static constexpr int sm_syntax_length()
        requires is_glsl_v<Lg>
    {
        return N;
    }
#endif

    SHADER_MATH_INLINE T& operator[](int i) { return comp_[i]; }
    SHADER_MATH_INLINE T operator[](int i) const { return comp_[i]; }
    // HLSL v[s] with a float s, between the syntax headers
    template <class S>
        requires(!is_glsl_v<Lg> && is_shader_float_v<S>)
    SHADER_MATH_INLINE T& operator[](const S& s) {
        return comp_[static_cast<int>(s)];
    }
    template <class S>
        requires(!is_glsl_v<Lg> && is_shader_float_v<S>)
    SHADER_MATH_INLINE T operator[](const S& s) const {
        return comp_[static_cast<int>(s)];
    }

    // The old name of ext::store(v, p); goes in 0.9
    [[deprecated("use shader_math::ext::store(v, p)")]] SHADER_MATH_INLINE void store(T* p) const {
        T t[4];
        ops_t::store4(q_, t);
        for (int i = 0; i < N; ++i) p[i] = t[i];
    }

private:
    template <class... As>
    static SHADER_MATH_INLINE reg_t gathered(const As&... as) {
        T t[4] = {T(0.0f), T(0.0f), T(0.0f), T(0.0f)};
        gather_components<T>(t, N, as...);
        return ops_t::load4(t);
    }
    // the first N components of a wider vector: the same register, converted
    template <int N2, class U>
    static SHADER_MATH_INLINE reg_t cut(const fvec<N2, U, Lg>& o) {
        if constexpr (std::is_same_v<U, T>)
            return o.q_;
        else
            return convert(fvec<N, U, Lg>(o.q_));
    }
    template <class U, class Lg2>
    static SHADER_MATH_INLINE reg_t convert(const fvec<N, U, Lg2>& o) {
        if constexpr (std::is_same_v<U, T> || (is_int32_elem_v<U> && is_int32_elem_v<T>)) {
            return o.q_;  // same type, or 32-bit int <-> uint: the same register
        } else if constexpr (((std::is_same_v<U, float> || is_half_elem_v<U>) && !std::is_same_v<T, double>) ||
                             (is_int_elem_v<U> && (std::is_same_v<T, float> || is_half_elem_v<T>))) {
            return from_f32_regs<T>(to_f32_regs<U>(o.q_));
        } else {
            return ops_t::set(elem_cast<T>(o[0]), elem_cast<T>(o[1]),
                              N > 2 ? elem_cast<T>(o[2]) : T(0.0f),
                              N > 3 ? elem_cast<T>(o[3]) : T(0.0f));
        }
    }
};

#undef SM_SW1
#undef SM_SW2
#undef SM_SW3
#undef SM_SW4

// ---- one-component vectors (HLSL float1, int1, ...) ------------------------
// A scalar spelled as a vector: it converts to and from its element type
// implicitly and takes part in every operation as a scalar, the way a
// one-component swizzle does (float1 + float3 is a float3, sqrt(f1) takes it
// as a float); .x / .r, .xx to .xxxx and [0] read it.
template <class T, class Lg>
struct fvec<1, T, Lg> {
    static constexpr int size_v = 1;
    using elem_t = T;
    using lang_t = Lg;
    union {
        T comp_[4];
        swz<T, 1, Lg, 0> x, r;
        swz<T, 1, Lg, 0, 0> xx, rr;
        swz<T, 1, Lg, 0, 0, 0> xxx, rrr;
        swz<T, 1, Lg, 0, 0, 0, 0> xxxx, rrrr;
    };

    SHADER_MATH_INLINE fvec() : comp_{T(0), T(0), T(0), T(0)} {}
    SHADER_MATH_INLINE fvec(const fvec& o) : comp_{o.comp_[0], T(0), T(0), T(0)} {}
    SHADER_MATH_INLINE fvec& operator=(const fvec& o) {
        comp_[0] = o.comp_[0];
        return *this;
    }
    template <class S>
        requires CvtScalar<S, T>
    SHADER_MATH_INLINE fvec(const S& s) : comp_{elem_cast<T>(s), T(0), T(0), T(0)} {}
    template <class U>
        requires(!std::is_same_v<U, T> && !CvtScalar<fvec<1, U, Lg>, T>)
    SHADER_MATH_INLINE explicit fvec(const fvec<1, U, Lg>& o)
        : comp_{elem_cast<T>(o.comp_[0]), T(0), T(0), T(0)} {}
    // the first component of a longer vector or a matrix (float1 f = v3),
    // implicit as every HLSL truncation
    template <class A>
        requires(ctor_arg_size<T, Lg, true, A>() > 1)
    SHADER_MATH_INLINE fvec(const A& a) : comp_{T(0), T(0), T(0), T(0)} {
        int k = 0;
        put_components<T>(comp_, k, 1, a);
    }
    SHADER_MATH_INLINE operator T() const { return comp_[0]; }
    template <class F>
        requires(is_soft_half_v<T> && std::is_floating_point_v<F>)
    SHADER_MATH_INLINE explicit operator F() const {
        return static_cast<F>(static_cast<float>(comp_[0]));
    }
    SHADER_MATH_INLINE T& operator[](int) { return comp_[0]; }
    SHADER_MATH_INLINE const T& operator[](int) const { return comp_[0]; }

    SHADER_MATH_INLINE fvec& operator++()
        requires(!std::is_same_v<T, bool>)
    {
        comp_[0] = static_cast<T>(comp_[0] + T(1));
        return *this;
    }
    SHADER_MATH_INLINE fvec& operator--()
        requires(!std::is_same_v<T, bool>)
    {
        comp_[0] = static_cast<T>(comp_[0] - T(1));
        return *this;
    }
    SHADER_MATH_INLINE fvec operator++(int)
        requires(!std::is_same_v<T, bool>)
    {
        const fvec o = *this;
        ++*this;
        return o;
    }
    SHADER_MATH_INLINE fvec operator--(int)
        requires(!std::is_same_v<T, bool>)
    {
        const fvec o = *this;
        --*this;
        return o;
    }
};

// ---- vec_traits / concepts -------------------------------------------------
template <int N, class T, class Lg>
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
template <class A, class... S>
concept PromotingScalars = IntVec<A> && VecOf<A, glsl::lang_tag> && !std::is_void_v<int_scalar_op_t<A, S...>> &&
                           !std::is_same_v<int_scalar_op_t<A, S...>, vec_elem_t<A>>;
template <class S, class A>
concept PromotingScalar = PromotingScalars<A, S>;

// ---- component-wise vector operators (identical in HLSL and GLSL) ---------
#define SM_VEC_BINOP(sym, fn)                                                          \
    template <class A, class B>                                                        \
        requires SameVec<A, B>                                                         \
    SHADER_MATH_INLINE auto operator sym(const A& a, const B& b) {                     \
        using T = vec_elem_t<A>;                                                       \
        return vec_t<A>(vops<T>::fn(to_vec(a).q_, to_vec(b).q_));                      \
    }                                                                                  \
    template <class A, class S>                                                        \
        requires VecScalar<S, A>                                                       \
    SHADER_MATH_INLINE auto operator sym(const A& a, const S& s) {                     \
        using T = vec_elem_t<A>;                                                       \
        return vec_t<A>(vops<T>::fn(to_vec(a).q_, vops<T>::splat(static_cast<T>(s)))); \
    }                                                                                  \
    template <class B, class S>                                                        \
        requires VecScalar<S, B>                                                       \
    SHADER_MATH_INLINE auto operator sym(const S& s, const B& b) {                     \
        using T = vec_elem_t<B>;                                                       \
        return vec_t<B>(vops<T>::fn(vops<T>::splat(static_cast<T>(s)), to_vec(b).q_)); \
    }

SM_VEC_BINOP(+, add)
SM_VEC_BINOP(-, sub)
SM_VEC_BINOP(*, mul)
SM_VEC_BINOP(/, div)
#undef SM_VEC_BINOP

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
    requires(N >= 2)
SHADER_MATH_INLINE fvec<N, T, Lg>& operator++(fvec<N, T, Lg>& a) {
    a = a + T(1.0f);
    return a;
}
template <int N, class T, class Lg>
    requires(N >= 2)
SHADER_MATH_INLINE fvec<N, T, Lg>& operator--(fvec<N, T, Lg>& a) {
    a = a - T(1.0f);
    return a;
}
template <int N, class T, class Lg>
    requires(N >= 2)
SHADER_MATH_INLINE fvec<N, T, Lg> operator++(fvec<N, T, Lg>& a, int) {
    const fvec<N, T, Lg> old = a;
    a = a + T(1.0f);
    return old;
}
template <int N, class T, class Lg>
    requires(N >= 2)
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
template <class... As>
inline constexpr bool half_ambiguous_v =
    (is_half_elem_v<num_elem_t<As>> || ...) && (is_vague_with_half_v<As> || ...);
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
#define SM_INT_BINOP(sym, fn)                                                          \
    template <class A, class B>                                                        \
        requires(SameVec<A, B> && IntVec<A>)                                           \
    SHADER_MATH_INLINE auto operator sym(const A& a, const B& b) {                     \
        using T = vec_elem_t<A>;                                                       \
        return vec_t<A>(vops<T>::fn(to_vec(a).q_, to_vec(b).q_));                      \
    }                                                                                  \
    template <class A, class S>                                                        \
        requires(IntVec<A> && VecScalar<S, A>)                                         \
    SHADER_MATH_INLINE auto operator sym(const A& a, const S& s) {                     \
        using T = vec_elem_t<A>;                                                       \
        return vec_t<A>(vops<T>::fn(to_vec(a).q_, vops<T>::splat(static_cast<T>(s)))); \
    }                                                                                  \
    template <class B, class S>                                                        \
        requires(IntVec<B> && VecScalar<S, B>)                                         \
    SHADER_MATH_INLINE auto operator sym(const S& s, const B& b) {                     \
        using T = vec_elem_t<B>;                                                       \
        return vec_t<B>(vops<T>::fn(vops<T>::splat(static_cast<T>(s)), to_vec(b).q_)); \
    }
SM_INT_BINOP(%, rem)
SM_INT_BINOP(&, band)
SM_INT_BINOP(|, bor)
SM_INT_BINOP(^, bxor)
#undef SM_INT_BINOP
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

// ---- shared vector functions (same meaning in both languages) --------------
// They live in a namespace of their own, which argument-dependent lookup does
// not search: a call in shader code only sees the language's functions
// (hlsl::max, glsl::max), whose rules for mixed arguments differ. The hlsl
// ones convert their arguments first and then run these on glsl vectors.
namespace core {
template <class A, class B>
    requires SameFloatVec<A, B>
SHADER_MATH_INLINE vec_elem_t<A> dot(const A& a0, const B& b0) {
    constexpr int n = vec_size_v<A>;
    using T = vec_elem_t<A>;
    const vec_t<A> a = to_vec(a0);
    const vec_t<A> b = to_vec(b0);
    T t[4];
    vops<T>::store4(vops<T>::mul(a.q_, b.q_), t);
    T s = t[0] + t[1];
    if constexpr (n >= 3) s = s + t[2];
    if constexpr (n == 4) s = s + t[3];
    return s;
}
template <class A, class B>
    requires(FnMixedVec<A, B> && FloatVec<mixed_t<A, B>>)
SHADER_MATH_INLINE auto dot(const A& a, const B& b) {
    using M = mixed_t<A, B>;
    return dot(M(to_vec(a)), M(to_vec(b)));
}

template <class A, class B>
    requires(SameGlslDoubleOrFloatVec<A, B> && vec_size_v<A> == 3)
SHADER_MATH_INLINE auto cross(const A& a0, const B& b0) {
    const vec_t<A> a = to_vec(a0);
    const vec_t<A> b = to_vec(b0);
    return vec_t<A>(a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2],
                    a[0] * b[1] - a[1] * b[0]);
}
template <class A, class B>
    requires(FnMixedVec<A, B> && vec_size_v<A> == 3 && GlslDoubleOrFloatVec<mixed_t<A, B>>)
SHADER_MATH_INLINE auto cross(const A& a, const B& b) {
    using M = mixed_t<A, B>;
    return cross(M(to_vec(a)), M(to_vec(b)));
}

template <class A>
    requires GlslDoubleOrFloatVec<A>
SHADER_MATH_INLINE vec_elem_t<A> length(const A& a) {
    using T = vec_elem_t<A>;
    if constexpr (std::is_same_v<T, double>)
        return std::sqrt(dot(a, a));
    else
        return static_cast<T>(std::sqrt(static_cast<float>(dot(a, a))));
}

template <class A>
    requires GlslDoubleOrFloatVec<A>
SHADER_MATH_INLINE auto normalize(const A& a) {
    const vec_t<A> v = to_vec(a);
    return v / length(v);
}

// ---- component-wise functions (same meaning in both languages) --------------
// abs / min / max / clamp take every vector kind; sign takes float, double,
// half and int vectors (as in both languages, not uint)
template <class A>
    requires VecLike<A>
SHADER_MATH_INLINE auto abs(const A& a) {
    using T = vec_elem_t<A>;
    return vec_t<A>(vops<T>::abs(to_vec(a).q_));
}
// Language-specific spellings (hlsl lerp/frac/rcp/rsqrt/saturate, glsl
// mix/fract/inversesqrt/roundEven) forward to the *_impl cores below from
// their own namespaces so they never leak across languages via ADL.

#define SM_VEC_UNARY_FN(name, fn)                                    \
    template <class A>                                               \
        requires GlslDoubleOrFloatVec<A>                             \
    SHADER_MATH_INLINE auto name(const A& a) {                       \
        using T = vec_elem_t<A>;                                     \
        return vec_t<A>(vops<T>::fn(to_vec(a).q_));                  \
    }

SM_VEC_UNARY_FN(sqrt, sqrt)
SM_VEC_UNARY_FN(floor, rnd_floor)
SM_VEC_UNARY_FN(ceil, rnd_ceil)
SM_VEC_UNARY_FN(trunc, rnd_trunc)
// round sends halves to even, as DXC compiles HLSL round (Round_ne in DXIL,
// RoundEven in SPIR-V). GLSL leaves the halfway direction to the
// implementation, so glsl::round is roundEven too.
SM_VEC_UNARY_FN(round, rnd_even)
SM_VEC_UNARY_FN(round_even_impl, rnd_even)  // glsl::roundEven
#undef SM_VEC_UNARY_FN

#define SM_VEC_MINMAX_FN(name)                                                 \
    template <class A, class B>                                                \
        requires SameVec<A, B>                                                 \
    SHADER_MATH_INLINE auto name(const A& a, const B& b) {                     \
        using T = vec_elem_t<A>;                                               \
        return vec_t<A>(vops<T>::name(to_vec(a).q_, to_vec(b).q_));            \
    }                                                                          \
    template <class A, class B>                                                \
        requires FnMixedVec<A, B>                                              \
    SHADER_MATH_INLINE auto name(const A& a, const B& b) {                     \
        using M = mixed_t<A, B>;                                               \
        return name(M(to_vec(a)), M(to_vec(b)));                               \
    }                                                                          \
    template <class A, class S>                                                \
        requires FnVecScalar<S, A>                                             \
    SHADER_MATH_INLINE auto name(const A& a, const S& s) {                     \
        using T = vec_elem_t<A>;                                               \
        return vec_t<A>(                                                       \
            vops<T>::name(to_vec(a).q_, vops<T>::splat(static_cast<T>(s))));   \
    }                                                                          \
    template <class A, class S>                                                \
        requires PromotingScalar<S, A>                                         \
    SHADER_MATH_INLINE auto name(const A& a, const S& s) {                     \
        using R = int_scalar_op_t<A, S>;                                       \
        return name(fvec<vec_size_v<A>, R, vec_lang_t<A>>(to_vec(a)), static_cast<R>(s)); \
    }

SM_VEC_MINMAX_FN(min)
SM_VEC_MINMAX_FN(max)
#undef SM_VEC_MINMAX_FN

// sign: -1 / 0 / +1 as the same vector type in both languages (HLSL's int
// return type is intentionally not replicated). sign(NaN) == 0.
template <class A>
    requires(VecLike<A> && !std::is_same_v<vec_elem_t<A>, std::uint32_t>)
SHADER_MATH_INLINE auto sign(const A& a) {
    using T = vec_elem_t<A>;
    const auto v = to_vec(a).q_;
    const auto zero = vops<T>::zero();
    const auto one = vops<T>::splat(T(1.0f));
    return vec_t<A>(vops<T>::sub(vops<T>::sel(vops<T>::cmp_gt(v, zero), one, zero),
                                   vops<T>::sel(vops<T>::cmp_lt(v, zero), one, zero)));
}

template <class A, class B, class C>
    requires(SameVec<A, B> && SameVec<A, C>)
SHADER_MATH_INLINE auto clamp(const A& x, const B& lo, const C& hi) {
    using T = vec_elem_t<A>;
    return vec_t<A>(
        vops<T>::min(vops<T>::max(to_vec(x).q_, to_vec(lo).q_), to_vec(hi).q_));
}
template <class A, class B, class C>
    requires FnMixedVec3<A, B, C>
SHADER_MATH_INLINE auto clamp(const A& x, const B& lo, const C& hi) {
    using M = mixed3_t<A, B, C>;
    return clamp(M(to_vec(x)), M(to_vec(lo)), M(to_vec(hi)));
}
template <class A, class SL, class SH>
    requires(FnVecScalar<SL, A> && FnVecScalar<SH, A>)
SHADER_MATH_INLINE auto clamp(const A& x, const SL& lo, const SH& hi) {
    using T = vec_elem_t<A>;
    return vec_t<A>(vops<T>::min(
        vops<T>::max(to_vec(x).q_, vops<T>::splat(static_cast<T>(lo))),
        vops<T>::splat(static_cast<T>(hi))));
}
template <class A, class SL, class SH>
    requires(FnScalarOf<SL, A> && FnScalarOf<SH, A> && PromotingScalars<A, SL, SH>)
SHADER_MATH_INLINE auto clamp(const A& x, const SL& lo, const SH& hi) {
    using R = int_scalar_op_t<A, SL, SH>;
    return clamp(fvec<vec_size_v<A>, R, vec_lang_t<A>>(to_vec(x)), static_cast<R>(lo), static_cast<R>(hi));
}

// hlsl::saturate (GLSL has no saturate; use clamp(x, 0.0, 1.0))
template <class A>
    requires FloatVec<A>
SHADER_MATH_INLINE auto saturate_impl(const A& a) {
    using T = vec_elem_t<A>;
    return vec_t<A>(vops<T>::min(vops<T>::max(to_vec(a).q_, vops<T>::zero()),
                                   vops<T>::splat(T(1.0f))));
}

// hlsl::lerp: a + t*(b - a), the form DXC emits for DXIL; fmadd path (rounding
// differs with FMA). Double arguments lower through float in hlsl.hpp.
template <class A, class B, class C>
    requires(SameNonDoubleFloatVec<A, B> && SameVec<A, C>)
SHADER_MATH_INLINE auto lerp_impl(const A& a, const B& b, const C& t) {
    using T = vec_elem_t<A>;
    const auto av = to_vec(a).q_;
    return vec_t<A>(vops<T>::fmadd(to_vec(t).q_, vops<T>::sub(to_vec(b).q_, av), av));
}
template <class A, class B, class S>
    requires(SameNonDoubleFloatVec<A, B> && FnScalarOf<S, A>)
SHADER_MATH_INLINE auto lerp_impl(const A& a, const B& b, const S& t) {
    using T = vec_elem_t<A>;
    const auto av = to_vec(a).q_;
    return vec_t<A>(vops<T>::fmadd(vops<T>::splat(static_cast<T>(t)),
                                     vops<T>::sub(to_vec(b).q_, av), av));
}

// glsl::mix: x * (1 - a) + y * a, the formula GLSL defines mix by. Exact at
// both ends (mix(x, y, 1) = y even when |x| is much larger than |y|).
template <class T>
SHADER_MATH_INLINE vreg<T> mix_core(vreg<T> x, vreg<T> y, vreg<T> a) {
    return vops<T>::add(vops<T>::mul(x, vops<T>::sub(vops<T>::splat(T(1.0f)), a)),
                        vops<T>::mul(y, a));
}
template <class A, class B, class C>
    requires(SameFloatVec<A, B> && SameVec<A, C>)
SHADER_MATH_INLINE auto mix_impl(const A& x, const B& y, const C& a) {
    using T = vec_elem_t<A>;
    return vec_t<A>(mix_core<T>(to_vec(x).q_, to_vec(y).q_, to_vec(a).q_));
}
template <class A, class B, class C>
    requires(FnMixedVec3<A, B, C> && FloatVec<mixed3_t<A, B, C>>)
SHADER_MATH_INLINE auto mix_impl(const A& x, const B& y, const C& a) {
    using M = mixed3_t<A, B, C>;
    return mix_impl(M(to_vec(x)), M(to_vec(y)), M(to_vec(a)));
}
template <class A, class B, class S>
    requires(SameFloatVec<A, B> && FnScalarOf<S, A>)
SHADER_MATH_INLINE auto mix_impl(const A& x, const B& y, const S& a) {
    using T = vec_elem_t<A>;
    return vec_t<A>(
        mix_core<T>(to_vec(x).q_, to_vec(y).q_, vops<T>::splat(static_cast<T>(a))));
}
template <class A, class B, class S>
    requires(FnMixedVec<A, B> && FloatVec<mixed_t<A, B>> &&
             FnScalarOf<S, mixed_t<A, B>>)
SHADER_MATH_INLINE auto mix_impl(const A& x, const B& y, const S& a) {
    using M = mixed_t<A, B>;
    return mix_impl(M(to_vec(x)), M(to_vec(y)), a);
}

// step(edge, x): x < edge ? 0 : 1 (note the edge-first argument order), so 1
// when either is NaN, as DXC and glslang compile it
template <class A, class B>
    requires SameGlslDoubleOrFloatVec<A, B>
SHADER_MATH_INLINE auto step(const A& edge, const B& x) {
    using T = vec_elem_t<A>;
    return vec_t<A>(vops<T>::sel(vops<T>::cmp_lt(to_vec(x).q_, to_vec(edge).q_), vops<T>::zero(),
                                 vops<T>::splat(T(1.0f))));
}
template <class A, class B>
    requires(FnMixedVec<A, B> && GlslDoubleOrFloatVec<mixed_t<A, B>>)
SHADER_MATH_INLINE auto step(const A& edge, const B& x) {
    using M = mixed_t<A, B>;
    return step(M(to_vec(edge)), M(to_vec(x)));
}
template <class S, class B>
    requires(GlslDoubleOrFloatVec<B> && FnScalarOf<S, B>)
SHADER_MATH_INLINE auto step(const S& edge, const B& x) {
    using T = vec_elem_t<B>;
    return vec_t<B>(
        vops<T>::sel(vops<T>::cmp_lt(to_vec(x).q_, vops<T>::splat(static_cast<T>(edge))),
                     vops<T>::zero(), vops<T>::splat(T(1.0f))));
}

// smoothstep(lo, hi, x): undefined for lo == hi (division by zero)
template <class T>
SHADER_MATH_INLINE vreg<T> smoothstep_core(vreg<T> lo, vreg<T> hi, vreg<T> x) {
    const vreg<T> d = vops<T>::div(vops<T>::sub(x, lo), vops<T>::sub(hi, lo));
    const vreg<T> t =
        vops<T>::min(vops<T>::max(d, vops<T>::zero()), vops<T>::splat(T(1.0f)));
    // t*t*(3 - 2t)
    return vops<T>::mul(vops<T>::mul(t, t),
                        vops<T>::fmadd(vops<T>::splat(T(-2.0f)), t, vops<T>::splat(T(3.0f))));
}
template <class A, class B, class C>
    requires(SameGlslDoubleOrFloatVec<A, B> && SameVec<A, C>)
SHADER_MATH_INLINE auto smoothstep(const A& lo, const B& hi, const C& x) {
    using T = vec_elem_t<A>;
    return vec_t<A>(smoothstep_core<T>(to_vec(lo).q_, to_vec(hi).q_, to_vec(x).q_));
}
template <class A, class B, class C>
    requires(FnMixedVec3<A, B, C> && GlslDoubleOrFloatVec<mixed3_t<A, B, C>>)
SHADER_MATH_INLINE auto smoothstep(const A& lo, const B& hi, const C& x) {
    using M = mixed3_t<A, B, C>;
    return smoothstep(M(to_vec(lo)), M(to_vec(hi)), M(to_vec(x)));
}
template <class SL, class SH, class C>
    requires(GlslDoubleOrFloatVec<C> && FnScalarOf<SL, C> && FnScalarOf<SH, C>)
SHADER_MATH_INLINE auto smoothstep(const SL& lo, const SH& hi, const C& x) {
    using T = vec_elem_t<C>;
    return vec_t<C>(smoothstep_core<T>(vops<T>::splat(static_cast<T>(lo)),
                                         vops<T>::splat(static_cast<T>(hi)), to_vec(x).q_));
}

// hlsl::frac / glsl::fract: x - floor(x)
template <class A>
    requires GlslDoubleOrFloatVec<A>
SHADER_MATH_INLINE auto fract_impl(const A& a) {
    using T = vec_elem_t<A>;
    const auto v = to_vec(a).q_;
    return vec_t<A>(vops<T>::sub(v, vops<T>::rnd_floor(v)));
}

// hlsl::rcp: exact 1/x (the approximate rcpps is NOT used: its precision is
// implementation-defined even across GPUs, which would make results
// impossible to cross-check)
template <class A>
    requires FloatVec<A>
SHADER_MATH_INLINE auto rcp_impl(const A& a) {
    using T = vec_elem_t<A>;
    return vec_t<A>(vops<T>::div(vops<T>::splat(T(1.0f)), to_vec(a).q_));
}

// hlsl::rsqrt / glsl::inversesqrt: exact 1/sqrt(x) (rsqrtps not used, as above)
template <class A>
    requires GlslDoubleOrFloatVec<A>
SHADER_MATH_INLINE auto rsqrt_impl(const A& a) {
    using T = vec_elem_t<A>;
    return vec_t<A>(vops<T>::div(vops<T>::splat(T(1.0f)), vops<T>::sqrt(to_vec(a).q_)));
}

// ---- transcendental functions -----------------------------------------------
// detail/simd_math.hpp for three and four lanes on the SIMD backends, libm
// otherwise and for the few arguments simd_math leaves out. half computes in f32 and narrows.
template <int N, class T, class Lg, class F>
SHADER_MATH_INLINE fvec<N, T, Lg> map_lanes(const fvec<N, T, Lg>& v, F&& f) {
    float t[4];
    ops::store4(to_f32_regs<T>(v.q_), t);
    for (int i = 0; i < 4; ++i) t[i] = i < N ? f(t[i]) : 0.0f;
    return fvec<N, T, Lg>(from_f32_regs<T>(ops::load4(t)));
}
template <int N, class T, class Lg, class F>
SHADER_MATH_INLINE fvec<N, T, Lg> map_lanes2(const fvec<N, T, Lg>& a, const fvec<N, T, Lg>& b,
                                             F&& f) {
    float ta[4];
    float tb[4];
    ops::store4(to_f32_regs<T>(a.q_), ta);
    ops::store4(to_f32_regs<T>(b.q_), tb);
    for (int i = 0; i < 4; ++i) ta[i] = i < N ? f(ta[i], tb[i]) : 0.0f;
    return fvec<N, T, Lg>(from_f32_regs<T>(ops::load4(ta)));
}

// fn(v): simd_math's kernel where all lanes r meet the condition, and libm lane
// by lane where one does not. Two lanes stay with libm: it is about as fast
// there, and scalars, for which it is faster, run as two lanes.
#if defined(SHADER_MATH_HAS_SIMD_MATH)
SHADER_MATH_INLINE mreg lanes_between(freg lo, freg r, freg hi) {
    return ops::m_and(ops::cmp_lt(lo, r), ops::cmp_lt(r, hi));
}
// positive and finite; finite; |r| < limit
SHADER_MATH_INLINE mreg lanes_positive(freg r) {
    return lanes_between(ops::zero(), r, ops::splat(std::numeric_limits<float>::infinity()));
}
SHADER_MATH_INLINE mreg lanes_below(freg r, float limit) { return ops::cmp_lt(ops::abs(r), ops::splat(limit)); }
#  define SM_VEC_LIBM_FN(fn, name, condition)                                              \
      template <class A>                                                                   \
          requires NonDoubleFloatVec<A>                                                    \
      SHADER_MATH_INLINE auto fn(const A& a) {                                             \
          using T = vec_elem_t<A>;                                                         \
          constexpr int N = vec_size_v<A>;                                                 \
          const vec_t<A> v = to_vec(a);                                                    \
          [[maybe_unused]] const auto libm = [](float x) { return std::name(x); };         \
          if constexpr (N > 2) {                                                           \
              const freg r = to_f32_regs<T>(v.q_);                                         \
              condition                                                                    \
              return vec_t<A>(from_f32_regs<T>(simd_math::name##_regs(r)));                 \
          } else {                                                                         \
              return map_lanes(v, libm);                                                   \
          }                                                                                \
      }
#else
#  define SM_VEC_LIBM_FN(fn, name, condition)                                              \
      template <class A>                                                                   \
          requires NonDoubleFloatVec<A>                                                    \
      SHADER_MATH_INLINE auto fn(const A& a) {                                             \
          const vec_t<A> v = to_vec(a);                                                    \
          return map_lanes(v, [](float x) { return std::name(x); });                       \
      }
#endif
#define SM_ALWAYS
#define SM_WHERE(mask) \
    if (!ops::all_n(mask, N)) return map_lanes(v, libm); else
#define SM_POSITIVE SM_WHERE(lanes_positive(r))
#define SM_BELOW(limit) SM_WHERE(lanes_below(r, limit))

SM_VEC_LIBM_FN(exp, exp, SM_ALWAYS)
SM_VEC_LIBM_FN(exp2, exp2, SM_ALWAYS)
SM_VEC_LIBM_FN(log, log, SM_POSITIVE)
SM_VEC_LIBM_FN(log2, log2, SM_POSITIVE)
SM_VEC_LIBM_FN(sin, sin, SM_BELOW(simd_math::reduce_max))
SM_VEC_LIBM_FN(cos, cos, SM_BELOW(simd_math::reduce_max))
SM_VEC_LIBM_FN(tan, tan, SM_BELOW(simd_math::reduce_max))
SM_VEC_LIBM_FN(asin, asin, SM_ALWAYS)
SM_VEC_LIBM_FN(acos, acos, SM_ALWAYS)
SM_VEC_LIBM_FN(atan, atan, SM_ALWAYS)
SM_VEC_LIBM_FN(sinh, sinh, SM_ALWAYS)
SM_VEC_LIBM_FN(cosh, cosh, SM_ALWAYS)
SM_VEC_LIBM_FN(tanh, tanh, SM_ALWAYS)
// language-specific cores (exposed under their names by hlsl.hpp / glsl.hpp only)
SM_VEC_LIBM_FN(log10_impl, log10, SM_POSITIVE)  // hlsl::log10
SM_VEC_LIBM_FN(asinh_impl, asinh, SM_BELOW(1e30f))  // glsl::asinh
SM_VEC_LIBM_FN(acosh_impl, acosh,  // glsl::acosh, for 1 and more
               SM_WHERE(lanes_between(ops::splat(0.99999994f), r, ops::splat(1e30f))))
SM_VEC_LIBM_FN(atanh_impl, atanh, SM_BELOW(1.0f))  // glsl::atanh
#undef SM_ALWAYS
#undef SM_WHERE
#undef SM_POSITIVE
#undef SM_BELOW
#undef SM_VEC_LIBM_FN

// pow(x, y) as shaders compute it, exp2(y * log2(x)): NaN for a negative x or
// a NaN, and the sign of a zero x is dropped. DXC compiles the constant
// exponent 2 to x * x, which takes any x; here a variable 2 does so as well.
SHADER_MATH_INLINE float pow_lane(float x, float y) {
    if (y == 2.0f) return x * x;
    if (!(x >= 0.0f) || y != y) return std::numeric_limits<float>::quiet_NaN();
    return std::pow(std::fabs(x), y);
}
template <class A, class B>
    requires SameNonDoubleFloatVec<A, B>
SHADER_MATH_INLINE auto pow(const A& a, const B& b) {
    const vec_t<A> av = to_vec(a);
    const vec_t<A> bv = to_vec(b);
#if defined(SHADER_MATH_HAS_SIMD_MATH)
    using T = vec_elem_t<A>;
    constexpr int N = vec_size_v<A>;
    if constexpr (N > 2) {
        const freg x = to_f32_regs<T>(av.q_), y = to_f32_regs<T>(bv.q_);
        const mreg finite = lanes_below(y, std::numeric_limits<float>::infinity());
        if (ops::all_n(ops::m_and(lanes_positive(x), finite), N))
            return vec_t<A>(from_f32_regs<T>(simd_math::pow_regs(x, y)));
    }
#endif
    return map_lanes2(av, bv, [](float s, float t) { return pow_lane(s, t); });
}
// GLSL's pow and atan have no scalar second argument, and no double overload
// to make half next to float ambiguous
template <class A, class B>
concept GlslMixedFloatVec = MixedVec<A, B> && is_glsl_v<vec_lang_t<A>> &&
                            NonDoubleFloatVec<mixed_t<A, B>>;
template <class A, class B>
    requires GlslMixedFloatVec<A, B>
SHADER_MATH_INLINE auto pow(const A& a, const B& b) {
    using M = mixed_t<A, B>;
    return pow(M(to_vec(a)), M(to_vec(b)));
}
template <class A, class S>
    requires(NonDoubleFloatVec<A> && !is_glsl_v<vec_lang_t<A>> && ScalarOf<S, A>)
SHADER_MATH_INLINE auto pow(const A& a, const S& s) {
    return pow(a, vec_t<A>(static_cast<vec_elem_t<A>>(s)));
}

// x * 2^e, rounded once like std::ldexp: the product is exact as a double
SHADER_MATH_INLINE float ldexp_lane(float x, int e) {
    const int k = e < -1000 ? -1000 : (e > 1000 ? 1000 : e);
    const auto bits = static_cast<std::uint64_t>(k + 1023) << 52;
    double p;
    std::memcpy(&p, &bits, sizeof(p));
    return static_cast<float>(static_cast<double>(x) * p);
}

// hlsl::ldexp(x, e) = x * 2^e with a float exponent
template <class A, class B>
    requires SameNonDoubleFloatVec<A, B>
SHADER_MATH_INLINE auto ldexp_impl(const A& a, const B& b) {
    const vec_t<A> av = to_vec(a);
    const vec_t<A> bv = to_vec(b);
    using T = vec_elem_t<A>;
    return vec_t<A>(from_f32_regs<T>(ops::mul(to_f32_regs<T>(av.q_), to_f32_regs<T>(exp2(bv).q_))));
}

// std::frexp on lanes that are normal numbers or zeros (false otherwise)
SHADER_MATH_INLINE bool frexp_regs(freg x, int n, freg& m, ireg& e) {
    const ireg u = iops::bits_from_f32(x);
    const ireg a = iops::band(u, iops::splat(INT32_MAX));
    const mreg zero = iops::cmp_eq(a, iops::zero());
    const mreg normal = ops::m_and(iops::cmp_ge(a, iops::splat(0x00800000)), iops::cmp_lt(a, iops::splat(0x7F800000)));
    if (!ops::all_n(iops::cmp_ne(iops::bor(iops::from_mask(zero), iops::from_mask(normal)), iops::zero()), n))
        return false;
    // the exponent bits, read as a float: 2^23 times the biased exponent
    const ireg biased = iops::from_f32(ops::mul(iops::to_f32(iops::band(a, iops::splat(0x7F800000))),
                                                ops::splat(1.0f / 8388608.0f)));
    e = iops::sel(zero, iops::zero(), iops::sub(biased, iops::splat(126)));
    m = iops::bits_to_f32(iops::sel(
        zero, u, iops::bor(iops::band(u, iops::splat(static_cast<int>(0x807FFFFFu))), iops::splat(0x3F000000))));
    return true;
}

// The mantissa's bits under the exponent of 0.5, which is how DXC lowers frexp
// to DXIL: no sign, and 0.5 for an infinity
SHADER_MATH_INLINE float frexp_lane(float x, float& e) {
    uint32_t bits;
    std::memcpy(&bits, &x, sizeof(bits));
    const uint32_t exponent = (bits >> 23) & 0xFFu;
    if (exponent == 0u) {  // zero, and the denormals that a shader may flush to it
        int k = 0;
        const float m = std::fabs(std::frexp(x, &k));
        e = static_cast<float>(k);
        return m;
    }
    e = static_cast<float>(static_cast<int>(exponent) - 126);
    bits = (bits & 0x007FFFFFu) | 0x3F000000u;
    std::memcpy(&x, &bits, sizeof(x));
    return x;
}
// hlsl::frexp(x, out e): mantissa of |x| in [0.5, 1), e as float
template <class A, int N, class T, class Lg>
    requires(NonDoubleFloatVec<A> && std::is_same_v<vec_t<A>, fvec<N, T, Lg>>)
SHADER_MATH_INLINE fvec<N, T, Lg> frexp_impl(const A& a, fvec<N, T, Lg>& e) {
    freg mr = ops::zero();
    ireg er = iops::zero();
    if (frexp_regs(to_f32_regs<T>(to_vec(a).q_), N, mr, er)) {
        e = fvec<N, T, Lg>(from_f32_regs<T>(iops::to_f32(er)));
        return fvec<N, T, Lg>(from_f32_regs<T>(ops::abs(mr)));
    }
    T in[4];
    vops<T>::store4(to_vec(a).q_, in);
    T m[4] = {T(0.0f), T(0.0f), T(0.0f), T(0.0f)};
    T ex[4] = {T(0.0f), T(0.0f), T(0.0f), T(0.0f)};
    for (int i = 0; i < N; ++i) {
        float k = 0.0f;
        m[i] = static_cast<T>(frexp_lane(static_cast<float>(in[i]), k));
        ex[i] = static_cast<T>(k);
    }
    e = fvec<N, T, Lg>(vops<T>::load4(ex));
    return fvec<N, T, Lg>(vops<T>::load4(m));
}

#if defined(SHADER_MATH_HAS_SIMD_MATH)
// std::atan2 on the first N lanes; false when one is NaN, as it is for two
// zeros and for two infinities, which are left to the caller
template <int N>
SHADER_MATH_INLINE bool atan2_regs([[maybe_unused]] freg y, [[maybe_unused]] freg x,
                                   [[maybe_unused]] freg& r) {
    if constexpr (N > 2) {
        r = simd_math::atan2_regs(y, x);
        return ops::all_n(ops::cmp_eq(r, r), N);
    } else {
        return false;
    }
}
#endif

// DXC lowers atan2 to DXIL as atan(y / x) and a quadrant chosen with y >= 0 and
// x == 0: a y of -0 counts as positive, two zeros give pi/2, two infinities NaN
SHADER_MATH_INLINE float atan2_dxil_lane(float y, float x) {
    if (y == 0.0f && x <= 0.0f) return x == 0.0f ? 1.57079633f : 3.14159265f;
    if (std::isinf(y) && std::isinf(x)) return std::numeric_limits<float>::quiet_NaN();
    return std::atan2(y, x);
}
template <class A, class B>
    requires SameNonDoubleFloatVec<A, B>
SHADER_MATH_INLINE auto atan2_dxil_impl(const A& y, const B& x) {
    const vec_t<A> yv = to_vec(y);
    const vec_t<A> xv = to_vec(x);
#if defined(SHADER_MATH_HAS_SIMD_MATH)
    // a y of -0 becomes +0 where x < 0 (not by adding 0, which MSVC drops)
    using T = vec_elem_t<A>;
    const freg yr = to_f32_regs<T>(yv.q_), xr = to_f32_regs<T>(xv.q_);
    const freg zero = ops::zero();
    const mreg clear = ops::m_and(ops::cmp_lt(xr, zero), ops::cmp_eq(yr, zero));
    freg r = zero;
    if (atan2_regs<vec_size_v<A>>(ops::sel(clear, zero, yr), xr, r))
        return vec_t<A>(from_f32_regs<T>(r));
#endif
    return map_lanes2(yv, xv, [](float a, float b) { return atan2_dxil_lane(a, b); });
}

// glsl::atan(y, x): note the y-first argument order
template <class A, class B>
    requires SameNonDoubleFloatVec<A, B>
SHADER_MATH_INLINE auto atan2_impl(const A& y, const B& x) {
    const vec_t<A> yv = to_vec(y);
    const vec_t<A> xv = to_vec(x);
#if defined(SHADER_MATH_HAS_SIMD_MATH)
    using T = vec_elem_t<A>;
    freg r = ops::zero();
    if (atan2_regs<vec_size_v<A>>(to_f32_regs<T>(yv.q_), to_f32_regs<T>(xv.q_), r))
        return vec_t<A>(from_f32_regs<T>(r));
#endif
    return map_lanes2(yv, xv, [](float a, float b) { return std::atan2(a, b); });
}

template <class A, class B>
    requires GlslMixedFloatVec<A, B>
SHADER_MATH_INLINE auto atan2_impl(const A& y, const B& x) {
    using M = mixed_t<A, B>;
    return atan2_impl(M(to_vec(y)), M(to_vec(x)));
}

#if defined(SHADER_MATH_ISA_NEON) || defined(SHADER_MATH_ISA_SSE2)
#  define SM_FMOD_REGS 1
// a - q * b rounded once, for an integer |q| < 2^23
SHADER_MATH_INLINE freg fmod_step(freg q, freg b, freg a) {
#  if defined(SHADER_MATH_ISA_SSE2) && !defined(SHADER_MATH_HAS_FMA)
    // the product of 24-bit significands is exact in double
    const auto half = [](__m128 q2, __m128 b2, __m128 a2) {
        return _mm_cvtpd_ps(_mm_sub_pd(_mm_cvtps_pd(a2), _mm_mul_pd(_mm_cvtps_pd(q2), _mm_cvtps_pd(b2))));
    };
    return _mm_movelh_ps(half(q, b, a), half(_mm_movehl_ps(q, q), _mm_movehl_ps(b, b), _mm_movehl_ps(a, a)));
#  else
    return ops::fnmadd(q, b, a);
#  endif
}
// std::fmod on the lanes of a register, exact while |a / b| < 2^23 and b is
// finite (false otherwise). a - q * b is representable for q = trunc(a / b), so
// fmod_step is exact; the division may round up to the next integer,
// which leaves the wrong sign and is undone by one b.
SHADER_MATH_INLINE bool fmod_regs(freg a, freg b, int n, freg& r) {
    const freg zero = ops::zero();
    const freg d = ops::div(a, b);
    const freg ab = ops::abs(b);
    if (!ops::all_n(ops::m_and(ops::cmp_lt(ops::abs(d), ops::splat(8388608.0f)),
                               ops::cmp_le(ab, ops::splat(std::numeric_limits<float>::max()))),
                    n))
        return false;
    const freg m = fmod_step(ops::rnd_trunc(d), b, a);
    const mreg neg = ops::cmp_lt(a, zero);
    // on |a|, so that one comparison finds the lanes to correct
    const freg p = ops::sel(neg, ops::neg(m), m);
    const freg q = ops::abs(ops::sel(ops::cmp_lt(p, zero), ops::add(p, ab), p));
    r = iops::bits_to_f32(iops::bor(iops::bits_from_f32(q),
                                    iops::band(iops::bits_from_f32(a), iops::splat(INT32_MIN))));
    return true;
}
#endif
// hlsl::fmod: x - y * trunc(x / y), sign of x (std::fmod, exact)
template <class A, class B>
    requires SameNonDoubleFloatVec<A, B>
SHADER_MATH_INLINE auto fmod_impl(const A& a, const B& b) {
    const vec_t<A> av = to_vec(a);
    const vec_t<A> bv = to_vec(b);
#if defined(SM_FMOD_REGS)
    using T = vec_elem_t<A>;
    freg r = ops::zero();
    if (fmod_regs(to_f32_regs<T>(av.q_), to_f32_regs<T>(bv.q_), vec_size_v<A>, r))
        return vec_t<A>(from_f32_regs<T>(r));
#  undef SM_FMOD_REGS
#endif
    return map_lanes2(av, bv, [](float x, float y) { return std::fmod(x, y); });
}
template <class A, class S>
    requires(NonDoubleFloatVec<A> && FnScalarOf<S, A>)
SHADER_MATH_INLINE auto fmod_impl(const A& a, const S& s) {
    using T = vec_elem_t<A>;
    return fmod_impl(a, vec_t<A>(static_cast<T>(s)));
}

// glsl::mod: x - y * floor(x / y), sign of y (the GLSL definition, evaluated
// as written; differs from hlsl::fmod for operands of opposite sign)
template <class T>
SHADER_MATH_INLINE vreg<T> mod_core(vreg<T> x, vreg<T> y) {
    return vops<T>::sub(x, vops<T>::mul(y, vops<T>::rnd_floor(vops<T>::div(x, y))));
}
template <class A, class B>
    requires SameFloatVec<A, B>
SHADER_MATH_INLINE auto mod_impl(const A& a, const B& b) {
    using T = vec_elem_t<A>;
    return vec_t<A>(mod_core<T>(to_vec(a).q_, to_vec(b).q_));
}
template <class A, class B>
    requires(FnMixedVec<A, B> && FloatVec<mixed_t<A, B>>)
SHADER_MATH_INLINE auto mod_impl(const A& a, const B& b) {
    using M = mixed_t<A, B>;
    return mod_impl(M(to_vec(a)), M(to_vec(b)));
}
template <class A, class S>
    requires(FloatVec<A> && FnScalarOf<S, A>)
SHADER_MATH_INLINE auto mod_impl(const A& a, const S& s) {
    using T = vec_elem_t<A>;
    return vec_t<A>(mod_core<T>(to_vec(a).q_, vops<T>::splat(static_cast<T>(s))));
}

// hlsl::mad / glsl::fma: a * b + c through ops::fmadd (fused where the
// backend has FMA; double always uses std::fma)
template <class A, class B, class C>
    requires(SameFloatVec<A, B> && SameVec<A, C>)
SHADER_MATH_INLINE auto mad_impl(const A& a, const B& b, const C& c) {
    using T = vec_elem_t<A>;
    return vec_t<A>(vops<T>::fmadd(to_vec(a).q_, to_vec(b).q_, to_vec(c).q_));
}
template <class A, class B, class C>
    requires(FnMixedVec3<A, B, C> && FloatVec<mixed3_t<A, B, C>>)
SHADER_MATH_INLINE auto mad_impl(const A& a, const B& b, const C& c) {
    using M = mixed3_t<A, B, C>;
    return mad_impl(M(to_vec(a)), M(to_vec(b)), M(to_vec(c)));
}

template <class A>
    requires NonDoubleFloatVec<A>
SHADER_MATH_INLINE auto radians(const A& a) {
    using T = vec_elem_t<A>;
    return to_vec(a) * T(0.017453292519943295f);
}
template <class A>
    requires NonDoubleFloatVec<A>
SHADER_MATH_INLINE auto degrees(const A& a) {
    using T = vec_elem_t<A>;
    return to_vec(a) * T(57.29577951308232f);
}

// modf(x, out ip): fractional part with the sign of x; ip = integer part.
// std::modf per lane, so +-inf gives a +-0 fraction rather than NaN.
template <class A, int N, class T, class Lg>
    requires(GlslDoubleOrFloatVec<A> && std::is_same_v<vec_t<A>, fvec<N, T, Lg>>)
SHADER_MATH_INLINE fvec<N, T, Lg> modf(const A& a, fvec<N, T, Lg>& ip) {
    if constexpr (!std::is_same_v<T, double>) {
        const freg x = to_f32_regs<T>(to_vec(a).q_);
        const freg whole = ops::rnd_trunc(x);
        // x - x is NaN for an infinity; the fraction is then 0
        const mreg inf = ops::cmp_eq(ops::abs(x), ops::splat(std::numeric_limits<float>::infinity()));
        const freg fr = ops::sel(inf, ops::zero(), ops::sub(x, whole));
        const ireg sign = iops::band(iops::bits_from_f32(x), iops::splat(INT32_MIN));
        ip = fvec<N, T, Lg>(from_f32_regs<T>(whole));
        return fvec<N, T, Lg>(from_f32_regs<T>(iops::bits_to_f32(
            iops::bor(sign, iops::band(iops::bits_from_f32(fr), iops::splat(INT32_MAX))))));
    } else {
        double in[4];
        dops::store4(to_vec(a).q_, in);
        double fr[4] = {0.0, 0.0, 0.0, 0.0};
        double ir[4] = {0.0, 0.0, 0.0, 0.0};
        for (int i = 0; i < N; ++i) fr[i] = std::modf(in[i], &ir[i]);
        ip = fvec<N, T, Lg>(dops::load4(ir));
        return fvec<N, T, Lg>(dops::load4(fr));
    }
}

// hlsl::sincos(x, out s, out c)
template <class A, int N, class T, class Lg>
    requires(NonDoubleFloatVec<A> && std::is_same_v<vec_t<A>, fvec<N, T, Lg>>)
SHADER_MATH_INLINE void sincos_impl(const A& a, fvec<N, T, Lg>& s, fvec<N, T, Lg>& c) {
#if defined(SHADER_MATH_HAS_SIMD_MATH)
    if constexpr (N > 2) {
        const freg r = to_f32_regs<T>(to_vec(a).q_);
        if (ops::all_n(lanes_below(r, simd_math::reduce_max), N)) {
            freg sr = ops::zero(), cr = ops::zero();
            simd_math::sincos_regs(r, sr, cr);
            s = fvec<N, T, Lg>(from_f32_regs<T>(sr));
            c = fvec<N, T, Lg>(from_f32_regs<T>(cr));
            return;
        }
    }
#endif
    const vec_t<A> v = to_vec(a);  // s or c can be a
    s = sin(v);
    c = cos(v);
}

// ---- geometric functions (same meaning in both languages) ------------------
template <class A, class B>
    requires SameGlslDoubleOrFloatVec<A, B>
SHADER_MATH_INLINE vec_elem_t<A> distance(const A& a, const B& b) {
    return length(to_vec(a) - to_vec(b));
}
template <class A, class B>
    requires(FnMixedVec<A, B> && GlslDoubleOrFloatVec<mixed_t<A, B>>)
SHADER_MATH_INLINE auto distance(const A& a, const B& b) {
    using M = mixed_t<A, B>;
    return distance(M(to_vec(a)), M(to_vec(b)));
}

// reflect(i, n) = i - 2 * dot(n, i) * n   (n is expected to be normalized)
template <class A, class B>
    requires SameGlslDoubleOrFloatVec<A, B>
SHADER_MATH_INLINE auto reflect(const A& i0, const B& n0) {
    using T = vec_elem_t<A>;
    const auto i = to_vec(i0);
    const auto nv = to_vec(n0);
    return i - nv * (T(2.0f) * dot(nv, i));
}
template <class A, class B>
    requires(FnMixedVec<A, B> && GlslDoubleOrFloatVec<mixed_t<A, B>>)
SHADER_MATH_INLINE auto reflect(const A& i, const B& n) {
    using M = mixed_t<A, B>;
    return reflect(M(to_vec(i)), M(to_vec(n)));
}

// refract(i, n, eta): zero vector on total internal reflection (k < 0)
template <class A, class B, class S>
    requires(SameGlslDoubleOrFloatVec<A, B> && FnScalarOf<S, A>)
SHADER_MATH_INLINE auto refract(const A& i0, const B& n0, const S& eta0) {
    using T = vec_elem_t<A>;
    const vec_t<A> i = to_vec(i0);
    const vec_t<A> nv = to_vec(n0);
    const T eta = static_cast<T>(eta0);
    const T d = dot(nv, i);
    const T k = T(1.0f) - eta * eta * (T(1.0f) - d * d);
    if (k < T(0.0f)) return vec_t<A>();
    if constexpr (std::is_same_v<T, double>)
        return i * eta - nv * (eta * d + std::sqrt(k));
    else
        return i * eta - nv * (eta * d + static_cast<T>(std::sqrt(static_cast<float>(k))));
}
template <class A, class B, class S>
    requires(FnMixedVec<A, B> && GlslDoubleOrFloatVec<mixed_t<A, B>> &&
             FnScalarOf<S, mixed_t<A, B>>)
SHADER_MATH_INLINE auto refract(const A& i, const B& n, const S& eta) {
    using M = mixed_t<A, B>;
    return refract(M(to_vec(i)), M(to_vec(n)), eta);
}

// faceforward(n, i, nref) = dot(nref, i) < 0 ? n : -n
template <class A, class B, class C>
    requires(SameGlslDoubleOrFloatVec<A, B> && SameVec<A, C>)
SHADER_MATH_INLINE auto faceforward(const A& n0, const B& i, const C& nref) {
    using T = vec_elem_t<A>;
    const auto nv = to_vec(n0);
    return dot(nref, i) < T(0.0f) ? nv : -nv;
}
template <class A, class B, class C>
    requires(FnMixedVec3<A, B, C> && GlslDoubleOrFloatVec<mixed3_t<A, B, C>>)
SHADER_MATH_INLINE auto faceforward(const A& n, const B& i, const C& nref) {
    using M = mixed3_t<A, B, C>;
    return faceforward(M(to_vec(n)), M(to_vec(i)), M(to_vec(nref)));
}

// int / uint dot product (HLSL only; GLSL's dot takes floats): the sum wraps
// like the vector arithmetic
template <class A, class B>
    requires(SameVec<A, B> && IntVec<A>)
SHADER_MATH_INLINE vec_elem_t<A> idot(const A& a0, const B& b0) {
    constexpr int n = vec_size_v<A>;
    using T = vec_elem_t<A>;
    T t[4];
    vops<T>::store4(vops<T>::mul(to_vec(a0).q_, to_vec(b0).q_), t);
    using S = std::conditional_t<(sizeof(T) > 4), std::uint64_t, std::uint32_t>;
    S s = 0u;
    for (int i = 0; i < n; ++i) s += static_cast<S>(static_cast<std::make_unsigned_t<T>>(t[i]));
    return static_cast<T>(s);
}

}  // namespace core

// f applied to each int / uint lane of a, giving R lanes (the bit functions)
template <class R, class A, class F>
SHADER_MATH_INLINE fvec<vec_size_v<A>, R, vec_lang_t<A>> map_int_lanes(const A& a, F f) {
    constexpr int n = vec_size_v<A>;
    const vec_t<A> v = to_vec(a);
    R out[4] = {R(0), R(0), R(0), R(0)};
    for (int i = 0; i < n; ++i) out[i] = f(v[i]);
    return fvec<n, R, vec_lang_t<A>>(vops<R>::load4(out));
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
// integers of every width
struct popcount_fn {
    SHADER_MATH_INLINE std::uint32_t operator()(auto x) const {
        return int_lane::popcount(static_cast<std::make_unsigned_t<decltype(x)>>(x));
    }
};
// on signed integers, the highest bit that differs from the sign bit
struct high_fn {
    SHADER_MATH_INLINE std::uint32_t operator()(auto x) const {
        if constexpr (std::is_signed_v<decltype(x)>)
            return static_cast<std::uint32_t>(int_lane::msb_s(x));
        else
            return static_cast<std::uint32_t>(int_lane::msb(x));
    }
};
struct low_fn {
    SHADER_MATH_INLINE std::uint32_t operator()(auto x) const {
        return static_cast<std::uint32_t>(int_lane::lsb(static_cast<std::make_unsigned_t<decltype(x)>>(x)));
    }
};
struct reverse_fn {
    SHADER_MATH_INLINE auto operator()(auto x) const {
        using T = decltype(x);
        return static_cast<T>(int_lane::reverse(static_cast<std::make_unsigned_t<T>>(x)));
    }
};
template <class T>
SHADER_MATH_INLINE int find_msb_lane(T x) {
    if constexpr (std::is_signed_v<T>)
        return int_lane::msb_s(x);
    else
        return int_lane::msb(x);
}
template <class T>
SHADER_MATH_INLINE T extract_lane(T x, int offset, int bits) {
    if constexpr (std::is_same_v<T, std::int32_t>)
        return int_lane::extract_s(x, offset, bits);
    else
        return int_lane::extract_u(x, offset, bits);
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

// ---- bvec: comparison result type ------------------------------------------
// No arithmetic and no implicit bool conversion; reduce with all()/any().
// Shared by float and half comparisons (half comparisons widen to f32, which
// is exact for every pair of half values).
// m with lane i set to v
SHADER_MATH_INLINE mreg mask_with_lane(mreg m, int i, bool v) {
    float t[4];
    for (int k = 0; k < 4; ++k) t[k] = ops::lane_b(m, k) ? 1.0f : 0.0f;
    t[i] = v ? 1.0f : 0.0f;
    return ops::cmp_ne(ops::load4(t), ops::zero());
}

// A value that makes one bool component in language Lg: a bool, and in HLSL
// any number or numeric component (b.x = 1 is true, nonzero as everywhere)
template <class B, class Lg>
concept BoolArg = std::is_same_v<B, bool> ||
                  (!is_glsl_v<Lg> && (std::is_arithmetic_v<typename scalar_value<B>::type> ||
                                      is_half_elem_v<typename scalar_value<B>::type>));
// ... in a constructor, where GLSL converts numbers as well (bvec3(1, 0.0, s))
template <class B>
concept BoolCtorArg = BoolArg<B, hlsl::lang_tag>;
template <class Lg, class A>
constexpr int bool_arg_size() {
    if constexpr (vec_size_v<A> >= 2)
        return std::is_same_v<vec_lang_t<A>, Lg> ? vec_size_v<A> : -100;
    else if constexpr (bvec_size_v<A> >= 2)
        return std::is_same_v<bvec_lang_t<A>, Lg> ? bvec_size_v<A> : -100;
    else if constexpr (mat_size_v<A> > 0)
        return !is_glsl_v<Lg> && std::is_same_v<typename mat_traits<A>::lang, Lg> ? mat_size_v<A> : -100;
    else
        return BoolCtorArg<A> ? 1 : -100;
}
template <class B>
SHADER_MATH_INLINE bool to_bool(const B& b) {
    using V = typename scalar_value<B>::type;
    return static_cast<V>(b) != V(0);
}

template <int N, int I, class Lg>
struct bswz;

// b[i] on a non-const bool vector: reads as a bool, assignment writes lane i
// (from a BoolArg or another component)
template <class Lg>
class bref {
public:
    SHADER_MATH_INLINE bref(mreg& m, int i) : m_(m), i_(i) {}
    bref(const bref&) = default;
    SHADER_MATH_INLINE operator bool() const { return ops::lane_b(m_, i_); }
    template <class B>
        requires BoolArg<B, Lg>
    SHADER_MATH_INLINE bref& operator=(const B& v) {
        m_ = mask_with_lane(m_, i_, to_bool(v));
        return *this;
    }
    SHADER_MATH_INLINE bref& operator=(const bref& o) {
        return *this = static_cast<bool>(o);
    }
    template <int N, int I>
    SHADER_MATH_INLINE bref& operator=(const bswz<N, I, Lg>& o) {
        return *this = static_cast<bool>(o);
    }
    // HLSL: b[i] |= x, on ints where a bool is 0 or 1
#define SM_BREF_COMPOUND(sym)                                                          \
    template <class B>                                                                 \
        requires(!is_glsl_v<Lg> && BoolArg<B, Lg> &&                                   \
                 std::is_integral_v<typename scalar_value<B>::type>)                   \
    SHADER_MATH_INLINE bref& operator sym##=(const B& v) {                             \
        using V = typename scalar_value<B>::type;                                      \
        return *this = (static_cast<V>(static_cast<bool>(*this)) sym static_cast<V>(v)) != 0; \
    }
    SM_BREF_COMPOUND(&)
    SM_BREF_COMPOUND(|)
    SM_BREF_COMPOUND(^)
#undef SM_BREF_COMPOUND

private:
    mreg& m_;
    int i_;
};
template <class Lg>
struct scalar_value<bref<Lg>> {
    using type = bool;
};

// Single-component accessor (b.x, b.a) overlaying the mask register, like
// the float swizzle proxies; out-of-range lanes fail at use. Assignment
// writes the one lane, from a BoolArg or another component; the
// copy assignment is user-provided because a trivial one would copy the
// whole register.
template <int N, int I, class Lg>
struct SHADER_MATH_MAY_ALIAS bswz {
    mreg d;

    bswz() = default;
    bswz(const bswz&) = default;

    SHADER_MATH_INLINE operator bool() const {
        static_assert(I < N, "shader-math: bool vector component out of range");
        return ops::lane_b(d, I);
    }
    template <class B>
        requires BoolArg<B, Lg>
    SHADER_MATH_INLINE bswz& operator=(const B& v) {
        static_assert(I < N, "shader-math: bool vector component out of range");
        d = mask_with_lane(d, I, to_bool(v));
        return *this;
    }
    SHADER_MATH_INLINE bswz& operator=(const bswz& o) {
        return *this = static_cast<bool>(o);
    }
    template <int J>
    SHADER_MATH_INLINE bswz& operator=(const bswz<N, J, Lg>& o) {
        return *this = static_cast<bool>(o);
    }
    SHADER_MATH_INLINE bswz& operator=(const bref<Lg>& o) {
        return *this = static_cast<bool>(o);
    }
};

template <int N, int I, class Lg>
struct scalar_value<bswz<N, I, Lg>> {
    using type = bool;
};

// Two or more components of a bool vector (b.xy), overlaying the mask register
template <int M, class Lg, int... Is>
struct SHADER_MATH_MAY_ALIAS bswzn {
    static constexpr int K = static_cast<int>(sizeof...(Is));
    static constexpr bool writable = swz_unique<Is...>();
    mreg d;

    bswzn() = default;
    bswzn(const bswzn&) = default;

    SHADER_MATH_INLINE operator bvec<K, Lg>() const { return bvec<K, Lg>(ops::lane_b(d, Is)...); }
    // the other swizzle of a ?:, as for swz
    template <int M2, int... Js>
        requires(sizeof...(Js) == sizeof...(Is) && swz_converts(M, lane_list<Is...>{}, M2, lane_list<Js...>{}))
    SHADER_MATH_INLINE operator bswzn<M2, Lg, Js...>() const {
        bswzn<M2, Lg, Js...> r{};
        ((r.d = mask_with_lane(r.d, Js, ops::lane_b(d, Is))), ...);
        return r;
    }
    SHADER_MATH_INLINE bool operator[](int i) const {
        constexpr int idx[K] = {Is...};
        return ops::lane_b(d, idx[i]);
    }
    template <class S>
        requires VecToScalar<S>
    SHADER_MATH_INLINE explicit operator S() const {
        return (*this)[0] ? S(1) : S(0);
    }
    SHADER_MATH_INLINE bswzn& operator=(const bvec<K, Lg>& v)
        requires writable
    {
        int k = 0;
        ((d = mask_with_lane(d, Is, v[k++])), ...);
        return *this;
    }
    SHADER_MATH_INLINE bswzn& operator=(const bswzn& o)
        requires writable
    {
        return *this = to_bvec(o);
    }
    // HLSL: b.xy = b.z, b.xy = m[1][2] (a plain bool converts to the vector)
    template <class B>
        requires(writable && !is_glsl_v<Lg> && !std::is_arithmetic_v<B> && BoolArg<B, Lg>)
    SHADER_MATH_INLINE bswzn& operator=(const B& v) {
        return *this = bvec<K, Lg>(to_bool(v));
    }
    template <int M2, int... Js>
        requires(writable && sizeof...(Js) == sizeof...(Is))
    SHADER_MATH_INLINE bswzn& operator=(const bswzn<M2, Lg, Js...>& o) {
        return *this = to_bvec(o);
    }
};

// The mask register and the component accessors share one union, with the
// members of the float vectors of the same width and language. Lg is a template
// parameter so that the headers do not instantiate the members of every width.
template <int W, class Lang>
struct bvec_store;
#define SM_SW1(name, i0) ::shader_math::detail::bswz<N, i0, Lg> name;
#define SM_SW2(name, i0, i1) ::shader_math::detail::bswzn<N, Lg, i0, i1> name;
#define SM_SW3(name, i0, i1, i2) ::shader_math::detail::bswzn<N, Lg, i0, i1, i2> name;
#define SM_SW4(name, i0, i1, i2, i3) ::shader_math::detail::bswzn<N, Lg, i0, i1, i2, i3> name;
#define SM_BVEC_STORE(W, LANG, MEMBERS)                                 \
    template <class Lg>                                                 \
        requires std::is_same_v<Lg, LANG>                               \
    struct bvec_store<W, Lg> {                                          \
        static constexpr int N = W;                                     \
        union {                                                         \
            mreg m_;                                                    \
            MEMBERS                                                     \
        };                                                              \
        SHADER_MATH_INLINE explicit bvec_store(mreg m) : m_(m) {}       \
        SHADER_MATH_INLINE bvec_store(const bvec_store& o) : m_(o.m_) {} \
        SHADER_MATH_INLINE bvec_store& operator=(const bvec_store& o) { \
            m_ = o.m_;                                                  \
            return *this;                                               \
        }                                                               \
    };
SM_BVEC_STORE(2, hlsl::lang_tag, SM_SGEN2(x, y) SM_SGEN2(r, g))
SM_BVEC_STORE(3, hlsl::lang_tag, SM_SGEN3(x, y, z) SM_SGEN3(r, g, b))
SM_BVEC_STORE(4, hlsl::lang_tag, SM_SGEN4(x, y, z, w) SM_SGEN4(r, g, b, a))
SM_BVEC_STORE(2, lane_tag, )
SM_BVEC_STORE(3, lane_tag, )
SM_BVEC_STORE(4, lane_tag, )
SM_BVEC_STORE(2, glsl::lang_tag, SM_SGEN2(x, y) SM_SGEN2(r, g) SM_SGEN2(s, t))
SM_BVEC_STORE(3, glsl::lang_tag, SM_SGEN3(x, y, z) SM_SGEN3(r, g, b) SM_SGEN3(s, t, p))
SM_BVEC_STORE(4, glsl::lang_tag,
              SM_SGEN4(x, y, z, w) SM_SGEN4(r, g, b, a) SM_SGEN4(s, t, p, q))
#undef SM_BVEC_STORE
#undef SM_SW1
#undef SM_SW2
#undef SM_SW3
#undef SM_SW4
#undef SM_S2_R2
#undef SM_S2_R3
#undef SM_S2_P3
#undef SM_S2_R4
#undef SM_S2_P4
#undef SM_S2_C4
#undef SM_SGEN2
#undef SM_S3_R2
#undef SM_S3_R3
#undef SM_S3_P3
#undef SM_S3_R4
#undef SM_S3_P4
#undef SM_S3_C4
#undef SM_SGEN3
#undef SM_S4_R2
#undef SM_S4_R3
#undef SM_S4_P3
#undef SM_S4_R4
#undef SM_S4_P4
#undef SM_S4_C4
#undef SM_SGEN4

template <int N, class Lg>
struct bvec : bvec_store<N, Lg> {
    static_assert(N >= 2 && N <= 4);
    static constexpr int size_v = N;
    using lang_t = Lg;
    using store_t = bvec_store<N, Lg>;
    using store_t::m_;

    SHADER_MATH_INLINE bvec() : store_t(mreg()) {}
    SHADER_MATH_INLINE explicit bvec(mreg m) : store_t(m) {}
    // bool3(true, false, true) / bool3(true): bools or numbers (bool3(1, 0, 1))
    template <class... Bs>
        requires(sizeof...(Bs) == N && (BoolCtorArg<Bs> && ...))
    SHADER_MATH_INLINE bvec(Bs... bs) : store_t(from_bools({to_bool(bs)...})) {}
    // a bool splats implicitly in HLSL (bool3 b = true), only through a
    // constructor in GLSL (bvec3(true))
    template <class B>
        requires BoolCtorArg<B>
    SHADER_MATH_INLINE explicit(is_glsl_v<Lg>) bvec(B s)
        : store_t(from_bools({to_bool(s), to_bool(s), to_bool(s), to_bool(s)})) {}
    // conversion from a numeric vector or swizzle: true where the component is
    // not zero (NaN included); implicit in HLSL (bool3 b = v, also from a
    // wider vector), a constructor in GLSL (bvec3(v))
    template <class V>
        requires(!is_glsl_v<Lg> && VecOf<V, Lg> && vec_size_v<V> >= N)
    SHADER_MATH_INLINE bvec(const V& v)
        : store_t(vops<vec_elem_t<V>>::cmp_ne(to_vec(v).q_, vops<vec_elem_t<V>>::zero())) {}
    template <class V>
        requires(VecLike<V> && !(!is_glsl_v<Lg> && VecOf<V, Lg>) &&
                 (vec_size_v<V> == N || (VecOf<V, Lg> && vec_size_v<V> > N)))
    SHADER_MATH_INLINE explicit bvec(const V& v)
        : store_t(vops<vec_elem_t<V>>::cmp_ne(to_vec(v).q_, vops<vec_elem_t<V>>::zero())) {}
    // the first N components of a wider bool vector (HLSL)
    template <int M>
        requires(!is_glsl_v<Lg> && (M > N))
    SHADER_MATH_INLINE bvec(const bvec<M, Lg>& o) : store_t(o.m_) {}
    template <int M>
        requires(is_glsl_v<Lg> && (M > N))
    SHADER_MATH_INLINE explicit bvec(const bvec<M, Lg>& o) : store_t(o.m_) {}
    template <int M, int... Is>
        requires(!is_glsl_v<Lg> && (static_cast<int>(sizeof...(Is)) > N))
    SHADER_MATH_INLINE bvec(const bswzn<M, Lg, Is...>& o) : store_t(to_bvec(o).m_) {}
    // component lists with vectors in them (bool4(b, s)); GLSL cuts the last
    // argument short
    template <class... As>
        requires(sizeof...(As) >= 2 && (any_vector_arg<As...> || any_matrix_arg<As...>) &&
                 ((bool_arg_size<Lg, As>() + ...) == N ||
                  (is_glsl_v<Lg> && ctor_fill<N, float, Lg, false, As...>() == 2)))
    SHADER_MATH_INLINE bvec(const As&... as) : store_t(mreg()) {
        bool t[4] = {false, false, false, false};
        int k = 0;
        (put_bools(t, k, as), ...);
        m_ = from_bools({t[0], t[1], t[2], t[3]});
    }
    // GLSL: from the first components of a matrix (bvec4(m2)); HLSL: from the
    // matrices a vector takes (see fvec)
    template <class A>
        requires(is_glsl_v<Lg> && mat_size_v<A> >= N)
    SHADER_MATH_INLINE explicit bvec(const A& m) : store_t(from_matrix(m)) {}
    template <class A>
        requires(!is_glsl_v<Lg> && mat_size_v<A> >= N && mat_to_vec<A, N>)
    SHADER_MATH_INLINE bvec(const A& m) : store_t(from_matrix(m)) {}
    // ... and from the other language's bool vector
    template <class Lg2>
        requires(!std::is_same_v<Lg2, Lg>)
    SHADER_MATH_INLINE explicit bvec(const bvec<N, Lg2>& o) : store_t(o.m_) {}
    SHADER_MATH_INLINE bvec(const bvec& o) : store_t(o.m_) {}
    SHADER_MATH_INLINE bvec& operator=(const bvec& o) {
        m_ = o.m_;
        return *this;
    }

    SHADER_MATH_INLINE bool operator[](int i) const { return ops::lane_b(m_, i); }
    SHADER_MATH_INLINE bref<Lg> operator[](int i) { return bref<Lg>(m_, i); }

    // the first component (float(b)), as for the other vectors
    template <class S>
        requires VecToScalar<S>
    SHADER_MATH_INLINE explicit operator S() const {
        return ops::lane_b(m_, 0) ? S(1) : S(0);
    }

    // GLSL b.length(): the number of components
    static constexpr int length()
        requires is_glsl_v<Lg>
    {
        return N;
    }
#if defined(SHADER_MATH_SYNTAX_LENGTH_MEMBER)
    static constexpr int sm_syntax_length()
        requires is_glsl_v<Lg>
    {
        return N;
    }
#endif

private:
    template <class A>
    static SHADER_MATH_INLINE mreg from_matrix(const A& m) {
        bool t[4] = {false, false, false, false};
        int k = 0;
        put_components<bool>(t, k, N, m);
        return from_bools({t[0], t[1], t[2], t[3]});
    }
    template <class A>
    static SHADER_MATH_INLINE void put_bools(bool* out, int& k, const A& a) {
        if constexpr (vec_size_v<A> >= 2) {
            const bvec<vec_size_v<A>, Lg> b(a);
            for (int i = 0; i < vec_size_v<A> && k < N; ++i) out[k++] = b[i];
        } else if constexpr (bvec_size_v<A> >= 2) {
            const auto b = to_bvec(a);
            for (int i = 0; i < bvec_size_v<A> && k < N; ++i) out[k++] = b[i];
        } else if constexpr (mat_size_v<A> > 0) {
            for (int i = 0; i < mat_size_v<A> && k < N; ++i)
                out[k++] = mat_traits<A>::at(a, i) != typename mat_traits<A>::elem(0);
        } else if (k < N) {
            out[k++] = to_bool(a);
        }
    }
    static SHADER_MATH_INLINE mreg from_bools(std::initializer_list<bool> bs) {
        float t[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        int i = 0;
        for (bool v : bs) t[i++] = v ? 1.0f : 0.0f;
        return ops::cmp_ne(ops::load4(t), ops::zero());
    }
};

// +b is b in GLSL (in HLSL it is an int vector)
template <int N>
SHADER_MATH_INLINE bvec<N, glsl::lang_tag> operator+(const bvec<N, glsl::lang_tag>& b) {
    return b;
}

namespace core {
template <int N, class Lg>
SHADER_MATH_INLINE bool all(const bvec<N, Lg>& b) {
    return ops::all_n(b.m_, N);
}
template <int N, class Lg>
SHADER_MATH_INLINE bool any(const bvec<N, Lg>& b) {
    return ops::any_n(b.m_, N);
}

// isnan / isinf (both languages), hlsl::isfinite / isnormal.
// The parameters name fvec / swz explicitly instead of a generic VecLike: the
// MSVC UCRT declares unconstrained global templates isnan(_Ty) / isinf(_Ty) /
// isfinite(_Ty), and only a more specialized parameter wins overload
// resolution against them (a constrained generic `const A&` is ambiguous).
template <int N, class T, class Lg>
    requires(N >= 2 && !is_int_elem_v<T>)
SHADER_MATH_INLINE bvec<N, Lg> isnan(const fvec<N, T, Lg>& v) {
    return bvec<N, Lg>(vops<T>::cmp_ne(v.q_, v.q_));
}
template <int N, class T, class Lg>
    requires(N >= 2 && !is_int_elem_v<T>)
SHADER_MATH_INLINE bvec<N, Lg> isinf(const fvec<N, T, Lg>& v) {
    using LimT = std::conditional_t<std::is_same_v<T, double>, double, float>;
    const auto inf = vops<T>::splat(static_cast<T>(std::numeric_limits<LimT>::infinity()));
    return bvec<N, Lg>(vops<T>::cmp_eq(vops<T>::abs(v.q_), inf));
}
template <int N, class T, class Lg>
    requires(N >= 2 && !is_int_elem_v<T>)
SHADER_MATH_INLINE bvec<N, Lg> isfinite_impl(const fvec<N, T, Lg>& v) {
    using LimT = std::conditional_t<std::is_same_v<T, double>, double, float>;
    const auto inf = vops<T>::splat(static_cast<T>(std::numeric_limits<LimT>::infinity()));
    return bvec<N, Lg>(vops<T>::cmp_lt(vops<T>::abs(v.q_), inf));
}
// not zero, subnormal, infinite or NaN
template <int N, class T, class Lg>
    requires(N >= 2 && !is_int_elem_v<T>)
SHADER_MATH_INLINE bvec<N, Lg> isnormal_impl(const fvec<N, T, Lg>& v) {
    using LimT = std::conditional_t<std::is_same_v<T, double>, double, float>;
    const auto inf = vops<T>::splat(static_cast<T>(std::numeric_limits<LimT>::infinity()));
    const auto min = vops<T>::splat(
        static_cast<T>(sizeof(T) == 2 ? LimT(0x1p-14) : std::numeric_limits<LimT>::min()));
    const auto a = vops<T>::abs(v.q_);
    return bvec<N, Lg>(vops<float>::m_and(vops<T>::cmp_ge(a, min), vops<T>::cmp_lt(a, inf)));
}
template <class T, int N, class Lg, int... Is>
    requires(sizeof...(Is) >= 2 && !is_int_elem_v<T>)
SHADER_MATH_INLINE auto isnan(const swz<T, N, Lg, Is...>& s) {
    return isnan(to_vec(s));
}
template <class T, int N, class Lg, int... Is>
    requires(sizeof...(Is) >= 2 && !is_int_elem_v<T>)
SHADER_MATH_INLINE auto isinf(const swz<T, N, Lg, Is...>& s) {
    return isinf(to_vec(s));
}

// hlsl::select(cond, a, b) / glsl::mix(x, y, bvec): per-lane choice by a
// comparison mask (note the opposite operand order: select picks a where
// true, mix picks y where true)
template <int N, class Lg, class A, class B>
    requires(SameVec<A, B> && VecOf<A, Lg> && vec_size_v<A> == N)
SHADER_MATH_INLINE auto select_impl(const bvec<N, Lg>& c, const A& a, const B& b) {
    using T = vec_elem_t<A>;
    return vec_t<A>(vops<T>::sel(c.m_, to_vec(a).q_, to_vec(b).q_));
}
template <int N, class Lg, class A, class B>
    requires(FnMixedVec<A, B> && VecOf<A, Lg> && vec_size_v<A> == N)
SHADER_MATH_INLINE auto select_impl(const bvec<N, Lg>& c, const A& a, const B& b) {
    using M = mixed_t<A, B>;
    return select_impl(c, M(to_vec(a)), M(to_vec(b)));
}
template <int N, class Lg, class A, class S>
    requires(VecOf<A, Lg> && vec_size_v<A> == N && FnVecScalar<S, A>)
SHADER_MATH_INLINE auto select_impl(const bvec<N, Lg>& c, const A& a, const S& s) {
    using T = vec_elem_t<A>;
    return vec_t<A>(vops<T>::sel(c.m_, to_vec(a).q_, vops<T>::splat(static_cast<T>(s))));
}
template <int N, class Lg, class S, class B>
    requires(VecOf<B, Lg> && vec_size_v<B> == N && FnVecScalar<S, B>)
SHADER_MATH_INLINE auto select_impl(const bvec<N, Lg>& c, const S& s, const B& b) {
    using T = vec_elem_t<B>;
    return vec_t<B>(vops<T>::sel(c.m_, vops<T>::splat(static_cast<T>(s)), to_vec(b).q_));
}
template <int N, class Lg, class A, class S>
    requires(VecOf<A, Lg> && vec_size_v<A> == N && PromotingScalar<S, A>)
SHADER_MATH_INLINE auto select_impl(const bvec<N, Lg>& c, const A& a, const S& s) {
    using R = int_scalar_op_t<A, S>;
    return select_impl(c, fvec<N, R, Lg>(to_vec(a)), static_cast<R>(s));
}
template <int N, class Lg, class S, class B>
    requires(VecOf<B, Lg> && vec_size_v<B> == N && PromotingScalar<S, B>)
SHADER_MATH_INLINE auto select_impl(const bvec<N, Lg>& c, const S& s, const B& b) {
    using R = int_scalar_op_t<B, S>;
    return select_impl(c, static_cast<R>(s), fvec<N, R, Lg>(to_vec(b)));
}

}  // namespace core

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
struct scalar_call_elem {
    using plain = typename scalar_call_elem_plain<S...>::type;
    static constexpr bool any_float =
        (std::is_same_v<typename scalar_elem<std::remove_cvref_t<S>>::type, float> || ...);
    // half next to a double (a literal) or an integer stays half in HLSL. A
    // GLSL literal is a float, and an int converts to float there, not to half.
    static constexpr bool glsl_half =
        is_half_elem_v<plain> && (is_glsl_proxy_v<S> || ...);
    static constexpr bool any_literal = (std::is_same_v<std::remove_cvref_t<S>, double> || ...);
    static constexpr bool any_int = (std::is_integral_v<std::remove_cvref_t<S>> || ...);
    using type = std::conditional_t<
        (is_double_proxy_v<S> || ...), double,
        std::conditional_t<
            is_half_elem_v<plain> && (any_float || (glsl_half && (any_literal || any_int))),
            float, plain>>;
};
template <class... S>
using scalar_call_t = typename scalar_call_elem<S...>::type;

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
    (is_int_elem_v<T> && is_int_scalar_v<S>);
template <class... S>
concept ScalarCall = !std::is_void_v<scalar_call_t<S...>> &&
                     (ScalarArgFor<S, scalar_call_t<S...>> && ...);
// ... with a float / double / half element (the floating-point functions)
template <class... S>
concept FloatScalarCall = ScalarCall<S...> && !is_int_elem_v<scalar_call_t<S...>>;
// ... of a function of Lg that is not pow or atan (see half_ambiguous_v)
template <class Lg, class... S>
concept FnScalars = !(is_glsl_v<Lg> || (is_glsl_proxy_v<S> || ...)) || !half_ambiguous_v<S...>;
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

// Scalars only, one of them a shader_float
template <class... As>
inline constexpr bool shader_scalars_v = (is_shader_float_v<As> || ...) && (CvtScalar<As, float> && ...);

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

// ... for a function that syntax.hpp overloads for scalar calls with a
// shader_float: As&& would be the better match for a variable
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
            name(lane_of<scalar_lang_t<A>, A>(a));                                           \
        })                                                                                   \
    SHADER_MATH_INLINE auto name(const A& a) {                                               \
        return name(lane1<scalar_call_t<A>, scalar_lang_t<A>>(a))[0];                        \
    }
#define SM_DETAIL_SCALAR_FN2(name, cond)                                                           \
    template <class A, class B>                                                              \
        requires(ScalarCall<A, B> && cond && requires(const A& a, const B& b) {                      \
            name(lane_of<scalar_lang_t<A, B>, A, B>(a),                                      \
                 lane_of<scalar_lang_t<A, B>, A, B>(b));                                     \
        })                                                                                   \
    SHADER_MATH_INLINE auto name(const A& a, const B& b) {                                   \
        using T_ = scalar_call_t<A, B>;                                                      \
        using Lg_ = scalar_lang_t<A, B>;                                                     \
        return name(lane1<T_, Lg_>(a), lane1<T_, Lg_>(b))[0];                                \
    }
#define SM_DETAIL_SCALAR_FN3(name, cond)                                                           \
    template <class A, class B, class C>                                                     \
        requires(ScalarCall<A, B, C> && cond && requires(const A& a, const B& b, const C& c) {       \
            name(lane_of<scalar_lang_t<A, B, C>, A, B, C>(a),                                \
                 lane_of<scalar_lang_t<A, B, C>, A, B, C>(b),                                \
                 lane_of<scalar_lang_t<A, B, C>, A, B, C>(c));                               \
        })                                                                                   \
    SHADER_MATH_INLINE auto name(const A& a, const B& b, const C& c) {                       \
        using T_ = scalar_call_t<A, B, C>;                                                   \
        using Lg_ = scalar_lang_t<A, B, C>;                                                  \
        return name(lane1<T_, Lg_>(a), lane1<T_, Lg_>(b), lane1<T_, Lg_>(c))[0];             \
    }

SM_DETAIL_SCALAR_FN1(abs)
SM_DETAIL_SCALAR_FN1(acos)
SM_DETAIL_SCALAR_FN1(asin)
SM_DETAIL_SCALAR_FN1(atan)
SM_DETAIL_SCALAR_FN1(ceil)
SM_DETAIL_SCALAR_FN1(cos)
SM_DETAIL_SCALAR_FN1(cosh)
SM_DETAIL_SCALAR_FN1(degrees)
SM_DETAIL_SCALAR_FN1(exp)
SM_DETAIL_SCALAR_FN1(exp2)
SM_DETAIL_SCALAR_FN1(floor)
SM_DETAIL_SCALAR_FN1(log)
SM_DETAIL_SCALAR_FN1(log2)
SM_DETAIL_SCALAR_FN1(radians)
SM_DETAIL_SCALAR_FN1(sign)
SM_DETAIL_SCALAR_FN1(sin)
SM_DETAIL_SCALAR_FN1(sinh)
SM_DETAIL_SCALAR_FN1(sqrt)
SM_DETAIL_SCALAR_FN1(tan)
SM_DETAIL_SCALAR_FN1(tanh)
SM_DETAIL_SCALAR_FN1(trunc)
SM_DETAIL_SCALAR_FN2(max, (FnScalars<hlsl::lang_tag, A, B>))
SM_DETAIL_SCALAR_FN2(min, (FnScalars<hlsl::lang_tag, A, B>))
SM_DETAIL_SCALAR_FN2(pow, true)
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
template <class A, class B>
    requires(FloatScalarCall<A, B> && FnScalars<hlsl::lang_tag, A, B>)
SHADER_MATH_INLINE auto dot(const A& a, const B& b) {
    using T = scalar_call_t<A, B>;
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
    return abs(static_cast<T>(static_cast<T>(a) - static_cast<T>(b)));
}
// normalize / reflect / refract / faceforward compute in scalars: on a splat
// lane the vector forms would count the value once per lane
template <class A>
    requires GlslDoubleOrFloatScalarCall<A>
SHADER_MATH_INLINE auto normalize(const A& a) {
    using T = scalar_call_t<A>;
    const T v = static_cast<T>(a);
    return static_cast<T>(v / abs(v));
}
template <class A, class B>
    requires(GlslDoubleOrFloatScalarCall<A, B> && FnScalars<hlsl::lang_tag, A, B>)
SHADER_MATH_INLINE auto reflect(const A& i0, const B& n0) {
    using T = scalar_call_t<A, B>;
    const T i = static_cast<T>(i0);
    const T n = static_cast<T>(n0);
    return static_cast<T>(i - n * (T(2.0f) * (n * i)));
}
template <class A, class B, class S>
    requires(GlslDoubleOrFloatScalarCall<A, B, S> && FnScalars<hlsl::lang_tag, A, B, S>)
SHADER_MATH_INLINE auto refract(const A& i0, const B& n0, const S& eta0) {
    using T = scalar_call_t<A, B, S>;
    const T i = static_cast<T>(i0);
    const T n = static_cast<T>(n0);
    const T eta = static_cast<T>(eta0);
    const T d = n * i;
    const T k = T(1.0f) - eta * eta * (T(1.0f) - d * d);
    if (k < T(0.0f)) return T(0.0f);
    if constexpr (std::is_same_v<T, double>)
        return i * eta - n * (eta * d + std::sqrt(k));
    else {
        const T root = static_cast<T>(std::sqrt(static_cast<float>(k)));
        return static_cast<T>(i * eta - n * (eta * d + root));
    }
}
template <class A, class B, class C>
    requires(GlslDoubleOrFloatScalarCall<A, B, C> && FnScalars<hlsl::lang_tag, A, B, C>)
SHADER_MATH_INLINE auto faceforward(const A& n0, const B& i, const C& nref) {
    using T = scalar_call_t<A, B, C>;
    const T n = static_cast<T>(n0);
    return static_cast<T>(static_cast<T>(nref) * static_cast<T>(i) < T(0.0f) ? n : -n);
}
// modf(x, out ip); under its own name, because ADL would find a modf here next
// to the language's own (v.x and the software half are types of detail)
template <class A, class T>
    requires(GlslDoubleOrFloatScalarCall<A> && std::is_same_v<T, scalar_call_t<A>>)
SHADER_MATH_INLINE T modf_scalar(const A& a, T& ip) {
    gvec<2, T> whole;
    const T fr = modf(lane1<T, glsl::lang_tag>(a), whole)[0];
    ip = whole[0];
    return fr;
}

}  // namespace core

// compile-time loop helper (used by matrix code)
template <int NN, class F>
SHADER_MATH_INLINE void unroll(F&& f) {
    [&]<int... I>(std::integer_sequence<int, I...>) {
        (f.template operator()<I>(), ...);
    }(std::make_integer_sequence<int, NN>{});
}

// The variable that stands in for an lvalue in ext::ref
template <class S>
struct ref_value {
    using type = typename scalar_value<S>::type;
};
template <class S>
    requires VecLike<S>
struct ref_value<S> {
    using type = vec_t<S>;
};
template <class S>
    requires(bvec_size_v<S> >= 2)
struct ref_value<S> {
    using type = bvec<bvec_size_v<S>, bvec_lang_t<S>>;
};
template <int N, int I, class Lg>
struct ref_value<bswz<N, I, Lg>> {
    using type = bool;
};

template <class S>
class ref_arg {
public:
    using value_type = typename ref_value<S>::type;
    SHADER_MATH_INLINE explicit ref_arg(S& s) : target_(s), value_(static_cast<value_type>(s)) {}
    ref_arg(const ref_arg&) = delete;
    ref_arg& operator=(const ref_arg&) = delete;
    SHADER_MATH_INLINE ~ref_arg() { target_ = value_; }
    SHADER_MATH_INLINE operator value_type&() && { return value_; }

private:
    S& target_;
    value_type value_;
};

}  // namespace detail

// ---- extensions: in neither language ----------------------------------------
namespace ext {

// skin(ext::ref(v.xyz)): passes a swizzle or a component to a C++ function
// that takes `float3& p`, where a shader has `inout float3 p`. The function gets
// a copy, which is written back at the end of the full expression.
template <class S>
    requires(!std::is_const_v<S> &&
             std::is_assignable_v<S&, const typename detail::ref_value<S>::type&>)
[[nodiscard]] SHADER_MATH_INLINE detail::ref_arg<S> ref(S& s) {
    return detail::ref_arg<S>(s);
}

// Writes the N components of a vector or a swizzle to p[0] .. p[N - 1].
template <class V>
    requires detail::VecLike<V>
SHADER_MATH_INLINE void store(const V& v, detail::vec_elem_t<V>* p) {
    using T = detail::vec_elem_t<V>;
    T t[4];
    detail::vops<T>::store4(detail::to_vec(v).q_, t);
    for (int i = 0; i < detail::vec_size_v<V>; ++i) p[i] = t[i];
}

}  // namespace ext
}  // namespace shader_math
