// Matrix types.
//   hlsl::matrix<T, R, C> : R rows x C cols, row-register storage, row-major ctor fill.
//   glsl::matrix<C,R,T> : C cols x R rows, column-register storage, column-major fill.
// The two are distinct types (operator* differs); conversion is explicit.
// hlsl floatRxC corresponds to glsl matCxR (same mathematical object); the
// same shape correspondence holds for the half aliases (halfRxC / f16matCxR).
#pragma once

#include "vector.hpp"

namespace shader_math {

namespace glsl {
template <int Cn, int Rn, class T = float>
struct matrix;
}

namespace detail {

// Single-element accessor proxy for HLSL _mRC / _RC members.
// Declared for all 16 positions on every matrix; out-of-range positions fail
// at the point of use.
template <class T, int R, int C, int RI, int CI>
struct SHADER_MATH_MAY_ALIAS mswz;
template <class T, int R, int C, int RI, int CI>
struct scalar_elem<mswz<T, R, C, RI, CI>> {
    using type = T;
};
template <class T, int R, int C, int RI, int CI>
struct scalar_value<mswz<T, R, C, RI, CI>> {
    using type = T;
};
template <class T, int R, int C, int RI, int CI>
struct scalar_lang<mswz<T, R, C, RI, CI>> {
    using type = hlsl::lang_tag;
};

// Its conversions that are templates, in a base for the reason of comp_base.
template <class T, int R, int C, int RI, int CI, bool = comp_converts_v<T>>
struct SHADER_MATH_MAY_ALIAS elem_base {};
template <class T, int R, int C, int RI, int CI>
struct SHADER_MATH_MAY_ALIAS elem_base<T, R, C, RI, CI, false> {
    static constexpr bool valid = (RI >= 0 && RI < R && CI >= 0 && CI < C);
    SHADER_MATH_INLINE const T& get() const {
        static_assert(valid, "shader-math: matrix element accessor out of range for this matrix size");
        return static_cast<const mswz<T, R, C, RI, CI>&>(*this).d[RI * 4 + CI];
    }
    // f(m._11) for an inout / out parameter, as f(v.x)
    template <class S>
        requires(valid && (std::is_same_v<S, T> || std::is_same_v<S, shader_scalar<T, hlsl::lang_tag>>))
    SHADER_MATH_INLINE operator S&() & {
        return reinterpret_cast<S&>(static_cast<mswz<T, R, C, RI, CI>&>(*this).d[RI * 4 + CI]);
    }
    template <class S>
        requires CompToScalar<S, T>
    SHADER_MATH_INLINE explicit(!CompWidens<S, T>) operator S() const {
        return elem_cast<S>(get());
    }
    template <class F>
        requires(is_soft_half_v<T> && std::is_floating_point_v<F>)
    SHADER_MATH_INLINE operator F() const {
        return static_cast<F>(static_cast<float>(get()));
    }
    // the other element of a ?: of half matrices, or a component, as for swz
    template <int R2, int C2, int RJ, int CJ>
        requires(is_half_elem_v<T> && valid && mswz<T, R2, C2, RJ, CJ>::valid &&
                 ((R * 4 + C) * 16 + RI * 4 + CI < (R2 * 4 + C2) * 16 + RJ * 4 + CJ))
    SHADER_MATH_INLINE operator mswz<T, R2, C2, RJ, CJ>() const {
        mswz<T, R2, C2, RJ, CJ> r{};
        r.d[RJ * 4 + CJ] = get();
        return r;
    }
    template <int N, int I>
        requires(is_half_elem_v<T> && valid && I < N)
    SHADER_MATH_INLINE operator swz<T, N, hlsl::lang_tag, I>() const {
        swz<T, N, hlsl::lang_tag, I> r{};
        r.d[I] = get();
        return r;
    }
};

template <class T, int R, int C, int RI, int CI>
struct SHADER_MATH_MAY_ALIAS mswz : elem_base<T, R, C, RI, CI> {
    static constexpr bool valid = (RI >= 0 && RI < R && CI >= 0 && CI < C);
    T d[R * 4];

    // Trivial copy (a proxy passed by value, e.g. float2(m._11, m._22)) is
    // declared explicitly because the copy assignment below is user-defined.
    mswz() = default;
    mswz(const mswz&) = default;
    template <class V>
        requires cuts_v<V, T, hlsl::lang_tag>
    mswz(const V&) {
        static_assert(!cuts_v<V, T, hlsl::lang_tag>, "shader-math: this vector cannot be assigned here");
    }

    // the conversions of v.x (comp_converts_v)
    SHADER_MATH_INLINE operator T&() &
        requires(valid && comp_converts_v<T>)
    {
        return d[RI * 4 + CI];
    }
    SHADER_MATH_INLINE operator T() const
        requires comp_converts_v<T>
    {
        static_assert(valid, "shader-math: matrix element accessor out of range for this matrix size");
        return d[RI * 4 + CI];
    }
    template <class S>
        requires(valid && CvtScalar<S, T>)
    SHADER_MATH_INLINE mswz& operator=(const S& s) {
        d[RI * 4 + CI] = elem_cast<T>(s);
        return *this;
    }
    // the first component of a vector or matrix
    template <class S>
        requires(valid && (ctor_arg_size<T, hlsl::lang_tag, true, S>() > 1))
    SHADER_MATH_INLINE mswz& operator=(const S& s) {
        int k = 0;
        put_components<T>(&d[RI * 4 + CI], k, 1, s);
        return *this;
    }
    SHADER_MATH_INLINE mswz& operator=(const mswz& o)
        requires(valid)
    {
        d[RI * 4 + CI] = o.d[RI * 4 + CI];
        return *this;
    }
    template <class T2, int R2, int C2, int RJ, int CJ>
    SHADER_MATH_INLINE mswz& operator=(const mswz<T2, R2, C2, RJ, CJ>& o)
        requires(valid && mswz<T2, R2, C2, RJ, CJ>::valid && std::is_same_v<T2, T>)
    {
        d[RI * 4 + CI] = static_cast<T>(o);
        return *this;
    }
    // m._11++ / --m._m00
    SHADER_MATH_INLINE mswz& operator++()
        requires valid
    {
        d[RI * 4 + CI] = lane_apply(d[RI * 4 + CI], T(1.0f), SHADER_MATH_LANE_OP(+));
        return *this;
    }
    SHADER_MATH_INLINE mswz& operator--()
        requires valid
    {
        d[RI * 4 + CI] = lane_apply(d[RI * 4 + CI], T(1.0f), SHADER_MATH_LANE_OP(-));
        return *this;
    }
    SHADER_MATH_INLINE T operator++(int)
        requires valid
    {
        const T old = d[RI * 4 + CI];
        d[RI * 4 + CI] = lane_apply(old, T(1.0f), SHADER_MATH_LANE_OP(+));
        return old;
    }
    SHADER_MATH_INLINE T operator--(int)
        requires valid
    {
        const T old = d[RI * 4 + CI];
        d[RI * 4 + CI] = lane_apply(old, T(1.0f), SHADER_MATH_LANE_OP(-));
        return old;
    }
};

// ... of a bool matrix, whose rows are mask registers (bools for one column)
template <int C>
struct SHADER_MATH_MAY_ALIAS bool_row {
    mreg m;
    SHADER_MATH_INLINE bool get(int c) const { return ops::lane_b(m, c); }
    SHADER_MATH_INLINE void set(int c, bool b) { m = mask_with_lane(m, c, b); }
    SHADER_MATH_INLINE bref<hlsl::lang_tag> ref(int c) { return bref<hlsl::lang_tag>(m, c); }
};
template <>
struct SHADER_MATH_MAY_ALIAS bool_row<1> {
    bool m[4];
    SHADER_MATH_INLINE bool get(int) const { return m[0]; }
    SHADER_MATH_INLINE void set(int, bool b) { m[0] = b; }
    SHADER_MATH_INLINE bool& ref(int) { return m[0]; }
};
template <int R, int C, int RI, int CI>
struct SHADER_MATH_MAY_ALIAS mswz<bool, R, C, RI, CI> {
    static constexpr bool valid = (RI >= 0 && RI < R && CI >= 0 && CI < C);
    bool_row<C> d[R];

    mswz() = default;
    mswz(const mswz&) = default;

