// Swizzles: the proxies v.xy, v.xy.yx (opt-in) and v.x. The members of the
// vectors that name them are in detail/vec_store.hpp.
// Included exclusively via <shader_math/vector.hpp>; do not include directly.
#pragma once

#if !defined(SHADER_MATH_VECTOR_PARTS)
#  error "shader-math: include <shader_math/vector.hpp> instead of detail/swizzle.hpp"
#endif

namespace shader_math {
namespace detail {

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
// swizzles: they multiply the member count of every vector type (2x to 3x the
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

// The float and double of the opt-in syntax headers (syntax.hpp)
template <class T, class Lg>
struct shader_scalar;
template <class T, class Lg>
struct shader_value;
template <class T, class Lg>
struct shader_whole;
template <class S>
inline constexpr bool is_shader_scalar_v = false;
template <class T, class Lg>
inline constexpr bool is_shader_scalar_v<shader_scalar<T, Lg>> = true;
template <class T, class Lg>
inline constexpr bool is_shader_scalar_v<shader_value<T, Lg>> = true;
template <class T, class Lg>
inline constexpr bool is_shader_scalar_v<shader_whole<T, Lg>> = true;

// Swizzle proxies. They live inside fvec's union; d overlays the register
// storage. T = element type, N = parent vector width, Lg = language tag,
// Is... = selected component indices. A vec4 has about 340 of these types, so
// each member declared here adds to the compile time of every program: what a
// free function can do is not a member, and v.x is a class of its own. Most of
// them repeat a component (v.xxyz) and are read-only: they have no operator=.

// two components or more: v.xy
// (the reads, for the two classes below)
#define SM_SWZ_READS                                                                        \
    SHADER_MATH_INLINE operator fvec<M, T, Lg>() const { return fvec<M, T, Lg>(d[Is]...); } \
    /* the other swizzle of a ?: */                                                         \
    template <int N2, int... Js>                                                            \
        requires(sizeof...(Js) == sizeof...(Is) &&                                          \
                 swz_converts(N, lane_list<Is...>{}, N2, lane_list<Js...>{}))               \
    SHADER_MATH_INLINE operator swz<T, N2, Lg, Js...>() const {                             \
        swz<T, N2, Lg, Js...> r{};                                                          \
        ((r.d[Js] = d[Is]), ...);                                                           \
        return r;                                                                           \
    }                                                                                       \
    /* the first component (float(v.zyx)), as for vectors */                                \
    template <class S>                                                                      \
        requires VecToScalar<S>                                                             \
    SHADER_MATH_INLINE explicit operator S() const {                                        \
        return elem_cast<S>(d[idx[0]]);                                                     \
    }                                                                                       \
    /* v.zyx[i] */                                                                          \
    SHADER_MATH_INLINE T operator[](int i) const { return d[idx[i]]; }                      \
    /* GLSL v.xy.length(): the number of components */                                      \
    static constexpr int length()                                                           \
        requires(is_glsl_v<Lg> && sizeof...(Is) >= 2)                                       \
    {                                                                                       \
        return static_cast<int>(sizeof...(Is));                                             \
    }

// a component repeats: read-only. The constructor is here to reject c ? v.xx : iv,
// as for v.xy
template <class T, int N, class Lg, int... Is>
struct SHADER_MATH_MAY_ALIAS swz
#if defined(SHADER_MATH_NESTED_SWIZZLE)
    : swz_store<static_cast<int>(sizeof...(Is)), T, N, Lg, Is...>
#endif
{
    static constexpr int M = static_cast<int>(sizeof...(Is));
    static constexpr int idx[M] = {Is...};
    static constexpr bool writable = false;
#if defined(SHADER_MATH_NESTED_SWIZZLE)
    using swz_store<M, T, N, Lg, Is...>::d;
#else
    T d[N == 1 ? 1 : 4];
#endif

    // Trivial copy (a proxy passed by value)
    swz() = default;
    swz(const swz&) = default;
    swz& operator=(const swz&) = delete;
    template <class V>
        requires cuts_v<V, T, Lg>
    swz(const V&) {
        static_assert(!cuts_v<V, T, Lg>, "shader-math: this vector cannot be assigned here");
    }
    SM_SWZ_READS
};

// every component once: writable
template <class T, int N, class Lg, int... Is>
    requires(swz_unique<Is...>())
struct SHADER_MATH_MAY_ALIAS swz<T, N, Lg, Is...>
#if defined(SHADER_MATH_NESTED_SWIZZLE)
    : swz_store<static_cast<int>(sizeof...(Is)), T, N, Lg, Is...>
#endif
{
    static constexpr int M = static_cast<int>(sizeof...(Is));
    static constexpr int idx[M] = {Is...};
    static constexpr bool writable = true;
#if defined(SHADER_MATH_NESTED_SWIZZLE)
    using swz_store<M, T, N, Lg, Is...>::d;
#else
    T d[N == 1 ? 1 : 4];
#endif

    // Trivial copy, as above; declared because the copy assignment is user-defined
    swz() = default;
    swz(const swz&) = default;
    template <class V>
        requires cuts_v<V, T, Lg>
    swz(const V&) {
        static_assert(!cuts_v<V, T, Lg>, "shader-math: this vector cannot be assigned here");
    }
    SM_SWZ_READS
    SHADER_MATH_INLINE T& operator[](int i) { return d[idx[i]]; }

    // ---- writes (constraint-based: misuse is a compile error) ----------
    SHADER_MATH_INLINE swz& operator=(const fvec<M, T, Lg>& v) {
        T t[4];
        vops<T>::store4(v.q_, t);
        int k = 0;
        ((d[Is] = t[k++]), ...);
        return *this;
    }
    template <class V>
        requires(cuts_v<V, T, Lg> || CutProxy<V, M, Lg>)
    SHADER_MATH_INLINE swz& operator=(const V& v) {
        return *this = fvec<M, T, Lg>(v);
    }
    SHADER_MATH_INLINE swz& operator=(const swz& o) {
        return *this = fvec<M, T, Lg>(o);  // gather first: handles aliasing (v.xy = v.yx)
    }
    template <int N2, int... Js>
        requires(sizeof...(Js) == sizeof...(Is))
    SHADER_MATH_INLINE swz& operator=(const swz<T, N2, Lg, Js...>& o) {
        return *this = fvec<M, T, Lg>(o);
    }
};
#undef SM_SWZ_READS

// one component: v.x
// Its conversions that are templates are in a base, which integers of up to 32
// bits do not have: gcc rejects `switch (i.x)` for a class with such a
// conversion, even where the constraint keeps it out. In a chain of bases, as
// MSVC gives an empty second base a size.
template <class T, int N, class Lg, int I, bool = comp_converts_v<T>>
struct SHADER_MATH_MAY_ALIAS comp_base
#if defined(SHADER_MATH_NESTED_SWIZZLE)
    : swz_store<1, T, N, Lg, I>
#endif
{
};
template <class T, int N, class Lg, int I>
struct SHADER_MATH_MAY_ALIAS comp_base<T, N, Lg, I, false>
#if defined(SHADER_MATH_NESTED_SWIZZLE)
    : swz_store<1, T, N, Lg, I>
#endif
{
    SHADER_MATH_INLINE const swz<T, N, Lg, I>& self() const { return static_cast<const swz<T, N, Lg, I>&>(*this); }
    // f(v.x) for an inout / out parameter (or shader_scalar&, which float
    // and double are between the syntax headers)
    template <class S>
        requires(std::is_same_v<S, T> || std::is_same_v<S, shader_scalar<T, Lg>>)
    SHADER_MATH_INLINE operator S&() & {
        return reinterpret_cast<S&>(static_cast<swz<T, N, Lg, I>&>(*this).d[I]);
    }
    // the software half converts to float itself; a cast of the proxy would
    // need two user-defined conversions
    template <class F>
        requires(is_soft_half_v<T> && std::is_floating_point_v<F>)
    SHADER_MATH_INLINE operator F() const {
        return static_cast<F>(static_cast<float>(self().d[I]));
    }
    // the other component of a ?: with half vectors, which clang finds
    // ambiguous otherwise (half and float would both do)
    template <int N2, int J>
        requires(is_half_elem_v<T> && swz_converts(N, lane_list<I>{}, N2, lane_list<J>{}))
    SHADER_MATH_INLINE operator swz<T, N2, Lg, J>() const {
        swz<T, N2, Lg, J> r{};
        r.d[J] = self().d[I];
        return r;
    }
    // the value itself implicitly, and int(v.x) explicitly
    template <class S>
        requires CompToScalar<S, T>
    SHADER_MATH_INLINE explicit(!CompWidens<S, T>) operator S() const {
        return elem_cast<S>(self().d[I]);
    }
};

template <class T, int N, class Lg, int I>
struct SHADER_MATH_MAY_ALIAS swz<T, N, Lg, I> : comp_base<T, N, Lg, I> {
    static constexpr int M = 1;
    static constexpr int idx[1] = {I};
    static constexpr bool writable = true;
#if defined(SHADER_MATH_NESTED_SWIZZLE)
    using comp_base<T, N, Lg, I>::d;
#else
    T d[N == 1 ? 1 : 4];
#endif

