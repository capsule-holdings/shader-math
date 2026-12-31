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
    void add(std::uint64_t x) { value = (value ^ x) * 1099511628211u; }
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
    FOLD(float4, 0xB1D5D062D869CC34, v)
    FOLD(float4, 0xB1D5D062D869CC34, -(-v))
    FOLD(float4, 0xAA34E97597D7081F, abs(-v))
    FOLD(float4, 0x898256C3D32AE301, -abs(-v))
    FOLD(float4, 0x935C79E80C48AE82, v*-1.0f)
    FOLD(float4, 0x135C79E80C48AE82, 0.0f-v)
    FOLD(float4, 0xB1D5D062D869CC34, v+0.0f)
    FOLD(float4, 0xB1D5D062D869CC34, v-0.0f)
    FOLD(float4, 0x2B96EF4B1DABE818, v-v)
    FOLD(float4, 0x09C5551E78C74F81, v/v)
    FOLD(float4, 0xAB96EF4B1DABE818, v*0.0f)
    FOLD(float4, 0xB1D5D062D869CC34, min(v,v))
    FOLD(float4, 0x2A34E97597D7081F, max(v,-v))
    FOLD(float4, 0x898256C3D32AE301, min(v,-v))
    FOLD(float4, 0xB1D5D062D869CC34, abs(v)*sign(v))
    FOLD(float4, 0xEFB47AC7DF7B18AD, saturate(-v))
    FOLD(float4, 0x528AA2C1DE525F5D, -saturate(v))
    FOLD(float4, 0x2D4D392CD4C140F1, sqrt(v*v))
    FOLD(float4, 0x6022AE38B7A1FEDB, asfloat(asint(v)^asint(w)))
    FOLD(float4, 0xAA34E97597D7081F, asfloat(asint(v)&int4(0x7FFFFFFF,0x7FFFFFFF,0x7FFFFFFF,0x7FFFFFFF)))
    FOLD(float4, 0x898256C3D32AE301, asfloat(asuint(v)|0x80000000u))
    FOLD(float4, 0xB27E6252A148A7EF, select(v==w,v,-w))
    FOLD(float4, 0xE523292D19CCA28E, select(v!=v,w,v))
    FOLD(float4, 0xBB061750A0E050A5, select(isnan(v),float4(0,0,0,0),v))
    FOLD(float4, 0xF29D99D7BBE4A989, float4(int4(v)))
    FOLD(float4, 0x0815FF196A495A1B, float4(v<w))
    FOLD(float4, 0x3FD8837F787D050E, frac(-v))
    FOLD(float4, 0x69DA266BE10EA82D, floor(-v))
    FOLD(float4, 0xAFDA730EADC5709A, ceil(-v))
    FOLD(float4, 0xAFDA730EADC5709A, -floor(v))
    FOLD(float4, 0x768367583A073E55, trunc(v)-v)
    FOLD(float4, 0x79C5167E4D0BA40B, step(w,v)*v)
    FOLD(float4, 0x822B92C6B71D4C47, clamp(v,w,w))
    FOLD(float4, 0x0A08EC597B1A7B3A, (v+w)-w)
    FOLD(float4, 0x6E6AB889E1411BCB, 2.0f/v)
    FOLD(float4, 0x10CBC3C87AFD6AEF, v.xxxx-v)
    FOLD(float4, 0x88FF5E0C8386F584, (-v).wzyx)
    FOLD(float4, 0x7931D04192D4E8BC, fmod(-v,w))
    FOLD(float4, 0xC0683C43EE9D1E75, pow(abs(v),2.0f))
    FOLD(float4, 0xDEBC4CDD99B50B80, float4(v.xy,-v.zw))
}

