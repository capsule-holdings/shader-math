// A translation unit that includes glsl.hpp and nothing else of the library:
// nothing it uses may need an HLSL type (there are none here).
#include <shader_math/glsl.hpp>

#include "framework.hpp"

void test_glsl_only() {
    using namespace shader_math::glsl;
    volatile float vs = 2.0f;
    const float s = vs;
    const mat4 a(1.0f);
    const mat4 b = a * s;
    const mat4 c = s * a + mat4(s);
    CHECK(b[3][3] == 2.0f && c[0][0] == 4.0f && c[0][1] == 0.0f);
    const mat2 d(a);
    const mat3 e = mat3(d) * s;
    const mat4 f(e);
    CHECK(d[1][1] == 1.0f && e[2][2] == 2.0f && e[0][0] == 2.0f && f[3][3] == 1.0f);
    const vec4 v = b * vec4(1.0f, 0.0f, 0.0f, 1.0f);
    CHECK(v.x == 2.0f && v.w == 2.0f);
    CHECK(length(-s) == 2.0f && normalize(-s) == -1.0f && distance(s, 5.0f) == 3.0f);
    CHECK(abs(-s) == 2.0f && clamp(s, 0.0f, 1.0f) == 1.0f && mix(s, 4.0f, 0.5f) == 3.0f);
    CHECK(dot(s, 3.0f) == 6.0f && max(s, 3.0f) == 3.0f && step(1.0f, s) == 1.0f);
    float whole;
    CHECK(shader_math::glsl::modf(2.5f, whole) == 0.5f && whole == 2.0f);
    const ivec3 k = ivec3(7, 8, 9) / 2;
    const bvec3 m = greaterThan(k, ivec3(3));
    CHECK(k.x == 3 && !m.x && m.y && any(m) && !all(m));
    CHECK(mix(vec3(0.0f), vec3(1.0f), m) == vec3(0.0f, 1.0f, 1.0f));
}
