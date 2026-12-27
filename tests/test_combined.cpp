// Values of functions and operators whose arguments differ in type or shape:
// the common type each language picks, components used as scalars, bool
// matrices, and the packed-byte functions. What must not compile is in
// tests/conformance; most values are compared with DXC / glslang by
// tests/values, which cannot run the 64-bit adds and matrix comparisons.
#include <type_traits>

#include <shader_math/shader_math.hpp>

#include "framework.hpp"

template <class T, class V>
static constexpr bool is(const V&) {
    return std::is_same_v<T, V>;
}

static void test_hlsl_common_type() {
    using namespace shader_math::hlsl;
    const float3 a(1.5f, -2.0f, 3.0f);
    const int3 i(2, -3, 1);
    const uint3 u(1u, 2u, 3u);
    const double3 d(0.5, 4.0, -1.0);
    const float3x3 m = {1, 2, 3, 4, 5, 6, 7, 8, 9};

    CHECK(is<float3>(max(a, i)) && all(max(a, i) == float3(2.0f, -2.0f, 3.0f)));
    CHECK(is<uint3>(max(i, u)));
    CHECK(is<double3>(max(a, d)) && all(max(a, d) == double3(1.5, 4.0, 3.0)));
    CHECK(is<float3>(lerp(a, d, 0.5f)) && all(lerp(a, d, 0.5f) == float3(1.0f, 1.0f, 1.0f)));
    CHECK(is<float3>(mad(i, a, 1)) && all(mad(i, a, 1) == float3(4.0f, 7.0f, 4.0f)));
    CHECK(is<int3>(sign(u)) && all(sign(u) == int3(1, 1, 1)));
    CHECK_EQF(sqrt(4), 2.0f);
    CHECK_EQF(max(a.x, i.x), 2.0f);
    CHECK_EQF(max(m[1][2], i[0]), 6.0f);
    CHECK_EQF(distance(a, 1.5f), std::sqrt(12.25f + 2.25f));
    CHECK(all(mul(mad(m, 2.0f, m), float3(1.0f, 0.0f, 0.0f)) == float3(3.0f, 12.0f, 21.0f)));

    // shapes with as many components
    const float1x3 row = a;
    const float3x1 col = a;
    CHECK_EQF(row[0][2], 3.0f);
    CHECK_EQF(col[1][0], -2.0f);
    const float2x3 m23 = {1, 2, 3, 4, 5, 6};
    const float3x2 m32 = float3x2(m23);
    CHECK_EQF(m32[1][0], 3.0f);
    CHECK_EQF(m32[2][1], 6.0f);
}

static void test_bool_matrix() {
    using namespace shader_math::hlsl;
    const float3x3 m = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    bool3x3 b = m < 5.0f;
    CHECK(b._m00 && b._m10 && !b._m11 && !b._33);
    b._12 = false;
    b._m22 = true;
    CHECK(b[0][0] && !b[0][1] && b[0][2] && b[2][2] && !b[2][1]);
    const bool2x2 c = bool2x2(true, false, b._m22, b._12);
    CHECK(c[0][0] && !c[0][1] && c[1][0] && !c[1][1]);
    bool3x1 v = float3x1(float3(1.0f, 2.0f, 3.0f)) < 2.0f;
    CHECK(v._m00 && !v._m10 && !v._m20);
    v._m20 = true;
    CHECK(v._m00 && !v._m10 && v._m20);
    const float3x3 s = select(b, 0.0f, m);
    CHECK_EQF(s[0][0], 0.0f);
    CHECK_EQF(s[0][1], 2.0f);
    CHECK_EQF(s[2][2], 0.0f);
}

static void test_components_hlsl() {
    using namespace shader_math::hlsl;
    // % and %= between a scalar and a component
    float s = 7.5f;
    const int4 i(2, 3, 4, 5);
    const float4 f = 2.0f;
    CHECK_EQF(s % i.x, 1.5f);
    CHECK_EQF(1.5f % f.x, 1.5f);
    s %= i.y;
    CHECK_EQF(s, 1.5f);
    // component lists with one-row and one-column matrices
    const float1x3 row = float3(1.0f, 0.0f, 3.0f);
    const float3x1 col = float3(1.0f, 0.0f, 3.0f);
    CHECK(all(int16_t4(row, 5) == int16_t4(int4(1, 0, 3, 5))));
    CHECK(all(float4(2, col) == float4(2.0f, 1.0f, 0.0f, 3.0f)));
    const bool4 b = bool4(2u, row);
    CHECK(b[0] && b[1] && !b[2] && b[3]);
    // bool components: |= and the like work on 0 and 1, one bool fills a swizzle
    bool4 c = true;
    c[1] &= 2;
    c[2] ^= true;
    c[3] |= 0;
    CHECK(c[0] && !c[1] && !c[2] && c[3]);
    c.xw = c.z;
    CHECK(!c[0] && !c[3]);
    bool3x3 m = false;
    m[1][2] |= 1;
    c.zy = m[1][2];
    const bool3 t = m[1][2];
    CHECK(c[1] && c[2] && all(t));
}

