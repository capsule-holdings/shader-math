// Built with -ffast-math (/fp:fast), under which the compiler takes `x == inf`
// for false: finite values have to give the same results as without it, and the
// classification functions look at the bits.
#include <shader_math/shader_math.hpp>

#include <cstdint>
#include <cstring>

#include "framework.hpp"

#if !defined(SHADER_MATH_FINITE_MATH)
#  error "SHADER_MATH_FINITE_MATH is not defined for this compiler's fast-math"
#endif

namespace {
// values the compiler does not know
template <class T, class B>
T from_bits(B bits) {
    volatile B b = bits;
    const B c = b;
    T v;
    static_assert(sizeof v == sizeof c);
    std::memcpy(&v, &c, sizeof v);
    return v;
}
bool near_to(float a, float b) { return a - b < 1e-3f && b - a < 1e-3f; }

void test_hlsl() {
    using namespace shader_math::hlsl;
    volatile float in[4] = {1.25f, -2.5f, 0.0f, 3e38f};
    const float4 v(in[0], in[1], in[2], in[3]);
    CHECK(all(shader_math::hlsl::isfinite(v)));
    CHECK(!any(shader_math::hlsl::isinf(v)) && !any(shader_math::hlsl::isnan(v)));
    const bool4 n = shader_math::hlsl::isnormal(v);
    CHECK(n.x && n.y && !n.z && n.w);

    const float4 e(from_bits<float>(0x7F800000u), from_bits<float>(0xFF800000u), from_bits<float>(0x7FC00000u),
                   from_bits<float>(0x00000001u));
    const bool4 inf = shader_math::hlsl::isinf(e), nan = shader_math::hlsl::isnan(e);
    const bool4 fin = shader_math::hlsl::isfinite(e), nor = shader_math::hlsl::isnormal(e);
    CHECK(inf.x && inf.y && !inf.z && !inf.w);
    CHECK(!nan.x && !nan.y && nan.z && !nan.w);
    CHECK(!fin.x && !fin.y && !fin.z && fin.w);
    CHECK(!any(nor));

    // two zeros: finite arguments and a finite result, at every width
    volatile float zs[3] = {0.0f, -1.0f, 1.0f};
    const float3 y3(zs[0], zs[0], zs[2]), x3(zs[0], zs[1], zs[0]);
    const float3 t3 = shader_math::hlsl::atan2(y3, x3);
    const float2 t2 = shader_math::hlsl::atan2(y3.xy, x3.xy);
    // (on the bits: near_to takes a NaN for near under fast-math)
    CHECK(!any(shader_math::hlsl::isnan(t3)) && !any(shader_math::hlsl::isnan(t2)));
    CHECK(near_to(t3.x, 1.5707964f) && near_to(t3.y, 3.1415927f) && near_to(t3.z, 1.5707964f));
    CHECK(near_to(t2.x, 1.5707964f) && near_to(t2.y, 3.1415927f));

    float4 whole;
    const float4 part = shader_math::hlsl::modf(v, whole);
    CHECK(near_to(part.x, 0.25f) && near_to(part.y, -0.5f) && whole.x == 1.0f && whole.y == -2.0f);

#if defined(SHADER_MATH_HAS_HALF)
    const half3 h = half3(float3(in[0], in[1], in[2]));
    CHECK(all(shader_math::hlsl::isfinite(h)) && !any(shader_math::hlsl::isinf(h)));
    const bool3 hn = shader_math::hlsl::isnormal(h);
    CHECK(hn.x && hn.y && !hn.z);
#endif
}

// a quotient just below an integer must not leave the whole divisor
void test_remainders() {
    bool ok = true;
    for (int k = 1; k < 200; ++k)
        for (int n = 1; n < 6; ++n) {
            volatile float d = static_cast<float>(k), x = static_cast<float>(k * n);
            const shader_math::hlsl::float4 a(x, -x, x, x), b(d, d, -d, d);
            const shader_math::glsl::vec4 c(x, -x, x, x), e(d, d, -d, d);
            const shader_math::glsl::dvec2 f(x, -x), g(d, d);
            ok = ok && all(shader_math::hlsl::fmod(a, b) == 0.0f) && shader_math::glsl::mod(c, e) == shader_math::glsl::vec4(0.0f) &&
                 shader_math::glsl::mod(f, g) == shader_math::glsl::dvec2(0.0);
        }
    CHECK(ok);
}

void test_glsl() {
    using namespace shader_math::glsl;
    volatile float in[4] = {1.25f, -2.5f, 0.0f, 7.75f};
    const vec4 v(in[0], in[1], in[2], in[3]);
    CHECK(!any(shader_math::glsl::isinf(v)) && !any(shader_math::glsl::isnan(v)));
    vec4 whole;
    const vec4 part = shader_math::glsl::modf(v, whole);
    CHECK(near_to(part.x, 0.25f) && near_to(part.y, -0.5f) && part.z == 0.0f && near_to(part.w, 0.75f));
    CHECK(whole.x == 1.0f && whole.y == -2.0f && whole.z == 0.0f && whole.w == 7.0f);
    float w;
    CHECK(near_to(shader_math::glsl::modf(v.x, w), 0.25f) && w == 1.0f);

    const dvec3 d(from_bits<double>(std::uint64_t(0x7FF0000000000000)), from_bits<double>(std::uint64_t(0x7FF8000000000000)),
                  double(in[0]));
    const bvec3 inf = shader_math::glsl::isinf(d), nan = shader_math::glsl::isnan(d);
    CHECK(inf.x && !inf.y && !inf.z && !nan.x && nan.y && !nan.z);
}
}  // namespace

int main() {
    test_hlsl();
    test_glsl();
    test_remainders();
    std::printf("[shader-math] fast-math: %d checks, %d failures\n", g_checks, g_failures);
    return g_failures == 0 ? 0 : 1;
}
