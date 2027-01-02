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
// detail/simd_math.hpp computes vectors, unless an argument is outside its domain
constexpr double kSimdUlps = 0.52;
// Scalars, the arguments left out and the scalar backend call libm: glibc's tanh and UCRT's atanh reach 1.8
constexpr double kLibmUlps = 2.5;
#if defined(SHADER_MATH_HAS_SIMD_MATH)
constexpr bool kHasSimd = true;
#else
constexpr bool kHasSimd = false;
#endif

// The domains of simd_math's functions, as in detail/vec_transcendental.hpp
bool always(float) { return true; }
bool positive(float x) { return 0.0f < x && x < kInf; }
bool angle(float x) { return std::fabs(x) < 1048576.0f; }
bool below_1e30(float x) { return std::fabs(x) < 1e30f; }
bool from_one(float x) { return 1.0f <= x && x < 1e30f; }
bool below_one(float x) { return std::fabs(x) < 1.0f; }

const float kSpecial[] = {0.0f,  -0.0f, 1.0f,   -1.0f,  2.0f,   -2.0f,   0.5f,     -0.5f,    kInf,   -kInf,
                          kNan,  1e-45f, -1e-45f, 1e-38f, 3e38f, -3e38f, 1.0e-20f, 1048575.0f, 1048576.0f, 5e6f,
                          88.8f, -88.8f, -104.0f, 127.9f, -149.5f, 0.99999994f, 1.0000001f, 0.41421357f, 2.4142137f};
constexpr int kSpecials = static_cast<int>(std::size(kSpecial));

// sign * 2^e with e in [-24, 24): every exponent, with varied digits
float ordinary(int i) {
    const float m = 1.0f + static_cast<float>((i * 2654435761u) >> 9) * 0x1.0p-23f;
    return (i & 1 ? -1.0f : 1.0f) * std::ldexp(m, i / 2 % 48 - 24);
}

void check(const char* name, float x, float y, float got, double want, bool simd) {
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
        ok = std::fabs(got - want) <= (simd && kHasSimd ? kSimdUlps : kLibmUlps) * std::ldexp(1.0, ulp);
    }
    if (!ok) {
        ++g_failures;
        std::printf("FAIL %s(%a, %a) = %a, not %a\n", name, static_cast<double>(x), static_cast<double>(y),
                    static_cast<double>(got), want);
    }
}

// f on vectors of four, three and two, whose lanes take different arguments, and on a scalar
template <class V4, class V3, class V2, class F, class D>
void unary(const char* name, F f, D want, bool (*domain)(float)) {
    constexpr int kCount = 4000;
    const auto arg = [](int i) { return i < kSpecials ? kSpecial[i] : ordinary(i); };
    for (int i = 0; i < kCount; ++i) {
        const float x[4] = {arg(i), arg(i + 1), arg(i + 2), arg(i + 3)};
        const V4 r4 = f(V4(x[0], x[1], x[2], x[3]));
        const V3 r3 = f(V3(x[0], x[1], x[2]));
        const V2 r2 = f(V2(x[0], x[1]));
        const bool simd3 = domain(x[0]) && domain(x[1]) && domain(x[2]);  // one lane outside takes all to libm
        for (int k = 0; k < 4; ++k) {
            const double w = want(static_cast<double>(x[k]));
            check(name, x[k], 0.0f, r4[k], w, simd3 && domain(x[3]));
            if (k < 3) check(name, x[k], 0.0f, r3[k], w, simd3);
            if (k < 2) check(name, x[k], 0.0f, r2[k], w, domain(x[0]) && domain(x[1]));
        }
        check(name, x[0], 0.0f, static_cast<float>(f(x[0])), want(static_cast<double>(x[0])), false);
        check(name, x[0], 0.0f, f(V2(x[0], x[0])).y, want(static_cast<double>(x[0])), domain(x[0]));
        // one argument in all lanes, so that no other lane chooses the path
        check(name, x[0], 0.0f, f(V4(x[0], x[0], x[0], x[0]))[3],
              want(static_cast<double>(x[0])), domain(x[0]));
    }
}

