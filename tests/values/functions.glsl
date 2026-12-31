// Functions that function_cases.py calls next to glslang. Each group after a //@ is a source of its own;
// after a change, write function_refs/glsl.txt.xz again (docs/conformance.md).

//@ struct_ctor
struct Ray { vec3 o; vec3 d; };
vec3 f(float t) { Ray r = Ray(vec3(0), vec3(1, 2, 3)); return r.o + r.d * t; }

//@ struct_ctor_mixed
struct M { vec3 c; float r; int id; bool on; };
M f() { return M(vec3(1), 0.5, 3, true); }

//@ struct_ctor_int_arg
struct M { vec3 c; float r; };
M f() { return M(vec3(1), 1); }

//@ struct_ctor_comp
struct M { vec3 c; float r; };
M f(vec4 v) { return M(v.xyz, v.w); }

//@ struct_ctor_nested
struct A { vec2 uv; }; struct B { A a; mat3 m; };
B f(vec4 v) { return B(A(v.xy), mat3(1.0)); }

//@ struct_eq
struct A { vec2 uv; float k; };
bool f(A a, A b) { return a == b || a != b; }

//@ struct_array
struct A { vec2 uv; float k; };
float f(A a[2], int i) { a[i].uv.x += 1.0; a[0] = a[1]; return a[i].uv.x; }

//@ struct_inout
struct Hit { float t; vec3 n; };
struct Hit; SHADER_MATH_INOUT_TYPE(Hit);
void upd(inout Hit h, float t) { if (t < h.t) { h.t = t; h.n = vec3(0, 1, 0); } }
float f(Hit h) { upd(h, 1.0); return h.t; }

//@ struct_member_inout
struct Hit { float t; vec3 n; };
void g(inout float t, out vec3 n) { t *= 2.0; n = vec3(t); }
float f(Hit h) { g(h.t, h.n); return h.n.x; }

//@ array_brace
float f(int i) { float w[3] = { 0.25, 0.5, 0.25 }; return w[i]; }

//@ vec_length
int f(vec3 v, mat4 m) { return v.length() + m.length() + m[0].length(); }

//@ array_param
float sum(float a[4]) { float s = 0.0; for (int i = 0; i < 4; ++i) s += a[i]; return s; }
float f() { float a[4]; for (int i = 0; i < 4; i++) a[i] = float(i); return sum(a); }

//@ out_param
void sc(float x, out float s, out float c) { s = sin(x); c = cos(x); }
vec2 f(float x) { vec2 r; sc(x, r.x, r.y); return r; }

//@ out_col
void g(out vec3 v) { v = vec3(1); }
mat3 f(mat3 m) { g(m[1]); return m; }

//@ overload_vec
float g(vec2 v) { return v.x; } float g(vec3 v) { return v.y; } float g(vec4 v) { return v.z; }
float f(vec4 v) { return g(v.xy) + g(v.xyz) + g(v); }

//@ implicit_int_arg
float g(float x) { return x * 0.5; } vec2 h(vec2 x) { return x; }
float f(int i, uvec3 u) { return g(i) + g(u.x) + g(1) + h(ivec2(1, 2)).x; }

//@ ret_comp
float f(vec3 v) { return v.x; } int g(ivec3 v) { return v.y; } bool k(bvec2 b) { return b.y; } float h(ivec2 v) { return v.x; }

//@ ternary
float f(vec3 v, float s, bool b) { float a = b ? v.x : 0.0; float c = b ? 1.0 : v.y; float d = b ? s : v.z; return a + c + d; }

//@ ternary_vec
vec3 f(vec3 a, vec3 b, bool c) { vec3 r = c ? a : b; r += c ? a.xyz : b.zyx; r *= c ? a : 2.0 * b; return r; }

//@ ternary_chain
vec3 f(float t) { return t < 0.3 ? vec3(1, 0, 0) : t < 0.6 ? vec3(0, 1, 0) : vec3(0, 0, 1); }

//@ ternary_cmp
float f(vec3 v) { return (v.x > v.y) ? v.x : v.y; } float g(vec2 p) { return p.x < 0.5 ? 2.0 * p.x : 1.0 - p.y; }

//@ switch
float f(int i) { switch (i) { case 0: return 1.0; case 1: case 2: return 2.0; default: break; } return 0.0; }

