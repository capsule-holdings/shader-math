// Values of functions and operators whose arguments differ in type or shape:
// the common type each language picks, components used as scalars, bool
// matrices, and the packed-byte functions. What must not compile is in
// tests/conformance; most values are compared with DXC / glslang by
// tests/values, which cannot run the 64-bit adds and matrix comparisons.
#include <chrono>
#include <cstdint>
#include <limits>
#include <string>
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
    // the C++ library may declare these for float and double too
    const float s = 1.5f;
    CHECK(isnormal(s) && isnormal(1.5) && !isnormal(0.0f) && isfinite(s) && isfinite(1.5));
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
    CHECK_EQF(dot2add(half2(1.5f, 2.0f), half2(2.0f, -1.0f), float2(0.5f).x), 1.5f);
#endif
}

// a variable on the left keeps its type: C++ cannot tell a double variable from
// a literal elsewhere, but a literal cannot be assigned to
template <class A, class B>
concept CanRem = requires(A& a, const B& b) { a %= b; };
template <class A, class B>
concept CanAdd = requires(A& a, const B& b) { a += b; };
static void test_compound_hlsl() {
    using namespace shader_math::hlsl;
    const double fine = 1.0 + 1e-12;
    double d = fine;
    d += int3(1, 2, 3);
    CHECK(d == fine + 1.0);
    d = fine;
    d *= float3(2.0f, 1.0f, 1.0f);
    CHECK(d == fine * 2.0);
    double3 v(fine, fine, fine);
    v[1] -= float2x2(1.0f, 2.0f, 3.0f, 4.0f);
    CHECK(v[1] == fine - 1.0);
    static_assert(!CanRem<double, float3> && !CanRem<double, int3> && CanRem<float, float3>);
    static_assert(!CanAdd<bool, float1> && !CanRem<bool, int1>);

    bool3 b(false, true, false);
    b[0] |= int3(2, 0, 0);
    b[1] &= int2x2(2, 1, 1, 1);
    b[2] ^= bool3(true, false, false);
    CHECK(b[0] && !b[1] && b[2]);
    auto e = b[1];
    e |= 4;
    CHECK(b[1]);
    e &= uint2(2u, 1u);
    CHECK(!b[1]);
#if defined(SHADER_MATH_HAS_HALF)
    const half3 h(0.5f, 0.25f, 2.0f);
    d = fine;
    d += h.x;
    CHECK(d == fine + 0.5);
    CHECK(is<half4>(lit(h.x, h.y, h.z)) && is<float4>(lit(h.x, 0.25f, h.z)));
    CHECK(all(lit(h.x, h.y, h.z) == half4(1.0f, 0.5f, 0.0625f, 1.0f)));
#endif
}

template <class X, class Y, class C>
concept CanMix = requires(const X& x, const Y& y, const C& c) { mix(x, y, c); };
// c ? v.xy : v.yx, whose branches are two proxy types
template <class V2, class V3, class V4, class B3>
static void test_conditional_swizzles() {
    const V4 a(1.0f, 2.0f, 3.0f, 4.0f);
    const V2 e(5.0f, 6.0f);
    const B3 b(true, false, true);
    for (int k = 0; k < 2; ++k) {
        const bool c = k == 1;
        V4 d = a;
        d.xy = c ? d.xy : d.yx;
        CHECK_EQF(float(d.x), c ? 1.0f : 2.0f);
        CHECK_EQF(float(d.y), c ? 2.0f : 1.0f);
        // repeated lanes convert only to the same repeats
        const V3 r = c ? a.xxy : a.wzy, r2 = c ? a.wzy : a.xxy;
        CHECK(float(r.x) == (c ? 1.0f : 4.0f) && float(r.y) == (c ? 1.0f : 3.0f) && float(r.z) == 2.0f);
        CHECK(float(r2.x) == (c ? 4.0f : 1.0f) && float(r2.y) == (c ? 3.0f : 1.0f));
        const V2 same = c ? a.xx : a.zz;
        CHECK(float(same.x) == (c ? 1.0f : 3.0f) && float(same.y) == (c ? 1.0f : 3.0f));
        // of vectors of different widths, in an expression, with a vector
        const V2 w = c ? e.yx : a.zw, w2 = c ? a.zw : e.yx;
        CHECK(float(w.x) == (c ? 6.0f : 3.0f) && float(w2.x) == (c ? 3.0f : 6.0f));
        const V2 x = 2.0f * (c ? a.xy : a.zx) + e;
        CHECK(float(x.x) == (c ? 7.0f : 11.0f) && float(x.y) == (c ? 10.0f : 8.0f));
        const V3 v = c ? V3(0.0f, 0.0f, 0.0f) : V3(a.zyx);
        CHECK_EQF(float(v.x), c ? 0.0f : 3.0f);
        const auto q = c ? b.xy : b.yz;
        CHECK(bool(q[0]) == c && bool(q[1]) == !c);
    }
}

