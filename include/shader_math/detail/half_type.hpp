// Half (binary16) scalar type.
//   GCC/Clang: half_t = _Float16 (native or promoted arithmetic, IEEE binary16).
//   MSVC:      half_t = binary16, a bit-stored software type; every operation
//              converts through float. Rounding therefore differs from a true
//              half ALU by one extra float rounding per operation.
// Included exclusively via <shader_math/simd.hpp>; do not include directly.
#pragma once

#if !defined(SHADER_MATH_SIMD_DISPATCH)
#  error "shader-math: include <shader_math/simd.hpp> instead of detail/half_type.hpp"
#endif

namespace shader_math {
namespace detail {

#if defined(SHADER_MATH_HALF_IS_FLOAT16)

using half_t = _Float16;

#else

// the scalars of syntax.hpp convert to half by themselves
template <class T, class Lg>
struct shader_scalar;
template <class T, class Lg>
struct shader_value;
template <class T, class Lg>
struct shader_whole;
template <class P>
inline constexpr bool converts_to_half_v = false;
template <class T, class Lg>
inline constexpr bool converts_to_half_v<shader_scalar<T, Lg>> = true;
template <class T, class Lg>
inline constexpr bool converts_to_half_v<shader_value<T, Lg>> = true;
template <class T, class Lg>
inline constexpr bool converts_to_half_v<shader_whole<T, Lg>> = true;

// Software binary16 for compilers without _Float16 (MSVC): the bits, with
// every operation through float (half_bits converts). It converts and mixes as
// _Float16 does: with float and double it computes in their type, with an
// integer in half.
struct binary16 {
    unsigned short bits_;
#if defined(SHADER_MATH_HAS_F16C)
    static SHADER_MATH_INLINE float to_f32(unsigned short h) { return _mm_cvtss_f32(vex::half_to_float(_mm_cvtsi32_si128(h))); }
    static SHADER_MATH_INLINE unsigned short from_f32(float f) {
        // (not _mm_set_ss: MSVC 19.44 crashes where it folds this for a constant)
        return static_cast<unsigned short>(_mm_cvtsi128_si32(vex::float_to_half<_MM_FROUND_TO_NEAREST_INT>(_mm_load_ss(&f))));
    }
#elif defined(SHADER_MATH_ISA_SSE2)
    static SHADER_MATH_INLINE float to_f32(unsigned short h) { return _mm_cvtss_f32(sse2_half_to_float<true>(_mm_cvtsi32_si128(h))); }
    static SHADER_MATH_INLINE unsigned short from_f32(float f) {
        return static_cast<unsigned short>(_mm_cvtsi128_si32(sse2_float_to_half<true>(_mm_set_ss(f))));
    }
#else
    static SHADER_MATH_INLINE float to_f32(unsigned short h) { return half_bits::to_f32(h); }
    static SHADER_MATH_INLINE unsigned short from_f32(float f) { return half_bits::from_f32(f); }
#endif
    // to float with the last bit set where that is not exact, so that the value
    // is not rounded twice
    static SHADER_MATH_INLINE unsigned short from_f64(double d) {
        const float f = static_cast<float>(d);
        const double back = static_cast<double>(f);
        if (back == d || d != d) return from_f32(f);
        std::uint32_t u;
        std::memcpy(&u, &f, sizeof(u));
        if (!(u & 1u)) u += (back < d) == (d > 0.0) ? 1u : ~0u;
        float odd;
        std::memcpy(&odd, &u, sizeof(odd));
        return from_f32(odd);
    }

    SHADER_MATH_INLINE binary16() : bits_(0) {}
    // templates, so that half(v.x) does not have to choose between them
    template <class A>
        requires std::is_arithmetic_v<A>
    SHADER_MATH_INLINE binary16(A a) {
        if constexpr (sizeof(A) > 4 && std::is_floating_point_v<A>)
            bits_ = from_f64(static_cast<double>(a));
        else
            bits_ = from_f32(static_cast<float>(a));
    }
#if defined(__ARM_FP16_FORMAT_IEEE)
    // the element type of ARM's half registers (__fp16 is no parameter type)
    template <class A>
        requires std::is_same_v<A, __fp16>
    SHADER_MATH_INLINE binary16(const A& a) : bits_(from_f32(static_cast<float>(a))) {}
#endif
    // a component (half(v.x)) or a vector (its first component)
    template <class P>
        requires(std::is_class_v<P> && !std::is_same_v<P, binary16> && !converts_to_half_v<P> &&
                 requires(const P& p) { static_cast<float>(p); })
    SHADER_MATH_INLINE explicit(!std::is_convertible_v<const P&, long long>) binary16(const P& p)
        : bits_(from_f32(static_cast<float>(p))) {}
    SHADER_MATH_INLINE operator float() const { return to_f32(bits_); }