    // Trivial copy, as above (float3(v.x, v.y, v.z))
    swz() = default;
    swz(const swz&) = default;
    template <class V>
        requires cuts_v<V, T, Lg>
    swz(const V&) {
        static_assert(!cuts_v<V, T, Lg>, "shader-math: this vector cannot be assigned here");
    }
    // ---- reads --------------------------------------------------------
    SHADER_MATH_INLINE operator T() const
        requires comp_converts_v<T>
    {
        return d[I];
    }
    // f(i.x) for an inout / out parameter: void f(int& s)
    SHADER_MATH_INLINE operator T&() &
        requires comp_converts_v<T>
    {
        return d[I];
    }

    // ---- writes ---------------------------------------------------------
    template <class S>
        requires CompAssign<S, T, Lg>
    SHADER_MATH_INLINE swz& operator=(const S& s) {
        d[I] = elem_cast<T>(s);
        return *this;
    }
    // HLSL: the first component of a vector or matrix
    template <class S>
        requires(!is_glsl_v<Lg> && (ctor_arg_size<T, Lg, true, S>() > 1))
    SHADER_MATH_INLINE swz& operator=(const S& s) {
        int k = 0;
        put_components<T>(&d[I], k, 1, s);
        return *this;
    }
    SHADER_MATH_INLINE swz& operator=(const swz& o) {
        d[I] = o.d[I];
        return *this;
    }
};

// ---- compound assignment (HLSL: the operators of hlsl.hpp), ++ and -- ----
// Not members: a vec4 has about 340 swizzle types, and each would declare them.
#define SM_SWZ_COMPOUND(sym)                                                             \
    template <class T, int N, class Lg, int I, class S>                                  \
        requires(is_glsl_v<Lg> && CompAssign<S, T, Lg>)                                  \
    SHADER_MATH_INLINE swz<T, N, Lg, I>& operator sym##=(swz<T, N, Lg, I>& a, const S& s) { \
        a.d[I] = lane_apply(a.d[I], elem_cast<T>(s), SHADER_MATH_LANE_OP(sym));          \
        return a;                                                                        \
    }                                                                                    \
    /* deleted for what v.x = s rejects: the component would convert to */               \
    /* its type and take the C++ operator (iv.x += 2.5, iv.x += 2u)       */               \
    template <class T, int N, class Lg, int I, class S>                                  \
        requires(is_glsl_v<Lg> && CvtScalar<S, T> && !CompAssign<S, T, Lg>)              \
    swz<T, N, Lg, I>& operator sym##=(swz<T, N, Lg, I>& a, const S& s) = delete;         \
    template <class T, int N, class Lg, int... Is, class V>                              \
        requires(is_glsl_v<Lg> && sizeof...(Is) >= 2 && swz_unique<Is...>())             \
    SHADER_MATH_INLINE swz<T, N, Lg, Is...>& operator sym##=(swz<T, N, Lg, Is...>& a, const V& v) { \
        a = fvec<static_cast<int>(sizeof...(Is)), T, Lg>(a) sym v;                       \
        return a;                                                                        \
    }
