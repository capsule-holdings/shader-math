// Which calls clang warns about, checked by its -verify option while this file
// compiles (CMakeLists.txt): an int variable next to a 16-bit integer vector
// of HLSL takes the vector's type, as a literal does. So does a constant beyond 16 bits.
#include <shader_math/hlsl.hpp>

using namespace shader_math::hlsl;

int warned(int16_t3 v, uint16_t2 u, int k) {
    int r = 0;
    r += (v * k).x;               // expected-warning {{this int takes the 16-bit type}}
    r += (k - u).x;               // expected-warning {{this int takes the 16-bit type}}
    r += (v.xy + k).x;            // expected-warning {{this int takes the 16-bit type}}
    r += (v & k).x;               // expected-warning {{this int takes the 16-bit type}}
    r += (v % k).x;               // expected-warning {{this int takes the 16-bit type}}
    r += any(v < k);              // expected-warning {{this int takes the 16-bit type}}
    r += max(v, k).x;             // expected-warning {{this int takes the 16-bit type}}
    r += clamp(v, 0, k).x;        // expected-warning {{this int takes the 16-bit type}}
    r += mad(v, k, 1).x;          // expected-warning {{this int takes the 16-bit type}}
    r += mul(v, k).x;             // expected-warning {{this int takes the 16-bit type}}
    r += dot(v, k);               // expected-warning {{this int takes the 16-bit type}}
    r += select(v > 0, v, k).x;   // expected-warning {{this int takes the 16-bit type}}
    constexpr int c = 100000;
    r += (v * c).x;               // expected-warning {{this int takes the 16-bit type}}
    r += max(v, -40000).x;        // expected-warning {{this int takes the 16-bit type}}
    return r;
}

int not_warned(int16_t3 v, int3 i, float3 f, int k) {
    constexpr int c = 3;
    int r = 0;
    r += (v * 2).x + (5 - v).x + (v * c).x + (v & 15).x + any(v < 3) + (v & 0xFFFF).x;  // constants
    r += max(v, 2).x + clamp(v, -1, 6).x + select(v > 0, v, 0).x;
    r += (v * (int3)k).x + max(v, int3(k)).x + (v * (int16_t)k).x;        // typed
    r += v.x * k + max(v.x, k);                                           // an int between scalars
    r += (i * k).x + int((f * k).x) + (v << k).x;                         // nothing cut
    v += k;                                                               // stored in 16 bits anyway
    v /= k;
    return r + v.x;
}
