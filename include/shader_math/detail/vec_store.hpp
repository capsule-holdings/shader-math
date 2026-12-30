// The storage of a language's vectors: the register and every swizzle member.
// glsl.hpp and hlsl.hpp each include this file with their own letters, so that
// a program that uses one language does not read the members of the other.
//   SM_STORE_LANG            the language's tag
//   SM_STORE_SETS2, 3, 4     the swizzle sets (xyzw, rgba, ...) by width
// No #pragma once: the file is read once per language.
#if !defined(SM_STORE_LANG)
#  error "shader-math: include <shader_math/glsl.hpp> or <shader_math/hlsl.hpp> instead of detail/vec_store.hpp"
#endif

namespace shader_math {
namespace detail {

// ---- swizzle member generation ------------------------------------------
// A vector of width K declares every swizzle of 1 to 4 components over its
// first K letters of each set (xyzw, rgba and, for glsl, stpq), so a
// component past the width (float2(...).z) is not a member at all. Swizzles
// that select the same lanes share one proxy type, whichever set names them.
// The letters arrive as arguments L0..; the parameters (pre, i0..i2, L0..L3)
// never share a spelling with them.
#define SM_S2_R2(pre, i0, L0, L1) \
    SM_SW2(pre##L0, i0, 0)        \
    SM_SW2(pre##L1, i0, 1)
#define SM_S2_R3(pre, i0, i1, L0, L1) \
    SM_SW3(pre##L0, i0, i1, 0)        \
    SM_SW3(pre##L1, i0, i1, 1)
#define SM_S2_P3(pre, i0, L0, L1)    \
    SM_S2_R3(pre##L0, i0, 0, L0, L1) \
    SM_S2_R3(pre##L1, i0, 1, L0, L1)
#define SM_S2_R4(pre, i0, i1, i2, L0, L1) \
    SM_SW4(pre##L0, i0, i1, i2, 0)        \
    SM_SW4(pre##L1, i0, i1, i2, 1)
#define SM_S2_P4(pre, i0, i1, L0, L1)    \
    SM_S2_R4(pre##L0, i0, i1, 0, L0, L1) \
    SM_S2_R4(pre##L1, i0, i1, 1, L0, L1)
#define SM_S2_C4(pre, i0, L0, L1)    \
    SM_S2_P4(pre##L0, i0, 0, L0, L1) \
    SM_S2_P4(pre##L1, i0, 1, L0, L1)
#define SM_SGEN2(L0, L1)    \
    SM_SW1(L0, 0)           \
    SM_SW1(L1, 1)           \
    SM_S2_R2(L0, 0, L0, L1) \
    SM_S2_R2(L1, 1, L0, L1) \
    SM_S2_P3(L0, 0, L0, L1) \
    SM_S2_P3(L1, 1, L0, L1) \
    SM_S2_C4(L0, 0, L0, L1) \
    SM_S2_C4(L1, 1, L0, L1)

#define SM_S3_R2(pre, i0, L0, L1, L2) \
    SM_SW2(pre##L0, i0, 0)            \
    SM_SW2(pre##L1, i0, 1)            \
    SM_SW2(pre##L2, i0, 2)
#define SM_S3_R3(pre, i0, i1, L0, L1, L2) \
    SM_SW3(pre##L0, i0, i1, 0)            \
    SM_SW3(pre##L1, i0, i1, 1)            \
    SM_SW3(pre##L2, i0, i1, 2)
#define SM_S3_P3(pre, i0, L0, L1, L2)    \
    SM_S3_R3(pre##L0, i0, 0, L0, L1, L2) \
    SM_S3_R3(pre##L1, i0, 1, L0, L1, L2) \
    SM_S3_R3(pre##L2, i0, 2, L0, L1, L2)
#define SM_S3_R4(pre, i0, i1, i2, L0, L1, L2) \
    SM_SW4(pre##L0, i0, i1, i2, 0)            \
    SM_SW4(pre##L1, i0, i1, i2, 1)            \
    SM_SW4(pre##L2, i0, i1, i2, 2)
#define SM_S3_P4(pre, i0, i1, L0, L1, L2)    \
    SM_S3_R4(pre##L0, i0, i1, 0, L0, L1, L2) \
    SM_S3_R4(pre##L1, i0, i1, 1, L0, L1, L2) \
    SM_S3_R4(pre##L2, i0, i1, 2, L0, L1, L2)
#define SM_S3_C4(pre, i0, L0, L1, L2)    \
    SM_S3_P4(pre##L0, i0, 0, L0, L1, L2) \
    SM_S3_P4(pre##L1, i0, 1, L0, L1, L2) \
    SM_S3_P4(pre##L2, i0, 2, L0, L1, L2)
#define SM_SGEN3(L0, L1, L2)    \
    SM_SW1(L0, 0)               \
    SM_SW1(L1, 1)               \
    SM_SW1(L2, 2)               \
    SM_S3_R2(L0, 0, L0, L1, L2) \
    SM_S3_R2(L1, 1, L0, L1, L2) \
    SM_S3_R2(L2, 2, L0, L1, L2) \
    SM_S3_P3(L0, 0, L0, L1, L2) \
    SM_S3_P3(L1, 1, L0, L1, L2) \
    SM_S3_P3(L2, 2, L0, L1, L2) \
    SM_S3_C4(L0, 0, L0, L1, L2) \
    SM_S3_C4(L1, 1, L0, L1, L2) \
    SM_S3_C4(L2, 2, L0, L1, L2)

#define SM_S4_R2(pre, i0, L0, L1, L2, L3) \
    SM_SW2(pre##L0, i0, 0)                \
    SM_SW2(pre##L1, i0, 1)                \
    SM_SW2(pre##L2, i0, 2)                \
    SM_SW2(pre##L3, i0, 3)
#define SM_S4_R3(pre, i0, i1, L0, L1, L2, L3) \
    SM_SW3(pre##L0, i0, i1, 0)                \
    SM_SW3(pre##L1, i0, i1, 1)                \
    SM_SW3(pre##L2, i0, i1, 2)                \
    SM_SW3(pre##L3, i0, i1, 3)
#define SM_S4_P3(pre, i0, L0, L1, L2, L3)    \
    SM_S4_R3(pre##L0, i0, 0, L0, L1, L2, L3) \
    SM_S4_R3(pre##L1, i0, 1, L0, L1, L2, L3) \
    SM_S4_R3(pre##L2, i0, 2, L0, L1, L2, L3) \
    SM_S4_R3(pre##L3, i0, 3, L0, L1, L2, L3)
#define SM_S4_R4(pre, i0, i1, i2, L0, L1, L2, L3) \
    SM_SW4(pre##L0, i0, i1, i2, 0)                \
    SM_SW4(pre##L1, i0, i1, i2, 1)                \
    SM_SW4(pre##L2, i0, i1, i2, 2)                \
    SM_SW4(pre##L3, i0, i1, i2, 3)
#define SM_S4_P4(pre, i0, i1, L0, L1, L2, L3)    \
    SM_S4_R4(pre##L0, i0, i1, 0, L0, L1, L2, L3) \
    SM_S4_R4(pre##L1, i0, i1, 1, L0, L1, L2, L3) \
    SM_S4_R4(pre##L2, i0, i1, 2, L0, L1, L2, L3) \
    SM_S4_R4(pre##L3, i0, i1, 3, L0, L1, L2, L3)
#define SM_S4_C4(pre, i0, L0, L1, L2, L3)    \
    SM_S4_P4(pre##L0, i0, 0, L0, L1, L2, L3) \
    SM_S4_P4(pre##L1, i0, 1, L0, L1, L2, L3) \
    SM_S4_P4(pre##L2, i0, 2, L0, L1, L2, L3) \
    SM_S4_P4(pre##L3, i0, 3, L0, L1, L2, L3)
#define SM_SGEN4(L0, L1, L2, L3)    \
    SM_SW1(L0, 0)                   \
    SM_SW1(L1, 1)                   \
    SM_SW1(L2, 2)                   \
    SM_SW1(L3, 3)                   \
    SM_S4_R2(L0, 0, L0, L1, L2, L3) \
    SM_S4_R2(L1, 1, L0, L1, L2, L3) \
    SM_S4_R2(L2, 2, L0, L1, L2, L3) \
    SM_S4_R2(L3, 3, L0, L1, L2, L3) \
    SM_S4_P3(L0, 0, L0, L1, L2, L3) \
    SM_S4_P3(L1, 1, L0, L1, L2, L3) \
    SM_S4_P3(L2, 2, L0, L1, L2, L3) \
    SM_S4_P3(L3, 3, L0, L1, L2, L3) \
    SM_S4_C4(L0, 0, L0, L1, L2, L3) \
    SM_S4_C4(L1, 1, L0, L1, L2, L3) \
    SM_S4_C4(L2, 2, L0, L1, L2, L3) \
    SM_S4_C4(L3, 3, L0, L1, L2, L3)

// ---- float and integer vectors ------------------------------------------
#define SM_SW1(name, i0) ::shader_math::detail::swz<T, N, Lg, i0> name;
#define SM_SW2(name, i0, i1) ::shader_math::detail::swz<T, N, Lg, i0, i1> name;
#define SM_SW3(name, i0, i1, i2) ::shader_math::detail::swz<T, N, Lg, i0, i1, i2> name;
#define SM_SW4(name, i0, i1, i2, i3) ::shader_math::detail::swz<T, N, Lg, i0, i1, i2, i3> name;

#define SM_FVEC_STORE(W, LANG, MEMBERS)                                     \
    template <class T>                                                      \
    struct fvec_store<W, T, LANG> {                                         \
        static constexpr int N = W;                                         \
        using Lg = LANG;                                                    \
        union {                                                             \
            vreg<T> q_;                                                     \
            T comp_[4];                                                     \
            MEMBERS                                                         \
        };                                                                  \
        SHADER_MATH_INLINE explicit fvec_store(vreg<T> r) : q_(r) {}        \
        SHADER_MATH_INLINE fvec_store(const fvec_store& o) : q_(o.q_) {}    \
        SHADER_MATH_INLINE fvec_store& operator=(const fvec_store& o) {     \
            q_ = o.q_;                                                      \
            return *this;                                                   \
        }                                                                   \
    };
SM_FVEC_STORE(2, SM_STORE_LANG, SM_STORE_SETS2)
SM_FVEC_STORE(3, SM_STORE_LANG, SM_STORE_SETS3)
SM_FVEC_STORE(4, SM_STORE_LANG, SM_STORE_SETS4)
#undef SM_FVEC_STORE
#undef SM_SW1
#undef SM_SW2
#undef SM_SW3
#undef SM_SW4

// ---- bool vectors ---------------------------------------------------------
// Lg is a template parameter so that the headers do not instantiate the members
// of every width.
#define SM_SW1(name, i0) ::shader_math::detail::bswz<N, i0, Lg> name;
#define SM_SW2(name, i0, i1) ::shader_math::detail::bswzn<N, Lg, i0, i1> name;
#define SM_SW3(name, i0, i1, i2) ::shader_math::detail::bswzn<N, Lg, i0, i1, i2> name;
#define SM_SW4(name, i0, i1, i2, i3) ::shader_math::detail::bswzn<N, Lg, i0, i1, i2, i3> name;
#define SM_BVEC_STORE(W, LANG, MEMBERS)                                 \
    template <class Lg>                                                 \
        requires std::is_same_v<Lg, LANG>                               \
    struct bvec_store<W, Lg> {                                          \
        static constexpr int N = W;                                     \
        union {                                                         \
            mreg m_;                                                    \
            MEMBERS                                                     \
        };                                                              \
        SHADER_MATH_INLINE explicit bvec_store(mreg m) : m_(m) {}       \
        SHADER_MATH_INLINE bvec_store(const bvec_store& o) : m_(o.m_) {} \
        SHADER_MATH_INLINE bvec_store& operator=(const bvec_store& o) { \
            m_ = o.m_;                                                  \
            return *this;                                               \
        }                                                               \
    };
SM_BVEC_STORE(2, SM_STORE_LANG, SM_STORE_SETS2)
SM_BVEC_STORE(3, SM_STORE_LANG, SM_STORE_SETS3)
SM_BVEC_STORE(4, SM_STORE_LANG, SM_STORE_SETS4)
#undef SM_BVEC_STORE
#undef SM_SW1
#undef SM_SW2
#undef SM_SW3
#undef SM_SW4
#undef SM_S2_R2
#undef SM_S2_R3
#undef SM_S2_P3
#undef SM_S2_R4
#undef SM_S2_P4
#undef SM_S2_C4
#undef SM_SGEN2
#undef SM_S3_R2
#undef SM_S3_R3
#undef SM_S3_P3
#undef SM_S3_R4
#undef SM_S3_P4
#undef SM_S3_C4
#undef SM_SGEN3
#undef SM_S4_R2
#undef SM_S4_R3
#undef SM_S4_P3
#undef SM_S4_R4
#undef SM_S4_P4
#undef SM_S4_C4
#undef SM_SGEN4
#undef SM_STORE_LANG
#undef SM_STORE_SETS2
#undef SM_STORE_SETS3
#undef SM_STORE_SETS4

}  // namespace detail
}  // namespace shader_math
