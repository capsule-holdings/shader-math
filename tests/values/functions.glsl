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

//@ struct_multi_decl
struct A { float a, b; vec2 c[2], d; };
A f(float x) { A r, s; r.a = x; r.b = x + 1.0; r.c[0] = vec2(r.b); r.c[1] = r.c[0].yx * 2.0; r.d = r.c[1]; s = r; s.d.y -= 1.0; return s; }

//@ array_2d
float f(int i, int j) { float a[2][3]; for (int y = 0; y < 2; y++) for (int x = 0; x < 3; x++) a[y][x] = float(x * y + x); return a[i][j]; }

//@ mat_length
int f(mat3 m, vec4 v) { return m.length() * 10 + v.length() + m[0].length(); }

//@ swizzle_inout
void sw(inout float a, inout float b) { float t = a; a = b; b = t; }
vec4 f(vec4 v) { sw(v.x, v.w); sw(v.y, v.z); return v; }

//@ mat_col_inout
void nrm(inout vec3 v) { v /= max(1.0, abs(v.x) + abs(v.y) + abs(v.z)); }
void bump(inout float a) { a = a * 2.0 + 1.0; }
mat3 f(mat3 m) { nrm(m[0]); nrm(m[2]); bump(m[1].z); return m; }

//@ mat_compound
mat3 f(mat3 a, mat3 b, float s) { a += b; a *= s; a -= 1.0; a[1] *= 2.0; a[2].xy = b[0].yz; a *= b; return a / 2.0; }

//@ mat_incr
mat2 f(mat2 a) { mat2 b = a++; ++a; a[0]--; return a * 10.0 + b; }

//@ mat_loop
mat4 f(mat4 a, mat4 b) { mat4 r = mat4(0); for (int i = 0; i < 4; ++i) for (int j = 0; j < 4; ++j) for (int k = 0; k < 4; ++k) r[i][j] += a[k][j] * b[i][k]; return r - a * b; }

//@ mat_vec_compound
vec3 f(vec3 v, mat3 m) { v *= m; v = m * v; v.xy *= mat2(m); return v; }

//@ mat_funcs
mat3 f(mat3 a, mat3 b) { return matrixCompMult(a, b) + outerProduct(a[0], b[1]) - transpose(a); }
float g(mat4 a) { return determinant(a); }

//@ mat_inverse
mat2 f(vec2 a) { mat2 m = mat2(2.0 + abs(a.x), 0.5, 0.25, 3.0 + abs(a.y)); return inverse(m) * m; }
mat3 g(vec3 a) { mat3 m = mat3(4.0) + outerProduct(sin(a), cos(a)); return inverse(m); }

//@ mat_nonsq_ctor
mat2x3 f(vec3 a, vec3 b) { mat2x3 m = mat2x3(a, b); m[1].z = 1.0; return m; }
vec3 g(mat2x3 m, vec2 v) { return m * v + v.xyx; }
vec2 h(mat2x3 m, vec3 v) { return v * m + v * m; }

//@ mat_resize
mat4 f(mat3 m) { return mat4(m); }
mat2x4 g(mat3 m) { return mat2x4(m); }
mat3 h(mat4 m) { return mat3(m) * mat3(2.0); }

//@ mat_ctor_mixed
mat3 f(vec2 a, float b, vec4 c) { return mat3(a, b, c, a); }
mat2 g(vec4 v) { return mat2(v); }

//@ mat_eq
bvec2 f(mat2 a, mat2 b) { return bvec2(a == b, a != a); }

//@ mat_ternary
mat3 f(bool b, mat3 m, mat3 n) { return b ? m : transpose(n); }

//@ mat_array
vec4 f(mat4 b[2], vec4 v, int i) { return b[i] * v + b[1 - i][i]; }

//@ do_while
int f(uint n) { int c = 0; do { c++; n >>= 1; } while (n != 0u); return c; }

//@ for_multi
float f(vec3 v) { float s = 0.0; for (int i = 0, j = 2; i < j; ++i, --j) s += v[i] * v[j]; return s; }

//@ loop_continue
int f(int n) { int s = 0; for (int i = 0; i < 20; i++) { if (i % 3 == 0) continue; if (i > n) break; s += i; } return s; }

//@ short_circuit
bool g(inout float a) { a += 1.0; return true; }
float f(float x) { float c = 0.0; if (x > 1e9 && g(c)) c += 100.0; if (x < 1e9 || g(c)) c += 10.0; return c; }

//@ comma_expr
float f(float a) { float b = (a += 1.0, a * 2.0); return a + b; }

//@ rel_funcs
vec3 f(vec3 a, vec3 b) { return mix(a, b, lessThan(a, b)) + vec3(greaterThanEqual(a, b)) + vec3(not(equal(a, b))); }
bool g(ivec3 a, ivec3 b) { return any(greaterThan(a, b)) && !all(lessThanEqual(a, b)) || notEqual(a, b).y; }

//@ frexp_ldexp
float f(float x) { int e; float m = frexp(abs(x) + 0.1, e); return ldexp(m, e) + float(e); }
vec2 g(vec2 x) { ivec2 e; vec2 m = frexp(abs(x) + 0.1, e); return ldexp(m, e + 1) + vec2(e); }

//@ modf_forms
vec4 f(vec2 v) { vec2 i; vec2 r = modf(v * 3.7, i); return vec4(r, i); }

//@ bits
ivec4 f(uint a) { return ivec4(bitCount(a), findMSB(a), findLSB(a), bitfieldExtract(a, 1, 2)); }
uvec2 g(uvec2 a) { return bitfieldReverse(a) ^ bitfieldInsert(a, a.yx, 4, 3); }

//@ packing
uint f(vec4 a) { return packUnorm4x8(a) ^ packSnorm4x8(a.wzyx); }
vec4 g(uint a) { return unpackUnorm4x8(a * 16843009u) + unpackSnorm4x8(a * 16843009u); }
vec2 h(vec2 a) { return unpackUnorm2x16(packUnorm2x16(a)) + unpackSnorm2x16(packSnorm2x16(a)); }

//@ float_bits
vec3 f(vec3 v) { return uintBitsToFloat(floatBitsToUint(v) ^ 0x80000000u); }
ivec3 g(vec3 v) { return floatBitsToInt(v) >> 23; }

//@ int_shift_uint
int f(int a, uint b) { a <<= b & 7u; return (a >> 1u) + (1 << b % 8u); }
ivec2 g(ivec2 a, uvec2 b) { return a << (b & 3u) | 1; }

//@ int_neg
int f(int a) { return (-a - 3) / 4 + (-a >> 1) + ~a; }
uint g(uint a) { return -a + ~a; }

//@ uint_int_promote
uint f(uint a, int b) { return a + b * a - 3; }
float g(uint a, int b, float c) { return a * c + b; }
vec2 h(ivec2 a, vec2 c) { return a * c + 1; }

//@ int_abs_sign
ivec3 f(vec3 a) { ivec3 i = ivec3(a * 3.0); return abs(i) + sign(i) * 10 + min(i, 1) + max(i, ivec3(0)) + clamp(i, -1, 1); }

//@ incr_vec
vec3 f(vec3 a) { vec3 b = a++; ++a; vec3 c = --a; a.xy--; return a + b * 10.0 + c * 100.0; }

//@ incr_index
float f(vec4 v) { int i = 0; float s = v[i++]; s += v[i++] * 2.0; s -= v[++i]; v[--i] = 5.0; return s + v.z + float(i); }

//@ chain_ops
vec3 f(vec3 a) { vec3 b, c; b = c = a * 2.0; b += c *= 0.5; b.x = c.y = 7.0; return b + c; }

//@ rounding
vec4 f(vec4 a) { return floor(a) + 2.0 * ceil(a * 1.3) + 4.0 * trunc(a * 1.7) + 8.0 * roundEven(a * 1.1) + fract(a); }

//@ mod_forms
vec3 f(vec3 a) { return mod(a, 0.7) + mod(a, vec3(1, 2, 3)) + mod(a.x, 2.0); }

//@ step_forms
float f(vec2 p) { return step(0.0, p.x) * step(p.y, 0.5) + smoothstep(0.0, 1.0, p.x) + smoothstep(vec2(0), vec2(2), p).y; }
vec2 g(vec2 p) { return step(0.5, p) + smoothstep(0.0, 2.0, p); }

//@ clamp_forms
vec3 f(vec3 a) { return clamp(a, 0.0, 1.0) + clamp(a, vec3(-1), abs(a.yzx)) + max(a, 0.0) + min(a, vec3(1)); }

//@ mix_forms
vec3 f(vec3 a, float t) { return mix(vec3(0), a, t) + mix(a, a.zxy, vec3(0, t, 1)); }

//@ pow_exp
vec3 f(vec3 a) { a = abs(a) + 0.1; return pow(a, vec3(2.2)) + exp2(a) + log2(a) + exp(-a) + log(a) + sqrt(a) * inversesqrt(a); }

//@ geom
vec3 f(vec3 i, vec3 n) { i = normalize(i + 0.01); n = normalize(n + 0.02); return reflect(i, n) + refract(i, n, 0.9) + faceforward(n, i, n.zyx) + cross(i, n) * distance(i, n); }
float g(float a, float b) { return length(a) + distance(a, b) + dot(a, b) + normalize(a + 10.0); }

//@ hyperbolic
vec4 f(vec2 a) { return vec4(atan(a.y, a.x + 10.0), atan(a.x), tanh(a.x), degrees(radians(a.y))) + vec4(asinh(a), acosh(abs(a) + 1.5)); }

//@ fma_int
vec3 f(vec3 a, vec3 b) { return fma(a, b, vec3(1)) - fma(a.x, b.x, 2.0); }

//@ carry
uvec3 f(uint a, uint b) { uint c, l, h; uint s = uaddCarry(a * 4000000000u, b * 3000000000u, c); umulExtended(a * 300000000u, b * 200000000u, h, l); return uvec3(s + c, h, l); }
ivec2 g(int a, int b) { int h, l; imulExtended((a - 8) * 200000000, b * 100000000, h, l); return ivec2(h, l); }
uint h(uint a, uint b) { uint c; return usubBorrow(a, b, c) + c; }

//@ ctor_nested
vec4 f(vec2 a, float b) { return vec4(vec3(a, b).zxy, vec2(b, a.x).y) + vec4(a, a) + vec4(b, a, b); }

//@ ctor_mixed_types
vec4 f(ivec2 a, bool b, uint c) { return vec4(a, b, c); }
ivec4 g(vec3 a, bool b) { return ivec4(a, b); }

//@ ctor_trunc
vec2 f(vec4 a) { return vec2(a) + vec2(vec3(a)) + float(a); }
ivec2 g(vec3 a) { return ivec2(a); }

//@ cast_chain
vec3 f(vec3 v) { return vec3(ivec3(v * 4.0)) / 4.0 + vec3(bvec3(v)); }

//@ swz_rgba_stpq
vec4 f(vec4 a) { a.rgb = a.bgr; a.st += a.pq; return a.qpts + a.abgr; }

//@ swz_literal_ops
vec2 f(vec3 a) { return a.xy * 2.0 - 1.0 + (a.zz + a.xy).yx; }

//@ early_exit
float f(vec3 p) { if (p.x > 1.0) return 1.0; else if (p.y > 1.0) return 2.0; if (p.z > 1.0) { return 3.0; } return 0.0; }

//@ overload_width
float g(float a) { return a; } float g(vec2 a) { return a.x + a.y; } float g(vec4 a) { return dot(a, vec4(1)); }
float f(vec4 v) { return g(v.xy) * g(v) + g(v.x) + g(v.wzyx); }

//@ overload_sign
int g(int a) { return a - 1; } uint g(uint a) { return a + 1u; } float g(float a) { return a * 0.5; }
float f(int a, uint b, float c) { return float(g(a)) + float(g(b)) + g(c) + g(float(1.0)); }

//@ macro_swz
#define XY(v) v.xy
#define CAT(a, b) a##b
vec2 f(vec4 p) { float CAT(q, 1) = 2.0; return XY(p) * q1 + XY((p + 1.0)).yx; }
#undef XY
#undef CAT

//@ precision_quals
float f(mediump float a, lowp vec2 b) { highp float c = a + b.x; mediump vec2 d = b * c; return d.x + d.y; }

//@ precise_kw
float f(float a, float b) { precise float c = a + b; return c - a; }

//@ const_fold
const float PI = acos(-1.0); const vec3 K = vec3(1, 2, 3) * PI; const mat2 R = mat2(cos(1.0), sin(1.0), -sin(1.0), cos(1.0)); const int N = 3 * 2;
vec3 f(vec3 a) { float w[N]; w[N - 1] = a.x; return a * K + vec3(R * a.xy, w[5]); }

//@ parallax
vec2 f(vec2 uv, vec3 v) { float h = 1.0, d = 0.0; vec2 st = v.xy / (abs(v.z) + 1.0) * 0.1; for (int i = 0; i < 8 && d < h; ++i) { uv -= st; h -= 0.125; d = fract(uv.x + uv.y) * 0.5; } return uv; }

//@ sh_l1
struct SH { vec4 r, g, b; };
SH proj(vec3 d, vec3 c) { vec4 y = vec4(d.yzx * 0.488603, 0.282095); return SH(y * c.r, y * c.g, y * c.b); }
vec3 f(vec3 d, vec3 c) { SH s = proj(d, c); return vec4(d, 1) * mat3x4(s.r, s.g, s.b); }

