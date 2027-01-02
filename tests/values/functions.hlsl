// Functions that function_cases.py calls next to DXC. Each group after a //@ is a source of its own;
// after a change, write function_refs/hlsl.txt.xz again (docs/conformance.md).

//@ struct_init
struct Ray { float3 o; float3 d; };
float3 f(float t) { Ray r = { float3(0,0,0), float3(1,2,3) }; return r.o + r.d * t; }

//@ struct_zero_cast
struct Ray { float3 o; float t; int n; };
Ray f() { Ray r = (Ray)0; r.t = 1; return r; }

//@ struct_nested
struct A { float2 uv; float w; }; struct B { A a[2]; float3x3 m; };
float f(B b, int i) { b.a[i].uv.x += b.m[i][1]; b.a[1] = b.a[0]; return b.a[i].uv.x * b.a[1].w; }

//@ struct_return_member
struct L { float3 c; float i; };
L mk(float3 c) { L l; l.c = c; l.i = 2.0; return l; }
float3 f(float3 c) { return mk(c).c * mk(c).i; }

//@ struct_method
struct S { float3 p; float r; float dist(float3 q) { return length(q - p) - r; } };
float f(float3 q) { S s; s.p = 0; s.r = 1.0; return s.dist(q); }

//@ struct_method_this
struct S { float r; void grow(float k) { this.r *= k; r += 1; } };
float f() { S s; s.r = 1; s.grow(2.0); return s.r; }

//@ array_init
float f(int i) { float w[3] = { 0.25, 0.5, 0.25 }; return w[i]; }

//@ array_vec_init
float3 f(int i) { float3 w[2] = { float3(1,0,0), float3(0,1,0) }; return w[i] * w[i].x; }

//@ array_static_const_mat
static const float4x4 bayer = { 0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5 };
float f(uint2 p) { return bayer[p.y & 3][p.x & 3] / 16.0; }

//@ array_unsized
static const int off[] = { -1, 0, 1 };
int f(int i) { return off[i]; }

//@ array_param
float sum(float a[4]) { float s = 0; for (int i = 0; i < 4; ++i) s += a[i]; return s; }
float f() { float a[4] = { 1, 2, 3, 4 }; return sum(a); }

//@ array_2d
float f(int i, int j) { float a[2][3]; for (int y = 0; y < 2; y++) for (int x = 0; x < 3; x++) a[y][x] = x * y; return a[i][j]; }

//@ array_struct
struct P { float3 p; float r; };
float f(float3 q) { P s[2]; s[0].p = q; s[0].r = 1; s[1] = s[0]; s[1].p.y = 2; return s[1].p.y; }

//@ out_param
void sc(float x, out float s, out float c) { s = sin(x); c = cos(x); }
float2 f(float x) { float2 r; sc(x, r.x, r.y); return r; }

//@ inout_vec
void rot(inout float2 p, float a) { p = cos(a) * p + sin(a) * float2(p.y, -p.x); }
float2 f(float2 p) { rot(p, 0.5); return p; }

//@ out_row
void g(out float3 v) { v = 1; }
float3x3 f(float3x3 m) { g(m[1]); return m; }

//@ default_arg
float g(float x, float k = 2.0, bool b = false) { return b ? x : x * k; }
float f(float x) { return g(x) + g(x, 3.0) + g(x, 1.0, true); }

//@ default_vec_arg
float3 g(float3 x, float3 k = float3(1, 1, 1)) { return x * k; }
float3 f(float3 x) { return g(x); }

//@ overload_vec
float g(float2 v) { return v.x; } float g(float3 v) { return v.y; } float g(float4 v) { return v.z; }
float f(float4 v) { return g(v.xy) + g(v.xyz) + g(v); }

//@ overload_int_float
int g(int x) { return x + 1; } float g(float x) { return x * 0.5; }
float f(int i, float x) { return g(i) + g(x); }

//@ implicit_arg_int
float g(float x) { return x * 0.5; }
float f(int i, uint3 u) { return g(i) + g(u.x) + g(1); }

//@ implicit_arg_splat
float3 g(float3 x) { return x; }
float3 f(float s, float3 v) { return g(s) + g(1.0) + g(0) + g(v.x); }

//@ implicit_arg_trunc
float g(float2 x) { return x.x; }
float f(float4 v) { return g(v); }

//@ implicit_ret_splat
float3 f(float s) { return s; }
float3 g(float3 v) { return v.x; }
float3 h() { return 0; }

//@ implicit_ret_trunc
float2 f(float4 v) { return v; }
float g(float3 v) { return v.x + 1; }

//@ ret_component
float f(float3 v) { return v.x; } int g(int3 v) { return v.y; } half h(half2 v) { return v.x; } bool k(bool2 b) { return b.y; }

//@ ret_float_from_int_comp
float f(int3 v) { return v.x; } float g(uint2 u) { return u.y / 2.0; } int h(float3 v) { return (int)v.x; }

//@ ternary_mix
float f(float3 v, float s, bool b) { float a = b ? v.x : 0.0; float c = b ? 1.0 : v.y; float d = b ? s : v.z; float e = b ? 0 : s; return a + c + d + e; }

//@ ternary_vec
float3 f(float3 a, float3 b, bool c) { float3 r = c ? a : b; r += c ? a.xyz : b.zyx; r *= c ? a : 2 * b; return r; }

//@ ternary_cmp
float f(float3 v) { return v.x > v.y ? v.x : v.y; }
float g(float a, float b) { return a > b ? a - b : b - a; }

//@ ternary_chain
float3 f(float t) { return t < 0.3 ? float3(1, 0, 0) : t < 0.6 ? float3(0, 1, 0) : float3(0, 0, 1); }

//@ ternary_int
int f(float x, int3 v) { return x > 0 ? v.x : -1; } uint g(uint a) { return a > 3u ? a : 0; }

//@ for_float
float f() { float s = 0; for (float t = 0.0; t < 1.0; t += 0.1) s += t; return s; }

//@ while_do
int f(int n) { int s = 0; while (n > 0) { s += n--; } do { s++; } while (s < 10); return s; }

//@ switch
float f(int i) { switch (i) { case 0: return 1.0; case 1: case 2: return 2.0; default: break; } return 0; }

//@ switch_uint_comp
float f(uint3 u) { switch (u.x) { case 0u: return 1.0; default: return 2.0; } }

//@ if_comp
float f(float3 v, bool3 b, int3 i) { if (b.x) return 1; if (v.x > 0 && b.y || !b.z) return 2; if (i.x == 3 && i.y) return 3; return 0; }

//@ if_float
float f(float x, int n) { if (x) return 1; if (n) return 2; if (!x) return 3; return 0; }

//@ index_comp
float f(float4 v, uint3 i, int2 j, float a[4]) { return v[i.x] + v[j.y] + a[i.z] + a[i.x + 1]; }

//@ index_mat
float f(float4x4 m, int2 j) { return m[j.x][j.y] + m[j.x].w; }

//@ shift_mix
uint pack(float4 c) { uint4 u = uint4(saturate(c) * 255.0 + 0.5); return u.x | (u.y << 8) | (u.z << 16) | (u.w << 24); }

//@ unpack
float4 f(uint p) { return float4(p & 0xff, (p >> 8) & 0xff, (p >> 16) & 0xff, p >> 24) / 255.0; }

//@ ggx
static const float PI = 3.14159265359;
float D(float NoH, float a) { float a2 = a * a; float d = (NoH * a2 - NoH) * NoH + 1.0; return a2 / (PI * d * d); }
float3 F(float3 f0, float VoH) { return f0 + (1.0 - f0) * pow(1.0 - VoH, 5.0); }
float V(float NoV, float NoL, float a) { float k = a / 2; return 0.5 / max(lerp(2 * NoL * NoV, NoL + NoV, a), 1e-5); }

//@ srgb
float3 f(float3 c) { return select(c <= 0.0031308, 12.92 * c, 1.055 * pow(c, 1.0 / 2.4) - 0.055); }

//@ tbn
float3 f(float3 n, float4 t, float3 s) { float3 b = cross(n, t.xyz) * t.w; float3x3 m = float3x3(t.xyz, b, n); return normalize(mul(s * 2 - 1, m)); }

//@ mat_from_cols
float4x4 f(float3 x, float3 y, float3 z, float3 p) { return float4x4(float4(x, -dot(x, p)), float4(y, -dot(y, p)), float4(z, -dot(z, p)), float4(0, 0, 0, 1)); }

//@ mat_cast
float3x3 f(float4x4 m) { return (float3x3)m; } float3 g(float4x4 m, float3 n) { return mul((float3x3)m, n); }

//@ mat_ops
float4x4 f(float4x4 a, float4x4 b) { float4x4 c = a * b + 2.0 * a - b / 2; c *= a; c += 1; return transpose(mul(c, a)); }

//@ mat_init_list
float2x2 f(float a) { float s = sin(a), c = cos(a); float2x2 m = { c, -s, s, c }; return m; }

//@ sincos
float2x2 f(float a) { float s, c; sincos(a, s, c); return float2x2(c, -s, s, c); }

//@ define
#define SQ(x) ((x) * (x))
#define EPS 1e-4
float f(float3 v) { return SQ(v.x) + SQ(v.y + EPS) + dot(v, v) * SQ(2.0); }

//@ template_fn
template <typename T> T sq(T x) { return x * x; }
float3 f(float3 v, float s) { return sq(v) + sq(s) + sq<float>(v.x); }

//@ template_struct
template <typename T> struct Pair { T a, b; T sum() { return a + b; } };
float3 f(float3 v) { Pair<float3> p; p.a = v; p.b = v.zyx; return p.sum(); }

//@ namespace
namespace util { float sq(float x) { return x * x; } static const float K = 3.0; }
float f(float x) { return util::sq(x) * util::K; }

//@ const_local
float f(float x) { const float k = 0.5; const float3 c = float3(k, k * 2, 1); return dot(c, c) * x; }

//@ comma_decl
float f(float3 v) { float a = v.x, b = v.y, c; c = a + b; return c; }

//@ chain_assign
float3 f(float3 v) { float a, b; a = b = v.x; v.xy = v.yz = float2(a, b); return v; }

//@ uninit_vec_assign
float4 f(float3 v) { float4 r; r.xyz = v; r.w = 1; r.rgb *= r.a; return r; }

//@ neg_not
float3 f(float3 v, bool3 b) { return -v * !b.x + (v > 0) * 2.0; }

//@ bool_arith
float3 f(float3 v) { float3 s = step(0, v) * 2 - 1; return s + (v.x > v.y) + float(v.x > 0); }

//@ all_any
float f(float3 v) { return (all(v > 0) || any(v < -1)) ? 1.0 : 0.0; }

//@ int_div_mod
int2 f(int i, uint3 id) { return int2(i % 4, i / 4) + int2(id.xy) * 2 - (int)id.z; }

//@ uint_to_float
float2 f(uint3 id, uint2 size) { return (id.xy + 0.5) / size; }
float2 g(uint3 id, float2 size) { return (float2(id.xy) + 0.5) / size * 2 - 1; }

//@ half_math
half3 f(half3 n, half s) { half3 r = normalize(n) * s; return r * 0.5h + 0.5; }

//@ min16
min16float3 f(min16float3 c) { return c * 2.0; }

//@ float_suffix
float f() { return 1.0f + .5 + 2.f + 1e3 + 3.; }

//@ hex_oct
uint f() { return 0xFFu + 0x10 + 7U; }

//@ global_const_expr
static const float A = 2.0; static const float B = A * 0.5 + sqrt(4.0); static const float3 C = float3(A, B, 1) * 2;
float3 f() { return C * B; }

//@ attributes
float f(float x) { [branch] if (x > 0) { x *= 2; } [loop] for (int i = 0; i < 3; ++i) x += i; [flatten] if (x < 1) x = 1; return x; }

//@ isnan_ternary
float3 f(float3 v) { return any(isnan(v)) ? 0 : v; }

//@ mul_order
float4 f(float4x4 a, float4x4 b, float4 v) { return mul(mul(v, a), b) + mul(a, mul(b, v)); }

//@ clip_like
float f(float3 v) { return max(max(v.x, v.y), v.z) - min(v.x, min(v.y, v.z)); }

//@ quat
float3 rotq(float4 q, float3 v) { return v + 2.0 * cross(q.xyz, cross(q.xyz, v) + q.w * v); }
float4 qmul(float4 a, float4 b) { return float4(a.w * b.xyz + b.w * a.xyz + cross(a.xyz, b.xyz), a.w * b.w - dot(a.xyz, b.xyz)); }

//@ struct_inout
struct R { float3 o; float t; };
struct R; SHADER_MATH_INOUT_TYPE(R);
void adv(inout R r) { r.o += r.t; r.t *= 2; }
float f(R r) { adv(r); return r.t; }

//@ struct_member_out
struct R { float3 o; float t; };
void g(out float3 o, inout float t) { o = 1; t += 1; }
float f(R r) { g(r.o, r.t); return r.t + r.o.x; }

//@ mixed_scalar
float f(int i, uint u, float x) { return i * x + u * 0.5 + i / 2 + x / 3 + (i + 0.5); }

//@ int_from_float
int3 f(float3 v) { int3 i = floor(v); int a = floor(v.x); uint b = (uint)v.y; return i + a + b; }

//@ vec_from_mixed
float4 f(int i, float2 v, bool b, uint2 u) { return float4(i, v, b) + float4(u, 1, 0.5) + float4(v, u); }

//@ swizzle_scalar
float3 f(float s, float3 v) { return s.xxx + v.x.xxx + (v.x + s).xxx + dot(v, v).xxx; }

//@ vec1
float f(float1 a) { float1 b = a * 2; return a + b.x; }

//@ compare_eq
bool f(float3 a, float3 b, int2 c) { return all(a == b) && !any(a != b) && all(c == int2(1, 2)); }

//@ float_mod
float2 f(float2 p, float s) { p = p % 1.0; float q = s % 2.0; p %= 3; return p + fmod(q, 2); }

//@ pre_post
int f(int i, float3 v) { v.x++; --v.y; int a = i++ + ++i; return a + i-- ; }

//@ nested_call
float3 f(float3 a, float3 b) { return normalize(lerp(reflect(-a, normalize(b)), refract(a, b, 1.0 / 1.5), saturate(dot(a, b)))); }

//@ asuint_trick
float f(float x) { return asfloat(asuint(x) & 0x7fffffff) + asfloat(0x3f800000 | (asuint(x) >> 9)) - 1.0; }

//@ length_member
float f() { float a[3] = { 1, 2, 3 }; float s = 0; for (uint i = 0; i < 3; i++) s += a[i]; return s; }

//@ name_clash
float3 f(float3 color, float3 normal, float2 uv, float depth) { float3 pos = color; float scale = 2, offset = 1; float index = 0; float y0 = 1, y1 = 2, j0 = 3; return pos * scale + offset + index + y0 + y1 + j0; }

//@ shadow_builtin
float f(float3 v) { float length = v.x; float dot = v.y; float step = 0.5; float min = 1; return length + dot + step + min; }

//@ param_named_fn
float f(float distance, float2 cross, float3 normalize) { return distance + cross.x + normalize.x; }

//@ shadow_bias
float f(float3 n, float3 l) { return max(0.05 * (1.0 - dot(n, l)), 0.005); }

//@ shadow_loop
float f(float4 lp, float depth[9]) { float3 pc = lp.xyz / lp.w; pc = pc * 0.5 + 0.5; float s = 0; for (int x = -1; x <= 1; ++x) for (int y = -1; y <= 1; ++y) { float d = depth[(x + 1) * 3 + y + 1]; s += pc.z - 0.005 > d ? 1.0 : 0.0; } s /= 9.0; if (pc.z > 1.0) s = 0; return s; }

//@ lights
struct Light { float3 pos; float range; float3 color; float intensity; };
float3 shade(Light l, float3 p, float3 n) { float3 d = l.pos - p; float dist = length(d); d /= dist; float att = saturate(1.0 - pow(dist / l.range, 4)); return l.color * l.intensity * saturate(dot(n, d)) * att * att / (dist * dist + 1); }
float3 f(Light ls[4], uint count, float3 p, float3 n) { float3 c = 0; for (uint i = 0; i < min(count, 4u); ++i) c += shade(ls[i], p, n); return c; }

//@ skin
float4 f(float4x4 b[4], uint4 idx, float4 w, float3 p) { float4 r = 0; for (int i = 0; i < 4; i++) r += mul(b[idx[i]], float4(p, 1)) * w[i]; return r; }

//@ skin_blend
float3 f(float4x3 b[4], uint4 idx, float4 w, float3 p) { float4x3 m = b[idx.x] * w.x + b[idx.y] * w.y; m += b[idx.z] * w.z; return mul(float4(p, 1), m); }

//@ reconstruct
float3 f(float2 uv, float d, float4x4 inv) { float4 c = float4(uv * float2(2, -2) + float2(-1, 1), d, 1); float4 w = mul(inv, c); return w.xyz / w.w; }

//@ linear_depth
float f(float d, float n, float fr) { return n * fr / (fr - d * (fr - n)); }

//@ sample_hemi
static const float TAU = 6.28318530718;
float3 f(float2 u, float3 n) { float r = sqrt(u.x), phi = TAU * u.y; float3 up = abs(n.z) < 0.999 ? float3(0, 0, 1) : float3(1, 0, 0); float3 t = normalize(cross(up, n)), b = cross(n, t); return t * (r * cos(phi)) + b * (r * sin(phi)) + n * sqrt(max(0, 1 - u.x)); }

//@ ray_aabb
bool hit(float3 o, float3 inv, float3 mn, float3 mx, out float t0, out float t1) { float3 a = (mn - o) * inv, b = (mx - o) * inv; float3 lo = min(a, b), hi = max(a, b); t0 = max(max(lo.x, lo.y), lo.z); t1 = min(min(hi.x, hi.y), hi.z); return t0 <= t1 && t1 >= 0; }
float f(float3 o, float3 d) { float a, b; if (hit(o, 1.0 / d, -1, 1, a, b)) return a; return -1; }

//@ ray_tri
float f(float3 o, float3 d, float3 a, float3 b, float3 c, out float2 uv) { float3 e1 = b - a, e2 = c - a, p = cross(d, e2); float det = dot(e1, p); uv = 0; if (abs(det) < 1e-6) return -1; float inv = 1 / det; float3 s = o - a; uv.x = dot(s, p) * inv; float3 q = cross(s, e1); uv.y = dot(d, q) * inv; if (uv.x < 0 || uv.y < 0 || uv.x + uv.y > 1) return -1; return dot(e2, q) * inv; }

//@ int_minmax
int f(int2 p, int2 size) { p = clamp(p, 0, size - 1); p = (p + size) % size; int d = max(abs(p.x), abs(p.y)); return d + min(p.x, 3) + p.y * size.x; }

//@ uint_index
float f(uint3 id, float buf[8]) { uint i = id.x + id.y * 2; return buf[i & 7] + buf[id.z] + buf[min(i, 7u)]; }

//@ bool_sel
float f(bool b, float2 v) { float r = b; r += b ? 1 : 0; int i = b; r *= (float)b + (v.x > v.y); return r + i; }

//@ bool3_ops
float3 f(float3 v, bool3 m) { bool3 a = v > 0.5; bool3 c = or(a, m); bool3 d = and(a, !m); return select(c, v, 0) + select(d, 1.0, v) + (float3)a; }

//@ cast_fn
int f(float2 v) { int2 i = (int2)v; uint2 u = (uint2)i; return i.x + (int)u.y + int(v.x) + (int)(v.y * 2) + (int)floor(v.x); }

//@ cast_vec_scalar
float3 f(float x, int i) { return (float3)x + (float3)i + (float3)0 + ((float3)1).xyz; }

//@ half_mix
half4 f(half3 c, half a, float t) { half4 r = half4(c, a); r.rgb = lerp(r.rgb, 1, t); r *= t; r.a = saturate(r.a + 0.5); return r; }

//@ int16
float f(int16_t2 a, uint16_t b) { int16_t2 c = a + a; return c.x + b; }

//@ int64
uint f(uint64_t a, uint b) { uint64_t c = a * b + 1; return (uint)(c >> 32) ^ (uint)c; }

//@ firstbit
uint f(uint x, uint3 v) { return firstbithigh(x) + countbits(v).x + reversebits(x) + firstbitlow(v.y); }

//@ step_smooth
float f(float2 p) { float2 a = smoothstep(0, 1, p); float2 b = step(0.5, p); return a.x * b.y + smoothstep(0.2, 0.8, p.x) + step(p.x, p.y); }

//@ vec_eq_assign
float f(float4 v) { float a = v; float2 xy = (float2)v; return a + xy.x; }

//@ matrix_elem
float f(float4x4 m) { float t = m._11 + m._22 + m._33; m._11_22 = 1; m[0].xyz *= 2; m[1][2] += t; m._41 = m._14; return determinant((float3x3)m) + m[3].w; }

//@ matrix_rows
float3x3 f(float3 a, float3 b) { float3x3 m = { a, b, cross(a, b) }; m[0] = normalize(m[0]); float3x3 t = { 1, 0, 0, 0, 1, 0, 0, 0, 1 }; return mul(m, t) + float3x3(a, b, a) * 0.5; }

//@ matrix_scalar_init
float4x4 f(float s) { float4x4 m = 0; m._11 = m._22 = m._33 = s; m._44 = 1; return m; } float4x4 g() { return (float4x4)0; }

//@ ret_struct_arr
struct R { float2 v[3]; int n; };
R f(float2 a) { R r; r.n = 3; for (int i = 0; i < r.n; ++i) { r.v[i] = a * i; r.v[i].x += i; } return r; }