//@ switch_comp
float f(ivec3 u) { switch (u.x) { case 0: return 1.0; default: return 2.0; } }

//@ loops
float f() { float s = 0.0; for (float t = 0.0; t < 1.0; t += 0.1) s += t; int n = 3; while (n-- > 0) s += 1.0; do { s -= 1.0; } while (s > 3.0); return s; }

//@ if_comp
float f(vec3 v, bvec3 b, ivec3 i) { if (b.x) return 1.0; if (v.x > 0.0 && b.y || !b.z) return 2.0; if (i.x == 3) return 3.0; return 0.0; }

//@ index
float f(vec4 v, ivec3 i, mat4 m, float a[4]) { return v[i.x] + m[i.y][i.z] + a[i.z] + a[i.x + 1]; }

//@ pack
uint f(vec4 c) { uvec4 u = uvec4(clamp(c, 0.0, 1.0) * 255.0 + 0.5); return u.x | (u.y << 8) | (u.z << 16) | (u.w << 24); }
vec4 g(uint p) { return vec4(p & 0xffu, (p >> 8) & 0xffu, (p >> 16) & 0xffu, p >> 24) / 255.0; }

//@ ggx
const float PI = 3.14159265359;
float D(float NoH, float a) { float a2 = a * a; float d = (NoH * a2 - NoH) * NoH + 1.0; return a2 / (PI * d * d); }
vec3 F(vec3 f0, float VoH) { return f0 + (1.0 - f0) * pow(1.0 - VoH, 5.0); }
vec3 L(vec3 n, vec3 l, vec3 v) { vec3 h = normalize(l + v); float NoH = max(dot(n, h), 0.0); return D(NoH, 0.5) * F(vec3(0.04), max(0.0, dot(v, h))); }

//@ srgb
vec3 f(vec3 c) { return mix(12.92 * c, 1.055 * pow(c, vec3(1.0 / 2.4)) - 0.055, greaterThan(c, vec3(0.0031308))); }

//@ mat_ctor
mat4 f(mat3 m, vec3 t) { mat4 r = mat4(m); r[3] = vec4(t, 1.0); r[0][0] *= 2.0; r[1].xyz = t; return r * mat4(1.0); }
mat4 g(vec3 t) { return mat4(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, t, 1); } mat3 h(mat4 m) { return mat3(m[0].xyz, m[1].xyz, m[2].xyz); }

//@ mat_nonsquare
mat2x3 f(mat3x2 m) { return transpose(m); } vec2 g(mat3x2 m, vec3 v) { return m * v; } mat3 h(mat2x3 a, mat3x2 b) { return a * b; }

//@ define
#define SQ(x) ((x) * (x))
#define saturate(x) clamp(x, 0.0, 1.0)
#define PI 3.14159265
float f(vec3 v) { return SQ(v.x) + saturate(v.y) + saturate(dot(v, v)) * PI; }

//@ const_param
float f(const in vec3 v, const float k) { return v.x * k; }

//@ proto
float g(vec3 v); float g(vec3 v) { return v.x; } float h(float, vec2);

//@ comma
float f(vec3 v) { float a = v.x, b = v.y, c; c = (a += 1.0, b * a); return c; }

//@ chain
vec3 f(vec3 v) { float a, b; a = b = v.x; v.xy = v.yz = vec2(a, b); v.x = v.y = 0.5; return v; }

//@ bool_vec
vec3 f(vec3 v) { bvec3 b = lessThan(v, vec3(0.5)); return vec3(b) + float(any(b)) + float(all(not(b))) + vec3(not(b)); }

//@ bool_ops
bool f(vec3 a, vec3 b) { return a == b || a.xy != b.xy && a.x == b.x; }

//@ int_ops
ivec2 f(int i, ivec3 id) { return ivec2(i % 4, i / 4) + id.xy * 2 - id.z + (id.xy >> 1) + (id.xy & 3); }

//@ int_float_ops
vec2 f(ivec2 p, ivec2 size, int i, float x) { return (vec2(p) + 0.5) / vec2(size) + i * x + p * 0.5 + float(i) / 2.0 + x * float(p.x); }

//@ int_conv
int f(vec3 v, bool b) { int i = int(v.x); uint u = uint(v.y); i += int(u) + int(b) + int(v.z * 2.0); return i; }