//@ euler
mat3 f(vec3 a) { vec3 s = sin(a), c = cos(a); return mat3(1, 0, 0, 0, c.x, s.x, 0, -s.x, c.x) * mat3(c.y, 0, -s.y, 0, 1, 0, s.y, 0, c.y) * mat3(c.z, s.z, 0, -s.z, c.z, 0, 0, 0, 1); }

//@ lookat
mat4 f(vec3 e, vec3 t) { vec3 z = normalize(t - e + 0.01), x = normalize(cross(vec3(0, 1, 0), z)), y = cross(z, x); return transpose(mat4(vec4(x, -dot(x, e)), vec4(y, -dot(y, e)), vec4(z, -dot(z, e)), vec4(0, 0, 0, 1))); }

//@ bool_forms
bool f(bool a, bool b, bvec3 c) { bool d = a == b; d = d != c.x; return d ? any(c) : !(a || b); }
bvec3 g(bvec3 a, bvec3 b) { a.x = !b.y; a.yz = b.xz; return a; }

//@ dbl_mix
double f(double a, float b) { dvec2 v = dvec2(a, b); v *= 2.0; return v.x + v.y * a; }
dvec3 g(dvec3 a, dmat3 m) { return m * a + a * m + dot(a, a); }

//@ i64_ops
uint64_t f(uint a, uint b) { uint64_t p = uint64_t(a) << 32 | uint64_t(b); return p * 3ul + (p >> 31); }
i64vec2 g(ivec2 a) { return i64vec2(a) * 5000000000L; }

//@ half_vec
f16vec4 f(f16vec4 a, float16_t b) { a.xy *= b; a.zw += a.xy; return a * float16_t(0.5) + b; }

//@ mat_bool_cmp
bool f(mat3 a, mat3 b) { return a[0] == b[0] || a[1] != b[2] && all(lessThan(a[2], b[2])); }

//@ mat_col_loop
vec3 f(mat3 m) { vec3 s = vec3(0); for (int i = 0; i < 3; ++i) { s[i] = dot(m[i], m[(i + 1) % 3]); m[i].x = s[i]; } return s + m[0]; }

//@ mat_mul_nonsq
mat2 f(mat3x2 a, mat2x3 b) { return a * b; }
mat3 g(mat3x2 a, mat2x3 b) { return b * a; }
mat4x3 h(mat3 a, mat4x3 b) { return a * b; }

//@ mat_scalar_ops
mat2 f(mat2 a, float b, int c) { return b - a * c + a / (b + 10.0) - 1.0 / (a + 10.0); }

//@ mat_elem_ops
mat3 f(mat3 m, int i) { m[i & 1][2] += 1.0; m[2][i & 1] *= 3.0; m[i & 1].xy = m[2].yz; m[1]++; return m; }

//@ int_overflow
int f(int a) { int x = a * 1234567891 + 54321; return (x >> 16) & 0xffff; }
uint g(uint a) { a = (a ^ 37u) ^ (a >> 15); a *= 11u; a ^= a >> 5; a *= 0x3b9aca07u; return a ^ (a >> 13); }

//@ int_overflow_vec
uvec3 f(uvec3 v) { v = v * 1500450u + 1300135711u; v.z += v.x * v.x; v.xy *= v.zz; v ^= v >> 7u; return v; }
ivec3 g(ivec3 v) { v = v * 1500450 + 1300135711; return v / 65536; }

//@ int_min_max
ivec4 f(ivec4 a, int b) { return min(a, b) + max(a, 3) * 10 + clamp(a, 2, b + 2) * 100 + abs(a - 9) * 1000; }

//@ uint_sub_cmp
bvec2 f(uvec2 a) { return greaterThan(a - 8u, uvec2(100)); }
bool g(uint a, int b) { return a > b + 10; }

//@ int_vec_float
vec3 f(ivec3 a, float b) { vec3 c = a * b; c += a; return a / 2 + c / 2.0; }

//@ vec_index_expr
float f(vec4 a, uint i) { return a[i & 3u] + a[(i + 1u) % 4u] * a[3u - (i & 3u)]; }
vec4 g(vec4 a, uint i) { a[i & 3u] *= 2.0; a[(i + 2u) & 3u] = a[i & 3u] + 1.0; return a; }

//@ vec_index_int
ivec4 f(ivec4 a, uint i) { a[i % 4u] ^= 5; a[(i + 1u) % 4u] <<= 2; a[(i + 2u) % 4u]--; return a; }

//@ swz_self_overlap
vec4 f(vec4 a) { a.xyz = a.yzx; a.yw += a.wy; a.zx *= a.xz; a.xyzw = a.wzyx; return a; }

//@ swz_compound_int
ivec4 f(ivec4 a) { a.xz += a.yw; a.yw <<= 1; a.zyx %= 5; a.w |= a.x; return a; }

//@ swz_mixed_type
vec4 f(vec4 a, ivec4 b) { a.xy = b.zw; a.zw *= b.xy; b.xyz = ivec3(a.yzw); return a + b; }

//@ swz_of_call
vec2 f(vec3 a) { return normalize(a + 5.0).zx + cross(a, a.yzx).yy + (a * 2.0).xz + vec4(a, 1).wz; }

//@ bool_accum
bool f(vec3 a) { bool r = false; r = r || a.x > 0.0; r = r && a.y > 0.0; r = r || a.z > 2.0; return !r; }
int g(vec3 a) { int n = 0; n += int(a.x > 0.0); n += int(a.y > 0.0); return n + int(a.z > 0.0); }

//@ bvec_forms
vec3 f(vec3 a) { bvec3 b = greaterThan(a, vec3(0)); return vec3(b) + mix(vec3(1), vec3(2), b) + (b.x ? a : a.zyx); }
ivec2 g(bvec2 a, bvec2 b) { return ivec2(a) * 2 + ivec2(notEqual(a, b)); }

//@ struct_copy
struct P { vec3 p; int k; bool b; };
P f(P a, P c) { P t = a; a = c; c = t; a.k += c.k; c.b = !a.b; a.b = c.b && t.b; return a; }

//@ struct_param_copy
struct P { vec3 p; };
float g(P a) { a.p *= 2.0; return a.p.x; }
float f(P a) { return g(a) + a.p.x; }

//@ struct_mat_member
struct X { mat4 m; vec3 t; };
vec3 f(X x, vec3 p) { x.m[3].xyz = x.t; x.m[3][3] = 1.0; return (x.m * vec4(p, 1)).xyz; }

//@ struct_ret_member
struct X { vec4 a; mat2 m; };
X mk(vec4 a) { return X(a * 2.0, mat2(a)); }
vec2 f(vec4 a) { return mk(a).a.zw * mk(a.wzyx).m + mk(a).m[1]; }

//@ arr_mat_vec
vec3 f(mat3 m[2], vec3 v) { for (int i = 0; i < 2; i++) { v = m[i] * v; m[i][i] = v; } return v + m[1][1]; }

//@ inout_acc
void acc(inout vec3 s, inout float w, vec3 c, float k) { s += c * k; w += k; }
vec3 f(vec3 c) { vec3 s = vec3(0); float w = 0.0; for (int i = -1; i <= 1; ++i) acc(s, w, c + float(i), 1.0 - abs(float(i)) * 0.5); return s / w; }

//@ out_int_uint
void g(float a, out int i, out uint u, out bool b) { i = int(a); u = uint(abs(a)); b = a > 0.0; }
float f(float a) { int i; uint u; bool b; g(a, i, u, b); return float(i) + float(u * 2u) + float(b); }

//@ param_shadow
const float k = 2.0;
float f(float k, vec3 p) { { float p = k; k += p; } float r = p.x; { vec3 r = p * k; k = r.y; } return r + k; }

//@ grid_index
uvec3 f(uint i, uvec3 d) { d += 1u; return uvec3(i % d.x, (i / d.x) % d.y, i / (d.x * d.y)); }

//@ lut_mix
const vec3 A = vec3(0), B = vec3(1, 0, 0), C = vec3(1);
vec3 f(float t) { t = clamp(t, 0.0, 1.0) * 2.0; return t < 1.0 ? mix(A, B, t) : mix(B, C, t - 1.0); }

//@ dbl_funcs
dvec3 f(dvec3 a, dvec3 b) { return min(a, b) + max(a, b) * 2.0 + clamp(a, b - 1.0, b + 1.0) + mix(a, b, 0.25) + floor(a) + fract(b) + sqrt(abs(a)); }
dmat2 g(dmat2 a, mat2 b) { return a * b + dmat2(b); }

//@ i16_ops
i16vec3 f(i16vec3 a) { a *= int16_t(4099); return a + int16_t(1); }
u16vec2 g(u16vec2 a) { return a << 2 | a; }

//@ half_mat
f16vec3 f(f16mat3 m, f16vec3 v) { m[1] *= v; return m * v + m[0]; }

//@ num_forms
float f() { return .5 + 1. + 2e1 + 3.5e-1f + 0x10 + 010; }
uint g() { return 0xFFu + 012U; }

//@ bvec_to_vec
vec3 f(vec3 a, bvec3 b) { return a * vec3(b) + mix(vec3(0), a, b); }

//@ float_int_uint
float f(float a, int c, uint d) { return a * c + c / 2 + (c & 1) * a + d * 0.5 + d / 2u; }

//@ implicit_ivec_arg
vec3 g(vec3 a) { return a * 2.0; }
vec3 f(ivec3 a, uvec3 b) { return g(a) + g(b); }

//@ ivec_vec_ctor
vec4 f(ivec2 a, vec2 b) { return vec4(a, b) + vec4(a.x, b.yx, 1); }

//@ scalar_by_vec
vec3 f(vec3 a, float b) { return b / a - b + (b - a) * -b + a / b; }

//@ swz_products
vec3 f(vec3 a) { return a.xxx * a.yyy + a.zzz / 2.0 - a.xyx; }

//@ swz_write_read
vec4 f(vec3 a) { vec4 r = a.xyzz; r.w = 1.0; r.xyz = r.zyx * r.w; return r * r.wwww; }

//@ mat_from_cols
mat4 f(mat3 m, vec3 t) { return mat4(m[0], t.x, m[1], t.y, m[2], t.z, 0, 0, 0, 1); }

//@ mat_fill_cols
mat4 f(mat3 m) { mat4 r = mat4(1); r[0].xyz = m[0]; r[1].xyz = m[1]; r[2].xyz = m[2]; r[3][3] = 2.0; return r; }

//@ mat_cols_nonsquare
mat3x4 f(mat4 m) { return mat3x4(m[0], m[1], m[2]) + mat3x4(m); }

//@ int_precedence
int f(int a, int b) { return a / (b + 1) * b + a % (b + 1) - (a ^ b) + (a | b) * (a & ~b); }

//@ uint_precedence
uvec2 f(uvec2 a, uint b) { a = a * b + 3u >> 1; a ^= b; a = ~a; return a >> 3 & 0xffu; }

//@ cmp_scalars
bool f(int a, uint b, float c) { return a < 3 && b != 2 || !(c >= 0.5) && a == 1; }

//@ ternary_int_chain
vec3 f(vec3 a, int i) { return i == 0 ? a : i == 1 ? a.yzx : i > 5 ? a.zxy : vec3(i, i + 1, i * 2); }

//@ array_walk
float f(float a[4], int i) { float s = a[i] * a[i + 1]; a[i] += s; a[i + 2]++; return a[0] + a[1] + a[2] + a[3]; }

//@ array_vec_walk
vec4 f(vec4 a[3], int i) { a[i].yz *= 2.0; a[i + 1] = a[i].wzyx; a[2][i] = 4.0; return a[0] + a[1] + a[2]; }

//@ struct_types
struct S { ivec2 a; uint b; bool d; };
S f(S s, int k) { s.a[k & 1] -= 3; s.b <<= s.a.x & 3; s.d = s.d || s.b > 8u; return s; }

//@ struct_bools
struct S { bvec2 b; bvec3 c; vec2 f; };
S f(S s) { s.b = s.c.zy; s.c.x = !s.c.x; s.f = vec2(s.b); s.c.yz = greaterThan(s.f, vec2(0)); return s; }

//@ struct_by_value
struct S { float a; vec3 b; mat2 m; };
S g(S s) { s.m[0] = s.b.zx; s.m[1].y += s.a; return s; }
S f(S s) { s = g(s); s.b = vec3(g(s).m[0][1]); return s; }

//@ uint_from_float
uvec3 f(vec3 a) { return uvec3(abs(a)) + uvec3(greaterThan(a, vec3(0))) + uvec3(a * a); }

//@ unpack_shift
vec3 f(uint c) { return vec3(c & 3u, c >> 2 & 3u, c >> 4) / vec3(3, 3, 15); }

//@ int_uint_div
vec3 f(ivec3 a, uvec3 b) { return a / 2.0 + b / 2u + float(b.y) + vec3(a) * b; }

//@ mat_rot_apply
vec2 f(vec2 p, float a) { mat2 r = mat2(cos(a), sin(a), -sin(a), cos(a)); p *= r; p = r * p; return p; }