// simd: whether simd_math computes these arguments
template <class F, class D, class P>
void binary(const char* name, F f, D want, P simd) {
    for (const float x : kSpecial)
        for (const float y : kSpecial) {
            check(name, x, y, f(x, y, 0.75f, 1.25f), want(x, y), simd(x, y));
            check(name, x, y, f(x, y, x, y), want(x, y), simd(x, y));
        }
    for (int i = 0; i < 20000; ++i) {
        const float x = ordinary(i), y = ordinary(i * 7 + 3);
        check(name, x, y, f(x, y, 0.75f, 1.25f), want(x, y), simd(x, y));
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

// A component of an integer vector, and in HLSL of a double one, converts to float
template <class V, class F>
void component_in_float(const char* name, F f) {
    for (const float x : {-10.0f, -3.0f, -1.0f, 0.0f, 1.0f, 2.0f, 7.0f}) {
        const V v(static_cast<std::remove_cvref_t<decltype(V()[0])>>(x));
        const auto got = f(v.x);
        static_assert(std::is_same_v<std::remove_cvref_t<decltype(got)>, float>);
        const float want = f(static_cast<float>(v.x));
        const bool ok = got == want || (std::isnan(got) && std::isnan(want));
        if (!ok) std::printf("%s(%g): %.9g, not %.9g\n", name, static_cast<double>(x), static_cast<double>(got), static_cast<double>(want));
        CHECK(ok);
    }
}
void test_components() {
#define SM_HLSL_COMPONENT(f)                                              \
    component_in_float<h::int2>(#f, [](auto x) { return h::f(x); });      \
    component_in_float<h::double2>(#f, [](auto x) { return h::f(x); })
#define SM_GLSL_COMPONENT(f) component_in_float<g::ivec2>(#f, [](auto x) { return g::f(x); })
    SM_HLSL_COMPONENT(sin);
    SM_HLSL_COMPONENT(cos);
    SM_HLSL_COMPONENT(tan);
    SM_HLSL_COMPONENT(asin);
    SM_HLSL_COMPONENT(acos);
    SM_HLSL_COMPONENT(atan);
    SM_HLSL_COMPONENT(sinh);
    SM_HLSL_COMPONENT(cosh);
    SM_HLSL_COMPONENT(tanh);
    SM_HLSL_COMPONENT(exp);
    SM_HLSL_COMPONENT(exp2);
    SM_HLSL_COMPONENT(log);
    SM_HLSL_COMPONENT(log2);
    SM_HLSL_COMPONENT(log10);
    SM_GLSL_COMPONENT(sin);
    SM_GLSL_COMPONENT(cos);
    SM_GLSL_COMPONENT(tan);
    SM_GLSL_COMPONENT(asin);
    SM_GLSL_COMPONENT(acos);
    SM_GLSL_COMPONENT(atan);
    SM_GLSL_COMPONENT(sinh);
    SM_GLSL_COMPONENT(cosh);
    SM_GLSL_COMPONENT(tanh);
    SM_GLSL_COMPONENT(asinh);
    SM_GLSL_COMPONENT(acosh);
    SM_GLSL_COMPONENT(atanh);
    SM_GLSL_COMPONENT(exp);
    SM_GLSL_COMPONENT(exp2);
    SM_GLSL_COMPONENT(log);
    SM_GLSL_COMPONENT(log2);
#undef SM_HLSL_COMPONENT
#undef SM_GLSL_COMPONENT
    // ... and of two arguments
    component_in_float<h::int2>("pow", [](auto x) { return h::pow(2.5f, x); });
    component_in_float<h::double2>("pow", [](auto x) { return h::pow(2.5f, x); });
    component_in_float<g::ivec2>("pow", [](auto x) { return g::pow(2.5f, x); });
    component_in_float<h::int2>("atan2", [](auto x) { return h::atan2(x, 3.0f); });
    component_in_float<h::double2>("atan2", [](auto x) { return h::atan2(x, 3.0f); });
    component_in_float<g::ivec2>("atan", [](auto x) { return g::atan(x, 3.0f); });
    const h::int2 i(2, -3);
    const h::double2 d(2.0, -3.0);
    CHECK(h::pow(i.x, i.y) == 0.125f);
    CHECK(h::pow(d.x, d.y) == 0.125f);
    CHECK(h::atan2(i.x, i.y) == h::atan2(2.0f, -3.0f));
    CHECK(h::atan2(d.x, d.y) == h::atan2(2.0f, -3.0f));
}

}  // namespace

void test_transcendental() {
#define SM_HLSL_UNARY(fn, domain)                                                        \
    unary<h::float4, h::float3, h::float2>(#fn, [](auto v) { return h::fn(v); }, \
                                           [](double x) { return std::fn(x); }, domain)
#define SM_GLSL_UNARY(fn, domain)                                               \
    unary<g::vec4, g::vec3, g::vec2>(#fn, [](auto v) { return g::fn(v); }, \
                                     [](double x) { return std::fn(x); }, domain)
    SM_HLSL_UNARY(exp, always);
    SM_HLSL_UNARY(exp2, always);
    SM_HLSL_UNARY(log, positive);
    SM_HLSL_UNARY(log2, positive);
    SM_HLSL_UNARY(log10, positive);
    SM_HLSL_UNARY(sin, angle);
    SM_HLSL_UNARY(cos, angle);
    SM_HLSL_UNARY(tan, angle);
    SM_HLSL_UNARY(asin, always);
    SM_HLSL_UNARY(acos, always);
    SM_HLSL_UNARY(atan, always);
    SM_HLSL_UNARY(sinh, always);
    SM_HLSL_UNARY(cosh, always);
    SM_HLSL_UNARY(tanh, always);
    SM_GLSL_UNARY(asinh, below_1e30);
    SM_GLSL_UNARY(acosh, from_one);
    SM_GLSL_UNARY(atanh, below_one);
#undef SM_HLSL_UNARY
#undef SM_GLSL_UNARY
    unary<h::float4, h::float3, h::float2>(
        "sincos s", [](auto v) { decltype(v) s, c; h::sincos(v, s, c); return s; },
        [](double x) { return std::sin(x); }, angle);
    unary<h::float4, h::float3, h::float2>(
        "sincos c", [](auto v) { decltype(v) s; h::sincos(v, s, v); return v; },
        [](double x) { return std::cos(x); }, angle);

    const auto by_libm = [](float, float) { return false; };
    const auto pow_domain = [](float x, float y) { return positive(x) && std::isfinite(y); };
    const auto atan2_domain = [](float y, float x) { return !(y == 0.0f && x == 0.0f) && !(std::isinf(y) && std::isinf(x)); };
    const auto atan2_want = [](float y, float x) { return std::atan2(static_cast<double>(y), static_cast<double>(x)); };
    binary("pow", [](float x, float y, float a, float b) { return float(h::pow(h::float3(x, a, a), h::float3(y, b, b)).x); },
           shader_pow, pow_domain);
    binary("pow 2", [](float x, float y, float, float) { return float(h::pow(h::float2(0.75f, x), y).y); }, shader_pow,
           pow_domain);
    binary("pow scalar", [](float x, float y, float, float) { return float(h::pow(x, y)); }, shader_pow, by_libm);
    binary("atan2", [](float y, float x, float a, float b) { return float(h::atan2(h::float4(a, a, a, y), h::float4(b, b, b, x)).w); },
           dxil_atan2, atan2_domain);
    binary("atan2 2", [](float y, float x, float a, float b) { return float(h::atan2(h::float2(a, y), h::float2(b, x)).y); },
           dxil_atan2, atan2_domain);
    binary("atan2 scalar", [](float y, float x, float, float) { return float(h::atan2(y, x)); }, dxil_atan2, by_libm);
    binary("atan", [](float y, float x, float a, float b) { return float(g::atan(g::vec2(y, a), g::vec2(x, b)).x); },
           atan2_want, atan2_domain);
    binary("atan scalar", [](float y, float x, float, float) { return float(g::atan(y, x)); }, atan2_want, by_libm);
    test_components();
}