    SHADER_MATH_INLINE binary16 operator+() const { return *this; }
    SHADER_MATH_INLINE binary16 operator-() const { return binary16(-to_f32(bits_)); }
    SHADER_MATH_INLINE binary16& operator++() { return *this = binary16(to_f32(bits_) + 1.0f); }
    SHADER_MATH_INLINE binary16& operator--() { return *this = binary16(to_f32(bits_) - 1.0f); }
    SHADER_MATH_INLINE binary16 operator++(int) {
        const binary16 old = *this;
        ++*this;
        return old;
    }
    SHADER_MATH_INLINE binary16 operator--(int) {
        const binary16 old = *this;
        --*this;
        return old;
    }

    // the type that a half and an A compute in, float at least
    template <class A>
    using with = std::conditional_t<std::is_floating_point_v<A>, A, binary16>;
    template <class A>
    using wide = std::conditional_t<std::is_floating_point_v<A>, A, float>;
    template <class A>
    static SHADER_MATH_INLINE wide<A> widen(A a) {
        return static_cast<wide<A>>(static_cast<with<A>>(a));
    }

#define SM_B16_ARITH(sym)                                                     \
    SHADER_MATH_INLINE friend binary16 operator sym(binary16 a, binary16 b) { \
        return binary16(static_cast<float>(a) sym static_cast<float>(b));     \
    }                                                                         \
    template <class A>                                                        \
        requires std::is_arithmetic_v<A>                                      \
    SHADER_MATH_INLINE friend with<A> operator sym(binary16 a, A b) {         \
        return with<A>(static_cast<float>(a) sym widen(b));                   \
    }                                                                         \
    template <class A>                                                        \
        requires std::is_arithmetic_v<A>                                      \
    SHADER_MATH_INLINE friend with<A> operator sym(A a, binary16 b) {         \
        return with<A>(widen(a) sym static_cast<float>(b));                   \
    }                                                                         \
    SHADER_MATH_INLINE binary16& operator sym##=(binary16 b) {                \
        return *this = *this sym b;                                           \
    }                                                                         \
    template <class A>                                                        \
        requires std::is_arithmetic_v<A>                                      \
    SHADER_MATH_INLINE binary16& operator sym##=(A b) {                       \
        return *this = binary16(*this sym b);                                 \
    }
    SM_B16_ARITH(+)
    SM_B16_ARITH(-)
    SM_B16_ARITH(*)
    SM_B16_ARITH(/)
#undef SM_B16_ARITH

#define SM_B16_CMP(sym)                                                     \
    SHADER_MATH_INLINE friend bool operator sym(binary16 a, binary16 b) {   \
        return static_cast<float>(a) sym static_cast<float>(b);             \
    }                                                                       \
    template <class A>                                                      \
        requires std::is_arithmetic_v<A>                                    \
    SHADER_MATH_INLINE friend bool operator sym(binary16 a, A b) {          \
        return static_cast<float>(a) sym widen(b);                          \
    }                                                                       \
    template <class A>                                                      \
        requires std::is_arithmetic_v<A>                                    \
    SHADER_MATH_INLINE friend bool operator sym(A a, binary16 b) {          \
        return widen(a) sym static_cast<float>(b);                          \
    }
    SM_B16_CMP(==)
    SM_B16_CMP(!=)
    SM_B16_CMP(<)
    SM_B16_CMP(<=)
    SM_B16_CMP(>)
    SM_B16_CMP(>=)
#undef SM_B16_CMP
};

using half_t = binary16;

#endif  // SHADER_MATH_HALF_IS_FLOAT16

static_assert(sizeof(half_t) == 2, "shader-math: half must be 16 bits");

}  // namespace detail
}  // namespace shader_math