//@ int_div_forms
float f(int a) { return a / 2 + a / 2.0 + a / 2.0f + 1 / 2 * a + float(a) / 4; }

//@ compound_nested
vec2 f(vec2 a) { a = a.yx * a; a.x -= a.y -= 1.0; return a; }

//@ for_float_vec
float f(vec2 a) { float r = 0.0; for (float t = 0.0; t < 1.0; t += 0.25) r += t * a.x; for (vec2 p = vec2(0); p.x < 3.0; p += 1.0) r += p.y; return r; }

//@ int64_mix
int64_t f(int64_t a, int b, uint c) { return a * b - c + (a << 40 >> 38); }

//@ uint64_mix
u64vec2 f(u64vec2 a, uint b) { return a * b + (a.yx << 33) ^ b; }

//@ i16_int
ivec3 f(i16vec3 a, ivec3 b) { return a * b + a; }

//@ i16_float
vec3 f(i16vec3 a, float b) { return a * b + a / int16_t(2); }

//@ half_mixed
f16vec2 f(uint a) { return f16vec2(a & 15u, a >> 2) * float16_t(0.25); }
vec3 g(f16vec3 a, vec3 b) { return a * b + mix(vec3(a), b, 0.5) + a; }

//@ fract_int
float f(float x) { int i = int(floor(x)); float q = x - float(i); return q * q * (3.0 - 2.0 * q) + float(i); }

//@ cell_vec2
vec2 f(vec2 p) { ivec2 i = ivec2(floor(p)); vec2 q = p - i; return q * q * (3.0 - 2.0 * q) + i; }

//@ ivec2_ndc
vec2 f(ivec2 p, uvec2 s) { return (p + 0.5) / (s + 1) * 2.0 - 1.0; }

//@ dvec_mixed
dvec3 f(dvec3 a, vec3 b, ivec3 c) { return a * b + c; }
double g(dvec3 a, dvec3 b) { return dot(cross(a, b), a) + length(a) * distance(a, b); }

//@ dmat_ops
dmat3 f(dmat3 a, float b) { a[1] *= b; a *= 2.0; return transpose(a) - inverse(dmat3(2.0)) + outerProduct(a[0], a[1]); }

//@ vec_ctor_bools
vec3 f(vec3 a) { a = vec3(a.x > 0.0, a.y, 1); return a * vec3(true, false, 1u); }

//@ vec_eq_mixed
bool f(vec3 a, ivec3 b) { return a == b || vec3(b) != a && bvec3(a) == bvec3(b); }

//@ ivec_length
int f(ivec4 a) { int s = 0; for (int i = 0; i < a.length(); i++) s = s * 3 + a[i]; return s; }

//@ switch_blocks
float f(int n) { float r = 1.0; switch (n & 3) { case 0: { r = 2.0; break; } case 1: case 2: r *= 3.0; break; default: { int q = n; r += q; } } return r; }

//@ ternary_nested
int f(vec3 a) { return a.x > a.y ? a.x > a.z ? 0 : 2 : a.y > a.z ? 1 : 2; }

//@ isnan_isinf
vec3 f(vec3 a) { return isnan(a.x) ? vec3(0) : mix(a, vec3(1), isinf(a)); }

//@ uvec_shift
vec4 f(uvec4 a) { return vec4(a) / 255.0 + vec4(a >> uvec4(0, 1, 2, 3)) + a.x; }

//@ swz_st
float f(vec2 a) { return a.s * a.t + a.r - a.g; }

//@ uint_shift_int
uint f(uint a, int s) { return a >> s | a << (32 - s); }

//@ dbl_mix_2
double f(double a, float b) { return a * b; }
double f2(double a, float b) { double c = a + b; c = c * b - a / b; return c; }

//@ dbl_chain
double f(double a, float b, int c) { return a * a * b + c * a - b * 0.5 + a * 0.5; }

//@ dbl_cast
double f(double a, float b) { return double(a * b) + double(b * a) * 3; }

//@ dbl_third
double f(float b) { double a = 1.0; a = a / 3; return a * b; }

//@ dbl_literal
double f(double a) { return 2.0 * a - 1 + a / 3.0; }

//@ dbl_cmp
bool f(double a, float b) { return a * b < b * a + 1 && a != b || a > 0; }

//@ dbl_ternary
double f(bool c, double a, float b) { return (c ? a : b) + (c ? a : 1.0) + (c ? b : a) + (c ? a * 3.0 : a) + (c ? a * b : 1.0) + (c ? a * b : 0); }

//@ dbl_compound
double f(double a, float b, int i) { a += b; a *= 2; a -= 0.5; a /= b + 7; a += i; a = -a; ++a; a--; return a; }

//@ dbl_conv
float f(double a) { float b = float(a); int i = int(a); uint u = uint(abs(a)); return b + i + u; }
double g(float a, int b, uint c) { double d = a; double e = b; e += c; return d * e; }

//@ dbl_bool
bool f(double a) { return bool(a); }
int g(double a) { return a > 1 ? 2 : 3; }

//@ dbl_vec_ctor
dvec3 f(double a, float b, int c) { return dvec3(a, b, c) + dvec3(a) * b; }
vec3 g(double a, float b) { return vec3(a, b, a * b) + vec3(a); }

//@ dbl_vec_ops
dvec3 f(dvec3 v, double s) { return v * s + s / (v + 9) - s; }
dvec2 g(dvec2 v, double s) { v *= s; v += s; v.x = s; v.y -= s; return v; }

//@ dbl_fvec_ops
dvec3 f(vec3 v, double s) { return v * s + s; }

//@ dbl_comp
double f(dvec3 v, float s) { return v.x * v.y * s + v.z * s; }
double g(dvec2 v, double s) { double a = v.x; a += v.y; return a * s + v.y / s; }

//@ dbl_dot
double f(dvec3 a, dvec3 b, float s) { return dot(a, b) * s + length(a) * s; }
double g(dvec3 a, double s) { return dot(a, a) / s + distance(a, a * s) * s; }

//@ dbl_funcs_2
double f(double a, double b) { return abs(a) + min(a, b) + max(a, 0.0) + clamp(a, -1.0, 1.0) + max(b, 0.5) + floor(a) + fract(b) + ceil(a) + trunc(b) + sqrt(abs(a)) + sign(b) + mod(a, 0.7) + round(a * 1.1); }
double g(double a, float b) { return max(a, b) + min(b, a) + abs(a * b) * 0.5 + mix(a, b, 0.25) + step(a, b) + smoothstep(0.0, 9.0, a) + inversesqrt(a * a + 1); }

//@ dbl_fma
double f(double a, double b, double c) { return fma(a, b, c) + fma(a, 0.5, c); }

//@ dbl_array
double f(double a[3], int i) { a[i] *= 0.5; a[i + 1] += a[i]; return a[0] + a[1] + a[2]; }

//@ dbl_struct
struct S { double a; float b; dvec3 c; };
S f(S s) { s.a *= s.b; s.c *= s.a; s.c.y += s.b; return s; }
S g(float x) { return S(x, x, dvec3(x)); }
bool h(S a, S b) { return a == b || a == a; }

//@ dbl_inout
void g(inout double a, out double b, float k) { a *= k; b = a + 0.5; }
dvec2 f(double a, float k) { double b; g(a, b, k); return dvec2(a, b); }
dvec2 h(dvec2 v, float k) { g(v.x, v.y, k); return v; }

//@ dbl_const
const double K = 1.0 / 3;
double f(float a) { return a * K + K; }

//@ dbl_horner
double f(double x) { double r = 0; for (int i = 0; i < 8; ++i) r = r * x + 1.0 / (1 << i); return r; }

//@ dbl_overload
double g(double a) { return a * 0.5; } float g(float a) { return a * 2; }
double f(double a, float b) { return g(a) + g(b) + g(a * b); }

//@ dbl_int
double f(int a, uint b, double c) { return a * c + b / c + a + (a - 7) * c; }

//@ dbl_mat
dvec3 f(dmat3 m, dvec3 v, double s) { m *= s; return m * v * s; }
double g(dmat2 m, float s) { return m[0].x * s + m[1][0] * s + double(determinant(m)) * s; }
dmat2 h(double s, mat2 m) { return dmat2(s) + m * s; }

//@ dbl_loop
double f(double a) { for (double t = 0; t < 1; t += 0.25) a += t * a; return a; }

//@ dbl_pack
uvec2 f(double a) { return unpackDouble2x32(a); }
double g(double a) { return packDouble2x32(unpackDouble2x32(a)) * 2; }

//@ dbl_neg_nested
double f(double a, float b) { return -(a - -b) * -a + (+a); }

//@ dbl_int64
double f(int64_t a, double b) { return a * b + double(a); }

//@ dbl_modf
dvec2 f(double a) { double i; double r = modf(a * 3, i); return dvec2(r, i); }
float g(double a) { int e; double m = frexp(a, e); return float(ldexp(m, e)) + e; }

//@ dbl_isnan
bvec2 f(double a) { return bvec2(isnan(a), isinf(a)); }

//@ shader_sdf_scene
float box(vec3 p, vec3 b) { vec3 q = abs(p) - b; return length(max(q, 0.)) + min(max(q.x, max(q.y, q.z)), 0.); }
float torus(vec3 p, vec2 t) { return length(vec2(length(p.xz) - t.x, p.y)) - t.y; }
vec2 scene(vec3 p) { vec2 r = vec2(box(p, vec3(.5, .25, 1)), 1); float t = torus(p - vec3(1, 0, 0), vec2(1, .2)); if (t < r.x) r = vec2(t, 2); return r; }
vec3 grad(vec3 p) { vec2 e = vec2(.01, 0); return vec3(scene(p + e.xyy).x - scene(p - e.xyy).x, scene(p + e.yxy).x - scene(p - e.yxy).x, scene(p + e.yyx).x - scene(p - e.yyx).x); }
vec3 grad2(vec3 p) { vec2 k = vec2(1, -1); const float h = .01; return k.xyy * scene(p + k.xyy * h).x + k.yyx * scene(p + k.yyx * h).x + k.yxy * scene(p + k.yxy * h).x + k.xxx * scene(p + k.xxx * h).x; }

//@ shader_march
mat2 rot(float a) { float c = cos(a), s = sin(a); return mat2(c, -s, s, c); }
float map(vec3 p) { p.xz *= rot(p.y * .3); p.xz = abs(p.xz) - .5; return min(length(p) - .4, p.y + 1.); }
vec4 march(vec3 ro, vec2 uv) { vec3 rd = normalize(vec3(uv, 1.5)); float t = 0.; int i; for (i = 0; i < 24; ++i) { float d = map(ro + rd * t); if (d < 1e-3 || t > 20.) break; t += d * .5; } return vec4(ro + t * rd, i < 24); }

//@ shader_golf
vec4 g1(vec2 u) { vec4 o = vec4(0); float i = 0.; for (o *= i; i++ < 5.; o += (cos(i + u.x + vec4(0, 1, 2, 3)) + 1.) / i); return o / 5.; }
vec4 g2(vec2 u, float t) { vec4 o; float i, z, d; i = z = d = 0.; for (o = vec4(0); i++ < 8.; o += (cos(z + vec4(6, 1, 2, 0)) + 1.) / d) { vec3 p = z * normalize(vec3(u + u, 0) - vec2(4, 3).xyy); p.z += 5.; p.xy *= mat2(cos(z + t * .1 + vec4(0, 11, 33, 0))); z += d = .5 + .1 * abs(length(p) - 2.); } return tanh(o / 20.); }
vec3 g3(vec2 p) { vec3 c; float l = length(p); for (int i = 0; i < 3; i++) { vec2 uv = p; l += .07; uv += p / l * (sin(l) + 1.) * abs(sin(l * 3.)); c[i] = .1 / (length(mod(uv, 1.) - .5) + .1); } return c / l; }
vec2 g4(vec2 v) { vec2 z = v; for (int i = 0; i++ < 4;) z = vec2(z.x * z.x - z.y * z.y, 2. * z.x * z.y) * .3 + v; return z; }

//@ shader_defines
#define SM(a, b, t) smoothstep(a, b, t)
#define RO(a) mat2(cos(a), -sin(a), sin(a), cos(a))
#define TT(p) (sin((p).x) * cos((p).y))
#define rep(p, r) (mod(p + r * .5, r) - r * .5)
#define PI acos(-1.)
#define FOR(i, n) for (int i = 0; i < n; i++)
float df(vec2 p) { p *= RO(PI / 4.); p = rep(p, 3.); float s = SM(.0, 1., p.x) * SM(1., .0, p.y); FOR(i, 3) s += TT(p * float(i + 1)) / 4.; return s; }

//@ shader_hsv
vec3 hsv(float h, float s, float v) { vec3 k = clamp(abs(mod(h * 6. + vec3(0, 4, 2), 6.) - 3.) - 1., 0., 1.); return v * mix(vec3(1), k, s); }
vec3 pal(float t) { return .5 + .5 * cos(6.2831853 * (t * vec3(1, .7, .4) + vec3(0, .15, .2))); }
vec3 aces(vec3 x) { x = abs(x); return clamp((x * (2.5 * x + .03)) / (x * (2.4 * x + .6) + .14), 0., 1.); }

