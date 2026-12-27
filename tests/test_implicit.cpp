// Values of the conversions the languages do implicitly: HLSL's truncation,
// bool <-> number and half <-> float, mul() with different inner dimensions,
// and GLSL's half -> float. test_restrict.cpp checks what must not compile.
#include <cmath>
#include <limits>
#include <type_traits>

#include <shader_math/shader_math.hpp>

#include "framework.hpp"

static void test_implicit_hlsl() {
    using namespace shader_math::hlsl;
    const float2 a2(10.0f, 20.0f);
    const float3 a(1.0f, 2.0f, 3.0f);
    const float4 a4(4.0f, 5.0f, 6.0f, 7.0f);
    const float3x3 m = {1, 2, 3, 4, 5, 6, 7, 8, 9};

    // truncation: initialization, assignment, swizzles, element types
    {
        float3 r = a4;
        CHECK(all(r == float3(4.0f, 5.0f, 6.0f)));
        r = a4.wzyx;
        CHECK(all(r == float3(7.0f, 6.0f, 5.0f)));
        r.xy = a4;
        CHECK(all(r == float3(4.0f, 5.0f, 5.0f)));
        const int2 i = float3(1.9f, -2.9f, 0.0f);
        CHECK(i[0] == 1 && i[1] == -2);
        const double2 d = a4;
        CHECK(d[0] == 4.0 && d[1] == 5.0);
        const float1 f = a;
        CHECK_EQF(f[0], 1.0f);
        const float1 g = a.zy;
        CHECK_EQF(g[0], 3.0f);
        const float2x2 k = m;
        CHECK(all(k == float2x2(1, 2, 4, 5)));
        const int2x2 ik = m;
        CHECK(all(ik == int2x2(1, 2, 4, 5)));
    }
    // operands of different widths
    {
        CHECK(all(a + a4 == float3(5.0f, 7.0f, 9.0f)));
        CHECK(all(a4 - a == float3(3.0f, 3.0f, 3.0f)));
        CHECK(all(a2 * a4.zyx == float2(60.0f, 100.0f)));
        CHECK(all(int4(7, 8, 9, 10) % int2(4, 5) == int2(3, 3)));
        static_assert(std::is_same_v<decltype(int4() + a2), float2>);
        static_assert(std::is_same_v<decltype(a < a4), bool3>);
        CHECK(all(a < a4));
        CHECK(!any(a == a4));
        float3 r = a;
        r += a4;
        CHECK(all(r == float3(5.0f, 7.0f, 9.0f)));
        r.xy *= a4;
        CHECK(all(r == float3(20.0f, 35.0f, 9.0f)));
    }
    // the unspecified fourth lane of a truncated vector never shows
    {
        const float4 poison(1.0f, 2.0f, 3.0f, std::numeric_limits<float>::quiet_NaN());
        const float3 r = poison;
        CHECK(all(r == r) && !any(isnan(r)));
        CHECK_EQF(dot(r, r), 14.0f);
        CHECK_EQF(length(float2(float3(poison))), std::sqrt(5.0f));
    }
    // mul: the longer inner dimension is cut
    {
        const float2x3 m23 = {1, 2, 3, 4, 5, 6};
        const float3x3 p = mul(m, m23);
        CHECK(all(p == mul(float3x2(1, 2, 4, 5, 7, 8), m23)));
        CHECK_EQF(p[0][0], 9.0f);
        CHECK_EQF(p[2][2], 69.0f);
        CHECK(all(mul(a4, m) == mul(a4.xyz, m)));
        CHECK(all(mul(m, a4) == mul(m, a4.xyz)));
        CHECK(all(mul(a2, m) == mul(a2, float2x3(1, 2, 3, 4, 5, 6))));
        CHECK_EQF(mul(a, a4), 32.0f);
    }
    // bool <-> numbers
    {
        const bool3 b(true, false, true);
        const float3 f = b;
        CHECK(all(f == float3(1.0f, 0.0f, 1.0f)));
        const int3 i = b;
        CHECK(all(i == int3(1, 0, 1)));
        const float2 f2 = b;
        CHECK(all(f2 == float2(1.0f, 0.0f)));
        const bool3 n = float3(0.0f, -0.5f, std::numeric_limits<float>::quiet_NaN());
        CHECK(!n[0] && n[1] && n[2]);
        const bool2 t = a4;
        CHECK(all(t));
        const bool2 c = b;
        CHECK(c[0] && !c[1]);
        const bool3 l(1, 0, 0.5f);
        CHECK(l[0] && !l[1] && l[2]);
        bool3 w = b;
        w.y = 1;
        w.x = a4.x - 4.0f;
        w[2] = 0;
        CHECK(!w[0] && w[1] && !w[2]);
        w.z = a.x;
        CHECK(w[2]);
        const bool3 s = 1;
        CHECK(all(s));
    }
#if defined(SHADER_MATH_HAS_HALF)
    // half <-> float and integers
    {
        const half3 h(0.5f, 1.5f, 2.5f);
        const half hs = static_cast<half>(2.0f);
        const float3 f = h;
        CHECK(all(f == float3(0.5f, 1.5f, 2.5f)));
        // 1 + 2^-11 is halfway between two half values and rounds to even
        const half3 n = float3(1.00048828125f, 65504.0f, -2.0f);
        CHECK_EQF(static_cast<float>(n[0]), 1.0f);
        CHECK_EQF(static_cast<float>(n[1]), 65504.0f);
        // computed in float: the product would overflow half
        const float3 big = half3(h * hs) * float3(60000.0f, 1.0f, 1.0f);
        CHECK_EQF(big[0], 60000.0f);
        CHECK(all(h * 40000.0f == float3(20000.0f, 60000.0f, 100000.0f)));
        const half3 lit = h * 2.0 + 1;
        CHECK(all(lit == half3(2.0f, 4.0f, 6.0f)));
        CHECK(all(a * h.x == float3(0.5f, 1.0f, 1.5f)));
        CHECK(all(a + hs == float3(3.0f, 4.0f, 5.0f)));
        CHECK(all(h < a));
        CHECK(all(h > 0.25));
        const half3 si = int16_t3(1, 2, 3) + h;
        CHECK(all(si == half3(1.5f, 3.5f, 5.5f)));
        const uint3 u(3u, 4u, 5u);
        CHECK(all(u + h == float3(3.5f, 5.5f, 7.5f)));
        const half3 hu = u;
        CHECK(all(hu == half3(3.0f, 4.0f, 5.0f)));
        half3 c = h;
        c += a;
        c *= 2.0f;
        CHECK(all(c == half3(3.0f, 7.0f, 11.0f)));
        CHECK(all(max(h, a) == a));
        CHECK(all(clamp(h, 1.0, 2.0) == half3(1.0f, 1.5f, 2.0f)));
        static_assert(std::is_same_v<decltype(clamp(h, 1.0, 2.0)), half3>);
        static_assert(std::is_same_v<decltype(lerp(h, h, 0.5)), half3>);
        static_assert(std::is_same_v<decltype(lerp(h, h, 0.5f)), float3>);
        static_assert(std::is_same_v<decltype(pow(h, a)), float3>);
        CHECK(all(lerp(h, h, 0.5f) == h));
        const half3x3 hm = m;
        CHECK(all(mul(hm, a) == mul(m, a)));
        CHECK(all(hm * 0.5f == m * 0.5f));
        const float4 v4(h, 1.0f);
        CHECK_EQF(v4[2], 2.5f);
        const float3 comp(h.x, h.y, hs);
        CHECK_EQF(comp[1], 1.5f);
        // scalar calls: a literal keeps half, a float computes in float
        const float s = 3.0f;
        CHECK_EQF(static_cast<float>(max(h.x, 1.0)), 1.0f);
        CHECK_EQF(static_cast<float>(clamp(h.z, 0.0, 1.0)), 1.0f);
        CHECK_EQF(static_cast<float>(max(hs, 4)), 4.0f);
        CHECK_EQF(max(hs, s), 3.0f);
        static_assert(std::is_same_v<decltype(max(hs, 0.0)), half>);
        static_assert(std::is_same_v<decltype(max(0.0, h.x)), half>);
        static_assert(std::is_same_v<decltype(lerp(hs, hs, 0.5)), half>);
        static_assert(std::is_same_v<decltype(max(hs, 0)), half>);
        static_assert(std::is_same_v<decltype(max(hs, s)), float>);
    }
#endif
}