    SHADER_MATH_INLINE operator bool() const {
        static_assert(valid, "shader-math: matrix element accessor out of range for this matrix size");
        return d[RI].get(CI);
    }
    template <class S>
        requires(valid && ctor_arg_size<bool, hlsl::lang_tag, true, S>() >= 1)
    SHADER_MATH_INLINE mswz& operator=(const S& s) {
        bool b = false;
        int k = 0;
        put_components<bool>(&b, k, 1, s);
        return set(b);
    }
    SHADER_MATH_INLINE mswz& operator=(const mswz& o)
        requires(valid)
    {
        return set(static_cast<bool>(o));
    }

private:
    SHADER_MATH_INLINE mswz& set(bool b) {
        d[RI].set(CI, b);
        return *this;
    }
};

// Members shared by hlsl::matrix and, under SHADER_MATH_MATRIX_SWIZZLE, its
// storage base: the row registers, a flat view, and the 16 single-element
// accessors (declared for every shape; out-of-range ones fail where used).
#define SM_HMAT_COMMON(R, C)                                                         \
    ::shader_math::detail::hvec<C, T> row_[R];                                       \
    T flat_[R * 4];                                                                  \
    SM_HMAT_ELEMENTS(R, C)
#define SM_HMAT_ELEMENTS(R, C)                                                       \
    /* zero-based element accessors */                                               \
    ::shader_math::detail::mswz<T, R, C, 0, 0> _m00;                                 \
    ::shader_math::detail::mswz<T, R, C, 0, 1> _m01;                                 \
    ::shader_math::detail::mswz<T, R, C, 0, 2> _m02;                                 \
    ::shader_math::detail::mswz<T, R, C, 0, 3> _m03;                                 \
    ::shader_math::detail::mswz<T, R, C, 1, 0> _m10;                                 \
    ::shader_math::detail::mswz<T, R, C, 1, 1> _m11;                                 \
    ::shader_math::detail::mswz<T, R, C, 1, 2> _m12;                                 \
    ::shader_math::detail::mswz<T, R, C, 1, 3> _m13;                                 \
    ::shader_math::detail::mswz<T, R, C, 2, 0> _m20;                                 \
    ::shader_math::detail::mswz<T, R, C, 2, 1> _m21;                                 \
    ::shader_math::detail::mswz<T, R, C, 2, 2> _m22;                                 \
    ::shader_math::detail::mswz<T, R, C, 2, 3> _m23;                                 \
    ::shader_math::detail::mswz<T, R, C, 3, 0> _m30;                                 \
    ::shader_math::detail::mswz<T, R, C, 3, 1> _m31;                                 \
    ::shader_math::detail::mswz<T, R, C, 3, 2> _m32;                                 \
    ::shader_math::detail::mswz<T, R, C, 3, 3> _m33;                                 \
    /* one-based element accessors */                                                \
    ::shader_math::detail::mswz<T, R, C, 0, 0> _11;                                  \
    ::shader_math::detail::mswz<T, R, C, 0, 1> _12;                                  \
    ::shader_math::detail::mswz<T, R, C, 0, 2> _13;                                  \
    ::shader_math::detail::mswz<T, R, C, 0, 3> _14;                                  \
    ::shader_math::detail::mswz<T, R, C, 1, 0> _21;                                  \
    ::shader_math::detail::mswz<T, R, C, 1, 1> _22;                                  \
    ::shader_math::detail::mswz<T, R, C, 1, 2> _23;                                  \
    ::shader_math::detail::mswz<T, R, C, 1, 3> _24;                                  \
    ::shader_math::detail::mswz<T, R, C, 2, 0> _31;                                  \
    ::shader_math::detail::mswz<T, R, C, 2, 1> _32;                                  \
    ::shader_math::detail::mswz<T, R, C, 2, 2> _33;                                  \
    ::shader_math::detail::mswz<T, R, C, 2, 3> _34;                                  \
    ::shader_math::detail::mswz<T, R, C, 3, 0> _41;                                  \
    ::shader_math::detail::mswz<T, R, C, 3, 1> _42;                                  \
    ::shader_math::detail::mswz<T, R, C, 3, 2> _43;                                  \
    ::shader_math::detail::mswz<T, R, C, 3, 3> _44;

#if defined(SHADER_MATH_MATRIX_SWIZZLE3) && !defined(SHADER_MATH_MATRIX_SWIZZLE)
#  define SHADER_MATH_MATRIX_SWIZZLE
#endif
#if defined(SHADER_MATH_MATRIX_SWIZZLE)
// ---- multi-element accessors (_m00_m11, _11_22_33), opt-in -----------------
// HLSL reads any list of 2 to 4 elements and writes one without repeats.
// Here the lists are opt-in and limited to the matrix's own shape:
// SHADER_MATH_MATRIX_SWIZZLE declares the 2-element lists (a 4x4 gets
// 2 x 16^2 members), SHADER_MATH_MATRIX_SWIZZLE3 adds the 3-element ones
// (2 x 16^3 more, an order of magnitude more front-end time on gcc).
// 4-element lists would multiply that by 16 again; build those vectors from
// rows or single elements (float4(m._m00, m._m11, m._m22, m._m33)).

// F = flat register offsets (row * 4 + column) of the selected elements.
template <class T, int R, int... F>
struct SHADER_MATH_MAY_ALIAS mmswz {
    static constexpr int K = static_cast<int>(sizeof...(F));
    static constexpr bool writable = swz_unique<F...>();
    static constexpr int at[] = {F...};
    T d[R * 4];

    mmswz() = default;
    mmswz(const mmswz&) = default;

    SHADER_MATH_INLINE operator hvec<K, T>() const { return hvec<K, T>(d[F]...); }
    // to what that vector converts to: another element type, fewer components
    // (explicit, see CutProxy)
    // (a bool vector takes it itself)
    template <int N, class U>
        requires(!(N == K && std::is_same_v<U, T>) && !std::is_same_v<U, bool> &&
                 std::is_convertible_v<hvec<K, T>, hvec<N, U>>)
    SHADER_MATH_INLINE explicit(N < K) operator hvec<N, U>() const {
        return hvec<N, U>(hvec<K, T>(*this));
    }

    // m._m00_m11[i]
    SHADER_MATH_INLINE T operator[](int i) const { return d[at[i]]; }
    SHADER_MATH_INLINE T& operator[](int i) { return d[at[i]]; }

    SHADER_MATH_INLINE mmswz& operator=(const hvec<K, T>& v)
        requires(writable)
    {
        // read first: v may be a row of the matrix these elements are part of
        const hvec<K, T> src(v);
        int k = 0;
        ((d[F] = src[k++]), ...);
        return *this;
    }
    SHADER_MATH_INLINE mmswz& operator=(const mmswz& o)
        requires(writable)
    {
        return *this = hvec<K, T>(o);
    }
    template <class V>
        requires(writable && CutProxy<V, K, hlsl::lang_tag>)
    SHADER_MATH_INLINE mmswz& operator=(const V& o) {
        return *this = hvec<K, T>(o);
    }
    template <class V>
        requires(writable && !std::is_same_v<V, mmswz> && std::is_same_v<vec_t<V>, hvec<K, T>>)
    SHADER_MATH_INLINE mmswz& operator=(const V& o) {
        return *this = hvec<K, T>(to_vec(o));  // gather first: m._m00_m01 = m._m01_m00
    }
};

template <class T, int R, int... F>
struct vec_traits<mmswz<T, R, F...>> {
    static constexpr int size = static_cast<int>(sizeof...(F));
    using elem = T;
    using lang = hlsl::lang_tag;
    static SHADER_MATH_INLINE hvec<size, T> get(const mmswz<T, R, F...>& s) {
        return hvec<size, T>(s);
    }
};

// ... of a bool matrix, whose rows are bool_row
template <int C, int R, int... F>
struct SHADER_MATH_MAY_ALIAS mmswz<bool_row<C>, R, F...> {
    static constexpr int K = static_cast<int>(sizeof...(F));
    static constexpr bool writable = swz_unique<F...>();
    static constexpr int at[] = {F...};
    using vec = bvec<K, hlsl::lang_tag>;
    bool_row<C> d[R];

    mmswz() = default;
    mmswz(const mmswz&) = default;

    SHADER_MATH_INLINE operator vec() const { return vec(d[F / 4].get(F % 4)...); }
    template <int N, class U>
        requires(!(N == K && std::is_same_v<U, bool>) && std::is_convertible_v<vec, fvec<N, U, hlsl::lang_tag>>)
    SHADER_MATH_INLINE explicit(N < K) operator fvec<N, U, hlsl::lang_tag>() const {
        return vec(*this);
    }
    SHADER_MATH_INLINE bool operator[](int i) const { return d[at[i] / 4].get(at[i] % 4); }
    SHADER_MATH_INLINE decltype(auto) operator[](int i) { return d[at[i] / 4].ref(at[i] % 4); }

    SHADER_MATH_INLINE mmswz& operator=(const vec& v)
        requires(writable)
    {
        const vec src(v);
        int k = 0;
        (d[F / 4].set(F % 4, src[k++]), ...);
        return *this;
    }
    SHADER_MATH_INLINE mmswz& operator=(const mmswz& o)
        requires(writable)
    {
        return *this = vec(o);
    }
    template <class V>
        requires(writable && CutProxy<V, K, hlsl::lang_tag>)
    SHADER_MATH_INLINE mmswz& operator=(const V& o) {
        return *this = vec(o);
    }
};

template <int C, int R, int... F>
struct bvec_traits<mmswz<bool_row<C>, R, F...>> {
    static constexpr int size = static_cast<int>(sizeof...(F));
    using lang = hlsl::lang_tag;
};
template <int C, int R, int... F>
struct vec_traits<mmswz<bool_row<C>, R, F...>> {
    static constexpr int size = 0;
    using lang = void;
};

// m._m00_m11++
#  define SM_MMSWZ_STEP(sym)                                                                \
      template <class T, int R, int... F>                                                   \
          requires(swz_unique<F...>())                                                      \
      SHADER_MATH_INLINE mmswz<T, R, F...>& operator sym##sym(mmswz<T, R, F...>& a) {       \
          return a = hvec<sizeof...(F), T>(a) sym T(1.0f);                                  \
      }                                                                                     \
      template <class T, int R, int... F>                                                   \
          requires(swz_unique<F...>())                                                      \
      SHADER_MATH_INLINE hvec<sizeof...(F), T> operator sym##sym(mmswz<T, R, F...>& a, int) { \
          const hvec<sizeof...(F), T> old(a);                                               \
          a = old sym T(1.0f);                                                              \
          return old;                                                                       \
      }
SM_MMSWZ_STEP(+)
SM_MMSWZ_STEP(-)
#  undef SM_MMSWZ_STEP

// Member generation: three nested loops over the shape's positions. A
// position is four tokens (zero-based row and column, one-based row and
// column); each level has its own loop macros because a macro does not
// expand inside its own expansion.
#  define SM_MX_RA1(R, C, F) SM_MX_CA##C(R, C, F, 0, 1)
#  define SM_MX_RA2(R, C, F) SM_MX_RA1(R, C, F) SM_MX_CA##C(R, C, F, 1, 2)
#  define SM_MX_RA3(R, C, F) SM_MX_RA2(R, C, F) SM_MX_CA##C(R, C, F, 2, 3)
#  define SM_MX_RA4(R, C, F) SM_MX_RA3(R, C, F) SM_MX_CA##C(R, C, F, 3, 4)
#  define SM_MX_CA1(R, C, F, r, s) F(R, C, r, 0, s, 1)
#  define SM_MX_CA2(R, C, F, r, s) SM_MX_CA1(R, C, F, r, s) F(R, C, r, 1, s, 2)
#  define SM_MX_CA3(R, C, F, r, s) SM_MX_CA2(R, C, F, r, s) F(R, C, r, 2, s, 3)
#  define SM_MX_CA4(R, C, F, r, s) SM_MX_CA3(R, C, F, r, s) F(R, C, r, 3, s, 4)

#  define SM_MX_RB1(R, C, F, a, b, a1, b1) SM_MX_CB##C(R, C, F, a, b, a1, b1, 0, 1)
#  define SM_MX_RB2(R, C, F, a, b, a1, b1) \
      SM_MX_RB1(R, C, F, a, b, a1, b1) SM_MX_CB##C(R, C, F, a, b, a1, b1, 1, 2)
#  define SM_MX_RB3(R, C, F, a, b, a1, b1) \
      SM_MX_RB2(R, C, F, a, b, a1, b1) SM_MX_CB##C(R, C, F, a, b, a1, b1, 2, 3)
#  define SM_MX_RB4(R, C, F, a, b, a1, b1) \
      SM_MX_RB3(R, C, F, a, b, a1, b1) SM_MX_CB##C(R, C, F, a, b, a1, b1, 3, 4)
#  define SM_MX_CB1(R, C, F, a, b, a1, b1, r, s) F(R, C, a, b, a1, b1, r, 0, s, 1)
#  define SM_MX_CB2(R, C, F, a, b, a1, b1, r, s) \
      SM_MX_CB1(R, C, F, a, b, a1, b1, r, s) F(R, C, a, b, a1, b1, r, 1, s, 2)
#  define SM_MX_CB3(R, C, F, a, b, a1, b1, r, s) \
      SM_MX_CB2(R, C, F, a, b, a1, b1, r, s) F(R, C, a, b, a1, b1, r, 2, s, 3)
#  define SM_MX_CB4(R, C, F, a, b, a1, b1, r, s) \
      SM_MX_CB3(R, C, F, a, b, a1, b1, r, s) F(R, C, a, b, a1, b1, r, 3, s, 4)