// ext::ref: a swizzle or a component for a `T&` parameter (inout / out)
namespace ref_args {
template <class V>
void scale(V& p, float k) {
    p *= k;
    p.x += 1.0f;
}
inline void scale3(shader_math::hlsl::float3& p, float k) { scale(p, k); }
inline void scale3(shader_math::glsl::vec3& p, float k) { scale(p, k); }
inline float add(float& f, int& i) {
    f += 1.0f;
    i += 2;
    return f;
}
inline void frame(shader_math::glsl::vec3& n, shader_math::glsl::vec3& t) {
    n = shader_math::glsl::vec3(1.0f, 2.0f, 3.0f);
    t = n * 2.0f;
}
inline void flip(shader_math::glsl::bvec2& b, bool& c) {
    b = shader_math::glsl::not_(b);
    c = !c;
}
#if defined(SHADER_MATH_HAS_HALF)
inline void half2x(shader_math::hlsl::half2& h) { h = h + h; }
#endif
template <class T>
concept CanRef = requires(T&& t) { shader_math::ext::ref(static_cast<T&&>(t)); };
}  // namespace ref_args

static void test_ref_arguments() {
    namespace hl = shader_math::hlsl;
    namespace gl = shader_math::glsl;
    using namespace ref_args;
    using shader_math::ext::ref;
    hl::float4 a(1.0f, 2.0f, 3.0f, 4.0f);
    scale3(ref(a.xyz), 2.0f);
    CHECK(a.x == 3.0f && a.y == 4.0f && a.z == 6.0f && a.w == 4.0f);
    scale3(ref(a.wzy), 0.5f);
    CHECK(a.x == 3.0f && a.y == 2.0f && a.z == 3.0f && a.w == 3.0f);

    gl::vec4 v(1.0f, 2.0f, 3.0f, 4.0f), w(9.0f);
    gl::ivec2 i(5, 6);
    scale3(ref(v.xyz), 3.0f);
    CHECK(v.x == 4.0f && v.y == 6.0f && v.z == 9.0f && v.w == 4.0f);
    const float r = add(ref(v.w), ref(i.y));
    CHECK(r == 5.0f && v.w == 5.0f && i.x == 5 && i.y == 8);
    frame(ref(v.xyz), ref(w.yzw));
    CHECK(v.x == 1.0f && v.z == 3.0f && v.w == 5.0f);
    CHECK(w.x == 9.0f && w.y == 2.0f && w.w == 6.0f);
    // a variable works too
    gl::vec3 n(0.0f), t(0.0f);
    frame(ref(n), t);
    CHECK(n.y == 2.0f && t.y == 4.0f);

    gl::bvec3 b(true, false, true);
    flip(ref(b.xy), ref(b.z));
    CHECK(!b.x && b.y && !b.z);
#if defined(SHADER_MATH_HAS_HALF)
    hl::half3 h(hl::float3(1.0f, 2.0f, 3.0f));
    half2x(ref(h.zx));
    CHECK(static_cast<float>(h.x) == 2.0f && static_cast<float>(h.y) == 2.0f && static_cast<float>(h.z) == 6.0f);
#endif

    static_assert(CanRef<decltype((a.xy))> && CanRef<decltype((a.x))>);
    // what a shader cannot pass as inout either
    static_assert(!CanRef<const hl::float4&> && !CanRef<hl::float4>);
    static_assert(!CanRef<decltype((a.xxy))>);
}