template <class A, class B>
concept CanMax = requires(const A& a, const B& b) { max(a, b); };

static void test_implicit_glsl() {
#if defined(SHADER_MATH_HAS_HALF)
    using namespace shader_math::glsl;
    const f16vec3 h(0.5f, 1.5f, 2.5f);
    const vec3 a(1.0f, 2.0f, 3.0f);
    const vec3 r = h;
    CHECK(r == vec3(0.5f, 1.5f, 2.5f));
    CHECK(h * a == vec3(0.5f, 3.0f, 7.5f));
    CHECK(h * 40000.0 == vec3(20000.0f, 60000.0f, 100000.0f));  // 40000.0 is a float
    const f16vec3 i = i16vec3(1, 2, 3) + h;
    CHECK(i == f16vec3(1.5f, 3.5f, 5.5f));
    const dvec3 d = h;
    CHECK(d == dvec3(0.5, 1.5, 2.5));
    vec3 c = a;
    c += h;
    CHECK(c == vec3(1.5f, 3.5f, 5.5f));
    const mat3 m = f16mat3(2.0f);
    CHECK(m == mat3(2.0f));
    CHECK(f16mat3(1.0f) * a == a);
    // max has a double overload, so half next to float is ambiguous; pow has none
    static_assert(!CanMax<f16vec3, vec3> && !CanMax<f16vec3, float>);
    // ... and half next to int only fits the double one
    static_assert(std::is_same_v<decltype(max(h, ivec3(1))), dvec3>);
    static_assert(CanMax<f16vec3, i16vec3> && CanMax<vec3, ivec3> && CanMax<f16vec3, f16vec3>);
    CHECK(lessThan(h, ivec3(1)) == bvec3(true, false, false));
    CHECK(pow(h, vec3(2.0f)) == vec3(0.25f, 2.25f, 6.25f));
    static_assert(std::is_same_v<decltype(pow(h, a)), vec3>);
#endif
#if defined(SHADER_MATH_HAS_HALF)
    static_assert(!CanMax<decltype(h.x), float> && CanMax<decltype(a.x), int>);
#endif
}

