// shader-math: HLSL/GLSL compatible vector & matrix library.
// ISA detection and portability macros. Boost is used for detection only.
#pragma once

#include <boost/config.hpp>
#include <boost/predef/hardware/simd.h>  // all of <boost/predef.h> would take longer

#define SHADER_MATH_INLINE BOOST_FORCEINLINE

// After the parameters of a function: a warning of clang at a call for which
// Cond holds. SHADER_MATH_MAY_CUT(k) in it is whether the int argument k is no
// constant, or one beyond 16 bits. gcc and MSVC have nothing like it.
#if defined(__clang__) && defined(__has_attribute)
#  if __has_attribute(diagnose_if)
#    define SHADER_MATH_WARN_INT_CUT(Cond)                                               \
        _Pragma("clang diagnostic push")                                                 \
        _Pragma("clang diagnostic ignored \"-Wgcc-compat\"") /* for -Wpedantic */        \
        __attribute__((diagnose_if(                                                      \
            Cond, "this int takes the 16-bit type of the vector next to it, as a literal does; " \
                  "write (int3)k to compute in int, or (int16_t)k", "warning")))         \
        _Pragma("clang diagnostic pop")
#    define SHADER_MATH_MAY_CUT(k) (!__builtin_constant_p(k) || ::shader_math::detail::beyond_16_bits(k))
#  endif
#endif
#if !defined(SHADER_MATH_WARN_INT_CUT)
#  define SHADER_MATH_WARN_INT_CUT(Cond)
#endif

// Swizzle / element proxies read and write the bytes of the fvec / matrix that
// holds them through their own type. GCC's type-based alias analysis treats
// those accesses as unrelated to accesses through the holder unless the proxy
// type aliases everything. MSVC has no type-based alias analysis.
#if defined(__GNUC__)
#  define SHADER_MATH_MAY_ALIAS __attribute__((__may_alias__))
#else
#  define SHADER_MATH_MAY_ALIAS
#endif

// The ISA selection below compares BOOST_HW_SIMD_* values; with an older
// Predef they are undefined, evaluate to 0 >= 0, and pick NEON on any host.
#if !defined(BOOST_HW_SIMD_ARM) || !defined(BOOST_HW_SIMD_X86)
#  error "shader-math: Boost.Predef 1.60+ is required (BOOST_HW_SIMD_* not defined)"
#endif

// ISA selection (compile-time, one per translation unit set):
//   SHADER_MATH_FORCE_SCALAR  - user override, scalar 4-wide reference path
//   NEON                      - AArch64 (the backend uses its instructions;
//                               32-bit ARM takes the scalar path)
//   SSE2                      - x86/x64 with SSE2 (baseline on x64)
//   scalar                    - anything else (RISC-V etc.)
#if defined(SHADER_MATH_FORCE_SCALAR)
#  define SHADER_MATH_ISA_SCALAR 1
#elif (BOOST_HW_SIMD_ARM >= BOOST_HW_SIMD_ARM_NEON_VERSION || defined(__ARM_NEON) || defined(__ARM_NEON__)) && \
    (defined(__aarch64__) || defined(_M_ARM64))
#  define SHADER_MATH_ISA_NEON 1
#elif BOOST_HW_SIMD_X86 >= BOOST_HW_SIMD_X86_SSE2_VERSION || defined(__SSE2__) || defined(_M_X64) || \
    (defined(_M_IX86_FP) && _M_IX86_FP >= 2)
#  define SHADER_MATH_ISA_SSE2 1
#else
#  define SHADER_MATH_ISA_SCALAR 1
#endif

// Sub-feature flags (compile-time only; no runtime dispatch):
//   SHADER_MATH_HAS_FMA - FMA3 available. GCC/Clang define __FMA__ (e.g. with
//                         -mfma or -march=x86-64-v3). MSVC never defines
//                         __FMA__, but /arch:AVX2 (__AVX2__) implies FMA3.
#if defined(__FMA__) || (defined(_MSC_VER) && !defined(__clang__) && defined(__AVX2__))
#  define SHADER_MATH_HAS_FMA 1
#endif

//   SHADER_MATH_FUSES - the target multiplies and adds in one instruction,
//                       whichever backend is selected. The scalar backend then
//                       rounds a*b + c once as well, so that it gives the SIMD
//                       backend's results whatever -ffp-contract says.
#if defined(SHADER_MATH_HAS_FMA) || defined(__aarch64__) || defined(_M_ARM64)
#  define SHADER_MATH_FUSES 1
#endif

//   SHADER_MATH_HAS_SSE41 - SSE4.1 packed rounding (roundps) for floor / ceil /
//                           trunc / roundEven / round. GCC/Clang define
//                           __SSE4_1__ (e.g. -march=x86-64-v2); MSVC has no
//                           such macro, but /arch:AVX (__AVX__) implies it.
#if defined(__SSE4_1__) || (defined(_MSC_VER) && defined(__AVX__))
#  define SHADER_MATH_HAS_SSE41 1
#endif