#  define SM_MX_RC1(R, C, F, a, b, a1, b1, e, f, e1, f1) \
      SM_MX_CC##C(R, C, F, a, b, a1, b1, e, f, e1, f1, 0, 1)
#  define SM_MX_RC2(R, C, F, a, b, a1, b1, e, f, e1, f1)        \
      SM_MX_RC1(R, C, F, a, b, a1, b1, e, f, e1, f1)            \
      SM_MX_CC##C(R, C, F, a, b, a1, b1, e, f, e1, f1, 1, 2)
#  define SM_MX_RC3(R, C, F, a, b, a1, b1, e, f, e1, f1)        \
      SM_MX_RC2(R, C, F, a, b, a1, b1, e, f, e1, f1)            \
      SM_MX_CC##C(R, C, F, a, b, a1, b1, e, f, e1, f1, 2, 3)
#  define SM_MX_RC4(R, C, F, a, b, a1, b1, e, f, e1, f1)        \
      SM_MX_RC3(R, C, F, a, b, a1, b1, e, f, e1, f1)            \
      SM_MX_CC##C(R, C, F, a, b, a1, b1, e, f, e1, f1, 3, 4)
#  define SM_MX_CC1(R, C, F, a, b, a1, b1, e, f, e1, f1, r, s) \
      F(R, C, a, b, a1, b1, e, f, e1, f1, r, 0, s, 1)
#  define SM_MX_CC2(R, C, F, a, b, a1, b1, e, f, e1, f1, r, s)  \
      SM_MX_CC1(R, C, F, a, b, a1, b1, e, f, e1, f1, r, s)      \
      F(R, C, a, b, a1, b1, e, f, e1, f1, r, 1, s, 2)
#  define SM_MX_CC3(R, C, F, a, b, a1, b1, e, f, e1, f1, r, s)  \
      SM_MX_CC2(R, C, F, a, b, a1, b1, e, f, e1, f1, r, s)      \
      F(R, C, a, b, a1, b1, e, f, e1, f1, r, 2, s, 3)
#  define SM_MX_CC4(R, C, F, a, b, a1, b1, e, f, e1, f1, r, s)  \
      SM_MX_CC3(R, C, F, a, b, a1, b1, e, f, e1, f1, r, s)      \
      F(R, C, a, b, a1, b1, e, f, e1, f1, r, 3, s, 4)

// level 1 picks the first element, level 2 declares the pairs (and with
// SHADER_MATH_MATRIX_SWIZZLE3 recurses), level 3 declares the triples; each
// list in both spellings
#  if defined(SHADER_MATH_MATRIX_SWIZZLE3)
#    define SM_MX_TRIPLES(R, C, a, b, a1, b1, e, f, e1, f1) \
        SM_MX_RC##R(R, C, SM_MX_AT3, a, b, a1, b1, e, f, e1, f1)
#  else
#    define SM_MX_TRIPLES(R, C, a, b, a1, b1, e, f, e1, f1)
#  endif
// gcc's front-end time grows faster than linearly with the member count of
// one class scope, so on gcc each first element gets its own nested
// anonymous union (thousands of members per scope become hundreds). Nested
// anonymous unions are an extension: gcc accepts them silently, clang warns
// under -Wpedantic and gets slower, so other compilers keep one flat union.
#  if defined(__GNUC__) && !defined(__clang__)
#    define SM_MX_GROUP(...) union { __VA_ARGS__ };
#  else
#    define SM_MX_GROUP(...) __VA_ARGS__
#  endif
#  define SM_MX_AT1(R, C, a, b, a1, b1) SM_MX_GROUP(SM_MX_RB##R(R, C, SM_MX_AT2, a, b, a1, b1))
#  define SM_MX_AT2(R, C, a, b, a1, b1, e, f, e1, f1)                          \
      ::shader_math::detail::mmswz<E, R, a * 4 + b, e * 4 + f>                 \
          _m##a##b##_m##e##f, _##a1##b1##_##e1##f1;                            \
      SM_MX_TRIPLES(R, C, a, b, a1, b1, e, f, e1, f1)
#  define SM_MX_AT3(R, C, a, b, a1, b1, e, f, e1, f1, g, h, g1, h1)            \
      ::shader_math::detail::mmswz<E, R, a * 4 + b, e * 4 + f, g * 4 + h>      \
          _m##a##b##_m##e##f##_m##g##h, _##a1##b1##_##e1##f1##_##g1##h1;
#  define SM_MX_MULTI(R, C) SM_MX_RA##R(R, C, SM_MX_AT1)

// Storage of hlsl::matrix<T, R, C> with the multi-element members of its
// shape (the base keeps the union; the matrix names row_ / flat_ from it).
template <int R, int C, class T>
struct hmat_store;
// ... the type of its rows, and what the element lists (mmswz) read there
template <class T, int R, int C>
struct hmat_rows {
    using row = hvec<C, T>;
    using flat = T[R * 4];
    using elem = T;
};
template <int R, int C>
struct hmat_rows<bool, R, C> {
    using row = fvec<C, bool, hlsl::lang_tag>;
    using flat = bool_row<C>[R];
    using elem = bool_row<C>;
};
#  define SM_MX_STORE(R, C)                                \
      template <class T>                                   \
      struct SHADER_MATH_MAY_ALIAS hmat_store<R, C, T> {   \
          using E = typename hmat_rows<T, R, C>::elem;     \
          union {                                          \
              typename hmat_rows<T, R, C>::row row_[R];    \
              typename hmat_rows<T, R, C>::flat flat_;     \
              SM_HMAT_ELEMENTS(R, C)                       \
              SM_MX_MULTI(R, C)                            \
          };                                               \
          SHADER_MATH_INLINE hmat_store() : row_{} {}      \
      };
SM_MX_STORE(1, 1)
SM_MX_STORE(1, 2)
SM_MX_STORE(1, 3)
SM_MX_STORE(1, 4)
SM_MX_STORE(2, 1)
SM_MX_STORE(2, 2)
SM_MX_STORE(2, 3)
SM_MX_STORE(2, 4)
SM_MX_STORE(3, 1)
SM_MX_STORE(3, 2)
SM_MX_STORE(3, 3)
SM_MX_STORE(3, 4)
SM_MX_STORE(4, 1)
SM_MX_STORE(4, 2)
SM_MX_STORE(4, 3)
SM_MX_STORE(4, 4)
#  undef SM_MX_STORE
#  undef SM_MX_MULTI
#  undef SM_MX_AT1
#  undef SM_MX_GROUP
#  undef SM_MX_AT2
#  undef SM_MX_AT3
#  undef SM_MX_TRIPLES
#  undef SM_MX_RA1
#  undef SM_MX_RA2
#  undef SM_MX_RA3
#  undef SM_MX_RA4
#  undef SM_MX_CA1
#  undef SM_MX_CA2
#  undef SM_MX_CA3
#  undef SM_MX_CA4
#  undef SM_MX_RB1
#  undef SM_MX_RB2
#  undef SM_MX_RB3
#  undef SM_MX_RB4
#  undef SM_MX_CB1
#  undef SM_MX_CB2
#  undef SM_MX_CB3
#  undef SM_MX_CB4
#  undef SM_MX_RC1
#  undef SM_MX_RC2
#  undef SM_MX_RC3
#  undef SM_MX_RC4
#  undef SM_MX_CC1
#  undef SM_MX_CC2
#  undef SM_MX_CC3
#  undef SM_MX_CC4
#endif

// ---- determinant / inverse cores on packed dense row-major arrays ----------
// Templated on the element type; every operation rounds in T (true fp16 on
// FEAT_FP16 halves, promoted-per-op elsewhere).
//
// a*b - c*d with both products rounded. Each in a statement of its own:
// written as one expression, a compiler that fuses within an expression
// rounds one product and not the other, and the difference of two equal
// products is no longer zero.
template <class T>
SHADER_MATH_INLINE T minor2(const T& a, const T& b, const T& c, const T& d) {
    const T ab = a * b;
    const T cd = c * d;
    return ab - cd;
}

// a*b + c in a sum of products: rounded once where the target has the
// instruction (float and double; SHADER_MATH_FUSES), so that the result does
// not depend on what the compiler fuses on its own
template <class T>
SHADER_MATH_INLINE T madd(const T& a, const T& b, const T& c) {
#if defined(SHADER_MATH_FUSES)
    constexpr bool fuses = std::is_same_v<T, float> || std::is_same_v<T, double>;
#else
    constexpr bool fuses = false;
#endif
    // (if / else: MSVC calls what follows a return of `if constexpr` unreachable)
    if constexpr (fuses) {
        return std::fma(a, b, c);
    } else {
        const T ab = a * b;
        return ab + c;
    }
}

template <class T>
SHADER_MATH_INLINE T det2(const T* m) {
    return minor2(m[0], m[3], m[1], m[2]);
}

template <class T>
SHADER_MATH_INLINE T det3(const T* m) {
    const T c0 = minor2(m[4], m[8], m[5], m[7]);
    const T c1 = minor2(m[5], m[6], m[3], m[8]);
    const T c2 = minor2(m[3], m[7], m[4], m[6]);
    const T first = m[0] * c0;
    return madd(m[2], c2, madd(m[1], c1, first));
}

// the twelve minors of two rows that the 4x4 determinant and inverse share
template <class T>
struct minors4 {
    T s0, s1, s2, s3, s4, s5, c0, c1, c2, c3, c4, c5;
    SHADER_MATH_INLINE explicit minors4(const T* m)
        : s0(minor2(m[0], m[5], m[1], m[4])),
          s1(minor2(m[0], m[6], m[2], m[4])),
          s2(minor2(m[0], m[7], m[3], m[4])),
          s3(minor2(m[1], m[6], m[2], m[5])),
          s4(minor2(m[1], m[7], m[3], m[5])),
          s5(minor2(m[2], m[7], m[3], m[6])),
          c0(minor2(m[8], m[13], m[9], m[12])),
          c1(minor2(m[8], m[14], m[10], m[12])),
          c2(minor2(m[8], m[15], m[11], m[12])),
          c3(minor2(m[9], m[14], m[10], m[13])),
          c4(minor2(m[9], m[15], m[11], m[13])),
          c5(minor2(m[10], m[15], m[11], m[14])) {}
    SHADER_MATH_INLINE T det() const {
        const T first = s0 * c5;
        return madd(s5, c0, madd(-s4, c1, madd(s3, c2, madd(s2, c3, madd(-s1, c4, first)))));
    }
};

template <class T>
SHADER_MATH_INLINE T det4(const T* m) {
    return minors4<T>(m).det();
}

template <class T>
SHADER_MATH_INLINE void inv2(const T* m, T* o) {
    const T id = T(1.0f) / det2(m);
    o[0] = m[3] * id;
    o[1] = -m[1] * id;
    o[2] = -m[2] * id;
    o[3] = m[0] * id;
}