// bool vectors as operands, and arguments of different widths and types
static void test_normalized_hlsl() {
    using namespace shader_math::hlsl;
    const float3 a(1.0f, -2.0f, 3.0f);
    const float4 a4(4.0f, 5.0f, 1.0f, 9.0f);
    const int3 ia(1, 2, 3);
    const bool3 bb(true, false, true);
    // widths: cut to the shortest
    CHECK(all(max(a, a4) == float3(4.0f, 5.0f, 3.0f)));
    CHECK_EQF(dot(a, a4), 4.0f - 10.0f + 3.0f);
    CHECK(all(lerp(a, a4, 1.0f) == float3(4.0f, 5.0f, 1.0f)));
    static_assert(std::is_same_v<decltype(max(a4, ia)), float3>);
    // scalars: splatted
    CHECK_EQF(dot(a, 2.0f), 4.0f);
    CHECK(all(step(a, 1.0f) == float3(1.0f, 1.0f, 0.0f)));
    CHECK(all(clamp(a, a - 1.0f, 0.5f) == float3(0.5f, -2.0f, 0.5f)));
    CHECK(all(mad(a, ia, 1.0f) == float3(2.0f, -3.0f, 10.0f)));
    CHECK(all(fmod(5.0f, ia) == float3(0.0f, 1.0f, 2.0f)));
    // bools: 0 and 1
    CHECK(all(a + bb == float3(2.0f, -2.0f, 4.0f)));
    CHECK(all(2.0f * bb == float3(2.0f, 0.0f, 2.0f)));
    CHECK(all((bb < a4) == bool3(true, true, false)));
    CHECK(all((bb == 1) == bb));
    CHECK(all(bb + bb == int3(2, 0, 2)));
    static_assert(std::is_same_v<decltype(bb + bb), int3>);
    static_assert(std::is_same_v<decltype(bb * 0.5), float3>);
    CHECK(all((ia & bb) == int3(1, 0, 1)));
    CHECK(all((ia << bb) == int3(2, 2, 6)));
    CHECK(all(-bb == int3(-1, 0, -1)));
    CHECK(all(~bb == int3(-2, -1, -2)));
    CHECK(all(max(bb, 0.5) == float3(1.0f, 0.5f, 1.0f)));
    CHECK_EQF(dot(a, bb), 4.0f);
    CHECK(all((!float3(0.0f, 2.0f, -0.0f)) == bb));
    float3 c = a;
    c += bb;
    CHECK(all(c == float3(2.0f, -2.0f, 4.0f)));
    c.xy *= bb.zy;
    CHECK(all(c == float3(2.0f, 0.0f, 4.0f)));
    // select
    CHECK(all(select(ia - 1, a, a4) == float3(4.0f, -2.0f, 3.0f)));
    CHECK(all(select(bb, a, a4) == float3(1.0f, 5.0f, 3.0f)));
    // matrices: the common upper-left part
    const float2x2 m2(1.0f, 2.0f, 3.0f, 4.0f);
    const float3x3 m3(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    CHECK(all(m2 + m3 == float2x2(2.0f, 4.0f, 7.0f, 9.0f)));
    CHECK(all(max(m3, m2) == float2x2(1.0f, 2.0f, 4.0f, 5.0f)));
    float2x2 mc = m2;
    mc += m3;
    CHECK(all(mc == float2x2(2.0f, 4.0f, 7.0f, 9.0f)));
    CHECK_EQF(determinant(float2x3(m3)), 5.0f - 8.0f);
    CHECK(all(mul(m2, bool2(true, false)) == float2(1.0f, 3.0f)));
    CHECK(all((!(m2 - 1.0f)) == bool2x2(true, false, false, false)));
    CHECK(all(bool2x2(m3 < m3 + 1.0f)));
    const bool2x2 mb = m2 - 1.0f;
    CHECK(all(mb == bool2x2(false, true, true, true)));
    const float2x2 mf = mb;
    CHECK(all(mf == float2x2(0.0f, 1.0f, 1.0f, 1.0f)));
    // bool matrices: 0 and 1
    const bool2x2 lt = m2 < 2.5f;  // true, true, false, false
    CHECK(all(m2 + lt == float2x2(2.0f, 3.0f, 3.0f, 4.0f)));
    CHECK(all(lt * 2.5f == float2x2(2.5f, 2.5f, 0.0f, 0.0f)));
    CHECK(all((lt & !lt) == false));
    CHECK(all(-lt == int2x2(-1, -1, 0, 0)));
    CHECK(all(mul(lt, float2(3.0f, 4.0f)) == float2(7.0f, 0.0f)));
    CHECK(all(max(lt, m2) == m2));
    CHECK(all(select(lt, m2, m3) == float2x2(1.0f, 2.0f, 4.0f, 5.0f)));
    CHECK(all(ia + true == int3(2, 3, 4)));
    bool3 ba = bb;
    ba &= bool3(true, true, false);
    CHECK(ba[0] && !ba[1] && !ba[2]);
    ba |= bb.zzy;
    CHECK(ba[0] && ba[1] && !ba[2]);
    CHECK(!any(isnan(ia)) && all(isfinite(bb)));
    CHECK(all(cross(a4, float4(1.0f, 0.0f, 0.0f, 7.0f)) == float3(0.0f, 1.0f, -5.0f)));
    float3 sn, cs;
    sincos(float4(0.0f, 0.0f, 0.0f, 1.0f), sn, cs);
    CHECK(all(sn == 0.0f) && all(cs == 1.0f));
    CHECK(all(countbits(bb) == uint3(1u, 0u, 1u)));
    // component lists
    CHECK(all(float4(bb, 2.0f) == float4(1.0f, 0.0f, 1.0f, 2.0f)));
    CHECK(all(bool4(bb, 0) == bool4(true, false, true, false)));
    CHECK_EQF(float(a), 1.0f);
    CHECK(int(a.zy) == 3);
}

// swizzles of bool vectors, in both languages
template <class B2, class B3, class B4>
static void test_bool_swizzles() {
    const B3 b(true, false, true);
    const B2 xy = b.xy;
    CHECK(xy[0] && !xy[1]);
    const B4 w(b.zyx, false);
    CHECK(w[0] && !w[1] && w[2] && !w[3]);
    const B3 xxx = b.yyy;
    CHECK(!xxx[0] && !xxx[1] && !xxx[2]);
    B3 c = b;
    c.xy = c.yx;  // reads both before writing
    CHECK(!c[0] && c[1] && c[2]);
    c.zx = B2(false, true);
    CHECK(c[0] && c[1] && !c[2]);
    c.rg = b.gb;
    CHECK(!c[0] && c[1] && !c[2]);
    CHECK(any(b.xy) && !all(b.xy) && all(b.xz));
}
static void test_ctor_glsl() {
    using namespace shader_math::glsl;
    const bvec3 b(1, 0.0, 2.5f);
    CHECK(b == bvec3(true, false, true));
    CHECK(vec4(b, 3.0) == vec4(1.0f, 0.0f, 1.0f, 3.0f));
    CHECK(bvec2(b) == bvec2(true, false));
    CHECK(bvec4(b, 7) == bvec4(true, false, true, true));
    CHECK(b.st == b.xy);
    CHECK_EQF(float(vec3(4.0f, 5.0f, 6.0f)), 4.0f);
    CHECK_EQF(float(b), 1.0f);
    CHECK(int(b.yz) == 0);
    CHECK(vec2(b) == vec2(1.0f, 0.0f));
    CHECK_EQF(float(mat2(3.0f)), 3.0f);
    CHECK(bvec4(mat2(3.0f)) == bvec4(true, false, false, true));
    CHECK(b.xy[0] && !b.xy[1]);
    CHECK(equal(b, bvec3(true)) == b && notEqual(b, bvec3(true)) == not_(b));
    vec3 whole;
    CHECK(modf(ivec3(1, -2, 3), whole) == vec3(0.0f) && whole == vec3(1.0f, -2.0f, 3.0f));
    CHECK(mix(vec2(1.0f), vec2(2.0f), b.xy) == vec2(2.0f, 1.0f));
}

// c ? v.x : 1 keeps the type of the component. It was an int, and the value was cut.
static void test_component_conditional(bool c) {
    {
        using namespace shader_math::hlsl;
        float3 v(-2.25f, 0.5f, 3.0f);
        const float3 k(-2.25f);
        double3 d(0.1);
        int64_t3 l(int64_t(5000000000));
        float2x2 m(1.5f);
        int3 i(3);
        static_assert(std::is_same_v<decltype(c ? v.x : 1), float> && std::is_same_v<decltype(c ? 0 : k.x), float> &&
                      std::is_same_v<decltype(c ? v.x : 1u), float> && std::is_same_v<decltype(c ? v.x : 1.0f), float> &&
                      std::is_same_v<decltype(c ? v.x : i.x), float> && std::is_same_v<decltype(c ? m._m00 : 1), float>);
        static_assert(std::is_same_v<decltype(c ? d.x : 1), double> && std::is_same_v<decltype(c ? d.x : 1.0f), double> &&
                      sizeof(c ? l.x : 1) == 8 && std::is_same_v<decltype(c ? i.x : 1), int> &&
                      std::is_same_v<decltype(c ? i.x : 1.5f), float>);
        CHECK((c ? v.x : 1) == -2.25f && (c ? k.x : 0) == -2.25f && (c ? m._m00 : 0) == 1.5f);
        CHECK((c ? d.x : 1.0f) == 0.1 && (c ? l.x : 1) == int64_t(5000000000));
        // the price: an int takes a cast
        static_assert(!std::is_convertible_v<decltype((v.x)), int> && !std::is_convertible_v<decltype((v.x)), double> &&
                      std::is_convertible_v<decltype((v.x)), float> && std::is_convertible_v<decltype((i.x)), float>);
        CHECK(int(v.x) == -2 && static_cast<double>(v.y) == 0.5 && (v.x ? true : false) && int(l.x / 1000000000) == 5);
        int a[4] = {0, 1, 2, 3};
        CHECK(a[i.x] == 3);
#if defined(SHADER_MATH_HAS_HALF)
        half3 h(1.5h);
        CHECK((c ? h.x : 1.0h) == 1.5h && static_cast<float>(h.x) == 1.5f && int(h.x) == 1);
#endif
    }
    {
        using namespace shader_math::glsl;
        vec3 v(-2.25f);
        static_assert(std::is_same_v<decltype(c ? v.x : 1), float>);
        CHECK((c ? v.x : 1) == -2.25f && int(v.x) == -2);
    }
}

void test_implicit() {
    test_component_conditional(true);
    test_normalized_hlsl();
    test_bool_swizzles<shader_math::hlsl::bool2, shader_math::hlsl::bool3, shader_math::hlsl::bool4>();
    test_bool_swizzles<shader_math::glsl::bvec2, shader_math::glsl::bvec3, shader_math::glsl::bvec4>();
    test_ctor_glsl();
    test_implicit_hlsl();
    test_implicit_glsl();
}
