// Half (binary16) vectors: construction, swizzles, component-wise ops,
// comparisons, conversions, and mixing with float.
//
// Test strictness follows the element type:
//   exact  - Hadamard ops on values exactly representable in binary16
//            (copies, add/sub/mul of small integers, swizzles, ctors)
//   approx - anything with an inner product or a divide (CHECK_NEAR_H;
//            rounding differs between the ARM native path and the promoted
//            f32 fallback, and neither matches a GPU half ALU exactly)
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <limits>
#include <vector>

#include <shader_math/shader_math.hpp>

#include "framework.hpp"

#if defined(SHADER_MATH_HAS_HALF)

namespace h = shader_math::hlsl;
namespace g = shader_math::glsl;
namespace d = shader_math::detail;

// ---- packing: language compatibility, not a GPU ABI -------------------------
static_assert(sizeof(d::half_t) == 2);
static_assert(sizeof(h::half2) == 8);
static_assert(sizeof(h::half3) == 8);  // 4 x binary16, like sizeof(float3) == 16
static_assert(sizeof(h::half4) == 8);
static_assert(!std::is_same_v<h::half3, g::f16vec3>);  // one vector type per language

// ---- half / float mixing: each language's own implicit conversions -----------
template <class A, class B>
using mul_op_t = decltype(std::declval<const A&>() * std::declval<const B&>());
template <class A, class B>
concept can_mul_op = requires(const A& a, const B& b) { a* b; };
template <class A, class B>
concept can_add_op = requires(const A& a, const B& b) { a + b; };

static_assert(can_mul_op<h::half3, h::half3>);
static_assert(std::is_same_v<mul_op_t<h::half3, h::float3>, h::float3>);
static_assert(std::is_same_v<mul_op_t<g::f16vec3, g::vec3>, g::vec3>);
static_assert(std::is_same_v<mul_op_t<h::half3, h::int16_t3>, h::half3>);
static_assert(std::is_same_v<mul_op_t<h::half3, h::int3>, h::half3>);
static_assert(std::is_same_v<mul_op_t<h::uint64_t3, h::half3>, h::half3>);
static_assert(std::is_same_v<mul_op_t<h::half3, h::double3>, h::double3>);
static_assert(std::is_same_v<mul_op_t<g::f16vec3, g::i16vec3>, g::f16vec3>);
static_assert(!can_mul_op<h::half3, g::vec3>);  // never across languages
static_assert(can_mul_op<h::half3, h::half>);
static_assert(std::is_same_v<mul_op_t<h::half3, float>, h::float3>);
// an unsuffixed literal takes the vector's type in HLSL; GLSL's 2.0 is a float
static_assert(std::is_same_v<mul_op_t<h::half3, double>, h::half3>);
static_assert(std::is_same_v<mul_op_t<h::half3, int>, h::half3>);
static_assert(std::is_same_v<mul_op_t<g::f16vec3, double>, g::vec3>);
static_assert(std::is_same_v<mul_op_t<h::float3, h::half>, h::float3>);
static_assert(can_mul_op<h::float3, float>);   // float vectors keep loose scalars
static_assert(can_mul_op<h::float3, double>);
static_assert(can_mul_op<h::float3, int>);
static_assert(std::is_convertible_v<h::half3, h::float3>);
static_assert(std::is_convertible_v<h::float3, h::half3>);
static_assert(std::is_convertible_v<g::f16vec3, g::vec3>);
static_assert(!std::is_convertible_v<g::vec3, g::f16vec3>);  // GLSL widens only
static_assert(std::is_constructible_v<h::float3, h::half3>);
static_assert(std::is_constructible_v<h::half3, h::float3>);

// matrices follow the same rules
static_assert(sizeof(h::half4x4) == 32);  // 4 rows x 4 x binary16
static_assert(can_mul_op<h::half3x3, h::half3x3>);        // Hadamard (HLSL)
static_assert(std::is_same_v<mul_op_t<h::half3x3, h::float3x3>, h::float3x3>);
static_assert(std::is_same_v<mul_op_t<h::half3x3, float>, h::float3x3>);
static_assert(std::is_same_v<mul_op_t<h::half3x3, double>, h::half3x3>);
static_assert(std::is_same_v<mul_op_t<g::f16mat3, double>, g::mat3>);
static_assert(std::is_same_v<mul_op_t<g::f16mat3, g::vec3>, g::vec3>);
static_assert(can_mul_op<h::half3x3, h::half>);
static_assert(std::is_convertible_v<h::half3x3, h::float3x3>);
static_assert(std::is_convertible_v<g::f16mat3, g::mat3> && !std::is_convertible_v<g::mat3, g::f16mat3>);
static_assert(std::is_constructible_v<h::half3x3, h::float3x3>);
static_assert(!std::is_convertible_v<g::f16mat3, h::half3x3>);    // cross-language
static_assert(std::is_constructible_v<h::half3x3, g::f16mat3>);
template <class M, class V>
concept can_hlsl_mul = requires(const M& m, const V& v) { shader_math::hlsl::mul(m, v); };
static_assert(can_hlsl_mul<h::half3x3, h::half3>);
static_assert(can_hlsl_mul<h::half3x3, h::float3> && can_hlsl_mul<h::float3x3, h::half3>);