//@ float_ctor
float f(vec3 v, int i, bool b) { return float(v) + float(i) + float(b) + float(v.y); }

//@ vec_ctor
vec4 f(vec2 a, vec3 b, float s, ivec2 i) { return vec4(a, a) + vec4(b, 1) + vec4(s) + vec4(a, i) + vec4(b.xy, 0.5, s) + vec4(vec4(1.0).xyz, s); }

//@ literal
float f() { return 1.0f + .5 + 2. + 1e3 + 3.0e-2 + 1.; }

//@ fma_modf
float f(float x, vec3 v) { float ip; float fr = modf(x, ip); vec3 vi; vec3 vf = modf(v, vi); int e; float m = frexp(x, e); return fr + ip + vf.x + vi.y + ldexp(m, e) + fma(x, 2.0, 1.0); }

//@ bitfield
uint f(uint x) { uint r = bitfieldExtract(x, 4, 8); r = bitfieldInsert(r, 3u, 0, 2); return r + uint(bitCount(x)) + uint(findMSB(x)); }

//@ uadd
uint f(uint a, uint b) { uint c; uint s = uaddCarry(a, b, c); uint h, l; umulExtended(a, b, h, l); return s + c + h + l; }

//@ swizzle_sets
vec4 f(vec4 v) { v.rgb = v.bgr; v.st = v.ts; v.a = 1.0; v.xz *= 2.0; v.stp += 0.5; v.zw++; return v.wzyx; }

//@ matrix_index_loop
float f(mat4 m) { float s = 0.0; for (int c = 0; c < 4; c++) for (int r = 0; r < 4; ++r) s += m[c][r]; return s; }

//@ rotate2d
mat2 rot(float a) { float s = sin(a), c = cos(a); return mat2(c, -s, s, c); }
vec3 f(vec3 p, float t) { p.xz *= rot(t); p.xy = rot(t) * p.xy; p.yz = p.yz * rot(t); return p; }

//@ abs_min
vec3 f(vec3 p, float c) { p = mod(p + 0.5 * c, c) - 0.5 * c; p.x = abs(p.x) - 1.0; p.xy = mod(p.xy, vec2(2, 3)); return p; }

//@ names
vec3 f(vec3 color, vec3 normal, vec2 uv, float depth) { vec3 pos = color; float scale = 2.0, offset = 1.0; float index = 0.0; float y0 = 1.0, y1 = 2.0, j0 = 3.0, j1 = 0.0; return pos * scale + offset + index + y0 + y1 + j0 + j1; }

//@ shadow_builtin
float f(vec3 v) { float length = v.x; float dot = v.y; float step = 0.5; float min = 1.0; return length + dot + step + min; }

//@ isnan
vec3 f(vec3 v) { return any(isnan(v)) || isinf(v.x) ? vec3(0) : v; }

//@ quat
vec4 qmul(vec4 a, vec4 b) { return vec4(a.w * b.xyz + b.w * a.xyz + cross(a.xyz, b.xyz), a.w * b.w - dot(a.xyz, b.xyz)); }
vec3 rotq(vec4 q, vec3 v) { return v + 2.0 * cross(q.xyz, cross(q.xyz, v) + q.w * v); }

//@ light
struct Light { vec3 pos; vec3 color; float power; }; struct Mat { vec3 albedo; float rough; float metal; };
vec3 shade(const in Light l, const in Mat m, vec3 p, vec3 n, vec3 v) { vec3 L = normalize(l.pos - p); vec3 H = normalize(L + v); float nl = clamp(dot(n, L), 0., 1.); vec3 f0 = mix(vec3(0.04), m.albedo, m.metal); return (m.albedo * (1. - m.metal) / 3.14159 + f0 * pow(max(dot(n, H), 0.), 1. / (m.rough + 1e-3))) * l.color * l.power * nl; }
vec3 f(vec3 p) { Light l = Light(vec3(1), vec3(1, .9, .8), 2.); Mat m; m.albedo = vec3(.5); m.rough = .3; m.metal = 0.; return shade(l, m, p, vec3(0, 1, 0), vec3(0, 0, 1)); }

//@ light_array
struct Light { vec3 pos; vec3 color; };
vec3 f(Light ls[3], vec3 p, vec3 n) { vec3 c = vec3(0); for (int i = 0; i < 3; ++i) { vec3 d = ls[i].pos - p; float r = length(d); c += ls[i].color * max(dot(n, d / r), 0.) / (1. + r * r); } return c; }