//@ struct_compound
struct S { float3 a; float2x2 m; bool3 b; int2 i; };
float f(S s) { s.a.xy *= s.m[0]; s.a.z++; s.b.x = s.a.x > 0; s.i += 2; s.m._11 -= 1; s.m[1].x = s.i.x; return s.a.z + s.m._11 + s.b.x; }

//@ struct_ternary
struct S { float3 a; };
float3 f(S s, S t, bool b) { return (b ? s.a : t.a) * (b ? s.a.x : t.a.y) + (b ? s.a.xy : t.a.yz).xyx; }

//@ static_fn
static float sq(float x) { return x * x; } inline float cu(float x) { return x * x * x; }
float f(float x) { return sq(x) + cu(x); }

//@ recursion_overload_chain
float sq(float x) { return x * x; } float2 sq(float2 x) { return x * x; } float3 sq(float3 x) { return x * x; } float4 sq(float4 x) { return x * x; }
float4 f(float4 v) { return float4(sq(v.xyz), 1) + sq(v) + sq(v.xy).xyxy + sq(v.yzx * 2).xyzz + sq(normalize(v.xyz)).x; }

//@ overload_mat
float3 xf(float3x3 m, float3 v) { return mul(m, v); } float3 xf(float4x4 m, float3 v) { return mul(m, float4(v, 1)).xyz; }
float3 f(float4x4 m, float4 v) { return xf(m, v.xyz) + xf((float3x3)m, v.yzx); }

//@ const_array_fn
float f(int i) { const float k[4] = { 1, 2, 3, 4 }; const uint3 p[2] = { uint3(0, 1, 2), uint3(1, 2, 3) }; return k[p[i].x] + k[p[1][2]]; }

//@ while_vec
float2 f(float2 z, float2 c) { int i = 0; while (dot(z, z) < 4 && i < 100) { z = float2(z.x * z.x - z.y * z.y, 2 * z.x * z.y) + c; i++; } return z / i; }

//@ switch_ret
float3 f(uint face, float2 uv) { switch (face) { case 0: return float3(1, uv.y, -uv.x); case 1: return float3(-1, uv); default: return float3(uv, 1); } }

//@ ternary_minmax
float f(float2 a, float b) { return a.x < b ? min(a.x, b) : max(a.y, 0.0) * b; }

//@ ternary_literal_int
float f(float a, bool b) { float r = b ? 1 : 0; r = a < 0 ? -1 : 1; r *= a > 1 ? a : 1; return r + (b ? 1.0 : 0.5); }

//@ ternary_uint
uint f(uint3 a, bool b) { return b ? a.x : a.y + 1; } uint g(uint a, uint3 v) { return a > 2 ? v.x : 0u; }

//@ neg_uint
uint f(uint a) { return -a + ~a + !a; } int g(int3 v) { return -v.x + ~v.y; }

//@ not_float
float f(float x, float3 v) { return !x + !v.x; }

//@ tpl_vecN_explicit
template <typename T, int N> T sum(vector<T, N> v) { T s = 0; for (int i = 0; i < N; ++i) s += v[i]; return s; }
float f(float4 a) { return sum<float, 3>(a.xyz) + sum<float, 4>(a); }

//@ tpl_vecN_only
template <int N> float len2(vector<float, N> v) { return dot(v, v); }
float f(float3 a, float2 b) { return len2(a) + len2(b); }

//@ tpl_ret_vec
template <typename T> vector<T, 3> splat3(T x) { return vector<T, 3>(x, x, x); }
float3 f(float x) { return splat3<float>(x) + splat3<float>(1.0); }

//@ tpl_fn_sw
template <typename T> T sq(T x) { return x * x; }
float3 f(float4 v, float2x2 m) { float3 a = v.xyz; float2 b = v.xy; return sq(a) + sq(b).xyx + sq(m)[0].xyy + sq<float3>(v.zyx) + sq<float2>(v.xy).xxy; }

//@ tpl_math
template <typename T> T mm(T a, T b, T c) { return min(max(a, b), c); }
float3 f(float3 a, float3 b, float s, int3 i) { return mm(a, b, a + b) + mm<float3>(a, 0, 1) + mm(s, s, s) + mm(i, i, i); }

//@ tpl_struct_vec
template <typename T, int N> struct Box { vector<T, N> lo, hi; vector<T, N> size() { return hi - lo; } bool has(vector<T, N> p) { return all(p >= lo) && all(p <= hi); } };
float f(float3 p) { Box<float, 3> b; b.lo = 0; b.hi = 1; return b.has(p) ? b.size().x : 0.0; }

//@ tpl_struct_spec
template <typename T> struct Lim { static const int n = 1; }; template <> struct Lim<float> { static const int n = 2; };
int f() { return Lim<int>::n + Lim<float>::n; }

//@ tpl_nontype
template <int N> float powi(float x) { float r = 1; for (int i = 0; i < N; ++i) r *= x; return r; }
float f(float x) { return powi<5>(x) + powi<2>(x); }

//@ tpl_array
template <int N> float avg(float a[N]) { float s = 0; for (int i = 0; i < N; i++) s += a[i]; return s / N; }
float f() { float a[3] = { 1, 2, 3 }; return avg<3>(a); }

//@ tpl_spec_fn
template <typename T> float id(T x) { return 0; } template <> float id<float>(float x) { return x; }
float f(float x, int i) { return id<float>(x) + id<int>(i); }

//@ tpl_op
template <typename T> struct Dual { T v; T d; Dual<T> operator*(Dual<T> o) { Dual<T> r; r.v = v * o.v; r.d = v * o.d + d * o.v; return r; } };
float3 f(float3 x) { Dual<float3> a; a.v = x; a.d = 1; Dual<float3> b = a * a; return b.d; }

//@ enum_plain
enum Mode { A, B = 4, C }; float f(Mode m) { return m == B ? 1.0 : 2.0; } int g() { return C; }

//@ ns_nested
namespace a { namespace b { static const float K = 2; float3 sc(float3 v) { return v * K; } } } float3 f(float3 v) { return a::b::sc(v) + a::b::K; }

//@ ns_same_names
namespace my { float3 lerp3(float3 a, float3 b, float t) { return lerp(a, b, t); } float saturate2(float x) { return saturate(x); } } float3 f(float3 a) { return my::lerp3(a, 1, my::saturate2(a.x)); }

//@ ns_shadow_builtin
namespace my { float remap(float x) { return x; } float3 rotate(float3 v) { return v.yzx; } float2 rotate(float2 v) { return v.yx; } } float3 f(float3 a) { return my::rotate(a) + my::rotate(a.xy).xyx + my::remap(a.x); }

//@ user_min3
float min3(float a, float b, float c) { return min(a, min(b, c)); } float max3(float3 v) { return max(v.x, max(v.y, v.z)); } float pow2(float x) { return x * x; } float3 pow2(float3 x) { return x * x; } float pow5(float x) { float y = x * x; return y * y * x; }
float f(float3 v) { return min3(v.x, v.y, 1) + max3(v) + pow2(v).x + pow5(v.x); }

//@ struct_member_arr_init
struct K { float w[3]; float3 c; }; float f(int i) { K k = { { 1, 2, 3 }, { 4, 5, 6 } }; return k.w[i] + k.c.y; }

//@ struct_static_method
struct M { static float3 up() { return float3(0, 1, 0); } static float sq(float x) { return x * x; } }; float3 f(float x) { return M::up() * M::sq(x); }

//@ const_global_struct
struct P { float3 a; float b; }; static const P p0 = { float3(1, 2, 3), 4 }; static const P ps[2] = { { float3(1, 0, 0), 1 }, { float3(0, 1, 0), 2 } }; float3 f(int i) { return p0.a * p0.b + ps[i].a * ps[i].b + ps[1].a.yzx; }

//@ const_reads
float f(const float3 v, const float3x3 m, const bool3 b, const int3 i) { const float3 r = m[1]; return v.xyz.x + v[1] + m._m01 + m[2].z + m[1][2] + r.xy.y + (b.x ? 1.0 : 0.0) + b[1] + i.xy.x + i[2]; }

//@ rvalue_member
float f(float3 a, float3 b) { return (a + b).x + cross(a, b).z + normalize(a)[1] + (a * 2).yx.x + mul(float3x3(a, b, a), b).y + (a > b).x + float3(1, 2, 3)[2]; }

//@ macro_fn
#define LERP(a, b, t) ((a) + ((b) - (a)) * (t))
#define SWZ(v, s) v.s
#define CAT(a, b) a##b
#define DECL(T, n, x) T n = x
float3 f(float3 a, float3 b) { DECL(float3, c, LERP(a, b, 0.5)); DECL(CAT(float, 2), d, SWZ(c, zx)); return c + SWZ(d, xyx); }

//@ macro_loop
#define FOR(i, n) for (int i = 0; i < n; ++i)
float f(float4 v) { float s = 0; FOR(i, 4) s += v[i]; FOR(j, 2) { s *= v[j]; } return s; }

//@ macro_if
#define Q 2
#if Q > 1 && defined(Q)
float f(float x) { return x; }
#else
float3 f(float x) { return x; }
#endif

//@ inline_var_decl
float f(float3 v) { for (float t = 0, dt = 0.1; t < 1; t += dt) { v += t; } float a[2], b = 1; a[0] = a[1] = b; if (v.x > 0) { float x = 2; v *= x; } return v.x + a[1]; }

//@ vector_types
vector<float, 3> f(vector<int, 3> i, vector<bool, 3> b, vector<uint, 2> u) { return i + (vector<float, 3>)b + u.xyx; }

//@ mat_types
matrix<float, 3, 4> f(matrix<float, 4, 4> m, matrix<half, 2, 2> h) { m[0].xy += h[0]; return (matrix<float, 3, 4>)m; }

//@ row_access
float f(float4x4 m, int r, int c) { float4 v = m[r]; m[r][c] = 1; m[r].xyz = v.zyx; m[0] = m[1] * 2 + v; m[2] = 0; return m[r].wzyx[c]; }

//@ compound_mix
float3 f(float3 v, int i, uint u, half h, bool b) { v *= i; v += u; v -= h; v /= 2; v += b; v.xy *= i; v.x += i; v.y *= u; v.z -= h; v[0] += i; i += v.x; u *= 2.5; i *= h; return v + i + u; }

//@ int_float_cmp
bool f(int i, float x, uint u, float3 v) { return i < x && u > 0 && x == i && v.x > i && v.y <= u && i != 0 && (i & 1) && !(u % 2); }

//@ shift_assign
uint f(uint a, int s) { a <<= 3; a >>= s; a |= 1u << s; a &= ~(1u << 5); a ^= a >> 7; return a << (s & 31) | a >> (32 - s); }

//@ nested_ternary_vec
float3 hue(float h) { float r = abs(h * 6 - 3) - 1, g = 2 - abs(h * 6 - 2), b = 2 - abs(h * 6 - 4); return saturate(float3(r, g, b)); } float3 f(float3 c) { return c.x > c.y ? (c.x > c.z ? hue(c.x) : c) : c.zyx * 2; }

//@ ternary_swz_diff
float2 f(float4 v, bool b) { return b ? v.xy : v.zw; } float g(float4 v, bool b) { return b ? v.x : v[3]; }

//@ ternary_rvalue
float3 f(float3 a, float3 b, float t) { return (t > 0 ? a + b : a - b) * (t > 1 ? normalize(a) : b.xyz) + (t < 0 ? float3(1, 0, 0) : a); }

//@ init_from_expr
float4 f(float2 a, float b, int c) { float4 v = { a, b, c }; float3 w = { a.yx, 1 }; float2x2 m = { a, b, c }; int2 i = { c, 1 }; return v + w.xyzx + m[1].xyxy + i.xyxy; }

//@ out_uninit
void g(out float3 a, out float3x3 m, out int i, out bool b) { a = 1; m = 0; i = 2; b = true; } float f() { float3 a; float3x3 m; int i; bool b; g(a, m, i, b); return a.x + m[0][0] + i + (b ? 1 : 0); }

//@ fn_chain_out
float3 sample(float2 xi, out float pdf) { pdf = xi.x * 0.5; return float3(xi, 1); } float3 f(float2 xi) { float pdf; float3 d = sample(xi, pdf) * 2; return d / pdf; }

//@ rgb9e5
float3 f(uint v) { uint3 m = uint3(v, v >> 9, v >> 18) & 0x1ff; int e = (int)(v >> 27) - 24; return m * exp2(e); }

//@ slerp
float4 f(float4 a, float4 b, float t) { float d = dot(a, b); if (d < 0) { b = -b; d = -d; } if (d > 0.9995) return normalize(lerp(a, b, t)); float th = acos(d); return (sin((1 - t) * th) * a + sin(t * th) * b) / sin(th); }

//@ frustum
bool f(float4 planes[6], float3 c, float r) { bool v = true; for (int i = 0; i < 6; i++) v = v && dot(planes[i], float4(c, 1)) > -r; return v; }

//@ cluster
uint f(float3 p, uint3 dim, float2 zr) { uint z = (uint)max(log2(p.z) * zr.x + zr.y, 0.0); uint3 c = uint3(p.xy / 64, z); c = min(c, dim - 1); return c.x + dim.x * (c.y + dim.y * c.z); }

//@ bezier
float3 bez(float3 a, float3 b, float3 c, float3 d, float t) { float o = 1 - t; float4 w = float4(o * o * o, 3 * o * o * t, 3 * o * t * t, t * t * t); return a * w.x + b * w.y + c * w.z + d * w.w; } float3 g(float3 p[4], float t) { return bez(p[0], p[1], p[2], p[3], t); }

//@ swizzle_same_assign
float4 f(float4 a, float4 b) { a.xy = b.xy; a.w = b.w; return a; } float4 g(float4 a, float4 b) { a.zwx = b.zwx; return a; }
int3 h(int3 a, int3 b) { a.yz = b.yz; return a; }

//@ struct_inherit
struct Base { float3 p; float r; float area() { return r * r; } };
struct Ball : Base { float m; float mass() { return area() * m; } };
float f(float a, float b) { Ball s; s.p = a; s.r = b; s.m = 2; return s.mass() + s.p.y; }

//@ struct_operator
struct Cx { float2 v; Cx operator*(Cx o) { Cx r; r.v = float2(v.x * o.v.x - v.y * o.v.y, v.x * o.v.y + v.y * o.v.x); return r; } Cx operator+(Cx o) { Cx r; r.v = v + o.v; return r; } };
float2 f(float2 a, float2 b) { Cx x, y; x.v = a; y.v = b; return (x * y + x).v; }

//@ struct_local
float f(float3 a) { struct T { float3 n; float d; }; T t; t.n = a.zyx; t.d = dot(t.n, a); return t.d + t.n.x; }

//@ struct_multi_decl
struct A { float a, b; float2 c[2], d; };
A f(float x) { A r, s; r.a = x; r.b = r.a + 1; r.c[0] = r.b; r.c[1] = r.c[0].yx * 2; r.d = r.c[1]; s = r; s.d.y -= 1; return s; }

//@ struct_method_out
struct S { float2 a; void get(out float x, out float y) { x = a.x; y = a.y * 2; } void set(float2 v) { a = v; } };
float2 f(float2 v) { S s; s.set(v.yx); float2 r; s.get(r.y, r.x); return r; }

//@ struct_method_call_order
struct S { float a; float inc() { a += 1; return a; } };
float f(float x) { S s; s.a = x; float p = s.inc(); float q = s.inc(); return p * 10 + q; }

//@ struct_method_overload
struct S { float k; float g(float a) { return a * k; } float3 g(float3 a) { return a + k; } };
float3 f(float3 v, float a) { S s; s.k = 2; return s.g(v) * s.g(a); }

//@ typedef_fn
typedef float3 color; typedef float4x4 mtx; typedef vector<float, 2> uv2;
float3 f(float3 c, float2 u) { mtx m = { c, u.x, c.zyx, u.y, c.yxz, 1, 0, 0, 0, 1 }; color d = c; uv2 w = u; c = d + w.x; return mul(m, float4(c, 1)).xyz; }

//@ typedef_array
typedef float2 tri[3];
float2 f(float2 a, float2 b) { tri t; t[0] = a; t[1] = b; t[2] = a + b; return t[2] - t[1] * t[0]; }

//@ using_alias
using real = float; using real3 = float3; template <typename T> using pair = vector<T, 2>;
float f(float3 q, float b) { real3 a = q; pair<real> p = a.xz; return p.x * b + p.y; }

//@ const_method_free
float g(const float3 a, const in float b) { return a.x * b; }
float f(float3 a) { const float k = a.y, j = k + 1; return g(a, k) + j; }

//@ static_local_const
float f(int i) { static const float2 t[3] = { float2(0, 1), float2(2, 3), float2(4, 5) }; return t[i].x + t[i + 1].y; }

//@ swizzle_inout
void sw(inout float a, inout float b) { float t = a; a = b; b = t; }
float4 f(float4 v) { sw(v.x, v.w); sw(v.y, v.z); return v; }

//@ mat_elem_inout
void bump(inout float a) { a = a * 2 + 1; }
float3x3 f(float3x3 m) { bump(m._m01); bump(m._m22); bump(m[2].x); return m; }

//@ mat_row_inout
void nrm(inout float3 v) { v /= max(1, abs(v.x) + abs(v.y) + abs(v.z)); }
float3x3 f(float3x3 m) { nrm(m[0]); nrm(m[2]); return m; }

//@ mat_swizzle
float4 f(float4x4 m) { float4 d = float4(m._m00_m11, m._m22_m33); float2 e = m._12_21; d.xy += e; return d; }

//@ mat_swizzle_set
float3x3 f(float3x3 m, float a) { m._m01_m10 = float2(a, -a); m._11 = 1; m._m20_m21 = m._m00_m02; return m; }

//@ mat_nonsquare
float2 f(float2x3 m, float3 v) { return mul(m, v) + mul(v, transpose(m)); }
float3x2 g(float3x2 a, float2x2 b) { return mul(a, b); }

//@ mat_trunc
float3 f(float4x4 m, float3 v) { return mul((float3x3)m, v) + mul(v, (float3x3)m); }
float2x2 g(float3x4 m) { return (float2x2)m; }

//@ mat_compound
float3x3 f(float3x3 a, float3x3 b, float s) { a += b; a *= s; a -= 1; a[1] *= 2; a[2].xy = b[0].yz; return a / 2; }

//@ mat_loop
float4x4 f(float4x4 a, float4x4 b) { float4x4 r = 0; for (int i = 0; i < 4; ++i) for (int j = 0; j < 4; ++j) for (int k = 0; k < 4; ++k) r[i][j] += a[i][k] * b[k][j]; return r - mul(a, b); }

//@ mat_ternary
float3x3 f(bool b, float3x3 m, float3x3 n) { return b ? m : transpose(n); }

//@ mat_funcs
float3x3 f(float3x3 m) { return saturate(m) + abs(m) * 0.5 - min(m, 0.25) + lerp(m, 1 - m, 0.25); }

//@ mat_adjugate
float3x3 f(float3x3 m) { return float3x3(cross(m[1], m[2]), cross(m[2], m[0]), cross(m[0], m[1])); }
float g(float3x3 m) { return determinant(m) - dot(m[0], cross(m[1], m[2])); }

//@ mat_array
float4 f(float4x4 b[2], float4 v, int i) { return mul(v, b[i]) + b[1 - i][i]; }

//@ mat_int
int2 f(int2x2 m, int2 v) { m[0][1] <<= 1; m[1] ^= v; return mul(m, v) % 7; }

//@ mat_row_major
float3x3 f(float3x3 a, float3x3 b) { row_major float3x3 c = a; column_major float3x3 d = b; return mul(c, d); }

//@ do_while
int f(uint n) { int c = 0; do { c++; n >>= 1; } while (n != 0); return c; }

//@ for_multi
float f(float3 v) { float s = 0; for (int i = 0, j = 2; i < j; ++i, --j) s += v[i] * v[j]; return s; }

//@ for_uint_down
float f(float4 v) { float s = 0; for (uint i = 4; i-- > 0;) s = s * 2 + v[i]; return s; }

//@ loop_continue
int f(int n) { int s = 0; [loop] for (int i = 0; i < 20; i++) { if (i % 3 == 0) continue; if (i > n) break; s += i; } return s; }

//@ select_and_or
float3 f(float3 a, float3 b) { return select(and(a > 0, b > 0), a, select(or(a > 1, b > 1), b, 0.5)); }

//@ select_scalar
float f(float a, int b) { return select(a > 1, a, 2.0) + select(b > 3, 1.0, 0.0); }

//@ short_circuit
bool g(inout float a) { a += 1; return true; }
float f(float x) { float c = 0; if (x > 1e9 && g(c)) c += 100; if (x < 1e9 || g(c)) c += 10; return c; }

//@ any_all_int
bool2 f(int3 a, uint3 b) { return bool2(any(a & 1), all(b)); }

//@ frexp_ldexp
float f(float x) { x = abs(x) + 0.1; float e; float m = frexp(x, e); return ldexp(m, e) + e; }

//@ modf_vec
float4 f(float2 v) { float2 i; float2 r = modf(v * 3.7, i); return float4(r, i); }

//@ sincos_vec
float4 f(float2 a) { float2 s, c; sincos(a, s, c); return float4(s, c); }
float2 g(float a) { float2 r; sincos(a, r.y, r.x); return r; }

//@ bits
uint4 f(uint a) { return uint4(countbits(a), reversebits(a), firstbithigh(a | 1), firstbitlow(a | 8)); }

//@ asfloat_vec
float3 f(float3 v) { return asfloat(asuint(v) ^ 0x80000000u); }
int3 g(float3 v) { return asint(v) >> 23; }

//@ pack_rgba8
uint pk(float4 c) { uint4 b = (uint4)(saturate(c) * 255.0 + 0.5); return b.r | b.g << 8 | b.b << 16 | b.a << 24; }
float4 f(float4 c) { uint p = pk(c); return float4(p & 255, (p >> 8) & 255, (p >> 16) & 255, p >> 24) / 255.0; }