//@ shader_int_noise
uint h1(uint n) { n = (n << 13U) ^ n; return n * (n * n * 15731U + 789221U) + 1376312589U; }
float value(ivec2 p) { return float(h1(uint(p.x + p.y * 57)) & 0x7fffffffU) / float(0x7fffffff); }
float noise2(vec2 x) { ivec2 i = ivec2(floor(x)); vec2 f = fract(x); f *= f * (3. - 2. * f); return mix(mix(value(i), value(i + ivec2(1, 0)), f.x), mix(value(i + ivec2(0, 1)), value(i + 1), f.x), f.y); }
float fbm(vec2 p) { float s = 0., a = .5; for (int i = 0; i < 4; i++, a *= .5, p = mat2(.8, .6, -.6, .8) * p * 2.) s += a * noise2(p); return s; }

//@ shader_voronoi
vec2 cell(ivec2 c) { uvec2 q = uvec2(c); uint n = q.x * 374761393u + q.y * 668265263u; n = (n ^ (n >> 13)) * 1274126177u; return vec2(n & 0xffffu, n >> 16) / 65535.; }
float voro(vec2 x) { ivec2 n = ivec2(floor(x)); vec2 f = x - vec2(n); float m = 8.; for (int j = -1; j <= 1; j++) for (int i = -1; i <= 1; i++) { ivec2 g = ivec2(i, j); vec2 r = vec2(g) + cell(n + g) - f; m = min(m, dot(r, r)); } return sqrt(m); }

//@ shader_literals
float lits(float x) { return 1.*x + .5 + 1.e1 + 5e-1f + 1E+1 + 0x10 + 010 + 3U + 2 + +x - -x - +-x + 1.5F; }
uint ulits(uint x) { return x + 0xFFFFFFFFu + 0xffu + (~0u >> 28) + (-1u & 7u) + 4294967295u; }
int ilits(int x) { return - -x + ~x + -(-3) + (x, 4) + 0x7fffffff; }

//@ shader_ctors
vec4 c1(vec2 a, float b, ivec2 i) { return vec4(a, b, 1) + vec4(i, a) + vec4(b) + vec4(1, vec3(a.x, i)) + vec4(vec2(i.x, 2), bvec2(i)); }
mat3 c2(vec2 a, mat2 m) { return mat3(m) + mat3(a, 1, a.yx, 0, 0, 1, a.x) + mat3(vec3(a, 1), vec3(m[0], 2), vec3(3)); }
mat2 c3(mat4 m, float f) { return mat2(m) * mat2(f) + mat2(vec4(m[2])) + mat2(1, 2, 3, f); }
ivec3 c4(vec3 v, uvec2 u) { return ivec3(v) + ivec3(u, v.x) + ivec3(true, false, 1.9); }
vec3 c5(vec4 v) { return vec3(v) + vec3(vec2(v), v) + vec3(v.x, v.yz) + vec2(v).xyx; }

//@ shader_chain_side
vec3 s1(vec3 a, vec3 b) { vec3 c, d; c = d = a + b; c.xy = d.yz = b.zx; return c * d; }
int s2(int a) { int b = a++ * 2; int c = --b; c += b -= a; return a + b * 3 + c * 5; }
float s3(float a) { float b; float c = (b = a * 2.) + b; return c; }
int s4(int i) { int a[4] = { 1, 2, 3, 4 }; int k = abs(i) % 3; a[k++] = 9; a[k] += a[k - 1]; return a[0] + a[1] * 10 + a[2] * 100 + a[3] * 1000; }
vec2 s5(vec2 v) { v.x += v.y *= 2.; v.yx *= v; return v; }

//@ shader_mat_mix
mat3 skew(vec3 v) { return mat3(0, v.z, -v.y, -v.z, 0, v.x, v.y, -v.x, 0); }
mat3 rodr(vec3 k, float a) { mat3 K = skew(normalize(k)); return mat3(1) + sin(a) * K + (1. - cos(a)) * K * K; }
vec3 mm(mat3 a, vec3 v) { v *= a; v = a * v * a; a *= a; a /= 2.; a[1] += v; a[2].xy *= mat2(a); return v + a[2] - a[1]; }
mat4 persp(float f, float a) { f = abs(f) + 1.; a = abs(a) + 1.; return mat4(f / a, 0, 0, 0, 0, f, 0, 0, 0, 0, -1.02, -1, 0, 0, -.2, 0); }
vec4 pr(vec3 p, float f) { vec4 q = persp(f, 1.5) * vec4(p, 1); return q / q.w; }

//@ shader_ray_struct
struct Ray { vec3 o, d; };
struct Hit { float t; vec3 n; bool ok; };
Hit sph(Ray r, vec4 s) { Hit h = Hit(0., vec3(0), false); vec3 oc = r.o - s.xyz; float b = dot(oc, r.d), c = dot(oc, oc) - s.w * s.w, k = b * b - c; if (k >= 0.) { h.t = -b - sqrt(k); h.ok = h.t > 0.; h.n = (r.o + r.d * h.t - s.xyz) / s.w; } return h; }
vec4 shade(vec3 o, vec2 uv) { Hit h = sph(Ray(o, normalize(vec3(uv, 1))), vec4(0, 0, 4, 5)); return h.ok ? vec4(h.n * .5 + .5, h.t) : vec4(0); }

//@ shader_bits2
uint rev(uint b) { return bitfieldReverse(b) ^ (b << 16 | b >> 16); }
int bf(int v, int o) { o &= 15; return bitfieldExtract(v, o, 5) + bitfieldInsert(v, 3, o, 4) + bitCount(v) + findLSB(v) + findMSB(v); }
ivec2 bf2(uvec2 v) { return findMSB(v) + bitCount(v) * 2 - findLSB(v); }

//@ shader_packs
uint p1(vec4 v) { return packUnorm4x8(v) ^ packSnorm4x8(v * .3); }
uint p2(vec2 v) { return packHalf2x16(v * .37); }
vec4 p3(uint u) { return unpackUnorm4x8(u) + unpackSnorm4x8(u); }
vec2 p4(uint u) { return unpackSnorm2x16(u) + unpackUnorm2x16(u) + unpackHalf2x16(u & 0x3bff3bffu); }

//@ shader_loops
int gcd(int a, int b) { a = abs(a); b = abs(b); while (b != 0) { int t = a % b; a = b; b = t; } return a; }
float lp(vec4 v) { float s = 0.; for (int i = v.length(); i-- > 0;) { if (v[i] < 0.) continue; s += v[i] * float(i); } return s; }
float lp2(float a) { a = abs(a); float n = 0.; do { a -= .75; if (a < 0.) break; n += a; } while (n < 9.); return n; }

//@ shader_builtins_mix
vec3 b1(vec3 v, float t) { return max(v, t) + min(v, 0.) + clamp(v, -1., t + 5.) + pow(abs(v), vec3(2)) + mix(v, vec3(0), .5) + smoothstep(0., 1., v) + step(0., v) + mod(v, 2.) + mod(v, vec3(3, 2, 1)); }
ivec3 b2(ivec3 a, int k) { return max(a, k) + min(a, 5) + clamp(a, -2, 2) + abs(a) * sign(a) + a % 7 + (a << 1) - (a >> 1) + (a & k | 3); }
float b3(vec2 v) { return atan(v.y, v.x) + atan(v.x) + length(v) + distance(v, v.yx) + dot(normalize(v), v) + exp2(v.x) + inversesqrt(v.x * v.x + 1.) + radians(v.x) + degrees(v.y); }

//@ shader_bool_sel
vec3 bs(vec3 a, vec3 b) { bvec3 k = greaterThan(a, b); return mix(b, a, k) + vec3(k) + vec3(lessThanEqual(a, b)) * 2. + (any(k) ? a : b) + (all(k) ? 1. : 0.) + (k == bvec3(true) ? 3. : 4.); }
int bs2(ivec3 a) { return int(a.x > 0) + int(a.y > 0) * 2 << 1 | int(a.z > 0); }
bool bs3(int a, float b, bool c) { return a != 0 && b > 0. || !c && (a != 3) != ((a & 1) == 0); }

//@ shader_arr
const vec2 OFF[4] = { vec2(1, 0), vec2(0, 1), vec2(-1, 0), vec2(0, -1) };
vec2 ar(vec2 p, int k) { vec2 s = vec2(0); for (int i = 0; i < 4; i++) s += OFF[i] * float(i + k) * p.yx; return s + OFF[k & 3]; }
float ar2(vec3 a) { vec3 v[3] = { a, a.yzx, a.zxy }; float s = 0.; for (int i = 0; i < 3; i++) { vec3 t = v[i]; v[(i + 1) % 3] += t; s += t[i] * v[i].x; v[i].zx = t.xy; } return s + v[0].z - v[2].x; }

//@ shader_outs
void o1(vec3 v, out float a, out vec2 b, out int c) { a = v.x, b = v.yz; c = int(v.z); b.x += a; a = float(c) * b.y; }
void o2(inout vec3 p, float k) { p = p.zxy * k; p.y -= k; }
vec3 o3(vec3 p) { o2(p, 2.); float a; vec2 b; int c; o1(p, a, b, c); return vec3(a, b) + float(c); }

//@ shader_int_sat
int i1(int a, int b) { return a / (b == 0 ? 1 : b) * 3 - a % 5 + (a >> 31) + (a ^ b) - (a | b) * -1; }
uint i2(uint a, int b) { return (a >> (b & 7)) + uint(b) * 3u - a / 7u + (a & uint(~b)); }
uvec3 i3(uvec3 v) { v = v * 1664525u + 1013904223u; v.x += v.y * v.z; v.y += v.z * v.x; v.z += v.x * v.y; v ^= v >> 16u; v.x += v.y * v.z; return v; }

//@ order_rng_args
float rnd(inout uint s) { s = s * 1664525u + 1013904223u; return float(s >> 8) / 16777216.0; }
vec3 r3(uint s) { return vec3(rnd(s), rnd(s), rnd(s)); }
vec2 r2(uint s) { vec2 u = vec2(rnd(s), rnd(s)); return u; }
mat3 rmm(uint s) { return mat3(rnd(s), rnd(s), rnd(s), rnd(s), rnd(s), rnd(s), rnd(s), rnd(s), rnd(s)); }

//@ order_compound_alias
float bump(inout vec3 v) { v = v.yzx + 1.; return v.x; }
vec3 ca1(vec3 v) { v *= bump(v); return v; }
vec3 ca2(vec3 v) { v.x += bump(v); return v; }
vec3 ca3(vec3 v) { v.yz -= bump(v); return v; }

//@ order_ternary_alias
float bump(inout vec3 v) { v = v.yzx + 1.; return v.x; }
float ta1(vec3 v) { float r = v.x > 0. ? v.y : bump(v); return r + v.x; }
float ta2(vec3 v) { return (v.x > 0. ? bump(v) : v.z) * v.x; }

//@ order_alias_args
float bump(inout vec3 v) { v = v.yzx + 1.; return v.x; }
vec3 aa2(vec3 v) { return vec3(v.x, bump(v), v.x); }

//@ order_struct_arg_order
struct S { float a; vec3 b; };
float nx(inout float s) { s = s * .5 + 1.; return s; }
S mk(float s) { return S(nx(s), vec3(nx(s), nx(s), 1)); }

//@ dblfn_comps
double f1(dvec3 v, float s) { return max(v.x, v.y) * s; }
double f2(dvec3 v, float s) { return min(v.x, v.y) * s + clamp(v.x, v.y, v.z + 9.) / (s * s + 1.); }
double f3(dvec3 v, float s) { return abs(v.x) * s + sign(v.y) * s + floor(v.x) * s + ceil(v.y) * s + trunc(v.z) * s; }
double f4(dvec3 v, float s) { return fract(v.x) * s + sqrt(v.x * v.x) * s + roundEven(v.z) * s; }
double f5(dvec3 v, float s, bool b) { return fma(v.x, v.y, v.z) * s + max(v.x, 0.5) * s + mix(v.x, v.y, b) * s; }
double f6(dvec3 v, float s) { return max(v[0], v[1]) * s + max(v[2], s) * s; }
double f7(dvec3 v, float s) { return mod(v.x, 1.5) * s + mix(v.x, v.y, v.z) * s + step(v.x, v.y) * s + smoothstep(v.x, v.x + 2., v.y) * s; }
double f8(dmat2 m, float s) { return determinant(m) * s + s / determinant(m * 2.); }
double f9(dmat3 m, float s) { return determinant(m) * s + determinant(m) * determinant(m); }

//@ dblfn_values
double f1(double d, float s) { return abs(d * s) * s; }
double f2(double d, float s) { return max(d * s, 1.0) * s + min(d * s, s) * s; }
double f3(double d, float s) { return clamp(d * s, -1.0, 2.0) * s + fract(d * s) * s + floor(d + s) * s; }
double f4(double d, float s) { return fma(d * s, d, s) * s + mix(d * s, d, 0.5) * s + mod(d * s, 1.0) * s; }
double f5(double d, float s) { return max(abs(d + s), abs(d - s)) * s + sign(d * s) * s + sqrt(d * d + 1.) * s; }
double f7(dvec3 v, float s) { return abs(v.x * v.y) * s + max(v.x + v.y, v.z * s) * s; }

