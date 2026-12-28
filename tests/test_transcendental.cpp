// Transcendental functions of vectors (detail/simd_math.hpp, or libm on the
// scalar backend) against double-precision libm, in ulps of a float: over
// ordinary, tiny and huge arguments, and on the special values.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iterator>
#include <limits>

#include <shader_math/shader_math.hpp>

#include "framework.hpp"

namespace {

namespace h = shader_math::hlsl;
namespace g = shader_math::glsl;

constexpr float kInf = std::numeric_limits<float>::infinity();
constexpr float kNan = std::numeric_limits<float>::quiet_NaN();
// simd_math stays below 0.52, but two components, special arguments and the scalar
// backend call libm: glibc's tanh and UCRT's atanh reach 1.8
constexpr double kUlps = 2.5;

const float kSpecial[] = {0.0f,  -0.0f, 1.0f,   -1.0f,  2.0f,   -2.0f,   0.5f,     -0.5f,    kInf,   -kInf,
                          kNan,  1e-45f, -1e-45f, 1e-38f, 3e38f, -3e38f, 1.0e-20f, 1048575.0f, 1048576.0f, 5e6f,
                          88.8f, -88.8f, -104.0f, 127.9f, -149.5f, 0.99999994f, 1.0000001f, 0.41421357f, 2.4142137f};
constexpr int kSpecials = static_cast<int>(std::size(kSpecial));

// sign * 2^e with e in [-24, 24): every exponent, with varied digits
float ordinary(int i) {
    const float m = 1.0f + static_cast<float>((i * 2654435761u) >> 9) * 0x1.0p-23f;
    return (i & 1 ? -1.0f : 1.0f) * std::ldexp(m, i / 2 % 48 - 24);
}

void check(const char* name, float x, float y, float got, double want) {
    ++g_checks;
    const float w = static_cast<float>(want);
    bool ok = false;
    if (std::isnan(w) || std::isnan(got))
        ok = std::isnan(w) && std::isnan(got);
    else if (std::isinf(w) || std::isinf(got))
        ok = w == got;
    else if (w == 0.0f && got == 0.0f)
        ok = std::signbit(w) == std::signbit(got);
    else {
        const int ulp = w == 0.0f ? -149 : std::max(std::ilogb(w) - 23, -149);
        ok = std::fabs(got - want) <= kUlps * std::ldexp(1.0, ulp);
    }
    if (!ok) {
        ++g_failures;
        std::printf("FAIL %s(%a, %a) = %a, not %a\n", name, static_cast<double>(x), static_cast<double>(y),
                    static_cast<double>(got), want);
    }
}

// f on vectors of four, three and two, whose lanes take different arguments
template <class V4, class V3, class V2, class F, class D>
void unary(const char* name, F f, D want) {
    constexpr int kCount = 4000;
    const auto arg = [](int i) { return i < kSpecials ? kSpecial[i] : ordinary(i); };
    for (int i = 0; i < kCount; ++i) {
        const float x[4] = {arg(i), arg(i + 1), arg(i + 2), arg(i + 3)};
        const V4 r4 = f(V4(x[0], x[1], x[2], x[3]));
        const V3 r3 = f(V3(x[0], x[1], x[2]));
        const V2 r2 = f(V2(x[0], x[1]));
        for (int k = 0; k < 4; ++k) {
            const double w = want(static_cast<double>(x[k]));
            check(name, x[k], 0.0f, r4[k], w);
            if (k < 3) check(name, x[k], 0.0f, r3[k], w);
            if (k < 2) check(name, x[k], 0.0f, r2[k], w);
        }
        // one argument in all lanes, so that no other lane chooses the path
        check(name, x[0], 0.0f, f(V4(x[0], x[0], x[0], x[0]))[3], want(static_cast<double>(x[0])));
    }
}

template <class F, class D>
void binary(const char* name, F f, D want) {
    for (const float x : kSpecial)
        for (const float y : kSpecial) {
            check(name, x, y, f(x, y, 0.75f, 1.25f), want(x, y));
            check(name, x, y, f(x, y, x, y), want(x, y));
        }
    for (int i = 0; i < 20000; ++i) {
        const float x = ordinary(i), y = ordinary(i * 7 + 3);
        check(name, x, y, f(x, y, 0.75f, 1.25f), want(x, y));
    }
}

double shader_pow(float x, float y) {
    if (y == 2.0f) return static_cast<double>(x) * x;
    if (!(x >= 0.0f) || std::isnan(y)) return kNan;
    return std::pow(std::fabs(static_cast<double>(x)), static_cast<double>(y));
}
double dxil_atan2(float y, float x) {
    if (y == 0.0f && x <= 0.0f) return x == 0.0f ? 1.5707963267948966 : 3.141592653589793;
    if (std::isinf(y) && std::isinf(x)) return kNan;
    return std::atan2(static_cast<double>(y), static_cast<double>(x));
}

}  // namespace

void test_transcendental() {
#define SM_HLSL_UNARY(fn)                                                        \
    unary<h::float4, h::float3, h::float2>(#fn, [](auto v) { return h::fn(v); }, \
                                           [](double x) { return std::fn(x); })
#define SM_GLSL_UNARY(fn)                                               \
    unary<g::vec4, g::vec3, g::vec2>(#fn, [](auto v) { return g::fn(v); }, \
                                     [](double x) { return std::fn(x); })
    SM_HLSL_UNARY(exp);
    SM_HLSL_UNARY(exp2);
    SM_HLSL_UNARY(log);
    SM_HLSL_UNARY(log2);
    SM_HLSL_UNARY(log10);
    SM_HLSL_UNARY(sin);
    SM_HLSL_UNARY(cos);
    SM_HLSL_UNARY(tan);
    SM_HLSL_UNARY(asin);
    SM_HLSL_UNARY(acos);
    SM_HLSL_UNARY(atan);
    SM_HLSL_UNARY(sinh);
    SM_HLSL_UNARY(cosh);
    SM_HLSL_UNARY(tanh);
    SM_GLSL_UNARY(asinh);
    SM_GLSL_UNARY(acosh);
    SM_GLSL_UNARY(atanh);
#undef SM_HLSL_UNARY
#undef SM_GLSL_UNARY
    unary<h::float4, h::float3, h::float2>(
        "sincos s", [](auto v) { decltype(v) s, c; h::sincos(v, s, c); return s; },
        [](double x) { return std::sin(x); });
    unary<h::float4, h::float3, h::float2>(
        "sincos c", [](auto v) { decltype(v) s; h::sincos(v, s, v); return v; },
        [](double x) { return std::cos(x); });

    binary("pow", [](float x, float y, float a, float b) { return float(h::pow(h::float3(x, a, a), h::float3(y, b, b)).x); },
           shader_pow);
    binary("pow scalar", [](float x, float y, float, float) { return float(h::pow(h::float2(x, 0.75f), y).x); }, shader_pow);
    binary("atan2", [](float y, float x, float a, float b) { return float(h::atan2(h::float4(a, a, a, y), h::float4(b, b, b, x)).w); },
           dxil_atan2);
    binary("atan", [](float y, float x, float a, float b) { return float(g::atan(g::vec2(y, a), g::vec2(x, b)).x); },
           [](float y, float x) { return std::atan2(static_cast<double>(y), static_cast<double>(x)); });
}