//   SHADER_MATH_HAS_F16C - F16C half <-> float conversion (vcvtph2ps /
//                          vcvtps2ph) for the widened half path on x86.
//                          GCC/Clang define __F16C__ (e.g. -march=x86-64-v3);
//                          MSVC has no such macro, but /arch:AVX2 implies it.
//                          SSE2 backend only (the scalar freg is no __m128).
#if defined(SHADER_MATH_ISA_SSE2) && \
    (defined(__F16C__) || (defined(_MSC_VER) && !defined(__clang__) && defined(__AVX2__)))
#  define SHADER_MATH_HAS_F16C 1
#endif

//   SHADER_MATH_HAS_AVX - AVX1 (256-bit float ops). Used only to pack two
//                         rows/columns of a 4x4 float matrix product into one
//                         YMM register, and only together with FMA (AVX1-only
//                         CPUs without FMA3 keep the 128-bit path). Public
//                         types never change width.
#if defined(__AVX__)
#  define SHADER_MATH_HAS_AVX 1
#endif

//   SHADER_MATH_FINITE_MATH - the compiler assumes that no value is NaN or
//                             infinite (-ffast-math, -ffinite-math-only,
//                             /fp:fast) and drops comparisons with them.
#if (defined(__FINITE_MATH_ONLY__) && __FINITE_MATH_ONLY__ > 0) || defined(_M_FP_FAST)
#  define SHADER_MATH_FINITE_MATH 1
#endif

//   SHADER_MATH_MSVC_SLP_BUG - MSVC 19.52 (Visual Studio 2026) for x64 loses
//                              lanes with /O2 when it joins operations on
//                              single lanes into vector instructions:
//                              (m * s)[0][1] of a double3x3 became
//                              (m * s)[0][0], and v + 0.0f of the scalar
//                              backend kept -0 in two lanes. 19.44 is right,
//                              and so is 19.52 for ARM64. The backends that
//                              work on single lanes turn on
//                              float_control(except), which stops it for their
//                              operations, also after they are inlined. It
//                              needs float_control(precise), also under
//                              /fp:fast.
#if defined(_MSC_VER) && _MSC_VER >= 1950 && !defined(__clang__) && (defined(_M_X64) || defined(_M_IX86))
#  define SHADER_MATH_MSVC_SLP_BUG 1
#endif

// What `length` becomes between the GLSL syntax headers on MSVC: its default
// preprocessor has no __VA_OPT__, so length(v) and v.length() need one name.
#if defined(_MSC_VER) && !defined(__clang__)
#  define SHADER_MATH_SYNTAX_LENGTH_MEMBER 1
#endif

// Half precision (binary16):
//   SHADER_MATH_HAS_HALF - a usable half scalar type exists, so the half
//                          vector types are defined at all. GCC/Clang expose
//                          _Float16 (x86: gcc 12+ / clang 15+, AArch64:
//                          gcc 13+ / any clang) and advertise it via
//                          __FLT16_MANT_DIG__. gcc < 13 on AArch64 defines
//                          that macro but accepts _Float16 only in C, not C++.
//                          MSVC has no _Float16; a bit-stored software type
//                          (detail::binary16) is used instead, and with
//                          clang-cl for x86 (without AVX512-FP16), where
//                          _Float16 needs conversion functions of
//                          compiler-rt that clang-cl does not link: all of
//                          them without F16C, from double with it.
//                          On unsupported
//                          compilers the half surface silently disappears;
//                          the float surface is unaffected.
//   SHADER_MATH_HAS_FP16 - the ARM FEAT_FP16 vector ALU is available
//                          (__ARM_FEATURE_FP16_VECTOR_ARITHMETIC, e.g.
//                          -march=armv8.2-a+fp16), so half math runs on real
//                          16-bit lanes. Everywhere else half math widens the
//                          lanes to f32, uses the float ops, and narrows back.
// SHADER_MATH_TEST_FORCE_BINARY16 selects the MSVC software half
// (detail::binary16) on any compiler; test hook for exercising that path
// without MSVC. Not a user-facing option.
#if defined(SHADER_MATH_TEST_FORCE_BINARY16)
#  define SHADER_MATH_HAS_HALF 1
#elif defined(_MSC_VER) && \
    (!defined(__clang__) || ((defined(_M_X64) || defined(_M_IX86)) && !defined(__AVX512FP16__)))
#  define SHADER_MATH_HAS_HALF 1
#elif defined(__FLT16_MANT_DIG__) && \
    (defined(__clang__) || __GNUC__ >= 13 || defined(__x86_64__) || defined(__i386__))
#  define SHADER_MATH_HAS_HALF 1
#  define SHADER_MATH_HALF_IS_FLOAT16 1
#endif

#if defined(SHADER_MATH_HAS_HALF) && defined(SHADER_MATH_ISA_NEON) && \
    defined(__ARM_FEATURE_FP16_VECTOR_ARITHMETIC)
#  define SHADER_MATH_HAS_FP16 1
#endif

#if defined(__cpp_concepts)
#  if __cpp_concepts < 201907L
#    error "shader-math requires C++20 concepts (gcc 10+ / clang 14+ / MSVC 19.30+)"
#  endif
#else
#  error "shader-math requires C++20 (compile with -std=c++20 or /std:c++20)"
#endif