//@ dblfn_const
const dvec3 K = dvec3(1, 2, 4) / 3.0;
double f1(float s) { return max(K.x, K.y) * s + abs(K.z) * s; }
double f2(const dvec3 v, float s) { return max(v.x, v.y) * s + clamp(v.x, v.y, v.z) * s; }
double f3(const dmat2 m, float s) { return determinant(m) * s; }

//@ dblfn_ternary
double f1(dvec3 v, float s, bool c) { double r = c ? max(v.x, v.y) : 1.0; return r * s; }
double f2(dvec3 v, float s, bool c) { double r = c ? abs(v.x) : max(v.y, v.z); return r * s; }
double f3(dvec3 v, float s, bool c) { double r = max(v.x, v.y); if (c) r = min(v.x, 1.0); r += abs(v.z); return r * s; }
float f4(dvec3 v, float s) { float f = float(max(v.x, v.y)); f += float(abs(v.z)); int i = int(max(v.x, v.y)); return f * s + float(i); }
dvec3 f5(dvec3 v, float s) { return v * max(v.x, v.y) + dvec3(abs(v.x), max(v.y, v.z), s) * abs(v.z); }
bool f6(dvec3 v, float s) { return max(v.x, v.y) > s || abs(v.z) < 1.0; }

//@ dblfn_pack
double f1(uvec2 u, float s) { u.y = (u.y & 0xfffffu) | 0x3ff00000u; return packDouble2x32(u) * s; }

//@ misc_round_half
float rh1(vec3 v) { return roundEven(floor(v.x) + .5); }
float rh2(vec3 v) { float f = floor(v.x) + .5; return roundEven(f) + roundEven(f * 1.0) * 10.; }
float rh3(vec3 v) { return roundEven(2.5) + roundEven(-0.5) * 10. + roundEven(v.x * 0. + 4.5) * 1000.; }

//@ misc_int_literals
int il2(int i) { return (i + 0x7fffffff) ^ 0x7ffffff0; }
float il3(int i) { return i / 2 * 2.0 + 7 / 2 + 7 / 2. + -7 / 2 + 1 / 3 * i; }
uint il4(uint u) { return u * 2654435769u + (1u << 31) + (u << 5 >> 5); }

//@ misc_int16_steps
int s1(int16_t a, int16_t b) { a = int16_t(a * 9000); b = int16_t(b * 7000); int16_t c = a + b; return c / 2; }
int s5(i16vec2 a) { a *= int16_t(9000); return (a.x + a.y) / 2; }

//@ misc_index_rvalue
float ir1(vec4 v, int i) { i &= 1; return v.zyx[1] + (v * 2.)[i] + v.wz[i] * 3. + (v.xy + v.zw)[1] + (-v)[2]; }
float ir2(mat3 m, vec3 v) { return transpose(m)[0].yzx[1] + (m * v)[2] + (m * 2.)[1][0] + (m + m)[2].zx.y + m[1].zyx[0] + m[2].xz.x; }
mat3 ir4(mat3 m, int i) { m[1].zy = m[0].xy; m[i & 1][2] -= 1.; m[0].xz += m[1][1]; return m; }

//@ misc_cond_assign
float ca1(float a, float b) { float r; if ((r = a - b) > 0.) r *= 2.; while ((a -= 1.0) > 0.0) r += a; return r; }
int ca2(int a) { int n = 0; for (int b; (b = a) > 0 && n < 9; a >>= 1) n += b & 1; return n; }
vec3 ca3(vec3 v) { vec3 r = vec3(0); for (vec3 p = vec3(0); p.x < 3.; p += 1.) r += p * v; return r; }

//@ misc_overload_builtin
float mx(float a, float b, float c) { return max(a, max(b, c)); }
float saturate(float a) { return clamp(a, 0., 1.); }
vec3 saturate(vec3 a) { return clamp(a, 0., 1.); }
float ob1(vec3 v) { return mx(v.x, v.y, v.z) + max(v.x, v.y) + saturate(v.x) + saturate(v.x * 2.); }
vec3 ob2(vec3 v) { return saturate(v) + saturate(v.zyx) + saturate(v * .5); }

//@ misc_c_names
float gamma(float x) { return x * x; }
vec3 hypot(vec3 a, float b) { return sqrt(a * a + b * b); }
float exp10(float x) { return exp2(x * 3.); }
float y1(float x) { return x + 1.; }
float remainder(float a, float b) { return a - b * floor(a / b); }
float cn(vec3 v) { float index = 2., time = 3., read = 1., j0 = 4.; return gamma(v.x) + hypot(v, 2.).y + exp10(v.y * .1) + y1(v.z) + remainder(v.x, 2.) + index * time * read * j0; }

//@ misc_const_params
float cp1(const vec3 v, const mat3 m, const ivec3 i) { return v.x * m[0].y + m[1][2] * v.zy.x + float(i.x) * v.y + m[2].x + dot(v.xy, v.yz) + abs(i.y) + max(i.z, i.x) + max(v.x, v.y) + -v.z + i[1] * v[2]; }
int cp2(const uvec2 u, const ivec2 i, const bvec2 b) { return int(u.x) - i.x + int(u.y >> 3) + (b.y ? i.y : int(u.y)) + int(max(u.x, 3u)) + ~i.x + int(!b.x); }

//@ misc_uint_float_conv
float uf2(uint u, int i) { return u + float(i) + u / 2u + u * .5 + float(u * 16777619u) * 1e-6 + float(uint(i) - u) * 1e-6; }

//@ val_hash
float h2(vec2 p) { return fract(p.x * 43758.5453); }
float h4(float s) { return fract(s * 43758.5453); }
float h5(vec2 p) { return fract((p.x * 12.9898 + p.y * 78.233) * 43758.5453); }
float h6(vec2 p) { float n = p.x + p.y * 57.0; return fract(n * 1e4) + fract(floor(p.x) * 0.1031 * 1e5); }
float h7(vec2 p) { return fract(length(p) * 1e5) + fract(max(p.x, p.y) * 1e5) + fract(sqrt(p.x * p.x) * 1e5); }
float h8(mat3 m) { return fract(m[1].x * 43758.5453) + fract(determinant(m) * 10.1); }

//@ val_cond
float c1(vec3 v, float s, bool c) { return c ? v.x * 2.0 : 0.; }
float c2(vec3 v, float s, bool c) { return c ? v.x * 2.0f : 0.0f; }
float c3(vec3 v, float s, bool c) { return (c ? -v.x : v.x) + (c ? v.x : -v.x) + (c ? v.x * v.y : v.z); }
float c4(vec3 v, float s, bool c) { return (c ? v.x * v.y : s) + (c ? s : v.x * v.y) + (c ? v.x * 0.5 : v.x * v.y); }
float c5(vec3 v, float s, bool c) { return (c ? s * 2.0 : 0.0f) + (c ? 1.0f : s * v.x) + (c ? sin(v.x) : 1.0) + (c ? 0. : max(v.x, v.y)); }
float c6(vec3 v, float s, bool c) { return (c ? floor(s) : s) + (c ? floor(v.x) : 1.0) + (c ? floor(s) : ceil(v.y)) + (c ? floor(v.x) : v.x) + (c ? round(s) : 0.0f); }
float c7(vec3 v, float s, bool c) { return (c ? floor(s) : s * 2.0) + (c ? fract(v.x) : floor(v.y)) + (c ? dot(v, v) : v.x * 0.1) + (c ? length(v) : 0.0f); }

//@ val_int
int i1(vec3 v, float s) { int i = int(floor(s)); int j = int(floor(v.x * 8.0) + 1.); return i + j * 10; }
float i5(ivec3 i, uvec3 u) { return i.x / 2.0 + u.y * 0.25 + i.x / 2 + (i.y + 0.5) / 3.0 + float(i.x) / u.z; }
int i6(ivec3 i) { int a = max(i.x, i.y); int b = abs(i.z) + min(i.x, 3); return a + b * clamp(i.x, 0, 5); }

//@ val_cmp
bool q1(vec3 v) { v.x = 0.1; return v.x > 0.1 || v.x < 0.1 || v.x != 0.1; }
bool q2(vec3 v) { v.y = 0.7; return v.y == 0.7 && v.y >= 0.7 && v.y <= 0.7 && 0.7 == v.y; }
bvec3 q3(vec3 v, float s) { return bvec3(v.x < v.y, v.x > s, s <= v.z); }
int q4(vec3 v, ivec3 i) { return int(v.x > 0.) + int(i.y < 2.5) * 8 + int(v.x < i.z) * 16 + int(v.x > 1.0f) * 32; }

//@ val_types
float t1(f16vec3 h, vec3 v) { return h.x * v.x + v.z / h.z + float(h.x * h.y); }
double t3(dvec3 d, vec3 v, float s) { return d.x * v.x + d[0] * v.y + v.z * d[1] + d.y * s + v.x * v.y + max(d.x, v.x); }
vec3 t5(vec3 v) { v.x *= 0.1; v.y = v.y * 0.1 + v.x; v.z += v.x * 43.7 - 1.; v.xy = vec2(v.x * 0.3); v[0] = v.y * 0.7; return v * (v.x * 0.7) + sin(v.x) * v; }
float t6(vec3 v, mat3 m) { m[0].x = v.x * 0.1; m[1][2] = v.y * 0.1; m[1].x *= 0.3; return m[0].x * 0.7 + m[0].y * m[1].x + m[1][2] + m[0].x * 0.1 + m[2].z * 3 + abs(m[0].x); }

//@ val_user
float g(float a) { return a * 0.1; }
vec3 h(vec3 a, float b) { return a * b; }
void w(inout float a, float b) { a += b * 0.1; }
float u1(vec3 v) { return g(v.x * 0.1) + g(max(v.x, v.y)) + h(v, v.x * 0.3).y + g(floor(v.y)) + h(vec3(v.x * 2.0), sin(v.y)).z; }
float u2(vec3 v) { float a = v.x * 0.1; w(a, v.y * 0.3); w(a, floor(v.z)); return a; }
float u4(const vec3 v, const float s) { return fract(max(v.x, v.y) * 43758.5453) + max(v.x, 0.5) * 0.1 + max(v.x, s) * 0.1 + floor(v.y) * 0.1 + min(s, v.z) * 0.7; }

//@ val_bits
float b1(uint n) { return uintBitsToFloat((n >> 9) | 0x3f800000u) - 1.0; }
float b2(uint n) { n = n * 1664525u + 1013904223u; return n * (1.0 / 4294967296.0) + (n >> 8) * 0.00001 + float(n) * 2.3283064365386963e-10; }
float b3(uvec3 n) { return n.x * (1.0 / 4294967295.0) + float(n.y & 0xffffu) / 65535.0; }
float b4(mat3 m, vec3 v) { return determinant(m) * 0.1 + dot(v, m * v) * 0.3 + mix(v.x, v.y, v.z > 0.) * 0.1; }

//@ val_indexed
float vi1(vec3 v, mat3 m) { return mod(v[0], 0.5) + atan(v[0], 2.0) + pow(abs(v[0]), 2.0) + max(v[0], 0.5) + clamp(m[1][0], 0.0, 1.0) + min(v[1], m[1][0]) + step(0.5, v[2]); }

//@ app_noise
vec2 hash2(vec2 p) { p = vec2(dot(p, vec2(127.1, 311.7)), dot(p, vec2(269.5, 183.3))); return -1.0 + 2.0 * fract(p * 0.131); }
float vnoise(vec2 p) {
    vec2 i = floor(p), f = fract(p);
    vec2 u = f * f * (3.0 - 2.0 * f);
    return mix(mix(dot(hash2(i), f), dot(hash2(i + vec2(1, 0)), f - vec2(1, 0)), u.x),
               mix(dot(hash2(i + vec2(0, 1)), f - vec2(0, 1)), dot(hash2(i + 1.), f - 1.), u.x), u.y);
}
float fbm(vec2 p) { float a = .5, s = 0.; mat2 m = mat2(1.6, 1.2, -1.2, 1.6); for (int i = 0; i < 4; i++) { s += a * vnoise(p); p = m * p * 1.01; a *= .5; } return s; }
float tnoise(vec2 x) { vec2 p = floor(x), w = fract(x); float n = p.x + p.y * 157.0; vec4 h = fract(vec4(n, n + 1.0, n + 157.0, n + 158.0) * .1031); return mix(mix(h.x, h.y, w.x), mix(h.z, h.w, w.x), w.y); }
vec3 mod289(vec3 x) { return x - floor(x * (1.0 / 289.0)) * 289.0; }
vec3 permute(vec3 x) { return mod289(((x * 34.0) + 1.0) * x); }
float simplex(vec2 v) {
    const vec4 C = vec4(0.211324865405187, 0.366025403784439, -0.577350269189626, 0.024390243902439);
    vec2 i = floor(v + dot(v, C.yy)), x0 = v - i + dot(i, C.xx), i1 = (x0.x > x0.y) ? vec2(1.0, 0.0) : vec2(0.0, 1.0);
    vec4 x12 = x0.xyxy + C.xxzz; x12.xy -= i1;
    vec3 p = permute(permute(mod289(i.y + vec3(0.0, i1.y, 1.0))) + i.x + vec3(0.0, i1.x, 1.0));
    vec3 m = max(0.5 - vec3(dot(x0, x0), dot(x12.xy, x12.xy), dot(x12.zw, x12.zw)), 0.0); m = m * m; m = m * m;
    vec3 x = 2.0 * fract(p * C.www) - 1.0, h = abs(x) - 0.5, ox = floor(x + 0.5), a0 = x - ox;
    m *= 1.79284291400159 - 0.85373472095314 * (a0 * a0 + h * h);
    vec3 g; g.x = a0.x * x0.x + h.x * x0.y; g.yz = a0.yz * x12.xz + h.yz * x12.yw; return 130.0 * dot(m, g);
}