template <class T>
SHADER_MATH_INLINE void inv3(const T* m, T* o) {
    const T c0 = minor2(m[4], m[8], m[5], m[7]);
    const T c1 = minor2(m[5], m[6], m[3], m[8]);
    const T c2 = minor2(m[3], m[7], m[4], m[6]);
    const T first = m[0] * c0;
    const T id = T(1.0f) / madd(m[2], c2, madd(m[1], c1, first));
    o[0] = c0 * id;
    o[1] = minor2(m[2], m[7], m[1], m[8]) * id;
    o[2] = minor2(m[1], m[5], m[2], m[4]) * id;
    o[3] = c1 * id;
    o[4] = minor2(m[0], m[8], m[2], m[6]) * id;
    o[5] = minor2(m[2], m[3], m[0], m[5]) * id;
    o[6] = c2 * id;
    o[7] = minor2(m[1], m[6], m[0], m[7]) * id;
    o[8] = minor2(m[0], m[4], m[1], m[3]) * id;
}

// a*x + b*y + c*z, added in this order
template <class T>
SHADER_MATH_INLINE T sum3(const T& a, const T& x, const T& b, const T& y, const T& c, const T& z) {
    const T first = a * x;
    return madd(c, z, madd(b, y, first));
}

template <class T>
SHADER_MATH_INLINE void inv4(const T* m, T* o) {
    const minors4<T> k(m);
    const T s0 = k.s0, s1 = k.s1, s2 = k.s2, s3 = k.s3, s4 = k.s4, s5 = k.s5;
    const T c0 = k.c0, c1 = k.c1, c2 = k.c2, c3 = k.c3, c4 = k.c4, c5 = k.c5;
    const T id = T(1.0f) / k.det();

    o[0] = sum3(m[5], c5, -m[6], c4, m[7], c3) * id;
    o[1] = sum3(-m[1], c5, m[2], c4, -m[3], c3) * id;
    o[2] = sum3(m[13], s5, -m[14], s4, m[15], s3) * id;
    o[3] = sum3(-m[9], s5, m[10], s4, -m[11], s3) * id;
    o[4] = sum3(-m[4], c5, m[6], c2, -m[7], c1) * id;
    o[5] = sum3(m[0], c5, -m[2], c2, m[3], c1) * id;
    o[6] = sum3(-m[12], s5, m[14], s2, -m[15], s1) * id;
    o[7] = sum3(m[8], s5, -m[10], s2, m[11], s1) * id;
    o[8] = sum3(m[4], c4, -m[5], c2, m[7], c0) * id;
    o[9] = sum3(-m[0], c4, m[1], c2, -m[3], c0) * id;
    o[10] = sum3(m[12], s4, -m[13], s2, m[15], s0) * id;
    o[11] = sum3(-m[8], s4, m[9], s2, -m[11], s0) * id;
    o[12] = sum3(-m[4], c3, m[5], c1, -m[6], c0) * id;
    o[13] = sum3(m[0], c3, -m[1], c1, m[2], c0) * id;
    o[14] = sum3(-m[12], s3, m[13], s1, -m[14], s0) * id;
    o[15] = sum3(m[8], s3, -m[9], s1, m[10], s0) * id;
}

// ---- register-array cores shared by both language surfaces -----------------
// hlsl::matrix stores rows, glsl::matrix stores columns, but both are plain
// arrays of fvec<L, T, Lg>. Everything below is storage-direction agnostic; the
// mathematical correctness of reusing the row-major det/inv cores for the
// column-major pack is det(A) == det(A^T) and inv(A^T) == inv(A)^T.

// f(0) to f(N - 1) for the N registers of a matrix, written out: MSVC keeps a
// loop, and with it the matrices in memory.
template <int N, class F>
SHADER_MATH_INLINE void each_row(const F& f) {
    static_assert(N >= 1 && N <= 4);
    f(0);
    if constexpr (N > 1) f(1);
    if constexpr (N > 2) f(2);
    if constexpr (N > 3) f(3);
}

// The copy of a matrix: gcc keeps a loop, MSVC and clang do better from one
template <int N, class V>
SHADER_MATH_INLINE void copy_rows(const V* in, V* out) {
#if defined(__GNUC__) && !defined(__clang__)
    each_row<N>([&](int i) { out[i] = in[i]; });
#else
    for (int i = 0; i < N; ++i) out[i] = in[i];
#endif
}

// mad_accum for half computed in float: every step rounds, but the factors
// convert once. row(i) is register i as floats.
template <class T, int K, class F>
SHADER_MATH_INLINE vreg<T> half_mad(vreg<T> coeff, const F& row) {
    using O = vops<T>;
    const freg c = O::widen(coeff);
    freg acc = ops::mul(ops::bcast<0>(c), row(0));
    unroll<K - 1>([&]<int J>() { acc = ops::fmadd(ops::bcast<J + 1>(c), row(J + 1), O::rounded(acc)); });
    return O::narrow(acc);
}

// acc = sum_J bcast<J>(coeff) * regs[J]   (the matrix-product accumulator).
// It starts from the first product, not from zero: the sum of terms that are
// all -0 is -0, as in dot and in the compilers' output.
template <int K, int L, class T, class Lg>
SHADER_MATH_INLINE vreg<T> mad_accum(vreg<T> coeff, const fvec<L, T, Lg>* regs) {
    if constexpr (requires { vops<T>::rounded(ops::zero()); }) {
        return half_mad<T, K>(coeff, [&](int i) { return vops<T>::widen(regs[i].q_); });
    } else if constexpr (requires { vops<T>::template combine<K>(coeff, regs); }) {
        return vops<T>::template combine<K>(coeff, regs);
    } else {
        vreg<T> acc = vops<T>::mul(vops<T>::template bcast<0>(coeff), regs[0].q_);
        unroll<K>([&]<int J>() {
            if constexpr (J == 0)
                return;
            else if constexpr (is_int_elem_v<T>)  // int matrices (HLSL): wrapping multiply and add
                acc = vops<T>::add(vops<T>::mul(vops<T>::template bcast<J>(coeff), regs[J].q_), acc);
            else
                acc = vops<T>::fmadd(vops<T>::template bcast<J>(coeff), regs[J].q_, acc);
        });
        return acc;
    }
}

// Whether a product of two matrices converts the second one to floats once, for all
// rows of the first (with F16C that is one instruction, also from memory)
template <class T>
inline constexpr bool converts_first_v =
#if defined(SHADER_MATH_HAS_F16C)
    false;
#else
    requires { vops<T>::rounded(ops::zero()); };
#endif
// out[i] = mad_accum(l[i], m) for i in [0, N), for such a T
template <int K, int N, int L, class T, class Lg>
SHADER_MATH_INLINE void half_mad_rows(const fvec<K, T, Lg>* l, const fvec<L, T, Lg>* m, fvec<L, T, Lg>* out) {
    freg rows[K];
    each_row<K>([&](int i) { rows[i] = vops<T>::widen(m[i].q_); });
    each_row<N>([&](int i) { out[i] = fvec<L, T, Lg>(half_mad<T, K>(l[i].q_, [&](int k) { return rows[k]; })); });
}

// The sums of the first K lanes of a, b, c and d, four lanes in pairs, (x + y) + (z + w)
template <int K, class O, class R>
SHADER_MATH_INLINE R add_lanes(R a, R b, R c, R d) {
    const R ab_even = O::even(a, b), cd_even = O::even(c, d);
    const R ab_odd = O::odd(a, b), cd_odd = O::odd(c, d);
    if constexpr (K == 3) {
        const R xy = O::add(O::even(ab_even, cd_even), O::even(ab_odd, cd_odd));
        return O::add(xy, O::odd(ab_even, cd_even));
    } else {
        const R ab = O::add(ab_even, ab_odd), cd = O::add(cd_even, cd_odd);
        const R xy = O::even(ab, cd);
        if constexpr (K == 2) return xy;
        else return O::add(xy, O::odd(ab, cd));
    }
}

// lane i = dot(regs[i], v) for i in [0, N): a matrix times a vector where the
// registers are the matrix's rows, with dot's order of the sums. Lanes past K
// are never added.
template <int K, int N, class T, class Lg>
SHADER_MATH_INLINE vreg<T> dot_regs(const fvec<K, T, Lg>* regs, const fvec<K, T, Lg>& v) {
    static_assert(K >= 2 && N >= 2);
    using O = vops<T>;
    if constexpr (core::half_in_float<T>) {
        using H = core::half_steps<O>;
        const freg x = O::widen(v.q_);
        if constexpr (K == 2 && N == 2) {
            const freg p = H::mul(ops::cat_lo(O::widen(regs[0].q_), O::widen(regs[1].q_)), ops::cat_lo(x, x));
            return O::narrow(ops::add(ops::even(p, p), ops::odd(p, p)));
        } else {
            const auto product = [&](int i) { return i < N ? H::mul(O::widen(regs[i].q_), x) : ops::zero(); };
            return O::narrow(add_lanes<K, H>(product(0), product(1), product(2), product(3)));
        }
    } else if constexpr (requires(vreg<T> r) { O::even(r, r); }) {
        const auto product = [&](int i) { return i < N ? O::mul(regs[i].q_, v.q_) : O::zero(); };
        return add_lanes<K, O>(product(0), product(1), product(2), product(3));
    } else if constexpr (requires(vreg<T> r) { O::template sums<K>(r, r, r, r); }) {
        const auto product = [&](int i) { return i < N ? O::mul(regs[i].q_, v.q_) : O::zero(); };
        return O::template sums<K>(product(0), product(1), product(2), product(3));
    } else {
        T t[4] = {T(0), T(0), T(0), T(0)};
        for (int i = 0; i < N; ++i) {
            if constexpr (is_int_elem_v<T>) t[i] = core::idot(regs[i], v);
            else t[i] = core::dot(regs[i], v);
        }
        return O::load4(t);
    }
}

// o[i] = fvec(f(i)) for i in [0, N): the component-wise matrix loop shared by
// both language surfaces (binary/scalar operators, negation, matrixCompMult).
// f receives the register index and returns a vreg<T>.
template <int N, int L, class T, class Lg, class F>
SHADER_MATH_INLINE void regs_fill(fvec<L, T, Lg>* o, F&& f) {
    for (int i = 0; i < N; ++i) o[i] = fvec<L, T, Lg>(f(i));
}

