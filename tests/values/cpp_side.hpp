// C++ side of tests/values/run.py: reads the inputs and stores the results the
// way the generated kernels do.
#pragma once
#include <shader_math/shader_math.hpp>

#include <cstdint>
#include <cstring>
#include <string>

extern const std::uint32_t* in_words;
extern std::uint32_t* cur;

inline constexpr int kArgs = 10, kComps = 16;

template <class T, int Kind>
inline T read_input(int arg, int comp) {
    const std::uint32_t* p = in_words + ((Kind * kArgs + arg) * kComps + comp) * 2;
    T v;
    std::memcpy(&v, p, sizeof(T));  // little-endian: 16-bit values are in the low half
    return v;
}
#define I_f(a, c) read_input<float, 0>(a, c)
#define I_h(a, c) read_input<::shader_math::hlsl::half, 1>(a, c)
#define I_d(a, c) read_input<double, 2>(a, c)
#define I_i(a, c) read_input<std::int32_t, 3>(a, c)
#define I_u(a, c) read_input<std::uint32_t, 4>(a, c)
#define I_s(a, c) read_input<std::int16_t, 5>(a, c)
#define I_t(a, c) read_input<std::uint16_t, 6>(a, c)
#define I_l(a, c) read_input<std::int64_t, 7>(a, c)
#define I_m(a, c) read_input<std::uint64_t, 8>(a, c)
#define I_b(a, c) (read_input<std::uint32_t, 9>(a, c) != 0)

template <class T>
inline void store_output(const T& v) {
    std::uint32_t w[2] = {0, 0};
    std::memcpy(w, &v, sizeof(T));
    *cur++ = w[0];
    if (sizeof(T) == 8) *cur++ = w[1];
}
inline void O_f(float v) { store_output(v); }
#if defined(SHADER_MATH_HAS_HALF)
inline void O_h(::shader_math::hlsl::half v) { store_output(v); }
#endif
inline void O_d(double v) { store_output(v); }
inline void O_i(std::int32_t v) { store_output(v); }
inline void O_u(std::uint32_t v) { store_output(v); }
inline void O_s(std::int16_t v) { store_output(v); }
inline void O_t(std::uint16_t v) { store_output(v); }
inline void O_l(std::int64_t v) { store_output(v); }
inline void O_m(std::uint64_t v) { store_output(v); }
inline void O_b(bool v) { store_output<std::uint32_t>(v ? 1u : 0u); }
