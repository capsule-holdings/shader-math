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
