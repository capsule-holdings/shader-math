// The opt-in headers hlsl_syntax_begin.hpp / glsl_syntax_begin.hpp: shader code
// with s.xxx, s % t, in / inout, precision qualifiers and loop attributes.
#include <type_traits>

#include <shader_math/syntax.hpp>

#include "framework.hpp"

#define loop outer_macro  // the headers restore what was there

namespace hlsl_code {
using namespace shader_math::hlsl;
#include <shader_math/hlsl_syntax_begin.hpp>

static const float PI = 3.14159265;
static const float weights[3] = {0.5, 0.25, 0.25};
struct Light {
    float3 color;
    float intensity;
};

float luminance(in float3 c) { return dot(c, float3(0.2126, 0.7152, 0.0722)); }
float3 desaturate(float3 c, float k) {
    float luma = luminance(c);
    return lerp(c, luma.xxx, k);
}
float3 gray(float s, float3 c) { return s.xxx * c + (s * 2.0 + 1.0).xxx - s.rrr; }
float2 wrap(float s, float t) {
    float r = s % t;
    s %= 2.0;
    return float2(r, s) + s.xx % 1;
}
void bump(inout(float3) p, out(float) len, float k) {
    p *= k;
    p.x += k;
    len = length(p);
}
float control(float s, float t, int n, float3 v) {
    precise float r = s * 2.0 + t / 3.0;
    r += 1;
    r = -r;
    r++;
    if (r < s && s != 0.0) r = max(r, 0.0) * pow(s, 2.0);
    r += s > t ? s : 1.0;
    r += s > t ? 0 : t;
    r += t < s ? s : float(dot(v, v));
    r += s > t ? v.x : s;
    [unroll] for (int i = 0; i < n; i++) r += weights[i] * v[i];
    [branch] if (r > t || !s) r = saturate(r);
    float whole;
    r += modf(s, whole) + whole;
    float sn, cs;
    sincos(s, sn, cs);
    return r + sn * sn + cs * cs + v.y * s - s * v.z + 2 * s + n * s;
}
float3 matrices(row_major float3x3 m, float3 v, float s) {
    float3x3 q = m * s;
    q[1][2] = s;
    float3 w = mul(q, v) / s;
    w.y = s;
    w.xz *= s;
    w += s;
    float d = determinant(q), e = q[0][1];
    Light l = {w, d};
    l.intensity *= e + 1.0;
    return float3(l.intensity, l.color.yz) + float3(float2(s, 1.0), float(int(s)));
}
float first(float4 v) { return float(v); }
int truncated(float s) {
    int i = int(s);
    i += s;
    return i;
}
#if defined(SHADER_MATH_NO_OPERATOR_NAMES)
bool3 both(float3 a, float3 b) { return or(and(a > 1.0, b > 1.0), a == b); }
bool one(float s, float t) { return and(s > 1.0, t); }
#endif
float mixed_types(float s, double3 d, uint3 u) { return float(s * d.x) + u.y * s; }

#include <shader_math/syntax_end.hpp>
}  // namespace hlsl_code

namespace glsl_code {
using namespace shader_math::glsl;
#include <shader_math/glsl_syntax_begin.hpp>

precision highp float;
precision mediump int;
const float PI = 3.14159265;

lowp vec3 gray(in highp float s, const in vec3 c) { return s.xxx * c + (s * 2.0).rrr; }
void bump(inout(vec3) p, out(float) len) {
    p *= 2.0;
    len = length(p);
}
float noise(vec2 p, float t) {
    float f = fract(sin(dot(p, vec2(12.9898, 78.233))) * 43758.5453);
    f = mix(f, t, 0.5) + clamp(t, 0.0, 1.0) + smoothstep(0.0, 1.0, t) + mod(t, 2.0);
    if (t > 0.5 && f != 0.0) f = max(f, 0.0) * pow(t, 2.0) + step(t, f);
    f += t > 0.5 ? t : 1.0;
    f += t > 0.5 ? p.x : t;
    for (int i = 0; i < 3; i++) f += float(i) * t;
    return f / 4.0 - 1.0 / (t + 1.0) + PI;
}
vec4 first(vec3 v, mat3 m, bvec2 b) { return vec4(float(v), float(v.zy), float(m), float(b)); }
mat3 rotation(float a) {
    float s = sin(a), c = cos(a);
    return mat3(c, s, 0.0, -s, c, 0.0, 0.0, 0.0, 1.0) * a;
}

#include <shader_math/syntax_end.hpp>
}  // namespace glsl_code