//@ pack_r11
uint f(float3 c) { uint3 q = uint3(clamp(c, 0, 1) * float3(2047, 2047, 1023)); return (q.x << 21) | (q.y << 10) | q.z; }

//@ mixed_uint_int
int3 f(uint3 a, int3 b) { return int3(a - 8) / 3 + b * -2 + (int)a.x; }

//@ int_neg_shift
int2 f(int2 a) { return (a - 9) >> 1; }
int g(int a) { return (-a - 3) % 4 + (-a) / 3; }

//@ bool_to_float
float3 f(float3 a) { float3 m = a > 0.5; return m * 2 + (a.x > 0) + float(a.y < 0); }

//@ bool_vec_ops
bool3 f(bool3 a, float3 b) { bool3 r = !a; r.y = b.x > 0; r.xz = b.xz < 1; return r; }

//@ bool_int_mix
int f(bool a, bool b, int c) { return a + b * 2 + (c > 7 ? 1 : 0) - (a ? c : -c); }

//@ step_chain
float f(float2 p) { return step(0, p.x) * step(p.y, 0.5) + smoothstep(0, 1, p.x) * smoothstep(1, 0, p.y); }

//@ clamp_mixed
float3 f(float3 a) { return clamp(a, 0, 1) + clamp(a, -1, a.yzx * a.yzx) + max(a, 0) + min(1, a); }

//@ lerp_mixed
float3 f(float3 a, float t) { return lerp(0, a, t) + lerp(a, 1, t) + lerp(a, a.zxy, float3(0, t, 1)); }

//@ pow_mixed
float3 f(float3 a) { return pow(abs(a) + 0.1, 2.2) + pow(2, a) + exp2(a) - pow(abs(a.x) + 0.5, float3(1, 2, 3)); }

//@ fmod_neg
float3 f(float3 a) { return fmod(a, 0.7) + frac(a) + a % 0.7; }

//@ rounding
float4 f(float4 a) { return floor(a) + 2 * ceil(a * 1.3) + 4 * trunc(a * 1.7) + 8 * round(a * 1.1); }

//@ sign_int
int3 f(float3 a) { return sign(a) + sign(int3(a)); }

//@ reflect_refract
float3 f(float3 i, float3 n) { i = normalize(i + 0.01); n = normalize(n + 0.02); return reflect(i, n) + refract(i, n, 0.9); }

//@ dst_mad
float4 f(float4 a, float4 b) { return dst(a, b) + mad(a, b, 1); }
int g(int a, int b, int c) { return mad(a, b, c); }

//@ distance_len
float f(float3 a, float2 b) { return distance(a, 0) + length(b - 1) + distance(a.xy, b) + dot(a.xy, b); }

//@ rcp_rsqrt
float3 f(float3 a) { a = abs(a) + 0.5; return rcp(a) + rsqrt(a) * sqrt(a) + a.x / a; }

//@ trig2
float4 f(float2 a) { return float4(atan2(a.y, a.x + 10), atan(a.x), tanh(a.x), degrees(radians(a.y))); }
float2 g(float2 a) { return sinh(a * 0.1) + cosh(a * 0.1); }

//@ cast_precedence
int f(float a, float b) { return (int)a * 2 + (int)(a * b) + (uint)abs(b); }
float2 g(float3 v) { return (float2)v * 2 + (float2)v.zy; }

//@ cast_chain
float3 f(float3 v) { return (float3)(int3)(v * 4) / 4 + (float3)(bool3)v; }

//@ ctor_nested
float4 f(float2 a, float b) { return float4(float3(a, b).zxy, float2(b, a.x).y) + float4(a, a) + float4(b, a, b); }

//@ ctor_mixed_types
float4 f(int2 a, bool b, uint c) { return float4(a, b, c); }
int4 g(float3 a, bool b) { return int4(a, b); }

//@ unary_forms
float3 f(float3 a) { return +a - -a + -(-a.zyx) * -1; }
uint g(uint a) { return -a + ~a + !a; }

//@ incr_vec
float3 f(float3 a) { float3 b = a++; ++a; float3 c = --a; a.z--; return a + b * 10 + c * 100; }

//@ incr_index
float f(float4 v) { int i = 0; float s = v[i++]; s += v[i++] * 2; s -= v[++i]; v[--i] = 5; return s + v.z + i; }

//@ chain_ops
float3 f(float3 a) { float3 b, c; b = c = a * 2; b += c *= 0.5; b.x = c.y = 7; return b + c; }

//@ ternary_out
void g(bool b, out float2 r) { r = b ? float2(1, 2) : 3; }
float2 f(bool b) { float2 r; g(b, r); return r; }

//@ ternary_lit_swz
float4 f(float4 a) { a.xyz = a.w > 0 ? a.zyx : float3(0, 0, 0); a.w = a.x > 0 ? 1 : a.y; return a; }

//@ ternary_struct_member
struct S { float3 a; float b; };
float3 f(S s, bool c) { return (c ? s.a : s.b.xxx) + (c ? s.b : 1); }

//@ early_exit
float f(float3 p) { if (p.x > 1) return 1; else if (p.y > 1) return 2; [branch] if (p.z > 1) { return 3; } return 0; }

//@ default_multi
float g(float a, float b = 2, float3 c = float3(1, 2, 3)) { return a * b + c.z; }
float f(float a) { return g(a) + g(a, 1) + g(a, 1, 5); }

//@ overload_width
float g(float a) { return a; } float g(float2 a) { return a.x + a.y; } float g(float4 a) { return dot(a, 1); }
float f(float4 v) { return g(v.xy) * g(v) + g(float(v.x)) + g(v.wzyx); }

//@ overload_sign
int g(int a) { return a - 1; } uint g(uint a) { return a + 1; } float g(float a) { return a * 0.5; }
float f(int a, uint b, float c) { return g(a) + g(b) + g(c) + g(a + 1); }

//@ tpl_accum
template <typename T, int N> T sum(T a[N]) { T s = (T)0; for (int i = 0; i < N; ++i) s += a[i]; return s; }
float2 f(float2 a, float2 b) { float2 t[3] = { a, b, a * b }; return sum<float2, 3>(t); }

//@ tpl_default
template <typename T, typename U = T> U cv(T a) { return (U)a; }
float f(float a) { return cv<float, int>(a) + cv<float>(a); }

//@ tpl_method
struct S { float k; template <typename T> T ap(T a) { return a * k; } };
float3 f(float3 a) { S s; s.k = 3; return s.ap<float3>(a) + s.ap(a.x * 1.0f); }

//@ enum_class
enum class Mode : uint { Add, Mul = 5, Max };
float g(Mode m, float a, float b) { switch (m) { case Mode::Add: return a + b; case Mode::Mul: return a * b; default: return max(a, b); } }
float f(float a, float b) { return g(Mode::Mul, a, b) + g(Mode::Max, a, b) + (uint)Mode::Max; }

//@ ns_struct
namespace geo { struct Pl { float3 n; float d; float at(float3 p) { return dot(n, p) - d; } }; static const float eps = 0.5; Pl mk(float3 n) { Pl p; p.n = n; p.d = eps; return p; } }
float f(float3 a) { geo::Pl p = geo::mk(a); return p.at(a) + geo::eps; }

//@ macro_struct
#define DECL(N, T) struct N { T v; T twice() { return v * 2; } }
DECL(V3, float3); DECL(V1, float);
float3 f(float3 a) { V3 x; x.v = a; V1 y; y.v = a.x; return x.twice() + y.twice(); }
#undef DECL

//@ macro_swz
#define XY(v) v.xy
#define CAT(a, b) a##b
float2 f(float4 p) { float CAT(q, 1) = 2; return XY(p) * q1 + XY((p + 1)).yx; }
#undef XY
#undef CAT

//@ precise_kw
float f(float a, float b) { precise float c = a + b; return c - a; }

//@ height_blend
float3 blend(float3 c1, float a1, float3 c2, float a2) { float d = 0.2, m = max(a1, a2) - d; float b1 = max(a1 - m, 0), b2 = max(a2 - m, 0); return (c1 * b1 + c2 * b2) / (b1 + b2); }
float3 f(float4 a, float4 b) { return blend(a.rgb, a.a, b.rgb, b.a); }

//@ sh_l1
struct SH { float4 r, g, b; };
SH proj(float3 d, float3 c) { float4 y = float4(d.yzx * 0.488603, 0.282095); SH s; s.r = y * c.r; s.g = y * c.g; s.b = y * c.b; return s; }
float3 f(float3 d, float3 c) { SH s = proj(d, c); float4 n = float4(d, 1); return float3(dot(s.r, n), dot(s.g, n), dot(s.b, n)); }

//@ parallax
float2 f(float2 uv, float3 v) { float h = 1, d = 0; float2 st = v.xy / (abs(v.z) + 1) * 0.1; [unroll] for (int i = 0; i < 8 && d < h; ++i) { uv -= st; h -= 0.125; d = frac(uv.x + uv.y) * 0.5; } return uv; }

//@ gauss_table
static const float W[5] = { 0.2, 0.19, 0.12, 0.05, 0.01 };
float3 f(float3 c, float s) { float3 r = c * W[0]; for (int i = 1; i < 5; i++) { r += (c + i * s) * W[i]; r += (c - i * s) * W[i]; } return r; }

//@ euler
float3x3 f(float3 a) { float3 s, c; sincos(a, s, c); float3x3 x = { 1, 0, 0, 0, c.x, -s.x, 0, s.x, c.x }, y = { c.y, 0, s.y, 0, 1, 0, -s.y, 0, c.y }; return mul(x, y); }

//@ lookat
float4x4 f(float3 e, float3 t) { float3 z = normalize(t - e + 0.01), x = normalize(cross(float3(0, 1, 0), z)), y = cross(z, x); return transpose(float4x4(float4(x, -dot(x, e)), float4(y, -dot(y, e)), float4(z, -dot(z, e)), float4(0, 0, 0, 1))); }

//@ double_mix
double f(double a, float b) { double2 v = double2(a, b); v *= 2.0L; return v.x + v.y * a; }
double3 g(double3 a) { return a.zyx * 0.5L + dot(a, a); }

//@ half_vec
half4 f(half4 a, half b) { a.xy *= b; a.zw += a.xy; return a * half(0.5) + b; }

//@ int16_mix
int f(int16_t a, uint16_t b) { return a * 3 + b; }
uint16_t2 g(uint16_t2 a) { return a << (uint16_t)2 | a; }

//@ uint64_ops
uint64_t f(uint a, uint b) { uint64_t p = (uint64_t)a << 32 | b; return p * 3 + (p >> 31); }

//@ faceforward
float3 g(float3 n, float3 i) { return faceforward(n, i, n.zyx); }

//@ switch_mat_elem
int f(int2x2 m) { m[0] &= 3; switch (m._m01) { case 0: return 5; case 1: return m._11; default: return m._m10 + 7; } }

//@ mat_elem_mix
float f(float3x3 m, int3x3 i, bool c) { float a = i._m00; int k = (int)m._m00; return (c ? m._m00 : 1.0) + a + k + (c ? m._m00 : m._m11) + i._m11 * 2.5 + (int)m._m21; }

//@ mat_elem_out
void two(inout float a, inout int b) { a += 2.5; b *= 3; }
float f(float2x2 m, int2x2 i) { two(m._m01, i._22); two(m._11, i._m00); return m._m01 * i._m11 + m._m00 + i._11; }

//@ mat_mixed
float2x2 f(int2x2 a, float2x2 b) { return a + b * a - 1 / (b + 10); }
float2x3 g(float3x3 a, float2x3 b) { float2x3 r = (float2x3)a; r += b; return r % 1.5; }

//@ mat_1d
float1x3 f(float3 a) { float1x3 m = a; return m * 2; }
float3 g(float3x1 m) { return m[0].x + m._m10 + m[2]; }

//@ mat_vec_reinterpret
float4 f(float2x2 m) { float4 v = m; return v.wzyx; }
float2x2 g(float4 v) { float2x2 m = v; return m; }

//@ mat_neg_incr
float2x2 f(float2x2 m) { float2x2 a = m++; --m; m++; return -m + a * 3; }

//@ mat_cmp_scalar
float3x3 f(float3x3 m) { return max(m, 0) + clamp(m, -1, 1) + pow(abs(m), 2) + sign(m) + floor(m) + step(0.5, m); }

//@ mat_mul_chain
float f(float3 a, float3x3 m, float3 b) { return mul(mul(a, m), b) + mul(a, mul(m, b)) + mul(a, b) + mul(2, a).x; }

//@ mat_row_loop
float3 f(float3x3 m) { float3 s = 0; for (int i = 0; i < 3; ++i) { s[i] = dot(m[i], m[(i + 1) % 3]); m[i].x = s[i]; } return s + m[0]; }

//@ int_overflow
int f(int a) { int x = a * 1234567891 + 54321; return (x >> 16) & 0xffff; }
uint g(uint a) { a = (a ^ 37) ^ (a >> 15); a *= 11; a ^= a >> 5; a *= 0x3b9aca07; return a ^ (a >> 13); }

//@ int_overflow_vec
uint3 f(uint3 v) { v = v * 1500450u + 1300135711u; v.z += v.x * v.x; v.xy *= v.zz; v ^= v >> 7; return v; }
int3 g(int3 v) { v = v * 1500450 + 1300135711; return v / 65536; }

//@ shift_wrap
uint f(uint a, uint b) { return (a << b) | (a >> (32 - b)); }
int3 g(int3 a, int b) { return a << b >> 2; }

//@ int_min_max
int4 f(int4 a, int b) { return min(a, b) + max(a, 3) * 10 + clamp(a, 2, b + 2) * 100 + abs(a - 9) * 1000; }

//@ uint_sub_cmp
bool2 f(uint2 a) { return a - 8 > 100; }
bool g(uint a, int b) { return a > b - 10; }

//@ int_vec_float
float3 f(int3 a, float b) { a *= b; a += 0.7; return a / 2 + a / 2.0; }

//@ uint_from_neg
uint f(float a) { return (uint)(int)(a * 10); }
int g(float a) { return (int)(a * 10 - 0.5); }

//@ bool_accum
bool f(float3 a) { bool r = false; r |= a.x > 0; r = r && a.y > 0; r = r || a.z > 2; return !r; }
int g(float3 a) { int n = 0; n += a.x > 0; n += a.y > 0; return n + (a.z > 0); }

//@ bool_eq
bool3 f(bool3 a, bool3 b) { return (a == b) != (a.zyx == true); }

//@ vec_minmax_chain
float f(float4 a) { float m = min(min(a.x, a.y), min(a.z, a.w)); return max(m, max(a.x, max(a.y, 0))) - m; }

//@ vec_index_expr
float f(float4 a, uint i) { return a[i & 3] + a[(i + 1) % 4] * a[3 - (i & 3)]; }
float4 g(float4 a, uint i) { a[i & 3] *= 2; a[(i + 2) & 3] = a[i & 3] + 1; return a; }

//@ vec_index_int
int4 f(int4 a, uint i) { a[i % 4] ^= 5; a[(i + 1) % 4] <<= 2; a[(i + 2) % 4]--; return a; }

//@ vec_eq_zero
bool f(float3 a) { return all(a == 0) || any(a != a.x); }

//@ swz_self_overlap
float4 f(float4 a) { a.xyz = a.yzx; a.yw += a.wy; a.zx *= a.xz; a.xyzw = a.wzyx; return a; }

//@ swz_compound_int
int4 f(int4 a) { a.xz += a.yw; a.yw <<= 1; a.zyx %= 5; a.w |= a.x; return a; }

//@ swz_mixed_type
float4 f(float4 a, int4 b) { a.xy = b.zw; a.zw *= b.xy; b.xyz = a.yzw; return a + b; }

//@ swz_of_call
float2 f(float3 a) { return normalize(a + 5).zx + cross(a, a.yzx).yy + (a * 2).xz + float4(a, 1).wz; }

//@ swz_ternary_lhs
float3 f(float3 a) { a.x > 0 ? a.y : a.z; float2 b = a.x > a.y ? a.xy : a.yz; return float3(b, 1).zyx; }

//@ vec1_forms
float f(float1 a, float3 b) { float1 c = b.x; return a.x + c + a.xxx.y; }

//@ const_arr_2d
static const float2 T[2][2] = { { float2(1, 2), float2(3, 4) }, { float2(5, 6), float2(7, 8) } };
float2 f(int i, int j) { return T[i][j] + T[j][i].yx; }

//@ arr_mat_vec
float3 f(float3x3 m[2], float3 v) { for (int i = 0; i < 2; i++) { v = mul(m[i], v); m[i][i] = v; } return v + m[1][1]; }

//@ struct_arr_member_method
struct H { float w[4]; float total() { float s = 0; for (int i = 0; i < 4; ++i) s += w[i]; return s; } void scale(float k) { for (int i = 0; i < 4; ++i) w[i] *= k; } };
float f(float4 a) { H h; h.w[0] = a.x; h.w[1] = a.y; h.w[2] = a.z; h.w[3] = a.w; h.scale(2); return h.total(); }

//@ struct_copy
struct P { float3 p; int k; bool b; };
P f(P a, P c) { P t = a; a = c; c = t; a.k += c.k; c.b = !a.b; a.b = c.b && t.b; return a; }

//@ struct_param_copy
struct P { float3 p; };
float g(P a) { a.p *= 2; return a.p.x; }
float f(P a) { return g(a) + a.p.x; }

//@ struct_mat_member
struct X { float4x4 m; float3 t; };
float3 f(X x, float3 p) { x.m[3].xyz = x.t; x.m._m33 = 1; return mul(float4(p, 1), x.m).xyz; }

//@ param_shadow
static const float k = 2;
float f(float k, float3 p) { { float p = k; k += p; } float r = p.x; { float3 r = p * k; k = r.y; } return r + k; }

//@ inout_alias_free
void acc(inout float3 s, inout float w, float3 c, float k) { s += c * k; w += k; }
float3 f(float3 c) { float3 s = 0; float w = 0; for (int i = -1; i <= 1; ++i) acc(s, w, c + i, 1.0 - abs(i) * 0.5); return s / w; }

//@ out_int_uint
void g(float a, out int i, out uint u, out bool b) { i = (int)a; u = (uint)abs(a); b = a > 0; }
float f(float a) { int i; uint u; bool b; g(a, i, u, b); return i + u * 2 + b; }

//@ tonemap_reinhard
float3 f(float3 c, float w) { c = abs(c); float l = dot(c, float3(0.2126, 0.7152, 0.0722)); return c * (1 + l / (w * w + 1)) / (1 + l); }

//@ lut_lerp
static const float3 L[4] = { float3(0, 0, 0), float3(1, 0, 0), float3(1, 1, 0), float3(1, 1, 1) };
float3 f(float t) { float x = saturate(t) * 3; int i = min((int)x, 2); return lerp(L[i], L[i + 1], x - i); }

//@ plane_fit
float4 f(float3 a, float3 b, float3 c) { float3 n = cross(b - a, c - a); return float4(n, -dot(n, a)); }

//@ grid_index
uint3 f(uint i, uint3 d) { d += 1; return uint3(i % d.x, (i / d.x) % d.y, i / (d.x * d.y)); }
uint g(uint3 p, uint3 d) { return dot(p, uint3(1, d.x, d.x * d.y)); }

//@ half_int
half3 f(half3 a, int b) { return a * b + (half)b; }
half g(half a) { return a > 1 ? a : (half)1; }

//@ half_mat
half3 f(half3x3 m, half3 v) { m[1] *= v; return mul(m, v) + m._m00; }

//@ dbl_vec_funcs
double3 f(double3 a, double3 b) { return min(a, b) + max(a, b) * 2 + clamp(a, b - 1, b + 1); }
double3 g(double3x3 m, double3 v) { return mul(m, v) + mul(v, m); }

//@ long_vec_int64
int64_t3 f(int64_t3 a, int b) { a *= b; a -= 100; return a / 3 + a % 7; }

//@ int16_overflow
int16_t3 f(int16_t3 a) { a *= (int16_t)4099; return a + (int16_t)1; }
uint16_t g(uint16_t a) { return (uint16_t)(a * 40000 + 7); }

//@ bool_times_float
float3 f(float3 a, bool3 b) { return a * b + select(b, 1, 0).x; }

//@ bool_compound
float3 f(float3 a, bool3 b) { a.xy += b.yz; a *= b.x; return a - b; }

//@ bool_plus_int
int3 f(bool3 a, int3 b) { return a + b * a.zyx - (a.x + a.y); }

//@ ternary_bool_uint_int
uint f(bool a, uint b, int c) { return (a ? b : c) + (a ? 1 : 2u); }

//@ float_half_int
float f(float a, half b, int c) { return a * b + b * c + c / 2 + (c & 1) * a; }

//@ half_times_float
half3 f(half3 a, float3 b) { half3 r = a * b; r += b; r.xy -= a.x; return r; }

//@ half_float_funcs
float3 f(half3 a, float3 b, half c) { return lerp(a, b, c) + max(a, b.zyx) + dot(a, b) + pow(abs(a), 2); }

//@ half_float_ctor
float4 f(half2 a, float2 b) { return float4(a, b) + half4(b, a) + float4(a.x, b.yx, 1); }

//@ double_times_float
double f(double2 a, float2 b) { double2 c = a * b + b; return dot(c, a) + length(c - c) + c.x; }

//@ double_to_float
float2 f(double2 a) { float2 b = (float2)a; b += (float2)a.yx; return b * (float)a.x; }

//@ scalar_by_vec
float3 f(float3 a, float b) { return b / a - b + (b - a) * -b + a / b; }

//@ signs
float f(float a) { return -a * -a - -a + - - a; }