static void test_half_hlsl() {
    {
        const h::float4 f(1.0f, 2.0f, 3.0f, 4.0f);
        const h::half4 r(f.wzyx);  // element-type conversion from a swizzle
        CHECK_EQF(static_cast<float>(r[0]), 4.0f);
        CHECK_EQF(static_cast<float>(r[3]), 1.0f);
        const h::float3 back(h::half4(f).zyx);
        CHECK_EQF(back[0], 3.0f);
    }
    using namespace shader_math::hlsl;

    // ctors and lanes: exact (small integers are exact in binary16)
    half3 a(1.0f, 2.0f, 3.0f);
    CHECK_EQF(static_cast<float>(a[0]), 1.0f);
    CHECK_EQF(static_cast<float>(a[1]), 2.0f);
    CHECK_EQF(static_cast<float>(a[2]), 3.0f);

    const half3 splat(half(4.0f));
    CHECK_EQF(static_cast<float>(splat[0]), 4.0f);
    CHECK_EQF(static_cast<float>(splat[2]), 4.0f);

    // Hadamard: exact
    const half3 b(4.0f, 8.0f, 16.0f);
    const half3 sum = a + b;
    CHECK_EQF(static_cast<float>(sum[0]), 5.0f);
    CHECK_EQF(static_cast<float>(sum[1]), 10.0f);
    CHECK_EQF(static_cast<float>(sum[2]), 19.0f);
    const half3 prod = a * b;
    CHECK_EQF(static_cast<float>(prod[0]), 4.0f);
    CHECK_EQF(static_cast<float>(prod[1]), 16.0f);
    CHECK_EQF(static_cast<float>(prod[2]), 48.0f);
    const half3 neg = -a;
    CHECK_EQF(static_cast<float>(neg[1]), -2.0f);

    // a half scalar keeps the vector half
    const half3 scaled = a * half(2.0f);
    CHECK_EQF(static_cast<float>(scaled[2]), 6.0f);
    half3 comp = a;
    comp += half(1.0f);
    CHECK_EQF(static_cast<float>(comp[0]), 2.0f);

    // swizzles: exact
    const half3 zyx = a.zyx;
    CHECK_EQF(static_cast<float>(zyx[0]), 3.0f);
    CHECK_EQF(static_cast<float>(zyx[2]), 1.0f);
    half4 w(1.0f, 2.0f, 3.0f, 4.0f);
    w.xy = half2(9.0f, 8.0f);
    CHECK_EQF(static_cast<float>(w[0]), 9.0f);
    CHECK_EQF(static_cast<float>(w[1]), 8.0f);
    CHECK_EQF(static_cast<float>(w[3]), 4.0f);
    w.x = half(7.0f);
    CHECK_EQF(static_cast<float>(w[0]), 7.0f);
    // single-lane swizzle as the scalar operand of a vector op
    const half3 by_lane = a * w.x;  // a * 7
    CHECK_EQF(static_cast<float>(by_lane[1]), 14.0f);

    // comparisons: HLSL per-component bvec, reduce with all()/any()
    CHECK(all(a == a));
    CHECK(!all(a == b));
    CHECK(any(a < b));
    CHECK(all(a <= b));
    const bool3 lt = a < half3(2.0f, 2.0f, 4.0f);
    CHECK(lt[0]);
    CHECK(!lt[1]);
    CHECK(lt[2]);

    // dot / mul(v,v): approx (inner product)
    CHECK_NEAR_H(dot(a, b), 68.0f);
    CHECK_NEAR_H(mul(a, b), 68.0f);
    CHECK_NEAR_H(mul(half(3.0f), half(5.0f)), 15.0f);

    // length / normalize: approx (sqrt + divide)
    const half3 unit = normalize(half3(3.0f, 0.0f, 4.0f));
    CHECK_NEAR_H(length(half3(3.0f, 0.0f, 4.0f)), 5.0f);
    CHECK_NEAR_H(unit[0], 0.6f);
    CHECK_NEAR_H(unit[2], 0.8f);

    // cross: exact for these small integers
    const half3 c = cross(half3(1.0f, 0.0f, 0.0f), half3(0.0f, 1.0f, 0.0f));
    CHECK_EQF(static_cast<float>(c[2]), 1.0f);

    // explicit conversions both ways
    const float3 widened(a);
    CHECK_EQF(widened[1], 2.0f);
    const half3 narrowed(float3(1.0f, 0.5f, 0.25f));  // exact in binary16
    CHECK_EQF(static_cast<float>(narrowed[1]), 0.5f);
    CHECK_EQF(static_cast<float>(narrowed[2]), 0.25f);

    // binary16 rounding: 1 + 2^-11 is NOT representable, rounds to nearest even
    const half rounded = half(1.0f + 0x1.0p-11f);
    CHECK_EQF(static_cast<float>(rounded), 1.0f);
    const half up = half(1.0f + 0x1.8p-11f);  // above halfway: rounds up to 1+2^-10
    CHECK_EQF(static_cast<float>(up), 1.0f + 0x1.0p-10f);
}