void test_int4(const Inputs& in) {
    FOLD(int4, 0xBE5D62C7A32DBE24, v+1)
    FOLD(int4, 0xE418F29EDA26D5DE, v-1)
    FOLD(int4, 0xFD9E608D90F701C3, v*2)
    FOLD(int4, 0x6BCDD38E03187B8A, abs(v))
    FOLD(int4, 0xAE38223B0DD33074, v)
    FOLD(int4, 0xAE38223B0DD33074, -(-v))
    FOLD(int4, 0x6BCDD38E03187B8A, abs(-v))
    FOLD(int4, 0x5F3956ACBBB66A46, v*-1)
    FOLD(int4, 0x5F3956ACBBB66A46, 0-v)
    FOLD(int4, 0x5300A18F62D97D00, v^-1)
    FOLD(int4, 0x5300A18F62D97D00, ~v)
    FOLD(int4, 0x5F3956ACBBB66A46, ~v+1)
    FOLD(int4, 0x5F3956ACBBB66A46, v/-1)
    FOLD(int4, 0x77DAB20EFE9C5D55, v%-1)
    FOLD(int4, 0x394555DA4CF31F59, v/2)
    FOLD(int4, 0x6F18A73FCC3C3CB3, v%2)
    FOLD(int4, 0x14F7ED48EF96B1FA, v/4)
    FOLD(int4, 0x73A181CF2A24C59A, v%4)
    FOLD(int4, 0x288E9C3F16E6BE71, v/7)
    FOLD(int4, 0x8095E1B160007497, v%7)
    FOLD(int4, 0x70CE9EA07C05F4F2, v>>31)
    FOLD(int4, 0x56A10CBB5369FB9B, (v>>1)<<1)
    FOLD(int4, 0x426C5DEEB9E923EA, v&-v)
    FOLD(int4, 0x6D6F228F2F750932, v&(v-1))
    FOLD(int4, 0x4A7290897A0CF2D1, v|-v)
    FOLD(int4, 0xAE38223B0DD33074, (v^w)^w)
    FOLD(int4, 0xAE38223B0DD33074, (v+w)-w)
    FOLD(int4, 0x81B94A5952832DD0, min(v,-v))
    FOLD(int4, 0x6BCDD38E03187B8A, max(v,-v))
    FOLD(int4, 0xA2AE36A46CB52EC4, abs(v)-v)
    FOLD(int4, 0x77DAB20EFE9C5D55, v*0)
    FOLD(int4, 0x77DAB20EFE9C5D55, v-v)
    FOLD(int4, 0xA39AB5551C618FA8, v/v)
    FOLD(int4, 0x2759CDEA2B98BFDC, v%v)
    FOLD(int4, 0xAE38223B0DD33074, v<<32)
    FOLD(int4, 0xC35044E269FA3573, v>>33)
    FOLD(int4, 0x3892C1CF05F84009, int4(uint4(v)>>1))
    FOLD(int4, 0xC6614D18A0801048, int4(uint4(v)/3u))
    FOLD(int4, 0x73A14A560CAF3DD6, int4(uint4(v)%10u))
    FOLD(int4, 0x0D22621FBF22DA30, int4(uint4(v)/uint4(w)))
    FOLD(int4, 0x004CCE8756A342EA, v/w)
    FOLD(int4, 0x0D57C4164A436D6D, v%w)
    FOLD(int4, 0x5B9BC408A10B7E00, (v/w)*w+v%w)
    FOLD(int4, 0x451B06FD8F1B3163, int4(v<w))
    FOLD(int4, 0xA3CC7D0DB0DDD90C, int4(uint4(v)<uint4(w)))
    FOLD(int4, 0x77DAB20EFE9C5D55, select(v<w,v,w)-min(v,w))
    FOLD(int4, 0x6D47614DCD1B2A4D, sign(v))
    FOLD(int4, 0x6D2D78C3C2BF31A9, clamp(v,w,w))
    FOLD(int4, 0x894C5877D5134D07, countbits(v).xyzw+0u==0u)
    FOLD(int4, 0xA54BED08986E4DFE, firstbithigh(v).xyzw==0u)
    FOLD(int4, 0xAE38223B0DD33074, reversebits(reversebits(v)))
    FOLD(int4, 0xAE38223B0DD33074, int4(float4(v)))
    FOLD(int4, 0x86007A0305F77F89, v.wzyx-v)
}