//@ post_incr_in_sum
float f(float a, float b) { float c = a; c += c++ * 0 + b; c = -c; return c > 0 ? c : -c; }

//@ swz_products
float3 f(float3 a) { return a.xxx * a.yyy + a.zzz / 2 - a.xyx; }

//@ swz_swap_products
float2 f(float4 a, float4 b) { return a.xy * b.zw + a.wz * b.yx - a.yy * b.x; }

//@ comp_products
float f(float2 a, float3 b) { return a.x * b.z - a.y * b.x + a.x / b.y; }

//@ swz_write_read
float4 f(float3 a) { float4 r = a.xyzz; r.w = 1; r.xyz = r.zyx * r.w; return r * r.wwww; }

//@ mat_of_swizzles
float f(float3 a) { float3x3 m = float3x3(a, a.yzx, a.zxy); return m[0].x + m[1][2] * m._m21 + m[2].y; }

//@ mat_from_rows
float4x4 f(float3x3 m, float3 t) { return float4x4(m[0], t.x, m[1], t.y, m[2], t.z, 0, 0, 0, 1); }

//@ mat_fill_rows
float4x4 f(float3x3 m) { float4x4 r = 0; r[0].xyz = m[0]; r[1].xyz = m[1]; r[2].xyz = m[2]; r[3][3] = 1; return r; }

//@ mat_rows_nonsquare
float3x4 f(float4x4 m) { return float3x4(m[0], m[1], m[2]) + (float3x4)m; }

//@ mat_affine
float3 f(float3x4 m, float3 p) { return mul(m, float4(p, 1)) + mul((float3x3)m, p); }

//@ int_precedence
int f(int a, int b) { return a / (b + 1) * b + a % (b + 1) - (a ^ b) + (a | b) * (a & ~b); }

//@ uint_precedence
uint2 f(uint2 a, uint b) { a = a * b + 3 >> 1; a ^= b; a = ~a; return a >> 3 & 0xff; }

//@ cmp_mix
bool f(int a, uint b, float c) { return a < 3 && b != 2 || !(c >= 0.5) && a == 1; }

//@ and_vec
bool4 f(float4 a, float4 b) { return and(a <= b, !(a == 0)) ; }

//@ cmp_times_vec
float3 f(float3 a, float3 b) { return (a > b) * a + (a <= b) * b; }

//@ cmp_sum
float f(float3 a) { return (a.x > 0) + (a.y > 0) * 2 + (a.z > 0) * 4; }

//@ cmp_bits
uint f(float3 a) { uint r = 0; r |= (a.x > 0) << 0; r |= (a.y > 0) << 1; r |= (a.z > 0 ? 1 : 0) << 2; return r; }

//@ ternary_int_chain
float3 f(float3 a, int i) { return i == 0 ? a : i == 1 ? a.yzx : i > 5 ? a.zxy : float3(i, i + 1, i * 2); }

//@ array_walk
float f(float a[4], int i) { float s = a[i] * a[i + 1]; a[i] += s; a[i + 2]++; return a[0] + a[1] + a[2] + a[3]; }

//@ array_vec_walk
float4 f(float4 a[3], int i) { a[i].yz *= 2; a[i + 1] = a[i].wzyx; a[2][i] = 4; return a[0] + a[1] + a[2]; }

//@ struct_types
struct S { int2 a; uint b; half c; bool d; };
S f(S s, int k) { s.a[k & 1] -= 3; s.b <<= s.a.x & 3; s.c *= s.b; s.d = s.d || s.b > 8; return s; }

//@ struct_bools
struct S { bool2 b; bool3 c; float2 f; };
S f(S s) { s.b = s.c.zy; s.c.x = !s.c.x; s.f = s.b; s.c.yz = s.f > 0; return s; }

//@ struct_by_value
struct S { float a; float3 b; float2x2 m; };
S g(S s) { s.m[0] = s.b.zx; s.m._m11 += s.a; return s; }
S f(S s) { s = g(s); s.b = g(s).m._m01; return s; }

//@ uint_from_float
uint3 f(float3 a) { return (uint3)abs(a) + uint3(a > 0) + (uint3)(a * a); }

//@ unpack_shift
float3 f(uint c) { return float3(c & 3, c >> 2 & 3, c >> 4) / float3(3, 3, 15); }

//@ int_uint_div
float3 f(int3 a, uint3 b) { return a / 2.0 + b / 2 + float3(a) / b.xxx.x * 0 + (float)b.y; }

//@ dist_forms
float f(float3 a, float3 b) { float3 d = a - b; return sqrt(dot(d, d)) - distance(a, b) + rsqrt(dot(d, d) + 1); }

//@ mat_rot_apply
float2x2 f(float a) { float s, c; sincos(a, s, c); return float2x2(c, -s, s, c); }
float2 g(float2 p, float a) { p = mul(f(a), p); p = mul(p, f(-a)); return p; }

//@ unpack_u8
float4 f(uint a) { return unpack_u8u32(a * 16843009u) / 255.0 + unpack_s8s32(a * 34343434u); }

//@ pack_u8
uint f(uint4 a) { return pack_u8(a * 30) ^ pack_clamp_u8(int4(a) * 40 - 50); }

//@ dot_int
int f(int3 a, uint3 b) { return dot(a, a) + (int)dot(b, b.zyx) + dot(a, 2); }

//@ mad_lit
float3 f(float3 a) { precise float3 b = mad(a, 2, 1); return b; }

//@ finite
bool f(float a) { return isfinite(a / 0.5) && !isinf(a) && !isnan(a); }
bool3 g(float3 a) { return and(isfinite(a), true); }

//@ clamp_mixed_args
float3 f(float3 a) { return clamp(a.zyx, a.x, 1) + smoothstep(0, a.x + 4, a) + step(a.x, a); }

//@ int_div_forms
float f(int a) { return a / 2 + a / 2.0 + a / 2.0f + 1 / 2 * a + (float)a / 4; }

//@ comma_return
float2 f(float2 a) { a = a.yx * a; a.x -= a.y -= 1; return (a, a * 2); }

//@ if_all
float3 f(float3 c) { [flatten] if (all(c > 0)) c = 1 - c; else c = select(c < -1, 0.0, 1.0); return c; }

//@ for_float_vec
float f(float2 a) { float r = 0; for (float t = 0; t < 1; t += 0.25) r += t * a.x; for (float2 p = 0; p.x < 3; p += 1) r += p.y; return r; }

//@ int64_mix
int64_t f(int64_t a, int b, uint c) { return a * b - c + (a << 40 >> 38); }

//@ uint64_mix
uint64_t2 f(uint64_t2 a, uint b) { return a * b + (a.yx << 33) ^ b; }

//@ int16_int
int f(int16_t3 a, int3 b) { int3 r = a * b + a; return r.x + r.y * r.z; }

//@ int16_float
float3 f(int16_t3 a, float b) { return a * b + a / (int16_t)2; }

//@ half_from_uint
half2 f(uint a) { return half2(a & 15, a >> 2) * 0.25; }

//@ min16_mix
min16float3 f(min16float3 a, min16int b) { return a * b; }

//@ vector_matrix_types
float3 f(vector<float, 3> a, matrix<float, 3, 3> m) { vector<float, 3> b = mul(m, a); return b + a; }

//@ div_by_own
float4 f(float4 a) { a /= a.w + 10; a.xyz /= a.w + 10; a -= a.x; return a; }

//@ ternary_nested_lit
float f(float a, float b) { return a > b ? a > 0 ? 1 : 2 : b > 0 ? 3.5 : 4; }

//@ switch_blocks
float f(int n) { float r = 1; switch (n & 3) { case 0: { r = 2; break; } case 1: case 2: r *= 3; break; default: { int q = n; r += q; } } return r; }

//@ round_swz
float3 f(float3 a) { return round(a.xyz * 10) / 10 + floor(a.zyx) + ceil(a.x) + trunc(a.yyy); }

//@ fract_int
float f(float x) { int i = floor(x); float f0 = x - i; return f0 * f0 * (3 - 2 * f0) + i; }

//@ cell_float2
float2 f(float2 p) { int2 i = floor(p); float2 q = p - i; return q * q * (3 - 2 * q) + i; }

//@ int2_plus_half
float2 f(int2 p, int2 s) { return (p + 0.5) / s; }

//@ uint2_ndc
float2 f(uint2 p, uint2 s) { return (p + 0.5) / (s + 1) * 2 - 1; }

//@ select_parity
float2 f(uint2 p) { return select(p % 2 == 0, float2(1, 2), float2(3, 4)); }

//@ dbl_mix
double f(double a, float b) { return a * b; }
double f2(double a, float b) { double c = a + b; c = c * b - a / b; return c; }

//@ dbl_chain
double f(double a, float b, int c) { return a * a * b + c * a - b * 0.5 + a * 0.1; }

//@ dbl_cast
double f(double a, float b) { return double(a * b) + (double)(b * a) * 3; }

//@ dbl_third
double f(float b) { double a = 1.0; a = a / 3; return a * b; }

//@ dbl_literal
double f(double a) { return 2.0 * a - 1 + a / 3.0; }

//@ dbl_cmp
bool f(double a, float b) { return a * b < b * a + 1 && a != b || a > 0; }

//@ dbl_ternary
double f(bool c, double a, float b) { return (c ? a : double(b)) + (c ? a : 1.0) + (c ? double(b) : a * 2.0) + (c ? a * 3.0 : a) + (c ? a * b : 1.0) + (c ? a * b : 0); }

//@ dbl_compound
double f(double a, float b, int i) { a += b; a *= 2; a -= 0.1; a /= b + 7; a += i; a = -a; ++a; a--; return a; }

//@ dbl_float_compound
float f(double a, float b) { b += a; b *= (float)a; b = b - a * 0.5; return b; }

//@ dbl_conv
float f(double a) { float b = a; int i = (int)a; uint u = (uint)abs(a); return b + i + u; }
float3 g(double a) { float3 v = a; return v + (float)a; }

//@ dbl_bool
bool f(double a) { bool b = a; return b && a || !a; }
int g(double a) { if (a) return 1; return a > 1 ? 2 : 3; }

//@ dbl_vec_ctor
double3 f(double a, float b, int c) { return double3(a, b, c) + double3(a, a, a) * b; }
float3 g(double a, float b) { return float3(a, b, a * b); }

//@ dbl_vec_ops
double3 f(double3 v, double s) { return v * s + s / (v + 9) - s; }
double2 g(double2 v, double s) { v *= s; v += s; v.x = s; v.y -= s; return v; }

//@ dbl_fvec_ops
double3 f(float3 v, double s) { return v * s + s; }
float3 g(float3 v, double s) { v *= s; v -= s; v.x = s; return v; }

//@ dbl_comp
double f(double3 v, float s) { return v.x * v.y * s + v.z * s; }
double g(double2 v, double s) { double a = v.x; a += v.y; return a * s + v.y / s; }

//@ dbl_dot
double f(double3 a, double3 b, float s) { return dot(a, b) * s; }
double g(double3 a, double s) { return dot(a, a) / s + dot(a, s); }

//@ dbl_funcs
double f(double a, double b) { return abs(a) + min(a, b) + max(a, 0) + clamp(a, -1, 1) + max(b, 0.5); }
double g(double a, float b) { return max(a, b) + min(b, a) + abs(a * b) * 0.1; }

//@ dbl_mad
double f(double a, double b, double c) { return mad(a, b, c) + fma(a, b, c); }

//@ dbl_sign_sat
double f(double a) { return saturate(a) + sign(a); }

//@ dbl_array
double f(double a[3], int i) { a[i] *= 0.1; a[i + 1] += a[i]; return a[0] + a[1] + a[2]; }

//@ dbl_struct
struct S { double a; float b; double3 c; };
S f(S s) { s.a *= s.b; s.c *= s.a; s.c.y += s.b; return s; }

//@ dbl_inout
void g(inout double a, out double b, float k) { a *= k; b = a + 0.1; }
double2 f(double a, float k) { double b; g(a, b, k); return double2(a, b); }
double2 h(double2 v, float k) { g(v.x, v.y, k); return v; }

//@ dbl_static
static const double K = 0.1; static const double T[2] = { 0.3, 2 };
double f(float a, int i) { return a * K + T[i & 1] * a; }

//@ dbl_horner
double f(double x) { double r = 0; for (int i = 0; i < 8; ++i) r = r * x + 1.0 / (1 << i); return r; }

//@ dbl_default
double g(double a, double b = 0.1) { return a * b; }
double f(float a) { return g(a) + g(a, a) + g(2); }

//@ dbl_overload
double g(double a) { return a * 0.1; } float g(float a) { return a * 2; }
double f(double a, float b) { return g(a) + g(b) + g(a * b); }

//@ dbl_int
double f(int a, uint b, double c) { return a * c + b / c + a + (a - 7) * c; }

//@ dbl_swz
double3 f(double a) { return a.xxx * a.x + a.xx.xyx; }

//@ dbl_mat
double3 f(double3x3 m, double3 v, double s) { m *= s; return mul(m, v) * s; }
double g(double2x2 m, float s) { return m._m00 * s + m[1][0] * s + m._m11 * m._m01 * s; }

//@ dbl_loop
double f(double a) { for (double t = 0; t < 1; t += 0.25) a += t * a; return a; }

//@ dbl_asuint
uint2 f(double a) { uint l, h; asuint(a, l, h); return uint2(l, h); }
double g(double a) { uint l, h; asuint(a, l, h); return asdouble(l, h) * 2; }

//@ dbl_neg_nested
double f(double a, float b) { return -(a - -b) * -a + (+a); }

//@ dbl_tpl
template <typename T> T sq(T a) { return a * a; }
double f(double a, float b) { return sq(a) + sq<double>(b); }

//@ dbl_member_fn
struct A { double s; double add(double x) { s += x; return s; } };
double f(double x, float y) { A a; a.s = x; double p = a.add(y); return p * a.add(x * y); }

//@ dbl_int64
double f(int64_t a, double b) { return a * b + (double)a; }

//@ shader_sdf_scene
float box(float3 p, float3 b) { float3 q = abs(p) - b; return length(max(q, 0)) + min(max(q.x, max(q.y, q.z)), 0); }
float torus(float3 p, float2 t) { return length(float2(length(p.xz) - t.x, p.y)) - t.y; }
float blend(float a, float b, float k) { float h = saturate(.5 + .5 * (b - a) / k); return lerp(b, a, h) - k * h * (1 - h); }
float2 scene(float3 p) {
    float2 r = float2(box(p, float3(.5, .25, 1)), 1);
    float t = torus(p - float3(1, 0, 0), float2(1, .2));
    if (t < r.x) r = float2(t, 2);
    r.x = blend(r.x, length(p) - .7, .3);
    return r;
}
float3 grad(float3 p) {
    const float2 e = float2(.01, 0);
    return float3(scene(p + e.xyy).x - scene(p - e.xyy).x, scene(p + e.yxy).x - scene(p - e.yxy).x, scene(p + e.yyx).x - scene(p - e.yyx).x);
}

//@ shader_march
float map(float3 p) { p.xz = abs(p.xz) - .5; return min(length(p) - .4, p.y + 1); }
float4 march(float3 ro, float2 uv) {
    float3 rd = normalize(float3(uv, 1.5));
    float t = 0; int i;
    [loop] for (i = 0; i < 24; ++i) { float d = map(ro + rd * t); if (d < 1e-3 || t > 20) break; t += d * .5; }
    return float4(ro + t * rd, i < 24 ? 1 : 0);
}

//@ shader_hsv
float3 rgb2hsv(float3 c) {
    c = saturate(abs(c));
    float mx = max(c.r, max(c.g, c.b)), mn = min(c.r, min(c.g, c.b)), d = mx - mn;
    float h = 0;
    if (d > 0) {
        if (mx == c.r) h = (c.g - c.b) / d + (c.g < c.b ? 6 : 0);
        else if (mx == c.g) h = (c.b - c.r) / d + 2;
        else h = (c.r - c.g) / d + 4;
    }
    return float3(h / 6, mx > 0 ? d / mx : 0, mx);
}
float3 hsv2rgb(float3 c) { float3 k = saturate(abs(fmod(c.x * 6 + float3(0, 4, 2) + 24, 6) - 3) - 1); return c.z * lerp(1, k, c.y); }

//@ shader_ycocg
float3 to_y(float3 c) { return float3(dot(c, float3(1, 2, 1) / 4), dot(c, float3(.5, 0, -.5)), dot(c, float3(-1, 2, -1) * .25)); }
float3 from_y(float3 c) { float t = c.x - c.z; return float3(t + c.y, c.x + c.z, t - c.y); }
float3 trip(float3 c) { return from_y(to_y(c)); }

//@ shader_cbrt_lab
float cbrt_(float x) { return sign(x) * pow(abs(x), 1.0 / 3.0); }
float3 lab(float3 c) {
    static const float3x3 A = { .41, .54, .05, .21, .68, .11, .09, .28, .63 };
    float3 l = mul(A, c);
    [unroll] for (int i = 0; i < 3; i++) l[i] = cbrt_(l[i]);
    return mul(float3x3(.2, .8, 0, 2, -2.4, .4, 0, .8, -.8), l);
}

//@ shader_palette
#define TAU 6.2831853
float3 pal(float t) { return .5 + .5 * cos(TAU * (t * float3(1, .7, .4) + float3(0, .15, .2))); }

//@ shader_int_noise
uint h1(uint n) { n = (n << 13U) ^ n; return n * (n * n * 15731U + 789221U) + 1376312589U; }
float value(int2 p) { return float(h1(p.x + p.y * 57) & 0x7fffffffU) / float(0x7fffffff); }
float noise2(float2 x) {
    int2 i = floor(x); float2 f = frac(x);
    f = f * f * (3.0 - 2.0 * f);
    return lerp(lerp(value(i), value(i + int2(1, 0)), f.x), lerp(value(i + int2(0, 1)), value(i + 1), f.x), f.y);
}
float fbm(float2 p) { float s = 0, a = .5; for (int i = 0; i < 4; i++, a *= .5, p = mul(float2x2(.8, .6, -.6, .8), p) * 2.) s += a * noise2(p); return s; }

//@ shader_voronoi
float2 cell(int2 c) { uint n = (uint)c.x * 374761393u + (uint)c.y * 668265263u; n = (n ^ (n >> 13)) * 1274126177u; return float2(n & 0xffff, n >> 16) / 65535.; }
float voro(float2 x) {
    int2 n = (int2)floor(x); float2 f = x - n; float m = 8;
    for (int j = -1; j <= 1; j++) for (int i = -1; i <= 1; i++) { int2 g = int2(i, j); float2 r = g + cell(n + g) - f; m = min(m, dot(r, r)); }
    return sqrt(m);
}

//@ shader_bayer
float bayer(uint2 p) { static const uint M[4][4] = { { 0, 8, 2, 10 }, { 12, 4, 14, 6 }, { 3, 11, 1, 9 }, { 15, 7, 13, 5 } }; p &= 3; return (M[p.y][p.x] + .5) / 16; }
uint bayer_bits(uint2 p) { uint v = 0; for (uint i = 0; i < 3; ++i) { uint2 b = (p >> i) & 1; v |= ((b.x ^ b.y) << (2 * (2 - i) + 1)) | (b.y << (2 * (2 - i))); } return v; }

//@ shader_literals
float lits(float x) { return 1.*x + .5 + 1.e1 + 5e-1f + 1E+1 + 0x10 + 010 + 3U + 2l + +x - -x - +-x; }
uint ulits(uint x) { return x + 0xFFFFFFFF + 0xffu + (~0u >> 28) + (-1u & 7) + 4294967295u; }
int ilits(int x) { return - -x + ~x + !x + -(-3) + (x, 4) + 'a'; }

//@ shader_init_flat
float4 flat(float2 a, float b) { float4 r = { a, b, 1 }; float2 q[2] = { float2(a.x, b), a.yx }; float2x2 m = { a, b, 2 }; return r + float4(q[0], q[1]) + float4(m[0], m[1]); }

//@ shader_init_struct
struct P { float3 a; float b; int2 c; };
P mk(float3 a, int k) { P p = { a.zyx, a.x, { k, 7 } }; return p; }
float use(float3 a, int k) { P q[2] = { mk(a, k), mk(a * 2, k + 1) }; return dot(q[1].a, q[0].a) + q[1].b * q[1].c.x + q[0].c.y; }

//@ shader_casts
float3 c1(float4x4 m, float4 v) { return (float3)mul(m, v) + mul((float3x3)m, (float3)v) + (float3)m[2]; }
int2 c2(float4 v) { return (int2)v.zw + (int2)(v.x * 3) + int2(v.xy) * (int)v.z; }
float c3(float3 v) { return (float)v + (float)(int)v.y + (int)(uint)abs(v.z) + (bool)v.x; }
float2x3 c4(float4x4 m) { float2x3 r = (float2x3)m; float2x3 o = (float2x3)1; r[1] = o[0] + r[0]; return r; }

//@ shader_chain_side
float3 s1(float3 a, float3 b) { float3 c, d; c = d = a + b; c.xy = d.yz = b.zx; return c * d; }
int s2(int a) { int b = a++ * 2; int c = --b; c += b -= a; return a + b * 3 + c * 5; }
float s3(float a) { float b; float c = (b = a * 2) + b; return c; }
int s4(int i) { int a[4] = { 1, 2, 3, 4 }; int k = abs(i) % 3; a[k++] = 9; a[k] += a[k - 1]; return a[0] + a[1] * 10 + a[2] * 100 + a[3] * 1000; }
float2 s5(float2 v) { v.x += v.y *= 2; v.yx *= v; (v += 1).x; return v; }