//@ skin
vec4 f(mat4 b[4], ivec4 idx, vec4 w, vec3 p) { mat4 m = b[idx.x] * w.x + b[idx.y] * w.y; m += b[idx[2]] * w[2]; return m * vec4(p, 1.0); }

//@ gaussian
float g(float x, float s) { return exp(-(x * x) / (2.0 * s * s)) / (sqrt(2.0 * 3.14159) * s); } float f() { float t = 0.; const int R = 4; for (int i = -R; i <= R; ++i) t += g(float(i), 2.); return t; }

//@ mat3_rotaxis
mat3 rotX(float a) { float c = cos(a), s = sin(a); return mat3(1, 0, 0, 0, c, -s, 0, s, c); } mat4 rotA(vec3 v, float a) { v = normalize(v); float s = sin(a), c = cos(a), o = 1.0 - c; return mat4(o * v.x * v.x + c, o * v.x * v.y - v.z * s, o * v.z * v.x + v.y * s, 0.0, o * v.x * v.y + v.z * s, o * v.y * v.y + c, o * v.y * v.z - v.x * s, 0.0, o * v.z * v.x - v.y * s, o * v.y * v.z + v.x * s, o * v.z * v.z + c, 0.0, 0.0, 0.0, 0.0, 1.0); }
vec3 f(vec3 p) { return (rotA(vec3(0, 1, 0), .5) * vec4(rotX(.3) * p, 1)).xyz; }

//@ mat_idx
float f(mat4 m, int i) { m[i].xy += 1.; m[i][i] *= 2.; m[0] += m[1]; vec4 c = m[2]; return c.x + m[3].xyz.z + mat3(m)[1].y; }

//@ normalmat
vec3 f(mat4 m, vec3 n) { return normalize(mat3(transpose(inverse(m))) * n); }

//@ bvec_sel
vec3 f(vec3 a, vec3 b) { bvec3 c = greaterThan(a, b); if (all(c)) return a; if (any(equal(a, b)) || !c.x) return b; c.y = true; c.xz = bvec2(false, true); return mix(a, b, c); }

//@ int_bits
int f(int x, uint u) { return (x << 2) | (x >> 1) & 0xff ^ int(u) + (~x) + -x + (x != 0 ? 1 : 0); } bool g(int x) { return (x & 1) == 1 && x % 2 != 0; }

//@ uint_mix
uint f(uint a, int b) { return a + uint(b) * 3u; } uvec2 g(uvec2 v, uint s) { v ^= s; v += v.yx; v *= 7u; v >>= 3; return v & 0xffu; }

//@ ivec_loop
ivec2 f(ivec2 p, ivec2 s) { p = clamp(p, ivec2(0), s - 1); p = min(p, s) + max(p, 0) + abs(p) + sign(p); p.x = (p.x + s.x) % s.x; return p; }

//@ ternary_types
float f(float a, bool b, ivec2 i) { float r = b ? 1. : 0.; int k = b ? i.x : 0; r += b ? a : a * 2.; r += a > 0. ? length(vec2(a)) : 0.; r += b ? min(a, 1.) : dot(vec2(a), vec2(1)); return r + float(k); }

//@ early_ret
float f(vec3 p, float r) { float d = p.x; if (d < 0.) return 0.; else if (d > r) return 1.; return d / r; }

//@ overload_mix
float sq(float x) { return x * x; } vec2 sq(vec2 x) { return x * x; } vec3 sq(vec3 x) { return x * x; } mat2 sq(mat2 m) { return m * m; }
vec3 f(vec4 v, mat2 m) { return sq(v.xyz) + sq(v.xy).xyx + sq(v.x) + sq(v.x * v.y) + sq(m)[0].x + sq(2.) + sq(dot(v, v)) + sq(length(v.xy)); }

//@ overload_ternary
vec2 mn(vec2 a, vec2 b) { return a.x < b.x ? a : b; } vec3 mn(vec3 a, vec3 b) { return a.x < b.x ? a : b; }
vec2 f(vec3 p) { vec2 r = vec2(p.y, 1.); r = mn(r, vec2(length(p) - 1., 2.)); r = mn(r, p.xy); return r; }