static void test_half_glsl() {
    using namespace shader_math::glsl;

    // NOTE: unqualified float16_t would be ambiguous on ARM (arm_neon.h has a
    // global float16_t); constructor arguments convert, so floats suffice.
    const f16vec3 a(1.0f, 2.0f, 3.0f);
    const f16vec3 b(1.0f, 2.0f, 3.0f);
    const f16vec3 c(1.0f, 9.0f, 3.0f);

    // GLSL == / != on vectors: single bool
    CHECK(a == b);
    CHECK(a != c);

    // per-component comparison functions return bvec
    CHECK(all(equal(a, b)));
    CHECK(any(notEqual(a, c)));
    CHECK(any(lessThan(a, c)));

    // Hadamard + swizzle: exact
    const f16vec3 s = a + a;
    CHECK_EQF(static_cast<float>(s[2]), 6.0f);
    CHECK_EQF(static_cast<float>(f16vec3(a.zyx)[0]), 3.0f);

    // dot: approx
    CHECK_NEAR_H(dot(a, b), 14.0f);
}

static void test_half_matrix_hlsl() {
    using namespace shader_math::hlsl;

    // ctor order (row-major fill) and element accessors: exact
    // NOTE: element accessors convert to `half` first; a direct
    // static_cast<float> would need two user conversions with binary16 (MSVC).
    half2x2 m(1.0f, 2.0f, 3.0f, 4.0f);
    CHECK_EQF(static_cast<float>(static_cast<half>(m._m01)), 2.0f);
    CHECK_EQF(static_cast<float>(static_cast<half>(m._m10)), 3.0f);
    CHECK_EQF(static_cast<float>(static_cast<half>(m._22)), 4.0f);
    m._m00 = half(9.0f);
    CHECK_EQF(static_cast<float>(m[0][0]), 9.0f);

    // scalar splat ctor (HLSL rule) and Hadamard * : exact
    const half2x2 twos(half(2.0f));
    const half2x2 had = m * twos;
    CHECK_EQF(static_cast<float>(had[0][0]), 18.0f);
    CHECK_EQF(static_cast<float>(had[1][1]), 8.0f);

    // identity mul: exact
    const half3x3 id = shader_math::ext::identity<half3x3>();
    const half3 v(1.0f, 2.0f, 3.0f);
    const half3 same = mul(id, v);
    CHECK_EQF(static_cast<float>(same[0]), 1.0f);
    CHECK_EQF(static_cast<float>(same[2]), 3.0f);

    // simple scale matrix: mul in both directions and the matrix product
    const half3x3 scale(2.0f, 0.0f, 0.0f,
                        0.0f, 4.0f, 0.0f,
                        0.0f, 0.0f, 8.0f);
    const half3 sv = mul(scale, v);
    CHECK_NEAR_H(sv[0], 2.0f);
    CHECK_NEAR_H(sv[1], 8.0f);
    CHECK_NEAR_H(sv[2], 24.0f);
    const half3 vs = mul(v, scale);
    CHECK_NEAR_H(vs[1], 8.0f);
    const half3x3 sq = mul(scale, scale);
    CHECK_NEAR_H(static_cast<float>(sq[2][2]), 64.0f);

    // transpose: exact
    const half2x3 wide(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f);
    const half3x2 tall = transpose(wide);
    CHECK_EQF(static_cast<float>(tall[2][1]), 6.0f);

    // det / inverse: identity and a simple diagonal only (true fp16
    // underflows quickly), relaxed comparison
    CHECK_EQF(static_cast<float>(determinant(id)), 1.0f);
    CHECK_NEAR_H(determinant(scale), 64.0f);
    const half3x3 inv = shader_math::ext::inverse(scale);
    CHECK_NEAR_H(static_cast<float>(inv[0][0]), 0.5f);
    CHECK_NEAR_H(static_cast<float>(inv[1][1]), 0.25f);
    CHECK_NEAR_H(static_cast<float>(inv[2][2]), 0.125f);

    // comparisons: per-component bmat, reduce with all()/any()
    CHECK(all(id == id));
    CHECK(any(id != scale));

    // element-type conversion: explicit, both ways
    const float3x3 widened(scale);
    CHECK_EQF(widened[1][1], 4.0f);
    const half3x3 narrowed(float3x3(1.0f, 0.0f, 0.0f,
                                    0.0f, 0.5f, 0.0f,
                                    0.0f, 0.0f, 0.25f));
    CHECK_EQF(static_cast<float>(narrowed[2][2]), 0.25f);
}

