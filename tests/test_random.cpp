// Randomized differential tests: every backend against a plain-float (or
// double) model on seeded inputs, complementing the hand-picked values in
// the other files.
//
// Single-rounding operations (+ - * /, sqrt, rounding, min / max,
// comparisons, swizzles, transpose) must match the model bit for bit.
// Inner products (dot, mul, glsl *) are checked against a double model with
// the standard error bound n * eps * sum|a_i * b_i| (fmadd vs mul + add only
// moves the result within it). On failure the seed, iteration and inputs
// are printed so the case can be replayed.
//
// The generator is splitmix64 with an explicit float mapping: the standard
// <random> distributions are implementation-defined, which would give each
// standard library different inputs.
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>

#include <shader_math/shader_math.hpp>

#include "framework.hpp"

namespace {

constexpr std::uint64_t kSeed = 0x5eed5ade12345678ull;
constexpr int kIters = 2000;

struct Rng {
    std::uint64_t s;
    std::uint64_t next() {
        std::uint64_t z = (s += 0x9e3779b97f4a7c15ull);
        z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ull;
        z = (z ^ (z >> 27)) * 0x94d049bb133111ebull;
        return z ^ (z >> 31);
    }
    // uniform in [0, 1) with 24 random bits
    float unit() { return static_cast<float>(next() >> 40) * 0x1.0p-24f; }
    // mostly wide-range magnitudes, with values that stress rounding and
    // signed zero mixed in
    float value() {
        const std::uint64_t pick = next() % 16;
        const float sign = (next() & 1) ? -1.0f : 1.0f;
        switch (pick) {
            case 0: return sign * 0.0f;
            case 1: return sign * (static_cast<float>(next() % 64) + 0.5f);  // exact halves
            case 2: return sign * (8388608.0f + static_cast<float>(next() % 16));  // 2^23 + k
            case 3: return sign * 0.49999997f;
            default: {
                const float e = unit() * 16.0f - 8.0f;  // 2^-8 .. 2^8
                return sign * std::exp2(e) * (1.0f + unit());
            }
        }
    }
    // nonzero divisor
    float divisor() {
        float v = value();
        while (v == 0.0f) v = value();
        return v;
    }
};

bool same_bits(float a, float b) {
    if (std::isnan(a) || std::isnan(b)) return std::isnan(a) && std::isnan(b);
    std::uint32_t ua;
    std::uint32_t ub;
    std::memcpy(&ua, &a, sizeof(ua));
    std::memcpy(&ub, &b, sizeof(ub));
    return ua == ub;
}

// |got - want| <= n * eps * sum|terms| (+ a tiny absolute floor)
bool within_dot_bound(float got, double want, double abs_terms, int n) {
    const double bound = n * 0x1.0p-23 * abs_terms + 1e-30;
    return std::fabs(static_cast<double>(got) - want) <= bound;
}

void report(const char* what, int iter, const float* in, int n_in) {
    std::printf("FAIL random %s: seed=0x%llx iter=%d inputs:", what,
                static_cast<unsigned long long>(kSeed), iter);
    for (int i = 0; i < n_in; ++i) std::printf(" %a", static_cast<double>(in[i]));
    std::printf("\n");
}

void test_vector_exact() {
    using namespace shader_math::hlsl;
    Rng rng{kSeed};
    bool ok = true;
    for (int it = 0; it < kIters && ok; ++it) {
        float a[4];
        float b[4];
        for (int i = 0; i < 4; ++i) {
            a[i] = rng.value();
            b[i] = rng.divisor();
        }
        const float4 va(a[0], a[1], a[2], a[3]);
        const float4 vb(b[0], b[1], b[2], b[3]);
        const float4 add = va + vb;
        const float4 sub = va - vb;
        const float4 mul = va * vb;
        const float4 div = va / vb;
        const float4 sq = sqrt(abs(va));
        const float4 fl = floor(va);
        const float4 ce = ceil(va);
        const float4 tr = trunc(va);
        const float4 ro = round(va);
        const float4 mn = min(va, vb);
        const float4 mx = max(va, vb);
        const bool4 lt = va < vb;
        const bool4 eq = va == va;
        const float4 sw = va.wzxy;
        for (int i = 0; i < 4 && ok; ++i) {
            ok = same_bits(add[i], a[i] + b[i]) && same_bits(sub[i], a[i] - b[i]) &&
                 same_bits(mul[i], a[i] * b[i]) && same_bits(div[i], a[i] / b[i]) &&
                 same_bits(sq[i], std::sqrt(std::fabs(a[i]))) &&
                 same_bits(fl[i], std::floor(a[i])) && same_bits(ce[i], std::ceil(a[i])) &&
                 same_bits(tr[i], std::trunc(a[i])) && same_bits(ro[i], std::nearbyint(a[i])) &&
                 mn[i] == (b[i] < a[i] ? b[i] : a[i]) && mx[i] == (a[i] < b[i] ? b[i] : a[i]) &&
                 lt[i] == (a[i] < b[i]) && eq[i];
        }
        const int perm[4] = {3, 2, 0, 1};
        for (int i = 0; i < 4 && ok; ++i) ok = same_bits(sw[i], a[perm[i]]);
        if (!ok) {
            const float in[8] = {a[0], a[1], a[2], a[3], b[0], b[1], b[2], b[3]};
            report("vector exact ops", it, in, 8);
        }
    }
    CHECK(ok);

    // glsl::roundEven is the only GLSL-only rounding spelling
    Rng rng2{kSeed ^ 1};
    bool even_ok = true;
    for (int it = 0; it < kIters && even_ok; ++it) {
        const float x = rng2.value();
        const float r = shader_math::glsl::roundEven(shader_math::glsl::vec2(x, x))[0];
        even_ok = same_bits(r, std::nearbyint(x));
        if (!even_ok) report("roundEven", it, &x, 1);
    }
    CHECK(even_ok);
}

void test_dot_and_products() {
    using namespace shader_math::hlsl;
    Rng rng{kSeed ^ 2};
    bool ok = true;
    for (int it = 0; it < kIters && ok; ++it) {
        float m[16];
        float v[4];
        for (float& x : m) x = rng.value();
        for (float& x : v) x = rng.value();
        const float4x4 hm(m[0], m[1], m[2], m[3], m[4], m[5], m[6], m[7], m[8], m[9], m[10],
                          m[11], m[12], m[13], m[14], m[15]);  // row-major
        const float4 hv(v[0], v[1], v[2], v[3]);

        // dot
        double want = 0.0;
        double terms = 0.0;
        for (int i = 0; i < 4; ++i) {
            want += static_cast<double>(m[i]) * v[i];
            terms += std::fabs(static_cast<double>(m[i]) * v[i]);
        }
        ok = within_dot_bound(dot(hm[0], hv), want, terms, 4);

        // mul(m, v) / mul(v, m) and the GLSL spelling of the same products
        shader_math::glsl::mat4 gm;
        for (int r = 0; r < 4; ++r)
            for (int c = 0; c < 4; ++c) gm[c][r] = m[r * 4 + c];
        const shader_math::glsl::vec4 gv(v[0], v[1], v[2], v[3]);
        const float4 mv = mul(hm, hv);
        const float4 vm = mul(hv, hm);
        const shader_math::glsl::vec4 gmv = gm * gv;
        const shader_math::glsl::vec4 gvm = gv * gm;
        for (int r = 0; r < 4 && ok; ++r) {
            double w_mv = 0.0;
            double t_mv = 0.0;
            double w_vm = 0.0;
            double t_vm = 0.0;
            for (int k = 0; k < 4; ++k) {
                w_mv += static_cast<double>(m[r * 4 + k]) * v[k];
                t_mv += std::fabs(static_cast<double>(m[r * 4 + k]) * v[k]);
                w_vm += static_cast<double>(v[k]) * m[k * 4 + r];
                t_vm += std::fabs(static_cast<double>(v[k]) * m[k * 4 + r]);
            }
            ok = within_dot_bound(mv[r], w_mv, t_mv, 4) && within_dot_bound(vm[r], w_vm, t_vm, 4) &&
                 within_dot_bound(gmv[r], w_mv, t_mv, 4) &&
                 within_dot_bound(gvm[r], w_vm, t_vm, 4);
        }

        // mul(m, m), transpose (exact)
        const float4x4 mm = mul(hm, hm);
        const float4x4 tp = transpose(hm);
        for (int r = 0; r < 4 && ok; ++r)
            for (int c = 0; c < 4 && ok; ++c) {
                double w = 0.0;
                double t = 0.0;
                for (int k = 0; k < 4; ++k) {
                    w += static_cast<double>(m[r * 4 + k]) * m[k * 4 + c];
                    t += std::fabs(static_cast<double>(m[r * 4 + k]) * m[k * 4 + c]);
                }
                ok = within_dot_bound(mm[r][c], w, t, 4) && same_bits(tp[r][c], m[c * 4 + r]);
            }

        if (!ok) {
            float in[20];
            std::memcpy(in, m, sizeof(m));
            std::memcpy(in + 16, v, sizeof(v));
            report("dot / mul / glsl *", it, in, 20);
        }
    }
    CHECK(ok);
}

// inverse on diagonally dominant matrices (well conditioned): A * A^-1 ~ I
void test_inverse() {
    using namespace shader_math::hlsl;
    Rng rng{kSeed ^ 3};
    bool ok = true;
    for (int it = 0; it < kIters && ok; ++it) {
        float m[16];
        for (int r = 0; r < 4; ++r)
            for (int c = 0; c < 4; ++c)
                m[r * 4 + c] = (r == c) ? 8.0f + 4.0f * rng.unit() : rng.unit() * 2.0f - 1.0f;
        const float4x4 a(m[0], m[1], m[2], m[3], m[4], m[5], m[6], m[7], m[8], m[9], m[10], m[11],
                         m[12], m[13], m[14], m[15]);
        const float4x4 p = mul(a, shader_math::ext::inverse(a));
        for (int r = 0; r < 4 && ok; ++r)
            for (int c = 0; c < 4 && ok; ++c) ok = std::fabs(p[r][c] - (r == c ? 1.0f : 0.0f)) < 1e-5f;
        if (!ok) report("inverse", it, m, 16);
    }
    CHECK(ok);
}

// f32tof16: the largest half no further from 0 than x
std::uint32_t half_toward_zero(float x) {
    const std::uint32_t sign = std::signbit(x) ? 0x8000u : 0u;
    const double a = std::fabs(static_cast<double>(x));
    if (x != x) return sign | 0x7FFFu;
    if (std::isinf(x)) return sign | 0x7C00u;
    if (a >= 65504.0) return sign | 0x7BFFu;
    const int e = a < 0x1p-14 ? -14 : std::ilogb(a);
    return sign + (static_cast<std::uint32_t>(e + 14) << 10) + static_cast<std::uint32_t>(std::ldexp(a, 10 - e));
}

// fmod, ldexp, the half conversions and the 4x8 packing on registers against
// their scalar definitions, bit for bit; any float, including subnormals,
// infinities and NaN
void test_register_paths() {
    using namespace shader_math;
    using shader_math::detail::half_bits;
    using shader_math::detail::int_lane;
    Rng rng{kSeed ^ 4};
    const auto same = [](float x, float y) {
        return std::memcmp(&x, &y, sizeof(x)) == 0 || (x != x && y != y);
    };
    const auto any_float = [&rng] {
        const auto u = static_cast<std::uint32_t>(rng.next() >> 32);
        float f;
        std::memcpy(&f, &u, sizeof(f));
        return f;
    };
    bool ok = true;
    for (int it = 0; it < 20 * kIters && ok; ++it) {
        float a[4], b[4];
        for (int i = 0; i < 4; ++i) {
            // arbitrary bits, or a next to a multiple of b
            const bool near = (it & 1) != 0;
            b[i] = near ? rng.unit() + 1e-3f : any_float();
            a[i] = near ? b[i] * static_cast<float>(static_cast<int>(rng.unit() * 2000.0f) - 1000) : any_float();
            if (near && (it & 2) != 0) a[i] = std::nextafter(a[i], (it & 4) != 0 ? 1e30f : -1e30f);
        }
        const hlsl::float4 r = hlsl::fmod(hlsl::float4(a[0], a[1], a[2], a[3]), hlsl::float4(b[0], b[1], b[2], b[3]));
        const int e = static_cast<int>(rng.unit() * 600.0f) - 300;
        const glsl::vec4 v(a[0], a[1], b[2], b[3]);
        const glsl::vec4 l = glsl::ldexp(v, glsl::ivec4(e));
        const hlsl::uint4 h = hlsl::f32tof16(hlsl::float4(a[0], a[1], b[2], b[3]));
        std::uint32_t un = 0u, sn = 0u;
        for (int i = 0; i < 4; ++i) {
            const float vi = v[i];
            ok = ok && same(r[i], std::fmod(a[i], b[i])) && same(l[i], std::ldexp(vi, e)) &&
                 h[i] == half_toward_zero(vi);
            un |= int_lane::unorm(vi, 255.0f) << (8 * i);
            sn |= (static_cast<std::uint32_t>(int_lane::snorm(vi, 127.0f)) & 0xFFu) << (8 * i);
        }
        ok = ok && glsl::packUnorm4x8(v) == un && glsl::packSnorm4x8(v) == sn;
        hlsl::float4 whole, ex;
        const hlsl::float4 x(a[0], a[1], b[2], b[3]);
        const hlsl::float4 fr = hlsl::modf(x, whole);
        const hlsl::float4 m = hlsl::frexp(x, ex);
        glsl::ivec4 ei;
        const glsl::vec4 gm = glsl::frexp(v, ei);
        glsl::vec4 gw;
        const glsl::vec4 gf = glsl::modf(v, gw);
        for (int i = 0; i < 4; ++i) {
            const float vi = v[i];
            float w = 0.0f;
            int k = 0;
            const float fi = std::modf(vi, &w);
            const float mi = std::frexp(vi, &k);
            ok = ok && same(gf[i], fi) && same(gw[i], w) && same(gm[i], mi) && ei[i] == k;
            // HLSL: x - trunc(x), and the mantissa's bits under the exponent of 0.5
            float hm = std::fabs(mi);
            float he = static_cast<float>(k);
            if (!std::isfinite(vi)) {
                std::uint32_t bits;
                std::memcpy(&bits, &vi, sizeof(bits));
                bits = (bits & 0x007FFFFFu) | 0x3F000000u;
                std::memcpy(&hm, &bits, sizeof(hm));
                he = 129.0f;
            }
            ok = ok && same(fr[i], vi - std::trunc(vi)) && same(whole[i], w) && same(m[i], hm) && ex[i] == he;
        }
        if (!ok) report("register paths", it, a, 4);
    }
    for (std::uint32_t k = 0; k < 0x10000u && ok; ++k) {
        const float want = half_bits::to_f32(static_cast<unsigned short>(k));
        const hlsl::float2 f = hlsl::f16tof32(hlsl::uint2(k, k | 0xABCD0000u));
        const glsl::vec2 g = glsl::unpackHalf2x16(k | (k << 16));
        ok = same(f.x, want) && same(f.y, want) && same(g.x, want) && same(g.y, want);
    }
    CHECK(ok);
}

// 16-bit integer lanes and msad4 on registers, and the transposes of every shape
void test_integer_paths() {
    using namespace shader_math;
    Rng rng{kSeed ^ 5};
    bool ok = true;
    for (int it = 0; it < kIters && ok; ++it) {
        const auto r0 = static_cast<std::uint32_t>(rng.next() >> 32);
        const auto r1 = static_cast<std::uint32_t>(rng.next() >> 32);
        const auto r2 = static_cast<std::uint32_t>(rng.next() >> 32);
        const auto a = static_cast<std::int16_t>(r0);
        const auto b = static_cast<std::int16_t>(r1);
        const glsl::i16vec4 x(a, b, a, b);
        const glsl::i16vec4 y(b, a, a, b);
        const glsl::i16vec4 sum = x + y;
        const glsl::i16vec4 prod = x * y;
        const glsl::u16vec4 shifted = glsl::u16vec4(x) >> glsl::u16vec4(y);
        ok = sum[0] == static_cast<std::int16_t>(a + b) && sum[2] == static_cast<std::int16_t>(a + a) &&
             prod[1] == static_cast<std::int16_t>(static_cast<std::uint32_t>(a) * static_cast<std::uint32_t>(b)) &&
             shifted[0] == static_cast<std::uint16_t>(static_cast<std::uint16_t>(a) >> (static_cast<std::uint32_t>(b) & 15u));
        const std::uint32_t ref = (it & 1) != 0 ? r0 & 0xFF00FFFFu : r0;
        const hlsl::uint4 sad = hlsl::msad4(ref, hlsl::uint2(r1, r2), hlsl::uint4(1u, 2u, 3u, r0));
        const std::uint64_t bytes = r1 | (static_cast<std::uint64_t>(r2) << 32);
        for (int i = 0; i < 4; ++i) {
            std::uint32_t want = i == 3 ? r0 : static_cast<std::uint32_t>(i + 1);
            for (int k = 0; k < 4; ++k) {
                const std::uint32_t p = (ref >> (8 * k)) & 0xFFu;
                const std::uint32_t q = static_cast<std::uint32_t>(bytes >> (8 * (i + k))) & 0xFFu;
                if (p != 0u) want += p > q ? p - q : q - p;
            }
            ok = ok && sad[i] == want;
        }
    }
    CHECK(ok);
    const auto transposed = []<class T, int R, int C>(hlsl::matrix<T, R, C> m) {
        for (int r = 0; r < R; ++r)
            for (int c = 0; c < C; ++c) m[r][c] = static_cast<T>(r * 10 + c);
        const hlsl::matrix<T, C, R> t = hlsl::transpose(m);
        bool good = true;
        for (int r = 0; r < R; ++r)
            for (int c = 0; c < C; ++c) good = good && t[c][r] == static_cast<T>(r * 10 + c);
        return good;
    };
    const auto shapes = [&]<class T>(T) {
        return transposed(hlsl::matrix<T, 2, 2>()) && transposed(hlsl::matrix<T, 2, 3>()) &&
               transposed(hlsl::matrix<T, 2, 4>()) && transposed(hlsl::matrix<T, 3, 2>()) &&
               transposed(hlsl::matrix<T, 3, 3>()) && transposed(hlsl::matrix<T, 3, 4>()) &&
               transposed(hlsl::matrix<T, 4, 2>()) && transposed(hlsl::matrix<T, 4, 3>()) &&
               transposed(hlsl::matrix<T, 4, 4>());
    };
    CHECK(shapes(1.0f) && shapes(1.0) && shapes(1) && shapes(1u));
}

}  // namespace

void test_random() {
    test_vector_exact();
    test_dot_and_products();
    test_inverse();
    test_register_paths();
    test_integer_paths();
}
