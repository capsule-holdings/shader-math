// 32-bit integer backend (detail::iops / uops) against a 64-bit reference:
// wrapping arithmetic, division and shifts with their defined results for
// zero divisors, INT_MIN / -1 and large counts, comparisons, and the float
// conversions on NaN, infinities and the edges of the integer range.
#include <cstdint>
#include <cstring>
#include <limits>
#include <type_traits>

#include <shader_math/shader_math.hpp>

#include "framework.hpp"

namespace {

using shader_math::detail::freg;
using shader_math::detail::iops;
using shader_math::detail::ireg;
using shader_math::detail::mreg;
using shader_math::detail::ops;
using shader_math::detail::uops;

constexpr std::uint32_t kEdges[] = {
    0u,          1u,          2u,          3u,          7u,          31u,         32u,
    33u,         65535u,      65536u,      65537u,      0x00FFFFFFu, 0x01000001u, 0x12345678u,
    0x7FFFFFFEu, 0x7FFFFFFFu, 0x80000000u, 0x80000001u, 0xDEADBEEFu, 0xFFFF0000u, 0xFFFFFFF9u,
    0xFFFFFFFEu, 0xFFFFFFFFu,
};
constexpr int kNumEdges = static_cast<int>(sizeof(kEdges) / sizeof(kEdges[0]));

std::int32_t as_s(std::uint32_t u) { return static_cast<std::int32_t>(u); }

// Reference results, computed in 64 bits and reduced modulo 2^32.
std::uint32_t ref_div(bool sgn, std::uint32_t a, std::uint32_t b) {
    if (b == 0u) return 0xFFFFFFFFu;
    if (!sgn) return a / b;
    return static_cast<std::uint32_t>(static_cast<std::int64_t>(as_s(a)) / as_s(b));
}
std::uint32_t ref_rem(bool sgn, std::uint32_t a, std::uint32_t b) {
    if (b == 0u) return 0xFFFFFFFFu;
    if (!sgn) return a % b;
    return static_cast<std::uint32_t>(static_cast<std::int64_t>(as_s(a)) % as_s(b));
}
std::uint32_t ref_shr(bool sgn, std::uint32_t a, std::uint32_t n) {
    n &= 31u;
    if (!sgn) return a >> n;
    return static_cast<std::uint32_t>(static_cast<std::int64_t>(as_s(a)) >> n);
}
bool ref_lt(bool sgn, std::uint32_t a, std::uint32_t b) { return sgn ? as_s(a) < as_s(b) : a < b; }

template <class Ops>
void store_u(ireg r, std::uint32_t* out) {
    typename Ops::T t[4];
    Ops::store4(r, t);
    for (int i = 0; i < 4; ++i) out[i] = static_cast<std::uint32_t>(t[i]);
}
template <class Ops>
ireg load_u(const std::uint32_t* in) {
    return Ops::set(static_cast<typename Ops::T>(in[0]), static_cast<typename Ops::T>(in[1]),
                    static_cast<typename Ops::T>(in[2]), static_cast<typename Ops::T>(in[3]));
}
std::uint32_t mask_lane(mreg m, int i) { return ops::lane_b(m, i) ? 0xFFFFFFFFu : 0u; }

// Every (a, b) pair of edge values, four pairs per register.
template <class Ops, class F>
void for_pairs(F f) {
    std::uint32_t a[4], b[4];
    int k = 0;
    for (int i = 0; i < kNumEdges; ++i) {
        for (int j = 0; j < kNumEdges; ++j) {
            a[k] = kEdges[i];
            b[k] = kEdges[j];
            if (++k == 4) {
                f(a, b);
                k = 0;
            }
        }
    }
    if (k != 0) {
        for (; k < 4; ++k) a[k] = b[k] = 1u;
        f(a, b);
    }
}

template <class Ops>
void test_binary_ops() {
    constexpr bool sgn = std::is_same_v<typename Ops::T, std::int32_t>;
    for_pairs<Ops>([](const std::uint32_t* a, const std::uint32_t* b) {
        const ireg ra = load_u<Ops>(a);
        const ireg rb = load_u<Ops>(b);
        std::uint32_t add[4], sub[4], mul[4], div[4], rem[4], shl[4], shr[4], mn[4], mx[4];
        std::uint32_t an[4], orr[4], xr[4];
        store_u<Ops>(Ops::add(ra, rb), add);
        store_u<Ops>(Ops::sub(ra, rb), sub);
        store_u<Ops>(Ops::mul(ra, rb), mul);
        store_u<Ops>(Ops::div(ra, rb), div);
        store_u<Ops>(Ops::rem(ra, rb), rem);
        store_u<Ops>(Ops::shl(ra, rb), shl);
        store_u<Ops>(Ops::shr(ra, rb), shr);
        store_u<Ops>(Ops::min(ra, rb), mn);
        store_u<Ops>(Ops::max(ra, rb), mx);
        store_u<Ops>(Ops::band(ra, rb), an);
        store_u<Ops>(Ops::bor(ra, rb), orr);
        store_u<Ops>(Ops::bxor(ra, rb), xr);
        const mreg eq = Ops::cmp_eq(ra, rb), ne = Ops::cmp_ne(ra, rb);
        const mreg lt = Ops::cmp_lt(ra, rb), le = Ops::cmp_le(ra, rb);
        const mreg gt = Ops::cmp_gt(ra, rb), ge = Ops::cmp_ge(ra, rb);
        for (int i = 0; i < 4; ++i) {
            const std::uint32_t x = a[i], y = b[i];
            CHECK(add[i] == x + y);
            CHECK(sub[i] == x - y);
            CHECK(mul[i] == x * y);
            CHECK(div[i] == ref_div(sgn, x, y));
            CHECK(rem[i] == ref_rem(sgn, x, y));
            CHECK(shl[i] == x << (y & 31u));
            CHECK(shr[i] == ref_shr(sgn, x, y));
            CHECK(mn[i] == (ref_lt(sgn, x, y) ? x : y));
            CHECK(mx[i] == (ref_lt(sgn, y, x) ? x : y));
            CHECK(an[i] == (x & y));
            CHECK(orr[i] == (x | y));
            CHECK(xr[i] == (x ^ y));
            CHECK(ops::lane_b(eq, i) == (x == y));
            CHECK(ops::lane_b(ne, i) == (x != y));
            CHECK(ops::lane_b(lt, i) == ref_lt(sgn, x, y));
            CHECK(ops::lane_b(le, i) == !ref_lt(sgn, y, x));
            CHECK(ops::lane_b(gt, i) == ref_lt(sgn, y, x));
            CHECK(ops::lane_b(ge, i) == !ref_lt(sgn, x, y));
            // a full lane mask, not just a set bit
            CHECK(mask_lane(eq, i) == (x == y ? 0xFFFFFFFFu : 0u));
        }
        std::uint32_t lt_bits[4];
        store_u<Ops>(Ops::from_mask(lt), lt_bits);
        for (int i = 0; i < 4; ++i)
            CHECK(lt_bits[i] == (ref_lt(sgn, a[i], b[i]) ? 0xFFFFFFFFu : 0u));
        std::uint32_t pick[4];
        store_u<Ops>(Ops::sel(lt, ra, rb), pick);
        for (int i = 0; i < 4; ++i) CHECK(pick[i] == (ref_lt(sgn, a[i], b[i]) ? a[i] : b[i]));
    });
}

template <class Ops>
void test_unary_ops() {
    constexpr bool sgn = std::is_same_v<typename Ops::T, std::int32_t>;
    for (int i = 0; i < kNumEdges; i += 4) {
        std::uint32_t a[4];
        for (int k = 0; k < 4; ++k) a[k] = kEdges[(i + k) % kNumEdges];
        const ireg r = load_u<Ops>(a);
        std::uint32_t neg[4], bnot[4], abs[4], lanes[4];
        store_u<Ops>(Ops::neg(r), neg);
        store_u<Ops>(Ops::bnot(r), bnot);
        store_u<Ops>(Ops::abs(r), abs);
        for (int k = 0; k < 4; ++k) {
            CHECK(neg[k] == 0u - a[k]);
            CHECK(bnot[k] == ~a[k]);
            CHECK(abs[k] == (sgn && (a[k] >> 31) ? 0u - a[k] : a[k]));
            lanes[k] = static_cast<std::uint32_t>(Ops::lane(r, k));
            CHECK(lanes[k] == a[k]);
        }
        CHECK(static_cast<std::uint32_t>(Ops::template lane_c<2>(r)) == a[2]);
        std::uint32_t b[4];
        store_u<Ops>(Ops::template bcast<3>(r), b);
        for (int k = 0; k < 4; ++k) CHECK(b[k] == a[3]);
        typename Ops::T mem[4];
        Ops::store4(r, mem);
        std::uint32_t back[4];
        store_u<Ops>(Ops::load4(mem), back);
        for (int k = 0; k < 4; ++k) CHECK(back[k] == a[k]);
    }
    std::uint32_t z[4], s[4];
    store_u<Ops>(Ops::zero(), z);
    store_u<Ops>(Ops::splat(static_cast<typename Ops::T>(0x80000001u)), s);
    for (int k = 0; k < 4; ++k) {
        CHECK(z[k] == 0u);
        CHECK(s[k] == 0x80000001u);
    }
}

std::uint32_t f_bits(float f) {
    std::uint32_t u;
    std::memcpy(&u, &f, sizeof(u));
    return u;
}

void test_conversions() {
    constexpr float inf = std::numeric_limits<float>::infinity();
    const float nan = std::numeric_limits<float>::quiet_NaN();
    // value, int32 result, uint32 result
    struct Case {
        float f;
        std::int32_t i;
        std::uint32_t u;
    };
    const Case cases[] = {
        {0.0f, 0, 0u},
        {-0.0f, 0, 0u},
        {0.75f, 0, 0u},
        {-0.75f, 0, 0u},
        {1.5f, 1, 1u},
        {-1.5f, -1, 0u},
        {-1.0f, -1, 0u},
        {16777217.0f, 16777216, 16777216u},
        {2147483520.0f, 2147483520, 2147483520u},  // largest float below 2^31
        {2147483648.0f, INT32_MAX, 2147483648u},
        {-2147483648.0f, INT32_MIN, 0u},
        {-2147483904.0f, INT32_MIN, 0u},
        {3000000000.0f, INT32_MAX, 3000000000u},
        {4294967040.0f, INT32_MAX, 4294967040u},  // largest float below 2^32
        {4294967296.0f, INT32_MAX, UINT32_MAX},
        {1e20f, INT32_MAX, UINT32_MAX},
        {-1e20f, INT32_MIN, 0u},
        {inf, INT32_MAX, UINT32_MAX},
        {-inf, INT32_MIN, 0u},
        {nan, 0, 0u},
        {-nan, 0, 0u},
    };
    constexpr int n = static_cast<int>(sizeof(cases) / sizeof(cases[0]));
    for (int base = 0; base < n; base += 4) {
        float in[4];
        for (int k = 0; k < 4; ++k) in[k] = cases[(base + k) % n].f;
        const freg f = ops::load4(in);
        std::int32_t si[4];
        std::uint32_t ui[4];
        iops::store4(iops::from_f32(f), si);
        uops::store4(uops::from_f32(f), ui);
        for (int k = 0; k < 4; ++k) {
            const Case& c = cases[(base + k) % n];
            CHECK(si[k] == c.i);
            CHECK(ui[k] == c.u);
        }
    }

    // int / uint -> float rounds to nearest even, like static_cast
    for_pairs<uops>([](const std::uint32_t* a, const std::uint32_t*) {
        float fs[4], fu[4];
        ops::store4(iops::to_f32(load_u<iops>(a)), fs);
        ops::store4(uops::to_f32(load_u<uops>(a)), fu);
        for (int k = 0; k < 4; ++k) {
            CHECK(f_bits(fs[k]) == f_bits(static_cast<float>(as_s(a[k]))));
            CHECK(f_bits(fu[k]) == f_bits(static_cast<float>(a[k])));
        }
    });

    // bit casts round-trip every pattern, NaN payloads included
    for_pairs<uops>([](const std::uint32_t* a, const std::uint32_t*) {
        const ireg r = load_u<uops>(a);
        float f[4];
        ops::store4(uops::bits_to_f32(r), f);
        std::uint32_t back[4];
        store_u<uops>(uops::bits_from_f32(uops::bits_to_f32(r)), back);
        for (int k = 0; k < 4; ++k) {
            CHECK(f_bits(f[k]) == a[k]);
            CHECK(back[k] == a[k]);
        }
    });
}

// The functions that run on whole registers against a plain loop over the lanes:
// bits, fields and wide products of 32-bit integers, and 64-bit integers
std::uint32_t slow_bits(std::uint32_t x, int what) {
    std::uint32_t count = 0, rev = 0, high = 0xFFFFFFFFu, low = 0xFFFFFFFFu;
    for (std::uint32_t i = 0; i < 32; ++i)
        if ((x >> i) & 1u) {
            ++count;
            rev |= 1u << (31 - i);
            high = i;
            if (low == 0xFFFFFFFFu) low = i;
        }
    return what == 0 ? count : what == 1 ? rev : what == 2 ? high : low;
}

void test_whole_registers() {
    using namespace shader_math;
    for (int i = 0; i < 400; ++i) {
        std::uint32_t a[4], b[4];
        std::uint64_t wa[4], wb[4];
        for (int k = 0; k < 4; ++k) {
            const auto n = static_cast<std::uint32_t>(i * 4 + k);
            a[k] = i < kNumEdges ? kEdges[(i + k) % kNumEdges] : (n * 2654435761u) >> (n % 31);
            b[k] = kEdges[(i * 3 + k * 7) % kNumEdges] ^ (n * 40503u);
        }
        for (int k = 0; k < 4; ++k) {
            const auto n = static_cast<std::uint32_t>(i * 4 + k);
            wa[k] = (static_cast<std::uint64_t>(a[k]) << 32) | b[(k + 1) % 4];
            wb[k] = i % 3 == 0 ? (static_cast<std::uint64_t>(a[k]) << 32) | b[k] : ~wa[k] >> (n % 63);
            if (i % 5 == 0) wb[k] = wa[k];
        }
        const hlsl::uint4 u(a[0], a[1], a[2], a[3]), v(b[0], b[1], b[2], b[3]);
        const glsl::uvec4 gu(a[0], a[1], a[2], a[3]), gv(b[0], b[1], b[2], b[3]);
        const hlsl::uint4 count = hlsl::countbits(u), rev = hlsl::reversebits(u), high = hlsl::firstbithigh(u),
                          low = hlsl::firstbitlow(u), shigh = hlsl::firstbithigh(hlsl::int4(u));
        const int offset = i % 33, bits = (i * 7) % (33 - offset);
        const glsl::uvec4 field = glsl::bitfieldExtract(gu, offset, bits), put = glsl::bitfieldInsert(gu, gv, offset, bits);
        const glsl::ivec4 sfield = glsl::bitfieldExtract(glsl::ivec4(gu), offset, bits);
        const glsl::ivec4 msb = glsl::findMSB(gu), lsb = glsl::findLSB(gu);
        glsl::uvec4 hi, lo;
        glsl::ivec4 shi, slo;
        glsl::umulExtended(gu, gv, hi, lo);
        glsl::imulExtended(glsl::ivec4(gu), glsl::ivec4(gv), shi, slo);
        for (int k = 0; k < 4; ++k) {
            CHECK(count[k] == slow_bits(a[k], 0) && hlsl::countbits(a[k]) == slow_bits(a[k], 0));
            CHECK(rev[k] == slow_bits(a[k], 1) && hlsl::reversebits(a[k]) == slow_bits(a[k], 1));
            CHECK(high[k] == slow_bits(a[k], 2) && msb[k] == static_cast<int>(slow_bits(a[k], 2)));
            CHECK(low[k] == slow_bits(a[k], 3) && lsb[k] == static_cast<int>(slow_bits(a[k], 3)));
            CHECK(shigh[k] == slow_bits(as_s(a[k]) < 0 ? ~a[k] : a[k], 2));
            const std::uint64_t mask = (std::uint64_t(1) << bits) - 1;
            const auto f = static_cast<std::uint32_t>((a[k] >> (offset % 32)) & (bits == 0 ? 0 : mask));
            CHECK(field[k] == f);
            const bool negative = bits > 0 && ((f >> (bits - 1)) & 1u) != 0;
            CHECK(sfield[k] == as_s(negative ? f | ~static_cast<std::uint32_t>(mask) : f));
            const auto at = static_cast<std::uint32_t>(bits == 0 ? 0 : mask << offset);
            CHECK(put[k] == ((a[k] & ~at) | (static_cast<std::uint32_t>(std::uint64_t(b[k]) << offset) & at)));
            const std::uint64_t p = std::uint64_t(a[k]) * b[k];
            CHECK(hi[k] == static_cast<std::uint32_t>(p >> 32) && lo[k] == static_cast<std::uint32_t>(p));
            const auto sp = static_cast<std::uint64_t>(std::int64_t(as_s(a[k])) * as_s(b[k]));
            CHECK(shi[k] == as_s(static_cast<std::uint32_t>(sp >> 32)) && slo[k] == as_s(static_cast<std::uint32_t>(sp)));
        }

        const auto wide = [&]<class T, class V>(V) {
            const V x(static_cast<T>(wa[0]), static_cast<T>(wa[1]), static_cast<T>(wa[2]), static_cast<T>(wa[3]));
            const V y(static_cast<T>(wb[0]), static_cast<T>(wb[1]), static_cast<T>(wb[2]), static_cast<T>(wb[3]));
            const V sum = x + y, product = x * y, left = x << y, right = x >> y, least = hlsl::min(x, y),
                    most = hlsl::max(x, y), pick = hlsl::select(x < y, y, x);
            const hlsl::bool4 lt = x < y, le = x <= y, eq = x == y, ne = x != y;
            const V from32 = V(u);
            for (int k = 0; k < 4; ++k) {
                const T p = static_cast<T>(wa[k]), q = static_cast<T>(wb[k]);
                CHECK(sum[k] == static_cast<T>(wa[k] + wb[k]) && product[k] == static_cast<T>(wa[k] * wb[k]));
                CHECK(left[k] == static_cast<T>(wa[k] << (wb[k] & 63)) && right[k] == static_cast<T>(p >> (wb[k] & 63)));
                CHECK(least[k] == (p < q ? p : q) && most[k] == (p < q ? q : p) && pick[k] == (p < q ? q : p));
                CHECK(lt[k] == (p < q) && le[k] == (p <= q) && eq[k] == (p == q) && ne[k] == (p != q));
                CHECK(from32[k] == static_cast<T>(a[k]));
            }
        };
        wide.operator()<std::int64_t>(hlsl::int64_t4());
        wide.operator()<std::uint64_t>(hlsl::uint64_t4());

        hlsl::bool4 m((i & 1) != 0, (i & 2) != 0, (i & 4) != 0, (i & 8) != 0);
        const hlsl::bool3 swizzled = m.wxz;
        CHECK(swizzled.x == ((i & 8) != 0) && swizzled.y == ((i & 1) != 0) && swizzled.z == ((i & 4) != 0));
        m.zx = hlsl::bool2((i & 16) != 0, (i & 32) != 0);
        CHECK(m.x == ((i & 32) != 0) && m.y == ((i & 2) != 0) && m.z == ((i & 16) != 0) && m.w == ((i & 8) != 0));
    }

    // binary16 both ways against the scalar conversions, NaN payloads included
    bool same = true;
    for (std::uint32_t h = 0; h < 0x10000u; h += 4) {
        const hlsl::float4 f = hlsl::f16tof32(hlsl::uint4(h, h + 1, h + 2, h + 3));
        for (std::uint32_t k = 0; k < 4; ++k) same = same && f_bits(f[static_cast<int>(k)]) == f_bits(hlsl::f16tof32(h + k));
    }
    CHECK(same);
    same = true;
    for (std::uint32_t n = 0; n < 0xFFFF0000u; n += 65521u) {
        float f;
        std::memcpy(&f, &n, sizeof f);
        const std::uint32_t pair = glsl::packHalf2x16(glsl::vec2(f, -f));
        same = same && (pair & 0xFFFFu) == (detail::half_to_bits(f) & 0xFFFFu) && (pair >> 16) == (detail::half_to_bits(-f) & 0xFFFFu);
    }
    CHECK(same);
}

// (if constexpr: MSVC warns of a condition that is constant for the unsigned types)
template <class T>
bool is_negative(T x) {
    if constexpr (std::is_signed_v<T>) return x < T(0);
    else return false;
}
template <class T>
bool is_minus_one(T x) {
    return is_negative(x) && x == static_cast<T>(-1);
}

// 64-bit quotients and remainders around the limits of double, against the
// operators of C++; x / 0 and x % 0 are all bits set
template <class T>
void test_wide_division() {
    using namespace shader_math;
    using V = hlsl::vector<T, 4>;
    using U = std::uint64_t;
    const auto slow = [](T x, T y, bool rem) -> T {
        if (y == T(0)) return static_cast<T>(~U(0));
        if (is_minus_one(y)) return rem ? T(0) : static_cast<T>(U(0) - static_cast<U>(x));
        return static_cast<T>(rem ? x % y : x / y);
    };
    std::uint64_t seed = 88172645463325252ull;
    const auto next = [&] {
        seed ^= seed << 13;
        seed ^= seed >> 7;
        seed ^= seed << 17;
        return seed;
    };
    for (int i = 0; i < 4000; ++i) {
        T a[4], b[4];
        const int top = i % 4 == 0 ? 0 : 12 + i % 3;  // from 64 bits down to the edge at 51 and 52
        for (int k = 0; k < 4; ++k) {
            const U y = next() >> (top + static_cast<int>(next() % static_cast<U>(64 - top)));
            U x = next() >> top;
            if (i % 2 == 0 && y != 0) x = x / y * y - (next() & 1);  // a multiple, or one below it
            if (i % 7 == 0) x = (U(1) << (50 + next() % 4)) - (next() & 1);
            a[k] = static_cast<T>(i % 3 == 0 ? U(0) - x : x);
            b[k] = static_cast<T>(i % 5 == 0 ? U(0) - y : y);
            if (i % 11 == k) b[k] = T(0);
        }
        const V x(a[0], a[1], a[2], a[3]), y(b[0], b[1], b[2], b[3]);
        const V q = x / y, r = x % y, s = x / T(7);
        const hlsl::vector<T, 3> q3 = x.xyz / y.xyz;
        for (int k = 0; k < 4; ++k) {
            CHECK(q[k] == slow(a[k], b[k], false));
            CHECK(r[k] == slow(a[k], b[k], true));
            CHECK(s[k] == slow(a[k], T(7), false));
            if (k < 3) CHECK(q3[k] == slow(a[k], b[k], false));
        }
    }
}

// Vectors by one scalar, which x86 divides through its reciprocal: dividends
// around the multiples of the divisor and around the limits of the types and of
// that method, against the operators of C++
template <class T>
void test_division_by_scalar() {
    using namespace shader_math;
    using U = std::make_unsigned_t<T>;
    constexpr int bits = static_cast<int>(sizeof(T)) * 8;
    const auto check = [](T d, const T (&x)[4]) {
        const hlsl::vector<T, 4> a(x[0], x[1], x[2], x[3]);
        const hlsl::vector<T, 4> q = a / d, r = a % d;
        for (int k = 0; k < 4; ++k) {
            T quotient, rest;
            if (d == T(0)) {
                quotient = rest = static_cast<T>(~U(0));
            } else if (is_minus_one(d)) {
                quotient = static_cast<T>(U(0) - static_cast<U>(x[k]));
                rest = T(0);
            } else {
                quotient = static_cast<T>(x[k] / d);
                rest = static_cast<T>(x[k] % d);
            }
            CHECK(q[k] == quotient);
            CHECK(r[k] == rest);
        }
    };
    std::uint64_t seed = 88172645463325252ull;
    const auto next = [&] {
        seed ^= seed << 13;
        seed ^= seed >> 7;
        seed ^= seed << 17;
        return seed;
    };
    for (int i = 0; i < 6000; ++i) {
        U d = static_cast<U>(next()) >> (next() % static_cast<unsigned>(bits));
        if (i % 4 == 0) d = static_cast<U>(i / 4 % 40);
        if (i % 16 == 1) d = (U(1) << (next() % static_cast<unsigned>(bits))) + static_cast<U>(next() % 3) - U(1);
        if (i % 3 == 0) d = U(0) - d;
        T x[4];
        for (T& v : x) {
            U a = static_cast<U>(next()) >> (next() % static_cast<unsigned>(bits));
            const U s = is_negative(static_cast<T>(d)) ? U(0) - d : d;
            if (next() % 2 == 0 && s != 0) a = static_cast<U>(a / s * s + static_cast<U>(next() % 3) - U(1));
            if (next() % 16 == 0) a = (U(1) << (bits - 1)) - static_cast<U>(next() % 2);
            if (next() % 16 == 0) a = ~U(0) - static_cast<U>(next() % 2);
            if constexpr (bits == 64) {
                if (next() % 8 == 0) a = (U(1) << (bits - 15 + static_cast<int>(next() % 4))) - static_cast<U>(next() % 2);
            }
            if (next() % 3 == 0) a = U(0) - a;
            v = static_cast<T>(a);
        }
        check(static_cast<T>(d), x);
        // known to the compiler
        const hlsl::vector<T, 4> a(x[0], x[1], x[2], x[3]);
        const hlsl::vector<T, 4> q = a / T(7), r = a % T(1000), one = a / T(1);
        for (int k = 0; k < 4; ++k) CHECK(q[k] == x[k] / T(7) && r[k] == x[k] % T(1000) && one[k] == x[k]);
    }
}

}  // namespace

void test_int_ops() {
    test_division_by_scalar<std::int32_t>();
    test_division_by_scalar<std::uint32_t>();
    test_division_by_scalar<std::int64_t>();
    test_division_by_scalar<std::uint64_t>();
    test_whole_registers();
    test_wide_division<std::int64_t>();
    test_wide_division<std::uint64_t>();
    test_binary_ops<iops>();
    test_binary_ops<uops>();
    test_unary_ops<iops>();
    test_unary_ops<uops>();
    test_conversions();
}