//@ trig
float f(vec3 v) { return radians(180.) + degrees(v.x) + sin(v).x + atan(v.x) + atan(v.x, v.y) + asin(clamp(v.z, -1., 1.)) + sinh(v.y) + exp2(v.x) + inversesqrt(v.y) + roundEven(v.x) + trunc(v.y); }

//@ scalar_fn_int_lit
float f(float a, vec2 v) { return max(a, 0) + min(1, a) + clamp(a, 0, 1) + mix(a, 1, 0.5) + pow(a, 2) + step(0, a) + smoothstep(0, 1, a) + mod(a, 2) + max(v, 0).x + clamp(v, 0, 1).x + pow(v, vec2(2)).x; }

//@ tile
vec2 f(vec2 uv, float n) { vec2 g = fract(uv * n) - .5; vec2 id = floor(uv * n); g *= mod(id.x + id.y, 2.) * 2. - 1.; return vec2(abs(g.x + g.y), id.x); }

//@ void_early
void f(inout vec4 c) { if (c.a <= 0.) { c = vec4(0); return; } c.rgb /= c.a; c.rgb = pow(c.rgb, vec3(2.2)); c.rgb *= c.a; }

//@ near_far
float f(float near, float far, float d) { return near * far / (far - d * (far - near)); }

//@ const_struct
struct P { vec3 a; float b; }; const P p0 = P(vec3(1, 2, 3), 4.); vec3 f() { return p0.a * p0.b; }

//@ const_struct_arr
struct P { vec3 a; float b; }; vec3 f(int i) { P ps[2]; ps[0] = P(vec3(1, 0, 0), 1.); ps[1] = P(vec3(0, 1, 0), 2.); return ps[i].a * ps[i].b; }

//@ struct_ctor_conv
struct P { float a; vec2 b; }; P f(int i, ivec2 v) { return P(i, v); }

//@ struct_ctor_expr
struct P { float a; vec2 b; mat2 m; }; P f(vec3 v) { return P(dot(v, v), v.xy * 2., mat2(v.xyz, 1.)); }

//@ struct_ctor_swz_args
struct Ray { vec3 o; vec3 d; }; vec3 at(Ray r, float t) { return r.o + t * r.d; } vec3 f(vec4 a) { return at(Ray(a.xyz, a.yzx), a.w) + at(Ray(vec3(0), normalize(a.xyz)), 1.); }

//@ struct_nested_ctor
struct A { vec2 a; float b; }; struct B { A x; A y; }; float f(vec4 v) { B b = B(A(v.xy, v.z), A(v.zw, 1.)); b.x = b.y; return b.x.a.x; }

//@ struct_ternary
struct H { float d; int m; }; H mn(H a, H b) { return a.d < b.d ? a : b; } H f(vec3 p) { H h = H(p.x, 1); h = mn(h, H(length(p) - 1., 2)); return h; }

//@ struct_ternary_ctor
struct H { float d; vec3 c; }; H f(bool b, vec3 c) { return b ? H(1., c) : H(2., c.zyx); }

//@ struct_eq_nested
struct A { ivec2 a; }; struct B { A x; float y; }; bool f(B a, B b) { return a == b; }

//@ overload_iv
float n(ivec2 p) { return float(p.x); } float n(vec2 p) { return p.x; } float f(ivec2 i, vec2 v) { return n(i) + n(v) + n(ivec2(v)) + n(vec2(i)); }

//@ overload_mat
vec3 xf(mat3 m, vec3 v) { return m * v; } vec3 xf(mat4 m, vec3 v) { return (m * vec4(v, 1)).xyz; } vec3 f(mat4 m, vec4 v) { return xf(m, v.xyz) + xf(mat3(m), v.yzx); }

//@ overload_count
float mx(float a, float b) { return max(a, b); } float mx(float a, float b, float c) { return max(a, max(b, c)); } float mx(vec3 v) { return mx(v.x, v.y, v.z); } float f(vec3 v) { return mx(v) + mx(v.x, 1.) + mx(v.x, v.y, 0.); }