SM_SWZ_COMPOUND(+)
SM_SWZ_COMPOUND(-)
SM_SWZ_COMPOUND(*)
SM_SWZ_COMPOUND(/)
#undef SM_SWZ_COMPOUND

// ++ / -- add or subtract 1 in the selected components (v.x++, v.xy++)
#define SM_SWZ_STEP(sym)                                                                 \
    template <class T, int N, class Lg, int... Is>                                       \
        requires(swz_unique<Is...>())                                                    \
    SHADER_MATH_INLINE swz<T, N, Lg, Is...>& operator sym##sym(swz<T, N, Lg, Is...>& a) { \
        a sym## = T(1.0f);                                                               \
        return a;                                                                        \
    }                                                                                    \
    template <class T, int N, class Lg, int... Is>                                       \
        requires(swz_unique<Is...>())                                                    \
    SHADER_MATH_INLINE auto operator sym##sym(swz<T, N, Lg, Is...>& a, int) {            \
        if constexpr (sizeof...(Is) == 1) {                                              \
            const T old = a.d[a.idx[0]];                                                 \
            a.d[a.idx[0]] = lane_apply(old, T(1.0f), SHADER_MATH_LANE_OP(sym));          \
            return old;                                                                  \
        } else {                                                                         \
            const fvec<static_cast<int>(sizeof...(Is)), T, Lg> old(a);                   \
            a = old sym T(1.0f);                                                         \
            return old;                                                                  \
        }                                                                                \
    }
SM_SWZ_STEP(+)
SM_SWZ_STEP(-)
#undef SM_SWZ_STEP

}  // namespace detail
}  // namespace shader_math
