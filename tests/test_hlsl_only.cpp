// A translation unit that includes hlsl.hpp and nothing else of the library:
// nothing it uses may need a GLSL type (there are none here).
#include <shader_math/hlsl.hpp>

#include "framework.hpp"

void test_hlsl_only() {
    using namespace shader_math::hlsl;
    volatile float vs = 2.0f;
    const float s = vs;
    const float4x4 a(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f);
    // matrix with scalar: the scalar becomes a matrix
    const float4x4 b = a * s;
    const float4x4 c = s * a + 1.0f;
    CHECK(b[3][3] == 32.0f && c[0][0] == 3.0f);
    const float2x2 d(a);
    const float2x2 e = (float2x2)a * s;
    const float3x2 f = float3x2(float3x3(a));
    CHECK(d[1][1] == 6.0f && e[1][0] == 10.0f && f[2][1] == 10.0f);
    const float4 v = mul(a, float4(1.0f, 0.0f, 0.0f, 1.0f));
    CHECK(v.x == 5.0f && v.w == 29.0f);
    // functions on plain scalars
    CHECK(length(-s) == 2.0f && distance(s, 5.0f) == 3.0f);
    CHECK(float(normalize(-s)) == -1.0f);
    CHECK(abs(-s) == 2.0f && clamp(s, 0.0f, 1.0f) == 1.0f && saturate(s) == 1.0f && lerp(s, 4.0f, 0.5f) == 3.0f);
    CHECK(dot(s, 3.0f) == 6.0f && max(s, 3) == 3.0f && step(1.0f, s) == 1.0f);
    float whole;
    CHECK(modf(2.5f, whole) == 0.5f && whole == 2.0f);
    const int3 k = int3(7, 8, 9) / 2;
    const bool3 m = k > 3;
    CHECK(k.x == 3 && !m.x && m.y && any(m) && !all(m));
    CHECK(all(select(m, float3(1.0f, 1.0f, 1.0f), float3(0.0f, 0.0f, 0.0f)) == float3(0.0f, 1.0f, 1.0f)));
}