// N registers of L lanes <-> dense array p[i * L + j] = regs[i][j].
// On NEON, 4-lane rows are read out as whole registers (store4 into the dense
// array): gcc's lane-by-lane reads made the 4x4 inverse slower than the
// scalar backend there, while on x86 the lane reads measured faster.
// Writes stay lane by lane through comp_: a vector store read back as float
// elements is the union type-punning CONTEXT.md describes, and gcc on
// AArch64 (float32x4_t is not may_alias) dropped such a store at -O2.
template <int N, int L, class T, class Lg>
SHADER_MATH_INLINE void pack_dense(const fvec<L, T, Lg>* regs, T* p) {
    for (int i = 0; i < N; ++i) {
#if defined(SHADER_MATH_ISA_NEON)
        constexpr bool whole_rows = (L == 4);
#else
        constexpr bool whole_rows = false;
#endif
        if constexpr (whole_rows) {
            vops<T>::store4(regs[i].q_, p + i * 4);
        } else {
            for (int j = 0; j < L; ++j) p[i * L + j] = regs[i][j];
        }
    }
}
template <int N, int L, class T, class Lg>
SHADER_MATH_INLINE void unpack_dense(const T* q, fvec<L, T, Lg>* regs) {
#if defined(SHADER_MATH_ISA_SSE2) && defined(_MSC_VER) && !defined(__clang__)
    // whole registers: the copies of the result that follow load them whole
    // (gcc and clang do better from the lanes)
    if constexpr (std::is_same_v<T, double>) {
        each_row<N>([&](int i) {
            const T* p = q + i * L;
            regs[i] = fvec<L, T, Lg>(vops<T>::set(p[0], L > 1 ? p[L > 1 ? 1 : 0] : T(0), L > 2 ? p[L > 2 ? 2 : 0] : T(0),
                                                  L > 3 ? p[L > 3 ? 3 : 0] : T(0)));
        });
        return;
    }
#endif
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < L; ++j) regs[i][j] = q[i * L + j];
}

#if defined(SHADER_MATH_ISA_SSE2)
// minors4 on the rows themselves, for the operations S of a float register: the
// same operations in the same order, four at a time
template <class S>
struct minors4_regs {
    freg s, c, q;  // s0 s1 s2 s3, c5 c4 c3 c2 and s4 s5 c1 c0
    static SHADER_MATH_INLINE freg minors(freg a, freg b, freg c, freg d) {
        const freg ab = S::mul(a, b);
        const freg cd = S::mul(c, d);
        return S::sub(ab, cd);
    }
    SHADER_MATH_INLINE minors4_regs(freg r0, freg r1, freg r2, freg r3)
        : s(minors(_mm_shuffle_ps(r0, r0, _MM_SHUFFLE(1, 0, 0, 0)), _mm_shuffle_ps(r1, r1, _MM_SHUFFLE(2, 3, 2, 1)),
                   _mm_shuffle_ps(r0, r0, _MM_SHUFFLE(2, 3, 2, 1)), _mm_shuffle_ps(r1, r1, _MM_SHUFFLE(1, 0, 0, 0)))),
          c(minors(_mm_shuffle_ps(r2, r2, _MM_SHUFFLE(0, 1, 1, 2)), _mm_shuffle_ps(r3, r3, _MM_SHUFFLE(3, 2, 3, 3)),
                   _mm_shuffle_ps(r2, r2, _MM_SHUFFLE(3, 2, 3, 3)), _mm_shuffle_ps(r3, r3, _MM_SHUFFLE(0, 1, 1, 2)))),
          q(minors(_mm_shuffle_ps(r0, r2, _MM_SHUFFLE(0, 0, 2, 1)), _mm_shuffle_ps(r1, r3, _MM_SHUFFLE(1, 2, 3, 3)),
                   _mm_shuffle_ps(r0, r2, _MM_SHUFFLE(1, 2, 3, 3)), _mm_shuffle_ps(r1, r3, _MM_SHUFFLE(0, 0, 2, 1)))) {}
    // the determinant, in lane 0
    SHADER_MATH_INLINE freg det() const {
        const auto lane1 = [](freg v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1)); };
        const auto high = [](freg v) { return _mm_movehl_ps(v, v); };
        const freg p = S::mul(s, c), e = S::mul(q, high(q));
        const freg p23 = high(p);
        freg d = S::sub(p, lane1(p));
        d = S::add(d, p23);
        d = S::add(d, lane1(p23));
        d = S::sub(d, e);
        return S::add(d, lane1(e));
    }
};

// det2 to det4 and inv2 to inv4 for half computed in float registers (clang with
// F16C puts the lanes into registers itself, and better)
#if defined(SHADER_MATH_HAS_F16C) && defined(__clang__)
template <class T>
inline constexpr bool half_rows_v = false;
#else
template <class T>
inline constexpr bool half_rows_v = core::half_in_float<T>;
#endif
template <int N, class T, class Lg>
SHADER_MATH_INLINE T half_det(const fvec<N, T, Lg>* regs) {
    using O = vops<T>;
    using H = core::half_steps<O>;
    const auto row = [&](int i) { return O::widen(regs[i].q_); };
    freg d;
    if constexpr (N == 2) {
        const freg p = H::mul(row(0), ops::swap_pairs(row(1)));
        d = ops::sub(p, ops::bcast<1>(p));
    } else if constexpr (N == 3) {
        const freg b = row(1), c = row(2);
        const freg k = ops::yzx(H::sub(H::mul(b, ops::yzx(c)), H::mul(ops::yzx(b), c)));
        const freg p = H::mul(row(0), k);
        d = ops::add(H::add(p, ops::bcast<1>(p)), ops::bcast<2>(p));
    } else {
        d = minors4_regs<H>(row(0), row(1), row(2), row(3)).det();
    }
    return O::template lane_c<0>(O::narrow(d));
}
template <class T, class Lg>
SHADER_MATH_INLINE void half_inv4(const fvec<4, T, Lg>* in, fvec<4, T, Lg>* out) {
    using O = vops<T>;
    using H = core::half_steps<O>;
    const freg r0 = O::widen(in[0].q_), r1 = O::widen(in[1].q_), r2 = O::widen(in[2].q_), r3 = O::widen(in[3].q_);
    const minors4_regs<H> k(r0, r1, r2, r3);
    const freg id = H::div(ops::splat(1.0f), ops::bcast<0>(k.det()));
    // lane j of rows 1, 0, 3 and 2
    const freg e10 = _mm_unpacklo_ps(r1, r0), e32 = _mm_unpacklo_ps(r3, r2);
    const freg f10 = _mm_unpackhi_ps(r1, r0), f32 = _mm_unpackhi_ps(r3, r2);
    const freg m0 = ops::cat_lo(e10, e32), m1 = ops::cat_hi(e10, e32), m2 = ops::cat_lo(f10, f32), m3 = ops::cat_hi(f10, f32);
    // (cj, cj, sj, sj)
    const freg k5 = _mm_shuffle_ps(k.c, k.q, _MM_SHUFFLE(1, 1, 0, 0)), k4 = _mm_shuffle_ps(k.c, k.q, _MM_SHUFFLE(0, 0, 1, 1));
    const freg k3 = _mm_shuffle_ps(k.c, k.s, _MM_SHUFFLE(3, 3, 2, 2)), k2 = _mm_shuffle_ps(k.c, k.s, _MM_SHUFFLE(2, 2, 3, 3));
    const freg k1 = _mm_shuffle_ps(k.q, k.s, _MM_SHUFFLE(1, 1, 2, 2)), k0 = _mm_shuffle_ps(k.q, k.s, _MM_SHUFFLE(0, 0, 3, 3));
    // +-a x -+ b y +- c z as sum3 adds them; the products round alike for both signs
    const freg even = _mm_set_ps(0.0f, -0.0f, 0.0f, -0.0f), odd = _mm_set_ps(-0.0f, 0.0f, -0.0f, 0.0f);
    const auto row = [&](freg a, freg x, freg b, freg y, freg c, freg z, freg first, freg second) {
        const freg ax = _mm_xor_ps(H::mul(a, x), first), by = _mm_xor_ps(H::mul(b, y), second), cz = _mm_xor_ps(H::mul(c, z), first);
        return fvec<4, T, Lg>(O::narrow(ops::mul(H::add(cz, H::add(by, ax)), id)));
    };
    out[0] = row(m1, k5, m2, k4, m3, k3, odd, even);
    out[1] = row(m0, k5, m2, k2, m3, k1, even, odd);
    out[2] = row(m0, k4, m1, k2, m3, k0, odd, even);
    out[3] = row(m0, k3, m1, k1, m2, k0, even, odd);
}
template <class T, class Lg>
SHADER_MATH_INLINE void half_inv2(const fvec<2, T, Lg>* in, fvec<2, T, Lg>* out) {
    using O = vops<T>;
    using H = core::half_steps<O>;
    const freg m = ops::cat_lo(O::widen(in[0].q_), O::widen(in[1].q_));
    const freg p = H::mul(m, _mm_shuffle_ps(m, m, _MM_SHUFFLE(0, 1, 2, 3)));
    const freg id = H::div(ops::splat(1.0f), ops::bcast<0>(H::sub(p, ops::bcast<1>(p))));
    // m3, -m1, -m2, m0
    const freg a = _mm_xor_ps(_mm_shuffle_ps(m, m, _MM_SHUFFLE(0, 2, 1, 3)), _mm_set_ps(0.0f, -0.0f, -0.0f, 0.0f));
    const freg r = ops::mul(a, id);
    out[0] = fvec<2, T, Lg>(O::narrow(r));
    out[1] = fvec<2, T, Lg>(O::narrow(ops::cat_hi(r, r)));
}
#endif

template <int N, class T, class Lg>
SHADER_MATH_INLINE T det_regs(const fvec<N, T, Lg>* regs) {
#if defined(SHADER_MATH_ISA_SSE2)
    if constexpr (N > 1 && half_rows_v<T>)
        return half_det<N>(regs);
    else
#endif
#if defined(SHADER_MATH_ISA_SSE2) && !defined(SHADER_MATH_FUSES) && !defined(__clang__)
    // (clang does that itself, and with FMA the lanes are faster)
    if constexpr (N == 4 && std::is_same_v<T, float>)
        return ops::lane_c<0>(minors4_regs<ops>(regs[0].q_, regs[1].q_, regs[2].q_, regs[3].q_).det());
    else
#endif
    if constexpr (N == 1) {
        return regs[0][0];
    } else {
        T p[N * N];
        pack_dense<N, N>(regs, p);
        if constexpr (N == 2) return det2(p);
        if constexpr (N == 3) return det3(p);
        if constexpr (N == 4) return det4(p);
    }
}