//@ shader_golf
float4 g1(float2 u) { float4 o = 0; float i = 0; for (; i++ < 5.; o += (cos(i + u.x + float4(0, 1, 2, 3)) + 1.) / i); return o / 5.; }
float4 g2(float2 u, float t) { float2 p = (u + u - float2(3, 2)) / 2.; float d = length(p), l = 0; float i; for (; l < 3; l++) { i = l * .4; p = frac(p * 1.5) - .5; d += abs(sin(length(p) * exp(-i) * 4. + t)) * .1; } return d * float4(p, i = 2, i); }

//@ shader_bool_vec_sel
float4 bs(float4 a, float4 b) { bool4 k = a > b; return k * a + !k * b - (a == b) + (k.xyzw != k.wzyx) * 2; }
float cnt(float4 a) { return dot(a > 0, 1) + dot(float4(a < 1), a); }
int cnti(int3 a) { return (a.x > 0) + (a.y > 0) * 2 + (a.z > 0) * 4 << 1; }

//@ shader_mat_diag
float tr(float4x4 m) { return m._m00 + m._11 + dot(float3(m._m11, m._22, m[3][3]), 1); }
float4x4 look(float3 e, float3 f) { f = normalize(f); float3 r = normalize(cross(float3(0, 1, .1), f)), u = cross(f, r); return transpose(float4x4(float4(r, -dot(r, e)), float4(u, -dot(u, e)), float4(f, -dot(f, e)), 0, 0, 0, 1)); }

//@ shader_mat_param_ops
float3x3 skew(float3 v) { return float3x3(0, -v.z, v.y, v.z, 0, -v.x, -v.y, v.x, 0); }
float3x3 rodr(float3 k, float a) { float3x3 K = skew(normalize(k)), I = { 1, 0, 0, 0, 1, 0, 0, 0, 1 }; return I + sin(a) * K + (1 - cos(a)) * mul(K, K); }

//@ shader_stack
struct Stack { int d[8]; int n; void push(int v) { d[n++] = v; } int pop() { return d[--n]; } bool any_left() { return n > 0; } };
int walk(int a) { Stack s; s.n = 0; s.push(a); int r = 0; while (s.any_left()) { int v = s.pop(); r += v; if (r < 40 && s.n < 6 && abs(v) > 1) { s.push(v / 2); s.push(v - v / 2); } } return r; }

//@ shader_ray_struct
struct Ray { float3 o, d; float3 at(float t) { return o + d * t; } };
struct Hit { float t; float3 n; bool ok; };
Hit sph(Ray r, float4 s) { Hit h = (Hit)0; float3 oc = r.o - s.xyz; float b = dot(oc, r.d), c = dot(oc, oc) - s.w * s.w, k = b * b - c; if (k >= 0) { h.t = -b - sqrt(k); h.ok = h.t > 0; h.n = (r.at(h.t) - s.xyz) / s.w; } return h; }
float4 shade(float3 o, float2 uv) { Ray r = { o, normalize(float3(uv, 1)) }; Hit h = sph(r, float4(0, 0, 4, 5)); return h.ok ? float4(h.n * .5 + .5, h.t) : 0; }

//@ shader_bit_reverse
uint rev(uint b) { b = b << 16 | b >> 16; b = (b & 0x00FF00FFu) << 8 | (b & 0xFF00FF00u) >> 8; b = (b & 0x0F0F0F0Fu) << 4 | (b & 0xF0F0F0F0u) >> 4; b = (b & 0x33333333u) << 2 | (b & 0xCCCCCCCCu) >> 2; return (b & 0x55555555u) << 1 | (b & 0xAAAAAAAAu) >> 1; }
float2 ham(uint i, uint n) { n = (n & 63) + 1; return float2(float(i % n) / float(n), float(rev(i)) * 2.3283064365386963e-10); }

//@ shader_half_pack
float2 hu(uint u) { return f16tof32(uint2(u & 0x7bff, u >> 16 & 0x3bff)); }

//@ shader_mixed_minmax
float mm1(float x, int i, uint u) { return max(x, i) + min(u & 15, x) + clamp(x, 0, i & 3) + max(i & 7, u & 7); }
float3 mm2(float3 v, int i) { return max(v, i) + min(0, v) + clamp(v, -1, 1.5) + pow(abs(v), 2) + lerp(v, 0, .5) + smoothstep(0, 1, v) + step(0, v); }
int3 mm3(int3 a, uint3 b) { return max(a, 0) + min(a, 5) + clamp(a, -2, 2) + (int3)min(b, 3u) + abs(a) * sign(a); }

//@ shader_scope
static int g_count = 3;
int gc(int a) { int g_count = a; { int g_count = 5; a += g_count; } for (int g = 0; g < 2; g++) a += g_count; return a + g_count; }

//@ shader_uv_ops
float2 rotuv(float2 uv, float a) { float s, c; sincos(a, s, c); return mul(uv - .5, float2x2(c, -s, s, c)) + .5; }
float4 st(float2 uv, float4 m) { return float4(uv * m.xy + m.zw, uv.yx * float2(1, -1) + float2(0, 1)); }

//@ shader_smooth_ops
float mx2(float2 v) { return max(v.x, v.y); }
float mx3(float3 v) { return max(mx2(v.xy), v.z); }
float mx4(float4 v) { return max(mx2(v.xy), mx2(v.zw)); }
float3 heat(float t) { t = saturate(t); return saturate(float3(1.5 - abs(4 * t - 3), 1.5 - abs(4 * t - 2), 1.5 - abs(4 * t - 1))); }

//@ shader_quat_basis
float3 rotq(float4 q, float3 v) { return v + 2 * cross(q.xyz, cross(q.xyz, v) + q.w * v); }
float4 qmul(float4 a, float4 b) { return float4(a.w * b.xyz + b.w * a.xyz + cross(a.xyz, b.xyz), a.w * b.w - dot(a.xyz, b.xyz)); }
float4 qconj(float4 q) { return q * float2(-1, 1).xxxy; }
float3x3 qmat(float4 q) { float3 x = rotq(q, float3(1, 0, 0)), y = rotq(q, float3(0, 1, 0)); return float3x3(x, y, cross(x, y)); }

//@ shader_nested_index
float ni(float4 v, int i) { int k[4] = { 3, 1, 0, 2 }; float a[4] = { v.x, v.y, v.z, v.w }; return a[k[i & 3]] + v[k[k[i & 3]]]; }

//@ shader_while_assign
int wa(uint n) { int c = 0; uint m = n & 0xffff; while (m) { m &= m - 1; c++; } do c--; while (c > 5); return c; }
int gcd(int a, int b) { a = abs(a); b = abs(b); while (b) { int t = a % b; a = b; b = t; } return a; }

//@ shader_vec_cond
float vc(float3 v) { if (any(v > 2)) return 1; if (all(abs(v) < 1)) return 2; if (!any(v)) return 3; return all(v.xy) ? 4 : 5; }

//@ shader_multi_ret
void mr(float3 v, out float a, out float2 b, out int c) { a = v.x, b = v.yz; c = int(v.z); b.x += a; a = c * b.y; }

//@ shader_int_vec_ops
int3 iv1(int3 a, int k) { return (a << 1) + (a >> 1) - (a & k) + (a | 3) ^ a.zxy; }
int3 iv2(int3 a) { a.x++; a.yz -= 1; a.zy <<= 1; a.x |= a.y; a %= 7; a /= 2; return -a; }
uint2 iv3(uint2 a, int s) { a ^= a.yx >> 3; a += s; a <<= uint2(1, 2); a >>= s & 3; return a / 3 % 1000; }

//@ shader_half_struct
struct H { half3 n; half r; };
float4 hs(float3 n, float r) { H h; h.n = (half3)n; h.r = r; h.n *= h.r; h.n.x += 1; h.r = dot(h.n, h.n); return float4(h.n, h.r); }

//@ shader_arr_struct_mat
struct Bone { float3x4 m; float w; };
float3 sk(float3 p, float3x4 a, float w) { Bone b[2]; b[0].m = a; b[0].w = w; b[1].m = a * 2; b[1].w = 1 - w; float3 r = 0; for (uint i = 0; i < 2; i++) r += mul(b[i].m, float4(p, 1)) * b[i].w; b[0].m[1][2] = 5; return r + b[0].m[1].xyz + b[1].m[2].w; }

//@ shader_ref_kind
float rk(float3 a) { float3 v[3] = { a, a.yzx, a.zxy }; float s = 0; for (int i = 0; i < 3; i++) { float3 t = v[i]; v[(i + 1) % 3] += t; s += t[i] * v[i].x; v[i].zx = t.xy; } return s + v[0].z - v[2].x; }

//@ shader_logic_mix
bool lm(int a, float b, bool c) { return a && b > 0 || !c && a != 3 && !(a & 1); }
int lm2(int a, int b) { return a > b ? a < 0 ? -a : a : b == 0 ? 7 : b; }
int lm3(int a, int b) { return (a > b) == (b > 0) ? a & b | 1 : a ^ b & 6; }

//@ shader_fmod_trunc
float2 ft(float2 v) { float2 w; return fmod(v, 1) + trunc(v) - frac(v) + v % 2 + (v - floor(v / 2) * 2) + modf(v, w); }

//@ shader_ldexp
float lx(float a, int b) { return ldexp(a, b & 7) + exp2(b & 3) + log2(abs(a) + 1) + log10(abs(a) + 1) + rcp(abs(a) + 1); }

//@ order_rng_args
float rnd(inout uint s) { s = s * 1664525u + 1013904223u; return (s >> 8) / 16777216.0; }
float3 r3(uint s) { return float3(rnd(s), rnd(s), rnd(s)); }
float2 r2(uint s) { float2 u = float2(rnd(s), rnd(s)); return u; }
float3x3 rmm(uint s) { return float3x3(rnd(s), rnd(s), rnd(s), rnd(s), rnd(s), rnd(s), rnd(s), rnd(s), rnd(s)); }
float3 rl(uint s) { float3 v = { rnd(s), rnd(s), rnd(s) }; return v; }

//@ order_assign_order
int ord(int i) { int a[4] = { 1, 2, 3, 4 }; i = 0; a[i++] = i; a[i] = i++ + a[i]; return a[0] + 10 * a[1] + 100 * a[2] + 1000 * a[3] + 10000 * i; }
float3 ord2(float3 v) { int i = 0; v[i++] = v[i]; v[i] += v[++i]; return v + i; }

//@ order_compound_alias
float bump(inout float3 v) { v = v.yzx + 1; return v.x; }
float3 ca1(float3 v) { v *= bump(v); return v; }
float3 ca2(float3 v) { v.x += bump(v); return v; }
float3 ca3(float3 v) { v.yz -= bump(v); return v; }
float ca4(float s) { s += (s = 3) * s; return s; }

//@ order_ternary_alias
float bump(inout float3 v) { v = v.yzx + 1; return v.x; }
float ta1(float3 v) { float r = v.x > 0 ? v.y : bump(v); return r + v.x; }
float ta2(float3 v) { return (v.x > 0 ? bump(v) : v.z) * v.x; }

//@ order_alias_args
float bump(inout float3 v) { v = v.yzx + 1; return v.x; }
float3 aa2(float3 v) { return float3(v.x, bump(v), v.x); }

//@ order_struct_arg_order
struct S { float a; float3 b; };
float nx(inout float s) { s = s * .5 + 1; return s; }
S mk(float s) { S r; r.a = nx(s); r.b = nx(s); return r; }

//@ order_logic_side
bool nxb(inout int s) { s++; return s > 2; }
int ls(int s) { bool k = nxb(s) & nxb(s); k = k | nxb(s); return k ? s : -s; }
int ls2(int3 s) { bool3 k = bool3(nxb(s.x), nxb(s.y), nxb(s.x)); return dot(s, k); }

//@ dblfn_comps
double f1(double3 v, float s) { return max(v.x, v.y) * s; }
double f2(double3 v, float s) { return min(v.x, v.y) * s + clamp(v.x, v.y, v.z + 9) / (s * s + 1); }
double f3(double3 v, float s) { return abs(v.x) * s - rcp(v.y) * s + saturate(v.z) * s; }
double f4(double3 v, float s) { return mad(v.x, v.y, v.z) * s + fma(v.x, v.y, v.z) * s; }
double f5(double3 v, float s, bool b) { return select(b, v.x, v.y) * s + max(v.x, 0.5) * s; }
double f6(double3 v, float s) { return max(v[0], v[1]) * s + max(v[2], s) * s; }
double f7(double3 v, float s) { return mul(v, v) * s; }
double f8(double2x2 m, float s) { return max(m._11, m._12) * s + abs(m._21) * s + max(m._22, s); }

//@ dblfn_values
double f1(double d, float s) { return abs(d * s) * s; }
double f2(double d, float s) { return max(d * s, 1.0) * s + min(d * s, s) * s; }
double f3(double d, float s) { return clamp(d * s, -1.0, 2.0) * s + saturate(d * s) * s; }
double f4(double d, float s) { return mad(d * s, d, s) * s + fma(d * s, d, d) * s + fma(d, d, d) * s; }
double f5(double d, float s) { return max(abs(d + s), abs(d - s)) * s + rcp(d * d + 1) * s; }
float f6(double d, float s) { return sqrt(d * d) * s + step(d * s, 1) + sign(d * s) + lerp(d * d, d, s) + floor(d * s); }
double f7(double3 v, float s) { return abs(v.x * v.y) * s + max(v.x + v.y, v.z * s) * s; }

//@ dblfn_const
static const double3 K = { 0.1L, 0.7L, 1.3L };
double f1(float s) { return max(K.x, K.y) * s + abs(K.z) * s; }
double f2(const double3 v, float s) { return max(v.x, v.y) * s + clamp(v.x, v.y, v.z) * s; }

//@ dblfn_ternary
double f1(double3 v, float s, bool c) { double r = c ? max(v.x, v.y) : 1.0; return r * s; }
double f2(double3 v, float s, bool c) { double r = c ? abs(v.x) : max(v.y, v.z); return r * s; }
double f3(double3 v, float s, bool c) { double r = max(v.x, v.y); if (c) r = min(v.x, 1.0); r += abs(v.z); return r * s; }
float f4(double3 v, float s) { float f = max(v.x, v.y); f += abs(v.z); int i = (int)max(v.x, v.y); return f * s + i; }
double3 f5(double3 v, float s) { return v * max(v.x, v.y) + double3(abs(v.x), max(v.y, v.z), s) * abs(v.z); }
bool f6(double3 v, float s) { return max(v.x, v.y) > s || abs(v.z) < 1.0; }

//@ misc_struct_cast
struct S { float a; float3 b; int c; };
float zc0(float k) { S s = (S)0; return s.a + dot(s.b, 1) + s.c + k; }

//@ misc_round_half
float rh2(float3 v) { float f = floor(v.x) + .5; return round(f) + round(f * 1.0) * 10; }
float rh5(int3 i) { return round(i.x * .5) + round(i.y / 2.0) * 100 + round(i.z * 0.5f) * 10000; }

//@ misc_int_literals
uint il1(uint u) { return u + 3000000000 + 0x80000000 + (u / 3000000000); }
int il2(int i) { return (i + 0x7fffffff) ^ 0x80000000; }
float il3(int i) { return i / 2 * 2.0 + 7 / 2 + 7 / 2. + -7 / 2 + -7 % 3 + 1 / 3 * i; }
int il6(int i) { return i < 0 ? -2147483647 - 1 : 2147483647; }

//@ misc_int16_steps
int s1(int16_t a, int16_t b) { a = (int16_t)(a * 9000); b = (int16_t)(b * 7000); int16_t c = a + b; return c / 2; }
int s5(int16_t2 a) { a *= 9000; return (a.x + a.y) / 2; }

//@ misc_int_args
float ia1(int i, uint u) { u &= 7; return sqrt(u) + pow(2, u) + exp2(i & 3) + log2(u + 1) + sqrt(2) + pow(2, 3) + exp2(3) + log2(8); }
float ia2(int i, uint u) { return max(i, 2.5) + min(1, 0.5) + abs(-3) + clamp(i, 0, 2.5) + lerp(1, 3, 0.25) + step(1, i) + fmod(7, 4) + frac(2.75) + sign(-2.5); }
float ia3(int i) { return floor(i / 2) + floor(i / 2.0) + ceil(i * .3) + trunc(-2.5) + atan2(1, 2) + ldexp(1, 3) + saturate(3) + rcp(4) + degrees(1) + radians(90) + distance(1.0, 3.0) + length(-3.0) + smoothstep(0, 4, 1); }
uint ia4(int i, uint u) { return max(i, u) + min(u, 5) + clamp(u, 1, 9) + abs(i); }

//@ misc_index_rvalue
float ir1(float4 v, int i) { i &= 1; return v.zyx[1] + (v * 2)[i] + v.wz[i] * 3 + (v.xy + v.zw)[1] + (-v)[2]; }
float ir2(float3x3 m, float3 v) { return transpose(m)[0].yzx[1] + mul(m, v)[2] + (m * 2)[1][0] + (m + m)[2].zx.y + m[1].zyx[0] + m[2].xz.x; }

//@ misc_cond_assign
float ca1(float a, float b) { float r; if ((r = a - b) > 0) r *= 2; while ((a -= 1.0) > 0.0) r += a; return r; }
int ca2(int a) { int n = 0; for (int b; (b = a) > 0 && n < 9; a >>= 1) n += b & 1; return n; }
float3 ca3(float3 v) { float3 r = 0; for (float3 p = 0; p.x < 3; p += 1) r += p * v; return r; }

//@ misc_overload_builtin2
float pow(float a) { return a * a; }
float3 saturate(float3 v, float k) { return clamp(v, 0, k); }
float ob3(float a) { a = abs(a); return pow(a) + pow(a, 3); }
float3 ob4(float3 v) { return saturate(v, 2) + saturate(v) + saturate(v.x); }

//@ misc_c_names
float gamma(float x) { return x * x; }
float3 hypot(float3 a, float b) { return sqrt(a * a + b * b); }
float exp10(float x) { return exp2(x * 3); }
float y1(float x) { return x + 1; }
float remainder(float a, float b) { return a - b * floor(a / b); }
float cn(float3 v) { float index = 2, time = 3, read = 1, j0 = 4, abs_ = 1; return gamma(v.x) + hypot(v, 2).y + exp10(v.y * .1) + y1(v.z) + remainder(v.x, 2) + index * time * read * j0; }

//@ misc_const_params
float cp1(const float3 v, const float3x3 m, const int3 i) { return v.x * m._12 + m[1][2] * v.zy.x + i.x * v.y + m[2].x + dot(v.xy, v.yz) + abs(i.y) + max(i.z, i.x) + max(v.x, v.y) + -v.z + i[1] * v[2]; }
int cp2(const uint2 u, const int2 i, const bool2 b) { return u.x - i.x + (u.y >> 3) + b.x * 5 + (b.y ? i.y : u.y) + max(u.x, 3) + ~i.x + !b.x; }

//@ misc_bitfield_struct
struct B { uint a : 4; uint b : 12; uint c : 16; };
uint bf(uint x) { B v; v.a = x; v.b = x >> 3; v.c = x * 7; v.a += 3; return v.a + v.b * 16 + v.c * 65536; }

//@ misc_bool_math
int bm1(bool a, bool b) { return a + b + a * 2 - b + (a == b) + -a + ~(int)b; }
float bm2(bool3 a, float s) { return a.x * s + a.y / 2.0 + (a.z ? s : -s) + dot(a, 1) + a.x / 2; }
bool3 bm3(bool3 a, bool3 b) { a.x = b.y + b.z; a.yz = b.xy * 2; return a; }
float3 bm4(bool3 a, float3 v) { v += a; v.xy *= a.yz; v[2] -= a.x; return v; }

//@ misc_uint_float_conv
uint uf1(float3 v) { return (uint)abs(v.x * 1e9) + uint(v.y > 0 ? v.y : 0) + (uint)(int)v.z; }
float uf2(uint u, int i) { return u + (float)i + u / 2 + u * .5 + (float)(u * 16777619u) * 1e-6 + (i - u) * 1e-6; }

//@ val_hash
float h2(float2 p) { return frac(p.x * 43758.5453); }
float h4(float s) { return frac(s * 43758.5453); }
float h5(float2 p) { return frac((p.x * 12.9898 + p.y * 78.233) * 43758.5453); }
float h6(float2 p) { float n = p.x + p.y * 57.0; return frac(n * 1e4) + frac(floor(p.x) * 0.1031 * 1e5); }
float h7(float2 p) { return frac(length(p) * 1e5) + frac(max(p.x, p.y) * 1e5) + frac(sqrt(p.x * p.x) * 1e5); }
float h8(float3x3 m) { return frac(m._12 * 43758.5453) + frac(determinant(m) * 10.1); }

//@ val_cond
float c1(float3 v, float s, bool c) { return c ? v.x * 2.0 : 0; }
float c2(float3 v, float s, bool c) { return c ? v.x * 2.0f : 0.0f; }
float c3(float3 v, float s, bool c) { return (c ? -v.x : v.x) + (c ? v.x : -v.x) + (c ? v.x * v.y : v.z); }
float c4(float3 v, float s, bool c) { return (c ? v.x * v.y : s) + (c ? s : v.x * v.y) + (c ? v.x * 0.5 : v.x * v.y); }
float c5(float3 v, float s, bool c) { return (c ? s * 2.0 : 0.0f) + (c ? 1.0f : s * v.x) + (c ? sin(v.x) : 1.0) + (c ? 0 : max(v.x, v.y)); }
float c6(float3 v, float s, bool c) { return (c ? floor(s) : s) + (c ? floor(v.x) : 1.0) + (c ? floor(s) : ceil(v.y)) + (c ? floor(v.x) : v.x) + (c ? round(s) : 0.0f); }
float c7(float3 v, float s, bool c) { return (c ? floor(s) : s * 2.0) + (c ? frac(v.x) : floor(v.y)) + (c ? dot(v, v) : v.x * 0.1) + (c ? length(v) : 0.0f); }

