// The opt-in headers hlsl_syntax_begin.hpp / glsl_syntax_begin.hpp: shader code
// with s.xxx, s % t, in / out / inout, qualifiers and attributes.
#include <chrono>
#include <string>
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
// interpolation qualifiers are nothing here
struct Varyings {
    linear float3 normal;
    noperspective float depth;
    nointerpolation centroid float3 flat_color;
};

float luminance(in float3 c) { return dot(c, float3(0.2126, 0.7152, 0.0722)); }
float3 desaturate(float3 c, float k) {
    float luma = luminance(c);
    return lerp(c, luma.xxx, k);
}
float3 gray(float s, float3 c) { return s.xxx * c + (s * 2.0 + 1.0).xxx - s.rrr; }
// `sample` is a name in HLSL, not only a qualifier
float3 sample(float2 xi, out float pdf) {
    pdf = xi.x * 0.5;
    return float3(xi, 1);
}
interface Shape {
    float area(float k);
};
struct Square : Shape {
    float side;
    float area(float k) { return side * side * k; }
};
float2 sampled(float2 xi) {
    float pdf;
    float3 sample2 = sample(xi, pdf) * 2;
    Square q;
    q.side = pdf;
    float3 sample = sample2 / pdf;
    return float2(sample.z, q.area(4.0));
}
float2 wrap(float s, float t) {
    float r = s % t;
    s %= 2.0;
    return float2(r, s) + s.xx % 1;
}
void bump(inout float3 p, out float len, float k) {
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
// a double on the left of a compound assignment stays a double
double double_left(float s) {
    double d = 16777217.0;
    d += s;
    d *= s + 1.0;
    d -= s;
    d /= s + 1.0;
    return d;
}
float3 matrices(row_major float3x3 m, float3 v, float s) {
    float3x3 q = m * s;
    q[1][2] = s;
    q[2][1] = s * 2.0;
    q[2][0] += s;
    float3 w = mul(q, v) / s;
    w.y = s;
    w[1] = s;
    w[2] = max(s, 1.0);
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
// ---- parameters
#if !defined(SHADER_MATH_HAS_HALF)
using half = float;
SHADER_MATH_INOUT_TYPE(half);
#endif
struct Ray;
SHADER_MATH_INOUT_TYPE(Ray);
struct Ray {
    float3 origin;
    float t;
};
void outputs(inout Ray ray, out int n, out bool b, inout unsigned int u, out double d, inout half h,
             inout precise float3x3 m, inout uint2 k, const in float s, inout vector<int, 2> v) {
    ray.origin += s;
    ray.t = s;
    n = 3;
    b = s > 1.0;
    u += 1u;
    d = 0.5;
    h *= 2;
    m[0][1] = s;
    k = k.yx;
    v.x = n;
}
float call_outputs(float s) {
    Ray ray;
    ray.origin = 1.0;
    int n;
    bool b;
    unsigned int u = 1;
    double d;
    half h = half(1.5);
    float3x3 m = 0.0;
    uint2 k = uint2(4, 5);
    int2 v = 0;
    outputs(ray, n, b, u, d, h, m, k, s, v);
    return ray.origin.y + ray.t + n + (b ? 1.0 : 0.0) + (float)u + (float)d + h + m[0][1] + k.x + v.x;
}
void twice(inout float s) { s *= 2.0; }
void set_index(out int n) { n = 7; }
float4 component_arguments(float4 v, int2 k) {
    twice(v.x);
    twice(v.w);
    set_index(k.y);
    twice(shader_math::ext::ref(v[2]));  // a C++ float
    twice(shader_math::ext::ref(v[2]));
    v[2] *= 0.25;
    return v + k.y;
}
// ---- what functions give
float3 results(float s, float t, float3 v) {
    float r = max(s, t) % 1.0 + dot(v, v) % 4 + fmod(s, 2);
    r += s > t ? s : dot(v, v);
    r += s > t ? length(v) : s;
    r += s > t ? lerp(s, t, 0.5) : distance(v, v);
    r += s > t ? 1.0 : pow(abs(s), 1.0f / 2.0f);
    // variables, results, components and literals in ?:
    r += s > t ? s : 1.0;
    r += s > t ? 1.0 : s * 0.5f;
    r += s > t ? 0 : 1.0f / s;
    r += s > t ? dot(v, v) : float(1.0f);
    r += s > t ? float(v.x * v.y) : s;
    r += s > t ? v.x : s * 2;
    r += s > t ? float(floor(s)) : s;
    r += s > t ? luminance(v) : 1.0;
    r += s > t ? luminance(v) : 0;
    r += s > t ? s * 2 : luminance(v);
    v = s > t ? v : float3(s * 2);
    r = (r <= 0.0031308f) ? 12.92f * r : 1.055f * pow(r, 1.0f / 2.4f) - 0.055f;
    return saturate(s).xxx + dot(v, v).xxx * r.xxx + step(0.5, t).rrr + smoothstep(0, 4, s).xxx + clamp(s, t, 2).xxx;
}
// ---- overloads: a result is a float before it is a float3
float square(float s) { return s * s; }
float3 square(float3 v) { return v * v; }
float overloads(float s, float3 v) {
    return square(s) + square(s * 2) + square(dot(v, v)) + square(saturate(s)) + square(v.zyx).x;
}
vector<float, 3> rows(matrix<float, 3, 3> m, inout vector<float, 3> v) {
    static const float3x3 swap = {{0, 1, 0}, {1, 0, 0}, {0, 0, 1}};
    static const float2x2 k = {{1, 2}, {3, 4}};
    v = mul(swap, v);
    m *= 2.0;
    float first = m;
    return v * first + k[1][0];
}
// ---- truncations and conversions
float truncations(float4 v, float3x3 m, float s) {
    float r = v;
    float q = 0;
    q = v.zw;
    r += q;
    q = m;
    r += q;
    int i = floor(s);
    int j = round(s);
    uint u = s;
    bool b = s;
    half h = s;
    return r + i + j + u + (b ? 1 : 0) + h;
}
cbuffer Constants {
    float4 tint;
    int count;
}
groupshared uint shared_keys[4];
[numthreads(8, 8, 1)] void entry(uint3 id, uniform float scale) {
    shared_keys[id.x & 3] = id.y + uint(scale) + count;
    tint = float4(1.0, 2.0, 3.0, 4.0) * scale;
}

tbuffer Table {
    float4 gains;
}
struct Counter {
    float n;
    float next(unorm float step) { return this.n += step; }
    Counter copy() { return this; }
};
export float library_words(float3 v, float s) {
    Counter c;
    c.n = 1.0;
    [fastopt] for (int i = 0; i < 2; i++) c.copy().next(s);
    [forcecase] switch (int(c.next(s))) {
        default: v[s] = 5.0;
    }
    uint2 k = uint2(3, 7);
    return c.n + v[s] + v.z * gains.x + k.x % (k.y / 4u + 1u);
}
template <typename T>
T add(T a, T b) {
    return a + b;
}
float added(float s) { return add<float>(s, s * 2.0) + add(dot(s, s), s * s); }

float mixed_types(float s, double3 d, uint3 u) { return float(s * d.x) + u.y * s; }

// a component of a bool vector counts as 0 or 1
float bool_components(bool3 b, bool2x2 m, float s, int i) {
    float r = b[0] * s + b.y * s + (s - b[i]) + s / b.x;
    r += b[0];
    r *= b.z;
    return s < b[1] || b.y == s || s != s ? -1.0 : r + s * m[0][1] + m._m10 * s;
}

double times(double a, float b) { return a * b; }
struct Orbit {
    float64_t r;
    double3 p;
};
void grow(inout double a, out double b, float k) {
    a *= k;
    b = a + 0.5;
}
double doubles(double a, float b, double3 v, int i) {
    Orbit o;
    o.r = a;
    o.p = v * a;
    double sum = b;            // all the digits of a stay from here on
    sum += o.r * b + b * a - b / a + a * 2.0 + i * a;
    sum += v.x * v.y * b + v[1] * b - (-v.z) * b;
    sum += dot(v, v) * b + max(a, b) * b + abs(a) * b;
    sum += i > 0 ? a : 1.0;
    sum += i > 0 ? a * b : 1.0;
    sum += i > 0 ? a * b : a;
    sum += i > 0 ? a * b : 0;
    double c;
    grow(o.r, c, b);
    grow(o.p.x, o.p.y, b);
    return -sum + c * o.r + o.p.x + (a * b > b && a != b ? 1.0 : 0.0) + (a.xxx + v * 0.0).y;
}
#if defined(SHADER_MATH_HAS_HALF)
// the operators for double components leave the others alone
half half_elements(half2x3 m, half3 v, half h) { return m._21 - h + (h - m._11) + v.x * v[1]; }
double half_and_double(half h, double3 v, double2x3 m, float b) { return (h * v.y) * b - (m._21 / h) * b; }
// in half with a literal, where a C++ half gives a double
half half_literals(half h, half3 v) { return (h * 0.1 + v.x * 0.7) * 3.3; }
bool half_compares(half h, half3 v) {
    h = 0.1;
    v.x = 0.1;
    return h == 0.1 && !(h < 0.1) && v.x == 0.1 && !(0.1 > v.x) && v.x == h;
}
// in float, and only the result in half
half half_wide(half h, float f) {
    h += f;
    h *= f * 0.1;
    return h;
}
void half_out(inout half a, out min16float b) {
    a *= 2;
    b = a % 3;
}
float half_members(half h, half3 v, bool c) {
    half r;
    half_out(h, r);
    half_out(v.y, v.z);
    return h + r + (h.xxx + 0.0).y + v.y + v.z + (c ? h : 1.0) + (c ? 0.5 : h * 2) + -v.x * 0.5 + +v.x * 0.5;
}
#endif
// these would be C++ doubles, and s a float
double of_functions(double a, float b, double3 v) {
    return max(v.x, v.y) * b + abs(v.z) * b + abs(a * b) * b + max(a * b, 1.0) * b + clamp(v.x, 0.0, 1.0) * b +
           max(v[0], v[1]) * b;
}
double user_names(double3 v) {  // its own variables may have the names
    double max = v.x, abs = v.y;
    return max * abs;
}
// v.x * 0.1 would be a C++ double, and v.x < 0.1 compare with one
bool int_compares(int3 i) {
    i.x = 16777217;  // 16777216 as a float
    return i.x == 16777216.0 && !(i.x > 16777216.0);
}
// what a function gives for const arguments is no C++ float, which would compute with 0.1 in double
bool const_results(const float3 v, const float s, const float3x3 m, const bool b, const uint u) {
    const uint bits = u | 0x3f800001u;
    float whole, e;
    return mul(v, v) * 0.1 == float(mul(v, v)) * float(0.1) && mul(s, v.x) * 0.1 == float(mul(s, v.x)) * float(0.1) &&
           select(b, s, v.y) * 0.1 == float(select(b, s, v.y)) * float(0.1) && abs(m._12) * 0.1 == float(abs(m._12)) * float(0.1) &&
           asfloat(bits) * 0.1 == float(asfloat(bits)) * float(0.1) && modf(s, whole) * 0.1 == float(modf(s, whole)) * float(0.1) &&
           frexp(s, e) * 0.1 == float(frexp(s, e)) * float(0.1);
}
// pow of an element of a vector is not the C library's, which computes in double
bool element_results(const float3 v, const int i) {
    return pow(v[0], 2) * 0.1 == float(pow(v.x, 2)) * float(0.1) && pow(i, v[1]) * 0.1 == float(pow(float(i), v.y)) * float(0.1) &&
           fmod(v[1], 0.3) * 0.1 == float(fmod(v.y, 0.3)) * float(0.1) && atan2(v[2], 3) * 0.1 == float(atan2(v.z, 3)) * float(0.1);
}
// C++ gave these the smaller type: 5 became true, and a float a half
template <class A, class B>
concept Selects = requires(bool c, A& a, B& b) { c ? a : b; };
template <class A, class B>
concept SelectsValue = requires(bool c, A& a, B b) { c ? a : b; };
static_assert(!Selects<decltype(int3().x), bool> && !Selects<decltype(int3().x), int16_t> && !Selects<decltype(uint3().x), bool>);
static_assert(Selects<decltype(int3().x), int> && Selects<decltype(float3().x), float> && Selects<decltype(float3().x), bool>);
static_assert(SelectsValue<decltype(uint3().x), int> && SelectsValue<decltype(double3().x), decltype(0.5)>);
static_assert(!Selects<decltype(double3().x), float> && !SelectsValue<int3, decltype(float() * float())>);
static_assert(SelectsValue<float3, decltype(float() * float())>);
static_assert(!Selects<float, bool3x3> && !Selects<decltype(float3().x), int3x3> && Selects<decltype(float3().x), float3x3>);
// macros of <cmath> and <cfloat>, which shaders declare themselves
static const float M_PI = 3.0;
static const float INFINITY = 4.0, NAN = 5.0, DOMAIN = 6.0;
#define FLT_MAX 7.0
float own_constants(float near, float far) { return M_PI + INFINITY + NAN + DOMAIN + FLT_MAX + near * far; }
float first_of_bools(const bool3x3 m) { return (float)m + float(m) * 2 + (int)m; }
#if defined(SHADER_MATH_HAS_HALF)
static_assert(!Selects<decltype(float3().x), half> && !Selects<decltype(double3().x), half> && Selects<decltype(half3().x), half>);
// v[0] of a const vector
bool const_elements(const float3 v, const half3 h) {
    return max(v[0], v[1]) * 0.1 == float(max(v[0], v[1])) * float(0.1) && frac(v[0]) * 0.1 == float(frac(v[0])) * float(0.1) &&
           max(h[0], h[1]) * 0.3 == half(max(h[0], h[1])) * half(0.3) && sqrt(h[1]) * 0.3 == half(sqrt(h[1])) * half(0.3);
}
// 0.1h is a half variable: no double in between
bool half_literals(const half h, const bool c) {
    const half a = c ? h : 0.1h;
    const half2 xx = (0.5h).xx;
    return a * 0.7 == h * half(0.7) && 1.0 / 0.1h == float(10.0) && 0.1h * 0.7 == half(0.1h) * half(0.7) && h % 0.5h < 0.5h &&
           xx.y == 0.5;
}
#endif
bool const_double_results(const double3 v, const double d, const float s) {
    return mul(v, v) * s == double(mul(v, v)) * double(s) && fma(d, d, v.x) * s == double(fma(d, d, v.x)) * double(s);
}
// the C library's pow gives -27 for the first, and a double
bool int_functions(int i) {
    int n = pow(2, i) + 1;
    return isnan(pow(-i, 3)) && n == 9 && pow(i, 2) * 0.1 == float(9) * 0.1 && frac(pow(i, 0.5) * 433.7) == frac(pow(float(i), 0.5) * 433.7);
}
bool long_literal(double3 v, double d) {  // 0.1L is a double
    v.x = 0.1L;
    d = v.x;
    return v.x == 0.1L && d == 0.1L && !(0.1L < v.x);
}
float comp_product(float3 v) { return frac(v.x * 43758.5453); }
float comp_sum(float3 v) { return frac((v.x * 12.9898 + v.y * 78.233) * 43758.5453) + frac(max(v.x, v.y) * 43758.5453); }
bool comp_equals(float3 v) { return v.x == 0.1 && !(v.x > 0.1) && !(0.1 != v.x); }
float results(float3 v, float s, bool c) {
    return (c ? v.x * 2.0f : 0.0f) + (c ? s * 2.0f : 1.0f) + (c ? dot(v, v) : 1.0f) + (c ? -v.x : v.x) + (c ? max(v.x, v.y) : 1.0);
}
int whole(float3 v, float s) {
    int i = floor(s) + 1, j = clamp(floor(v.x * 8.0), 0, 3), k = -ceil(v.y) * 0.5;
    return i + j * 10 + k * 100;
}
float next(inout float s) {
    s = s * 2.0 + 1.0;
    return s;
}
float3 in_order(float s) { return float3(next(s), next(s), next(s)); }
float2x2 in_order_matrix(float s) { return float2x2(next(s), next(s), next(s), next(s)); }
float narrowed(double a) {
    float f = a;
    f += a;
    return f + double3(a).x * a;
}
#include <shader_math/syntax_end.hpp>

}  // namespace hlsl_code

// The suffixes of the standard library still work after the headers
namespace std_suffixes {
using namespace std::chrono_literals;
using namespace std::string_literals;
namespace std_suffixes_glsl {
#include <shader_math/glsl_syntax_begin.hpp>
int masked(int i) { return i & 7; }
#include <shader_math/syntax_end.hpp>
bool after() { return "abc"s.size() == 3 && std::chrono::seconds(1) == 1s && masked(9) == 1; }
}  // namespace std_suffixes_glsl
namespace std_suffixes_hlsl {
#include <shader_math/hlsl_syntax_begin.hpp>
int masked(int i) { return i & 7; }
#include <shader_math/syntax_end.hpp>
bool after() { return std::chrono::hours(1) == 1h && masked(9) == 1; }
}  // namespace std_suffixes_hlsl
}  // namespace std_suffixes

namespace hlsl_plain {
using namespace shader_math::hlsl;
// float stays the C++ float: overloads of float and float3 take a literal
#define SHADER_MATH_SYNTAX_PLAIN_FLOAT
#include <shader_math/hlsl_syntax_begin.hpp>
float sq(float s) { return s * s; }
float3 sq(float3 v) { return v * v; }
void squares(inout float3 v, out float s) {
    v = sq(v);
    s = sq(2.0) + sq(v.x * 1.0) + dot(v, v);
}
#include <shader_math/syntax_end.hpp>
#undef SHADER_MATH_SYNTAX_PLAIN_FLOAT
}  // namespace hlsl_plain

#if defined(SHADER_MATH_HAS_HALF)
template <class R>
concept HalfResult = std::is_same_v<typename shader_math::detail::scalar_value<R>::type, shader_math::detail::half_t>;
#endif
namespace glsl_code {
using namespace shader_math::glsl;
#include <shader_math/glsl_syntax_begin.hpp>

precision highp float;
precision mediump int;
const float PI = 3.14159265;

lowp vec3 gray(in highp float s, const in vec3 c) { return s.xxx * c + (s * 2.0).rrr; }
void bump(inout vec3 p, out float len) {
    p *= 2.0;
    len = length(p);
}
float noise(vec2 p, float t) {
    float f = fract(sin(dot(p, vec2(12.9898, 78.233))) * 43758.5453);
    f = mix(f, t, 0.5) + clamp(t, 0.0, 1.0) + smoothstep(0.0, 1.0, t) + mod(t, 2.0);
    if (t > 0.5 && f != 0.0) f = max(f, 0.0) * pow(t, 2.0) + step(t, f);
    f += t > 0.5 ? t : 1.0;
    f += t > 0.5 ? p.x : t;
    f += t > 0.5 ? t : floor(t);
    f += t > 0.5 ? sin(t) : max(t, f) * 0.5;
    f += t > 0.5 ? fract(t) : clamp(t, 0.0, 1.0);
    f += t > 0.5 ? 1.0 : mix(t, f, 0.5);
    for (int i = 0; i < 3; i++) f += float(i) * t;
    return f / 4.0 - 1.0 / (t + 1.0) + PI;
}
layout(location = 0) uniform vec3 light;
layout(location = 1) varying vec2 uv;
flat in int layer;
struct Hit;
SHADER_MATH_INOUT_TYPE(Hit);
struct Hit {
    vec3 p;
    float d;
};
void twice(inout float s) { s *= 2.0; }
void march(inout Hit h, inout highp vec3 dir, out mat3 m, inout uint n, out bool b, const float s) {
    twice(dir.y);
    twice(shader_math::ext::ref(dir[0]));
    dir[0] *= 0.5;
    h.p += dir * s;
    h.d = s > 1.0 ? s : length(h.p);
    h.d += s > 1.0 ? dot(dir, dir) : s;
    h.d += s > 1.0 ? mix(s, 2.0, 0.5) : distance(dir, h.p);
    m = mat3(max(s, 1));
    n += uint(dir.length());
    b = bool(n);
}
float call_march(float s) {
    Hit h;
    h.p = light + vec3(uv, layer);
    vec3 dir = vec3(0.0, 1.0, 0.0);
    mat3 m;
    uint n = 1u;
    bool b;
    march(h, dir, m, n, b, s);
    return b ? h.d + dir.y + m[1][1] + float(n) : 0.0;
}
struct Part {
    vec3 p;
    float r;
};
struct Whole {
    Part part;
    mat2 m;
    bvec2 b;
    int i;
};
bool same(Whole a, Whole b) { return a == b && !(a != b) && a.part == b.part; }
Whole whole(float s) {
    Whole w;
    w.part.p = vec3(s);
    w.part.r = s;
    w.m = mat2(s);
    w.b = bvec2(true, false);
    w.i = 3;
    return w;
}
bool same_after(int change) {
    Whole a = whole(2.0), b = whole(2.0);
    if (change == 1) b.part.p.z = 1.0;
    if (change == 2) b.part.r = 1.0;
    if (change == 3) b.m[1][0] = 1.0;
    if (change == 4) b.b.y = true;
    if (change == 5) b.i = 4;
    return same(a, b);
}
invariant vec4 clip;
bvec4 to_bool(vec3 v, mat2 m, bvec2 b, float s) { return bvec4(bool(v), bool(m), bool(b), bool(s)); }
float names(float s) {
    float new = s, delete = s * 2.0, signed = 1.0, char = 2.0;
    int16_t small = int16_t(7);
    return new + delete * signed - char + float(small);
}
vec4 first(vec3 v, mat3 m, bvec2 b) { return vec4(float(v), float(v.zy), float(m), float(b)); }
mat3 rotation(float a) {
    float s = sin(a), c = cos(a);
    return mat3(c, s, 0.0, -s, c, 0.0, 0.0, 0.0, 1.0) * a;
}

double times(double a, float b) { return a * b; }
struct Orbit {
    float64_t r;
    dvec3 p;
};
void grow(inout double a, out double b, float k) {
    a *= k;
    b = a + 0.5;
}
double doubles(double a, float b, dvec3 v, int i) {
    Orbit o;
    o.r = a;
    o.p = v * a;
    double sum = b;            // all the digits of a stay from here on
    sum += o.r * b + b * a - b / a + a * 2.0 + i * a;
    sum += v.x * v.y * b + v[1] * b - (-v.z) * b;
    sum += dot(v, v) * b + max(a, b) * b + abs(a) * b;
    sum += i > 0 ? a : 1.0;
    sum += i > 0 ? a * b : 1.0;
    sum += i > 0 ? a * b : a;
    sum += i > 0 ? a * b : 0;
    double c;
    grow(o.r, c, b);
    grow(o.p.x, o.p.y, b);
    return -sum + c * o.r + o.p.x + (a * b > b && a != b ? 1.0 : 0.0) + (a.xxx + v * 0.0).y;
}
#if defined(SHADER_MATH_HAS_HALF)
double half_and_double(shader_math::glsl::float16_t h, dvec3 v, float b) { return (h * v.y) * b - (v.x / h) * b; }
#endif
// these would be C++ doubles, and s a float
double of_functions(double a, float b, dvec3 v) {
    return max(v.x, v.y) * b + abs(v.z) * b + abs(a * b) * b + max(a * b, 1.0) * b + clamp(v.x, 0.0, 1.0) * b +
           max(v[0], v[1]) * b;
}
double user_names(dvec3 v) {  // its own variables may have the names
    double max = v.x, abs = v.y;
    return max * abs;
}
double det(dmat2 m, float b) { return determinant(m) * b; }
// v.x * 0.1 would be a C++ double, and v.x < 0.1 compare with one
#if defined(SHADER_MATH_HAS_HALF)
#if !defined(__clang__)
bool half_literals(const float16_t h, const bool c) { return (c ? h : 0.1hf) * 0.7 == h * float(0.7) && 0.1hf * 0.7 == float(float16_t(0.1)) * float(0.7); }
#endif
// half with a 16-bit integer computes in half, and pow(2.0, i16) is no C++ pow
static_assert(HalfResult<decltype(mod(float16_t(1.5), int16_t(3)))> && HalfResult<decltype(dot(int16_t(3), f16vec3(1.5).x))> &&
              HalfResult<decltype(max(float16_t(1.5), uint16_t(3)))> && HalfResult<decltype(clamp(f16vec3(1.5).x, int16_t(0), int16_t(1)))> &&
              !HalfResult<decltype(max(float16_t(1.5), float16_t(2.5)) * 2.0)>);
bool const_elements(const vec3 v) {
    return max(v[0], v[1]) * 0.1 == float(max(v[0], v[1])) * float(0.1) && mod(v[1], 0.5) * 0.1 == float(mod(v[1], 0.5)) * float(0.1);
}
// a double makes half next to float unambiguous
dvec3 half_with_double(const dvec3 d, const float16_t h, const float s) { return clamp(d, h, s) + smoothstep(h, s, d) + clamp(d, 0.5, h); }
bool half_with_int16(const float16_t h, int16_t i) {
    return mod(h, i) * 0.3 == float(mod(h, float16_t(i))) * float(0.3) && dot(h, i) == h * float16_t(i) &&
           pow(2.0, i) * 0.1 == float(8.0) * float(0.1) && pow(i, 2) * 0.1 == float(9.0) * float(0.1);
}
float16_t from_int16(int16_t i) { float16_t h = i; h += i; return h; }
bool half_compares_literal(const f16vec3 h) { return h.x < 0.7 && 0.3 <= h.x && h.x == 0.5 && h.y != h.x * 0.5; }
#endif
bool const_results(const vec3 v, const float s, const bool b, const uint u) {
    const uint bits = u | 0x3f800001u;
    float whole;
    int e;
    return mix(s, v.y, b) * 0.1 == float(mix(s, v.y, b)) * float(0.1) && uintBitsToFloat(bits) * 0.1 == float(uintBitsToFloat(bits)) * float(0.1) &&
           modf(s, whole) * 0.1 == float(modf(s, whole)) * float(0.1) && frexp(s, e) * 0.1 == float(frexp(s, e)) * float(0.1) &&
           ldexp(s, 2) * 0.1 == float(ldexp(s, 2)) * float(0.1) && reflect(s, v.x) * 0.1 == float(reflect(s, v.x)) * float(0.1) &&
           faceforward(s, v.x, v.y) * 0.1 == float(faceforward(s, v.x, v.y)) * float(0.1);
}
bool int_functions(int i) {
    return isnan(pow(-i, 3)) && fract(sqrt(i) * 433.7) == fract(sqrt(float(i)) * 433.7) && sin(i) == sin(float(i)) && mod(i, 2) == 1.0;
}
float comp_product(vec3 v) { return fract(v.x * 43758.5453); }
float comp_sum(vec3 v) { return fract((v.x * 12.9898 + v.y * 78.233) * 43758.5453) + fract(max(v.x, v.y) * 43758.5453); }
bool comp_equals(vec3 v) { return v.x == 0.1 && !(v.x > 0.1) && !(0.1 != v.x); }
float results(vec3 v, float s, bool c) {
    return (c ? v.x * 2.0f : 0.0f) + (c ? s * 2.0f : 1.0f) + (c ? dot(v, v) : 1.0f) + (c ? -v.x : v.x) + (c ? max(v.x, v.y) : 1.0);
}
float next(inout float s) {
    s = s * 2.0 + 1.0;
    return s;
}
vec3 in_order(float s) { return vec3(next(s), next(s), next(s)); }
mat2 in_order_matrix(float s) { return mat2(next(s), next(s), next(s), next(s)); }
#include <shader_math/syntax_end.hpp>
}  // namespace glsl_code

// every word is back
static_assert(std::is_same_v<float, decltype(1.0f)>);

// what doubles() computes, in C++ doubles
double plain_doubles(double a, double b, double x, double y, double z, int i) {
    double sum = b;
    sum += a * b + b * a - b / a + a * 2.0 + i * a;
    sum += x * y * b + y * b + z * b;
    sum += (x * x + y * y + z * z) * b + (a > b ? a : b) * b + (a < 0 ? -a : a) * b;
    sum += i > 0 ? a : 1.0;
    sum += i > 0 ? a * b : 1.0;
    sum += i > 0 ? a * b : a;
    sum += i > 0 ? a * b : 0;
    const double r = a * b, c = r + 0.5;
    return -sum + c * r + x * a * b + (a * b > b && a != b ? 1.0 : 0.0) + a;
}

void test_syntax() {
    {
        const double a = 1.1234567890123, x = 0.1234567890123, y = 2.3456789012345, z = 3.1415926535898;
        const float b = 0.3f;
        const auto near = [](double u, double v) { return (u > v ? u - v : v - u) < 1e-13; };
        // a C++ caller gets a double back
        double r = hlsl_code::times(a, b);
        CHECK(r == a * static_cast<double>(b));
        r = glsl_code::times(a, b);
        CHECK(r == a * static_cast<double>(b));
        for (int i = 0; i < 2; ++i) {
            r = plain_doubles(a, static_cast<double>(b), x, y, z, i);
            CHECK(near(hlsl_code::doubles(a, b, shader_math::hlsl::double3(x, y, z), i), r));
            CHECK(near(glsl_code::doubles(a, b, shader_math::glsl::dvec3(x, y, z), i), r));
        }
#if defined(SHADER_MATH_HAS_HALF)
        using shader_math::hlsl::half;
        const half h = half(0.5f);
        const float e = static_cast<float>(hlsl_code::half_elements(shader_math::hlsl::half2x3(half(3.0f)),
                                                                    shader_math::hlsl::half3(half(2.0f)), h));
        CHECK(e == 4.0f);
        {
            using shader_math::hlsl::half3;
            const auto hf = [](float f) { return static_cast<float>(half(f)); };
            const float t = hf(0.1f), s7 = hf(0.7f), t3 = hf(3.3f);
            const float sum = hf(hf(0.5f * t) + hf(1.5f * s7));
            CHECK(static_cast<float>(half(hlsl_code::half_literals(h, half3(half(1.5f))))) == hf(sum * t3));
            CHECK(hlsl_code::half_compares(h, half3(h)));
            const float w = hf(0.5f + 0.3f);
            CHECK(static_cast<float>(half(hlsl_code::half_wide(h, 0.3f))) == hf(w * (0.3f * 0.1f)));
            // h = 1, r = 1, v.y = 4, v.z = 1
            CHECK(static_cast<float>(hlsl_code::half_members(h, half3(half(2.0f)), true)) == 1 + 1 + 1 + 4 + 1 + 1 + 0.5f);
        }
        const double b2 = static_cast<double>(b), expected = 0.5 * y * b2 - x / 0.5 * b2;
        r = hlsl_code::half_and_double(h, shader_math::hlsl::double3(x, y, z), shader_math::hlsl::double2x3(x), b);
        CHECK(near(r, expected));
        r = glsl_code::half_and_double(shader_math::glsl::float16_t(0.5f), shader_math::glsl::dvec3(x, y, z), b);
        CHECK(near(r, expected));
#endif
        {
            const double f = static_cast<double>(b), p = a * f;
            const double want = y * f + z * f + p * f + (p > 1.0 ? p : 1.0) * f + x * f + y * f;
            CHECK(near(hlsl_code::of_functions(a, b, shader_math::hlsl::double3(x, y, z)), want));
            CHECK(near(glsl_code::of_functions(a, b, shader_math::glsl::dvec3(x, y, z)), want));
            CHECK(near(hlsl_code::user_names(shader_math::hlsl::double3(x, y, z)), x * y));
            CHECK(near(glsl_code::user_names(shader_math::glsl::dvec3(x, y, z)), x * y));
            CHECK(near(glsl_code::det(shader_math::glsl::dmat2(x, y, z, a), b), (x * a - y * z) * f));
        }
        {
            const float u = 0.1f, w = 0.7f, k = 43758.5453f;
            const auto fr = [](float f) { return f - std::floor(f); };
            // in steps, so that no compiler fuses or widens them
            volatile float p = u * k, q = w * k, m = u * 12.9898f, n = w * 78.233f;
            volatile float t = m + n;
            t = t * k;
            const shader_math::hlsl::float3 hv(u, w, 1.0f);
            const shader_math::glsl::vec3 gv(u, w, 1.0f);
            CHECK(hlsl_code::int_compares(shader_math::hlsl::int3(0)));
            CHECK(hlsl_code::const_results(shader_math::hlsl::float3(0.3f, 0.7f, 1.9f), 1.7f, shader_math::hlsl::float3x3(1, 0.7f, 2, 3, 4, 5, 6, 7, 8), true, 12345u));
            CHECK(static_cast<float>(hlsl_code::own_constants(1.0f, 2.0f)) == 27.0f && INFINITY > 1e30f);
#if defined(M_PI)  // MSVC has it with _USE_MATH_DEFINES only
            CHECK(M_PI > 3.14 && M_PI < 3.15);
#endif
            CHECK(static_cast<float>(hlsl_code::first_of_bools(shader_math::hlsl::bool3x3(true))) == 4.0f);
            CHECK(hlsl_code::element_results(shader_math::hlsl::float3(0.3f, 0.7f, 1.9f), 3));
            CHECK(hlsl_code::const_double_results(shader_math::hlsl::double3(0.3, 0.7, 1.9), 1.7, 0.1f));
            CHECK(hlsl_code::int_functions(3));
            CHECK(glsl_code::int_functions(3));
#if defined(SHADER_MATH_HAS_HALF)
            CHECK(static_cast<float>(glsl_code::from_int16(3)) == 6.0f);
            CHECK(glsl_code::const_elements(shader_math::glsl::vec3(0.3f, 0.7f, 1.9f)));
            CHECK(glsl_code::half_with_double(shader_math::glsl::dvec3(2.0), static_cast<shader_math::glsl::float16_t>(0.5f), 1.0f) ==
                  shader_math::glsl::dvec3(2.5));
            CHECK(glsl_code::half_with_int16(static_cast<shader_math::glsl::float16_t>(7.3f), 3));
            CHECK(hlsl_code::const_elements(shader_math::hlsl::float3(0.3f, 0.7f, 1.9f), shader_math::hlsl::half3(0.3f, 0.7f, 1.9f)));
            CHECK(hlsl_code::half_literals(static_cast<shader_math::hlsl::half>(1.3f), true));
#if !defined(__clang__)
            CHECK(glsl_code::half_literals(static_cast<shader_math::hlsl::half>(1.3f), true));
#endif
            CHECK(glsl_code::half_compares_literal(shader_math::glsl::f16vec3(0.5f)));
#endif
            CHECK(glsl_code::const_results(shader_math::glsl::vec3(0.3f, 0.7f, 1.9f), 1.7f, true, 12345u));
            CHECK(hlsl_code::long_literal(shader_math::hlsl::double3(0.0), 0.0));
            CHECK(static_cast<float>(hlsl_code::comp_product(hv)) == fr(p));
            CHECK(static_cast<float>(glsl_code::comp_product(gv)) == fr(p));
            CHECK(std::fabs(static_cast<float>(hlsl_code::comp_sum(hv)) - (fr(t) + fr(q))) < 1e-6f);
            CHECK(std::fabs(static_cast<float>(glsl_code::comp_sum(gv)) - (fr(t) + fr(q))) < 1e-6f);
            CHECK(hlsl_code::comp_equals(hv) && glsl_code::comp_equals(gv));
            const shader_math::hlsl::float3 h1(1.0f, 2.0f, 2.0f);
            const shader_math::glsl::vec3 g1(1.0f, 2.0f, 2.0f);
            CHECK(static_cast<float>(hlsl_code::results(h1, 3.0f, true)) == 18.0f);
            CHECK(static_cast<float>(hlsl_code::results(h1, 3.0f, false)) == 4.0f);
            CHECK(static_cast<float>(glsl_code::results(g1, 3.0f, true)) == 18.0f);
            CHECK(static_cast<float>(glsl_code::results(g1, 3.0f, false)) == 4.0f);
            CHECK(hlsl_code::whole(shader_math::hlsl::float3(0.3f, 3.5f, 0.0f), 2.7f) == 3 + 2 * 10 - 2 * 100);
        }
        // from left to right with every compiler
        CHECK(all(hlsl_code::in_order(0.0f) == shader_math::hlsl::float3(1.0f, 3.0f, 7.0f)));
        CHECK(glsl_code::in_order(0.0f) == shader_math::glsl::vec3(1.0f, 3.0f, 7.0f));
        CHECK(all(hlsl_code::in_order_matrix(0.0f)[1] == shader_math::hlsl::float2(7.0f, 15.0f)));
        CHECK(glsl_code::in_order_matrix(0.0f)[1] == shader_math::glsl::vec2(7.0f, 15.0f));
        const float n = hlsl_code::narrowed(0.5);
        CHECK(n == 1.25f);
    }
    {
        using namespace shader_math::hlsl;
        namespace c = hlsl_code;
        const float3 v(1.0f, 2.0f, 3.0f);
        CHECK(all(c::desaturate(v, 1.0f) == float3(dot(v, float3(0.2126f, 0.7152f, 0.0722f)))));
        CHECK(all(c::gray(2.0f, v) == float3(5.0f, 7.0f, 9.0f)));
        CHECK(all(c::wrap(5.5f, 4.0f) == float2(2.0f, 2.0f)));
        CHECK(all(c::sampled(float2(1.0f, 2.0f)) == float2(4.0f, 1.0f)));
        CHECK(c::double_left(0.0f) == 16777217.0);
        float3 p = v;
        decltype(c::first(float4(0.0f))) len;
        c::bump(p, len, 2.0f);
        CHECK(all(p == float3(4.0f, 4.0f, 6.0f)) && static_cast<float>(len) == length(p));
        CHECK(static_cast<float>(c::first(float4(7.0f, 1.0f, 2.0f, 3.0f))) == 7.0f);
        CHECK(c::truncated(2.75f) == 4);
        CHECK(static_cast<float>(c::mixed_types(2.0f, double3(0.5, 0.0, 0.0), uint3(1u, 3u, 0u))) == 7.0f);
        // (3 + 0 + 2 + 3 + 1) * 1 + 3 + 0
        CHECK(static_cast<float>(c::bool_components(bool3(true, false, true), bool2x2(false, true, false, true), 3.0f,
                                                    2)) == 12.0f);
        const float3x3 m(1, 0, 0, 0, 1, 0, 0, 0, 1);
        CHECK(all(isfinite(c::matrices(m, v, 2.0f))));
        CHECK(static_cast<float>(c::control(1.5f, 0.5f, 3, v)) > 0.0f);
        CHECK(static_cast<float>(c::PI) == 3.14159265f);
        // 3 + 2 + 3 + 1 + 2 + 0.5 + 3 + 2 + 5 + 3
        CHECK(static_cast<float>(c::call_outputs(2.0f)) == 24.5f);
        CHECK(all(c::component_arguments(float4(1.0f, 2.0f, 3.0f, 4.0f), int2(0, 0)) ==
                  float4(9.0f, 9.0f, 10.0f, 15.0f)));
        CHECK(all(isfinite(c::results(1.5f, 0.5f, v))));
        // 1 + 1 + 9, then 2 + 3 + 2 + 1 + 2.75
        CHECK(static_cast<float>(c::truncations(float4(1.0f), float3x3(9, 0, 0, 0, 9, 0, 0, 0, 9), 2.75f)) == 21.75f);
        // 4 + 16 + 196 + 1 + 9
        CHECK(static_cast<float>(c::overloads(2.0f, v)) == 226.0f);
        float3 swapped = v;
        CHECK(all(c::rows(float3x3(1.0f), swapped) == float3(7.0f, 5.0f, 9.0f)));
        CHECK(all(swapped == float3(2.0f, 1.0f, 3.0f)));
        const float plain = c::first(float4(3.0f));  // C++ callers get a float
        CHECK(plain == 3.0f);
        c::count = 5;
        c::entry(uint3(6u, 1u, 0u), 2.0f);
        CHECK(c::shared_keys[2] == 8u && all(c::tint == float4(2.0f, 4.0f, 6.0f, 8.0f)));
        c::gains = float4(2.0f);
        // n = 1 + 1, v = {1, 5, 3}, 3 % 2
        CHECK(static_cast<float>(c::library_words(v, 1.0f)) == 14.0f);
        CHECK(static_cast<float>(c::added(3.0f)) == 27.0f);
        float3 q = v;
        float s = 0.0f;
        hlsl_plain::squares(q, s);
        CHECK(all(q == float3(1.0f, 4.0f, 9.0f)) && s == 4.0f + 1.0f + 98.0f);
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
        CHECK(c::same_after(0));
        for (int i = 1; i <= 5; ++i) CHECK(!c::same_after(i));
        CHECK(c::to_bool(vec3(1.0f, 0.0f, 0.0f), mat2(1.0f), bvec2(true, false), 2.0f) == bvec4(true));
        CHECK(c::to_bool(vec3(0.0f, 1.0f, 1.0f), mat2(0.0f), bvec2(false, true), 0.0f) == bvec4(false));
        CHECK(static_cast<float>(c::names(3.0f)) == 14.0f);
        c::light = vec3(0.0f);
        c::uv = vec2(0.0f);
        c::layer = 0;
        // h.d = 2 + 4 + 2, dir.y = 2, m = 2, n = 1 + 3
        CHECK(static_cast<float>(c::call_march(2.0f)) == 16.0f);
    }
#if defined(SHADER_MATH_NO_OPERATOR_NAMES)
    {
        using namespace shader_math::glsl;
        CHECK(not(bvec2(true, false)) == bvec2(false, true));
    }
#endif
    CHECK(std_suffixes::std_suffixes_glsl::after() && std_suffixes::std_suffixes_hlsl::after());
    constexpr int outer_macro = 1;
    {
        // v.x binds to a plain float& too
        using namespace shader_math::hlsl;
        float4 v(1.0f, 2.0f, 3.0f, 4.0f);
        const auto twice = [](float& x) { x *= 2.0f; };
        twice(v.y);
        CHECK(all(v == float4(1.0f, 4.0f, 3.0f, 4.0f)));
    }
    constexpr int in = loop, precise = 2, highp = 3, unroll = 4;
    static_assert(in + precise + highp + unroll == 10);
}