// glsl::sin(v.x * 2.0): C++ computes the argument in double, GLSL in float.
// Qualified, because an unqualified call finds the C function of the same name.
static void test_glsl_double_arguments() {
    namespace gl = shader_math::glsl;
    const gl::vec2 v(0.25f, 0.5f);
    const double d = v.x * 2.0;
#define CHECK_LITERAL(fn, x) CHECK(is<float>(gl::fn(x)) && gl::fn(x) == gl::fn(static_cast<float>(x)))
    CHECK_LITERAL(radians, d);
    CHECK_LITERAL(degrees, d);
    CHECK_LITERAL(sin, d);
    CHECK_LITERAL(cos, d);
    CHECK_LITERAL(tan, d);
    CHECK_LITERAL(asin, d);
    CHECK_LITERAL(acos, d);
    CHECK_LITERAL(atan, d);
    CHECK_LITERAL(sinh, d);
    CHECK_LITERAL(cosh, d);
    CHECK_LITERAL(tanh, d);
    CHECK_LITERAL(asinh, d);
    CHECK_LITERAL(acosh, d + 1.0);
    CHECK_LITERAL(atanh, d);
    CHECK_LITERAL(exp, d);
    CHECK_LITERAL(exp2, d);
    CHECK_LITERAL(log, d);
    CHECK_LITERAL(log2, d);
#undef CHECK_LITERAL
    // Schlick's approximation
    CHECK(is<float>(gl::pow(1.0 - v.x, 5.0)) && gl::pow(1.0 - v.x, 5.0) == gl::pow(0.75f, 5.0f));
    CHECK(is<float>(gl::atan(v.x * 2.0, 1.0)) && gl::atan(v.x * 2.0, 1.0) == gl::atan(0.5f, 1.0f));
    // the functions with a double form keep it
    CHECK(is<double>(gl::sqrt(d)) && gl::sqrt(d) == std::sqrt(0.5));
}

static void test_sized_names() {
    using namespace shader_math::hlsl;
    CHECK(is<float2>(float32_t2(1.0f, 2.0f)) && is<double3>(float64_t3(1.0, 2.0, 3.0)));
    CHECK(is<int4>(int32_t4(1, 2, 3, 4)) && is<uint2>(uint32_t2(1u, 2u)));
    static_assert(std::is_same_v<float32_t3x4, float3x4> && std::is_same_v<uint32_t2x3, uint2x3>);
#if defined(SHADER_MATH_HAS_HALF)
    static_assert(std::is_same_v<float16_t3, half3> && std::is_same_v<float16_t4x4, half4x4>);
    // C++ computes 16 bits in int
    const half h = static_cast<half>(4.0f);
    CHECK(is<half>(asfloat16(asuint16(h) >> 1)) && asuint16(asfloat16(asuint16(h) >> 1)) == 0x2200);
#endif
}

static void test_min_precision_and_dword() {
    using namespace shader_math::hlsl;
    static_assert(std::is_same_v<dword3, uint3> && std::is_same_v<dword2x4, uint2x4> && std::is_same_v<dword1, uint1>);
    static_assert(std::is_same_v<min16int3, int16_t3> && std::is_same_v<min12int, int16_t>);
    static_assert(std::is_same_v<min16uint4, uint16_t4>);
#if defined(SHADER_MATH_HAS_HALF)
    static_assert(std::is_same_v<min16float3, half3> && std::is_same_v<min10float, half>);
    static_assert(std::is_same_v<min16float4x4, half4x4>);
#endif
    namespace gl = shader_math::glsl;
    static_assert(std::is_same_v<gl::f32vec3, gl::vec3> && std::is_same_v<gl::f32mat3x4, gl::mat3x4>);
    static_assert(std::is_same_v<gl::i32vec2, gl::ivec2> && std::is_same_v<gl::u32vec4, gl::uvec4>);
    static_assert(std::is_same_v<gl::int32_t, int> && std::is_same_v<gl::float32_t, float>);
}

static void test_isnormal() {
    namespace hl = shader_math::hlsl;
    const float inf = std::numeric_limits<float>::infinity();
    const float nan = std::numeric_limits<float>::quiet_NaN();
    const float tiny = std::numeric_limits<float>::min();
    const hl::float4 a(1.0f, 0.0f, inf, nan), b(tiny, tiny / 2.0f, -tiny, -inf);
    const hl::bool4 ra = hl::isnormal(a), rb = hl::isnormal(b);
    CHECK(ra[0] && !ra[1] && !ra[2] && !ra[3]);
    CHECK(rb[0] && !rb[1] && rb[2] && !rb[3]);
    CHECK(hl::isnormal(a.x) && !hl::isnormal(a.y) && hl::isnormal(2.5f) && hl::isnormal(3) && !hl::isnormal(0));
    CHECK(is<hl::bool2>(hl::isnormal(a.xy)) && is<hl::bool3>(hl::isnormal(hl::int3(1, 0, 2))));
#if defined(SHADER_MATH_HAS_HALF)
    const hl::bool3 rh = hl::isnormal(hl::half3(hl::float3(0x1p-14f, 0x1p-15f, 65504.0f)));
    CHECK(rh[0] && !rh[1] && rh[2]);
#endif
}

