// Results that have to be the same on every backend at the edges: the two
// zeros and a NaN in min / max, the exponent 2 of pow, cross of a
// vector with itself, one rounding in a*b + c, integer components at the ends
// of their range, and components assigned from the vector they are part of.
#include <cmath>
#include <cstdint>
#include <cstring>
#include <limits>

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
        // the number of components of a swizzle
        const vec4 v(1.0f, 2.0f, 3.0f, 4.0f);
        static_assert(v.xy.length() == 2 && v.zyx.length() == 3 && v.xxyy.length() == 4);
        CHECK(v.xy.length() + v.bgr.length() == 5);
    }
}

void test_glsl_scalars() {
    using namespace shader_math::glsl;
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

}  // namespace

void test_edge_cases() {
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