//@ app_bits
uint pcg(uint v) { uint s = v * 747796405u + 2891336453u; uint w = ((s >> ((s >> 28u) + 4u)) ^ s) * 277803737u; return (w >> 22u) ^ w; }
uvec3 pcg3d(uvec3 v) { v = v * 1664525u + 1013904223u; v.x += v.y * v.z; v.y += v.z * v.x; v.z += v.x * v.y; v ^= v >> 16u; v.x += v.y * v.z; v.y += v.z * v.x; v.z += v.x * v.y; return v; }
vec3 rand3(uvec3 v) { return vec3(pcg3d(v) & 0xffffffu) / float(0x1000000); }
float radical(uint b) { b = (b << 16) | (b >> 16); b = ((b & 0x55555555u) << 1) | ((b & 0xAAAAAAAAu) >> 1); return float(b) * 2.3283064365386963e-10; }
uint packC(vec4 c) { uvec4 u = uvec4(clamp(c, 0., 1.) * 255. + .5); return u.x | u.y << 8 | u.z << 16 | u.w << 24; }
vec4 unpackC(uint p) { return vec4((uvec4(p) >> uvec4(0, 8, 16, 24)) & 0xffu) / 255.0; }
int gcd(int a, int b) { a = abs(a) % 97; b = abs(b) % 89; while (b != 0) { int t = a % b; a = b; b = t; } return a; }

//@ app_brdf
const float PI = 3.14159265;
struct Surf { vec3 base; float rough; float metal; };
float pow5(float x) { float y = x * x; return y * y * x; }
vec3 fresnel(vec3 f0, float c) { return f0 + (1. - f0) * pow5(1. - c); }
float ggx(float nh, float a) { float a2 = a * a; float d = (nh * a2 - nh) * nh + 1.; return a2 / max(PI * d * d, 1e-6); }
vec3 shade(Surf s, vec3 n, vec3 v, vec3 l) {
    vec3 h = normalize(v + l); float nl = clamp(dot(n, l), 0., 1.), nh = clamp(dot(n, h), 0., 1.), lh = clamp(dot(l, h), 0., 1.);
    float a = max(s.rough * s.rough, .002); vec3 f0 = mix(vec3(.04), s.base, s.metal), f = fresnel(f0, lh);
    return ((1. - f) * (1. - s.metal) * s.base / PI + ggx(nh, a) * f) * nl;
}
vec3 lit(vec3 b, vec3 n, vec3 v, vec3 l) { Surf s = Surf(clamp(abs(b), 0., 1.), fract(b.x * .37), b.y > 0. ? 1. : 0.); return shade(s, normalize(n + .01), normalize(v + .02), normalize(l + .03)); }

//@ app_sdf
float box(vec3 p, vec3 b) { vec3 q = abs(p) - b; return length(max(q, 0.)) + min(max(q.x, max(q.y, q.z)), 0.); }
float torus(vec3 p, vec2 t) { vec2 q = vec2(length(p.xz) - t.x, p.y); return length(q) - t.y; }
float smin(float a, float b, float k) { float h = clamp(.5 + .5 * (b - a) / k, 0., 1.); return mix(b, a, h) - k * h * (1. - h); }
mat2 rot(float a) { float s = sin(a), c = cos(a); return mat2(c, -s, s, c); }
float map(vec3 p) { p.xz *= rot(.5); return smin(box(p, vec3(.5, .4, .3)), torus(p - vec3(0, .2, 0), vec2(.8, .2)), .1); }
vec3 normal(vec3 p) { vec2 e = vec2(.01, 0); return normalize(vec3(map(p + e.xyy) - map(p - e.xyy), map(p + e.yxy) - map(p - e.yxy), map(p + e.yyx) - map(p - e.yyx)) + 1e-4); }
float march(vec3 o) { vec3 d = normalize(vec3(0, .1, 1) - o * .1); float t = 0.; for (int i = 0; i < 12; ++i) { float h = map(o + d * t); if (h < .001 || t > 20.) break; t += h; } return t; }

//@ app_color
vec3 aces(vec3 x) { const float a = 2.51, b = .03, c = 2.43, d = .59, e = .14; x = abs(x); return clamp((x * (a * x + b)) / (x * (c * x + d) + e), 0., 1.); }
vec3 srgb(vec3 c) { c = fract(c); return mix(1.055 * pow(c, vec3(1. / 2.4)) - .055, c * 12.92, lessThanEqual(c, vec3(.0031308))); }
float lin(float c) { return c <= 0.04045 ? c / 12.92 : pow((c + 0.055) / 1.055, 2.4); }
vec3 lin3(vec3 c) { c = fract(c); return vec3(lin(c.r), lin(c.g), lin(c.b)); }
vec3 hsv(vec3 c) { vec4 K = vec4(1.0, 2.0 / 3.0, 1.0 / 3.0, 3.0); vec3 p = abs(fract(c.xxx + K.xyz) * 6.0 - K.www); return c.z * mix(K.xxx, clamp(p - K.xxx, 0.0, 1.0), clamp(c.y, 0., 1.)); }
vec3 palette(float t) { return .5 + .5 * cos(6.28318 * (vec3(1., 1., .5) * t + vec3(.8, .9, .3))); }

//@ app_matrix
mat3 axisAngle(vec3 v, float a) { v = normalize(v + .01); float s = sin(a), c = cos(a), t = 1. - c; return mat3(t * v.x * v.x + c, t * v.x * v.y - s * v.z, t * v.x * v.z + s * v.y, t * v.x * v.y + s * v.z, t * v.y * v.y + c, t * v.y * v.z - s * v.x, t * v.x * v.z - s * v.y, t * v.y * v.z + s * v.x, t * v.z * v.z + c); }
mat4 look(vec3 e, vec3 at) { vec3 z = normalize(at - e + .01), x = normalize(cross(vec3(0, 1, 0), z)), y = cross(z, x); return mat4(vec4(x, 0.), vec4(y, 0), vec4(z, 0.), -dot(x, e), -dot(y, e), -dot(z, e), 1); }
mat4 persp(float f, float a) { mat4 m = mat4(0.); m[0][0] = f / max(abs(a), .1); m[1][1] = f; m[2][2] = 100. / (100. - .1); m[2][3] = 1.; m[3][2] = -.1 * m[2][2]; return m; }
vec3 quatRot(vec4 q, vec3 v) { q = normalize(q + .01); return v + 2. * cross(q.xyz, cross(q.xyz, v) + q.w * v); }
vec3 apply(vec3 v, vec3 a) { mat3 m = axisAngle(a, .7); return m * v + v * m + (mat4(m) * vec4(v, 1)).xyz + transpose(m)[1]; }

//@ app_blur
float gauss(float x, float s) { return exp(-x * x / (2. * s * s)); }
float conv(vec4 a, vec4 b) { float v[8]; for (int i = 0; i < 4; i++) { v[i] = a[i]; v[i + 4] = b[i]; } float s = 0., w = 0.; for (int i = 0; i < 8; i++) { float g = gauss(float(i) - 3.5, 1.7); s += v[i] * g; w += g; } return s / w; }
vec4 sort4(vec4 v) { for (int i = 0; i < 3; i++) for (int j = 0; j < 3 - i; j++) if (v[j] > v[j + 1]) { float t = v[j]; v[j] = v[j + 1]; v[j + 1] = t; } return v; }
float cubic(vec4 p, float x) { x = fract(x); return p[1] + .5 * x * (p[2] - p[0] + x * (2. * p[0] - 5. * p[1] + 4. * p[2] - p[3] + x * (3. * (p[1] - p[2]) + p[3] - p[0]))); }

//@ app_ray
bool sphere(vec3 o, vec3 d, float r, out float t) { float b = dot(o, d), c = dot(o, o) - r * r, h = b * b - c; t = -1.; if (h < 0.) return false; t = -b - sqrt(h); return t > 0.; }
float hit(vec3 o, vec3 d) { float t; if (sphere(o, normalize(d + .01), 1.5, t)) return t; return -t; }
vec2 slab(vec3 o, vec3 d) { vec3 m = 1. / (d + .013), n = m * o, k = abs(m) * .75; vec3 a = -n - k, b = -n + k; return vec2(max(max(a.x, a.y), a.z), min(min(b.x, b.y), b.z)); }

//@ stm_compound
int cm5(int i, ivec3 k, uvec3 u) { i += k.x; i -= int(u.y & 7u); i *= k.z; i ^= int(u.x); i |= k.y & 1; i <<= k.x & 3; i >>= u.z & 1u; return i; }
ivec3 cm6(ivec3 i, uvec2 u) { i.x <<= 2; i.yz >>= u & 3u; i.x |= 1; i.xy ^= i.yx; i.z &= ~1; return i; }
float cm4(float s, ivec3 i) { s += i.x; s *= i.y & 3; s /= 2; s -= i.z; return s; }
vec3 cm8(vec3 v, ivec3 i, uint u) { v += i; v.x *= u & 7u; v.yz -= i.xy; v /= 2; v.z += 1; return v; }

//@ stm_incdec
float in1(vec3 v) { float a = v.x++ + ++v.y; float b = v.z-- - --v.x; return a + b * 2. + v.x + v.y * 3. + v.z; }
int in2(ivec3 i) { int a = i.x++ * 2; a += --i.y; a -= i.z--; return a + i.x + i.y * 3 + i.z * 5; }
vec3 in3(vec3 v) { v++; v.xy--; vec3 w = v++; --w; return v + w * 2.; }
float in5(float s) { float a = s++; float b = ++s; s--; return a * b + -s + +s * 2. - -a; }
mat2 in6(mat2 m) { m[0][1]++; --m[1].x; m[1]++; m++; return m; }
int in4(ivec3 i) { int n = 0; i.x &= 7; while (i.x-- > 0) n += 2; for (i.y = 0; i.y < 4; i.y++) n += i.y; do n++; while (++i.z < 0 && n < 50); return n; }

//@ stm_cond
bvec3 cd3(bvec3 b) { b.x = !b.y; b.y = b.x && b.z; b.z = b.x != b.y; b.x = b.y ? b.z : !b.z; return b; }
int cd4(ivec3 i) { switch (i.x & 3) { case 0: return i.y; case 1: { int t = i.z; return t * 2; } case 2: case 3: i.y++; break; default: break; } return i.y * 3; }
float cd5(vec3 v, ivec3 i) { return (i.x > i.y ? v.x : v.y) + (i.x == 2 ? v.x : 1.) + (i.x > 0 ? 0.5 : v.z) + (i.x > 1 ? i.x : i.y); }
vec3 cd7(vec3 v, vec3 w, bool b) { vec3 r = b ? v : w; r += b ? v.xxy : w.yzx; r.xy = b ? v.xy : vec2(1); return r * (v == w ? 2. : 3.) + (v != v.xyz ? 1. : 0.); }

//@ stm_chain
float ch1(float s, vec3 v) { float a, b; a = b = v.x = s * 2.; v.y = v.z = a; return a + b + v.x + v.y * v.z; }
int ch2(ivec3 i) { int a = 0, b = 1; i.x = i.y = a = b + 2; i.z += i.x += 3; return a * 10 + i.x + i.y * 100 + i.z * 1000; }
float ch3(vec3 v) { float r = (v.x += 1., v.x * 2.); v.x = v.y, v.y = 3.; return r + v.x + v.y; }
vec3 ch4(vec3 v, vec3 w) { v.xy = w.zx = v.yz * 2.; v += w -= 1.; return v * w; }

//@ stm_conv
int cv2(vec3 v) { return int(v.x) + int(v.y * 3.7) + int(-v.z) + int(3.99) + int(-2.5); }
float cv4(bool b, bvec3 c, int i) { float s = float(b); s += float(c.z) + float(i) + int(b); return s * 2. + float(c.y) + float(i > 2); }
ivec3 cv3(vec3 v, uvec3 u) { ivec3 i = ivec3(v); i += ivec3(v * 2.5); i.x = int(u.y & 255u); return i + ivec3(v.x, u.x & 7u, 2.9); }
float cv9(ivec3 i, uvec3 u) { float s = i.x; vec3 v = i; v.y = u.x & 255u; s += v.y; uvec3 w = i & 7; uint k = i.x & 3; return s + v.z + float(w.y + k); }
bvec3 cv6(vec3 v, ivec3 i) { return bvec3(v.x, i.y, bool(i.z)); }