void test_double4(const Inputs& in) {
    FOLD(double4, 0xB1D5D062D869CC34, v)
    FOLD(double4, 0xB1D5D062D869CC34, -(-v))
    FOLD(double4, 0xAA34E97597D7081F, abs(-v))
    FOLD(double4, 0x898256C3D32AE301, -abs(-v))
    FOLD(double4, 0x935C79E80C48AE82, v*-1.0)
    FOLD(double4, 0x135C79E80C48AE82, 0.0-v)
    FOLD(double4, 0xB1D5D062D869CC34, v+0.0)
    FOLD(double4, 0xB1D5D062D869CC34, v-0.0)
    FOLD(double4, 0x2B96EF4B1DABE818, v-v)
    FOLD(double4, 0x09C5551E78C74F81, v/v)
    FOLD(double4, 0xAB96EF4B1DABE818, v*0.0)
    FOLD(double4, 0xB1D5D062D869CC34, min(v,v))
    FOLD(double4, 0x2A34E97597D7081F, max(v,-v))
    FOLD(double4, 0x898256C3D32AE301, min(v,-v))
    FOLD(double4, 0xEFB47AC7DF7B18AD, saturate(-v))
    FOLD(double4, 0x528AA2C1DE525F5D, -saturate(v))
    FOLD(double4, 0xB27E6252A148A7EF, select(v==w,v,-w))
    FOLD(double4, 0xE523292D19CCA28E, select(v!=v,w,v))
    FOLD(double4, 0x822B92C6B71D4C47, clamp(v,w,w))
    FOLD(double4, 0x0A08EC597B1A7B3A, (v+w)-w)
    FOLD(double4, 0x44B74A05F9F69861, 2.0/v)
    FOLD(double4, 0x10CBC3C87AFD6AEF, v.xxxx-v)
    FOLD(double4, 0x88FF5E0C8386F584, (-v).wzyx)
}

void test_int16_t4(const Inputs& in) {
    FOLD(int16_t4, 0x073BA5ABB9E35686, v)
    FOLD(int16_t4, 0x073BA5ABB9E35686, -(-v))
    FOLD(int16_t4, 0x2EB4ED59DFEAC517, abs(-v))
    FOLD(int16_t4, 0x1996C407F03879BE, v*-1)
    FOLD(int16_t4, 0x1996C407F03879BE, 0-v)
    FOLD(int16_t4, 0x8A31371172976B1D, v^-1)
    FOLD(int16_t4, 0x8A31371172976B1D, ~v)
    FOLD(int16_t4, 0x1996C407F03879BE, ~v+1)
    FOLD(int16_t4, 0x1996C407F03879BE, v/-1)
    FOLD(int16_t4, 0xB3975FB5A440FEDF, v%-1)
    FOLD(int16_t4, 0x59FFF6F3B74D3F06, v/2)
    FOLD(int16_t4, 0xFDC281EDBECD7ECF, v%2)
    FOLD(int16_t4, 0xA1C7E9C9CF347D95, v/4)
    FOLD(int16_t4, 0x8E6821DA251BF6C3, v%4)
    FOLD(int16_t4, 0xE421D10AC0319EC2, v/7)
    FOLD(int16_t4, 0x769B0E7567EF19C4, v%7)
    FOLD(int16_t4, 0x932E4188313C329D, v>>31)
    FOLD(int16_t4, 0xDD4DD208B91F7457, (v>>1)<<1)
    FOLD(int16_t4, 0x759BDB12C80E755E, v&-v)
    FOLD(int16_t4, 0x032B062D1A88B601, v&(v-1))
    FOLD(int16_t4, 0xA8FFF5BB0049FD79, v|-v)
    FOLD(int16_t4, 0x073BA5ABB9E35686, (v^w)^w)
    FOLD(int16_t4, 0x073BA5ABB9E35686, (v+w)-w)
    FOLD(int16_t4, 0x7CDE695DFC3F8027, min(v,-v))
    FOLD(int16_t4, 0x2EB4ED59DFEAC517, max(v,-v))
    FOLD(int16_t4, 0xA11DF64EAD796297, abs(v)-v)
    FOLD(int16_t4, 0xB3975FB5A440FEDF, v*0)
    FOLD(int16_t4, 0xB3975FB5A440FEDF, v-v)
    FOLD(int16_t4, 0xE7678ED5EA2319ED, v/v)
    FOLD(int16_t4, 0xD401506AFA3EDFA3, v%v)
    FOLD(int16_t4, 0xC21A40FC2797929D, v/w)
    FOLD(int16_t4, 0xA3937979086B32A9, v%w)
    FOLD(int16_t4, 0xA490BE525D727655, (v/w)*w+v%w)
    FOLD(int16_t4, 0xB3975FB5A440FEDF, select(v<w,v,w)-min(v,w))
    FOLD(int16_t4, 0x4404E1254A178AEC, clamp(v,w,w))
    FOLD(int16_t4, 0xA54BED08986E4DFE, firstbithigh(v).xyzw==0u)
    FOLD(int16_t4, 0x8F28CEF2819C17DD, v.wzyx-v)
}

