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

// --constant: the inputs are literals, given by their bits, for the compiler to
// compute with. The cases are inlined, as it does not do so across a call.
#if defined(_MSC_VER)
#  define SM_CASE static __forceinline
#  define SM_CONSTANTS static __declspec(noinline)
#else
#  define SM_CASE static inline __attribute__((__always_inline__))
#  define SM_CONSTANTS static __attribute__((__noinline__))
#endif
template <class T, class B>
SHADER_MATH_INLINE T constant_input(B bits) {
    static_assert(sizeof(T) == sizeof(B));
    T v;
    std::memcpy(&v, &bits, sizeof(T));
    return v;
}
#define C_f(w) constant_input<float>(std::uint32_t(w))
#define C_h(w) constant_input<::shader_math::hlsl::half>(std::uint16_t(w))
#define C_d(w) constant_input<double>(std::uint64_t(w))
#define C_i(w) std::int32_t(std::uint32_t(w))
#define C_u(w) std::uint32_t(w)
#define C_s(w) std::int16_t(std::uint16_t(w))
#define C_t(w) std::uint16_t(w)
#define C_l(w) std::int64_t(std::uint64_t(w))
#define C_m(w) std::uint64_t(w)
#define C_b(w) ((w) != 0)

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
// a double variable between the syntax headers converts explicitly
template <class Lg>
void O_d(const ::shader_math::detail::shader_scalar<double, Lg>& v) { store_output(static_cast<double>(v)); }
inline void O_i(std::int32_t v) { store_output(v); }
inline void O_u(std::uint32_t v) { store_output(v); }
inline void O_s(std::int16_t v) { store_output(v); }
inline void O_t(std::uint16_t v) { store_output(v); }
inline void O_l(std::int64_t v) { store_output(v); }
inline void O_m(std::uint64_t v) { store_output(v); }
inline void O_b(bool v) { store_output<std::uint32_t>(v ? 1u : 0u); }