static void test_half_matrix_glsl() {
    using namespace shader_math::glsl;

    // GLSL scalar ctor: diagonal (f16mat3(1.0) is the identity)
    const f16mat3 id(1.0f);
    CHECK_EQF(static_cast<float>(id[0][0]), 1.0f);
    CHECK_EQF(static_cast<float>(id[1][0]), 0.0f);

    // column-major ctor order
    const f16mat2 m(1.0f, 2.0f, 3.0f, 4.0f);
    CHECK_EQF(static_cast<float>(m[0][1]), 2.0f);  // column 0, row 1
    CHECK_EQF(static_cast<float>(m[1][0]), 3.0f);

    // linear-algebra * : identity and simple scale
    const f16vec3 v(1.0f, 2.0f, 3.0f);
    const f16vec3 same = id * v;
    CHECK_EQF(static_cast<float>(same[1]), 2.0f);
    const f16mat3 scale(2.0f, 0.0f, 0.0f,
                        0.0f, 4.0f, 0.0f,
                        0.0f, 0.0f, 8.0f);
    const f16vec3 sv = scale * v;
    CHECK_NEAR_H(sv[2], 24.0f);
    const f16vec3 vs = v * scale;
    CHECK_NEAR_H(vs[0], 2.0f);

    // matrixCompMult / transpose: exact
    const f16mat2 had = matrixCompMult(m, m);
    CHECK_EQF(static_cast<float>(had[1][1]), 16.0f);
    const f16mat2 t = transpose(m);
    CHECK_EQF(static_cast<float>(t[0][1]), 3.0f);

    // from values the compiler does not know, component by component, and
    // converted: g++ 13 lost the components with -march=armv8.2-a+fp16
    volatile float in[3] = {2.0f, 3.0f, 5.0f};
    const f16vec3 rt(in[0], in[1], in[2]);
    const mat2 wide = mat2(f16mat2(rt, 7.0));
    CHECK(wide[0][0] == 2.0f && wide[0][1] == 3.0f && wide[1][0] == 5.0f && wide[1][1] == 7.0f);

    // det / inverse on the simple scale: relaxed
    CHECK_NEAR_H(determinant(scale), 64.0f);
    const f16mat3 inv = inverse(scale);
    CHECK_NEAR_H(static_cast<float>(inv[1][1]), 0.25f);

    // == is a single bool in GLSL
    CHECK(id == id);
    CHECK(id != scale);
}

#if !defined(SHADER_MATH_HAS_FP16)
// The widened path's hops::widen / narrow (F16C on x86 when available) must
// give the same bits as the scalar half_t <-> float conversions: every half
// bit pattern one way, and rounding-sensitive floats the other. NaNs only
// have to stay NaN (payload handling differs between hardware and the MSVC
// software binary16).
static std::uint16_t half_bits(d::half_t h) {
    std::uint16_t b;
    std::memcpy(&b, &h, sizeof(b));
    return b;
}
static d::half_t half_from_bits(std::uint16_t b) {
    d::half_t h;
    std::memcpy(&h, &b, sizeof(h));
    return h;
}
static bool same_float(float a, float b) {
    if (std::isnan(a) || std::isnan(b)) return std::isnan(a) && std::isnan(b);
    std::uint32_t ua;
    std::uint32_t ub;
    std::memcpy(&ua, &a, sizeof(ua));
    std::memcpy(&ub, &b, sizeof(ub));
    return ua == ub;
}

static void test_half_conversions() {
    bool widen_ok = true;
    for (std::uint32_t b = 0; b < 0x10000u && widen_ok; b += 4) {
        d::half_t in[4];
        for (std::uint32_t k = 0; k < 4; ++k) in[k] = half_from_bits(static_cast<std::uint16_t>(b + k));
        const d::freg f = d::hops::widen(d::hops::load4(in));
        for (int k = 0; k < 4 && widen_ok; ++k) {
            widen_ok = same_float(d::ops::lane(f, k), static_cast<float>(in[k]));
            if (!widen_ok) std::printf("FAIL widen half bits 0x%04x\n", static_cast<unsigned>(b) + k);
        }
    }
    CHECK(widen_ok);

    // halfway points between neighbouring halves (ties to even), the
    // overflow edge, the subnormal range, and a sweep of ordinary values
    std::vector<float> in;
    for (std::uint32_t b = 0; b < 0x7C00u; b += 7) {
        const float lo = static_cast<float>(half_from_bits(static_cast<std::uint16_t>(b)));
        const float hi = static_cast<float>(half_from_bits(static_cast<std::uint16_t>(b + 1)));
        in.push_back(lo);
        in.push_back(0.5f * (lo + hi));
        in.push_back(-0.5f * (lo + hi));
    }
    for (float x : {65504.0f, 65519.0f, 65520.0f, 70000.0f, 1e-8f, 3e-8f, 5.96e-8f, 6.1e-5f,
                    -0.0f, std::numeric_limits<float>::infinity()})
        in.push_back(x);
    while (in.size() % 4) in.push_back(0.0f);
    bool narrow_ok = true;
    for (std::size_t i = 0; i < in.size() && narrow_ok; i += 4) {
        const d::hreg h = d::hops::narrow(d::ops::load4(&in[i]));
        for (int k = 0; k < 4 && narrow_ok; ++k) {
            const d::half_t want = static_cast<d::half_t>(in[i + k]);
            const d::half_t got = d::hops::lane(h, k);
            narrow_ok = half_bits(got) == half_bits(want);
            if (!narrow_ok)
                std::printf("FAIL narrow %a: 0x%04x vs 0x%04x\n", static_cast<double>(in[i + k]),
                            half_bits(got), half_bits(want));
        }
    }
    CHECK(narrow_ok);
}
#else
static void test_half_conversions() {}
#endif