static void test_literal_suffixes() {
    {
        using namespace shader_math::glsl;
        using namespace shader_math::glsl::int16_literals;
        CHECK(is<std::int16_t>(7s) && 7s == 7 && 0x7Fs == 127 && 017s == 15 && 40000s == -25536);
        CHECK(is<std::uint16_t>(7us) && 0xFFFFus == 65535 && 0us == 0);
        CHECK(i16vec3(1s, 2s, 3s) * 2s == i16vec3(2s, 4s, 6s));
#if defined(__GNUC__) && !defined(__clang__)
        CHECK(is<std::int16_t>(0x7FS) && 0x7FS == 127);
        CHECK(is<std::uint16_t>(1US) && 1US == 1 && 2uS == 2 && 3Us == 3);
        CHECK(is<double>(0.1lf) && 0.1lf == 0.1 && 2.5LF == 2.5);
#if defined(SHADER_MATH_HAS_HALF)
        CHECK(is<shader_math::glsl::float16_t>(1.5hf) && static_cast<float>(1.5hf) == 1.5f);
        CHECK(static_cast<float>(1e2HF) == 100.0f && is<f16vec3>(f16vec3(1.0hf) * 0.5hf));
#endif
#endif
    }
#if defined(SHADER_MATH_HAS_HALF)
    using namespace shader_math::hlsl;
    CHECK(is<half>(1.5h) && static_cast<float>(1.5h) == 1.5f && static_cast<float>(-.5h) == -0.5f);
    CHECK(static_cast<float>(1.h) == 1.0f && static_cast<float>(1.25e2h) == 125.0f && static_cast<float>(5.e-1h) == 0.5f);
    CHECK(1000.0h == static_cast<half>(1000.0f) && 0.1h == static_cast<half>(0.1f));
    CHECK(3.14159265358979323846h == static_cast<half>(3.14159265f));
    CHECK(static_cast<float>(65504.0h) == 65504.0f && static_cast<float>(0.000000059604644775390625h) == 0x1p-24f);
    const half3 h(float3(1.0f, 2.0f, 3.0f));
    CHECK(is<half3>(h * 2.0h) && is<float3>(float3(h) * 2.0h));
#if defined(__GNUC__) && !defined(__clang__)
    CHECK(is<half>(1.5H) && 1.5H == 1.5h);
#endif
#endif
}