//@ val_int
int i1(float3 v, float s) { int i = floor(s); int j = floor(v.x * 8.0) + 1; int k = clamp(floor(v.y * 4.0), 0, 3); return i + j * 10 + k * 100; }
int i2(float3 v, float s) { int i = min(floor(s), 7); int j = floor(v.x) + floor(v.y) * 8; int k = -ceil(s); int l = trunc(v.z) * 0.5; return i + j + k + l; }
uint i3(float3 v, float s) { uint a = abs(v.x) * 10.0; uint b = max(v.y, 0.0) * 3; uint c = floor(abs(s)); return a + b * 100 + c * 10000; }
int i4(float3 v, float s) { float a[4] = { 1, 2, 3, 4 }; int k = (int)(v.x * 1.5) & 3; return (int)a[k] + (int)max(v.x, v.y) + int(s * v.y) + (int)floor(v.x); }
float i5(int3 i, uint3 u) { return i.x / 2.0 + u.y * 0.25 + i.x / 2 + (i.y + 0.5) / 3.0 + sqrt(u.x) * 0.1 + (float)i.x / u.z; }
int i6(int3 i) { int a = max(i.x, i.y); int b = abs(i.z) + min(i.x, 3); return a + b * clamp(i.x, 0, 5); }

//@ val_cmp
bool q1(float3 v) { v.x = 0.1; return v.x > 0.1 || v.x < 0.1 || v.x != 0.1; }
bool q2(float3 v) { v.y = 0.7; return v.y == 0.7 && v.y >= 0.7 && v.y <= 0.7 && 0.7 == v.y; }
bool3 q3(float3 v, float s) { return bool3(v.x < v.y, v.x > s, s <= v.z); }
int q4(float3 v, int3 i) { return (v.x > 0) + (v.y == 1) * 2 + (i.x == 1) * 4 + (i.y < 2.5) * 8 + (v.x < i.z) * 16 + (v.x > 1.0f) * 32; }

//@ val_types
float t1(half3 h, float3 v) { return h.x * v.x + h.y * 0.1 + v.z / h.z + h.x * h.y; }
half t2(half3 h, float3 v) { half a = v.x * 2.0; half b = max(v.x, v.y); half c = h.x * 0.1; h.x = v.y * 0.3; return a + b + c + h.x; }
double t3(double3 d, float3 v, float s) { return d.x * v.x + d[0] * v.y + v.z * d[1] + d.y * s + v.x * v.y + max(d.x, v.x); }
float t4(bool3 b, float3 v) { return b.x * v.x + b.y * 0.1 + v.z * b.z; }
float3 t5(float3 v) { v.x *= 0.1; v.y = v.y * 0.1 + v.x; v.z += v.x * 43.7 - 1; v.xy = v.x * 0.3; v[0] = v.y * 0.7; return v * (v.x * 0.7) + sin(v.x) * v; }
float t6(float3 v, float3x3 m) { m._11 = v.x * 0.1; m[1][2] = v.y * 0.1; m._21 *= 0.3; return m._11 * 0.7 + m._12 * m._21 + m[1][2] + m[0].x * 0.1 + m._m22 * 3 + abs(m._11); }
float t7(float3 v) { return v.x % 0.25 + (v.y * 2.0) % 1.0 + (-v.z * 0.1) + (v.xxx * 0.1).y + (v.x * 0.1).xxx.y; }

//@ val_user
float g(float a) { return a * 0.1; }
float3 h(float3 a, float b) { return a * b; }
void w(inout float a, float b) { a += b * 0.1; }
float u1(float3 v) { return g(v.x * 0.1) + g(max(v.x, v.y)) + h(v, v.x * 0.3).y + g(floor(v.y)) + h(v.x * 2.0, sin(v.y)).z; }
float u2(float3 v) { float a = v.x * 0.1; w(a, v.y * 0.3); w(a, floor(v.z)); return a; }
template <typename T> T sq(T x) { return x * x; }
float u3(float3 v, float s) { return sq<float>(v.x * 0.1) + sq(s) + sq(s * 0.3) + sq(floor(s) * 0.1); }
float u4(const float3 v, const float s) { return frac(max(v.x, v.y) * 43758.5453) + max(v.x, 0.5) * 0.1 + max(v.x, s) * 0.1 + floor(v.y) * 0.1 + min(s, v.z) * 0.7; }

//@ val_bits
float b1(uint n) { return asfloat((n >> 9) | 0x3f800000) - 1.0; }
float b2(uint n) { n = n * 1664525u + 1013904223u; return n * (1.0 / 4294967296.0) + (n >> 8) * 0.00001 + float(n) * 2.3283064365386963e-10; }
float b3(uint3 n) { return n.x * (1.0 / 4294967295.0) + float(n.y & 0xffff) / 65535.0 + f16tof32(n.z & 0x3fff) * 0.1; }
float b4(float3x3 m, float3 v) { return determinant(m) * 0.1 + mul(v, v) * 0.1 + mul(v, mul(m, v)) * 0.3 + select(v.x > 0, v.y, v.z) * 0.1; }

//@ val_rem
float r2(float3 v) { return (v.y * 2.0) % 1.0; }
float r6(float3 v) { return v.x % v.y; }
float r7(float3 v) { return (v.x * 0.1) % v.y + -v.x % 0.5; }

//@ val_indexed
float vi1(float3 v, float3x3 m) { return fmod(v[0], 0.5) + atan2(v[0], 2.0) + ldexp(v[1], 2.0) + pow(abs(v[0]), 2.0) + max(v[0], 0.5) + clamp(m[1][0], 0.0, 1.0) + min(v[1], m[1][0]) + step(0.5, v[2]); }

//@ app_noise
float2 hash2(float2 p) { p = float2(dot(p, float2(127.1, 311.7)), dot(p, float2(269.5, 183.3))); return -1.0 + 2.0 * frac(p * 0.131); }
float vnoise(float2 p) {
    float2 i = floor(p), f = frac(p);
    float2 u = f * f * (3.0 - 2.0 * f);
    return lerp(lerp(dot(hash2(i), f), dot(hash2(i + float2(1, 0)), f - float2(1, 0)), u.x),
                lerp(dot(hash2(i + float2(0, 1)), f - float2(0, 1)), dot(hash2(i + 1), f - 1), u.x), u.y);
}
float fbm(float2 p) { float a = .5, s = 0; for (int i = 0; i < 4; i++) { s += a * vnoise(p); p = mul(float2x2(1.6, 1.2, -1.2, 1.6), p); a *= .5; } return s; }
float worley(float2 p) {
    float2 n = floor(p), f = p - n; float d = 8;
    for (int y = -1; y <= 1; y++) for (int x = -1; x <= 1; x++) { float2 g = float2(x, y), r = g + .5 * hash2(n + g) - f; d = min(d, dot(r, r)); }
    return sqrt(d);
}

//@ app_bits
uint pcg(uint v) { uint s = v * 747796405u + 2891336453u; uint w = ((s >> ((s >> 28u) + 4u)) ^ s) * 277803737u; return (w >> 22u) ^ w; }
uint3 pcg3d(uint3 v) { v = v * 1664525u + 1013904223u; v.x += v.y * v.z; v.y += v.z * v.x; v.z += v.x * v.y; v ^= v >> 16u; v.x += v.y * v.z; v.y += v.z * v.x; v.z += v.x * v.y; return v; }
float3 rand3(uint3 v) { return float3(pcg3d(v) & 0xffffff) / float(0x1000000); }
float radical(uint b) { b = (b << 16) | (b >> 16); b = ((b & 0x55555555) << 1) | ((b & 0xAAAAAAAA) >> 1); b = ((b & 0x33333333u) << 2u) | ((b & 0xCCCCCCCCu) >> 2u); return float(b) * 2.3283064365386963e-10; }
uint morton(uint2 p) { p &= 0xffff; p = (p ^ (p << 8)) & 0x00ff00ff; p = (p ^ (p << 4)) & 0x0f0f0f0f; p = (p ^ (p << 2)) & 0x33333333; p = (p ^ (p << 1)) & 0x55555555; return p.x | (p.y << 1); }
uint pack8(float4 c) { uint4 u = uint4(saturate(c) * 255 + .5); return u.x | u.y << 8 | u.z << 16 | u.w << 24; }
float4 unpack8(uint p) { return float4((p >> uint4(0, 8, 16, 24)) & 0xff) / 255.0; }
float bayer(uint2 p) { uint x = p.x ^ p.y, y = p.y, r = 0; for (uint i = 0; i < 3; i++) { r |= ((x >> i) & 1) << (5 - 2 * i); r |= ((y >> i) & 1) << (4 - 2 * i); } return (r + .5) / 64; }

//@ app_brdf
static const float PI = 3.14159265;
struct Surf { float3 base; float rough; float metal; };
float pow5(float x) { float y = x * x; return y * y * x; }
float3 fresnel(float3 f0, float c) { return f0 + (1 - f0) * pow5(1 - c); }
float ggx(float nh, float a) { float a2 = a * a; float d = (nh * a2 - nh) * nh + 1; return a2 / max(PI * d * d, 1e-6); }
float vis(float nv, float nl, float a) { float a2 = a * a; float l = nl * sqrt((-nv * a2 + nv) * nv + a2), v = nv * sqrt((-nl * a2 + nl) * nl + a2); return .5 / (l + v + 1e-5); }
float3 shade(Surf s, float3 n, float3 v, float3 l) {
    float3 h = normalize(v + l); float nl = saturate(dot(n, l)), nv = abs(dot(n, v)) + 1e-5, nh = saturate(dot(n, h)), lh = saturate(dot(l, h));
    float a = max(s.rough * s.rough, .002); float3 f0 = lerp(.04, s.base, s.metal); float3 f = fresnel(f0, lh);
    return ((1 - f) * (1 - s.metal) * s.base / PI + ggx(nh, a) * vis(nv, nl, a) * f) * nl;
}
float3 lit(float3 b, float3 n, float3 v, float3 l) { Surf s; s.base = saturate(abs(b)); s.rough = frac(b.x * .37); s.metal = b.y > 0 ? 1 : 0; return shade(s, normalize(n + .01), normalize(v + .02), normalize(l + .03)); }

//@ app_sdf
float box(float3 p, float3 b) { float3 q = abs(p) - b; return length(max(q, 0)) + min(max(q.x, max(q.y, q.z)), 0); }
float torus(float3 p, float2 t) { float2 q = float2(length(p.xz) - t.x, p.y); return length(q) - t.y; }
float smin(float a, float b, float k) { float h = saturate(.5 + .5 * (b - a) / k); return lerp(b, a, h) - k * h * (1 - h); }
float2x2 rot(float a) { float s, c; sincos(a, s, c); return float2x2(c, -s, s, c); }
float map(float3 p) { p.xz = mul(rot(.5), p.xz); return smin(box(p, float3(.5, .4, .3)), torus(p - float3(0, .2, 0), float2(.8, .2)), .1); }
float3 normal(float3 p) { float2 e = float2(.01, 0); return normalize(float3(map(p + e.xyy) - map(p - e.xyy), map(p + e.yxy) - map(p - e.yxy), map(p + e.yyx) - map(p - e.yyx)) + 1e-4); }
float march(float3 o) { float3 d = normalize(float3(0, .1, 1) - o * .1); float t = 0; [loop] for (int i = 0; i < 12; ++i) { float h = map(o + d * t); if (h < .001 || t > 20) break; t += h; } return t; }

//@ app_color
float3 aces(float3 x) { const float a = 2.51, b = .03, c = 2.43, d = .59, e = .14; x = abs(x); return saturate((x * (a * x + b)) / (x * (c * x + d) + e)); }
float3 srgb(float3 c) { c = saturate(c); return select(c <= .0031308, c * 12.92, 1.055 * pow(c, 1 / 2.4) - .055); }
float lin(float c) { return c <= 0.04045 ? c / 12.92 : pow((c + 0.055) / 1.055, 2.4); }
float3 lin3(float3 c) { c = frac(c); return float3(lin(c.r), lin(c.g), lin(c.b)); }
float3 hsv(float3 c) { float4 K = float4(1.0, 2.0 / 3.0, 1.0 / 3.0, 3.0); float3 p = abs(frac(c.xxx + K.xyz) * 6.0 - K.www); return c.z * lerp(K.xxx, saturate(p - K.xxx), saturate(c.y)); }
float3 rgb2hsv(float3 c) { c = frac(c); float mx = max(c.r, max(c.g, c.b)), mn = min(c.r, min(c.g, c.b)), d = mx - mn; float h = 0; if (d > 0) { if (mx == c.r) h = (c.g - c.b) / d; else if (mx == c.g) h = 2 + (c.b - c.r) / d; else h = 4 + (c.r - c.g) / d; } return float3(h * 60, mx > 0 ? d / mx : 0, mx); }
float lum(float3 c) { return dot(c, float3(.2126, .7152, .0722)); }
float3 sat(float3 c, float s) { float l = lum(c); return max(l + (c - l) * s, 0); }

//@ app_matrix
float3x3 axisAngle(float3 v, float a) { v = normalize(v + .01); float s = sin(a), c = cos(a), t = 1 - c; return float3x3(t * v.x * v.x + c, t * v.x * v.y - s * v.z, t * v.x * v.z + s * v.y, t * v.x * v.y + s * v.z, t * v.y * v.y + c, t * v.y * v.z - s * v.x, t * v.x * v.z - s * v.y, t * v.y * v.z + s * v.x, t * v.z * v.z + c); }
float4x4 look(float3 e, float3 at) { float3 z = normalize(at - e + .01), x = normalize(cross(float3(0, 1, 0), z)), y = cross(z, x); return float4x4(float4(x, -dot(x, e)), float4(y, -dot(y, e)), float4(z, -dot(z, e)), 0, 0, 0, 1); }
float4x4 persp(float f, float a) { float4x4 m = (float4x4)0; m._11 = f / max(abs(a), .1); m._22 = f; m._33 = 100 / (100 - .1); m._34 = -.1 * m._33; m._43 = 1; return m; }
float3 quatRot(float4 q, float3 v) { q = normalize(q + .01); float3 t = 2 * cross(q.xyz, v); return v + q.w * t + cross(q.xyz, t); }
float4 quatMul(float4 a, float4 b) { return float4(a.w * b.xyz + b.w * a.xyz + cross(a.xyz, b.xyz), a.w * b.w - dot(a.xyz, b.xyz)); }
float3 tangent(float3 n) { n = normalize(n + .01); float s = n.z >= 0 ? 1 : -1, a = -1 / (s + n.z), b = n.x * n.y * a; return float3(1 + s * n.x * n.x * a, s * b, -s * n.x); }
float3x3 cofactor(float3x3 m) { return float3x3(cross(m[1], m[2]), cross(m[2], m[0]), cross(m[0], m[1])); }

//@ app_sh
struct SH { float4 r, g, b; };
SH project(float3 d, float3 c) { SH s; float4 y = float4(.282095, .488603 * d.yzx); s.r = y * c.r; s.g = y * c.g; s.b = y * c.b; return s; }
float3 evalSH(float3 d, float3 c) { SH s = project(d, c); float4 y = float4(.886227, 1.023328 * d.yzx); return max(float3(dot(s.r, y), dot(s.g, y), dot(s.b, y)), 0); }
float2 oct(float3 n) { n /= abs(n.x) + abs(n.y) + abs(n.z) + 1e-5; return n.z >= 0 ? n.xy : (1 - abs(n.yx)) * select(n.xy >= 0, 1.0, -1.0); }
float3 unoct(float2 f) { f = frac(f) * 2 - 1; float3 n = float3(f, 1 - abs(f.x) - abs(f.y)); float t = saturate(-n.z); n.xy += select(n.xy >= 0, -t, t); return normalize(n); }

//@ app_blur
float gauss(float x, float s) { return exp(-x * x / (2 * s * s)); }
float conv(float4 a, float4 b) { float v[8] = { a.x, a.y, a.z, a.w, b.x, b.y, b.z, b.w }; float s = 0, w = 0; for (int i = 0; i < 8; i++) { float g = gauss(i - 3.5, 1.7); s += v[i] * g; w += g; } return s / w; }
float4 sort4(float4 v) { for (int i = 0; i < 3; i++) for (int j = 0; j < 3 - i; j++) if (v[j] > v[j + 1]) { float t = v[j]; v[j] = v[j + 1]; v[j + 1] = t; } return v; }
float cubic(float4 p, float x) { x = frac(x); return p[1] + .5 * x * (p[2] - p[0] + x * (2 * p[0] - 5 * p[1] + 4 * p[2] - p[3] + x * (3 * (p[1] - p[2]) + p[3] - p[0]))); }
int2 tile(float2 uv, int2 n) { n = abs(n) + 1; int2 t = int2(floor(uv * n)); return ((t % n) + n) % n; }
int steps(float x) { x = abs(x); int n = 0; while (x > 1) { x *= .5; if (++n >= 10) break; } do { n++; } while (n < 3); return n; }

//@ app_ray
bool sphere(float3 o, float3 d, float r, out float t) { float b = dot(o, d), c = dot(o, o) - r * r, h = b * b - c; t = -1; if (h < 0) return false; t = -b - sqrt(h); return t > 0; }
float hit(float3 o, float3 d) { float t; if (sphere(o, normalize(d + .01), 1.5, t)) return t; return -t; }
float2 slab(float3 o, float3 d) { float3 m = 1 / (d + .013), n = m * o, k = abs(m) * .75; float3 a = -n - k, b = -n + k; return float2(max(max(a.x, a.y), a.z), min(min(b.x, b.y), b.z)); }
float tri(float3 o, float3 a, float3 b, float3 c) { float3 e1 = b - a, e2 = c - a, p = cross(float3(0, .1, 1), e2); float det = dot(e1, p); if (abs(det) < 1e-4) return 0; float inv = 1 / det; float3 s = o - a; float u = dot(s, p) * inv; float3 q = cross(s, e1); return u < 0 || u > 1 ? -1 : dot(e2, q) * inv; }

//@ stm_compound
int cm1(int i, float f) { i += f; i *= 1.5; i -= 0.7; return i; }
uint cm2(uint u, float f) { u &= 255; u += abs(f); u *= 1.5; u /= 2.0; return u; }
int cm3(int3 i, float3 v) { i.x += v.x; i.y *= 0.5; i.z -= v.y * 2; i.x /= 1.5; return i.x + i.y * 10 + i.z * 100; }
float cm4(float s, int3 i, bool3 b) { s += i.x; s *= i.y & 3; s -= b.x; s /= 2; s += true; return s; }
int cm5(int i, int3 k, uint3 u) { i += k.x; i -= u.y & 7; i *= k.z; i ^= u.x; i |= k.y & 1; i <<= k.x & 3; i >>= u.z & 1; return i; }
int3 cm6(int3 i, uint2 u) { i.x <<= 2; i.yz >>= u & 3; i.y %= 7; i.x |= 1; i.xy ^= i.yx; i.z &= ~1; return i; }
int cm7(int i, float3 v) { i *= v.x; i += v.y * 0.5; i -= floor(v.z); return i; }

//@ stm_incdec0
float in1(float3 v) { float a = v.x++ + ++v.y; float b = v.z-- - --v.x; return a + b * 2 + v.x + v.y * 3 + v.z; }

//@ stm_incdec1
int in2(int3 i) { int a = i.x++ * 2; a += --i.y; a -= i.z--; return a + i.x + i.y * 3 + i.z * 5; }

//@ stm_incdec2
float3 in3(float3 v) { v++; float3 w = v++; --w; return v + w * 2; }

//@ stm_incdec3
int in4(int3 i) { int n = 0; i.x &= 7; while (i.x--) n += 2; for (i.y = 0; i.y < 4; i.y++) n += i.y; do n++; while (++i.z < 0 && n < 50); return n; }

//@ stm_incdec4
float in5(float s) { float a = s++; float b = ++s; s--; return a * b + -s + +s * 2 - -a; }

//@ stm_incdec5
float2x2 in6(float2x2 m) { m[0][1]++; m++; --m; return m; }

//@ stm_cond
int cd1(float3 v, int3 i, bool3 b) { int n = 0; if (v.x) n += 1; if (i.y) n += 2; if (!i.z) n += 4; if (!v.y) n += 8; if (b.x && i.x) n += 16; if (b.y || v.z) n += 32; return n; }
int cd2(float3 v, int3 i, uint3 u) { return (v.x ? 1 : 2) + (i.x ? 10 : 20) + (u.y & 1 ? 100 : 200) + (!(u.x & 2) ? 1000 : 2000) + (i.x > 0 && v.x < 1 ? 10000 : 0); }
bool3 cd3(bool3 b) { b.x = !b.y; b.y = b.x && b.z; b.z = b.x != b.y; b.x = b.y ? b.z : !b.z; return b; }
int cd4(int3 i) { switch (i.x & 3) { case 0: return i.y; case 1: { int t = i.z; return t * 2; } case 2: case 3: i.y++; break; default: break; } return i.y * 3; }
float cd5(float3 v, int3 i) { return (i.x > i.y ? v.x : v.y) + (v.x > v.y ? i.x : i.y) + (i.x == 2 ? v.x : 1) + (i.x ? 0.5 : v.z); }
int cd6(int3 i, uint3 u) { return (i.x > 0 ? i.y : 3) + (i.y < 0 ? 7 : i.z) + (i.x & 1 ? i.x : i.y) + (u.x > 5 ? u.y & 15 : 1u); }

