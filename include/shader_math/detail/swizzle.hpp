// Swizzles: the proxies v.xy, v.xy.yx (opt-in) and v.x, and the macros that
// generate the members of a vector (SM_SW1 to SM_SW4, undefined in fvec.hpp).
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

// Swizzle proxies. They live inside fvec's union; d overlays the register
// storage. T = element type, N = parent vector width, Lg = language tag,
// Is... = selected component indices. A vec4 has about 340 of these types, so
// each member declared here adds to the compile time of every program: what a
// free function can do is not a member, and v.x is a class of its own.
// two components or more: v.xy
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

    // Trivial copy (a proxy passed by value) is declared explicitly because
    // the copy assignment below is user-defined.
    swz() = default;
    swz(const swz&) = default;
    template <class V>
        requires cuts_v<V, T, Lg>
    swz(const V&) {
        static_assert(!cuts_v<V, T, Lg>, "shader-math: this vector cannot be assigned here");
    }
    // ---- reads --------------------------------------------------------
    SHADER_MATH_INLINE operator fvec<M, T, Lg>() const { return fvec<M, T, Lg>(d[Is]...); }
    // the other swizzle of a ?:
    template <int N2, int... Js>
        requires(sizeof...(Js) == sizeof...(Is) &&
                 swz_converts(N, lane_list<Is...>{}, N2, lane_list<Js...>{}))
    SHADER_MATH_INLINE operator swz<T, N2, Lg, Js...>() const {
        swz<T, N2, Lg, Js...> r{};
        ((r.d[Js] = d[Is]), ...);
        return r;
    }
    // the first component (float(v.zyx)), as for vectors
    template <class S>
        requires VecToScalar<S>
    SHADER_MATH_INLINE explicit operator S() const {
        return elem_cast<S>(d[idx[0]]);
    }
    // v.zyx[i]
    SHADER_MATH_INLINE T operator[](int i) const { return d[idx[i]]; }
    SHADER_MATH_INLINE T& operator[](int i)
        requires writable
    {
        return d[idx[i]];
    }

    // ---- writes (constraint-based: misuse is a compile error) ----------
    SHADER_MATH_INLINE swz& operator=(const fvec<M, T, Lg>& v)
        requires writable
    {
        T t[4];
        vops<T>::store4(v.q_, t);
        int k = 0;
        ((d[Is] = t[k++]), ...);
        return *this;
    }
    template <class V>
        requires(writable && cuts_v<V, T, Lg>)
    SHADER_MATH_INLINE swz& operator=(const V& v) {
        const fvec<M, T, Lg> t = v;
        return *this = t;
    }
    SHADER_MATH_INLINE swz& operator=(const swz& o)
        requires writable
    {
        return *this = fvec<M, T, Lg>(o);  // gather first: handles aliasing (v.xy = v.yx)
    }
    template <int N2, int... Js>
    SHADER_MATH_INLINE swz& operator=(const swz<T, N2, Lg, Js...>& o)
        requires(static_cast<int>(sizeof...(Js)) == M && writable)
    {
        return *this = fvec<M, T, Lg>(o);
    }
};

// one component: v.x
template <class T, int N, class Lg, int I>
struct SHADER_MATH_MAY_ALIAS swz<T, N, Lg, I>
#if defined(SHADER_MATH_NESTED_SWIZZLE)
    : swz_store<1, T, N, Lg, I>
#endif
{
    static constexpr int M = 1;
    static constexpr int idx[1] = {I};
    static constexpr bool writable = true;
#if defined(SHADER_MATH_NESTED_SWIZZLE)
    using swz_store<1, T, N, Lg, I>::d;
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
    // f(v.x) for an inout / out parameter: void f(float& s)
    // (or shader_float&, which float is between the syntax headers)
    SHADER_MATH_INLINE operator T&() &
        requires comp_converts_v<T>
    {
        return d[I];
    }
    template <class S>
        requires(!comp_converts_v<T> &&
                 (std::is_same_v<S, T> || (std::is_same_v<S, shader_float<Lg>> && std::is_same_v<T, float>)))
    SHADER_MATH_INLINE operator S&() & {
        return reinterpret_cast<S&>(d[I]);
    }
    // the software half converts to float itself; a cast of the proxy would
    // need two user-defined conversions
    template <class F>
        requires(is_soft_half_v<T> && std::is_floating_point_v<F>)
    SHADER_MATH_INLINE operator F() const {
        return static_cast<F>(static_cast<float>(d[I]));
    }
    // the other component of a ?: with half vectors, which clang finds
    // ambiguous otherwise (half and float would both do)
    template <int N2, int J>
        requires(is_half_elem_v<T> && swz_converts(N, lane_list<I>{}, N2, lane_list<J>{}))
    SHADER_MATH_INLINE operator swz<T, N2, Lg, J>() const {
        swz<T, N2, Lg, J> r{};
        r.d[J] = d[I];
        return r;
    }
    // the value itself implicitly, and int(v.x) explicitly
    template <class S>
        requires CompToScalar<S, T>
    SHADER_MATH_INLINE explicit(!CompWidens<S, T>) operator S() const {
        return elem_cast<S>(d[I]);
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
        a.d[I] sym## = elem_cast<T>(s);                                                  \
        return a;                                                                        \
    }                                                                                    \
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
            a.d[a.idx[0]] = old sym T(1.0f);                                             \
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

}  // namespace detail
}  // namespace shader_math
