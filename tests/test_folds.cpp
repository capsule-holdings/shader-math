// What an optimizer folds: expressions with an algebraic shortcut, and their
// comparisons with their own operands. A compiler that applies a rule for
// integers to floats, or loses the width of a lane, shows here (gcc took
// v == -v for true, MSVC for ARM64 got a minimum of int16_t4 wrong).
// Every line has a hash of its results on 300 pairs of vectors. They are the
// same for every compiler, backend and optimization level: only operations
// that round once are here, and a NaN counts as one value.
// After a new line, run the test: it prints the line with its hash.
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <limits>
#include <random>
#include <type_traits>
#include <utility>

#include <shader_math/shader_math.hpp>

#include "framework.hpp"

namespace {
using namespace shader_math::hlsl;

struct Hash {
    std::uint64_t value = 1469598103934665603u;
    // The multiplication only carries upward, so without the shift two wrong
    // sign bits, at the top of a double, would cancel out.
    void add(std::uint64_t x) {
        value = (value ^ x) * 1099511628211u;
        value ^= value >> 32;
    }
    template <class V>
    void lanes(const V& v) {
        for (int i = 0; i < 4; ++i) {
            const auto e = v[i];
            using E = std::remove_const_t<decltype(e)>;
            if constexpr (std::is_same_v<E, bool>) {
                add(e ? 1u : 0u);
            } else if constexpr (std::is_integral_v<E>) {
                add(static_cast<std::uint64_t>(static_cast<std::int64_t>(e)));
            } else {
                const double x = static_cast<double>(e);
                std::uint64_t bits = 7;
                if (x == x) std::memcpy(&bits, &x, sizeof bits);
                add(bits);
            }
        }
    }
};

struct Inputs {
    float4 fv[300], fw[300];
    int4 iv[300], iw[300];
    Inputs() {
        const float inf = std::numeric_limits<float>::infinity(), nan = std::numeric_limits<float>::quiet_NaN();
        const float f[] = {0.0f, -0.0f, 1.0f, -1.0f, 0.5f, -2.5f, 3.0f, 1e30f, -1e-40f, inf, -inf, nan, 7.75f, -123.5f};
        const int n[] = {0, 1, -1, 2, std::numeric_limits<int>::min(), std::numeric_limits<int>::max(),
                         -7, 255, -32768, 32767, 65535, 100};
        std::mt19937 rng(9);
        for (int k = 0; k < 300; ++k) {
            for (int j = 0; j < 4; ++j) {
                fv[k][j] = f[rng() % 14];
                fw[k][j] = f[rng() % 14];
                iv[k][j] = n[rng() % 12];
                iw[k][j] = n[rng() % 12];
            }
        }
    }
};

// One comparison in a function of its own: gcc's fold needs an operand that is
// used once, and is gone where a second comparison shares it.
template <class V, class F, int Op>
bool4 compared(const V& v, const V& w) {
    const auto a = F{}(v, w);
    if constexpr (Op == 0)
        return a == v;
    else if constexpr (Op == 1)
        return a != v;
    else if constexpr (Op == 2)
        return a < v;
    else if constexpr (Op == 3)
        return a == -v;
    else
        return a == w;
}
template <class V, class F>
auto computed(const V& v, const V& w) {
    return F{}(v, w);
}

template <class V>
V input(const Inputs& in, int k, bool second) {
    if constexpr (std::is_integral_v<typename V::elem_t>)
        return V(second ? in.iw[k] : in.iv[k]);
    else
        return V(second ? in.fw[k] : in.fv[k]);
}

template <class V, class F>
void check(const Inputs& in, const char* type, const char* text, std::uint64_t expected, F) {
    // through pointers that the compiler does not know, so that nothing is inlined here
    auto* volatile value = &computed<V, F>;
    Hash h, part[6];
    const auto add = [&](int i, const auto& v) {
        h.lanes(v);
        part[i].lanes(v);
    };
    for (int k = 0; k < 300; ++k) add(0, value(input<V>(in, k, false), input<V>(in, k, true)));
    if constexpr (!std::is_same_v<decltype(F{}(std::declval<V>(), std::declval<V>())), bool4>) {
        using Compare = bool4 (*)(const V&, const V&);
        static volatile const Compare compare[] = {&compared<V, F, 0>, &compared<V, F, 1>, &compared<V, F, 2>,
                                                   &compared<V, F, 3>, &compared<V, F, 4>};
        for (int op = 0; op < 5; ++op) {
            const Compare c = compare[op];
            for (int k = 0; k < 300; ++k) add(op + 1, c(input<V>(in, k, false), input<V>(in, k, true)));
        }
    }
    if (h.value != expected) {
        std::printf("  FOLD(%s, 0x%016llX, %s)\n   value, == v, != v, < v, == -v, == w:", type,
                    static_cast<unsigned long long>(h.value), text);
        for (const Hash& p : part) std::printf(" %08llX", static_cast<unsigned long long>(p.value & 0xFFFFFFFFu));
        std::printf("\n");
    }
    CHECK(h.value == expected);
}

#define FOLD(V, expected, ...)                  \
    check<V>(in, #V, #__VA_ARGS__, expected,    \
             []([[maybe_unused]] const V& v, [[maybe_unused]] const V& w) { return __VA_ARGS__; });

void test_float4(const Inputs& in) {
    FOLD(float4, 0x32F721B6B5D1F842, v)
    FOLD(float4, 0x32F721B6B5D1F842, -(-v))
    FOLD(float4, 0xB14FE08F8D673496, abs(-v))
    FOLD(float4, 0x113072A04F563E61, -abs(-v))
    FOLD(float4, 0xBB2384AAE559E0AA, v*-1.0f)
    FOLD(float4, 0xF7C420708E7AEB02, 0.0f-v)
    FOLD(float4, 0x6EFB972474EBB781, v+0.0f)
    FOLD(float4, 0x6EFB972474EBB781, 0.0f+v)
    FOLD(float4, 0x8052DAF36CCF9F1F, v+w.x)
    FOLD(float4, 0x6E9063D38630F71F, 0.5f+v)
    FOLD(float4, 0x32F721B6B5D1F842, v-0.0f)
    FOLD(float4, 0x416C813D9E5006E9, v-v)
    FOLD(float4, 0x9F10F76CD656BFA8, v/v)
    FOLD(float4, 0x232A64BF1D705150, v*0.0f)
    FOLD(float4, 0x32F721B6B5D1F842, min(v,v))
    FOLD(float4, 0x9ED529911A1338B2, max(v,-v))
    FOLD(float4, 0x598C052B59B06C1A, min(v,-v))
    FOLD(float4, 0x6EFB972474EBB781, abs(v)*sign(v))
    FOLD(float4, 0xE59BD6430F0A0888, saturate(-v))
    FOLD(float4, 0x931B953338C19FED, -saturate(v))
    FOLD(float4, 0x6F302473D91B886D, sqrt(v*v))
    FOLD(float4, 0x7959D41C3D66F4A1, asfloat(asint(v)^asint(w)))
    FOLD(float4, 0xB14FE08F8D673496, asfloat(asint(v)&int4(0x7FFFFFFF,0x7FFFFFFF,0x7FFFFFFF,0x7FFFFFFF)))
    FOLD(float4, 0x113072A04F563E61, asfloat(asuint(v)|0x80000000u))
    FOLD(float4, 0xB88DC4C9AACBBF15, select(v==w,v,-w))
    FOLD(float4, 0x031DD33732C2E16D, select(v!=v,w,v))
    FOLD(float4, 0x4A265E22A5A959D1, select(isnan(v),float4(0,0,0,0),v))
    FOLD(float4, 0x4D6633E2BE2EAD3D, float4(int4(v)))
    FOLD(float4, 0x041BA8E7143D1D58, float4(v<w))
    FOLD(float4, 0x6859D6ABCADF080E, frac(-v))
    FOLD(float4, 0x1982AA77F3C93102, floor(-v))
    FOLD(float4, 0xEB75CDF1D6C68BD4, ceil(-v))
    FOLD(float4, 0xEB75CDF1D6C68BD4, -floor(v))
    FOLD(float4, 0x49F04C9400667AA7, trunc(v)-v)
    FOLD(float4, 0x0DDF438A41EB6221, step(w,v)*v)
    FOLD(float4, 0x88D7C90FB2E9B606, clamp(v,w,w))
    FOLD(float4, 0x7047497B024453BB, (v+w)-w)
    FOLD(float4, 0x06A1C840A42DB994, 2.0f/v)
    FOLD(float4, 0x75C4F541B17F55FC, v.xxxx-v)
    FOLD(float4, 0x5C9CDD8159ACD50C, (-v).wzyx)
    FOLD(float4, 0xC4AB0CADCA290599, fmod(-v,w))
    FOLD(float4, 0xE7EABD818C918A3C, pow(abs(v),2.0f))
    FOLD(float4, 0x762115DA79872AD9, float4(v.xy,-v.zw))
}

void test_int4(const Inputs& in) {
    FOLD(int4, 0x61731B40AE8A1347, v+1)
    FOLD(int4, 0x3EF7BA7569CEFEB2, v-1)
    FOLD(int4, 0x8B3B6749338BFDBB, v*2)
    FOLD(int4, 0xAAD713B10603FF15, abs(v))
    FOLD(int4, 0x984FD24BD3D289EF, v)
    FOLD(int4, 0x984FD24BD3D289EF, -(-v))
    FOLD(int4, 0xAAD713B10603FF15, abs(-v))
    FOLD(int4, 0x4E9A8DB05DDE49CA, v*-1)
    FOLD(int4, 0x4E9A8DB05DDE49CA, 0-v)
    FOLD(int4, 0x8507E4C6E868F569, v^-1)
    FOLD(int4, 0x8507E4C6E868F569, ~v)
    FOLD(int4, 0x4E9A8DB05DDE49CA, ~v+1)
    FOLD(int4, 0x4E9A8DB05DDE49CA, v/-1)
    FOLD(int4, 0xADD1675D2FC65F86, v%-1)
    FOLD(int4, 0xF7B6427826E40B26, v/2)
    FOLD(int4, 0x8EE2BA7DE8406A52, v%2)
    FOLD(int4, 0xBDE608194D053265, v/4)
    FOLD(int4, 0xB6E3B325A2B54A6E, v%4)
    FOLD(int4, 0xF36F46CF53F2EC10, v/7)
    FOLD(int4, 0x8EF40C02399684D6, v%7)
    FOLD(int4, 0xA1206207AD7B4BF9, v>>31)
    FOLD(int4, 0x2C5089571802843B, (v>>1)<<1)
    FOLD(int4, 0x04681634B0BC6DD3, v&-v)
    FOLD(int4, 0xCF7B3CDA5DA2587E, v&(v-1))
    FOLD(int4, 0xCCE26BB342AF1189, v|-v)
    FOLD(int4, 0x984FD24BD3D289EF, (v^w)^w)
    FOLD(int4, 0x984FD24BD3D289EF, (v+w)-w)
    FOLD(int4, 0x2FA73EA0DC6CAD67, min(v,-v))
    FOLD(int4, 0xAAD713B10603FF15, max(v,-v))
    FOLD(int4, 0x8AD42C311EFD5913, abs(v)-v)
    FOLD(int4, 0xADD1675D2FC65F86, v*0)
    FOLD(int4, 0xADD1675D2FC65F86, v-v)
    FOLD(int4, 0xF109F86CC049C2EC, v/v)
    FOLD(int4, 0xCD1E25FA746FDB35, v%v)
    FOLD(int4, 0x984FD24BD3D289EF, v<<32)
    FOLD(int4, 0x36D6E152952815C3, v>>33)
    FOLD(int4, 0x067E44A8C1D5FD7C, int4(uint4(v)>>1))
    FOLD(int4, 0x07E7455CB420BC08, int4(uint4(v)/3u))
    FOLD(int4, 0xA4E283286A18FCDB, int4(uint4(v)%10u))
    FOLD(int4, 0x8D7B8ABCB9ACF33E, int4(uint4(v)/uint4(w)))
    FOLD(int4, 0x573D50957C4A3181, v/w)
    FOLD(int4, 0x4DB9807E481930DB, v%w)
    FOLD(int4, 0xA9A4FF69F13F4DAF, (v/w)*w+v%w)
    FOLD(int4, 0x7612C905F2ED06A4, int4(v<w))
    FOLD(int4, 0x229C285ECC4A6A90, int4(uint4(v)<uint4(w)))
    FOLD(int4, 0xADD1675D2FC65F86, select(v<w,v,w)-min(v,w))
    FOLD(int4, 0x46C8D75D2F0C883A, sign(v))
    FOLD(int4, 0x74AB23A9C8D2A8B2, clamp(v,w,w))
    FOLD(int4, 0xF388F539F7C5DD19, countbits(v).xyzw+0u==0u)
    FOLD(int4, 0xB60455C41D55E325, firstbithigh(v).xyzw==0u)
    FOLD(int4, 0x984FD24BD3D289EF, reversebits(reversebits(v)))
    FOLD(int4, 0x984FD24BD3D289EF, int4(float4(v)))
    FOLD(int4, 0xFB73FB425037E676, v.wzyx-v)
}

void test_double4(const Inputs& in) {
    FOLD(double4, 0x32F721B6B5D1F842, v)
    FOLD(double4, 0x32F721B6B5D1F842, -(-v))
    FOLD(double4, 0xB14FE08F8D673496, abs(-v))
    FOLD(double4, 0x113072A04F563E61, -abs(-v))
    FOLD(double4, 0xBB2384AAE559E0AA, v*-1.0)
    FOLD(double4, 0xF7C420708E7AEB02, 0.0-v)
    FOLD(double4, 0x6EFB972474EBB781, v+0.0)
    FOLD(double4, 0x32F721B6B5D1F842, v-0.0)
    FOLD(double4, 0x416C813D9E5006E9, v-v)
    FOLD(double4, 0x9F10F76CD656BFA8, v/v)
    FOLD(double4, 0x232A64BF1D705150, v*0.0)
    FOLD(double4, 0x32F721B6B5D1F842, min(v,v))
    FOLD(double4, 0x9ED529911A1338B2, max(v,-v))
    FOLD(double4, 0x598C052B59B06C1A, min(v,-v))
    FOLD(double4, 0xE59BD6430F0A0888, saturate(-v))
    FOLD(double4, 0x931B953338C19FED, -saturate(v))
    FOLD(double4, 0xB88DC4C9AACBBF15, select(v==w,v,-w))
    FOLD(double4, 0x031DD33732C2E16D, select(v!=v,w,v))
    FOLD(double4, 0x88D7C90FB2E9B606, clamp(v,w,w))
    FOLD(double4, 0x7047497B024453BB, (v+w)-w)
    FOLD(double4, 0xDC219756CC4C3A20, 2.0/v)
    FOLD(double4, 0x75C4F541B17F55FC, v.xxxx-v)
    FOLD(double4, 0x5C9CDD8159ACD50C, (-v).wzyx)
}

void test_int16_t4(const Inputs& in) {
    FOLD(int16_t4, 0xF54CEE4914E5D6C7, v)
    FOLD(int16_t4, 0xF54CEE4914E5D6C7, -(-v))
    FOLD(int16_t4, 0x44D1B08116B7C9C5, abs(-v))
    FOLD(int16_t4, 0x131C27F5DB4D88D2, v*-1)
    FOLD(int16_t4, 0x131C27F5DB4D88D2, 0-v)
    FOLD(int16_t4, 0x215E0D504D3D8DE3, v^-1)
    FOLD(int16_t4, 0x215E0D504D3D8DE3, ~v)
    FOLD(int16_t4, 0x131C27F5DB4D88D2, ~v+1)
    FOLD(int16_t4, 0x131C27F5DB4D88D2, v/-1)
    FOLD(int16_t4, 0x8A8946BFEF824FE2, v%-1)
    FOLD(int16_t4, 0x8AEF21C6198D2EC9, v/2)
    FOLD(int16_t4, 0x1826BFBD9C19695B, v%2)
    FOLD(int16_t4, 0xE68E669F180D853B, v/4)
    FOLD(int16_t4, 0xF8883C1E1ADAFB73, v%4)
    FOLD(int16_t4, 0x6612E4BDC1589D88, v/7)
    FOLD(int16_t4, 0x85CE09CF250C4E12, v%7)
    FOLD(int16_t4, 0xBFF7BFD2A2C57B11, v>>31)
    FOLD(int16_t4, 0x3BE73D000F6E350A, (v>>1)<<1)
    FOLD(int16_t4, 0xC7F01E13FCEA7B39, v&-v)
    FOLD(int16_t4, 0x5D1533A234CDD87F, v&(v-1))
    FOLD(int16_t4, 0x91F18AE8C9FA333B, v|-v)
    FOLD(int16_t4, 0xF54CEE4914E5D6C7, (v^w)^w)
    FOLD(int16_t4, 0xF54CEE4914E5D6C7, (v+w)-w)
    FOLD(int16_t4, 0xD27FEC8EA147B733, min(v,-v))
    FOLD(int16_t4, 0x44D1B08116B7C9C5, max(v,-v))
    FOLD(int16_t4, 0x3B97161D2C74F0FE, abs(v)-v)
    FOLD(int16_t4, 0x8A8946BFEF824FE2, v*0)
    FOLD(int16_t4, 0x8A8946BFEF824FE2, v-v)
    FOLD(int16_t4, 0x71A070F29461A605, v/v)
    FOLD(int16_t4, 0xA0094D88E489022F, v%v)
    FOLD(int16_t4, 0xC9633A086F06A69D, v/w)
    FOLD(int16_t4, 0x14C20DF673F55415, v%w)
    FOLD(int16_t4, 0xC9F21D388D4B69A2, (v/w)*w+v%w)
    FOLD(int16_t4, 0x8A8946BFEF824FE2, select(v<w,v,w)-min(v,w))
    FOLD(int16_t4, 0x0FE7943C760CB18A, clamp(v,w,w))
    FOLD(int16_t4, 0xB60455C41D55E325, firstbithigh(v).xyzw==0u)
    FOLD(int16_t4, 0x6FA20D29F8BBB067, v.wzyx-v)
}

void test_uint16_t4(const Inputs& in) {
    FOLD(uint16_t4, 0x23BC893D82588D45, v)
    FOLD(uint16_t4, 0x23BC893D82588D45, -(-v))
    FOLD(uint16_t4, 0x175B8364A7C9AD46, 0-v)
    FOLD(uint16_t4, 0x07672AEABD331FF7, ~v)
    FOLD(uint16_t4, 0x175B8364A7C9AD46, ~v+1)
    FOLD(uint16_t4, 0xC9DD9AA0F4DC8A2C, v/2)
    FOLD(uint16_t4, 0x5F41DA2908F76752, v%2)
    FOLD(uint16_t4, 0x22D03DF380D29A76, v/4)
    FOLD(uint16_t4, 0xB07B7121B8AF55A5, v%4)
    FOLD(uint16_t4, 0xBC859E5234CC5670, v/7)
    FOLD(uint16_t4, 0xC53F640D85C0368F, v%7)
    FOLD(uint16_t4, 0x90EBC385BEBFE6A8, v>>31)
    FOLD(uint16_t4, 0x624DAD32AD95F7D3, (v>>1)<<1)
    FOLD(uint16_t4, 0xB4E230409696E673, v&-v)
    FOLD(uint16_t4, 0x411BB4529CF83186, v|-v)
    FOLD(uint16_t4, 0x23BC893D82588D45, (v^w)^w)
    FOLD(uint16_t4, 0x23BC893D82588D45, (v+w)-w)
    FOLD(uint16_t4, 0x08C9D79086BC2834, min(v,-v))
    FOLD(uint16_t4, 0x7218F9C113FF281F, max(v,-v))
    FOLD(uint16_t4, 0x36ED1BD70FFDAB73, v*0)
    FOLD(uint16_t4, 0x36ED1BD70FFDAB73, v-v)
    FOLD(uint16_t4, 0x6591EE5BAF318068, v/v)
    FOLD(uint16_t4, 0x7D2F0FF53442222E, v%v)
    FOLD(uint16_t4, 0xEC17B9F574337EDC, v/w)
    FOLD(uint16_t4, 0x85DCC6B997C03B3C, v%w)
    FOLD(uint16_t4, 0xEC214EEBFA6E01A4, (v/w)*w+v%w)
    FOLD(uint16_t4, 0x36ED1BD70FFDAB73, select(v<w,v,w)-min(v,w))
    FOLD(uint16_t4, 0xDC91D2CEBCE59589, clamp(v,w,w))
    FOLD(uint16_t4, 0xB60455C41D55E325, firstbithigh(v).xyzw==0u)
    FOLD(uint16_t4, 0xB17DE99DAE990980, v.wzyx-v)
}

void test_int64_t4(const Inputs& in) {
    FOLD(int64_t4, 0xD28A157E78D81875, v)
    FOLD(int64_t4, 0xD28A157E78D81875, -(-v))
    FOLD(int64_t4, 0x29C22E4664282177, abs(-v))
    FOLD(int64_t4, 0x8D2B4E4EEE436AF8, v*-1)
    FOLD(int64_t4, 0x8D2B4E4EEE436AF8, 0-v)
    FOLD(int64_t4, 0x8507E4C6E868F569, v^-1)
    FOLD(int64_t4, 0x8507E4C6E868F569, ~v)
    FOLD(int64_t4, 0x8D2B4E4EEE436AF8, ~v+1)
    FOLD(int64_t4, 0x8D2B4E4EEE436AF8, v/-1)
    FOLD(int64_t4, 0xADD1675D2FC65F86, v%-1)
    FOLD(int64_t4, 0xF7B6427826E40B26, v/2)
    FOLD(int64_t4, 0x8EE2BA7DE8406A52, v%2)
    FOLD(int64_t4, 0xBDE608194D053265, v/4)
    FOLD(int64_t4, 0xB6E3B325A2B54A6E, v%4)
    FOLD(int64_t4, 0xF36F46CF53F2EC10, v/7)
    FOLD(int64_t4, 0x8EF40C02399684D6, v%7)
    FOLD(int64_t4, 0xBB8E97811B5FDE3A, (v>>1)<<1)
    FOLD(int64_t4, 0x1B2012021590046A, v&-v)
    FOLD(int64_t4, 0x7BC9195B7046F101, v&(v-1))
    FOLD(int64_t4, 0xF991A13042C4BDAC, v|-v)
    FOLD(int64_t4, 0xD28A157E78D81875, (v^w)^w)
    FOLD(int64_t4, 0xD28A157E78D81875, (v+w)-w)
    FOLD(int64_t4, 0x4AA1006FA75E3CE3, min(v,-v))
    FOLD(int64_t4, 0x29C22E4664282177, max(v,-v))
    FOLD(int64_t4, 0x73C6EC815BED80D3, abs(v)-v)
    FOLD(int64_t4, 0xADD1675D2FC65F86, v*0)
    FOLD(int64_t4, 0xADD1675D2FC65F86, v-v)
    FOLD(int64_t4, 0xF109F86CC049C2EC, v/v)
    FOLD(int64_t4, 0xCD1E25FA746FDB35, v%v)
    FOLD(int64_t4, 0xEBA4A306E93018C0, v<<32)
    FOLD(int64_t4, 0xC53075D282A8200B, v/w)
    FOLD(int64_t4, 0x4DB9807E481930DB, v%w)
    FOLD(int64_t4, 0x931C369352A0B22B, (v/w)*w+v%w)
    FOLD(int64_t4, 0xADD1675D2FC65F86, select(v<w,v,w)-min(v,w))
    FOLD(int64_t4, 0x85B3940F700D30ED, clamp(v,w,w))
    FOLD(int64_t4, 0xB60455C41D55E325, firstbithigh(v).xyzw==0u)
    FOLD(int64_t4, 0x6E9BB2DF54905E23, v.wzyx-v)
}

#if defined(SHADER_MATH_HAS_HALF)
void test_half4(const Inputs& in) {
    FOLD(half4, 0x74EF37934EC1B5C1, v)
    FOLD(half4, 0x74EF37934EC1B5C1, -(-v))
    FOLD(half4, 0x2561FAA5B96A61C0, abs(-v))
    FOLD(half4, 0x9FC979C2EE3FAFA4, v*-1.0h)
    FOLD(half4, 0xB9EDD2DA4B85F640, v-v)
    FOLD(half4, 0x7DD07E4E9511BA91, v+0.0h)
    FOLD(half4, 0xAD2280EC6AEAE0A9, min(v,-v))
    FOLD(half4, 0x64D2497F64401246, max(v,-v))
    FOLD(half4, 0x71D06EED0DFD6AC2, saturate(-v))
    FOLD(half4, 0x73395B9A411824FC, select(v==w,v,-w))
    FOLD(half4, 0x985DBD90D6ABDD43, (v+w)-w)
    FOLD(half4, 0xFBCB8E402A9C4B15, v/w)
    FOLD(half4, 0x1303715983ECF351, v*w)
    FOLD(half4, 0x5B1539864B984074, v.wzyx)
}
#endif
#undef FOLD
}  // namespace

void test_folds() {
    static const Inputs in;
    test_float4(in);
    test_int4(in);
    test_double4(in);
    test_int16_t4(in);
    test_uint16_t4(in);
    test_int64_t4(in);
#if defined(SHADER_MATH_HAS_HALF)
    test_half4(in);
#endif
}