// float 4x4 inverse in registers: Cramer's rule over a transposed, pair-
// rotated copy (the Intel AP-928 arrangement), so every lane move is one of
// the single-instruction shuffles. Every backend uses it, the scalar one
// too: the operations and their order are the same on all of them, and so
// are the results.
template <class Lg>
SHADER_MATH_INLINE void inv4_regs(const fvec<4, float, Lg>* in, fvec<4, float, Lg>* out) {
    using O = vops<float>;
    using R = vreg<float>;
    const R a = O::cat_lo(in[0].q_, in[1].q_);
    const R b = O::cat_lo(in[2].q_, in[3].q_);
    const R c = O::cat_hi(in[0].q_, in[1].q_);
    const R d = O::cat_hi(in[2].q_, in[3].q_);
    const R row0 = O::even(a, b);  // m00 m10 m20 m30
    const R row1 = O::odd(b, a);   // m21 m31 m01 m11
    R row2 = O::even(c, d);        // m02 m12 m22 m32
    const R row3 = O::odd(d, c);   // m23 m33 m03 m13

    R t = O::swap_pairs(O::mul(row2, row3));
    R minor0 = O::mul(row1, t);
    R minor1 = O::mul(row0, t);
    t = O::swap_halves(t);
    minor0 = O::sub(O::mul(row1, t), minor0);
    minor1 = O::swap_halves(O::sub(O::mul(row0, t), minor1));

    t = O::swap_pairs(O::mul(row1, row2));
    minor0 = O::fmadd(row3, t, minor0);
    R minor3 = O::mul(row0, t);
    t = O::swap_halves(t);
    minor0 = O::fnmadd(row3, t, minor0);
    minor3 = O::swap_halves(O::sub(O::mul(row0, t), minor3));

    t = O::swap_pairs(O::mul(O::swap_halves(row1), row3));
    row2 = O::swap_halves(row2);
    minor0 = O::fmadd(row2, t, minor0);
    R minor2 = O::mul(row0, t);
    t = O::swap_halves(t);
    minor0 = O::fnmadd(row2, t, minor0);
    minor2 = O::swap_halves(O::sub(O::mul(row0, t), minor2));

    t = O::swap_pairs(O::mul(row0, row1));
    minor2 = O::fmadd(row3, t, minor2);
    minor3 = O::sub(O::mul(row2, t), minor3);
    t = O::swap_halves(t);
    minor2 = O::sub(O::mul(row3, t), minor2);
    minor3 = O::fnmadd(row2, t, minor3);

    t = O::swap_pairs(O::mul(row0, row3));
    minor1 = O::fnmadd(row2, t, minor1);
    minor2 = O::fmadd(row1, t, minor2);
    t = O::swap_halves(t);
    minor1 = O::fmadd(row2, t, minor1);
    minor2 = O::fnmadd(row1, t, minor2);

    t = O::swap_pairs(O::mul(row0, row2));
    minor1 = O::fmadd(row3, t, minor1);
    minor3 = O::fnmadd(row1, t, minor3);
    t = O::swap_halves(t);
    minor1 = O::fnmadd(row3, t, minor1);
    minor3 = O::fmadd(row1, t, minor3);

    R det = O::mul(row0, minor0);
    det = O::add(O::swap_halves(det), det);
    det = O::add(O::swap_pairs(det), det);
    const R id = O::div(O::splat(1.0f), det);
    out[0] = fvec<4, float, Lg>(O::mul(minor0, id));
    out[1] = fvec<4, float, Lg>(O::mul(minor1, id));
    out[2] = fvec<4, float, Lg>(O::mul(minor2, id));
    out[3] = fvec<4, float, Lg>(O::mul(minor3, id));
}

// 3x3 inverse in float registers by the operations O, with the registers as rows
// a, b, c: the cofactors are b x c, c x a and a x b, the determinant is a . (b x c),
// and the inverse is their transpose over it, here without that last product.
// The same on every backend.
template <class O>
SHADER_MATH_INLINE freg inv3_rows(freg a, freg b, freg c, freg* out) {
    using R = freg;
    const R ya = ops::yzx(a), yb = ops::yzx(b), yc = ops::yzx(c);
    // x y z of p x q = yzx(p * yzx(q) - yzx(p) * q), both products rounded
    const R k0 = ops::yzx(O::sub(O::mul(b, yc), O::mul(yb, c)));
    const R k1 = ops::yzx(O::sub(O::mul(c, ya), O::mul(yc, a)));
    const R k2 = ops::yzx(O::sub(O::mul(a, yb), O::mul(ya, b)));
    const R d = O::mul(a, k0);
    const R det = O::add(O::add(ops::bcast<0>(d), ops::bcast<1>(d)), ops::bcast<2>(d));
    const R e01 = ops::even(k0, k1), o01 = ops::odd(k0, k1);  // x0 z0 x1 z1, y0 . y1 .
    const R e2 = ops::even(k2, k2), o2 = ops::odd(k2, k2);
    out[0] = ops::even(e01, e2);
    out[1] = ops::even(o01, o2);
    out[2] = ops::odd(e01, e2);
    return O::div(ops::splat(1.0f), det);
}
template <class T, class Lg>
SHADER_MATH_INLINE void inv3_regs(const fvec<3, T, Lg>* in, fvec<3, T, Lg>* out) {
    using O = vops<T>;
    freg k[3];
    if constexpr (std::is_same_v<T, float>) {
        const freg id = inv3_rows<ops>(in[0].q_, in[1].q_, in[2].q_, k);
        each_row<3>([&](int i) { out[i] = fvec<3, T, Lg>(O::mul(k[i], id)); });
    } else {
        const freg id = inv3_rows<core::half_steps<O>>(O::widen(in[0].q_), O::widen(in[1].q_), O::widen(in[2].q_), k);
        each_row<3>([&](int i) { out[i] = fvec<3, T, Lg>(O::narrow(ops::mul(k[i], id))); });
    }
}

template <int N, class T, class Lg>
SHADER_MATH_INLINE void inv_regs(const fvec<N, T, Lg>* in, fvec<N, T, Lg>* out) {
    if constexpr (N == 1) {
        out[0][0] = T(1.0f) / in[0][0];
    } else if constexpr (N == 4 && std::is_same_v<T, float>) {
        inv4_regs(in, out);
    } else if constexpr (N == 3 && std::is_same_v<T, float>) {
        inv3_regs(in, out);
#if defined(SHADER_MATH_ISA_SSE2)
    } else if constexpr (N == 2 && half_rows_v<T>) {
        half_inv2(in, out);
    } else if constexpr (N == 3 && half_rows_v<T>) {
        inv3_regs(in, out);
    } else if constexpr (N == 4 && half_rows_v<T>) {
        half_inv4(in, out);
#endif
    } else {
        T p[N * N];
        T q[N * N];
        pack_dense<N, N>(in, p);
        if constexpr (N == 2) inv2(p, q);
        if constexpr (N == 3) inv3(p, q);
        if constexpr (N == 4) inv4(p, q);
        unpack_dense<N, N>(q, out);
    }
}

// out[j][i] = in[i][j]  (in: NI regs x LI lanes, out: LI regs x NI lanes)
template <int NI, int LI, class T, class LgI, class LgO>
SHADER_MATH_INLINE void transpose_regs(const fvec<LI, T, LgI>* in, fvec<NI, T, LgO>* out) {
    if constexpr (NI >= 2 && LI >= 2 && (std::is_same_v<T, float> || is_int32_elem_v<T>)) {
        const auto row = [in](int i) {
            if constexpr (std::is_same_v<T, float>)
                return i < NI ? in[i].q_ : ops::zero();
            else
                return i < NI ? iops::bits_to_f32(in[i].q_) : ops::zero();
        };
        const auto put = [out](int j, freg r) {
            if constexpr (std::is_same_v<T, float>)
                out[j] = fvec<NI, T, LgO>(r);
            else
                out[j] = fvec<NI, T, LgO>(iops::bits_from_f32(r));
        };
        const freg a = ops::even(row(0), row(1));
        const freg b = ops::odd(row(0), row(1));
        const freg c = ops::even(row(2), row(3));
        const freg d = ops::odd(row(2), row(3));
        put(0, ops::even(a, c));
        put(1, ops::even(b, d));
        if constexpr (LI > 2) put(2, ops::odd(a, c));
        if constexpr (LI > 3) put(3, ops::odd(b, d));
#if defined(SHADER_MATH_HAS_AVX) && defined(__clang__)
    } else if constexpr (NI == 4 && LI == 4 && is_half_elem_v<T>) {
        // (clang shuffles the two halves of the matrix whole)
        each_row<NI>([&](int i) { each_row<LI>([&](int j) { out[j][i] = in[i][j]; }); });
#endif
    } else if constexpr (NI >= 2 && LI >= 2 && requires(vreg<T> r) { vops<T>::template column<0>(r, r, r, r); }) {
        const auto row = [in](int i) { return i < NI ? in[i].q_ : vops<T>::zero(); };
        const vreg<T> a = row(0), b = row(1), c = row(2), d = row(3);
        out[0] = fvec<NI, T, LgO>(vops<T>::template column<0>(a, b, c, d));
        out[1] = fvec<NI, T, LgO>(vops<T>::template column<1>(a, b, c, d));
        if constexpr (LI > 2) out[2] = fvec<NI, T, LgO>(vops<T>::template column<2>(a, b, c, d));
        if constexpr (LI > 3) out[3] = fvec<NI, T, LgO>(vops<T>::template column<3>(a, b, c, d));
#if defined(SHADER_MATH_ISA_NEON)
    } else if constexpr (NI >= 2 && LI >= 2) {
        // whole registers in and out (slower than lanes on x86)
        T t[4][4] = {};
        for (int i = 0; i < NI; ++i) {
            T r[4];
            vops<T>::store4(in[i].q_, r);
            for (int j = 0; j < LI; ++j) t[j][i] = r[j];
        }
        for (int j = 0; j < LI; ++j) out[j] = fvec<NI, T, LgO>(vops<T>::load4(t[j]));
#endif
    } else {
        each_row<NI>([&](int i) { each_row<LI>([&](int j) { out[j][i] = in[i][j]; }); });
    }
}

}  // namespace detail