//@ lay_structs
struct Mat { vec3 kd; float ks; ivec2 id; };
struct Hit { float t; Mat m; mat3 frame; bool ok; };
Hit mk(vec3 v, int i) { return Hit(v.x, Mat(v.yzx, v.z * .5, ivec2(i, 1)), mat3(v, v.zxy, 1, 2, 3), v.x > v.y); }
Mat blend(Mat a, Mat b, float k) { a.kd = mix(a.kd, b.kd, k); a.ks += b.ks; a.id.x ^= b.id.y; return a; }
float st1(vec3 v, int i) { Hit h = mk(v, i), g = mk(v.zyx, i + 1); h.m = blend(h.m, g.m, .25); if (h.ok) h.frame[1].xz = g.m.kd.yx; return h.t + dot(h.m.kd, h.frame[1]) + h.m.ks + h.m.id.x + h.m.id.y * 10 + mk(v, 2).m.id.y; }
struct Mat; SHADER_MATH_INOUT_TYPE(Mat);
void upd(inout Mat m, out vec3 o, in float k) { m.kd.xz *= k; o = m.kd; m.id.y = 9; m.ks = o.x; }
float st2(vec3 v, int i) { Hit h = mk(v, i); vec3 o; upd(h.m, o, .5); upd(h.m, h.frame[0], 2.); return dot(o, h.frame[0]) + h.m.id.y + h.m.ks + h.frame[1].y; }
float st4(vec3 v) { Mat a = Mat(v, 1, ivec2(1)), b = a; b.kd.y += v.x; return (a == b ? 1. : 2.) + (a != b ? 10. : 20.); }

//@ lay_arrays
const vec3 K[2] = { vec3(.2, .7, .1), vec3(1, 2, 3) };
vec4 ar3(mat4 m, int i) { mat4 a[2]; a[0] = m; a[1] = transpose(m); a[i & 1][2] = m[1]; a[0][i & 3].yz *= 2.; a[1][2][0] = 7.; return a[0][2] + a[1][0] + a[i & 1][i & 3]; }
float ar4(vec3 v) { vec3 p[3]; p[0] = v; p[1] = v.zyx; p[2] = v * 2.; p[1].xy = p[2].yz; p[2][1] = p[0].x; vec3 t = p[0]; p[0] = p[2]; p[2] = t; float q = 0.; for (int i = 0; i < 3; i++) q += dot(p[i], K[i & 1]); return q; }

//@ prt_macros
#define float2 vec2
#define float3 vec3
#define lerp mix
#define saturate(x) clamp(x, 0.0, 1.0)
#define SQ(x) ((x) * (x))
#define ROT(a) mat2(cos(a), -sin(a), sin(a), cos(a))
#define FOR(i, n) for (int i = 0; i < n; i++)
#define PI 3.14159265359
#define iTime 1.25
vec3 pt1(vec2 uv, float t) { float3 c = float3(0); uv *= ROT(t); FOR(i, 3) { uv = abs(uv) - .3; c += float3(SQ(uv.x), SQ(uv.y), fract(uv.x * 3.1)) * .5; } return lerp(c, c.zyx, .3); }
float pt2(vec2 p, float a) { return mod(p.x, 3.0) + mod(p.y * 2.0, .7) + mod(a, 1.0) + SQ(p.x + a) + saturate(a) + saturate(p.x * 2.) + sin(iTime * PI + p.y); }
vec2 pt3(vec2 p) { return mod(p, 1.5) + mod(p + 1., float2(2, 3)) + saturate(p) * PI; }

//@ prt_globals
float g_acc = 0.;
uint g_seed;
const float EPS = 1e-3f, BIG = 1.e3;
const vec3 UP = vec3(0, 1, 0);
const int COUNT = 4;
const float HALF_PI = 3.14159265 * .5, SCALE = 1.0 / 3.0;
float gl1(uint s) { g_seed = s; vec4 c; for (int i = 0; i < 4; ++i) { g_seed = g_seed * 1103515245u + 12345u; c[i] = float(g_seed >> 16 & 0x7fffu) / 32768.0; } return c.x + c.y * 2.0 + c.z * 3.0 + c.w * 4.0; }
float gl2(vec3 v) { g_acc = 0.; for (int i = 0; i < COUNT; ++i) g_acc += v[i % 3] * float(i); g_acc *= BIG; return g_acc + EPS + dot(v, UP) + HALF_PI * v.x + SCALE; }

//@ prt_names
float nm1(vec3 normal, vec3 light, float time) { float step = dot(normal, light), index = time * 2., near = .1, far = 100., sign = step < 0. ? -1. : 1., scale = near / far, offset = index + sign; vec3 color = light * scale, pos = normal + offset; return color.x + pos.y * step; }
float nm3(vec3 a) { float abs = a.x, floor = a.y, exp = a.z; { float a = abs * 2.; abs = a + floor; } return abs * exp - floor; }
float nm4(vec3 v) { float r = length(v), theta = v.z / max(r, 1e-3), exp = v.y * .5, pow = theta * exp; return r + theta + pow; }

//@ prt_decl
float helper(in vec3 p, out vec2 uv, inout float k);
float aux(float x);
float dc1(vec3 p, float s) { vec2 q; float k = s; float r = helper(p, q, k); return r + q.x + q.y * 2. + k * 3. + aux(r); }
float helper(in vec3 p, out vec2 uv, inout float k) { uv = p.xy * k; k = aux(p.z); if (k > 1.) return uv.x; else if (k < -1.) return uv.y; return uv.x * uv.y; }
float aux(float x) { return x * .5 - 1.; }

//@ prt_literal
float lt1(float v) { return v * 1.e2 + .5f + 1.F + 5e-1 + 1E1f + 0x1F + 017 + 1u + 2U + 1.0e+2f * v; }
float lt2(float v) { return 1 / 2 + 1 / 2.0 + 3 / 2 * v + 7 % 4 + (1 << 4) + ~0 + -3 / 2 + (2 + 3) * .1 * v; }
float lt3(vec3 v) { return max(v.x, 0) + min(v.y, 1) + clamp(v.z, 0, 1) + pow(abs(v.x), 2) + mix(0, 1, v.y) + step(0, v.x) + smoothstep(0, 1, v.z) + mod(v.x, 2) + atan(v.y, 1) + max(1, 2) * v.x; }

//@ lit_half_comp
float hc2(f16vec3 h) { return fract(float(h.x) * 433.7) + float(h.x * h.y); }
bool hc1(f16vec3 h) { h.x = float16_t(0.1); return h.x < float16_t(0.1) || h.x != float16_t(0.1); }

//@ lit_int_comp
bool ic1(ivec3 i) { i.x = 16777217; return i.x > 16777216.0; }
float ic3(ivec3 i, uvec3 u) { return fract((u.x & 0xffffu) * 0.1031) + fract((i.y & 255) * 0.37) + (i.x & 7) * 0.1 + (u.y >> 3) * 0.3; }

//@ lit_int_var
float iv2(uint u) { return fract((u & 0xffffu) * 0.1031); }
float iv3(int i) { i &= 1023; return (i * 0.1 + 0.3) * 0.7; }
float iv4(int i) { i &= 0xffff; return fract(i * 0.1031) + fract((i + 0.5) * 17.31); }
float iv5(int i, int n) { i &= 255; float r = i / 255.0; return fract(r * 433.1) + fract(float(i) * .37); }

//@ lit_double_cmp
bool dq3(dvec2 d, vec2 f) { f.x = 0.1; d.x = f.x; return d.x == f.x && !(d.x < f.x) && f.x <= d.x; }

//@ lit_vec_cmp
bvec3 vq1(vec3 v) { v = vec3(0.1); return equal(v, vec3(0.1)); }
bool vq3(mat3 m) { m = mat3(0.1); return m[0].x == 0.1 && m[0] == vec3(0.1, 0, 0); }

//@ lit_mat_elem
float me2(mat3 m) { return fract(m[1].x * 433.7531) + fract(m[2].zx.x * 77.13) + fract(max(m[0].x, 0.1) * 99.7); }

//@ lit_fold
float fo1(float v) { return v * (0.1 + 0.2) + v / (1.0 / 3.0) + v * sqrt(2.0) + v * (2.0 / 3.0 * 0.7); }

//@ gx_var
float a1(float16_t h, float f) { float r = float(h); r += h; return r * float(h) + f * h + h * 0.5; }
float16_t a2(float16_t h, float16_t k) { float16_t r = h * k; r += h; r *= k; r -= -h; r++; return r / float16_t(3) + h; }
float16_t a3(float16_t h, f16vec3 v) { return h * v.x + v.y * v.z - -v.x + +v.y + v.x / float16_t(2.5); }
f16vec3 a4(float16_t h, f16vec3 v) { v.y = h; v.z += h; v *= h; return v * h + f16vec3(h) + f16vec3(h, v.xy); }
float16_t a5(float16_t h, float16_t k, bool c) { return (c ? h : k) + (c ? h * k : h) + (c ? float16_t(1) : h); }
int a6(float16_t h) { return int(h) + (h > float16_t(0.5) ? 2 : 3) + (h == h ? 10 : 20) + (h < float16_t(0.25) ? 100 : 200); }
bool a7(float16_t h, f16vec3 v) { h = float16_t(0.1); return h < float16_t(0.1) || v.x > h; }

//@ gx_fns
float16_t b1(float16_t h, float16_t k) { return sin(h) + cos(k) + sqrt(abs(k)) + fract(h) + floor(k) + min(h, k) + clamp(h, float16_t(0), float16_t(1)) + mix(h, k, float16_t(.25)) + step(h, k) + sign(h) + mod(h, float16_t(3)); }
float16_t b2(float16_t h, f16vec3 v) { return length(v) * h + dot(v, v) * float16_t(0.1) + max(h, v.y) + max(v.x, v.y); }
float b3(float16_t h, f16vec3 v) { return max(float(h), 0.5) + float(v.x) * 0.1 + vec3(v).y; }

//@ gx_inout
void io(inout float16_t a, out float16_t b, in float16_t c) { a += c; b = a * c; }
float16_t c1(float16_t h, f16vec3 v) { float16_t r; io(h, r, v.x); io(v.y, v.z, h); return h + r + v.y + v.z; }
struct P { f16vec3 o; float16_t t; };
float16_t c2(float16_t h, f16vec3 v) { P p = P(v, h); p.t *= p.o.x; p.o *= p.t; float16_t a[2]; a[0] = h; a[1] = p.t; return a[0] + a[1] + p.o.y; }
const float16_t KH = float16_t(0.1);
float16_t c3(float16_t h) { return h * KH; }

//@ ways_se_assign
float a2(vec3 v) { vec3 w; w.x = w.y = w.z = v.x * 2.0; return dot(w, v); }
int a6(int i) { int k = i++; k += i--; return k * 16 + i; }
vec2 a7(vec2 v) { vec2 a = v, b = a; a.xy = b.yx; b = a.yx; b += (a *= 2.0); return a + b * 10.0; }
float a8(vec3 v) { float s = 0.0; int i = 0; while (i < 3) s += v[i++]; return s; }
float a9(vec3 v) { int i = 2; float s = 0.0; do { s = s * 2.0 + v[i]; } while (--i >= 0); return s; }

//@ ways_se_cond_side
int g_n(inout int n) { n++; return n; }
int b1(int i, bool c) { int n = i; int r = c ? g_n(n) : 5; return r * 100 + n; }
int b2(int i, bool c) { int n = i; bool r = c && g_n(n) > 3; return (r ? 1000 : 0) + n; }
int b3(int i, bool c) { int n = i; bool r = c || g_n(n) > 3; return (r ? 1000 : 0) + n; }
float b4(float a, float b) { float m = a; if ((m = max(a, b)) > 1.0) m -= 1.0; return m; }

//@ ways_out_conv
void oc1(out int i, out float f, out uint u) { i = 3; f = 2; u = 5; }
void oc2(inout float v) { v = v * 1.5 + 0.25; }
void oc3(out vec3 v) { v = vec3(1.5, 2.5, 3.5); }
void oc4(inout ivec3 v, int k) { v += k; v.zx = v.xz; }
float c1(float s) { float i, f; int k; uint u; oc1(k, f, u); i = k; return i + f * 10.0 + u * 100.0 + s; }
float c2(vec3 v) { oc2(v.y); oc2(v.z); return dot(v, vec3(1, 10, 100)); }
vec3 c3(mat2x3 m) { oc3(m[1]); return m[0] + m[1]; }
ivec3 c4(ivec3 v) { oc4(v, v.y); return v; }
vec2 c6(float a[3]) { oc2(a[1]); oc2(a[2]); return vec2(a[0] + a[1], a[2]); }

//@ ways_bits_expr
uint d1(uint a, uint b) { return a & b | a ^ b << 2; }
uint d2(uint a, int s) { return ~a >> s ^ a << (s & 3); }
int d3(int a, int b) { return a - b >> 1 | -a >> 2; }
uvec3 d4(uvec3 a, uvec3 b) { a ^= b; b ^= a; a ^= b; return a * 100u + b; }
uint d5(uint x) { x |= x >> 1; x |= x >> 2; x |= x >> 4; return x + 1u; }
uint d7(uint a) { return (a & 1u) == 0u ? a >> 1 : (a >> 1) ^ 0xEDB88320u; }
ivec3 d8(ivec3 a) { return a << ivec3(1, 2, 3) | a >> 1 & 3; }
uvec2 d9(uvec2 a) { a <<= 2; a |= 1u; a >>= uvec2(0, 1); return ~a; }