//@ stm_chain
float ch1(float s, float3 v) { float a, b; a = b = v.x = s * 2; v.y = v.z = a; return a + b + v.x + v.y * v.z; }
int ch2(int3 i) { int a = 0, b = 1; i.x = i.y = a = b + 2; i.z += i.x += 3; return a * 10 + i.x + i.y * 100 + i.z * 1000; }
float ch3(float3 v) { float r = (v.x += 1, v.x * 2); v.x = v.y, v.y = 3; return r + v.x + v.y; }
float3 ch4(float3 v, float3 w) { v.xy = w.zx = v.yz * 2; v += w -= 1; return v * w; }
float ch5(float2x2 m, float2 v) { m[0] = m[1] = v; m._11 = m._22 = 4; return m._11 + m._12 * m._21 + m._22; }

//@ stm_conv
uint cv1(float3 v) { uint a = (uint)v.x; uint b = (uint)v.y; uint c = uint(v.z * 1e3); return a + b * 3 + c; }
int cv2(float3 v) { return (int)v.x + int(v.y * 3.7) + (int)-v.z + int(3.99) + (int)-2.5; }
int3 cv3(float3 v, uint3 u) { int3 i = v; i += (int3)(v * 2.5); i.x = u.y; i.yz = u.xz & 255; return i + int3(v.x, u.x & 7, 2.9); }
float cv4(bool b, bool3 c, int i) { float s = b; float t = c.y; s += c.z + float(i) + (int)b; return s * 2 + t + (b ? 1 : 0) + (float)(i > 2); }
bool cv5(float3 v, int3 i) { bool a = (bool)v.x; bool b = (bool)i.y; bool c = bool(i.z); return a && b || c; }
bool3 cv6(float3 v, int3 i) { bool3 a = (bool3)v; bool3 b = i; return and(a, b); }
half3 cv7(half h, half3 k, float s) { half a = s * 2; a += h * s; k *= s; k.x = s; k.yz += h; k.z *= 0.1; return k + a; }
int cv8(int16_t a, int3 i, uint16_t b) { int16_t c = (int16_t)i.x; a += 5; a *= c; b += 3; b <<= 2; c -= b; a = (int16_t)(a + c); return a; }

//@ lay_arrays
static const float2 TAPS[4] = { float2(-.5, .25), float2(.5, .75), { .1, -.2 }, float2(1, 0) };
static const int IDX[2][3] = { { 0, 2, 1 }, { 1, 2, 0 } };
static const float3x3 TO = float3x3(.4, .3, .2, .2, .7, .1, 0, .1, .9);
float ar1(float2 p, int i) { float s = 0; for (int k = 0; k < 4; k++) s += dot(p + TAPS[k] * .5, TAPS[(k + i) & 3]); return s + TAPS[i & 3].y; }
float3 ar2(float3 v, int i) { float3 r; for (int k = 0; k < 3; k++) r[k] = v[IDX[i & 1][k]] * TO[k][IDX[1][k]]; return mul(TO, r); }
float4 ar3(float4x4 m, int i) { float4x4 a[2]; a[0] = m; a[1] = transpose(m); a[i & 1][2] = m[1]; a[0][i & 3].yz *= 2; a[1]._13 = 7; return a[0][2] + a[1][0] + a[i & 1][i & 3]; }
float ar4(float3 v) { float3 p[3] = { v, v.zyx, v * 2 }; p[1].xy = p[2].yz; p[2][1] = p[0].x; float3 t = p[0]; p[0] = p[2]; p[2] = t; float q[3]; for (int i = 0; i < 3; i++) q[i] = p[i].x + p[i].y * 10 + p[i].z * 100; return q[0] - q[1] * .5 + q[2]; }

//@ lay_structs
struct Mat { float3 kd; float ks; int2 ids[2]; };
struct Hit { float t; Mat m; float3x3 frame; bool ok; };
Hit mk(float3 v, int i) { Hit h; h.t = v.x; h.m.kd = v.yzx; h.m.ks = v.z * .5; h.m.ids[0] = int2(i, 1); h.m.ids[1] = h.m.ids[0].yx * 3; h.frame = float3x3(v, v.zxy, 1, 2, 3); h.ok = v.x > v.y; return h; }
Mat blend(Mat a, Mat b, float k) { a.kd = lerp(a.kd, b.kd, k); a.ks += b.ks; a.ids[1].x ^= b.ids[0].y; return a; }
float st1(float3 v, int i) { Hit h = mk(v, i), g = mk(v.zyx, i + 1); h.m = blend(h.m, g.m, .25); if (h.ok) h.frame[1].xz = g.m.kd.yx; return h.t + dot(h.m.kd, h.frame[1]) + h.m.ks + h.m.ids[1].x + h.m.ids[1].y * 10 + mk(v, 2).m.ids[1].y; }
struct Mat; SHADER_MATH_INOUT_TYPE(Mat);
void upd(inout Mat m, out float3 o, in float k) { m.kd.xz *= k; o = m.kd; m.ids[1].y = 9; m.ks = o.x; }
float st2(float3 v, int i) { Hit h = mk(v, i); float3 o; upd(h.m, o, .5); upd(h.m, h.frame[0], 2); return dot(o, h.frame[0]) + h.m.ids[1].y + h.m.ks + h.frame[1].y; }
struct Acc { float3 sum; int n; void add(float3 v) { sum += v; n++; } float3 mean() { return sum / n; } float peak(float k) { return max(sum.x, max(sum.y, sum.z)) * k; } };
float3 st3(float3 v, float3 w) { Acc a; a.sum = 0; a.n = 0; a.add(v); a.add(w * 2); a.add(v.zxy); return a.mean() * a.peak(.1) + a.n; }

//@ lay_lists
float li1(float3 v) { float4 a = { v, 1 }; float2x2 m = { v.xy, v.yz }; int3 k = { 1, 2, 3 }; float q = { 2 }; return dot(a, 1) + m._21 * k.z + q; }
float li2(float3 v) { struct P { float3 a; float b; } p = { v, .5 }, q = p; q.a.x = 3; return p.a.x + q.a.x * q.b; }
float3x3 li3(float3 v) { float3x3 m = { v.x, 0, 0, 0, v.y, 0, 0, 0, v.z }; float3x3 n = { v, v * 2, 1, 2, 3 }; return m + n; }

//@ prt_macros
#define vec2 float2
#define vec3 float3
#define vec4 float4
#define mat2 float2x2
#define mix lerp
#define fract frac
#define mod(x, y) ((x) - (y) * floor((x) / (y)))
#define SQ(x) ((x) * (x))
#define LUM(c) dot(c, vec3(.299, .587, .114))
#define R(a) mat2(cos(a), -sin(a), sin(a), cos(a))
#define FOR(i, n) for (int i = 0; i < n; i++)
float3 pt1(float2 uv, float t) { vec3 c = vec3(0, 0, 0); uv = mul(R(t), uv); FOR(i, 3) { uv = abs(uv) - .3; c += vec3(SQ(uv.x), SQ(uv.y), fract(uv.x * 3.1)) * .5; } return mix(c, vec3(LUM(c), LUM(c), LUM(c)), .3); }
float pt2(float2 p, float a) { return mod(p.x, 3.0) + mod(p.y * 2.0, .7) + mod(a, 1.0) + SQ(p.x + a) + SQ(a - 1); }
float2 pt3(float2 p) { return mod(p, 1.5) + mod(p + 1, vec2(2, 3)); }
float pt4(float4 a) { return mix(a.x, a.y, .25) + fract(a.z) + mix(1.0, a.w, .5); }

//@ prt_typedef
typedef float3 color;
typedef float4x4 xform;
typedef vector<float, 2> pair2;
typedef float real;
typedef uint word;
float td1(float3 v, float4x4 m) { color c = color(v.x, 1, 2); xform x = m; pair2 p = pair2(v.y, 3); real r = 2; word w = 5; return dot(c, v) + x[1][2] * r + p.x * p.y + w + real(w / 2); }
float3 td2(float3 c, float k) { color r = (color)k; r *= c; const real q = .5; return r + q; }

//@ prt_globals
static float g_acc = 0;
static uint g_seed;
static const float EPS = 1e-3f, BIG = 1.e3;
static const float3 UP = float3(0, 1, 0), SUN = normalize(float3(1, 2, 3));
static const int COUNT = 4;
static const float W[COUNT] = { .1, .2, .3, .4 };
static const float HALF_PI = 3.14159265 * .5, SCALE = 1.0 / 3.0;
float gl1(uint s) { g_seed = s; float4 c; for (int i = 0; i < 4; ++i) { g_seed = g_seed * 1103515245 + 12345; c[i] = (g_seed >> 16 & 0x7fff) / 32768.0; } return c.x + c.y * 2.0 + c.z * 3.0 + c.w * 4.0; }
float gl2(float3 v) { g_acc = 0; for (int i = 0; i < COUNT; ++i) g_acc += W[i] * v[i % 3]; g_acc *= BIG; return g_acc + EPS + dot(SUN, UP) + HALF_PI * v.x + SCALE; }

//@ prt_names
float nm1(float3 normal, float3 light, float time) { float step = dot(normal, light), index = time * 2, near = .1, far = 100, sign = step < 0 ? -1 : 1, scale = near / far, offset = index + sign; float3 color = light * scale, pos = normal + offset; return color.x + pos.y * step; }
float nm2(float2 min, float2 max) { float2 size = max - min; float radius = size.x * .5, angle = size.y; float y = angle * radius, x = radius; return x * 2 + y + any(size > 1); }
float nm3(float3 a) { float abs = a.x, floor = a.y, exp = a.z; { float a = abs * 2; abs = a + floor; } return abs * exp - floor; }
float nm4(float3 v) { float r = length(v), theta = v.z / max(r, 1e-3), exp = v.y * .5, pow = theta * exp; return r + theta + pow; }
float select_(float a, bool b) { return b ? a : -a; }
float nm5(float a, float b) { return select_(a, b > 0) + select_(b * 2, a < b) + select_(1, true); }

//@ prt_decl
float helper(in float3 p, out float2 uv, inout float k);
float aux(float x);
float dc1(float3 p, float s) { float2 q; float k = s; float r = helper(p, q, k); return r + q.x + q.y * 2 + k * 3 + aux(r); }
float helper(in float3 p, out float2 uv, inout float k) { uv = p.xy * k; k = aux(p.z); if (k > 1) return uv.x; else if (k < -1) return uv.y; return uv.x * uv.y; }
float aux(float x) { return x * .5 - 1; }
enum Mode { ADD, MUL = 4, SUB };
float op(Mode m, float a, float b) { if (m == ADD) return a + b; return m == MUL ? a * b : a - b; }
float dc2(float a, float b) { return op(ADD, a, b) + op(MUL, a, b) * 2 + op(SUB, a, b) * 3 + int(SUB); }
float dc3(float3 v) { float a[] = { v.x, 2, v.y * v.z }; const float k[3] = { 1, .5, .25 }; float s = 0; for (int i = 0, j = 2; i < 3; i++, j--) s += a[i] * k[j]; return s; }
float deflt(float a, float b = 2, float c = .5) { return a * b + c; }
float dc4(float a) { return deflt(a) + deflt(a, a) + deflt(a, 1, 3); }

//@ prt_literal
float lt1(float v) { return v * 1.e2 + .5f + 1.F + 5e-1 + 1E1f + 0x1F + 017 + 1u + 2U + 3L + 1.0e+2f * v; }
float lt2(float v) { return 1 / 2 + 1 / 2.0 + 3 / 2 * v + 7 % 4 + (1 << 4) + ~0 + -3 / 2 + (5 > 3) + !0 + (2 + 3) * .1 * v; }
float lt3(float3 v) { return max(v.x, 0) + min(1, v.y) + clamp(v.z, 0, 1) + pow(abs(v.x), 2) + lerp(0, 1, v.y) + step(0, v.x) + smoothstep(0, 1, v.z) + fmod(v.x, 2) + atan2(v.y, 1) + max(1, 2) * v.x + min(.5, 2); }

//@ lit_half_comp
bool hc1(half3 h) { h.x = 0.1; return h.x < 0.1 || h.x > 0.1 || h.x != 0.1; }
float hc2(half3 h) { return frac(h.x * 433.7) + (h.x * 0.1 + h.y * 0.7) * 3.3; }
float hc3(half3 h) { return max(h.x, h.y) * 0.1 + floor(h.z) * 0.3 + abs(h.x) * 1.7; }
half hc4(half3 h, bool c) { return (c ? h.x * 0.3 : 0.1) + (c ? h.x : h.y * 2.0) + (c ? 1.0 : h.z); }

//@ lit_half_var
bool hv1(half h) { h = 0.1; return h < 0.1 || h > 0.1 || h != 0.1; }
float hv2(half h) { return h * 433.7; }
float hv3(half h, half k) { return (h * 0.1 + k * 0.7) * 3.3; }
float hv4(half h, half k) { return max(h, k) * 0.1 + floor(h) * 0.3; }
float hv5(half h, half k) { return h * k * 0.1; }
half hv6(half h) { h *= 1.1; h += 0.3; h -= h * 0.7; return h; }

//@ lit_half_mix
float hm1(half h, half3 v, float s) { return h * s + v.x * s * 0.1 + h * v.y * 0.3 + (h + 1) * 0.3; }
half3 hm2(half3 v) { return v * 0.1 + v.x * 0.3 + v.y * v; }

//@ lit_int_comp
bool ic1(int3 i) { i.x = 16777217; return i.x > 16777216.0; }
bool ic2(uint3 u) { return u.x * 0.1 < 0.3; }
float ic3(int3 i, uint3 u) { return frac(u.x * 0.1031) + frac(i.y * 0.37) + (i.x & 7) * 0.1 + (u.y >> 3) * 0.3; }

//@ lit_int_var
float iv2(uint u) { return frac((u & 0xffff) * 0.1031); }
float iv3(int i) { i &= 1023; return (i * 0.1 + 0.3) * 0.7; }
float iv4(int i) { i &= 0xffff; return frac(i * 0.1031) + frac((i + 0.5) * 17.31); }
float iv5(int i, int n) { i &= 255; float r = i / 255.0; return frac(r * 433.1) + frac(float(i) * .37); }

//@ lit_i64
float il1(int64_t3 a, uint64_t2 b) { a &= 1023; return a.x * 0.1 + a.y / 3.0 + (b.x & 7) * 0.3; }
int64_t il2(int64_t3 a) { return a.x * 3 + max(a.y, 2) - a.z / 2; }
float il3(int64_t a, uint64_t b) { a &= 1023; return a * 0.1 + (b & 7) * 0.3; }

//@ lit_double_cmp
bool dq1(double2 d) { d.x = 0.1; return d.x == 0.1L; }
bool dq2(double d, float f) { f = 0.1; d = f; return d == f && d != 0.1L; }
bool dq3(double2 d, float2 f) { f.x = 0.1; d.x = f.x; return d.x == f.x && !(d.x < f.x) && f.x <= d.x; }

//@ lit_vec_cmp
bool3 vq1(float3 v) { v = 0.1; return v == 0.1; }
bool vq2(half3 h) { h = 0.1; return all(h == 0.1) && all(h.xy <= 0.1); }
bool vq3(float3x3 m) { m = 0.1; return m._11 == 0.1 && all(m[1] == 0.1); }

//@ lit_mat_elem
float me1(float3x3 m) { return frac(m._11 * 433.7531) + frac(m._m12 * 433.1) + (m._22 < 0.5) + m._21 * 0.1 * m._13; }
float me2(float3x3 m) { return frac(m[1].x * 433.7531) + frac(m[2].zx.x * 77.13) + frac(max(m._11, 0.1) * 99.7); }

//@ lit_ternary
float tq3(float s, bool c) { return frac((c ? s : 0.1) * 433.7); }

//@ lit_fold
float fo1(float v) { return v * (0.1 + 0.2) + v / (1.0 / 3.0) + v * sqrt(2.0) + v * (2.0 / 3.0 * 0.7); }

//@ hx_var
half a1(half h) { return h.xxx.y + h.x; }
half3 a2(half h, half3 v) { return h.xxx * v + h * v.zyx + (h * 2.0).xxx; }
half a3(half h, half k) { half r = h % k; r += h % 2; r %= 3; return r + 2.5 % k; }
half a4(half h, half k, bool c) { return (c ? h : k) + (c ? h : 1.0) + (c ? 0.5 : h * 2) + (c ? h : k * 0.1) + (c ? h : 1); }
float a5(half h, float f) { float r = h; r += h; r *= h; r = r - h * f; return r + max(h, f) + f * h; }
half a6(half h, float f) { h = f; h += f; h *= f * 0.5; h++; --h; return -h + +h * 2; }
int a7(half h) { int i = (int)h; uint u = abs(h); bool b = h; return i + u * 2 + b + (int)h + (h ? 3 : 4) + (!h ? 5 : 6) + int(h * 3); }
half a8(half h, int i, uint u, bool b) { i &= 15; u &= 7; return h * i + h + u + (h + b) + i / h; }

//@ hx_inout
void io(inout half a, out half b, in half c) { a += c; b = a * c; }
half b1(half h, half3 v) { half r; io(h, r, v.x); io(v.y, v.z, h); return h + r + v.y * 2 + v.z; }
void iof(inout float a, out half b) { a *= 2; b = a; }
float b2(float f) { half h; iof(f, h); return h + f; }
half b3(half3x3 m) { io(m._11, m._22, m[0][1]); return m._11 + m._22; }

//@ hx_fns
half c1(half h, half k) { return sin(h) + cos(k) * 2 + exp2(h * 0.1) + sqrt(abs(k)) + frac(h) + floor(k) + min(h, 0.5) + clamp(h, 0, 1) + lerp(h, k, 0.25) + smoothstep(0, 1, h) + step(h, k) + saturate(k) + sign(h) + length(h) + dot(h, k); }
half c2(half h, half3 v) { return length(v) * h + dot(v, h.xxx) + max(h, v.y) + pow(abs(h), 2.0) + atan2(h, 2) + fmod(h, 3) + rcp(h + 20) + mad(h, 2, h) + distance(h, v.x); }
int c3(half h) { int i = floor(h) + 1; int j = (int)clamp(floor(h * 2), 0, 3); return i * 10 + j + (int)round(h) + ceil(h); }
bool c4(half h, half k) { return h < k && h != 0.1 && h > -3 && (h == k || k >= 0.5) && 0.25 < h; }

//@ hx_agg
struct P { half3 o; half t; min16float q; };
P d1(half a, half3 v) { P p; p.o = v; p.t = a; p.q = a * 2; p.t *= p.o.x; p.o += p.t; return p; }
half d2(half a[3]) { half s = 0; for (int i = 0; i < 3; i++) s += a[i] * (i + 1); a[1] = s; return a[1] * 0.5; }
static const half K[4] = { 0.1, 0.2, 0.3, 0.4 };
static const half PI_H = 3.14159, E_H = exp(1.0);
half d3(half h) { half r = 0; for (int i = 0; i < 4; ++i) r += K[i] * h; return r * PI_H + E_H; }
half3 d4(half h, half2 v) { return half3(h, v) + half3(v, h) * half3(h.xx, 1) + half3(h, h * 2, 1) + half(3); }
half2x2 d5(half a) { half s, c; sincos(a, s, c); return half2x2(c, -s, s, c); }
half3 d6(half3x3 m, half h, half3 v) { m *= h; m[0] *= h; m[1][1] = h; return mul(m, v * h) / (h + 30) + m._m11; }
min16float d7(min16float a, min10float b, min16float3 v) { a *= 0.5; b += a; return a * v.x + b - v.z * 0.1; }

//@ hx_over
half sq(half a) { return a * a; }
half3 sq(half3 a) { return a * a; }
half e1(half h, half3 v) { return sq(h) + sq(h * 2) + sq(half(v.x)) + sq(v).y + sq(dot(v, v) * 0.1) + sq(v.x * v.y); }
float ff(float a) { return a * 0.1; }
float e2(half h, half3 v) { return ff(h) + ff(v.x) + ff(h * 3) + ff(v.x * h); }
half e3(float f, float3 v) { half a = f, b = v.x; half3 c = v; half d = v.x * f; return a + b * 2 + c.y + d; }
float e4(half h, int i) { i &= 7; return float(h) * 0.1 + (float)(h * i) + asfloat(f32tof16(h)) + f16tof32(f32tof16(h)) + isnan(h) + isinf(h); }
half e5(half x) { x = (x <= 0.0031308) ? 12.92 * x : 1.055 * pow(x, 1.0 / 2.4) - 0.055; return x; }
half e6(half3 c) { const half3 w = half3(.299, .587, .114); half l = dot(c, w); return l > 0.5 ? 1 - l : l; }

//@ hx_plus
half pl(half3 v) { return -v.x * 0.1 + +v.y * 0.1; }
float pl2(float3 v) { return -v.x * 0.1 + +v.y * 0.1; }

//@ hx_wide
half w1(half h, float f) { h += f; h *= f * 0.1; h -= f; h /= f + 9; return h; }
half w2(half h, float3 f) { h += f.x; h *= f.y; h %= f.z + 8; return h; }
float w3(float s, double d, double3 v) { s += d; s *= v.x; s -= d; return s; }
half3 w4(half3 h, float3 f, float s) { h += f; h *= f * 0.1; h.x *= s; h.y += f.z; h *= s; return h; }
half3x3 w5(half3x3 h, float s) { h *= s; h._11 *= s; h[1][1] *= s; h[2] *= s; return h; }

//@ hx_index
float3 ix(half h, float3 v, half3 k) { v[0] = h; v[1] = k.x; v[2] = k[0] * 2.0; v.x += h; return v; }
half3 ix2(half h, half3 k, float s) { k[0] = h; k[1] = s; k[2] = h * 0.1; return k; }
float ix3(half h, bool c) { return (c ? h : 0.5) + (c ? h * 2 : 0) + (c ? h : half(1.0f)); }