// ============================ hlsl::matrix ==================================
namespace detail {
// One row of float3x3 m = {{1, 0, 0}, ...}: braces with at least two items, or
// a vector as long as the row. Not a scalar: float2x2(1.0, 2.0) is an error.
template <int C, class T>
struct hrow_list {
    hvec<C, T> row;
    template <class... S>
        requires(sizeof...(S) >= 2 && std::is_constructible_v<hvec<C, T>, const S&...>)
    SHADER_MATH_INLINE hrow_list(const S&... s) : row(s...) {}
    template <class V>
        requires(vec_size_v<V> == C && std::is_constructible_v<hvec<C, T>, const V&>)
    SHADER_MATH_INLINE hrow_list(const V& v) : row(v) {}
};
}  // namespace detail
namespace hlsl {

// matrix<T, R, C>: HLSL's template (element type, rows, columns)
template <class T = float, int R = 4, int C = 4>
struct matrix
#if defined(SHADER_MATH_MATRIX_SWIZZLE)
    : detail::hmat_store<R, C, T>
#endif
{
    static_assert(R >= 1 && R <= 4 && C >= 1 && C <= 4,
                  "shader-math: matrix dimensions must be 1..4");
    static constexpr int rows_v = R;
    static constexpr int cols_v = C;
    using elem_t = T;
    using row_t = detail::hvec<C, T>;

#if defined(SHADER_MATH_MATRIX_SWIZZLE)
    using detail::hmat_store<R, C, T>::row_;
    using detail::hmat_store<R, C, T>::flat_;
#  define SM_HMAT_INIT
#else
    union {
        SM_HMAT_COMMON(R, C)
    };
#  define SM_HMAT_INIT : row_{}
#endif

    SHADER_MATH_INLINE matrix() SM_HMAT_INIT {}
    SHADER_MATH_INLINE matrix(const matrix& o) SM_HMAT_INIT {
        detail::copy_rows<R>(o.row_, row_);
    }
    SHADER_MATH_INLINE matrix& operator=(const matrix& o) {
        detail::copy_rows<R>(o.row_, row_);
        return *this;
    }

    // HLSL: scalar constructs a matrix with ALL components set to s (splat).
    template <class S>
        requires detail::CvtScalar<S, T>
    SHADER_MATH_INLINE matrix(const S& s) SM_HMAT_INIT {
        detail::each_row<R>([&](int r) { row_[r] = detail::hvec<C, T>(detail::elem_cast<T>(s)); });
    }

    // R*C scalars, row-major fill (HLSL constructor order).
    template <class... S>
        requires(sizeof...(S) == R * C && R * C > 1 && (detail::CvtScalar<S, T> && ...))
    SHADER_MATH_INLINE matrix(S... s) SM_HMAT_INIT {
        const T a[R * C] = {detail::elem_cast<T>(s)...};
        detail::unpack_dense<R, C>(a, row_);
    }

    // R row vectors (or swizzles); C == 1 rows are handled by the scalar constructors above
    template <class... V>
        requires(C >= 2 && sizeof...(V) == R &&
                 (std::is_same_v<detail::vec_t<V>, detail::hvec<C, T>> && ...))
    SHADER_MATH_INLINE matrix(const V&... rows) SM_HMAT_INIT {
        const detail::hvec<C, T> rr[R] = {detail::hvec<C, T>(rows)...};
        for (int r = 0; r < R; ++r) row_[r] = rr[r];
    }

    // Rows in braces of their own: float3x3 m = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}
    // (templates, as clang 14 instantiates members whose constraint fails)
    template <int K = R>
        requires(C >= 2 && K == 2)
    SHADER_MATH_INLINE matrix(const detail::hrow_list<C, T>& a, const detail::hrow_list<C, T>& b) SM_HMAT_INIT {
        row_[0] = a.row;
        row_[1] = b.row;
    }
    template <int K = R>
        requires(C >= 2 && K == 3)
    SHADER_MATH_INLINE matrix(const detail::hrow_list<C, T>& a, const detail::hrow_list<C, T>& b, const detail::hrow_list<C, T>& c) SM_HMAT_INIT {
        row_[0] = a.row;
        row_[1] = b.row;
        row_[2] = c.row;
    }
    template <int K = R>
        requires(C >= 2 && K == 4)
    SHADER_MATH_INLINE matrix(const detail::hrow_list<C, T>& a, const detail::hrow_list<C, T>& b, const detail::hrow_list<C, T>& c, const detail::hrow_list<C, T>& d) SM_HMAT_INIT {
        row_[0] = a.row;
        row_[1] = b.row;
        row_[2] = c.row;
        row_[3] = d.row;
    }

    // Component lists with a vector or matrix in them (float2x2(v2, 3.0, 4.0),
    // float2x2(v4), float3x1(v3), float3x3(m2, 5 scalars)): exactly R*C
    // components, filled row by row (a matrix argument row by row too).
    // Implicit like HLSL's own conversion (float2x2 m = v4); a lone matrix is
    // not a list
    template <class... V>
        requires((detail::any_vector_arg<V...> ||
                  (detail::any_matrix_arg<V...> && sizeof...(V) >= 2)) &&
                 detail::ctor_fill<R * C, T, hlsl::lang_tag, true, V...>() == 1 &&
                 !(C >= 2 && sizeof...(V) == R && (detail::vec_is<V, detail::hvec<C, T>>() && ...)))
    SHADER_MATH_INLINE matrix(const V&... v) SM_HMAT_INIT {
        T a[R * C];
        detail::gather_components<T>(a, R * C, v...);
        detail::unpack_dense<R, C>(a, row_);
    }

    // A longer vector cut to a matrix of one row, column or element
    template <class V>
        requires((R == 1 || C == 1) &&
                 (detail::ctor_arg_size<T, lang_tag, false, V>() > R * C))
    SHADER_MATH_INLINE matrix(const V& v) SM_HMAT_INIT {
        T a[R * C];
        detail::gather_components<T>(a, R * C, v);
        detail::unpack_dense<R, C>(a, row_);
    }

    // Truncation of a bigger matrix (upper-left cut), implicit like HLSL's
    // (float2x2 r = m33). Growth is not provided (HLSL has no widening cast).
    template <class U, int R2, int C2>
        requires(!std::is_same_v<U, bool> && R2 >= R && C2 >= C && !(R2 == R && C2 == C))
    SHADER_MATH_INLINE matrix(const matrix<U, R2, C2>& o) SM_HMAT_INIT {
        for (int r = 0; r < R; ++r) {
            if constexpr (C >= 2)
                row_[r] = detail::hvec<C, T>(o.row_[r]);
            else
                for (int c = 0; c < C; ++c) row_[r][c] = detail::elem_cast<T>(o.row_[r][c]);
        }
    }

    // A matrix of another shape with as many components (float3x2(m23)), row by
    // row; explicit only
    template <class U, int R2, int C2>
        requires(R2 * C2 == R * C && R2 != R)
    SHADER_MATH_INLINE explicit matrix(const matrix<U, R2, C2>& o) SM_HMAT_INIT {
        T a[R * C];
        detail::gather_components<T>(a, R * C, o);
        detail::unpack_dense<R, C>(a, row_);
    }

    // Element-type conversion: implicit between every numeric type, as for
    // vectors
    template <class U>
        requires(!std::is_same_v<U, bool> && detail::implicit_elem_v<U, T, hlsl::lang_tag>)
    SHADER_MATH_INLINE matrix(const matrix<U, R, C>& o) SM_HMAT_INIT {
        if constexpr (C == 1) {
            for (int r = 0; r < R; ++r) row_[r][0] = detail::elem_cast<T>(o.row_[r][0]);
        } else {
            detail::each_row<R>([&](int r) { row_[r] = detail::hvec<C, T>(o.row_[r]); });
        }
    }

    // From a bool matrix (0 and 1), cut to size like the numeric ones
    template <int R2, int C2>
        requires(R2 >= R && C2 >= C)
    SHADER_MATH_INLINE matrix(const matrix<bool, R2, C2>& o) SM_HMAT_INIT {
        for (int r = 0; r < R; ++r)
            for (int c = 0; c < C; ++c)
                row_[r][c] = static_cast<bool>(o.row_[r][c]) ? T(1.0f) : T(0.0f);
    }

    // Explicit conversion from the corresponding GLSL matrix (same math object).
    // A template, so that building a matrix from something else (a scalar,
    // say) does not ask whether that converts to the GLSL matrix: the question
    // would instantiate a GLSL type, which a program that includes only
    // hlsl.hpp cannot do.
    template <class G>
        requires(R >= 2 && C >= 2 && std::same_as<G, glsl::matrix<(C >= 2 ? C : 2), (R >= 2 ? R : 2), T>>)
    SHADER_MATH_INLINE explicit matrix(const G& g);

    // The old name of ext::identity<float4x4>(); goes in 0.9
    [[deprecated("use shader_math::ext::identity<float4x4>()")]] static SHADER_MATH_INLINE matrix identity() {
        matrix m;
        constexpr int d = R < C ? R : C;
        for (int i = 0; i < d; ++i) m.row_[i][i] = T(1.0f);
        return m;
    }

    // The first element (float(m)), explicit as for vectors
    template <class S>
        requires(R * C >= 2 && detail::VecToScalar<S>)
    SHADER_MATH_INLINE explicit operator S() const {
        return detail::elem_cast<S>(static_cast<T>(row_[0][0]));
    }

    SHADER_MATH_INLINE detail::hvec<C, T>& operator[](int r) { return row_[r]; }
    SHADER_MATH_INLINE const detail::hvec<C, T>& operator[](int r) const { return row_[r]; }

    // (HLSL converts a matrix to vectors implicitly, see detail::fvec.) A 1x1
    // matrix converts to its element
    SHADER_MATH_INLINE operator T() const
        requires(R == 1 && C == 1)
    {
        return row_[0][0];
    }
};

// Boolean matrix (HLSL boolRxC / matrix<bool, R, C>): comparison and
// classification results. Not implicitly convertible to bool except 1x1;
// reduce larger shapes with all() / any().
template <int R, int C>
struct matrix<bool, R, C>
#if defined(SHADER_MATH_MATRIX_SWIZZLE)
    : detail::hmat_store<R, C, bool>
#endif
{
    static_assert(R >= 1 && R <= 4 && C >= 1 && C <= 4,
                  "shader-math: matrix dimensions must be 1..4");
    static constexpr int rows_v = R;
    static constexpr int cols_v = C;
    using elem_t = bool;
    using row_t = std::conditional_t<C == 1, detail::fvec<1, bool, lang_tag>,
                                     detail::bvec<C, lang_tag>>;

#if defined(SHADER_MATH_MATRIX_SWIZZLE)
    using detail::hmat_store<R, C, bool>::row_;
#else
    using T = bool;
    union {
        row_t row_[R];
        SM_HMAT_ELEMENTS(R, C)
    };
#endif

    SHADER_MATH_INLINE matrix() SM_HMAT_INIT {}
    SHADER_MATH_INLINE matrix(const matrix& o) SM_HMAT_INIT {
        detail::copy_rows<R>(o.row_, row_);
    }
    SHADER_MATH_INLINE matrix& operator=(const matrix& o) {
        detail::copy_rows<R>(o.row_, row_);
        return *this;
    }
    template <class S>
        requires detail::CvtScalar<S, bool>
    SHADER_MATH_INLINE matrix(const S& s) SM_HMAT_INIT {
        const bool b = static_cast<bool>(s);
        for (int r = 0; r < R; ++r) row_[r] = row_t(b);
    }
    // component lists, of scalars, vectors and matrices (see above)
    template <class... V>
        requires((sizeof...(V) >= 2 || detail::any_vector_arg<V...>) &&
                 detail::ctor_fill<R * C, bool, lang_tag, true, V...>() == 1)
    SHADER_MATH_INLINE matrix(const V&... v) SM_HMAT_INIT {
        fill(v...);
    }
    template <class V>
        requires((R == 1 || C == 1) &&
                 (detail::ctor_arg_size<bool, lang_tag, false, V>() > R * C))
    SHADER_MATH_INLINE matrix(const V& v) SM_HMAT_INIT {
        fill(v);
    }

    template <class U, int R2, int C2>
        requires(R2 * C2 == R * C && R2 != R)
    SHADER_MATH_INLINE explicit matrix(const matrix<U, R2, C2>& o) SM_HMAT_INIT {
        fill(o);
    }

    // From a numeric matrix (nonzero is true) or a bigger one (the upper-left
    // part), implicit like HLSL's
    template <class U, int R2, int C2>
        requires(R2 >= R && C2 >= C && !(std::is_same_v<U, bool> && R2 == R && C2 == C))
    SHADER_MATH_INLINE matrix(const matrix<U, R2, C2>& o) SM_HMAT_INIT {
        for (int r = 0; r < R; ++r)
            for (int c = 0; c < C; ++c) {
                if constexpr (std::is_same_v<U, bool>)
                    row_[r][c] = static_cast<bool>(o.row_[r][c]);
                else
                    row_[r][c] = o.row_[r][c] != U(0.0f);
            }
    }

    SHADER_MATH_INLINE row_t& operator[](int r) { return row_[r]; }
    SHADER_MATH_INLINE const row_t& operator[](int r) const { return row_[r]; }

    // The first element (float(m)), explicit as for the others
    template <class S>
        requires(R * C >= 2 && detail::VecToScalar<S>)
    SHADER_MATH_INLINE explicit operator S() const {
        return static_cast<S>(static_cast<bool>(row_[0][0]));
    }
    SHADER_MATH_INLINE operator bool() const
        requires(R == 1 && C == 1)
    {
        return static_cast<bool>(row_[0][0]);
    }

private:
    template <class... V>
    SHADER_MATH_INLINE void fill(const V&... v) {
        bool a[R * C];
        detail::gather_components<bool>(a, R * C, v...);
        for (int r = 0; r < R; ++r)
            for (int c = 0; c < C; ++c) row_[r][c] = a[r * C + c];
    }
};

}  // namespace hlsl