//@ ways_ctor_forms
mat2 h1(vec4 v) { return mat2(v); }
mat2 h2(vec2 a, vec2 b) { return mat2(a, b); }
mat3 h3(vec3 a, float s) { return mat3(a, s, a.xy, a.z, 1, s); }
vec4 h4(vec2 a) { return vec4(a, 1, true); }
ivec3 h5(vec3 a) { return ivec3(a); }
vec3 h6(int a, uint b, bool c) { return vec3(a, b, c); }
vec4 h7(mat2 m) { return vec4(m); }
vec3 h8(mat3 m) { return vec3(m[1]) + vec3(m); }
mat4 h9(mat2 m) { return mat4(m); }
mat2 h10(mat4 m) { return mat2(m); }
mat3x2 h11(vec2 a, vec4 b) { return mat3x2(a, b); }
vec3 h12(vec4 v) { return vec3(v) + vec2(v).yxy; }
float h13(vec3 v) { return float(v) + int(v) + float(mat2(v, 1)); }

//@ ways_switch_more
int m1(int i) { int r = 0; switch (i & 7) { case 0: case 1: r = 1; break; case 2: { int t = i * 2; r = t; } break; case 3: default: r = 9; break; case 5: r = 5; break; } return r; }
float m2(uint i, float s) { switch (i % 3u) { case 0u: return s; case 1u: s *= 2.0; break; default: s = -s; break; } return s + 1.0; }
int m3(int i) { int n = 0; for (int k = 0; k < 6; k++) { switch (k) { case 1: continue; case 3: n += 100; break; default: n += k; break; } n *= 2; if (n > 500) break; } return n + i; }
int m4(int i) { int n = 1; switch (i & 3) { case 0: n += 1; case 1: n *= 3; case 2: n += 10; break; case 3: n = -n; } return n; }

//@ ways_static_state
int s_n = 0;
vec3 s_v = vec3(1, 2, 3);
float n2(float s) { s_v = vec3(1, 2, 3); s_v *= s; s_v.xy = s_v.yx; return dot(s_v, vec3(1, 10, 100)); }

//@ ways_tern_nest
float p1(float a, float b) { return a > b ? a > 1. ? 1. : a : b > 1. ? 2. : b; }
vec3 p2(vec3 a, vec3 b) { return mix(b, a, greaterThan(a, b)); }
vec2 p4(vec3 a, bool c) { return (c ? a.xy : a.zx).yx; }
float p5(float a, int i) { return i > 3 ? i : a; }
float p6(float a, uint i) { return i > 3u ? i : a * 0.1; }
mat3 p8(mat3 a, mat3 b, bool c) { return c ? a * 2.0 : b; }

//@ ways_num_lit
float q1(float a) { return a * 1e-2 + .5e1 + 1.e-1f + 0x1F + 010 + 1E+2; }
uint q2(uint a) { return a + 0xFFu + 4294967295u + 0x80000000u; }
int q3(int a) { return a * -3 + - -2 + ~1; }
float q4(float a) { return a / 3 + 1 / 2 + 1 / 2. + 7 % 4; }

//@ ways_mul_forms
vec2 r4(mat3x2 m, vec3 v) { return m * v * (v * transpose(m)); }
mat3 r5(mat2x3 a, mat3x2 b) { return a * b; }
mat2 r6(mat2 m, float s) { return m * s + s * m + m * m + matrixCompMult(m, m); }
vec4 r9(mat4 m, vec3 p) { return m * vec4(p, 1) + vec4(p, 0) * m; }
vec3 r10(mat3 m, vec3 v) { v *= m; return v; }
mat3 r11(vec3 a, vec3 b) { return outerProduct(a, b) / 2.0 + 1.0; }
mat3 r12(mat3 a, mat3 b) { a *= b; a /= 2.0; a -= b; return a; }

//@ ways_mat_write
mat3 t1(mat3 m, int i) { m[i][1] = 5.0; m[1][i] += 2.0; m[i].zx = m[2].xy; return m; }
mat3 t2(mat3 m) { vec3 r = m[0]; m[0] = m[2]; m[2] = r; m[1] *= -1.0; return m; }
mat4 t4(mat4 m) { m[3] = vec4(m[0].xyz, 1); m[0].w = 0.0; m[1].y = m[2].z = 1.0; return m; }
mat3 t5(mat3 m) { m = -m; m++; m /= 2.0; m -= 0.5; return m; }
bool t6(mat2 a, mat2 b) { return a == a && a != b; }

//@ ways_frac_mod
float u1(float a) { return fract(a) + fract(-a) * 10.0; }
vec3 u2(vec3 a, vec3 b) { return mod(a, b) + mod(a, 2.0); }
int u4(int a, int b) { return a % (b + 1) + a / (b + 1) * 100; }

//@ ways_bool_vec
bool x1(vec3 a, vec3 b) { return all(lessThan(a, b)) || any(greaterThan(a, b * 2.0)); }
ivec3 x2(ivec3 a) { bvec3 b = greaterThan(a, ivec3(7)); return ivec3(b) * ivec3(1, 2, 4); }
vec3 x3(vec3 a) { return vec3(greaterThan(a, vec3(0))) * a + vec3(lessThan(a, vec3(0))) * 2.0; }
float x4(bool a, bool b) { return float(a) + float(b) * 2.5 + float(!a); }
bvec3 x5(bvec3 a, bool b) { a.x = b; a.yz = a.xy; return a; }
bool x8(int a, int b, int c) { return a < b == b < c; }

//@ ways_num_conv
float z1(uint a) { return a - 20u; }
float z2(int a) { return (a - 20) * 0.5; }
float z6(int a, int b) { return float(a) / (b + 1) + a / (b + 1) + a / (b + 1.0); }
vec2 z8(ivec2 a) { vec2 r = a; r /= 3; r += a / 3; return r; }
vec3 z9(ivec3 a, vec3 b) { return a * b + a + b * 2; }
uint z10(int a, uint b) { return a + b * 2; }

//@ ways_builtin_more
float aa1(vec3 a, vec3 b) { return distance(a, b) + length(a - b) + dot(normalize(a + 4.0), b); }
vec3 aa2(vec3 a) { return sign(a) * floor(abs(a)) + ceil(a) - trunc(a); }
vec2 aa3(vec2 a) { return clamp(a, vec2(0), vec2(1, 2)) + smoothstep(vec2(0), vec2(1), a) + step(vec2(.5), a); }
int aa4(int a) { return findLSB(a) + findMSB(a) * 100 + bitCount(a) * 10000; }
uvec2 aa5(uvec2 a) { return bitfieldReverse(a) >> 24 | bitfieldExtract(a, 1, 2) << 10; }
ivec3 aa6(ivec3 a, int b) { return max(a, b) * min(a, ivec3(b)) + clamp(a, 2, 9) + abs(a - 8) * sign(a - 8); }
vec4 aa7(uint p) { return unpackUnorm4x8(p * 16777u) + unpackSnorm4x8(p * 7777777u); }
uint aa8(vec4 v) { return packUnorm4x8(v) ^ packSnorm4x8(v); }

//@ const_calls
float a1(const vec3 v, const float s, const bool b) { return fract(mix(s, v.x, b) * 433.7) + fract(mix(v.y, s, b) * 77.3); }
float a2(float s, vec3 v) { return fract(normalize(s) * 0.3) + fract(reflect(s, v.x) * 0.3) + fract(faceforward(s, v.x, v.y) * 77.3) + fract(refract(v.x * 0.1, v.y * 0.1, 0.9) * 433.7); }
float a3(const float s, const vec3 v) { return fract(normalize(s) * 0.3) + fract(reflect(s, v.x) * 0.3) + fract(faceforward(s, v.x, v.y) * 77.3); }
float a4(float s, const int e) { return fract(ldexp(s, 2) * 433.7) + fract(ldexp(s, e) * 0.37); }
float a5(const vec3 v, const float s) { float i; int e; float r = fract(modf(s, i) * 433.7); r += fract(modf(v.y, i) * 91.7); r += i; r += fract(frexp(s, e) * 433.7); return r + e; }
float a6(float s) { float i; int e; float r = fract(modf(s, i) * 433.7); r += i; r += fract(frexp(s + 7.0, e) * 433.7); return r + e; }
float a7(const uint u) { const uint k = (u * 77777u) & 0x7fffffu | 0x3f800000u; const int j = int(k); return fract(uintBitsToFloat(k) * 433.7) + fract(intBitsToFloat(j) * 77.3); }
bool a8(const uvec3 u) { const uvec3 k = u | 0x3f800001u; return uintBitsToFloat(k.x) * 0.1 == float(uintBitsToFloat(k.x)) * float(0.1); }

//@ const_dbl_calls
double b1(const dvec3 v, const double d, const float s, const bool b) { return mix(d, v.x, b) * s + reflect(d, v.y) * s + faceforward(d, v.x, v.y) * s; }
double b2(double d, const double c, const int e, float s) { double i; double r = ldexp(d, 3) * s + ldexp(c, e) * s + modf(d, i) * s; r += i; r += modf(c, i) * s; return r + i; }
double b3(const uvec2 u, const float s) { const uvec2 k = uvec2(u.x, 0x3ff00000u); return packDouble2x32(k) * s; }

//@ elem_pow
bool a1(vec3 v, int i) { return pow(abs(v[0]), 2) * 0.1 == float(pow(abs(v.x), 2)) * float(0.1) && pow(v[1], 2) * 0.1 == float(pow(v.y, 2)) * float(0.1); }
bool a2(mat3 m, uint u) { return pow(m[0][1], 2.5) * 0.1 == float(pow(m[0].y, 2.5)) * float(0.1) && pow(u, m[1][1]) * 0.1 == float(pow(float(u), m[1].y)) * float(0.1); }
double a3(dvec3 v, float s, bool c) { return (c ? v.x : double(s)) * 3.1 + (c ? 0.5 : v.y); }

//@ half_compare
bool a1(f16vec3 h) { return h.x < 0.5 && 0.25 <= h.x; }
int a2(f16vec3 h, vec3 v) { return int(h.x > 1.5) + int(h.y != 2.0) * 2 + int(h.z == v[0]) * 4 + int(0.1 > h.x) * 8; }
float a3(float16_t h, bool c) { return (c ? float(h) : 0.1) * 3.0 + (c ? 0.7 : float(h)); }

//@ half_from_int16
float a1(int i) { int16_t k = int16_t(i % 100); float16_t h = k; h += k; h *= uint16_t(3); return h; }

//@ c_macro_names
const float M_PI = 3.14159265;
#define INFINITY 1e30
const float NAN = 0.5;
float a1(float near, float far) { return near * M_PI + min(far, INFINITY) * NAN; }
float a2(float DOMAIN) { float OVERFLOW = DOMAIN * M_PI; return OVERFLOW * 2.0; }

//@ half_with_int16
float a1(float16_t h, int16_t i) { return float(mod(h, i)) + float(dot(h, i)) * 0.3; }
float a2(f16vec3 v, int16_t i) { return dot(v.x, i) * 0.1 + step(v.y, i); }
float a3(float16_t h, uint16_t u) { return max(h, u) * 0.3 + clamp(h, int16_t(0), int16_t(1)); }
float a4(float s, uint16_t u) { return s * pow(1.5, uint16_t(u & uint16_t(7))); }

//@ half_with_double
float a1(dvec3 d, float16_t h, float s) { return float(clamp(d, min(h, float16_t(s)), max(h, float16_t(s))).y); }
float a2(dvec3 d, float16_t h, float s) { return float(smoothstep(h, h + abs(s) + 1.0, d).x); }
float a3(dvec3 d, float16_t h) { return float(clamp(d, 0.25, abs(h) + float16_t(1.0)).z); }

//@ mixed_ctors
vec4 a1(f16vec2 h, uvec2 u, bool b) { return vec4(h, u) * 0.3 + vec4(b, ivec2(h * 4.0), u.y); }
mat2 a2(double d, float16_t h, vec2 v) { return mat2(d, v, h) * 0.3 + mat2(v, ivec2(v)); }
mat3 a3(f16vec3 h, ivec3 i, vec3 v) { return mat3(h, v, i); }

//@ non_square
vec2 a1(mat3x2 m, f16vec3 h) { return m * vec3(h) * 0.3; }
vec3 a2(mat3x2 m, vec2 v) { return v * m * 0.3; }
mat4x2 a3(mat3x2 m, mat4x3 n) { return m * n * 0.3; }
mat2x3 a4(mat3x2 m) { return transpose(m) / 3.0; }

//@ value_places
const float KP = 0.7; const ivec3 KI = ivec3(3, 5, 7);
float a1(float16_t h, int i) { float16_t x[2]; x[0] = h; x[1] = float16_t(0.5); return float(x[i & 1]) * 0.3 + KP * KI.y; }
vec3 a2(float s, int i) { const int n = 3; int k = i; return vec3(++k) * 0.1 + vec3(s * n) * 0.1 + KI * s; }
float a3(float s, vec3 v) { struct P { vec3 m; int q; }; P p; p.m = v; p.q = 2; return max(p.m.y, p.q) * 0.1 + (s > 0.5 ? p.m.x : 0.7) * s; }

//@ mixed_int_widths
uvec3 a1(u16vec3 w, uvec3 u) { return (w - u) / 2; }
u16vec3 a2(u16vec3 w, i16vec3 j) { return (w - j) / uint16_t(2) + (~w >> 1); }
uvec2 a3(i64vec3 l, uvec3 u) { i64vec3 r = (l - u) / 3; return uvec2(uint(r.y), uint(r.y >> 32)); }