// every word is back
static_assert(std::is_same_v<float, decltype(1.0f)>);

void test_syntax() {
    {
        using namespace shader_math::hlsl;
        namespace c = hlsl_code;
        const float3 v(1.0f, 2.0f, 3.0f);
        CHECK(all(c::desaturate(v, 1.0f) == float3(dot(v, float3(0.2126f, 0.7152f, 0.0722f)))));
        CHECK(all(c::gray(2.0f, v) == float3(5.0f, 7.0f, 9.0f)));
        CHECK(all(c::wrap(5.5f, 4.0f) == float2(2.0f, 2.0f)));
        float3 p = v;
        decltype(c::first(float4(0.0f))) len;
        c::bump(p, len, 2.0f);
        CHECK(all(p == float3(4.0f, 4.0f, 6.0f)) && static_cast<float>(len) == length(p));
        CHECK(static_cast<float>(c::first(float4(7.0f, 1.0f, 2.0f, 3.0f))) == 7.0f);
        CHECK(c::truncated(2.75f) == 4);
        CHECK(static_cast<float>(c::mixed_types(2.0f, double3(0.5, 0.0, 0.0), uint3(1u, 3u, 0u))) == 7.0f);
        const float3x3 m(1, 0, 0, 0, 1, 0, 0, 0, 1);
        CHECK(all(isfinite(c::matrices(m, v, 2.0f))));
        CHECK(static_cast<float>(c::control(1.5f, 0.5f, 3, v)) > 0.0f);
        CHECK(static_cast<float>(c::PI) == 3.14159265f);
#if defined(SHADER_MATH_NO_OPERATOR_NAMES)
        const bool3 b = c::both(v, float3(1.0f, 5.0f, 1.0f));
        CHECK(b[0] && b[1] && !b[2]);
        const bool3 w = or(and(double3(1.0, 0.0, 2.0), int64_t3(1, 1, 0)), uint16_t3(0, 0, 1));
        const bool2x2 m2 = and(float2x2(1, 0, 2, 3), true);
        CHECK(w[0] && !w[1] && w[2] && and(1, 2.5) && !or(0, false));
        CHECK(m2[0][0] && !m2[0][1] && m2[1][0] && m2[1][1]);
        CHECK(c::one(2.0f, 0.5f) && !c::one(2.0f, 0.0f) && !c::one(1.0f, 1.0f));
#endif
    }
    {
        using namespace shader_math::glsl;
        namespace c = glsl_code;
        CHECK(c::gray(2.0f, vec3(1.0f, 2.0f, 3.0f)) == vec3(6.0f, 8.0f, 10.0f));
        vec3 p(1.0f, 2.0f, 2.0f);
        decltype(c::noise(vec2(0.0f), 1.0f)) len;
        c::bump(p, len);
        CHECK(p == vec3(2.0f, 4.0f, 4.0f) && static_cast<float>(len) == 6.0f);
        CHECK(static_cast<float>(c::noise(vec2(0.25f, 0.5f), 0.75f)) > 0.0f);
        CHECK(c::first(p, mat3(5.0f), bvec2(true, false)) == vec4(2.0f, 4.0f, 5.0f, 1.0f));
        CHECK(c::rotation(0.0f) == mat3(0.0f));
    }
#if defined(SHADER_MATH_NO_OPERATOR_NAMES)
    {
        using namespace shader_math::glsl;
        CHECK(not(bvec2(true, false)) == bvec2(false, true));
    }
#endif
    constexpr int outer_macro = 1;
    constexpr int in = loop, precise = 2, highp = 3, unroll = 4;
    static_assert(in + precise + highp + unroll == 10);
}
