// fvec<N, T, Lg>, the vector of both languages, and one-component vectors.
// Included exclusively via <shader_math/vector.hpp>; do not include directly.
#pragma once

#if !defined(SHADER_MATH_VECTOR_PARTS)
#  error "shader-math: include <shader_math/vector.hpp> instead of detail/fvec.hpp"
#endif

namespace shader_math {
namespace detail {

// ---- fvec -----------------------------------------------------------------
// The register and the swizzle members share one union, so each language's
// swizzle set lives in the storage specialization for its tag. The copy
// operations are user-provided: implicit ones would make the compiler resolve
// the copy operations of every swizzle member (front-end time).
template <int N, class T, class Lg>
struct fvec_store;
// The internal vectors have no swizzles; the storage of the two languages is
// in detail/vec_store.hpp.
template <int W, class T>
struct fvec_store<W, T, lane_tag> {
    static constexpr int N = W;
    using Lg = lane_tag;
    union {
        vreg<T> q_;
        T comp_[4];
    };
    SHADER_MATH_INLINE explicit fvec_store(vreg<T> r) : q_(r) {}
    SHADER_MATH_INLINE fvec_store(const fvec_store& o) : q_(o.q_) {}
    SHADER_MATH_INLINE fvec_store& operator=(const fvec_store& o) {
        q_ = o.q_;
        return *this;
    }
};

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
    // From a wider swizzle it is explicit in HLSL too (CutProxy).
    template <int N2, class U>
        requires(!is_glsl_v<Lg> && (N2 > N) && !std::is_same_v<U, bool> && arg_elem_v<U, T, Lg>)
    SHADER_MATH_INLINE fvec(const fvec<N2, U, Lg>& o) : store_t(cut(o)) {}
    template <int N2, class U>
        requires(is_glsl_v<Lg> && (N2 > N) && !std::is_same_v<U, bool> && CvtScalar<U, T>)
    SHADER_MATH_INLINE explicit fvec(const fvec<N2, U, Lg>& o) : store_t(cut(o)) {}
    template <class U, int M, int... Is>
        requires(!is_glsl_v<Lg> && (static_cast<int>(sizeof...(Is)) > N) && arg_elem_v<U, T, Lg>)
    SHADER_MATH_INLINE explicit fvec(const swz<U, M, Lg, Is...>& s)
        : store_t(cut(fvec<static_cast<int>(sizeof...(Is)), U, Lg>(s))) {}
    template <class V>
        requires CutProxy<V, N, Lg>
    SHADER_MATH_INLINE fvec& operator=(const V& v) {
        return *this = fvec(v);
    }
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
        requires(std::is_same_v<Lg2, Lg> && !std::is_same_v<U, bool> && implicit_elem_v<U, T, Lg>)
    SHADER_MATH_INLINE fvec(const fvec<N, U, Lg2>& o) : store_t(convert(o)) {}
    template <class U, class Lg2>
        requires((!std::is_same_v<U, T> || !std::is_same_v<Lg2, Lg>) && !std::is_same_v<U, bool> &&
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
    SHADER_MATH_INLINE explicit(sizeof...(Is) > N) fvec(const bswzn<M, Lg, Is...>& b) : fvec(to_bvec(b)) {}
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
        requires(!is_glsl_v<Lg> && is_shader_scalar_v<S>)
    SHADER_MATH_INLINE T& operator[](const S& s) {
        return comp_[static_cast<int>(s)];
    }
    template <class S>
        requires(!is_glsl_v<Lg> && is_shader_scalar_v<S>)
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
        if constexpr (std::is_same_v<T, double>)  // a load of the four would wait for their stores
            return ops_t::set(t[0], t[1], t[2], t[3]);
        else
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
        } else if constexpr (is_int_elem_v<U> && sizeof(U) == 2 && is_int32_elem_v<T>) {
            return vops<U>::widen(o.q_);
        } else if constexpr (is_int_elem_v<U> && sizeof(U) == 2 && sizeof(T) == 8) {
            return convert(fvec<N, typename vops<U>::W, Lg2>(vops<U>::widen(o.q_)));
        } else if constexpr (is_int32_elem_v<U> && is_int_elem_v<T> && sizeof(T) == 8 &&
                             requires { ops_t::template from_i32<U>(o.q_); }) {
            return ops_t::template from_i32<U>(o.q_);
        } else if constexpr (is_int32_elem_v<U> && is_int_elem_v<T> && sizeof(T) == 2) {
            return ops_t::narrow(o.q_);  // modulo 2^16
        } else if constexpr (std::is_same_v<U, float> && std::is_same_v<T, double> &&
                             requires { ops_t::from_f32(o.q_); }) {
            return ops_t::from_f32(o.q_);
        } else if constexpr (std::is_same_v<U, double> && std::is_same_v<T, float> &&
                             requires { vops<U>::to_f32(o.q_); }) {
            return vops<U>::to_f32(o.q_);
        } else if constexpr (std::is_same_v<U, double> && is_int32_elem_v<T> &&
                             requires { vops<U>::template to_i32<T>(o.q_); }) {
            return vops<U>::template to_i32<T>(o.q_);
        } else if constexpr (std::is_same_v<U, double> && is_int_elem_v<T> && sizeof(T) == 8 &&
                             requires { ops_t::from_f64(data(o.q_)); }) {
            return ops_t::from_f64(data(o.q_));
        } else {
            return ops_t::set(elem_cast<T>(o[0]), elem_cast<T>(o[1]),
                              N > 2 ? elem_cast<T>(o[2]) : T(0.0f),
                              N > 3 ? elem_cast<T>(o[3]) : T(0.0f));
        }
    }
};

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
    SHADER_MATH_INLINE operator F() const {
        return static_cast<F>(static_cast<float>(comp_[0]));
    }
    SHADER_MATH_INLINE T& operator[](int) { return comp_[0]; }
    SHADER_MATH_INLINE const T& operator[](int) const { return comp_[0]; }

    SHADER_MATH_INLINE fvec& operator++()
        requires(!std::is_same_v<T, bool>)
    {
        comp_[0] = lane_apply(comp_[0], T(1), SHADER_MATH_LANE_OP(+));
        return *this;
    }
    SHADER_MATH_INLINE fvec& operator--()
        requires(!std::is_same_v<T, bool>)
    {
        comp_[0] = lane_apply(comp_[0], T(1), SHADER_MATH_LANE_OP(-));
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

}  // namespace detail
}  // namespace shader_math