// two components in ?:, of any two half vectors or matrices
template <class H3, class H4>
static void test_half_select() {
    const H3 a(1.0f, 2.0f, 3.0f);
    const H4 b(4.0f, 5.0f, 6.0f, 7.0f);
    for (bool c : {true, false}) {
        const d::half_t r1 = c ? a.x : a.y, r2 = c ? a.y : a.x, r3 = c ? a.z : b.w, r4 = c ? b.w : a.z;
        CHECK(float(r1) == (c ? 1.0f : 2.0f) && float(r2) == (c ? 2.0f : 1.0f));
        CHECK(float(r3) == (c ? 3.0f : 7.0f) && float(r4) == (c ? 7.0f : 3.0f));
    }
    // a compound assignment with a half on both sides
    H3 v = a;
    v.y += d::half_t(b.x);
    v.y *= d::half_t(2.0f);
    CHECK(float(v.y) == 12.0f);
}
// half scalars compute with other scalars as _Float16 does, on MSVC too
static void test_half_scalars() {
    using shader_math::hlsl::half;
    half h = half(1.5);
    const float f = 0.25f;
    static_assert(std::is_same_v<decltype(h * f), float> && std::is_same_v<decltype(2 * h), half>);
    static_assert(std::is_same_v<decltype(h * 2.0), double> && std::is_same_v<decltype(+h), half>);
    CHECK(h - 3.0 == -1.5 && 5 + h == 6.5f && f - h == -1.25f && 0.75 / h == 0.5 && 2u * h == 3.0f);
    CHECK(h > 1.0 && 2.0f > h && h >= 1 && h != 2u && 1.5 == h && !(h < f));
    h = half(h + 1.5);
    h = half(h * f);
    CHECK(h == 0.75f);
    CHECK(h++ == 0.75f && --h == 0.75f);
    // one rounding only: 1 + 2^-11 + 2^-40 is above the middle of two halves
    h = half(1.0 + 1.0 / 2048 + 1.0 / (1024.0 * 1024 * 1024 * 1024));
    CHECK(h == 1.0009765625f);
    h = half(-1.0 - 1.0 / 2048 - 1.0 / (1024.0 * 1024 * 1024 * 1024));
    CHECK(h == -1.0009765625f);
    h = half(1.0 + 1.0 / 2048);  // the middle, to even
    CHECK(h == 1.0f);
    // components
    const shader_math::hlsl::int3 i(7, 8, 9);
    const shader_math::hlsl::float3 v(0.5f, 2.5f, 3.5f);
    const shader_math::hlsl::half3 w(4.0f, 5.0f, 6.0f);
    CHECK(half(i.y) == 8 && half(v.y) == 2.5f && half(w.z) == 6.0f && half(v) == 0.5f);
    const float g = w.x;
    const double e = w.y;
    CHECK(g == 4.0f && e == 5.0);
}
static void test_half_select_matrix() {
    namespace h = shader_math::hlsl;
    const h::half2x2 m(1.0f, 2.0f, 3.0f, 4.0f);
    const h::half3 a(5.0f, 6.0f, 7.0f);
    for (bool c : {true, false}) {
        const d::half_t r1 = c ? m._m01 : m._m10, r2 = c ? m._m10 : m._m01, r3 = c ? m._m11 : a.z, r4 = c ? a.z : m._m11;
        CHECK(float(r1) == (c ? 2.0f : 3.0f) && float(r2) == (c ? 3.0f : 2.0f));
        CHECK(float(r3) == (c ? 4.0f : 7.0f) && float(r4) == (c ? 7.0f : 4.0f));
    }
}

