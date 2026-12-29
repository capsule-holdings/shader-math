#include <shader_math/shader_math.hpp>
#include <cstdio>
using namespace shader_math::glsl;
#define NI __declspec(noinline)
NI void p_clamp(const vec4& qf4, const vec2& qf2, const i16vec4& ps4, vec2& r) { r = clamp(uvec2(qf4.yx), ps4.wx, uvec2(qf2)); }
NI void p_swz(const i16vec4& ps4, i16vec2& r) { r = ps4.wx; }
NI void p_lo(const i16vec4& ps4, uvec2& r) { r = uvec2(ps4.wx); }
NI void p_max(const uvec2& x, const i16vec4& ps4, uvec2& r) { r = max(x, ps4.wx); }
NI void p_minmax(const uvec2& x, const uvec2& lo, const uvec2& hi, uvec2& r) { r = clamp(x, lo, hi); }
NI void p_pack(int qi1, const ivec4& pi4, ivec2& r) { r = ivec2(qi1, pi4.z); }
NI void p_pack4(const vec2& a, int qi1, const ivec4& pi4, vec4& r) { r = vec4(a, ivec2(qi1, pi4.z)); }
int main() {
    volatile float f[6] = {-2.27708888f, -0.869125366f, -2.8f, -1.29f, 2.42633557f, -0.930526137f};
    volatile short s[4] = {-18, -5, 16, -14};
    volatile int i[5] = {12, 10, -13, 12, 12};
    vec4 qf4(f[0], f[1], f[2], f[3]); vec2 qf2(f[4], f[5]);
    i16vec4 ps4; ps4.x = s[0]; ps4.y = s[1]; ps4.z = s[2]; ps4.w = s[3];
    ivec4 pi4(i[0], i[1], i[2], i[3]);
    vec2 r; p_clamp(qf4, qf2, ps4, r); printf("clamp %g %g (2 0)\n", r.x + 0.0f, r.y + 0.0f);
    i16vec2 w; p_swz(ps4, w); printf("swz %d %d (-14 -18)\n", int(w.x), int(w.y));
    uvec2 u; p_lo(ps4, u); printf("lo %u %u (4294967282 4294967278)\n", uint(u.x), uint(u.y));
    p_max(uvec2(qf4.yx), ps4, u); printf("max %u %u (4294967282 4294967278)\n", uint(u.x), uint(u.y));
    uvec2 x(qf4.yx), h(qf2), l(ps4.wx); printf("x %u %u h %u %u\n", uint(x.x), uint(x.y), uint(h.x), uint(h.y));
    p_minmax(x, l, h, u); printf("minmax %u %u (2 0)\n", uint(u.x), uint(u.y));
    ivec2 k; p_pack(i[4], pi4, k); printf("pack %d %d (12 -13)\n", int(k.x), int(k.y));
    vec4 v; p_pack4(qf2, i[4], pi4, v); printf("pack4 %g %g (12 -13)\n", v.z + 0.0f, v.w + 0.0f);
}