void test_uint16_t4(const Inputs& in) {
    FOLD(uint16_t4, 0xC1C4EADA04475686, v)
    FOLD(uint16_t4, 0xC1C4EADA04475686, -(-v))
    FOLD(uint16_t4, 0x039473518E2182C5, 0-v)
    FOLD(uint16_t4, 0xE79231945BCFC68D, ~v)
    FOLD(uint16_t4, 0x039473518E2182C5, ~v+1)
    FOLD(uint16_t4, 0x447C0C4D7C379F73, v/2)
    FOLD(uint16_t4, 0xAB7ABD5500B00D2E, v%2)
    FOLD(uint16_t4, 0x8BB9F3F8177CD155, v/4)
    FOLD(uint16_t4, 0x5FC27DBFD731DD55, v%4)
    FOLD(uint16_t4, 0xC0B1EFCD0ED49913, v/7)
    FOLD(uint16_t4, 0xE255AC96840D6F88, v%7)
    FOLD(uint16_t4, 0x88B34055632E0EB5, v>>31)
    FOLD(uint16_t4, 0xC2B9DA45F9137457, (v>>1)<<1)
    FOLD(uint16_t4, 0xCEC7B60D7F78A7DB, v&-v)
    FOLD(uint16_t4, 0x27A3ADC683629DDB, v|-v)
    FOLD(uint16_t4, 0xC1C4EADA04475686, (v^w)^w)
    FOLD(uint16_t4, 0xC1C4EADA04475686, (v+w)-w)
    FOLD(uint16_t4, 0x58820CA440BC2C4E, min(v,-v))
    FOLD(uint16_t4, 0xB7C6A37964F62089, max(v,-v))
    FOLD(uint16_t4, 0xD2F7099A3B73E659, v*0)
    FOLD(uint16_t4, 0xD2F7099A3B73E659, v-v)
    FOLD(uint16_t4, 0x17D234EDC1757A1F, v/v)
    FOLD(uint16_t4, 0x2604FA6727A4AA69, v%v)
    FOLD(uint16_t4, 0x0A0FEA826D7BB20A, v/w)
    FOLD(uint16_t4, 0xDDB4476F0CAEBFF2, v%w)
    FOLD(uint16_t4, 0x16EAA294DEADFB0B, (v/w)*w+v%w)
    FOLD(uint16_t4, 0xD2F7099A3B73E659, select(v<w,v,w)-min(v,w))
    FOLD(uint16_t4, 0x3CF8D44E1FF0B499, clamp(v,w,w))
    FOLD(uint16_t4, 0xA54BED08986E4DFE, firstbithigh(v).xyzw==0u)
    FOLD(uint16_t4, 0xE5D76B7831ECA6A0, v.wzyx-v)
}