static void test_packed_bytes() {
    using namespace shader_math::hlsl;
    CHECK(pack_u8(uint4(1u, 2u, 0x1FFu, 4u)) == 0x04FF0201u);
    CHECK(pack_s8(int4(-1, 2, -128, 4)) == 0x048002FFu);
    CHECK(pack_u8(float4(1.9f, -1.0f, 2.0f, 3.0f)) == 0x0302FF01u);
    CHECK(pack_clamp_u8(int4(-5, 300, 7, 255)) == 0xFF07FF00u);
    CHECK(pack_clamp_s8(int4(-500, 300, 7, -1)) == 0xFF077F80u);
    CHECK(all(unpack_u8u32(0x80FF0201u) == uint4(1u, 2u, 255u, 128u)));
    CHECK(all(unpack_s8s32(0x80FF0201u) == int4(1, 2, -1, -128)));
    CHECK(all(unpack_u8u16(0x80FF0201u) == uint16_t4(uint4(1u, 2u, 255u, 128u))));
    CHECK(all(unpack_s8s16(0x80FF0201u) == int16_t4(int4(1, 2, -1, -128))));
    CHECK(dot4add_u8packed(0x04030201u, 0xFF020202u, 5u) == 5u + 12u + 4u * 255u);
    CHECK(dot4add_i8packed(0x04030201u, 0xFF020202u, 5) == 5 + 12 - 4);
    CHECK(all(D3DCOLORtoUBYTE4(float4(0.0f, 1.0f, 0.5f, 0.2f)) == int4(127, 255, 0, 51)));

    // Microsoft's reference: the bytes of src from byte 0, 1, 2 and 3 on;
    // zero bytes of ref do not count
    CHECK(all(msad4(0x00000001u, uint2(0x04030201u, 0x08070605u), uint4(0u, 10u, 0u, 0u)) == uint4(0u, 11u, 2u, 3u)));
    CHECK(all(msad4(0x01010101u, uint2(0x04030201u, 0x08070605u), 0u) == uint4(6u, 10u, 14u, 18u)));

    CHECK(all(AddUint64(uint2(0xFFFFFFFFu, 1u), uint2(1u, 2u)) == uint2(0u, 4u)));
    CHECK(all(AddUint64(uint4(1u, 1u, 0xFFFFFFFFu, 0xFFFFFFFFu), uint4(2u, 2u, 2u, 0u)) == uint4(3u, 3u, 1u, 0u)));
#if defined(SHADER_MATH_HAS_HALF)
    CHECK_EQF(dot2add(half2(1.5f, 2.0f), half2(2.0f, -1.0f), 0.5f), 1.5f);
#endif
}

static void test_glsl_common_type() {
    using namespace shader_math::glsl;
    const vec3 a(1.5f, -2.0f, 3.0f);
    const ivec3 i(2, -3, 1);
    const i64vec3 l(2, -3, 1);
    const i16vec3 s(int16_t(1), int16_t(2), int16_t(3));

    CHECK(is<vec3>(max(a, i)) && max(a, i) == vec3(2.0f, -2.0f, 3.0f));
    CHECK(is<dvec3>(max(a, l)) && max(a, l) == dvec3(2.0, -2.0, 3.0));
    CHECK(is<i64vec3>(max(i, l)) && is<ivec3>(max(s, i)));
    CHECK(is<dvec3>(clamp(a, l.x, l.x)) && clamp(a, l.y, l.x) == dvec3(1.5, -2.0, 2.0));
    CHECK(is<dvec3>(sqrt(i64vec3(4, 9, 16))) && sqrt(i64vec3(4, 9, 16)) == dvec3(2.0, 3.0, 4.0));
    CHECK(is<ivec3>(abs(u16vec3(uint16_t(1), uint16_t(2), uint16_t(65535)))));
    CHECK(abs(u16vec3(uint16_t(1), uint16_t(2), uint16_t(65535))) == ivec3(1, 2, 65535));
    CHECK(lessThan(l, l) == bvec3(false));
    CHECK(lessThan(a, l) == bvec3(true, false, false));
    CHECK(mix(l, a, bvec3(true, false, true)) == dvec3(1.5, -3.0, 3.0));
    CHECK_EQF(max(a.x, i.x), 2.0f);
    CHECK_EQF(round(a.y), -2.0f);

    // outputs into other types, swizzles and components
    vec3 fe;
    CHECK(frexp(a, fe) == vec3(0.75f, -0.5f, 0.75f) && fe == vec3(1.0f, 2.0f, 2.0f));
    ivec3 e(0);
    CHECK_EQF(frexp(a.x, e.y), 0.75f);
    CHECK(e == ivec3(0, 1, 0));
    vec4 q(9.0f);
    CHECK(modf(a, q.zyx) == vec3(0.5f, 0.0f, 0.0f) && q == vec4(3.0f, -2.0f, 1.0f, 9.0f));
    CHECK_EQF(modf(a.x, q.w), 0.5f);
    CHECK_EQF(float(q.w), 1.0f);

    CHECK(pack32(i16vec2(int16_t(1), int16_t(-1))) == static_cast<int>(0xFFFF0001u));
    CHECK(pack64(ivec2(1, -1)) == static_cast<int64_t>(0xFFFFFFFF00000001ull));
    CHECK(unpack32(static_cast<int64_t>(0xFFFFFFFF00000001ull)) == ivec2(1, -1));
#if defined(SHADER_MATH_HAS_HALF)
    const f16vec3 h(0.5f, 1.5f, 2.5f);
    CHECK(is<dvec3>(max(h, i)) && max(h, i) == dvec3(2.0, 1.5, 2.5));
    CHECK(is<f16vec3>(max(h, s)) && max(h, s) == f16vec3(1.0f, 2.0f, 3.0f));
    CHECK(halfBitsToInt16(h.xy) == i16vec2(int16_t(0x3800), int16_t(0x3E00)));
    CHECK(int16BitsToHalf(halfBitsToInt16(h.xy)) == h.xy);
#endif
}

void test_combined() {
    test_hlsl_common_type();
    test_bool_matrix();
    test_components_hlsl();
    test_packed_bytes();
    test_glsl_common_type();
}
