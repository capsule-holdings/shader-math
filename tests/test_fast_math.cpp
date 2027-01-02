// Built with -ffast-math (/fp:fast), under which the compiler takes `x == inf`
// for false: finite values have to give the same results as without it, and the
// classification functions look at the bits.
#include <shader_math/shader_math.hpp>

#include <cmath>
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

// steps that only work in the order they are written in: rounding to an integer
// by adding 2^52, and the sums that hold the digits a reduction leaves
void test_kernels() {
    namespace h = shader_math::hlsl;
    double worst = 0.0;
    for (int i = 1; i < 2000; ++i) {
        volatile float in = static_cast<float>(i) * 0.0117f;
        const float x = in;
        const h::float4 v(x, -x, x * 0.1f, x + 0.5f);
        const h::float4 e = h::exp2(v), n = h::exp(v), p = h::pow(h::abs(v), 1.37f), l = h::log2(h::abs(v)), s = h::sin(v),
                        c = h::tanh(v), a = h::atan(v), o4 = h::cos(v), t = h::atan2(v, v.wzyx);
        for (int k = 0; k < 4; ++k) {
            const double d = static_cast<double>(static_cast<float>(v[k])), m = std::fabs(d);
            const double off[9] = {
                e[k] / std::exp2(d) - 1.0, n[k] / std::exp(d) - 1.0, p[k] / std::pow(m, static_cast<double>(1.37f)) - 1.0,
                l[k] - std::log2(m),       s[k] - std::sin(d),       c[k] - std::tanh(d),
                a[k] - std::atan(d),       o4[k] - std::cos(d),
                t[k] - std::atan2(d, static_cast<double>(static_cast<float>(v[3 - k])))};
            for (const double o : off) worst = std::fabs(o) > worst ? std::fabs(o) : worst;
        }
        // two components have kernels of their own with AVX2
        const h::float2 w = v.xy, e2 = h::exp2(w), s2 = h::sin(w), c2 = h::cos(w);
        for (int k = 0; k < 2; ++k)
            for (const float o : {e2[k] / e[k] - 1.0f, s2[k] - s[k], c2[k] - o4[k]})
                worst = std::fabs(static_cast<double>(o)) > worst ? std::fabs(static_cast<double>(o)) : worst;
    }
    CHECK(worst < 1e-6);

    bool ok = true;
    for (int i = -3000; i < 3000; ++i) {
        volatile std::int64_t x = std::int64_t{1234567891} * i, y = i % 2 == 0 ? 7 : -1000;
        volatile std::int32_t z = 700001 * i, w = i % 2 == 0 ? 7 : -1000;
        const std::int64_t a = x, b = y;
        const std::int32_t c = z, d = w;
        const h::int64_t4 q = h::int64_t4(a, b, a + 1, a - 1) / b, r = h::int64_t4(a, b, a + 1, a - 1) % b;
        const h::int64_t4 each = h::int64_t4(a, b, a + 1, a - 1) / h::int64_t4(b, a == 0 ? 1 : a, 7, b);
        const h::int4 u = h::int4(c, d, c + 1, c - 1) / d, t = h::int4(c, d, c + 1, c - 1) % d;
        ok = ok && q.x == a / b && q.y == 1 && q.z == (a + 1) / b && q.w == (a - 1) / b && r.x == a % b && r.z == (a + 1) % b &&
             r.w == (a - 1) % b && each.x == a / b && each.y == b / (a == 0 ? 1 : a) && each.z == (a + 1) / 7 && u.x == c / d &&
             u.z == (c + 1) / d && u.w == (c - 1) / d && t.x == c % d && t.y == 0 && t.w == (c - 1) % d;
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
#if defined(SHADER_MATH_HAS_HALF)
    {
        // the steps of the half functions keep their rounding
        namespace d = shader_math::detail;
        namespace h = shader_math::hlsl;
        bool ok = true;
        for (int n = 1; n < 2000; ++n) {
            const float a = d::half_bits::to_f32(d::half_bits::from_f32(static_cast<float>(n) * 0.0371f));
            const float want = d::half_bits::to_f32(d::half_bits::from_f32(a * a));
            const h::half3 v(a, 0.0f, 0.0f);
            ok = ok && static_cast<float>(h::dot(v, v)) == want && static_cast<float>(h::half(h::normalize(v).x)) > 0.99f;
        }
        CHECK(ok);
        // the functions of one argument stay within 0.51 of the last place
        int far = 0;
        for (unsigned b = 0; b < 0x7C00u; b += 3) {
            h::half3 v;
            double x[3];
            for (unsigned i = 0; i < 3; ++i) {
                const float f = d::half_bits::to_f32(static_cast<unsigned short>(b + i < 0x7C00u ? b + i : 0u));
                v[int(i)] = h::half(f), x[i] = static_cast<double>(f);
            }
            const auto near = [&far](h::half g, double want) {
                if (std::fabs(want) >= 65504.0) return;
                int e;
                std::frexp(want, &e);
                if (std::fabs(static_cast<double>(static_cast<float>(g)) - want) > std::ldexp(0.51, (e < -13 ? -13 : e) - 11)) ++far;
            };
            const h::half3 s = h::sin(v), c = h::cos(v), t = h::tan(v), a = h::atan(v), e = h::exp2(v), q = h::tanh(v),
                           l = h::log2(h::max(v, h::half3(h::half(1e-6f))));
            for (int i = 0; i < 3; ++i) {
                near(s[i], std::sin(x[i])), near(c[i], std::cos(x[i])), near(t[i], std::tan(x[i])), near(a[i], std::atan(x[i]));
                near(e[i], std::exp2(x[i])), near(q[i], std::tanh(x[i]));
                if (x[i] > 1e-5) near(l[i], std::log2(x[i]));
            }
        }
        CHECK(far == 0);
        const h::half3 huge(d::half_bits::to_f32(0x7C00), d::half_bits::to_f32(0xFC00), 1.0f);
        const h::half3 angle = h::atan(huge);
        CHECK(static_cast<float>(h::half(angle.x)) > 1.57f && static_cast<float>(h::half(angle.y)) < -1.57f);
    }
#endif
    test_hlsl();
    test_glsl();
    test_remainders();
    test_kernels();
    std::printf("[shader-math] fast-math: %d checks, %d failures\n", g_checks, g_failures);
    return g_failures == 0 ? 0 : 1;
}