// ============================ glsl::matrix ==================================
namespace glsl {

// Cn columns x Rn rows. glsl::matCxR. Column-register storage.
template <int Cn, int Rn, class T>
struct matrix {
    static_assert(Cn >= 2 && Cn <= 4 && Rn >= 2 && Rn <= 4,
                  "shader-math: matrix dimensions must be 2..4");
    static constexpr int cols_v = Cn;
    static constexpr int rows_v = Rn;
    using elem_t = T;

    detail::gvec<Rn, T> col_[Cn];

    SHADER_MATH_INLINE matrix() = default;

    // GLSL: single scalar puts s on the diagonal, zero elsewhere. mat3(1.0) is
    // the identity. Explicit: GLSL has no implicit scalar->matrix conversion.
    template <class S>
        requires detail::CvtScalar<S, T>
    SHADER_MATH_INLINE explicit matrix(const S& s) {
        constexpr int d = Cn < Rn ? Cn : Rn;
        for (int i = 0; i < d; ++i) col_[i][i] = static_cast<T>(s);
    }

    // Cn*Rn scalars, column-major fill (GLSL constructor order).
    template <class... S>
        requires(sizeof...(S) == Cn * Rn && Cn * Rn > 1 && (detail::CvtScalar<S, T> && ...))
    SHADER_MATH_INLINE matrix(S... s) {
        const T a[Cn * Rn] = {static_cast<T>(s)...};
        detail::unpack_dense<Cn, Rn>(a, col_);
    }

    // Cn column vectors (or swizzles)
    template <class... V>
        requires(sizeof...(V) == Cn &&
                 (std::is_same_v<detail::vec_t<V>, detail::gvec<Rn, T>> && ...))
    SHADER_MATH_INLINE matrix(const V&... cols) {
        const detail::gvec<Rn, T> cc[Cn] = {detail::gvec<Rn, T>(cols)...};
        for (int c = 0; c < Cn; ++c) col_[c] = cc[c];
    }

    // Component lists with a vector in them (mat2(v4), mat2(v2, 3.0, 4.0),
    // mat2(v3, v3)): filled column by column; every argument contributes, the
    // last one may be cut short
    template <class... V>
        requires(detail::any_vector_arg<V...> &&
                 detail::ctor_fill<Cn * Rn, T, glsl::lang_tag, false, V...>() != 0 &&
                 !(sizeof...(V) == Cn && (detail::vec_is<V, detail::gvec<Rn, T>>() && ...)))
    SHADER_MATH_INLINE explicit matrix(const V&... v) {
        T a[Cn * Rn];
        detail::gather_components<T>(a, Cn * Rn, v...);
        detail::unpack_dense<Cn, Rn>(a, col_);
    }

    // GLSL matrix-from-matrix resize: result starts as identity, then the
    // overlapping upper-left region is copied (grow fills from identity,
    // shrink cuts the upper-left submatrix).
    template <int C2, int R2, class U>
        requires(!(C2 == Cn && R2 == Rn))
    SHADER_MATH_INLINE explicit matrix(const matrix<C2, R2, U>& o) {
        constexpr int d = Cn < Rn ? Cn : Rn;
        constexpr int cc = Cn < C2 ? Cn : C2;
        constexpr int rr = Rn < R2 ? Rn : R2;
        if constexpr (std::is_same_v<T, U> && R2 >= Rn) {
            // columns that are not longer: whole registers
            for (int c = 0; c < cc; ++c) col_[c] = detail::gvec<Rn, T>(o.col_[c].q_);
            for (int i = cc; i < d; ++i) col_[i][i] = T(1.0f);
        } else {
            for (int i = 0; i < d; ++i) col_[i][i] = T(1.0f);
            for (int c = 0; c < cc; ++c)
                for (int r = 0; r < rr; ++r) col_[c][r] = detail::elem_cast<T>(o.col_[c][r]);
        }
    }

    // Element-type conversion: implicit when GLSL widens (half -> float -> double),
    // explicit otherwise (double -> float, float -> half). Two
    // constrained constructors rather than explicit(cond) for Apple Clang.
    template <class U>
        requires(detail::implicit_elem_v<U, T, glsl::lang_tag>)
    SHADER_MATH_INLINE matrix(const matrix<Cn, Rn, U>& o) {
        detail::each_row<Cn>([&](int c) { col_[c] = detail::gvec<Rn, T>(o.col_[c]); });
    }
    template <class U>
        requires(!std::is_same_v<U, T> && !detail::implicit_elem_v<U, T, glsl::lang_tag>)
    SHADER_MATH_INLINE explicit matrix(const matrix<Cn, Rn, U>& o) {
        detail::each_row<Cn>([&](int c) { col_[c] = detail::gvec<Rn, T>(o.col_[c]); });
    }

    // Explicit conversion from the corresponding HLSL matrix (same math object).
    // A template for the same reason as the HLSL matrix's constructor from
    // this type: glsl.hpp alone cannot instantiate an HLSL type.
    template <class H>
        requires std::same_as<H, hlsl::matrix<T, Rn, Cn>>
    SHADER_MATH_INLINE explicit matrix(const H& h);

    // The first element: float(m)
    template <class S>
        requires detail::VecToScalar<S>
    SHADER_MATH_INLINE explicit operator S() const {
        return detail::elem_cast<S>(col_[0][0]);
    }

    SHADER_MATH_INLINE detail::gvec<Rn, T>& operator[](int c) { return col_[c]; }
    SHADER_MATH_INLINE const detail::gvec<Rn, T>& operator[](int c) const { return col_[c]; }

    // GLSL m.length(): the number of columns
    static constexpr int length() { return Cn; }
#if defined(SHADER_MATH_SYNTAX_LENGTH_MEMBER)
    static constexpr int sm_syntax_length() { return Cn; }
#endif

    // GLSL vecN(m): the first N components, column by column (explicit only),
    // of any element type (ivec3(m))
    template <int N, class U>
        requires(N >= 2 && N <= Cn * Rn && !std::is_same_v<U, T> && detail::is_num_v<U>)
    SHADER_MATH_INLINE explicit operator detail::gvec<N, U>() const {
        return detail::gvec<N, U>(detail::gvec<N, T>(*this));
    }
    template <int N>
        requires(N <= Cn * Rn)
    SHADER_MATH_INLINE explicit operator detail::gvec<N, T>() const {
        T a[Cn * Rn];
        detail::pack_dense<Cn, Rn>(col_, a);
        T t[4] = {T(0.0f), T(0.0f), T(0.0f), T(0.0f)};
        for (int i = 0; i < N; ++i) t[i] = a[i];
        return detail::gvec<N, T>(detail::vops<T>::load4(t));
    }
};

}  // namespace glsl

// ---- matrices as component-list arguments (detail::mat_traits) --------------
namespace detail {
template <int R, int C, class T>
struct mat_traits<hlsl::matrix<T, R, C>> {
    static constexpr int size = R * C;
    using elem = T;
    using lang = hlsl::lang_tag;
    static SHADER_MATH_INLINE T at(const hlsl::matrix<T, R, C>& m, int i) {
        return static_cast<T>(m.row_[i / C][i % C]);
    }
};
template <class T, int R, int C, int N>
inline constexpr bool mat_to_vec<hlsl::matrix<T, R, C>, N> = R * C == N || ((R == 1 || C == 1) && R * C > N);
template <int Cn, int Rn, class T>
struct mat_traits<glsl::matrix<Cn, Rn, T>> {
    static constexpr int size = Cn * Rn;
    using elem = T;
    using lang = glsl::lang_tag;
    static SHADER_MATH_INLINE T at(const glsl::matrix<Cn, Rn, T>& m, int i) {
        return m.col_[i / Rn][i % Rn];
    }
};
}  // namespace detail

// ---- cross-namespace conversions (definitions) -----------------------------
// Crossing the storage direction (rows <-> columns of the same mathematical
// object) is exactly a register-array transpose.
namespace hlsl {
template <class T, int R, int C>
template <class G>
    requires(R >= 2 && C >= 2 && std::same_as<G, glsl::matrix<(C >= 2 ? C : 2), (R >= 2 ? R : 2), T>>)
SHADER_MATH_INLINE matrix<T, R, C>::matrix(const G& g)
SM_HMAT_INIT {
    if constexpr (R >= 2 && C >= 2) {
        detail::transpose_regs<C, R>(g.col_, row_);
    } else {
        (void)g;
    }
}
}  // namespace hlsl
namespace detail {
// c ? v.x : ints with a matrix (the vectors are in vec_base.hpp)
template <class U, int R, int C, class T>
inline constexpr bool cuts_v<hlsl::matrix<U, R, C>, T, hlsl::lang_tag> = !std::is_same_v<common_elem_t<T, U, hlsl::lang_tag>, U>;
}  // namespace detail
#undef SM_HMAT_INIT
#undef SM_HMAT_COMMON
#undef SM_HMAT_ELEMENTS

namespace glsl {
template <int Cn, int Rn, class T>
template <class H>
    requires std::same_as<H, hlsl::matrix<T, Rn, Cn>>
SHADER_MATH_INLINE matrix<Cn, Rn, T>::matrix(const H& h) {
    detail::transpose_regs<Rn, Cn>(h.row_, col_);
}
}  // namespace glsl

}  // namespace shader_math