//@ redefine_builtin_names
float saturate(float x) { return clamp(x, 0., 1.); } vec3 saturate(vec3 x) { return clamp(x, 0., 1.); } vec3 lerp(vec3 a, vec3 b, float t) { return mix(a, b, t); } float rcp(float x) { return 1. / x; } vec3 mul(mat3 m, vec3 v) { return m * v; } float frac(float x) { return fract(x); }
vec3 f(vec3 a, mat3 m) { return lerp(saturate(a), mul(m, a), saturate(a.x)) * rcp(a.y) + saturate(a.zyx) + frac(a.x); }

//@ macro_fn
#define rot(a) mat2(cos(a), -sin(a), sin(a), cos(a))
#define S(a, b, t) smoothstep(a, b, t)
#define sat(a) clamp(a, 0., 1.)
#define R iResolution
#define PI2 6.28318
vec3 iResolution; float iTime; vec3 f(vec2 u) { vec2 p = (u - .5 * R.xy) / R.y; p *= rot(iTime * .1); return vec3(S(.5, .4, length(p)), sat(p) * PI2); }

//@ macro_if
#define AA 2
#if AA > 1
float f(float x) { return x; }
#endif
#ifdef GL_ES
precision mediump float;
#endif
#ifndef saturate
#define saturate(v) clamp(v, 0., 1.)
#endif
float g(vec2 v) { return saturate(v).x + saturate(v.x); }

//@ const_reads
float f(const vec3 v, const mat3 m, const bvec3 b, const ivec3 i) { const vec3 r = m[1]; return v[1] + m[2].z + m[1][2] + r.xy.y + (b.x ? 1. : 0.) + float(b[1]) + float(i.xy.x + i[2]); }

//@ rvalue_member2
float f(vec3 a, vec3 b) { return (a + b).x + (mat3(1.) * b).y + vec3(1, 2, 3)[2] + mat2(1.)[0][0] + (lessThan(a, b).x ? 1. : 0.) + inverse(mat2(2.))[1].y; }

//@ mat_mixed_ctor
mat3 f(vec3 a, vec2 b, float c) { return mat3(a, b, c, a.zy, 1) + mat3(b, 1, b, 0, a) + mat3(a.x) + mat3(mat2(1, 2, 3, 4)) + mat3(mat4(2)); }

//@ mat_ops_vec
vec4 f(mat4 m, vec4 v) { vec4 r = m * v + v * m + m[0] * v.x + (m * m)[1]; r = m * vec4(r.xyz, 1); r.xyz = mat3(m) * r.xyz; r *= m; return r / r.w; }

//@ mat_scalar
mat2 f(mat2 m, float s, int i) { m *= s; m = m * 2. + s * m - m / s; m += 1.; m = -m; m[0] *= s; m[1][0] = float(i); return m * m; }

//@ compound_mix
vec3 f(vec3 v, int i, uint u) { v *= i; v += u; v.xy *= i; v.x += i; v.y *= u; v[0] += i; v /= 2; v -= ivec3(1, 2, 3); return v * i + v * u - i; }

//@ int_ops_2
ivec3 f(ivec3 v, int s, uint u) { v += s; v <<= 1; v >>= s; v &= 7; v |= ivec3(1, 2, 4); v ^= s; v %= 5; v.x++; v.yz--; v = -v + ~v; return v * 2 + (v << 1) + (v & s); }

//@ uint_int_mix
uint f(uint a, int b) { uint r = a + b; r *= 2; r = r > 5 ? r : a; r += uint(b < 0); bool c = a > b; return c ? r : 0u; }

//@ cmp_mix
bool f(int i, float x, uint u, vec3 v) { return float(i) < x && u > 0u && i < x && v.x > i && v.y <= 1 && x == 0 && i != 0; }

//@ for_forms
float f(vec4 v) { float s = 0.; int i = 0; for (; i < 4;) { s += v[i]; ++i; } for (int a = 0, b = 3; a < b; a++, b--) s *= v[a] - v[b]; for (uint k = 0u; k < 3u; ++k) { if (k == 1u) continue; s += float(k); } return s; }

//@ while_break
int f(vec2 c) { vec2 z = c; int n = 0; while (true) { if (dot(z, z) > 4. || n >= 99) break; z = vec2(z.x * z.x - z.y * z.y, 2. * z.x * z.y) + c; n++; } return n; }

//@ switch_fall
vec3 pal(int i) { vec3 c = vec3(0); switch (i % 3) { case 0: c.r = 1.; break; case 1: c.g = 1.; default: c.b = 1.; } return c; }