//@ fn_int
float c3(int i) { i &= 7; return pow(1 + i, 3) + frac(log(i + 1) * 77.7) + frac(rsqrt(i + 2) * 99.1); }
float c4(int i, float s) { i &= 15; return frac(pow(i + 1, 1.5) * 9.7) + lerp(i, 20, s) + smoothstep(0, 16, i) + step(i, 5) + fmod(i, 3) + atan2(i, 2) + frac(pow(1.1, i) * 77.1); }
float c5(int3 i) { i &= 15; return frac(sqrt(i.x) * 433.7) + frac(sin(i.y) * 433.7) + pow(1 + i.z, 3); }
int c6(int i, uint u) { i &= 255; u &= 255; int n = sqrt(i), k = floor(i / 2), j = pow(2, i & 7) + 1, m = ceil(log2(u + 1)); return n + k * 2 + j * 3 + m * 4 + int(sqrt(u) * 10); }
float c7(int i, bool c) { i &= 7; return (c ? sqrt(i) : 1.0) + (c ? 2.0f : sqrt(i)) + (c ? sin(i) : i) + (sqrt(i) > 2 ? 1 : 0) + (c ? sqrt(i) : 0.0); }
float c8(uint n) { float f = sqrt(2) * 3 + sin(1) + exp(1) + pow(2, 0.5) + floor(7 / 2); for (uint k = 0; k < 3; k++) f += cos(k) / pow(2, k); return f; }
float2 c9(int i) { i &= 7; return float2(cos(i), sin(i)) * sqrt(i) + sqrt(i); }
int c10(int i) { i &= 31; switch (i % 3) { case 0: return floor(sqrt(i)); case 1: return trunc(log2(i)); } return saturate(i) + frac(i); }
static const float TAU2 = atan2(0, -1) * 2;
static const int LOGN = log2(64);
float c11(float s) { return TAU2 * s + LOGN; }
//@ fn_int2
float d1(int i, uint u) { i &= 15; u &= 7; return pow(i + 1, 2.5) * 0.1 + atan2(i, 3) * 0.3 + radians(i) * 0.7 + rsqrt(i + 1) * 0.9 + pow(u, 2) + fmod(i, 4) + step(2, i) + saturate(i) + ldexp(i, 2); }
float d2(int i) { i &= 7; return pow(-1 - i, 3); }
int d3(int i) { i &= 15; int a = pow(i, 2) + 0.5, b = pow(2, i) - 0.5, c = fmod(i, 4); return a + b * 2 + c; }
float d4(int i, float s, bool c) { i &= 7; s = abs(s) + 1; return pow(i, s) + pow(s, i) + (c ? pow(i, 2) : 0.0) + (c ? 1.0 : pow(2, i)) + (c ? pow(i, 2) : s); }

//@ ways_se_assign
float a2(float3 v) { float3 w; w.x = w.y = w.z = v.x * 2; return dot(w, v); }
float3 a3(float3 v) { float3 w = v; (w += 1).x *= 3; return w; }
float a4(float a) { float b = a; b -= b *= 2; return b; }
int a5(int i) { int j = i; j = j++ + 1; return j; }
int a6(int i) { int k = i++; k += i--; return k * 16 + i; }
float a8(float3 v) { float s = 0; int i = 0; while (i < 3) s += v[i++]; return s; }
float a9(float3 v) { int i = 2; float s = 0; do { s = s * 2 + v[i]; } while (--i >= 0); return s; }

//@ ways_se_cond_side
int g_n(inout int n) { n++; return n; }
int b1(int i, bool c) { int n = i; int r = c ? g_n(n) : 5; return r * 100 + n; }
int b2(int i, bool c) { int n = i; bool r = c && g_n(n) > 3; return (r ? 1000 : 0) + n; }
int b3(int i, bool c) { int n = i; bool r = c || g_n(n) > 3; return (r ? 1000 : 0) + n; }
float b4(float a, float b) { float m = a; if ((m = max(a, b)) > 1) m -= 1; return m; }
int b5(int a, int b) { int n = 0; for (int i = 0, j = b; i < j; i++, j--) n += i * j; return n + a; }

//@ ways_out_conv
void oc1(out int i, out float f, out uint u) { i = 3.7; f = 2; u = 5; }
void oc2(inout float v) { v = v * 1.5 + 0.25; }
void oc3(out float3 v) { v = float3(1.5, 2.5, 3.5); }
void oc4(inout int3 v, int k) { v += k; v.zx = v.xz; }
float c1(float s) { int i; float f; uint u; oc1(i, f, u); return i + f * 10 + u * 100 + s; }
float c2(float3 v) { oc2(v.y); oc2(v.z); return dot(v, float3(1, 10, 100)); }
float3 c3(float2x3 m) { oc3(m[1]); return m[0] + m[1]; }
int3 c4(int3 v) { oc4(v, v.y); return v; }
float2 c6(float a[3]) { oc2(a[1]); oc2(a[2]); return float2(a[0] + a[1], a[2]); }

//@ ways_bits_expr
uint d1(uint a, uint b) { return a & b | a ^ b << 2; }
uint d2(uint a, int s) { return ~a >> s ^ a << (s & 3); }
int d3(int a, int b) { return a - b >> 1 | -a >> 2; }
uint3 d4(uint3 a, uint3 b) { a ^= b; b ^= a; a ^= b; return a * 100 + b; }
uint d5(uint x) { x |= x >> 1; x |= x >> 2; x |= x >> 4; return x + 1; }
uint d7(uint a) { return (a & 1) == 0 ? a >> 1 : (a >> 1) ^ 0xEDB88320u; }
uint d8(uint n) { uint c = n; for (int k = 0; k < 8; k++) c = c & 1 ? 0xEDB88320u ^ (c >> 1) : c >> 1; return c; }
int d9(int a, uint b) { return a & b; }
bool d10(int a, int b) { return a & b == 1; }
int d11(bool a, bool b) { return a ^ b | a & b; }
int d12(bool3 b) { return dot(b, int3(1, 2, 4)); }

//@ ways_init_forms
float2x2 h1(float4 v) { float2x2 m = { v }; return m; }
float2x2 h2(float2 a, float2 b) { float2x2 m = { a, b }; return m; }
float3x3 h3(float3 a, float s) { float3x3 m = { a, s, a.xy, a.z, 1, s }; return m; }
float4 h4(float2 a) { float4 v = { a, 1, 2 }; return v; }
int3 h5(float3 a) { int3 v = { a }; return v; }
float3 h6(int a, uint b, bool c) { float3 v = { a, b, c }; return v; }
float4 h7(float3 a) { const float4 v = { a.zyx * 2, dot(a, a) }; return v.wzyx; }

//@ ways_cast_forms
float3 k1(float4 v) { return (float3)v; }
float3 k2(float4x4 m) { return (float3)m[1]; }
float2x2 k3(float4x4 m) { return (float2x2)m; }
float4 k4(float2x2 m) { return (float4)m; }
float2x2 k5(float4 v) { return (float2x2)v; }
int3 k6(bool3 b) { return (int3)b * 2 + (int)b.x; }
bool3 k7(float3 v) { return (bool3)floor(v); }
uint3 k8(int3 v) { return (uint3)(v - 20); }
float k9(float3 v) { return (float)v + (int)v.y + (uint)v.z; }
int k11(float a) { return (int)a * 2 + (int)(a * 2) + int(-a); }
float3 k12(int i) { return ((float3)i).xyz / 2; }

//@ ways_switch_more
int m1(int i) { int r = 0; switch (i & 7) { case 0: case 1: r = 1; break; case 2: { int t = i * 2; r = t; } break; case 3: default: r = 9; break; case 5: r = 5; break; } return r; }
float m2(uint i, float s) { switch (i % 3u) { case 0u: return s; case 1u: s *= 2; break; default: s = -s; break; } return s + 1; }
int m3(int i) { int n = 0; for (int k = 0; k < 6; k++) { switch (k) { case 1: continue; case 3: n += 100; break; default: n += k; break; } n *= 2; if (n > 500) break; } return n + i; }

//@ ways_static_state
static int s_n = 0;
static float3 s_v = float3(1, 2, 3);
static const float s_w[4] = { 0.1, 0.2, 0.3, 0.4 };
float n2(float s) { s_v = float3(1, 2, 3); s_v *= s; s_v.xy = s_v.yx; return dot(s_v, float3(1, 10, 100)); }
float n3(float4 v) { float r = 0; [unroll] for (uint i = 0; i < 4; ++i) r += v[i] * s_w[i]; return r; }

//@ ways_tern_nest
float p1(float a, float b) { return a > b ? a > 1 ? 1 : a : b > 1 ? 2 : b; }
float3 p3(float3 a, bool c) { return c ? a : 1; }
float3 p4(float3 a, bool c) { return (c ? a.xy : a.zx).yxy; }
float p5(float a, int i) { return i > 3 ? i : a; }
int p7(float a) { return a > 0 ? 1 : a < 0 ? -1 : 0; }
float3x3 p8(float3x3 a, float3x3 b, bool c) { return c ? a * 2 : b; }

//@ ways_num_lit
float q1(float a) { return a * 1e-2 + .5e1 + 1.e-1f + 0x1F + 010 + 1e3h; }
uint q2(uint a) { return a + 0xFFu + 4294967295 + 0x80000000; }
int q3(int a) { return a * -3 + - -2 + ~1 + !0; }
float q4(float a) { return a / 3 + 1 / 2 + 1 / 2. + 7 % 4; }
float q5(float a) { return -a * -2 - -a + +a; }

//@ ways_mul_forms
float r1(float3 a, float3 b) { return mul(a, b); }
float3 r2(float3 a, float s) { return mul(a, s) + mul(s, a); }
float2 r4(float2x3 m, float3 v) { return mul(m, v) * mul(v, transpose(m)); }
float3x3 r5(float3x2 a, float2x3 b) { return mul(a, b); }
float2x2 r6(float2x2 m, float s) { return mul(m, s) + mul(s, m) + m * m; }
float r7(float1x3 a, float3x1 b) { return mul(a, b); }
float3x3 r8(float3 a, float3 b) { return mul((float3x1)a, (float1x3)b); }
float4 r9(float4x4 m, float3 p) { return mul(m, float4(p, 1)) + mul(float4(p, 0), m); }

//@ ways_mat_write
float3x3 t1(float3x3 m, int i) { m[i][1] = 5; m[1][i] += 2; m[i].zx = m[2].xy; return m; }
float3x3 t2(float3x3 m) { float3 r = m[0]; m[0] = m[2]; m[2] = r; m[1] *= -1; return m; }
float2x3 t3(float2x3 m) { m._11_23 = m._23_11; m._m01 = m._m12 * 2; return m; }
float4x4 t4(float4x4 m) { m[3] = float4(m[0].xyz, 1); m[0].w = 0; m._22 = m._33 = 1; return m; }
float3x3 t5(float3x3 m) { m = -m; m++; m /= 2; m -= 0.5; return m; }

//@ ways_frac_mod
float u1(float a) { return frac(a) + frac(-a) * 10; }
float3 u2(float3 a, float3 b) { return a % b; }
float u3(float a) { return fmod(a, 1) + fmod(-a, 1); }
int3 u4(int3 a, int b) { return (a - 8) % (b + 1) + (a - 8) / (b + 1) * 100; }
float u5(float a) { a %= 2; return a; }
float3 u6(float3 a) { a %= 0.75; return a; }

//@ ways_fn_ret_use
struct FR { float3 p; float2x2 m; int a[2]; };
FR fr(float3 v) { FR r; r.p = v * 2; r.m = float2x2(v.xy, v.yz); r.a[0] = 1; r.a[1] = 2; return r; }
float w1(float3 v) { return fr(v).p.y + fr(v).m[1].x + fr(v).m._11 + fr(v).a[1]; }
float w2(float3 v) { return length(fr(v).p.xy) + dot(fr(v).p, v) + fr(v.zyx).p[0]; }
float3 w3(float3 v) { return normalize(v + 4).zyx * length(v) + cross(v, v.yzx).x; }
float w4(float3 v) { return max(v.x, max(v.y, v.z)) - min(min(v.x, v.y), v.z) + clamp(v, 0, 1).y; }

//@ ways_bool_vec
bool x1(float3 a, float3 b) { return all(a < b) || any(a > b * 2); }
int x2(int3 a) { bool3 b = a > 7; return b.x + b.y * 2 + b.z * 4; }
float3 x3(float3 a) { return (a > 0) * a + (a < 0) * 2; }
float x4(bool a, bool b) { return a + b * 2.5 + !a; }
bool3 x5(bool3 a, bool b) { a.x = b; a.yz = !a.xy; return a; }
bool x6(float a) { bool b = a; bool c = !a; return b != c; }
int x7(bool a, int i) { i += a; i *= a + 1; return i; }
bool x8(int a, int b, int c) { return a < b == b < c; }

//@ ways_scope_names
float y1(float x) { float y = x; { float x = y * 2; y += x; { float y = x; x = y + 1; } y += x; } return y * x; }
float y2(float v) { for (int i = 0; i < 2; i++) { float v2 = v; v = v2 * 2 + i; } for (int i = 0; i < 2; i++) v -= i; return v; }
float y3(float3 color) { float lum = dot(color, float3(0.3, 0.6, 0.1)); float min = lum, max = lum * 2; return min + max; }
float y4(float2 uv) { float2 st = uv; float d = distance(st, 0.5), pi = 3.14159; return sin(d * pi) + step(d, .5); }

//@ ways_num_conv
float z1(uint a) { return a - 20; }
float z2(int a) { return (a - 20) * 0.5; }
int z3(float a, int b) { b += a; b -= 1.5; return b; }
int z4(float a, int b) { b *= 1.5; b /= 2.0; return b; }
uint z5(uint a) { a *= 2.6; a -= 1; return a; }
float z6(int a, int b) { return (float)a / (b + 1) + a / (b + 1) + a / (b + 1.0); }
int3 z7(float3 a, int3 b) { b += a; b = b * 1.5; return b; }
float2 z8(int2 a) { float2 r = a; r /= 3; r += a / 3; return r; }

//@ ways_sel_vec
float3 p2(float3 a, float3 b) { return select(a > b, a, b); }
float4 p9(float4 v, float s) { return select(v > s, v, float4(s.xxx, 1)); }
int3 d6(int3 a) { return select((a & 1) != 0, a * 3 + 1, a / 2); }
float3 p10(float3 a, bool3 c) { return select(c, a, 1); }
float3 p11(float3 a, bool3 c) { return select(c, a.zyx, a.x) + select(c, 1, 0); }
float3 p12(float3 a, bool c) { return select(c, a, a * 2); }
int3 p13(int3 a, uint3 b, bool3 c) { return select(c, a, b) - 3; }

//@ const_calls
float a1(const float3 v, const float s) { return frac(mul(v, v) * 433.7) + frac(mul(s, v.x) * 77.3) + frac(mul(v.zyx, v) * 91.7); }
float a2(const float3 v, const float s, const bool b) { return frac(select(b, s, v.x) * 433.7) + frac(select(b, v.y, s) * 77.3); }
float a3(const float3x3 m) { return frac(abs(m._12) * 433.7) + frac(sqrt(abs(m._21)) * 433.7) + frac(saturate(m._33) * 77.3) + frac(floor(m._11) * 0.37); }
bool a4(const float3x3 m) { return abs(m._12) * 0.1 == float(abs(m._12)) * float(0.1); }
float a5(const float3 v, const float s) { float i; float e; float r = frac(modf(s, i) * 433.7); r += frac(modf(v.y, i) * 91.7); r += i; r += frac(frexp(abs(s), e) * 433.7); return r + e; }
float a6(float s) { float i; float e; float r = frac(modf(s, i) * 433.7); r += i; r += frac(frexp(s + 7, e) * 433.7); return r + e; }
float a7(const uint u, const int3 i) { return frac((asfloat(u & 0x7fffff | 0x3f800000) - 1.0) * 433.7) + frac(f16tof32(u + 0x3c00) * 433.7); }
float a8(const uint u) { const uint k = (u * 77777u) & 0x7fffff | 0x3f800000; return frac(asfloat(k) * 433.7); }
int a9(const float3x3 m) { int i = floor(m._12), j = ceil(m._21); return i + j * 10; }
static const float3 K = float3(0.3, 0.59, 0.11);
static const float3x3 M = float3x3(0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9);
float a10(float s) { return frac(mul(K, K) * 433.7) + frac(rcp(M._12) * 77.3) + frac(abs(M._23) * 433.7) * s; }

//@ const_dbl_calls
double b1(const double3 v, const double d, const float s) { return mul(v, v) * s + mul(d, v.x) * s + select(s > 0.5, d, v.y) * s; }
double b2(const double3 v, const double d, const float s) { return fma(v.x, d, v.y) * s + fma(d, d, d) * s; }
double b3(const double3x3 m, const float s) { return abs(m._12) * s + saturate(m._21) * s + rcp(m._33 + 9) * s; }
double b4(const uint a, const float s) { return asdouble(a, 0x3ff00000u) * s + asdouble(a, a | 0x3ff00000u) * 0; }

//@ elem_pow
bool a1(float3 v, int i) { return pow(abs(v[0]), 2) * 0.1 == float(pow(abs(v.x), 2)) * float(0.1) && pow(i, v[1]) * 0.1 == float(pow(float(i), v.y)) * float(0.1); }
bool a2(float3 v) { return fmod(v[1], 0.3) * 0.1 == float(fmod(v.y, 0.3)) * float(0.1) && atan2(v[2], 3) * 0.1 == float(atan2(v.z, 3)) * float(0.1); }
bool a3(float3x3 m, uint u) { return atan2(u, m[1][1]) * 0.1 == float(atan2(float(u), m._22)) * float(0.1) && pow(m[0][1], 2.5) * 0.1 == float(pow(m._12, 2.5)) * float(0.1); }
float a4(float3 v, bool c) { return (c ? pow(abs(v.x) + v[0], 2) : 0) + (c ? 1.0 : fmod(v[1], 2)); }
float a5(int i, uint u) { return ldexp(0.5, i % 9) + ldexp(u % 77, 2) + ldexp(3, u % 9); }

//@ tern_mixed
float b1(float s, float3 v, half h, bool c) { return frac((c ? float(h) : v.x) * 433.7) + frac((c ? s * 2 : float(h)) * 77.3); }
int b2(int3 i, bool b, bool c) { return (c ? i.x : int(b)) + (c ? 0 : i.y) + (c ? i.z : 1); }
double b3(double3 v, float s, bool c) { return (c ? v.x : double(s)) * 3.1 + (c ? 0.5 : v.y); }
float3 b4(int3 i, float s, bool c) { return c ? s * float3(1, 1, 1) : float3(i); }

//@ bool_matrix_first
float a1(int i) { bool3x3 b = bool3x3(i > 3, true, false, true, false, true, false, false, true); return (float)b + (int)b * 4; }

//@ c_macro_names
static const float M_PI = 3.14159265;
#define INFINITY 1e30
static const float NAN = 0.5;
float a1(float near, float far) { return near * M_PI + min(far, INFINITY) * NAN; }
float a2(float DOMAIN) { float OVERFLOW = DOMAIN * M_PI; return OVERFLOW * 2.0; }

//@ half_literals
float a1(half h) { return (h - 0.5h) * (1.0 / 0.25h) + 0.1h * 0.7; }
half a2(float s, half h) { half r = s > 0.5 ? h : 0.5h; return r * 2.0h; }
half3 a3(float s, half3 hv) { return s > 0.5 ? hv : 0.5h; }
float a4(float s) { return s > 0.5 ? s : 0.25h; }

//@ const_elements
float a1(const float3 v) { return max(v[0], v[1]) * 0.1 + frac(v[2]) * 0.7; }
float a2(const half3 v) { return max(v[0], v[1]) * 0.3; }
float a3(const half3 v, const float s) { return sqrt(abs(v[0])) * 0.3 + saturate(v[1]) * s; }
float a4(const float3 v) { return step(v[0], 0.5) / 3.0 + clamp(v[1], 0.1, 0.9) * 0.7; }

//@ mixed_ctors
float4 a1(half2 h, uint2 u, bool b) { return half4(h, u) * 0.3 + float4(b, int2(h * 4.0), u.y); }
float2x2 a2(double d, half h, float2 v) { return float2x2(d, v, h) * 0.3 + float2x2(v, int2(v)); }
float3x3 a3(half3 h, int3 i, float3 v) { return float3x3(h, v, i); }

//@ non_square
float2 a1(float2x3 m, half3 h) { return mul(m, h) * 0.3; }
float3 a2(float2x3 m, int2 i) { return mul(i, m) * 0.3 + m[1]; }
float2x4 a3(float2x3 m, float3x4 n) { return mul(m, n) * 0.3; }
float3x2 a4(float2x3 m) { return transpose(m) / 3.0; }

//@ value_places
static const float KP = 0.7; static const int3 KI = int3(3, 5, 7);
float a1(half h, int i) { half x[2]; x[0] = h; x[1] = 0.7; return x[i & 1] * 0.3 + KP * KI.y; }
float3 a2(float s, int i) { const int n = 3; int k = i; return float3(++k, k, n) * 0.1 + (s * n).xxx * 0.1 + KI * s; }
float a3(float s, half3 h) { struct P { half3 m; int q; }; P p; p.m = h; p.q = 2; return max(p.m.y, p.q) * 0.1 + (s > 0.5 ? p.m.x : half(0.7)) * s; }

//@ mixed_int_widths
uint2 a1(uint u, int64_t3 l) { uint64_t r = u - l.x; return uint2((uint)r, (uint)(r >> 32)); }
uint3 a2(uint16_t3 w, int3 i) { return (w - i) / 2; }
uint16_t3 a3(uint16_t3 w, int16_t3 j) { return (w - j) / 2 + (~w >> 1); }
uint2 a4(int64_t3 l, uint3 u) { uint64_t3 r = max(l, u) / 3; return uint2((uint)r.y, (uint)(r.y >> 32)); }