void test_int64_t4(const Inputs& in) {
    FOLD(int64_t4, 0xD2FEACF6AEC8C1C0, v)
    FOLD(int64_t4, 0xD2FEACF6AEC8C1C0, -(-v))
    FOLD(int64_t4, 0x6FD2BFA60BEB07D0, abs(-v))
    FOLD(int64_t4, 0xC47331BD36E91C28, v*-1)
    FOLD(int64_t4, 0xC47331BD36E91C28, 0-v)
    FOLD(int64_t4, 0x5300A18F62D97D00, v^-1)
    FOLD(int64_t4, 0x5300A18F62D97D00, ~v)
    FOLD(int64_t4, 0xC47331BD36E91C28, ~v+1)
    FOLD(int64_t4, 0xC47331BD36E91C28, v/-1)
    FOLD(int64_t4, 0x77DAB20EFE9C5D55, v%-1)
    FOLD(int64_t4, 0x394555DA4CF31F59, v/2)
    FOLD(int64_t4, 0x6F18A73FCC3C3CB3, v%2)
    FOLD(int64_t4, 0x14F7ED48EF96B1FA, v/4)
    FOLD(int64_t4, 0x73A181CF2A24C59A, v%4)
    FOLD(int64_t4, 0x288E9C3F16E6BE71, v/7)
    FOLD(int64_t4, 0x8095E1B160007497, v%7)
    FOLD(int64_t4, 0x7B679776F45F8CE7, (v>>1)<<1)
    FOLD(int64_t4, 0xC5D2EC69684D151C, v&-v)
    FOLD(int64_t4, 0x9D167DF7ADC9CF85, v&(v-1))
    FOLD(int64_t4, 0x3AF647E9A0DD5DC5, v|-v)
    FOLD(int64_t4, 0xD2FEACF6AEC8C1C0, (v^w)^w)
    FOLD(int64_t4, 0xD2FEACF6AEC8C1C0, (v+w)-w)
    FOLD(int64_t4, 0xF781CB656356BD28, min(v,-v))
    FOLD(int64_t4, 0x6FD2BFA60BEB07D0, max(v,-v))
    FOLD(int64_t4, 0x8B2D7E8070C4694F, abs(v)-v)
    FOLD(int64_t4, 0x77DAB20EFE9C5D55, v*0)
    FOLD(int64_t4, 0x77DAB20EFE9C5D55, v-v)
    FOLD(int64_t4, 0xA39AB5551C618FA8, v/v)
    FOLD(int64_t4, 0x2759CDEA2B98BFDC, v%v)
    FOLD(int64_t4, 0xBBD681AF573CF942, v<<32)
    FOLD(int64_t4, 0x3461D02FC242348F, v/w)
    FOLD(int64_t4, 0x0D57C4164A436D6D, v%w)
    FOLD(int64_t4, 0xF6E6F9E33E81BD0B, (v/w)*w+v%w)
    FOLD(int64_t4, 0x77DAB20EFE9C5D55, select(v<w,v,w)-min(v,w))
    FOLD(int64_t4, 0x6008EF4071E46513, clamp(v,w,w))
    FOLD(int64_t4, 0xA54BED08986E4DFE, firstbithigh(v).xyzw==0u)
    FOLD(int64_t4, 0xA78F688022D9FC7A, v.wzyx-v)
}

#if defined(SHADER_MATH_HAS_HALF)
void test_half4(const Inputs& in) {
    FOLD(half4, 0xEC343B495C4BE63C, v)
    FOLD(half4, 0xEC343B495C4BE63C, -(-v))
    FOLD(half4, 0x8EC319081B77DA51, abs(-v))
    FOLD(half4, 0xBE52911FFA6D105E, v*-1.0h)
    FOLD(half4, 0x46577CE89C991371, v-v)
    FOLD(half4, 0x6C343B495C4BE63C, v+0.0h)
    FOLD(half4, 0x30E5F6A84C5716B3, min(v,-v))
    FOLD(half4, 0x0EC319081B77DA51, max(v,-v))
    FOLD(half4, 0x0E4B237D845BBD87, saturate(-v))
    FOLD(half4, 0x5C3B3C3E12E1692A, select(v==w,v,-w))
    FOLD(half4, 0xE8098BF8DB0B0B42, (v+w)-w)
    FOLD(half4, 0x8043FADD22A40948, v/w)
    FOLD(half4, 0xE182BE67B7016576, v*w)
    FOLD(half4, 0xA2A406A07D910ED8, v.wzyx)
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
