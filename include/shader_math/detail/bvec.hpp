// bvec<N, Lg>, the vector of bools.
// Included exclusively via <shader_math/vector.hpp>; do not include directly.
#pragma once

#if !defined(SHADER_MATH_VECTOR_PARTS)
#  error "shader-math: include <shader_math/vector.hpp> instead of detail/bvec.hpp"
#endif

namespace shader_math {
namespace detail {

// ---- bvec: comparison result type ------------------------------------------
// No arithmetic and no implicit bool conversion; reduce with all()/any().
// Shared by float and half comparisons (half comparisons widen to f32, which
// is exact for every pair of half values).
// m with lane i set to v
SHADER_MATH_INLINE mreg mask_with_lane(mreg m, int i, bool v) {
    const mreg at = iops::cmp_eq(iops::set(0, 1, 2, 3), iops::splat(i));
    const mreg set = iops::cmp_ne(iops::splat(v ? 1 : 0), iops::zero());
    return ops::m_or(ops::m_and(at, set), ops::m_and(ops::m_not(at), m));
}
#if defined(SHADER_MATH_ISA_SSE2)
// The lanes Is of a mask, the first of them in the lanes after them too, and
// the first lanes of v put into the lanes Is of a mask
template <int... Is>
SHADER_MATH_INLINE mreg mask_lanes(mreg m) {
    constexpr int at[4 + sizeof...(Is)] = {Is...};
    constexpr int n = static_cast<int>(sizeof...(Is));
    constexpr int i2 = n > 2 ? at[2] : at[0], i3 = n > 3 ? at[3] : at[0];
    return _mm_shuffle_ps(m, m, _MM_SHUFFLE(i3, i2, at[1], at[0]));
}
template <int... Is>
constexpr int mask_source(int lane) {
    int k = 0, r = -1;
    ((r = Is == lane ? k : r, ++k), ...);
    return r;
}
template <int... Is>
SHADER_MATH_INLINE mreg mask_with_lanes(mreg m, mreg v) {
    constexpr int a = mask_source<Is...>(0), b = mask_source<Is...>(1), c = mask_source<Is...>(2), d = mask_source<Is...>(3);
    const mreg s = _mm_shuffle_ps(v, v, _MM_SHUFFLE(d < 0 ? 0 : d, c < 0 ? 0 : c, b < 0 ? 0 : b, a < 0 ? 0 : a));
    const mreg at = _mm_castsi128_ps(_mm_setr_epi32(a < 0 ? 0 : -1, b < 0 ? 0 : -1, c < 0 ? 0 : -1, d < 0 ? 0 : -1));
    return _mm_or_ps(_mm_and_ps(at, s), _mm_andnot_ps(at, m));
}
#else
template <int... Is>
SHADER_MATH_INLINE mreg mask_lanes(mreg m) {
    float t[4] = {};
    int k = 0;
    ((t[k++] = ops::lane_b(m, Is) ? 1.0f : 0.0f), ...);
    return ops::cmp_ne(ops::load4(t), ops::zero());
}
template <int... Is>
SHADER_MATH_INLINE mreg mask_with_lanes(mreg m, mreg v) {
    int k = 0;
    ((m = mask_with_lane(m, Is, ops::lane_b(v, k++))), ...);
    return m;
}
#endif

// A value that makes one bool component in language Lg: a bool, and in HLSL
// any number or numeric component (b.x = 1 is true, nonzero as everywhere)
template <class B, class Lg>
concept BoolArg = std::is_same_v<B, bool> ||
                  (!is_glsl_v<Lg> && (std::is_arithmetic_v<typename scalar_value<B>::type> ||
                                      is_half_elem_v<typename scalar_value<B>::type>));
// ... in a constructor, where GLSL converts numbers as well (bvec3(1, 0.0, s))
template <class B>
concept BoolCtorArg = BoolArg<B, hlsl::lang_tag>;
// A bool or a component of a bool vector
template <class B>
concept BoolScalar = std::is_same_v<typename scalar_value<B>::type, bool>;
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
    // HLSL: the first component of a vector or matrix (b.x = v)
    template <class V>
        requires(!is_glsl_v<Lg> && (ctor_arg_size<bool, Lg, true, V>() > 1))
    SHADER_MATH_INLINE bref& operator=(const V& v) {
        bool b = false;
        int k = 0;
        put_components<bool>(&b, k, 1, v);
        return *this = b;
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
    // HLSL: the first component of a vector or matrix (b.x = v)
    template <class V>
        requires(!is_glsl_v<Lg> && (ctor_arg_size<bool, Lg, true, V>() > 1))
    SHADER_MATH_INLINE bswz& operator=(const V& v) {
        bool b = false;
        int k = 0;
        put_components<bool>(&b, k, 1, v);
        return *this = b;
    }
    // a component of any bool vector (b4.x = b2.y)
    template <int N2, int J>
    SHADER_MATH_INLINE bswz& operator=(const bswz<N2, J, Lg>& o) {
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

// Two or more components of a bool vector (b.xy), overlaying the mask register.
// Read-only where a component repeats, as swz
#define SM_BSWZN_READS                                                                                          \
    SHADER_MATH_INLINE operator bvec<K, Lg>() const { return bvec<K, Lg>(mask_lanes<Is...>(d)); }                  \
    /* the other swizzle of a ?:, as for swz */                                                                 \
    template <int M2, int... Js>                                                                                \
        requires(sizeof...(Js) == sizeof...(Is) && swz_converts(M, lane_list<Is...>{}, M2, lane_list<Js...>{})) \
    SHADER_MATH_INLINE operator bswzn<M2, Lg, Js...>() const {                                                  \
        bswzn<M2, Lg, Js...> r{};                                                                               \
        r.d = mask_with_lanes<Js...>(r.d, mask_lanes<Is...>(d));                                                \
        return r;                                                                                               \
    }                                                                                                           \
    SHADER_MATH_INLINE bool operator[](int i) const {                                                           \
        constexpr int idx[K] = {Is...};                                                                         \
        return ops::lane_b(d, idx[i]);                                                                          \
    }                                                                                                           \
    template <class S>                                                                                          \
        requires VecToScalar<S>                                                                                 \
    SHADER_MATH_INLINE explicit operator S() const {                                                            \
        return (*this)[0] ? S(1) : S(0);                                                                        \
    }

template <int M, class Lg, int... Is>
struct SHADER_MATH_MAY_ALIAS bswzn {
    static constexpr int K = static_cast<int>(sizeof...(Is));
    static constexpr bool writable = false;
    mreg d;

    bswzn() = default;
    bswzn(const bswzn&) = default;
    bswzn& operator=(const bswzn&) = delete;
    SM_BSWZN_READS
};

template <int M, class Lg, int... Is>
    requires(swz_unique<Is...>())
struct SHADER_MATH_MAY_ALIAS bswzn<M, Lg, Is...> {
    static constexpr int K = static_cast<int>(sizeof...(Is));
    static constexpr bool writable = true;
    mreg d;

    bswzn() = default;
    bswzn(const bswzn&) = default;
    SM_BSWZN_READS

    SHADER_MATH_INLINE bswzn& operator=(const bvec<K, Lg>& v) {
        // read first: v may be the vector these components are part of
        const bvec<K, Lg> src(v);
        d = mask_with_lanes<Is...>(d, src.m_);
        return *this;
    }
    SHADER_MATH_INLINE bswzn& operator=(const bswzn& o) {
        return *this = to_bvec(o);
    }
    // HLSL: b.xy = b.z, b.xy = m[1][2] (a plain bool converts to the vector)
    template <class B>
        requires(!is_glsl_v<Lg> && !std::is_arithmetic_v<B> && BoolArg<B, Lg>)
    SHADER_MATH_INLINE bswzn& operator=(const B& v) {
        return *this = bvec<K, Lg>(to_bool(v));
    }
    template <int M2, int... Js>
        requires(sizeof...(Js) == sizeof...(Is))
    SHADER_MATH_INLINE bswzn& operator=(const bswzn<M2, Lg, Js...>& o) {
        return *this = to_bvec(o);
    }
    template <class V>
        requires CutProxy<V, K, Lg>
    SHADER_MATH_INLINE bswzn& operator=(const V& v) {
        return *this = bvec<K, Lg>(v);
    }
};
#undef SM_BSWZN_READS

// The mask register and the component accessors share one union, with the
// members of the float vectors of the same width and language (in
// detail/vec_store.hpp). The internal masks have no members.
template <int W, class Lang>
struct bvec_store;
template <int W>
struct bvec_store<W, lane_tag> {
    static constexpr int N = W;
    mreg m_;
    SHADER_MATH_INLINE explicit bvec_store(mreg m) : m_(m) {}
    SHADER_MATH_INLINE bvec_store(const bvec_store& o) : m_(o.m_) {}
    SHADER_MATH_INLINE bvec_store& operator=(const bvec_store& o) {
        m_ = o.m_;
        return *this;
    }
};

template <int N, class Lg>
    requires(N >= 2)
struct fvec<N, bool, Lg> : bvec_store<N, Lg> {
    static_assert(N <= 4);
    static constexpr int size_v = N;
    using lang_t = Lg;
    using store_t = bvec_store<N, Lg>;
    using store_t::m_;

    SHADER_MATH_INLINE fvec() : store_t(mreg()) {}
    SHADER_MATH_INLINE explicit fvec(mreg m) : store_t(m) {}
    // bool3(true, false, true) / bool3(true): bools or numbers (bool3(1, 0, 1))
    template <class... Bs>
        requires(sizeof...(Bs) == N && (BoolCtorArg<Bs> && ...))
    SHADER_MATH_INLINE fvec(Bs... bs) : store_t(from_bools({to_bool(bs)...})) {}
    // a bool splats implicitly in HLSL (bool3 b = true), only through a
    // constructor in GLSL (bvec3(true))
    template <class B>
        requires BoolCtorArg<B>
    SHADER_MATH_INLINE explicit(is_glsl_v<Lg>) fvec(B s)
        : store_t(from_bools({to_bool(s), to_bool(s), to_bool(s), to_bool(s)})) {}
    // conversion from a numeric vector or swizzle: true where the component is
    // not zero (NaN included); implicit in HLSL (bool3 b = v, also from a
    // wider vector), a constructor in GLSL (bvec3(v))
    template <class V>
        requires(!is_glsl_v<Lg> && VecOf<V, Lg> && vec_size_v<V> >= N)
    SHADER_MATH_INLINE explicit(CutProxy<V, N, Lg>) fvec(const V& v)
        : store_t(vops<vec_elem_t<V>>::cmp_ne(to_vec(v).q_, vops<vec_elem_t<V>>::zero())) {}
    template <class V>
        requires(VecLike<V> && !(!is_glsl_v<Lg> && VecOf<V, Lg>) &&
                 (vec_size_v<V> == N || (VecOf<V, Lg> && vec_size_v<V> > N)))
    SHADER_MATH_INLINE explicit fvec(const V& v)
        : store_t(vops<vec_elem_t<V>>::cmp_ne(to_vec(v).q_, vops<vec_elem_t<V>>::zero())) {}
    // the first N components of a wider bool vector (HLSL)
    template <int M>
        requires(!is_glsl_v<Lg> && (M > N))
    SHADER_MATH_INLINE fvec(const bvec<M, Lg>& o) : store_t(o.m_) {}
    template <int M>
        requires(is_glsl_v<Lg> && (M > N))
    SHADER_MATH_INLINE explicit fvec(const bvec<M, Lg>& o) : store_t(o.m_) {}
    template <int M, int... Is>
        requires(!is_glsl_v<Lg> && (static_cast<int>(sizeof...(Is)) > N))
    SHADER_MATH_INLINE explicit fvec(const bswzn<M, Lg, Is...>& o) : store_t(to_bvec(o).m_) {}
    template <class V>
        requires CutProxy<V, N, Lg>
    SHADER_MATH_INLINE fvec& operator=(const V& v) {
        return *this = fvec(v);
    }
    // component lists with vectors in them (bool4(b, s)); GLSL cuts the last
    // argument short
    template <class... As>
        requires(sizeof...(As) >= 2 && (any_vector_arg<As...> || any_matrix_arg<As...>) &&
                 ((bool_arg_size<Lg, As>() + ...) == N ||
                  (is_glsl_v<Lg> && ctor_fill<N, float, Lg, true, As...>() == 2)))
    SHADER_MATH_INLINE fvec(const As&... as) : store_t(mreg()) {
        bool t[4] = {false, false, false, false};
        int k = 0;
        (put_bools(t, k, as), ...);
        m_ = from_bools({t[0], t[1], t[2], t[3]});
    }
    // GLSL: from the first components of a matrix (bvec4(m2)); HLSL: from the
    // matrices a vector takes (see fvec)
    template <class A>
        requires(is_glsl_v<Lg> && mat_size_v<A> >= N)
    SHADER_MATH_INLINE explicit fvec(const A& m) : store_t(from_matrix(m)) {}
    template <class A>
        requires(!is_glsl_v<Lg> && mat_size_v<A> >= N && mat_to_vec<A, N>)
    SHADER_MATH_INLINE fvec(const A& m) : store_t(from_matrix(m)) {}
    // ... and from the other language's bool vector
    template <class Lg2>
        requires(!std::is_same_v<Lg2, Lg>)
    SHADER_MATH_INLINE explicit fvec(const bvec<N, Lg2>& o) : store_t(o.m_) {}
    SHADER_MATH_INLINE fvec(const fvec& o) : store_t(o.m_) {}
    SHADER_MATH_INLINE fvec& operator=(const fvec& o) {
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
// With SHADER_MATH_FINITE_MATH they look at the bits.
template <int N, class T, class Lg>
    requires(N >= 2 && !is_int_elem_v<T>)
SHADER_MATH_INLINE bvec<N, Lg> isnan(const fvec<N, T, Lg>& v) {
#if defined(SHADER_MATH_FINITE_MATH)
    return bvec<N, Lg>(lanes_abs_bits<T>(v.q_, fbits_t<T>(inf_bits<T> + 1), std::numeric_limits<fbits_t<T>>::max()));
#else
    return bvec<N, Lg>(vops<T>::cmp_ne(v.q_, v.q_));
#endif
}
template <int N, class T, class Lg>
    requires(N >= 2 && !is_int_elem_v<T>)
SHADER_MATH_INLINE bvec<N, Lg> isinf(const fvec<N, T, Lg>& v) {
#if defined(SHADER_MATH_FINITE_MATH)
    return bvec<N, Lg>(lanes_abs_bits<T>(v.q_, inf_bits<T>, inf_bits<T>));
#else
    using LimT = std::conditional_t<std::is_same_v<T, double>, double, float>;
    const auto inf = vops<T>::splat(static_cast<T>(std::numeric_limits<LimT>::infinity()));
    return bvec<N, Lg>(vops<T>::cmp_eq(vops<T>::abs(v.q_), inf));
#endif
}
template <int N, class T, class Lg>
    requires(N >= 2 && !is_int_elem_v<T>)
SHADER_MATH_INLINE bvec<N, Lg> isfinite_impl(const fvec<N, T, Lg>& v) {
#if defined(SHADER_MATH_FINITE_MATH)
    return bvec<N, Lg>(lanes_abs_bits<T>(v.q_, fbits_t<T>(0), fbits_t<T>(inf_bits<T> - 1)));
#else
    using LimT = std::conditional_t<std::is_same_v<T, double>, double, float>;
    const auto inf = vops<T>::splat(static_cast<T>(std::numeric_limits<LimT>::infinity()));
    return bvec<N, Lg>(vops<T>::cmp_lt(vops<T>::abs(v.q_), inf));
#endif
}
// not zero, subnormal, infinite or NaN
template <int N, class T, class Lg>
    requires(N >= 2 && !is_int_elem_v<T>)
SHADER_MATH_INLINE bvec<N, Lg> isnormal_impl(const fvec<N, T, Lg>& v) {
#if defined(SHADER_MATH_FINITE_MATH)
    return bvec<N, Lg>(lanes_abs_bits<T>(v.q_, min_bits<T>, fbits_t<T>(inf_bits<T> - 1)));
#else
    using LimT = std::conditional_t<std::is_same_v<T, double>, double, float>;
    const auto inf = vops<T>::splat(static_cast<T>(std::numeric_limits<LimT>::infinity()));
    const auto min = vops<T>::splat(
        static_cast<T>(sizeof(T) == 2 ? LimT(0x1p-14) : std::numeric_limits<LimT>::min()));
    const auto a = vops<T>::abs(v.q_);
    return bvec<N, Lg>(vops<float>::m_and(vops<T>::cmp_ge(a, min), vops<T>::cmp_lt(a, inf)));
#endif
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

}  // namespace detail
}  // namespace shader_math