// The geometric functions against float computation where every step is rounded
// to half, as a GPU computes them.
static float in_half(float f) { return d::half_bits::to_f32(d::half_bits::from_f32(f)); }
static bool same_half(float a, float b) {
    if (a != a || b != b) return a != a && b != b;
    return a == b && std::signbit(a) == std::signbit(b);
}
template <int N, class V>
static void half_geometry(std::uint32_t& state) {
    using H = d::half_t;
    const auto r = in_half;
    const auto random = [&](int mode) {
        state = state * 1664525u + 1013904223u;
        const std::uint32_t b = state >> 12;
        // any bits, or exponents around 1
        const std::uint32_t h = mode == 0 ? b & 0xFFFFu : (b & 0x83FFu) | ((12u + (b >> 16) % 6u) << 10);
        return d::half_bits::to_f32(static_cast<unsigned short>(h));
    };
    for (int t = 0; t < 2000; ++t) {
        float a[N], b[N], c[N];
        V va, vb, vc;
        for (int i = 0; i < N; ++i) {
            a[i] = random(t % 4), b[i] = random(t % 4), c[i] = random(t % 4);
            va[i] = H(a[i]), vb[i] = H(b[i]), vc[i] = H(c[i]);
        }
        const float eta = random(1);
        const auto dot = [&](const float* x, const float* y) {
            float p[4];
            for (int i = 0; i < N; ++i) p[i] = r(x[i] * y[i]);
            const float xy = r(p[0] + p[1]);
            return N == 2 ? xy : N == 3 ? r(xy + p[2]) : r(xy + r(p[2] + p[N - 1]));
        };
        const float ab = dot(a, b), len = r(std::sqrt(dot(a, a)));
        const float k = r(1.0f - r(r(eta * eta) * r(1.0f - r(ab * ab))));
        const float s = r(r(eta * ab) + r(std::sqrt(k)));
        const V unit = h::normalize(va), mirror = h::reflect(va, vb), bent = h::refract(va, vb, H(eta)), front = h::faceforward(va, vb, vc);
        bool ok = same_half(static_cast<float>(h::dot(va, vb)), ab) && same_half(static_cast<float>(h::length(va)), len);
        for (int i = 0; i < N; ++i) {
            ok = ok && same_half(static_cast<float>(H(unit[i])), r(a[i] / len));
            ok = ok && same_half(static_cast<float>(H(mirror[i])), r(a[i] - r(b[i] * r(2.0f * ab))));
            ok = ok && same_half(static_cast<float>(H(bent[i])), k < 0.0f ? 0.0f : r(r(a[i] * eta) - r(b[i] * s)));
            ok = ok && same_half(static_cast<float>(H(front[i])), dot(c, b) < 0.0f ? a[i] : -a[i]);
        }
        if constexpr (N == 3) {
            const V x = h::cross(va, vb);
            for (int i = 0; i < 3; ++i) {
                const int p = (i + 1) % 3, q = (i + 2) % 3;
                ok = ok && same_half(static_cast<float>(H(x[i])), r(r(a[p] * b[q]) - r(a[q] * b[p])));
            }
        }
        // one component
        ok = ok && same_half(static_cast<float>(H(h::dot(H(a[0]), H(b[0])))), r(a[0] * b[0]));
        ok = ok && same_half(static_cast<float>(H(h::distance(H(a[0]), H(b[0])))), std::fabs(r(a[0] - b[0])));
        ok = ok && same_half(static_cast<float>(H(h::normalize(H(a[0])))), r(a[0] / std::fabs(a[0])));
        ok = ok && same_half(static_cast<float>(H(h::faceforward(H(a[0]), H(b[0]), H(c[0])))), r(c[0] * b[0]) < 0.0f ? a[0] : -a[0]);
        const float n = r(b[0] * a[0]), k1 = r(1.0f - r(r(eta * eta) * r(1.0f - r(n * n))));
        const float s1 = r(r(eta * n) + r(std::sqrt(k1)));
        ok = ok && same_half(static_cast<float>(H(h::reflect(H(a[0]), H(b[0])))), r(a[0] - r(b[0] * r(2.0f * n))));
        ok = ok && same_half(static_cast<float>(H(h::refract(H(a[0]), H(b[0]), H(eta)))),
                             k1 < 0.0f ? 0.0f : r(r(a[0] * eta) - r(b[0] * s1)));
        CHECK(ok);
    }
}
// A half whose operations each round, for the matrix functions written on the elements
struct stepped {
    float v = 0.0f;
    stepped() = default;
    explicit stepped(float f) : v(f) {}
    friend stepped operator+(stepped a, stepped b) { return stepped(in_half(a.v + b.v)); }
    friend stepped operator-(stepped a, stepped b) { return stepped(in_half(a.v - b.v)); }
    friend stepped operator*(stepped a, stepped b) { return stepped(in_half(a.v * b.v)); }
    friend stepped operator/(stepped a, stepped b) { return stepped(in_half(a.v / b.v)); }
    friend stepped operator-(stepped a) { return stepped(-a.v); }
};
template <int N>
static void half_matrices(std::uint32_t& state) {
    using H = d::half_t;
    const auto f = [](auto x) { return static_cast<float>(H(x)); };
    for (int t = 0; t < 3000; ++t) {
        h::matrix<H, N, N> m;
        h::vector<H, N> v, w;
        stepped e[N * N], x[N], y[N], inverse[N * N], det;
        const auto random = [&] {
            state = state * 1664525u + 1013904223u;
            const std::uint32_t b = state >> 12;
            const std::uint32_t any = t % 4 == 0 ? b & 0xFFFFu : (b & 0x83FFu) | ((12u + (b >> 16) % 6u) << 10);
            return stepped(d::half_bits::to_f32(static_cast<unsigned short>(any)));
        };
        for (int i = 0; i < N; ++i) {
            x[i] = random(), y[i] = random();
            v[i] = H(x[i].v), w[i] = H(y[i].v);
            for (int j = 0; j < N; ++j) e[i * N + j] = random(), m[i][j] = H(e[i * N + j].v);
        }
        if constexpr (N == 2) det = d::det2(e), d::inv2(e, inverse);
        if constexpr (N == 3) det = d::det3(e), d::inv3(e, inverse);
        if constexpr (N == 4) det = d::det4(e), d::inv4(e, inverse);
        const auto turned = h::transpose(m);
        const auto inv = shader_math::ext::inverse(m);
        const auto mv = h::mul(m, v);
        const auto between = h::lerp(v, w, v), limited = h::saturate(v);
        bool ok = same_half(f(h::determinant(m)), det.v);
        for (int i = 0; i < N; ++i) {
            stepped p[4];
            for (int j = 0; j < N; ++j) {
                p[j] = e[i * N + j] * x[j];
                ok = ok && same_half(f(turned[j][i]), e[i * N + j].v) && same_half(f(inv[i][j]), inverse[i * N + j].v);
            }
            const stepped xy = p[0] + p[1];
            ok = ok && same_half(f(mv[i]), (N == 2 ? xy : N == 3 ? xy + p[2] : xy + (p[2] + p[3])).v);
            // (t * (b - a) + a rounds once)
            if (x[i].v == x[i].v && y[i].v == y[i].v) {
                ok = ok && same_half(f(between[i]), in_half(x[i].v * (y[i] - x[i]).v + x[i].v));
                ok = ok && f(limited[i]) == (x[i].v > 1.0f ? 1.0f : x[i].v > 0.0f ? x[i].v : 0.0f);
            }
        }
        CHECK(ok);
    }
}
// Every half through the functions of one argument, against libm's double. A value
// that close to the middle of two halves that it may round to either passes.
template <class H, class F, class R>
static void half_function(const char* name, F f, R reference) {
    int wrong = 0;
    for (std::uint32_t b = 0; b < 0x10000u; b += 4) {
        h::vector<H, 4> v4;
        h::vector<H, 3> v3;
        h::vector<H, 2> v2;
        float x[4];
        for (std::uint32_t i = 0; i < 4; ++i) {
            // (neighbours in other lanes, so that the edges meet ordinary values)
            x[i] = d::half_bits::to_f32(static_cast<unsigned short>(i % 2 ? b + i : (b + i) ^ 0x1234u));
            v4[int(i)] = H(x[i]);
            if (i < 3) v3[int(i)] = H(x[i]);
            if (i < 2) v2[int(i)] = H(x[i]);
        }
        const auto r4 = f(v4);
        const auto r3 = f(v3);
        const auto r2 = f(v2);
        for (int i = 0; i < 4; ++i) {
            const double e = reference(static_cast<double>(x[i]));
            const float once = in_half(static_cast<float>(e));
            const float low = in_half(static_cast<float>(e * (1.0 - 2e-7))), high = in_half(static_cast<float>(e * (1.0 + 2e-7)));
            const auto good = [&](H g) {
                const float v = static_cast<float>(g);
                return same_half(v, once) || same_half(v, low) || same_half(v, high);
            };
            const bool ok = good(H(r4[i])) && (i > 2 || good(H(r3[i]))) && (i > 1 || good(H(r2[i]))) && good(H(f(H(x[i]))));
            if (!ok && ++wrong < 4)
                std::printf("half %s(%.9g): %.9g, expected %.9g\n", name, double(x[i]), double(static_cast<float>(H(r4[i]))), double(once));
        }
    }
    CHECK(wrong == 0);
}
#define HALF_IMPL(name)                                      \
    template <class V>                                        \
    static auto g_##name(const V& x) {                        \
        if constexpr (d::is_half_elem_v<V>)                   \
            return d::core::name##_impl_scalar(x);                  \
        else                                                  \
            return d::core::name##_impl(x);                         \
    }