//@ const_expr
const float PI = acos(-1.); const vec2 D = normalize(vec2(1, 2)); const mat2 M = mat2(.8, -.6, .6, .8); const float L = dot(D, D); vec2 f(vec2 p) { return M * p * PI + D * L; }

//@ modf_out_swz
float f(vec2 p) { float i; vec2 j; return modf(p.x, i) + i + modf(p, j).x + j.y; }

//@ out_multi
void g(out vec3 a, out mat3 m, out int i, out bool b, inout ivec2 k) { a = vec3(1); m = mat3(0); i = 2; b = true; k += i; } float f() { vec3 a; mat3 m; int i; bool b; ivec2 k = ivec2(0); g(a, m, i, b, k); return a.x + m[0][0] + float(i + k.y); }

//@ fn_out_ret
vec3 samp(vec2 xi, out float pdf) { pdf = xi.x * .5; return vec3(xi, 1); } vec3 f(vec2 xi) { float pdf; vec3 d = samp(xi, pdf) * 2.; return d / pdf; }

//@ swz_write_forms
vec4 f(vec4 v) { v.wx = v.xw; v.xyz = v.yzx; v.rg += v.ba; v.xy = vec2(1); v.zyx = cross(v.xyz, v.zxy); v.w += v.x; v.yz = -v.yz; v.x *= v.x; v.xy = v.xy * v.xy + v.xx; return v; }

//@ neg_float_lit
float f(float x) { return -x - -1. + +x - (-.5) * -x; } vec2 g(vec2 v) { return -v.yx + +v; }

//@ ternary_swz
vec2 f(vec4 v, bool b) { return b ? v.xy : v.zw; } float g(vec4 v, bool b) { return b ? v.x : v[3]; } vec3 h(vec3 a, float t) { return t > 0. ? a.zyx : vec3(0); }

//@ ternary_int
int f(ivec3 v, bool b) { return b ? v.x : -1; } float g(bool b, float x) { return b ? x : 1; } uint h(uvec2 v, bool b) { return b ? v.x : 0u; }

//@ bool_funcs
bool f(vec2 a, vec2 b) { bvec2 c = lessThan(a, b); bvec2 d = bvec2(a.x > 0., true); return all(c) == any(d) && c == d || (c.x && d.y) || c != not(d); }

//@ bool_ctor
float f(vec3 v, int i) { bool b = bool(i); bvec3 c = bvec3(v); return float(b) + float(c.x) + float(bvec2(i, 0).x) + vec3(c).y + float(ivec3(c).z); }

//@ int_ctor
ivec4 f(vec3 v, bool b, uint u) { return ivec4(v, b) + ivec4(v.xy, u, 1) + ivec4(vec4(v, 1.)) + int(u) + ivec4(b); }

//@ half
f16vec3 f(f16vec3 c, float16_t k) { f16vec3 r = c * k + f16vec3(0.5); r.x = k; r *= r; return normalize(r); }

//@ int16
i16vec2 f(i16vec2 a, int16_t b) { i16vec2 c = a + b; c *= b; return c; }

//@ int64
uint f(uint64_t a, uint b) { uint64_t c = a * b + 1; return uint(c >> 32) ^ uint(c); }

//@ dbl
double f(dvec3 v, double s, vec3 w) { dvec3 r = v * s + dvec3(w); r += w; return dot(r, v) + length(v) + r.x; }

//@ triplanar
vec3 f(vec3 n, vec3 a, vec3 b, vec3 c) { vec3 w = pow(abs(n), vec3(4)); w /= w.x + w.y + w.z; return mat3(a, b, c) * w; }

//@ builtin_names_local
float f(vec3 v) { float mix = v.x, max = v.y, sign = 1., sqrt = 2., abs = 3., mod = 4., floor = 5.; return mix + max + sign + sqrt + abs + mod + floor; }

//@ hlsl_type_names
float f(float x) { float float3 = x, half3 = 2., half_ = 1.; return float3 + half3 + half_; }

//@ swizzle_same_assign
vec4 f(vec4 a, vec4 b) { a.xy = b.xy; a.w = b.w; return a; } vec4 g(vec4 a, vec4 b) { a.zwx = b.zwx; return a; }
ivec3 h(ivec3 a, ivec3 b) { a.yz = b.yz; return a; }