// the suffixes of <chrono> keep their meaning
static void test_literals_next_to_chrono() {
    using namespace shader_math::glsl;
    using namespace shader_math::hlsl;
    using namespace std::chrono_literals;
    using namespace std::string_literals;
    CHECK(is<std::chrono::seconds>(1s) && is<std::chrono::hours>(24h) && is<std::chrono::microseconds>(5us));
    CHECK(1.5h == std::chrono::minutes(90));
    CHECK("a"s.size() == 1);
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
    const bvec3 b3(true, false, true);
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

    const bvec3 nb = not(b3);
    CHECK(nb == bvec3(false, true, false) && any(not(b3.xy)));
    CHECK(is<float>(radians(180.0)) && is<float>(degrees(0.5)) && is<int>(floatBitsToInt(0.5)));
    CHECK(radians(180.0) == radians(180.0f) && floatBitsToInt(1.0) == 0x3F800000);
    // v.zyx[i]
    vec4 sw(1.0f, 2.0f, 3.0f, 4.0f);
    const vec4 csw = sw;
    CHECK(csw.wzy[1] == 3.0f && csw.xx[1] == 1.0f);
    sw.wzy[0] = 9.0f;
    sw.yx[1] += 1.0f;
    CHECK(sw == vec4(2.0f, 2.0f, 3.0f, 9.0f));

    // a component on the right of every kind of left operand
    u64vec4 q64(1u);
    q64 += l.x;
    q64.x *= q64.x;
    dvec3 dv(1.0);
    dv *= u16vec3(uint16_t(3)).x;
    dv.x /= uvec3(2u).x;
    mat3 fm(1.0f);
    fm -= i.x;
    CHECK(q64 == u64vec4(9u, 3u, 3u, 3u) && dv == dvec3(1.5, 3.0, 3.0) && fm[0] == vec3(-1.0f, -2.0f, -2.0f));

    float mip = 0.0f;
    CHECK(is<float>(modf(a.x * 2.5, mip)) && modf(a.x * 2.5, mip) == 0.75f && mip == 3.0f);
    uint ue = 0u;
    CHECK_EQF(frexp(6.0f, ue), 0.75f);
    CHECK(ue == 3u);
    float whole = 0.0f;
    CHECK_EQF(modf(i.x, whole), 0.0f);
    CHECK_EQF(whole, 2.0f);

    // mix by a bool: bools, and scalars of different types
    const bvec3 b(true, false, true);
    CHECK(mix(b, bvec3(false), bvec3(true, true, false)) == bvec3(false, false, true));
    CHECK(is<bool>(mix(b.x, b.y, b.z)) && !mix(b.x, b.y, b.z));
    CHECK(is<float>(mix(i.x, a.x, true)) && is<double>(mix(l.x, a.x, true)) && is<int>(mix(s.x, i.x, b.y)));
    CHECK_EQF(mix(i.x, a.x, b.x), 1.5f);
    static_assert(CanMix<vec3, vec3, bvec3> && !CanMix<vec3, float, bvec3>);

    // 16-bit integers for int parameters; 16-bit fields where all are int16_t
    const int16_t off(4), cnt(4);
    CHECK(is<ivec3>(bitfieldExtract(ivec3(0x80, 0x70, 0x1F0), off, uint16_t(4))));
    CHECK(bitfieldExtract(ivec3(0x80, 0x70, 0x1F0), off, uint16_t(4)) == ivec3(-8, 7, -1));
    const u16vec3 u(uint16_t(0x80), uint16_t(0x70), uint16_t(0x1F0));
    CHECK(is<u16vec3>(bitfieldExtract(u, off, cnt)) && is<ivec3>(bitfieldExtract(u, off, 4)));
    CHECK(bitfieldExtract(u, off, cnt) == u16vec3(uint16_t(8), uint16_t(7), uint16_t(15)));
    CHECK(is<int16_t>(bitfieldInsert(s.x, s.y, off, cnt)) && bitfieldInsert(s.x, s.y, off, cnt) == 0x21);
    CHECK(is<int>(sign(uint16_t(7))) && sign(uint16_t(7)) == 1);
    CHECK_EQF(radians(180), radians(180.0f));

    CHECK(pack32(i16vec2(int16_t(1), int16_t(-1))) == static_cast<int>(0xFFFF0001u));
    CHECK(pack64(ivec2(1, -1)) == static_cast<int64_t>(0xFFFFFFFF00000001ull));
    CHECK(unpack32(static_cast<int64_t>(0xFFFFFFFF00000001ull)) == ivec2(1, -1));
#if defined(SHADER_MATH_HAS_HALF)
    const f16vec3 h(0.5f, 1.5f, 2.5f);
    CHECK(is<dvec3>(max(h, i)) && max(h, i) == dvec3(2.0, 1.5, 2.5));
    CHECK(is<f16vec3>(max(h, s)) && max(h, s) == f16vec3(1.0f, 2.0f, 3.0f));
    CHECK(halfBitsToInt16(h.xy) == i16vec2(int16_t(0x3800), int16_t(0x3E00)));
    CHECK(int16BitsToHalf(halfBitsToInt16(h.xy)) == h.xy);
    static_assert(!CanAdd<shader_math::glsl::float16_t, decltype(l.x)>);
    f16vec3 g = h;
    g[1] -= s.y;
    CHECK(g == f16vec3(0.5f, -0.5f, 2.5f));
#endif
}

void test_combined() {
    test_hlsl_common_type();
    test_bool_matrix();
    test_components_hlsl();
    test_packed_bytes();
    test_compound_hlsl();
    test_sized_names();
    test_min_precision_and_dword();
    test_isnormal();
    test_literal_suffixes();
    test_literals_next_to_chrono();
    test_glsl_double_arguments();
    test_ref_arguments();
    test_conditional_swizzles<shader_math::hlsl::float2, shader_math::hlsl::float3, shader_math::hlsl::float4,
                              shader_math::hlsl::bool3>();
    test_conditional_swizzles<shader_math::glsl::vec2, shader_math::glsl::vec3, shader_math::glsl::vec4,
                              shader_math::glsl::bvec3>();
    test_glsl_common_type();
}