HALF_IMPL(asinh)
HALF_IMPL(acosh)
HALF_IMPL(atanh)
#undef HALF_IMPL
static void test_half_functions() {
    using H = d::half_t;
#define HALF_FUNCTION(ns, name) half_function<H>(#name, [](auto x) { return ns::name(x); }, [](double x) { return std::name(x); })
    HALF_FUNCTION(h, sin);
    HALF_FUNCTION(h, cos);
    HALF_FUNCTION(h, tan);
    HALF_FUNCTION(h, asin);
    HALF_FUNCTION(h, acos);
    HALF_FUNCTION(h, atan);
    HALF_FUNCTION(h, sinh);
    HALF_FUNCTION(h, cosh);
    HALF_FUNCTION(h, tanh);
    HALF_FUNCTION(h, exp);
    HALF_FUNCTION(h, exp2);
    HALF_FUNCTION(h, log);
    HALF_FUNCTION(h, log2);
    HALF_FUNCTION(h, log10);
    half_function<H>("asinh", [](auto x) { return g_asinh(x); }, [](double x) { return std::asinh(x); });
    half_function<H>("acosh", [](auto x) { return g_acosh(x); }, [](double x) { return std::acosh(x); });
    half_function<H>("atanh", [](auto x) { return g_atanh(x); }, [](double x) { return std::fabs(x) > 1.0 ? std::nan("") : std::atanh(x); });
#undef HALF_FUNCTION
}
// The functions of several steps, each rounded to half
template <class V, int N>
static void half_steps_of(std::uint32_t& state) {
    using H = d::half_t;
    const auto r = [](float v) { return in_half(v); };
    const auto lower = [](float a, float b) { return b < a ? b : a; };
    const auto higher = [](float a, float b) { return a < b ? b : a; };
    for (int t = 0; t < 3000; ++t) {
        V x, y, z;
        float a[N], b[N], c[N];
        for (int i = 0; i < N; ++i) {
            const auto random = [&] {
                state = state * 1664525u + 1013904223u;
                const std::uint32_t k = state >> 12;
                return d::half_bits::to_f32(static_cast<unsigned short>((k & 0x83FFu) | ((9u + (k >> 16) % 12u) << 10)));
            };
            a[i] = random(), b[i] = random(), c[i] = random();
            x[i] = H(a[i]), y[i] = H(b[i]), z[i] = H(c[i]);
        }
        const auto f = [](auto v) { return static_cast<float>(H(v)); };
        const V clamped = h::clamp(x, y, z), part = h::frac(x), root = h::rsqrt(h::abs(x)), one = h::rcp(x), step = h::smoothstep(y, z, x);
        const V degrees = h::degrees(x), radians = h::radians(x), mixed(d::core::mix_core<H>(x.q_, y.q_, z.q_)), rest(d::core::mod_core<H>(x.q_, y.q_));
        const V angle = h::atan2(x, y);
        for (int i = 0; i < N; ++i) {
            bool ok = same_half(f(clamped[i]), lower(higher(a[i], b[i]), c[i])) && same_half(f(part[i]), r(a[i] - std::floor(a[i])));
            ok = ok && same_half(f(root[i]), r(1.0f / r(std::sqrt(std::fabs(a[i]))))) && same_half(f(one[i]), r(1.0f / a[i]));
            ok = ok && same_half(f(degrees[i]), r(a[i] * r(57.2957795f))) && same_half(f(radians[i]), r(a[i] * r(0.0174532925f)));
            const float left = r(a[i] * r(1.0f - c[i])), right = r(b[i] * c[i]);
            ok = ok && same_half(f(mixed[i]), r(left + right));
            const float turns = std::floor(r(a[i] / b[i])), whole = r(b[i] * turns);
            ok = ok && same_half(f(rest[i]), r(a[i] - whole));
            if (b[i] != c[i]) {
                const float s = r(r(a[i] - b[i]) / r(c[i] - b[i])), u = lower(higher(s, 0.0f), 1.0f);
                const float uu = r(u * u), v = r(3.0f - 2.0f * u);
                ok = ok && f(step[i]) == r(uu * v);
            }
            const double e = std::atan2(static_cast<double>(a[i]), static_cast<double>(b[i]));
            const float low = in_half(static_cast<float>(e * (1.0 - 2e-6))), high = in_half(static_cast<float>(e * (1.0 + 2e-6)));
            ok = ok && (f(angle[i]) == low || f(angle[i]) == high);
            CHECK(ok);
        }
    }
}
static void test_half_geometry() {
    std::uint32_t state = 1;
    half_geometry<2, h::half2>(state);
    half_geometry<3, h::half3>(state);
    half_geometry<4, h::half4>(state);
    half_matrices<2>(state);
    half_matrices<3>(state);
    half_matrices<4>(state);
    half_steps_of<h::half2, 2>(state);
    half_steps_of<h::half3, 3>(state);
    half_steps_of<h::half4, 4>(state);
    test_half_functions();
#if !defined(SHADER_MATH_HAS_FP16)
    // a float rounded to half in registers and alone, around the halves and between them
    for (std::uint32_t b = 0; b < 0x10000u; ++b) {
        const float f = d::half_bits::to_f32(static_cast<unsigned short>(b));
        if (f != f) continue;
        std::uint32_t u;
        std::memcpy(&u, &f, sizeof u);
        const std::uint32_t near[4] = {u + 0xFFFu, u + 0x1000u, u + 0x1001u, u - 1u};
        float x[4], y[4];
        std::memcpy(x, near, sizeof x);
        d::ops::store4(d::hops::rounded(d::ops::load4(x)), y);
        d::half_t n[4];
        d::hops::store4(d::hops::narrow(d::ops::load4(x)), n);
        bool ok = true;
        for (int i = 0; i < 4; ++i) {
            const float expected = in_half(x[i]);
            ok = ok && same_half(y[i], expected) && same_half(static_cast<float>(n[i]), expected);
            ok = ok && same_half(static_cast<float>(d::half_t(x[i])), expected);
        }
        CHECK(ok);
    }
#endif
}

void test_half() {
    test_half_geometry();
    test_half_select<shader_math::hlsl::half3, shader_math::hlsl::half4>();
    test_half_select<shader_math::glsl::f16vec3, shader_math::glsl::f16vec4>();
    test_half_select_matrix();
    test_half_scalars();
    test_half_hlsl();
    test_half_glsl();
    test_half_matrix_hlsl();
    test_half_matrix_glsl();
    test_half_conversions();
}

#else  // no half scalar type on this compiler: the half surface is absent

void test_half() {}

#endif
