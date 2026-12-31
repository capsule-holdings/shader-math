// Results that have to be the same on every backend at the edges: the two
// zeros and a NaN in min / max, the exponent 2 of pow, cross of a
// vector with itself, one rounding in a*b + c, integer components at the ends
// of their range, and components assigned from the vector they are part of.
#include <climits>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <limits>
#include <utility>

#include <shader_math/shader_math.hpp>

#include "framework.hpp"

namespace d = shader_math::detail;

namespace {

std::uint32_t bits(float f) {
    std::uint32_t u;
    std::memcpy(&u, &f, sizeof u);
    return u;
}
float from_bits(std::uint32_t u) {
    volatile std::uint32_t v = u;
    const std::uint32_t c = v;
    float f;
    std::memcpy(&f, &c, sizeof f);
    return f;
}

void test_min_max() {
    using namespace shader_math::hlsl;
    volatile float zero = 0.0f;
    const float pz = zero, nz = -pz;
    // of two operands that compare equal the second is returned
    const float4 lo = min(float4(nz, pz, 1.0f, 2.0f), float4(pz, nz, 1.0f, 3.0f));
    CHECK(bits(lo.x) == 0x00000000u && bits(lo.y) == 0x80000000u && lo.z == 1.0f && lo.w == 2.0f);
    const float4 hi = max(float4(pz, nz, 1.0f, 2.0f), float4(nz, pz, 1.0f, 3.0f));
    CHECK(bits(hi.x) == 0x80000000u && bits(hi.y) == 0x00000000u && hi.z == 1.0f && hi.w == 3.0f);
    const float3 lo3 = min(float3(nz, pz, 1.0f), float3(pz, nz, 0.5f));
    CHECK(bits(lo3.x) == 0x00000000u && bits(lo3.y) == 0x80000000u && lo3.z == 0.5f);

    // a NaN operand is ignored. (Quiet ones: compilers do not keep a
    // signaling NaN apart, and may answer it with a quiet one.)
    for (const std::uint32_t pattern : {0x7FC00000u, 0xFFC00001u, 0x7FFFFFFFu}) {
        const float nan = from_bits(pattern);
        const float4 n(nan, nan, nan, nan);
        const float4 one(1.0f, 1.0f, 1.0f, 1.0f);
        CHECK(all(min(one, n) == one) && all(min(n, one) == one));
        CHECK(all(max(one, n) == one) && all(max(n, one) == one));
        CHECK(all(saturate(n) == float4(0.0f, 0.0f, 0.0f, 0.0f)));
        CHECK(all(clamp(n, float4(2.0f, 2.0f, 2.0f, 2.0f), float4(3.0f, 3.0f, 3.0f, 3.0f)) == float4(2.0f, 2.0f, 2.0f, 2.0f)));
    }
#if defined(SHADER_MATH_HAS_HALF)
    const half3 hl = min(half3(nz, pz, 1.0f), half3(pz, nz, 0.5f));
    CHECK(bits(float(hl.x)) == 0x00000000u && bits(float(hl.y)) == 0x80000000u && float(hl.z) == 0.5f);
    const half3 hh = max(half3(pz, nz, 1.0f), half3(nz, pz, 0.5f));
    CHECK(bits(float(hh.x)) == 0x80000000u && bits(float(hh.y)) == 0x00000000u && float(hh.z) == 1.0f);
#endif
}

void test_pow_two() {
    using namespace shader_math::hlsl;
    // exp2(2 * log2(x)) is one unit off x * x for these
    volatile float in[4] = {0x1.1bffep+9f, 1.1f, 3.7f, 0x1.fffffep+10f};
    volatile float two = 2.0f;
    const float4 x(in[0], in[1], in[2], in[3]);
    const float4 p4 = pow(x, float4(two, two, two, two));
    const float3 p3 = pow(x.xyz, float3(two, two, two));
    const float2 p2 = pow(x.xy, float2(two, two));
    for (int i = 0; i < 4; ++i) {
        const float xi = in[i];
        const float sq = xi * xi;
        CHECK(p4[i] == sq);
        if (i < 3) CHECK(p3[i] == sq);
        if (i < 2) CHECK(p2[i] == sq);
    }
    // the other lanes keep pow
    const float4 mixed = pow(x, float4(two, 3.0f, two, 0.5f));
    CHECK(mixed.x == in[0] * in[0] && mixed.z == in[2] * in[2]);
    CHECK_NEAR(mixed.y, 1.331f);
}

void test_cross_self() {
#if defined(__clang__)
    // (gcc fuses across statements by default; docs/compat_mapping.md)
    {
        using namespace shader_math::hlsl;
        volatile float in[3] = {0.1f, 0.7f, 1.3f};
        const float3 v(in[0], in[1], in[2]);
        const float3 c = cross(v, v);
        CHECK(c.x == 0.0f && c.y == 0.0f && c.z == 0.0f);
    }
    {
        using namespace shader_math::glsl;
        volatile double in[3] = {0.1, 0.7, 1.3};
        const dvec3 v(in[0], in[1], in[2]);
        const dvec3 c = cross(v, v);
        CHECK(c.x == 0.0 && c.y == 0.0 && c.z == 0.0);
    }
#endif
}

// a*b + c is rounded once on a target that has the instruction, whichever
// backend is selected
void test_fused() {
#if defined(SHADER_MATH_FUSES)
    volatile float fa = 1.0f + 0x1p-12f, fc = -1.0f;
    const float a = fa, c = fc;
    const d::freg r = d::ops::fmadd(d::ops::splat(a), d::ops::splat(a), d::ops::splat(c));
    const d::freg n = d::ops::fnmadd(d::ops::splat(a), d::ops::splat(a), d::ops::splat(-c));
    for (int i = 0; i < 4; ++i) {
        CHECK(d::ops::lane(r, i) == std::fma(a, a, c));
        CHECK(d::ops::lane(n, i) == std::fma(-a, a, -c));
    }
    volatile double da = 1.0 + 0x1p-30, dc = -1.0;
    const double x = da, z = dc;
    using dv = d::vops<double>;
    const auto dr = dv::fmadd(dv::splat(x), dv::splat(x), dv::splat(z));
    for (int i = 0; i < 4; ++i) CHECK(dr.v[i] == std::fma(x, x, z));
#endif
}

void test_int_components() {
    const int big = std::numeric_limits<int>::max(), small = std::numeric_limits<int>::min();
    volatile int vzero = 0, vminus = -1;
    const int zero = vzero, minus = vminus;
    {
        using namespace shader_math::glsl;
        // a component divides like the vector: no trap, x / 0 is -1
        ivec3 w(7, small, 9);
        w.x /= zero;
        w.y /= minus;
        const ivec3 ref = ivec3(7, small, 9) / ivec3(zero, minus, 1);
        CHECK(w.x == ref.x && w.y == ref.y && w.z == 9);
        CHECK(w.x == -1);
        uvec2 u(7u, 8u);
        u.x /= static_cast<unsigned>(zero);
        CHECK(u.x == 0xFFFFFFFFu && u.y == 8u);
        // + - * wrap
        ivec3 k(big, small, big);
        k.x += 1;
        k.y -= 1;
        k.z *= 2;
        CHECK(k.x == small && k.y == big && k.z == -2);
        ivec2 s(big, small);
        s.x++;
        --s.y;
        CHECK(s.x == small && s.y == big);
        // two components, or one and a number: as the vectors, without a trap
        const ivec4 a(small, big, zero, minus);
        CHECK(a.x + a.w == big && a.y + 1 == small && a.x - 1 == big && 2 * a.y == -2);
        CHECK(a.x / a.w == small && a.x % a.w == 0 && a.y / a.z == -1 && a.y % a.z == -1);
        CHECK(7 / a.z == -1 && a.x / minus == small && -a.x == small);
        const ivec2 n(33, 35);
        CHECK((a.w << n.x) == -2 && (a.x >> 35) == (small >> 3) && (1 << n.x) == 2);
        const uvec2 b(static_cast<unsigned>(zero), 5u);
        CHECK(b.y / b.x == 0xFFFFFFFFu && b.y % b.x == 0xFFFFFFFFu && b.x - 1u == 0xFFFFFFFFu);
        static_assert(std::is_same_v<decltype(a.x + 1), int> && std::is_same_v<decltype(a.x * b.y), uint> &&
                      std::is_same_v<decltype(a.x << 1u), int> && std::is_same_v<decltype(a.x * 2.0f), float>);
        // a number on the left of a component
        int i = big;
        i += a.w;
        CHECK(i == big - 1);
        i -= a.x;
        CHECK(i == -2);
        i = small;
        i /= a.w;
        CHECK(i == small);
        i %= a.w;
        CHECK(i == 0);
        i = big;
        i *= n.x;
        CHECK(i == big - 32);
        i /= a.z;
        CHECK(i == -1);
        uint j = 7u;
        j += a.w;
        CHECK(j == 6u);
        j %= b.x;
        CHECK(j == 0xFFFFFFFFu);
        float g = 1.5f;
        g += n.x;
        CHECK(g == 34.5f);
        vec2 f(1.5f, 2.0f);
        f.x /= 2.0f;
        f.y++;
        CHECK(f.x == 0.75f && f.y == 3.0f);
    }
    {
        using namespace shader_math::hlsl;
        int3 k(big, small, 0);
        k.x++;
        k.y--;
        CHECK(k.x == small && k.y == big);
        int1 one(big);
        ++one;
        CHECK(one.x == small);
        int2x2 m(big, small, 1, 2);
        m._11++;
        --m._12;
        CHECK(m._11 == small && m._12 == big);
        // a matrix converts its scalars like a vector does: NaN is 0, and
        // what does not fit takes the nearest end
        volatile float huge = 1e20f;
        const float h = huge, nan = from_bits(0x7FC00000u);
        const int4 v(h, nan, -h, 1.5f);
        const int2x2 c(h, nan, -h, 1.5f);
        CHECK(c._11 == v.x && c._12 == v.y && c._21 == v.z && c._22 == v.w);
        CHECK(c._11 == big && c._12 == 0 && c._21 == small && c._22 == 1);
        const int2x2 sp = int2x2(h);
        CHECK(sp._11 == big && sp._22 == big);
        const uint2x2 us = uint2x2(-h);
        CHECK(us._11 == 0u && us._22 == 0u);
    }
}

// components assigned from the vector they are part of
void test_bool_alias() {
    {
        using namespace shader_math::hlsl;
        bool2 b(true, false);
        b.yx = b;
        CHECK(!b.x && b.y);
        bool3 c(true, false, false);
        c.yzx = c;
        CHECK(!c.x && c.y && !c.z);
        bool2x2 m(true, false, false, true);
        m[0].yx = m[0];
        CHECK(!m[0].x && m[0].y && !m[1].x && m[1].y);
    }
    {
        using namespace shader_math::glsl;
        bvec3 c(true, false, false);
        c.yzx = c;
        CHECK(!c.x && c.y && !c.z);
        // a component of a bool vector of another width
        bvec4 b4(false, false, false, false);
        const bvec2 b2(true, false);
        bvec3 b3(false, false, false);
        b4.x = b2.x;
        b4.w = b2.y;
        b3.z = b4.x;
        CHECK(b4.x && !b4.y && !b4.z && !b4.w && b3.z && !b3.x);
    }
}

// HLSL: two components, or a component and a number, compute like the vectors
void test_hlsl_components() {
    using namespace shader_math::hlsl;
    const int big = std::numeric_limits<int>::max(), small = std::numeric_limits<int>::min();
    volatile int vz = 0;
    const int3 v(0x40000001, big, 7), w(vz, -1, 33);
    CHECK(int((v.x * 2) / 2) == ((v * 2) / 2).x);
    CHECK(int((v.x * 2) / 2) == -1073741823);
    CHECK(!bool(v.y + 1 > v.y));
    CHECK(int(v.y + 1) == small && int(v.y * v.y) == 1);
    CHECK(int(v.z / w.x) == -1 && int(v.z % w.x) == (v % w.xxx).z);
    const int3 m(small, 5, 5);
    CHECK(int(m.x / w.y) == (m / w.yyy).x && int(-m.x) == small);
    CHECK(int(m.y << w.z) == 10 && int(m.y << 33) == 10 && int(m.y >> w.z) == 2);
    const uint3 u(7u, 0u, 0xFFFFFFFFu);
    CHECK(uint(u.x / u.y) == 0xFFFFFFFFu && uint(u.z + u.x) == 6u);
    // a plain variable on the left
    int i = big;
    i += v.z;
    CHECK(i == small + 6);
    i = 7;
    i /= w.x;
    CHECK(i == -1);
    i = 5;
    i <<= w.z;
    CHECK(i == 10);
#if defined(SHADER_MATH_HAS_HALF)
    // ... and a half component on the right
    const half3 h(2.25f, 0.5f, 1.0f);
    float f = 2.0f;
    f *= h.x;
    CHECK(f == 4.5f);
    f -= h.y;
    CHECK(f == 4.0f);
    int k = 3;
    k += h.x;
    CHECK(k == 5);
    uint q = 3u;
    q *= h.x;
    CHECK(q == 6u);
#endif
    // lit takes the specular power through pow
    volatile float vnan = std::numeric_limits<float>::quiet_NaN();
    const float nan = vnan;
    CHECK(float(lit(1.0f, 0.5f, 2.0f).z) == 0.25f);
    CHECK(float(lit(1.0f, nan, 0.0f).z) != float(lit(1.0f, nan, 0.0f).z));
    CHECK(float(lit(-1.0f, 0.5f, 2.0f).z) == 0.0f);
}

// Determinant and inverse: both products of a minor are rounded, and the 3x3
// and 4x4 float inverses are the same operations on every backend
void test_det_inverse() {
    volatile float vin[2] = {0.1f, 0.7f};
    const float x = vin[0], y = vin[1];
    (void)x, (void)y;  // used with clang only
    {
        using namespace shader_math::hlsl;
#if defined(__clang__)
        // (gcc fuses across statements by default; docs/compat_mapping.md)
        // equal rows: every minor is a difference of two equal products
        CHECK(determinant(float2x2(x, y, x, y)) == 0.0f);
        CHECK(determinant(float3x3(y, x, 1.3f, x, y, 0.3f, x, y, 0.3f)) == 0.0f);
        CHECK(determinant(float4x4(x, y, 0.3f, 1.1f, x, y, 0.3f, 1.1f, 1.0f, 2.0f, y, x, 0.5f, x, y, 3.0f)) == 0.0f);
        CHECK(determinant(float4x4(1.0f, 2.0f, y, x, 0.5f, x, y, 3.0f, x, y, 0.3f, 1.1f, x, y, 0.3f, 1.1f)) == 0.0f);
#endif
        // integer matrices with determinant 1: every step is exact
        const float3x3 m3(1, 2, 3, 0, 1, 4, 5, 6, 0);
        CHECK(determinant(m3) == 1.0f);
        const float3x3 i3 = shader_math::ext::inverse(m3);
        CHECK(all(i3[0] == float3(-24, 18, 5)) && all(i3[1] == float3(20, -15, -4)) && all(i3[2] == float3(-5, 4, 1)));
        const float4x4 m4(1, 2, 0, 1, 2, 5, 3, 2, 0, 3, 10, 4, 1, 2, 2, 10);
        CHECK(determinant(m4) == 1.0f);
        const float4x4 i4 = shader_math::ext::inverse(m4);
        CHECK(all(i4[0] == float4(366, -170, 56, -25)) && all(i4[1] == float4(-176, 82, -27, 12)));
        CHECK(all(i4[2] == float4(58, -27, 9, -4)) && all(i4[3] == float4(-13, 6, -2, 1)));
        const double3x3 d3(1, 2, 3, 0, 1, 4, 5, 6, 0);
        const double3x3 di = shader_math::ext::inverse(d3);
        CHECK(all(di[0] == double3(-24, 18, 5)) && all(di[1] == double3(20, -15, -4)) && all(di[2] == double3(-5, 4, 1)));
    }
    {
        using namespace shader_math::glsl;
#if defined(__clang__)
        CHECK(determinant(mat2(x, y, x, y)) == 0.0f);
        CHECK(determinant(mat3(y, x, 1.3f, x, y, 0.3f, x, y, 0.3f)) == 0.0f);
        const double dx = x, dy = y;
        CHECK(determinant(dmat3(dy, dx, 1.3, dx, dy, 0.3, dx, dy, 0.3)) == 0.0);
#endif
        // the same matrices, given by columns: the inverse's columns are the rows above
        const mat3 m3(1, 0, 5, 2, 1, 6, 3, 4, 0);
        const mat3 i3 = inverse(m3);
        CHECK(i3[0] == vec3(-24, 20, -5) && i3[1] == vec3(18, -15, 4) && i3[2] == vec3(5, -4, 1));
        const mat4 m4(1, 2, 0, 1, 2, 5, 3, 2, 0, 3, 10, 2, 1, 2, 4, 10);
        const mat4 i4 = inverse(m4);
        CHECK(i4[0] == vec4(366, -176, 58, -13) && i4[1] == vec4(-170, 82, -27, 6));
        CHECK(i4[2] == vec4(56, -27, 9, -2) && i4[3] == vec4(-25, 12, -4, 1));
        // equal and unequal matrices, and one cut from a larger one
        mat4 e4 = m4;
        CHECK(e4 == m4 && !(e4 != m4));
        e4[3][2] = 5.0f;
        CHECK(e4 != m4 && !(e4 == m4));
        e4 = m4;
        e4[0][3] = 5.0f;
        CHECK(e4 != m4);
        const mat3 cut(m4);
        CHECK(cut[0] == vec3(1, 2, 0) && cut[1] == vec3(2, 5, 3) && cut[2] == vec3(0, 3, 10));
        const mat2x3 cut23(mat4x3(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12));
        CHECK(cut23[0] == vec3(1, 2, 3) && cut23[1] == vec3(4, 5, 6));
        const mat4 grown(cut);
        CHECK(grown[0] == vec4(1, 2, 0, 0) && grown[2] == vec4(0, 3, 10, 0) && grown[3] == vec4(0, 0, 0, 1));
        const mat4x2 wide(mat2(1, 2, 3, 4));
        CHECK(wide[0] == vec2(1, 2) && wide[1] == vec2(3, 4) && wide[2] == vec2(0, 0) && wide[3] == vec2(0, 0));
        // the number of components of a swizzle
        const vec4 v(1.0f, 2.0f, 3.0f, 4.0f);
        static_assert(v.xy.length() == 2 && v.zyx.length() == 3 && v.xxyy.length() == 4);
        CHECK(v.xy.length() + v.bgr.length() == 5);
    }
}

template <class X, class Out>
concept ModfInto = requires(const X& x, Out&& out) { shader_math::hlsl::modf(x, std::forward<Out>(out)); };

// HLSL result types, as DXC reports them (-ast-dump): the geometric functions
// that return a vector give a float1 for scalars, and two literals are floats
void test_hlsl_types() {
    using namespace shader_math::hlsl;
    volatile float vs = -2.0f;
    const float s = vs;
    const float1 o(s);
    const float3 v(1.0f, 2.0f, 3.0f);
    const bool3 b(true, false, true);
    static_assert(std::is_same_v<decltype(normalize(s)), float1>);
    static_assert(std::is_same_v<decltype(reflect(s, s)), float1>);
    static_assert(std::is_same_v<decltype(refract(s, s, s)), float1>);
    static_assert(std::is_same_v<decltype(faceforward(s, s, s)), float1>);
    static_assert(std::is_same_v<decltype(length(s)), float> && std::is_same_v<decltype(distance(s, s)), float>);
    static_assert(std::is_same_v<decltype(normalize(o)), float1>);
    static_assert(std::is_same_v<decltype(reflect(o, s)), float1>);
    static_assert(std::is_same_v<decltype(refract(o, o, s)), float1>);
    static_assert(std::is_same_v<decltype(o + o), float1> && std::is_same_v<decltype(o + v), float3>);
    CHECK(float(normalize(s)) == -1.0f && float(reflect(s, 1.0f)) == 2.0f && float(faceforward(s, 1.0f, 1.0f)) == 2.0f);
    CHECK(float(normalize(o)) == -1.0f);
    static_assert(std::is_same_v<decltype(select(b, 1.0, 0.0)), float3>);
    static_assert(std::is_same_v<decltype(select(true, 1.0, 0.0)), float>);
    static_assert(std::is_same_v<decltype(select(b, v, 0.0)), float3>);
    static_assert(std::is_same_v<decltype(select(b, double3(1.0, 2.0, 3.0), 1.0)), double3>);
    CHECK(all(select(b, 1.0, 0.0) == float3(1.0f, 0.0f, 1.0f)));
    // an output argument takes a variable, a component or a swizzle, not a temporary
    static_assert(ModfInto<float3, float3&> && ModfInto<float, float&>);
    static_assert(ModfInto<float3, decltype((std::declval<float3&>().zyx))> &&
                  ModfInto<float, decltype((std::declval<float3&>().y))>);
    static_assert(!ModfInto<float3, decltype((v.zyx))>);  // of a const vector
    static_assert(!ModfInto<float3, float3> && !ModfInto<float, float>);
}

// Division and remainder at the ends, vector and scalar divisors that the
// compiler does not know, and the conversions and selections of the wide types
void test_wide_and_division() {
    using namespace shader_math::hlsl;
    const int big = std::numeric_limits<int>::max(), small = std::numeric_limits<int>::min();
    volatile int vd[4] = {0, -1, 7, small};
    const int4 d(vd[0], vd[1], vd[2], vd[3]);
    const int4 a(7, small, -50, small);
    const int4 q = a / d, r = a % d;
    CHECK(q.x == -1 && q.y == small && q.z == -7 && q.w == 1);
    CHECK(r.x == -1 && r.y == 0 && r.z == -1 && r.w == 0);
    const int4 a2(big, big, small + 1, -1);
    const int4 q2 = a2 / d, r2 = a2 % d;
    CHECK(q2.y == -big && q2.z == (small + 1) / 7 && q2.w == 0);
    CHECK(r2.y == 0 && r2.z == (small + 1) % 7 && r2.w == -1);
    const uint4 ua(0xFFFFFFFFu, 0x80000000u, 7u, 0xFFFFFFFEu);
    const uint4 ud = uint4(d);  // 0, 0xFFFFFFFF, 7, 0x80000000
    const uint4 uq = ua / ud, ur = ua % ud;
    CHECK(uq.x == 0xFFFFFFFFu && uq.y == 0u && uq.z == 1u && uq.w == 1u);
    CHECK(ur.x == 0xFFFFFFFFu && ur.y == 0x80000000u && ur.z == 0u && ur.w == 0x7FFFFFFEu);
    const uint4 uq2 = uint4(0xFFFFFFFFu, 0xFFFFFFFFu, 0x80000001u, 3u) / uint4(1u, 2u, 3u, static_cast<unsigned>(vd[2]));
    CHECK(uq2.x == 0xFFFFFFFFu && uq2.y == 0x7FFFFFFFu && uq2.z == 0x2AAAAAABu && uq2.w == 0u);
    const int3 q3 = int3(100, -100, small) / int3(vd[2], vd[2], vd[1]);  // the fourth lane holds anything
    CHECK(q3.x == 14 && q3.y == -14 && q3.z == small);

    // double to int, and to 64 bits: NaN is 0, and what does not fit takes the nearest end
    volatile double in[4] = {3e9, -3e9, std::numeric_limits<double>::quiet_NaN(), -7.9};
    const double4 dv(in[0], in[1], in[2], in[3]);
    const int4 di = int4(dv);
    CHECK(di.x == big && di.y == small && di.z == 0 && di.w == -7);
    const int64_t4 dl = int64_t4(double4(1e19, -1e19, in[2], -7.9));
    CHECK(std::int64_t(dl.x) == std::numeric_limits<std::int64_t>::max() &&
          std::int64_t(dl.y) == std::numeric_limits<std::int64_t>::min() && std::int64_t(dl.z) == 0 &&
          std::int64_t(dl.w) == -7);
    // select and mad on doubles and 64-bit integers
    const double4 x(1.5, -2.5, 3.5, 4.5), y(10.0, 20.0, 30.0, 40.0);
    const double4 sd = select(x > double4(0.0, 0.0, 4.0, 0.0), x, y);
    CHECK(all(sd == double4(1.5, 20.0, 30.0, 4.5)));
    const double4 md = mad(x, x, y);
    CHECK(all(md == double4(12.25, 26.25, 42.25, 60.25)));
    const int64_t4 p(1, -2, 3, -4), k(10, 20, 30, 40);
    const int64_t4 sl = select(p > int64_t4(0, 0, 0, 0), p, k);
    CHECK(std::int64_t(sl.x) == 1 && std::int64_t(sl.y) == 20 && std::int64_t(sl.z) == 3 && std::int64_t(sl.w) == 40);
    // shifts by a count per lane, taken modulo 32
    volatile int sh[4] = {1, 33, -1, 31};
    const int4 n(sh[0], sh[1], sh[2], sh[3]);
    const int4 l = int4(5, 5, -8, 1) << n, rs = int4(5, 5, -8, 1) >> n;
    CHECK(l.x == 10 && l.y == 10 && l.z == 0 && l.w == small);
    CHECK(rs.x == 2 && rs.y == 2 && rs.z == -1 && rs.w == 0);
    const uint4 us = uint4(0x80000000u, 5u, 8u, 0xFFFFFFFFu) >> uint4(n);
    CHECK(us.x == 0x40000000u && us.y == 2u && us.z == 0u && us.w == 1u);
}

// A vector next to its own negation. gcc folds x == (x ^ sign bit) to true,
// but only where the negation is used once: one comparison in each function,
// called through a pointer that the compiler does not know.
template <class V>
auto equals_negated(const V& v) { return v == -v; }
template <class V>
auto differs_from_negated(const V& v) { return v != -v; }
template <class V>
int equal_to_negated(const V& v) {
    auto* volatile eq = &equals_negated<V>;
    auto* volatile ne = &differs_from_negated<V>;
    int m = 0;
    for (int i = 0; i < V::size_v; ++i) m |= (bool(eq(v)[i]) ? 1 : 0) << i | (bool(ne(v)[i]) ? 1 : 0) << (i + 4);
    return m;
}
void test_negated() {
    using namespace shader_math::hlsl;
    volatile float in[4] = {1.25f, -2.5f, 0.0f, 3.0f};
    const float4 f(in[0], in[1], in[2], in[3]);
    CHECK(equal_to_negated(f) == 0xB4);  // only the zero equals its negation
    CHECK(equal_to_negated(float3(f.xyz)) == 0x34);
    CHECK(equal_to_negated(double4(f)) == 0xB4);
    CHECK(equal_to_negated(int4(f)) == 0xB4);
    CHECK(equal_to_negated(int16_t4(f)) == 0xB4);
#if defined(SHADER_MATH_HAS_HALF)
    CHECK(equal_to_negated(half4(f)) == 0xB4);
#endif
    const shader_math::glsl::vec3 g(in[0], in[1], in[3]);
    auto* volatile eq = &equals_negated<shader_math::glsl::vec3>;
    CHECK(!eq(g));
}

// 16-bit integers at the ends of their range
void test_int16_ends() {
    using namespace shader_math::hlsl;
    volatile int va[4] = {-32768, 32767, 7, -7}, vb[4] = {-1, 0, -2, -32768};
    const int4 a4(va[0], va[1], va[2], va[3]), b4(vb[0], vb[1], vb[2], vb[3]);
    const int16_t4 a = int16_t4(a4), b = int16_t4(b4);
    const uint16_t4 ua = uint16_t4(a), ub = uint16_t4(b);
    const auto is = [](const auto& v, int x, int y, int z, int w) {
        const bool ok = int(v[0]) == x && int(v[1]) == y && int(v[2]) == z && int(v[3]) == w;
        if (!ok)
            std::printf("  got %d %d %d %d, expected %d %d %d %d\n", int(v[0]), int(v[1]), int(v[2]), int(v[3]), x, y, z, w);
        return ok;
    };
    CHECK(is(a / b, -32768, -1, -3, 0) && is(a % b, 0, -1, 1, -7));
    CHECK(is(ua / ub, 0, 65535, 0, 1) && is(ua % ub, 32768, 65535, 7, 32761));
    CHECK(is(a + b, 32767, 32767, 5, 32761) && is(a - b, -32767, 32767, 9, 32761));
    CHECK(is(a * b, -32768, 0, -14, -32768));
    CHECK(is(min(a, b), -32768, 0, -2, -32768));
    CHECK(is(max(a, b), -1, 32767, 7, -7));
    CHECK(is(min(ua, ub), 32768, 0, 7, 32768) && is(max(ua, ub), 65535, 32767, 65534, 65529));
    CHECK(is(abs(a), -32768, 32767, 7, 7) && is(-a, -32768, -32767, -7, 7) && is(~a, 32767, -32768, -8, 6));
    CHECK(is(a < b, 1, 0, 0, 0) && is(ua < ub, 1, 0, 1, 0) && is(a >= b, 0, 1, 1, 1) && is(ua <= ub, 1, 0, 1, 0));
    CHECK(is(select(a < b, a, b), -32768, 0, -2, -32768));
}

void test_glsl_scalars() {
    using namespace shader_math::glsl;
    // integer literals with a 16-bit suffix: more digits than any integer holds are none
    using namespace shader_math::glsl::int16_literals;
    CHECK(40000us == std::uint16_t(40000) && 7s == std::int16_t(7));
    static_assert(shader_math::detail::literal<'6', '5', '5', '3', '5'>::is_uint16);
    static_assert(!shader_math::detail::literal<'6', '5', '5', '3', '6'>::is_uint16);
    static_assert(!shader_math::detail::literal<'1', '8', '4', '4', '6', '7', '4', '4', '0', '7', '3', '7', '0', '9',
                                                '5', '5', '1', '6', '1', '7'>::is_uint16);  // 2^64 + 1
    static_assert(!shader_math::detail::literal<'0', 'x', '1', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0',
                                                '0', '0', '0', '0', '0', '0', '1'>::is_uint16);
    // an out argument that is also an input
    uvec3 x(5u, 0u, 7u);
    const uvec3 y(3u, 1u, 7u);
    const uvec3 diff = usubBorrow(x, y, x);
    CHECK(all(equal(diff, uvec3(2u, 0xFFFFFFFFu, 0u))) && all(equal(x, uvec3(0u, 1u, 0u))));
    uvec3 p(5u, 0u, 7u), q(3u, 1u, 7u);
    const uvec3 diff2 = usubBorrow(p, q, q);
    CHECK(all(equal(diff2, uvec3(2u, 0xFFFFFFFFu, 0u))) && all(equal(q, uvec3(0u, 1u, 0u))));

    // 16-bit components compute like the vectors do
    volatile int vz = 0;
    const u16vec2 big(std::uint16_t(65535), std::uint16_t(65535));
    const i16vec2 w(std::int16_t(5), std::int16_t(vz));
    CHECK((big.x * big.y) == (big * big).x);
    CHECK((w.x / w.y) == (w / w.yx).x);
    CHECK((w.x % w.y) == (w % w.yx).x);
    CHECK((w.x * w.x) == std::int16_t(25) && (w.x / w.x) == std::int16_t(1));

    // two plain numbers convert to float
    volatile int vi = 1;
    const int i = vi;
    CHECK_NEAR(shader_math::glsl::atan(1, 1), 0.7853982f);
    CHECK_NEAR(shader_math::glsl::atan(i, 2.0), 0.4636476f);
    CHECK_NEAR(shader_math::glsl::atan(i, i), 0.7853982f);
    CHECK_NEAR(shader_math::glsl::atan(0.5, 0.5), 0.7853982f);
    CHECK_NEAR(shader_math::glsl::atan(1.0f, 1), 0.7853982f);
    CHECK_NEAR(shader_math::glsl::pow(2, 10), 1024.0f);
    CHECK_NEAR(shader_math::glsl::pow(1.5, 2u), 2.25f);
    static_assert(std::is_same_v<decltype(shader_math::glsl::atan(1, 1)), float>);
    static_assert(std::is_same_v<decltype(shader_math::glsl::pow(2, 10)), float>);
}

// HLSL's other spelling of the bool vectors
template <class T, int N>
hlsl::vector<T, N> same_vector(hlsl::vector<T, N> v) {
    return v;
}
void test_vector_of_bool() {
    using namespace shader_math::hlsl;
    static_assert(std::is_same_v<vector<bool, 2>, bool2> && std::is_same_v<vector<bool, 3>, bool3> &&
                  std::is_same_v<vector<bool, 4>, bool4>);
    static_assert(sizeof(bool3) == sizeof(float3));
    const vector<bool, 3> b(true, false, true);
    static_assert(std::is_same_v<decltype(same_vector(b)), bool3>);
    CHECK(all(same_vector(b) == b) && all(same_vector<bool, 3>(b) == b) && any(b) && !all(b));
    const float3 f = b;
    CHECK(all(f == float3(1.0f, 0.0f, 1.0f)));
    const vector<bool, 2> cut = b;
    CHECK(cut.x && !cut.y && b.z);
    CHECK(all(select(b, int3(1, 2, 3), int3(4, 5, 6)) == int3(1, 5, 3)));
    // a bool counts as an int
    static_assert(std::is_same_v<decltype(b + b), int3>);
    CHECK(all(b + b == int3(2, 0, 2)));
}

// float -> int saturates for constants too, and a rounded constant stays what it is
void test_constant_conversions() {
    using namespace shader_math::hlsl;
    CHECK(all(int4(float4(3e9f, 1e30f, -3e9f, -1e30f)) == int4(INT_MAX, INT_MAX, INT_MIN, INT_MIN)));
    CHECK(all(int4(float4(3e9f)) == int4(INT_MAX)) && all(int4(float4(1e10f)) == int4(INT_MAX)));
    CHECK(all(int4(float4(2147483648.0f)) == int4(INT_MAX)));
    CHECK(all(int4(float4(-2147483648.0f)) == int4(INT_MIN)));
    CHECK(all(uint4(float4(3e9f)) == uint4(3000000000u)));
    CHECK(all(uint4(float4(1e10f)) == uint4(0xFFFFFFFFu)));
    CHECK(all(floor(float4(1e30f)) == float4(1e30f)) && all(abs(trunc(float4(-1e30f))) == float4(1e30f)));
#if defined(SHADER_MATH_HAS_HALF)
    CHECK(all(isinf(half4(floor(float4(1e30f))))) && all(isinf(half4(ceil(float4(1e30f))))) &&
          all(isinf(half4(trunc(float4(1e30f))))) && all(isinf(half4(round(float4(1e30f))))));
#endif
}

// 64-bit integers from and to floating point, against one lane at a time
template <class T>
void check_wide_conversions() {
    using namespace shader_math::hlsl;
    using V = vector<T, 4>;
    constexpr double top = std::is_signed_v<T> ? 9223372036854775808.0 : 18446744073709551616.0;
    constexpr T hi = std::numeric_limits<T>::max(), lo = std::numeric_limits<T>::min();
    int wrong = 0;
    std::uint64_t x = 88172645463325252u;
    for (int i = 0; i < 4000; ++i) {
        T v[4];
        double d[4];
        for (int k = 0; k < 4; ++k) {
            x ^= x << 13;
            x ^= x >> 7;
            x ^= x << 17;
            std::uint64_t u = x >> (x >> 58);
            if (i % 3 == 0) u &= ~std::uint64_t(0xFFF);  // near a tie between two floats
            u += static_cast<std::uint64_t>(i % 5) - 2u;
            v[k] = static_cast<T>(u);
            d[k] = std::ldexp(static_cast<double>(static_cast<std::int64_t>(x)), i % 40 - 32);
        }
        if (i < 8) {
            constexpr double inf = std::numeric_limits<double>::infinity();
            const double edge[] = {top, -top, std::nextafter(top, 0.0), -0.0, inf, -inf,
                                   std::numeric_limits<double>::quiet_NaN(), top / 2};
            d[i % 4] = edge[i];
        }
        const V a(v[0], v[1], v[2], v[3]), shifted = a << V(T(3)), from = V(double4(d[0], d[1], d[2], d[3]));
        const float4 f = float4(a), f2 = float4(shifted), f3 = float4(a * a);
        const double4 g = double4(a);
        for (int k = 0; k < 4; ++k) {
            const std::uint64_t u = static_cast<std::uint64_t>(v[k]);
            volatile T one = v[k], two = static_cast<T>(u << 3), square = static_cast<T>(u * u);
            volatile double e = d[k];
            const T cut = !(e == e) ? T(0) : e >= top ? hi : e <= static_cast<double>(lo) ? lo : static_cast<T>(e);
            wrong += float(f[k]) != static_cast<float>(one) || float(f2[k]) != static_cast<float>(two) ||
                     float(f3[k]) != static_cast<float>(square) ||
                     double(g[k]) != static_cast<double>(one) || T(from[k]) != cut;
        }
    }
    CHECK(wrong == 0);
}

// Differences found by comparing random calls with DXC and glslang
template <class X, class Y>
concept can_max = requires(X x, Y y) { shader_math::glsl::max(x, y); };
template <class X, class S>
concept can_mix = requires(X x, S s) { shader_math::glsl::mix(x, x, s); };
// Functions overloaded for the width of a vector, called with swizzles: HLSL
// cuts a wider vector short, but not to choose between two functions
int width(shader_math::hlsl::float2) { return 2; }
int width(shader_math::hlsl::float3) { return 3; }
int width(shader_math::hlsl::float4) { return 4; }
int bool_width(shader_math::hlsl::bool2) { return 2; }
int bool_width(shader_math::hlsl::bool3) { return 3; }
template <class V, class S>
concept takes_implicitly = std::is_convertible_v<const S&, V>;

// gcc takes `switch` on a component only without conversions that are templates
int switch_component(hlsl::uint3 u, glsl::ivec2 i) {
    int r = 0;
    switch (u.x) {
        case 0u: r = 1; break;
        case 3u: r = 2; break;
        default: r = 3;
    }
    switch (i.y) {
        case -1: return r + 10;
        default: return r + 20;
    }
}

// the same for m._11, which binds to a reference as v.x does
int switch_element(hlsl::int2x2 m) {
    switch (m._m01) {
        case 2: return 1;
        default: return 0;
    }
}
template <class T>
void twice(T& a) {
    a = static_cast<T>(a * T(2));
}

void test_matrix_elements() {
    using namespace shader_math::hlsl;
    int2x2 i(1, 2, 3, 4);
    CHECK(switch_element(i) == 1);
    twice<int>(i._m01);
    CHECK(switch_element(i) == 0 && i[0][1] == 4 && i[0][0] == 1 && i[1][0] == 3);
    float3x3 m(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    twice<float>(m._22);
    twice<float>(m._m20);
    CHECK(m[1][1] == 10.0f && m[2][0] == 14.0f && m[1][0] == 4.0f && m[2][1] == 8.0f);
    double2x2 d(1.0, 2.0, 3.0, 4.0);
    twice<double>(d._21);
    CHECK(d[1][0] == 6.0);
    sincos(0.0f, m._m00, m._m01);
    CHECK(m[0][0] == 0.0f && m[0][1] == 1.0f);
    // the value converts as before
    const float f = i._m00;
    const bool c = f == 1.0f;
    CHECK((c ? m._m01 : 0.5) == 1.0 && int(m._m02) == 3 && i._m11 * 0.5f == 2.0f);
    static_assert(!std::is_convertible_v<decltype((m._m00)), int> && !std::is_convertible_v<const decltype(m._m00)&, float&>);
}

void test_cut_swizzles() {
    CHECK(switch_component(hlsl::uint3(3u, 0u, 1u), glsl::ivec2(3, -1)) == 12);
    CHECK(switch_component(hlsl::uint3(1u, 3u, 0u), glsl::ivec2(-1, 0)) == 23);
    using namespace shader_math::hlsl;
    float4 v(1.0f, 2.0f, 0.0f, 4.0f);
    const int4 i(5, 6, 7, 8);
    const bool4 b(true, false, true, true);
    CHECK(width(v.xy) == 2 && width(v.zyx) == 3 && width(v.wzyx) == 4 && width(v) == 4);
    CHECK(width(i.xy) == 2 && width(i.xyz) == 3 && width(b.xyz) == 3);
    CHECK(bool_width(b.xy) == 2 && bool_width(b.xyz) == 3 && bool_width(v.xyz) == 3 && bool_width(i.xy) == 2);

    static_assert(takes_implicitly<float2, float3> && takes_implicitly<float3, decltype(i.xyz)>);
    static_assert(!takes_implicitly<float2, decltype(v.xyz)> && !takes_implicitly<bool2, decltype(b.xyz)>);
    // casts and assignments cut
    float2 a(v.zyx);
    CHECK(all(a == float2(0.0f, 2.0f)));
    a = v.wzy;
    CHECK(all(a == float2(4.0f, 0.0f)));
    a = i.xyz;
    CHECK(all(a == float2(5.0f, 6.0f)));
    a = b.yzw;
    CHECK(all(a == float2(0.0f, 1.0f)));
    a += v.wzy;
    CHECK(all(a == float2(4.0f, 1.0f)));
    int2 k(v.wzy);
    k = v.yxz;
    CHECK(all(k == int2(2, 1)));
    bool2 c(v.zyx);
    c = b.yzw;
    CHECK(all(c == bool2(false, true)));
    c = v.yzw;
    CHECK(all(c == bool2(true, false)));
    v.xy = v.wzy;
    CHECK(all(v == float4(4.0f, 0.0f, 0.0f, 4.0f)));
    bool4 d = b;
    d.zw = d.yxz;
    CHECK(all(d == bool4(true, false, false, true)));
}

void test_random_calls() {
    {
        using namespace shader_math::hlsl;
        // a bool component from the first component of a vector or matrix
        bool4 b(false, true, false, true);
        const float3 v(2.0f, 0.0f, 0.0f), w(0.0f, 1.0f, 1.0f);
        b.x = v;
        b.y = w;
        CHECK(all(b == bool4(true, false, false, true)));
        b.z = v.xy;
        b.w = bool2(false, true);
        CHECK(all(b == bool4(true, false, true, false)));
        b[1] = int3(4, 0, 0);
        b[0] = float2x2(0.0f, 1.0f, 1.0f, 1.0f);
        CHECK(all(b == bool4(false, true, true, false)));
        bool2x2 m(false, false, false, false);
        m[1].x = v;
        m[0][1] = v;
        m._m11 = v;
        CHECK(!m._m00 && m._m01 && m._m10 && m._m11);
    }
    {
        using namespace shader_math::glsl;
        // bvec from a list that ends in a matrix, cut short
        const mat2 m(0.0f, 2.0f, 0.0f, 3.0f);
        CHECK(bvec4(1.0f, m) == bvec4(true, false, true, false));
        CHECK(bvec3(bvec2(false, true), m) == bvec3(false, true, false));
        CHECK(bvec2(0, m) == bvec2(false, false));

        // a 64-bit integer next to a float: double, as with vectors
        const vec2 v(0.5f, 3.0f);
        const float f = 0.5f;
        const std::int64_t l = 16777217;  // not a float
        const i64vec2 lv(l);
        CHECK(max(v.x, l) == 16777217.0);
        CHECK(max(f, l) == 16777217.0);
        CHECK(max(lv.x, f) == 16777217.0);
        CHECK(clamp(l, v.x, v.y) == 3.0);
        CHECK(mod(l, 2.0f) == 1.0);
        CHECK(mix(f, l, true) == 16777217.0);
        static_assert(std::is_same_v<decltype(max(v.x, l)), double>);
        static_assert(std::is_same_v<decltype(max(lv.x, l)), std::int64_t>);

        // only a bool selects; the interpolating mix takes the others
        const ivec2 i(4, 8);
        CHECK(mix(i.x, i.y, 0.5f) == 6.0f);
        CHECK(mix(i.x, i.y, true) == 8);
        CHECK(mix(v.x, v.y, bvec2(false, true).x) == 0.5f);
        CHECK(mix(f, 2.0f, bvec2(false, true).y) == 2.0f);
        CHECK(mix(true, false, true) == false);
#if defined(SHADER_MATH_HAS_HALF)
        // half converts to bool in C++; glslang computes these in double (see half_ambiguous_v)
        using half = shader_math::hlsl::half;
        static_assert(!can_mix<int, half> && can_mix<half, half> && can_mix<half, bool>);
        static_assert(!can_max<half, float>);
        // f += h.x
        const f16vec2 h(half(0.5f), half(4.0f));
        float a = 1.0f;
        a += h.x;
        a *= h.y;
        CHECK(a == 6.0f);
        a -= h.x;
        a /= h.x;
        CHECK(a == 11.0f);
        double d = 1.0;
        d += h.x;
        CHECK(d == 1.5);
        vec2 e(1.0f, 2.0f);
        e[1] *= h.y;
        CHECK(e.y == 8.0f);
#endif
    }
}

}  // namespace

void test_edge_cases() {
    test_random_calls();
    test_cut_swizzles();
    test_matrix_elements();
    test_vector_of_bool();
    test_constant_conversions();
    check_wide_conversions<std::int64_t>();
    check_wide_conversions<std::uint64_t>();
    test_negated();
    test_int16_ends();
    test_hlsl_types();
    test_wide_and_division();
    test_det_inverse();
    test_hlsl_components();
    test_glsl_scalars();
    test_min_max();
    test_pow_two();
    test_cross_self();
    test_fused();
    test_int_components();
    test_bool_alias();
}
