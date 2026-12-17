window.BENCHMARK_DATA = {
  "lastUpdate": 1797473252973,
  "repoUrl": "https://github.com/capsule-holdings/shader-math",
  "entries": {
    "linux-x64-gcc": [
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "27731254dfb152bc2961e913468453c9b81d21b9",
          "message": "CI: publish the benchmark history to GitHub Pages (#74)\n\nbench.cpp gets --json (github-action-benchmark's customSmallerIsBetter\narray; names carry the backend so SIMD and scalar share a chart). The\nbenchmark step merges the SIMD and scalar JSON and, on push, uploads it as an\nartifact. A new publish-bench job (main pushes only, contents: write, after\nbuild-test unless cancelled) appends each available result to bench/ on the\ngh-pages branch with github-action-benchmark v1.22.2 (pinned), which also\nwrites bench/index.html. Nothing is gated on the numbers. README (ja / en)\nand CONTEXT.md point to https://capsule-holdings.github.io/shader-math/bench/.",
          "timestamp": "2026-10-24T07:48:49+09:00",
          "tree_id": "922c427e8713421c362bea622fc914cb344de096",
          "url": "https://github.com/capsule-holdings/shader-math/commit/27731254dfb152bc2961e913468453c9b81d21b9"
        },
        "date": 1792796396733,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.897,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.773,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.831,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.673,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 8.164,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.602,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.471,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.953,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 5.06,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.347,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 8.325,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.871,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.901,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.839,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 6.829,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.057,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.793,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.171,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.905,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 5.088,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 0.45,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 88.757,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "40dccf5b846e15980af60dc8c6ec468419b7f854",
          "message": "bench: measure inverse and normalize latency too (#75)\n\nIn the scalar twin, gcc -O3 vectorizes the inverse / normalize array loops\nacross elements (-fopt-info-vec), which made the SIMD backend look slower\nthere. Two rows now feed each result into the next call (inverse(float4x4)\nlatency, normalize(float3) latency), so neither build can batch, and the\nfile comment explains how to read the array-loop numbers.",
          "timestamp": "2026-10-24T08:02:59+09:00",
          "tree_id": "d61289a3930098805225ccad304408efe45bfec3",
          "url": "https://github.com/capsule-holdings/shader-math/commit/40dccf5b846e15980af60dc8c6ec468419b7f854"
        },
        "date": 1792797264599,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 4.096,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 4.156,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 1.066,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 2.801,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 11.138,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 14.824,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 1.198,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.959,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 9.267,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 5.202,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 9.853,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.405,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.714,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 5.005,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 4.64,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.365,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 7.343,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 6.249,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 15.304,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 2.176,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.336,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.95,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 3.539,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 6.506,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.711,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 102.99,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "e37f9cddd1b8578abc2f4b011bf60dd32ff7b805",
          "message": "test: cross-check HLSL through DXC's DXIL backend on D3D12 WARP (#73)\n\nThe DXC cross-check ran only through SPIR-V on lavapipe. The same HLSL now\nalso goes through DXC's DXIL backend (v1.9.2609, Windows release) and runs on\nWARP: tests/interop/d3d12_runner.cpp, SHADER_MATH_INTEROP_DXIL (Windows),\ndxil_interop_check / dxil_interop_half_check, and the windows-x64-dxil-interop\nCI job (DXC zip pinned by sha256). Every interop job now checks with\nctest --no-tests=error that its cross-check was registered, since CMake only\nwarns when a prerequisite is missing.\n\nFindings, recorded in docs/slang_compat.md:\n- lit: the DXIL backend computes (n.h)^m and matches shader-math on WARP, so\n  the SPIR-V-only defect stays excluded from the SPIR-V check alone\n- frexp: DXIL lowering builds the mantissa as (bits & 0x007fffff) | 0x3f000000\n  and drops the sign of a negative input; case_exact_frexp_dst is split into\n  case_exact_frexp (left out of DXIL) and case_exact_dst\n- frac: DXC's DXIL constant folding turns frac(-0.75) into 0.75; the DXIL\n  kernel xors its inputs with bits of the zero-initialized output buffer\n  (SM_INTEROP_OPAQUE_INPUTS) so the device evaluates every case, and WARP's\n  Frc gives 0.25\n- WARP's asin / acos / atan are about 1e-3 off libm; compare.py gains\n  --tol=<case>:<relative>, used for the two cases that call them\n\nAlso spells a half swizzle-to-float conversion as float(half(v.x)) in the\nshared cases for MSVC's software half.",
          "timestamp": "2026-10-24T08:03:56+09:00",
          "tree_id": "fd6968d65c526d8f65bf18f7e6daf1c88f49be94",
          "url": "https://github.com/capsule-holdings/shader-math/commit/e37f9cddd1b8578abc2f4b011bf60dd32ff7b805"
        },
        "date": 1792797658725,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.616,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.614,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.745,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.706,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 7.53,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 11.876,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.561,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.378,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.284,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.738,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 4.92,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.31,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 7.46,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.562,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.645,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.749,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 6.169,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.752,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.369,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.89,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.075,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.129,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.796,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 4.703,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.07,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 82.583,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "d268b9af19dccd1e5ecab4e92bddb113ffccd28b",
          "message": "Add opt-in multi-element matrix accessors (SHADER_MATH_MATRIX_SWIZZLE) (#70)\n\nHLSL's multi-element matrix accessor lists, opt-in like the other swizzle\nextensions. SHADER_MATH_MATRIX_SWIZZLE declares the 2-element lists in both\nspellings (m._m00_m11, m._41_42); SHADER_MATH_MATRIX_SWIZZLE3 adds the\n3-element ones (m._m30_m31_m32, m._11_22_33). Only lists inside the matrix's\nown shape exist; they convert to vectors, work with dot etc. through\nvec_traits, and are writable when free of repeats (gathered first, so\nm._m01_m10 = m._m10_m01 swaps). There are no 4-element lists. Under either\nmacro the hlsl::matrix union moves into a per-shape storage base\n(detail::hmat_store<R, C, T>); with neither, the class is unchanged.\n\nCMake options and find_package variables follow the other opt-ins, and\nbench/compile_time.py gains both configs: a TU using every matrix type takes\nabout 1.2x with 2-element lists and, with 3-element lists, about 12x on gcc\nand 4x on clang (README known deviations).\n\nTests: shader_math_tests_matrix_swizzle / _matrix_swizzle3 (reads, repeats,\nnon-square shapes, writes, swaps, compound ops, half, and static_asserts for\nthe shape limits, 4-element lists and duplicate writes), test_restrict.cpp\nfor the default build, and shared/matrix_swizzle_cases.hlsli cross-checked\nagainst Slang (CPU target) and DXC (SPIR-V on lavapipe), each against a C++\ntwin built with SHADER_MATH_MATRIX_SWIZZLE3.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T08:41:51+09:00",
          "tree_id": "f06a061a2cc669527ff97791e2b5bd07089278c8",
          "url": "https://github.com/capsule-holdings/shader-math/commit/d268b9af19dccd1e5ecab4e92bddb113ffccd28b"
        },
        "date": 1792799266997,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.808,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.796,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.778,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.769,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 7.901,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 12.199,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.582,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.442,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.69,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 3.008,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 5.219,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.356,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 7.879,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.775,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.879,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.809,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 6.624,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.073,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.978,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.925,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.145,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.567,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.968,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 4.955,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.208,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 88.833,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "77496ab6ca2e788c21c4622e8641ca48f9e2f33e",
          "message": "Split the matrix accessor union per first element on gcc (#77)\n\nWith SHADER_MATH_MATRIX_SWIZZLE3 the header's front-end time on gcc was\nabout 12x the default build. gcc slows down faster than linearly with the\ndata member count of one class scope (8192 members in one anonymous union:\n3.7 s; split into nested unions of 512: 0.44 s), and a 4x4 declared all of\nits 2 x 16^3 accessor lists in one union. On gcc each first element now gets\nits own nested anonymous union (SM_MX_GROUP), which brings\nbench/compile_time.cpp from 7.7 s to 2.9 s (4.4x the default). Nested\nanonymous unions are an extension that gcc accepts silently; clang warns\nunder -Wpedantic and measured slower with them, so clang and MSVC keep one\nflat union (4.1x on clang). README (ja / en) known deviations: about 4x on\nboth compilers.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T09:03:33+09:00",
          "tree_id": "862842d1b0e87b98c799c65a2ebf2d444c92b815",
          "url": "https://github.com/capsule-holdings/shader-math/commit/77496ab6ca2e788c21c4622e8641ca48f9e2f33e"
        },
        "date": 1792800552443,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.747,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.812,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.813,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.863,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 8.191,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 12.976,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.612,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.504,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.973,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 3.043,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 5.188,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.393,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 8.116,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.887,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.985,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.816,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 6.541,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.184,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.397,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.762,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.132,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.493,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.953,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 4.906,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.187,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 87.401,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "9adf550203bbe190bdd2363dacd21883483d6776",
          "message": "Invert float 4x4 matrices in registers on SSE2 (#76)\n\ninverse() of a float 4x4 wrote each register out lane by lane, ran the\nscalar formula, and wrote the result back lane by lane. On SSE2 it now stays\nin registers: inv4_regs applies Cramer's rule over a transposed, pair-rotated\ncopy (the Intel AP-928 arrangement), so every lane move is a single shuffle.\nhlsl and glsl share it (the inverse of the transpose is the transpose of the\ninverse). Halves, 2x2 / 3x3, NEON and the scalar backend keep the dense path.\n\nThe float backend contract (SimdFloatOps) gains six lane moves (cat_lo,\ncat_hi, even, odd, swap_pairs, swap_halves) and fnmadd (c - a*b), implemented\non SSE2, NEON and scalar.\n\nCI runners, ns (array loop / dependent chain): x64 SSE2 8.9 / 14.0 -> 5.7 /\n11.6, x86-64-v3 7.4 / 18.8 -> 5.6 / 14.0. On AArch64 (gcc) the same kernel\nmeasured 17.7 / 21.2 against 16.5 / 21.4, so NEON is left out. Accuracy over\n200k random matrices matches the dense path (mean relative error about 1e-7\non well-conditioned input).\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T09:08:54+09:00",
          "tree_id": "2d213a7fa1f1235f2ae7d8b64624508db17c3f13",
          "url": "https://github.com/capsule-holdings/shader-math/commit/9adf550203bbe190bdd2363dacd21883483d6776"
        },
        "date": 1792800887313,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 3.453,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 3.786,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.992,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 2.475,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 6.608,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 13.042,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 1.173,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.944,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 9.016,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 4.77,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 8.484,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.585,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.513,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 4.887,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 4.925,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.149,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 6.728,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 6.59,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 16.412,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.906,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.359,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.21,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 4.358,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 6.099,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.9,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 104.283,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "e0efaf1d0b26e2fa2424d8bbf2b64412ee6570ed",
          "message": "Release 0.4.0 (#78)\n\nBump project(VERSION), version.hpp, the README FetchContent / find_package\nexamples and the package consumer test to 0.4.0. 0.4 adds the opt-in\nmulti-element matrix accessors (SHADER_MATH_MATRIX_SWIZZLE / _SWIZZLE3, #70)\nwith a gcc compile-time fix (#77), converts halves with NEON on ARMv8.0 (#66),\ninverts float 4x4 matrices in registers on SSE2 (#76), cross-checks HLSL\nagainst DXC through SPIR-V (#69) and DXIL on D3D12 WARP (#73), moves to\nSlang v2026.20 (#72), adds the MIT license (#71), and records the benchmark\nhistory (#74, #75). Default builds keep 0.3's API and layout.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T09:15:44+09:00",
          "tree_id": "65d7fc5797a6eb7e60888dbfd16044694603cecd",
          "url": "https://github.com/capsule-holdings/shader-math/commit/e0efaf1d0b26e2fa2424d8bbf2b64412ee6570ed"
        },
        "date": 1792801301051,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 5.8,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 5.734,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 1.553,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 4.109,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 10.936,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 19.132,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 1.296,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 4.17,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 11.502,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 5.684,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 13.409,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.786,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 16.049,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 7.618,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 7.683,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.603,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 7.383,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 9.105,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 21.028,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 2.146,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 4.289,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 10.393,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 5.472,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 13.738,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.466,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 127.866,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "d03f993b2a0f7b42a1e26e1c996a5b513ab971a3",
          "message": "Name the nested swizzle lanes as template parameters (#79)\n\nEach nested swizzle member named its lanes through the enclosing proxy's\nstatic constexpr array (nswz<T, N, L_[i0], L_[i1]>), a constant evaluation\nper member across tens of thousands of members per TU. The 2- and\n3-component swz_store specializations now take the lanes as parameters\n(I0, I1, I2) and the members paste them in directly.\n\nCo-authored-by: Claude Opus 5.5 <noreply@anthropic.com>\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-10-24T12:55:29+09:00",
          "tree_id": "4202b20e6a09479a2f72ec0a64ca3a3dc876b4b1",
          "url": "https://github.com/capsule-holdings/shader-math/commit/d03f993b2a0f7b42a1e26e1c996a5b513ab971a3"
        },
        "date": 1792814436715,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.601,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.512,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.745,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.623,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.207,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 10.627,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.558,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.373,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.256,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.733,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 4.714,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.308,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 7.391,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.533,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.637,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.747,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 6.169,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.734,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.309,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.806,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.069,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.078,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.788,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 4.663,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.085,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 82.739,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "b24601b342fc1db4f3617baca298633190b4524d",
          "message": "Release 0.4.1 (#80)\n\nBump project(VERSION), version.hpp and the README FetchContent examples to\n0.4.1 (find_package keeps 0.4). 0.4.1 cuts the header front-end time with\nSHADER_MATH_NESTED_SWIZZLE (gcc 2.7x -> 2.0x, clang 4.1x -> 2.4x the default\nbuild, #79). API, layout and the generated members are unchanged.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T13:32:56+09:00",
          "tree_id": "23e506c3dae30e2f46eaa19158cf07ef423f6895",
          "url": "https://github.com/capsule-holdings/shader-math/commit/b24601b342fc1db4f3617baca298633190b4524d"
        },
        "date": 1792816731251,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.947,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.93,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.774,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 2.374,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.539,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 10.108,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.53,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.002,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 6.521,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.949,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 6.475,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.335,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 6.699,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.756,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.778,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.949,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 3.111,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.265,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 10.002,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.012,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.854,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.182,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.626,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 5.996,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.076,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 62.19,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "c87e2a2ee76e2df93a3a63f72f15d956a2e929c9",
          "message": "Add opt-in standard library integration (<shader_math/std.hpp>) (#81)\n\nIncluding <shader_math/std.hpp> adds, for both language surfaces:\n- operator<< for vectors, swizzles, bool vectors and matrices\n- std::formatter where <format> exists (__cpp_lib_format); the format spec\n  applies to each component\n- the tuple protocol for structured bindings (components; matrices by m[i]:\n  hlsl rows, glsl columns)\n- std::hash / std::equal_to for vectors (value equality over N components,\n  -0 and +0 as one key), so they work as unordered container keys\n- shader_math::load<V>(const T*) / shader_math::store(x, T*), matrices in\n  their constructor order (hlsl row-major, glsl column-major)\nHalf components print, format and hash through float. shader_math.hpp is\nunchanged and pulls in neither <ostream> nor <format>.\n\ntests/test_std.cpp joins the main suite (SIMD and scalar), and\ntest_restrict.cpp checks that operator<< needs the header. README (ja / en)\ngains a section.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T13:45:06+09:00",
          "tree_id": "80c2ab16a836e8f63a3e838bc522ab95cea4a9be",
          "url": "https://github.com/capsule-holdings/shader-math/commit/c87e2a2ee76e2df93a3a63f72f15d956a2e929c9"
        },
        "date": 1792817526905,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.979,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.822,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.84,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.823,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.748,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 11.234,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.591,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.474,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 8.332,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 3.131,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 5.415,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.358,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 8.65,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 4.045,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 4.142,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.866,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 6.916,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.451,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 13.782,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 2.343,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.323,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.54,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 3.548,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 5.909,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.351,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 96.874,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "eda55c30f347bd66d401d1213d4a695766178e94",
          "message": "Round halves to even, as DXC compiles HLSL round (#82)\n\nround sent halves away from zero (std::round). DXC compiles HLSL round to\nRound_ne in DXIL and RoundEven in SPIR-V, so round(0.5) = 0, round(2.5) = 2\nand round(-0.5) = -0 there, where shader-math returned 1, 3 and -1. GLSL\nleaves the halfway direction to the implementation, so glsl::round keeps\nsharing the function and now matches roundEven.\n\nround uses rnd_even; the unused rnd_away leaves the backend contract and\nevery backend (on SSE4.1 round is one roundps). DXC-only interop case\ncase_exact_round_ties checks exact halves in SPIR-V and DXIL (Slang's CPU\ntarget uses ::roundf, so the shared cases avoid halves). Tests, README\n(ja / en) and docs/slang_compat.md follow.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T15:35:05+09:00",
          "tree_id": "9daab9c183c8f9195eb09e621be881a3794810e0",
          "url": "https://github.com/capsule-holdings/shader-math/commit/eda55c30f347bd66d401d1213d4a695766178e94"
        },
        "date": 1792824028094,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.782,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.775,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.796,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.737,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.564,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 11.364,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.597,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.467,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.76,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.94,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.984,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.35,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 7.891,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.785,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.879,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.796,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 6.561,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.056,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.052,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.99,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.141,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.539,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.973,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.973,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.128,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 88.181,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "f20397e9dcbf3d43e4ad1c59f0ad7f9915e1320a",
          "message": "Accept scalar arguments in the component-wise functions (#83)\n\nmax(dot(n, l), 0.0f) and saturate(dot(n, l)), the most common shader idioms,\ndid not compile: the component-wise functions took vectors only. A call with\nno vector argument and at least one float / half / one-component swizzle /\nmatrix element (detail::ScalarCall) now takes a scalar path that runs the\nvector function on one lane, so rounding and edge cases match the vectors.\nOther arguments follow the vector-scalar operand rules (any arithmetic type\nnext to float, exactly half next to half); double- or int-only calls are not\ncovered. The overloads are constrained templates, so they do not clash with\nthe C library's same-named functions and abs(-2.5f) no longer reaches the C\nint abs.\n\nCovered: the shared component-wise functions, dot / length / distance and\nmodf in both languages; HLSL lerp saturate frac rcp rsqrt log10 atan2 fmod\nldexp mad, frexp, sincos, select(bool, a, b); GLSL mix fract inversesqrt\nroundEven asinh acosh atanh atan(y, x) mod fma, mix(x, y, bool). Scalar\nround is a plain function instead: libc++ and MSVC declare a global\n::round(float) (halves away from zero) that would beat a template, so an\nunqualified call is ambiguous there rather than quietly wrong; hlsl::round(x)\nalways resolves to shader-math.\n\nTests in test_funcs.cpp; interop cases case_near_scalar (Slang, DXC SPIR-V\nand DXIL) and case_approx_scalar (GLSL). README (ja / en), CONTEXT.md and\ndocs/slang_compat.md drop the vector-only rule.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T15:45:43+09:00",
          "tree_id": "9d03c8c2d368878d0b8e9de20e469c826bc9ffd1",
          "url": "https://github.com/capsule-holdings/shader-math/commit/f20397e9dcbf3d43e4ad1c59f0ad7f9915e1320a"
        },
        "date": 1792824660914,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.744,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.731,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.783,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.704,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.288,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 10.805,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.566,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.389,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.276,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.757,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.786,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.309,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 7.512,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.604,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.691,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.755,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 6.234,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.831,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.58,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.814,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.128,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.325,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.924,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.909,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.114,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 84.098,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "2895f46ecb6f57f1b3930695fc0a6a94e396acfb",
          "message": "Make min / max ignore a NaN operand, as D3D defines them (#84)\n\nmin / max followed each backend: SSE2 and scalar returned NaN when the second\noperand was NaN, NEON returned NaN whenever either was, so saturate(NaN) was\n0 on x86 and NaN on ARM. D3D defines min / max as IEEE minNum / maxNum and\nsaturate(NaN) = 0 (DXC emits FMin / FMax / Saturate in DXIL, NMin / NMax /\nFClamp in SPIR-V); GLSL leaves it undefined, which this satisfies. Every\nbackend now ignores a NaN operand: SSE2 replaces the lanes where b is NaN\n(cmpunordps + select), NEON uses vminnmq / vmaxnmq (vminnm_f16 / vmaxnm_f16\nfor native half), scalar checks b != b. clamp / saturate / smoothstep build\non them, so saturate(NaN) = 0 and clamp(NaN, lo, hi) = lo everywhere.\n\nTests in test_simd.cpp and test_funcs.cpp (vectors, scalars, half). Interop\ncase case_exact_nan_rules runs in the Slang and DXC SPIR-V checks; not in\nDXIL, which DXC compiles with fast-math flags that assume no NaN. README\n(ja / en) updated.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T15:53:14+09:00",
          "tree_id": "411b120f91c758fc2b398c4a1c1446ebf5efd5fc",
          "url": "https://github.com/capsule-holdings/shader-math/commit/2895f46ecb6f57f1b3930695fc0a6a94e396acfb"
        },
        "date": 1792825101352,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.525,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.527,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.734,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.577,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.04,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 10.261,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.539,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.327,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.004,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.644,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.614,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.359,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 7.178,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.435,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.54,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.821,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 6.001,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.603,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 10.988,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.809,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.035,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 6.825,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.69,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.615,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.06,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 79.803,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "17d0f3115690cedcd685b66f777ff51f51ba9862",
          "message": "Compute glsl::mix with GLSL's defining formula (#85)\n\nglsl::mix shared hlsl::lerp's x + a*(y - x). GLSL defines mix as\nx*(1 - a) + y*a, and the two differ at the ends: mix(1e8, 1, 1) is 1 on\nglslang / lavapipe and was 0 here, because x + a*(y - x) loses y next to a\nmuch larger x. glsl::mix now uses detail::mix_impl with the defining\nformula (vector or scalar a, float or half), exact at a = 0 and a = 1.\nhlsl::lerp keeps x + s*(y - x), which is what DXC emits for DXIL.\n\nTests in test_funcs.cpp; GLSL interop case case_exact_mix_ends (bit-exact\nagainst lavapipe). README (ja / en) and docs/glsl_interop.md describe the two\nformulas.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T15:59:30+09:00",
          "tree_id": "da5e0dc312a8e150a64bee7fa51e838e865ce17f",
          "url": "https://github.com/capsule-holdings/shader-math/commit/17d0f3115690cedcd685b66f777ff51f51ba9862"
        },
        "date": 1792825490306,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 3.014,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 3.007,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.864,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.886,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 6.031,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 12.276,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.647,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.589,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 8.286,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 3.17,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 4.288,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.377,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 8.504,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 4.075,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 4.093,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.856,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 7.069,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.423,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.947,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 2.067,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.224,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.099,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 3.19,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 4.266,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.26,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 93.842,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "6cc6dd9f38782b8b09afe9ba4b7ce1b3c550bbd3",
          "message": "interop: check edge values; compare infinities strictly (#86)\n\nThe cross-checks ran one fixed input set with no edge values. compare.py\nalso scaled its relative tolerance by max(1, |a|, |b|), so with an infinity\ntwo equal infinities failed and an infinity against a finite value passed;\nan infinity now matches only the same infinity, in every tier.\n\nNew cases: case_near_edges (shared HLSL; Slang, DXC SPIR-V and DXIL) for\nfmod with negative operands, step on equal bounds, clamp with reversed\nbounds, frac(-0) and smoothstep with reversed edges; case_exact_inf_edges\n(Slang and DXC SPIR-V only, as DXC compiles DXIL with fast-math flags that\nassume no infinities) for rcp / rsqrt of signed zeros; and case_near_edges\nfor GLSL (mod with negative operands, step on equal bounds, fract(-0); GLSL\nleaves inversesqrt(0) undefined). docs/glsl_interop.md and\ndocs/slang_compat.md list them.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T16:07:33+09:00",
          "tree_id": "ace6c4271d3683a656c56afb52218dfb80ddbd88",
          "url": "https://github.com/capsule-holdings/shader-math/commit/6cc6dd9f38782b8b09afe9ba4b7ce1b3c550bbd3"
        },
        "date": 1792825977129,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.618,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.548,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.76,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.661,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.273,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 10.723,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.561,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.375,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.286,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.769,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.744,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.347,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 7.411,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.575,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.752,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.779,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 6.163,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.809,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.66,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.881,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.078,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.1,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.814,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.965,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.066,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 83.067,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "8f78b44fbe3699d5417df9c4df91c8a12caf785f",
          "message": "Release 0.5.0 (#87)\n\nBump project(VERSION), version.hpp, the README FetchContent / find_package\nexamples and the package consumer test to 0.5.0. 0.5 fixes compatibility\ngaps found by checking edge values against DXC and glslang: round sends\nhalves to even (#82), min / max ignore a NaN operand as D3D defines them\n(#84), glsl::mix uses GLSL's defining formula (#85). It adds scalar\narguments to the component-wise functions (#83) and the opt-in\n<shader_math/std.hpp> (#81), and checks edge values in the cross-checks\n(#86). round and the NaN handling change results, hence the minor bump.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T16:25:54+09:00",
          "tree_id": "7549fa7cd2e45863df97a7f5b31e50cb3be681a7",
          "url": "https://github.com/capsule-holdings/shader-math/commit/8f78b44fbe3699d5417df9c4df91c8a12caf785f"
        },
        "date": 1792827082460,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.952,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.989,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.751,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 2.422,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.943,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 10.699,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.559,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.055,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 6.853,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.948,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 1.751,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.353,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 7.019,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.916,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.911,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.003,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 3.246,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.49,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 10.368,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.052,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.885,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.572,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.765,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 1.777,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.137,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 65.38,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "bb2132003ffba354ec0a96b5dcd0b7fba3e4b66e",
          "message": "chore: wait 14 days before Renovate updates and align labels (#88)\n\nCo-authored-by: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T16:26:42+09:00",
          "tree_id": "2e45eaeb5415712cdcf919188c256eff85daa9b7",
          "url": "https://github.com/capsule-holdings/shader-math/commit/bb2132003ffba354ec0a96b5dcd0b7fba3e4b66e"
        },
        "date": 1792827426501,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.766,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.525,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.767,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.674,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.254,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 11.158,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.595,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.46,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.717,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.908,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.987,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.518,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 7.537,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.827,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.949,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.789,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 6.208,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.295,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.964,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.87,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.125,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.491,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.851,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.823,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.116,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 84.017,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "2a781a8bac65e42af88c1f71b874c9c4920edf71",
          "message": "Fill the HLSL / GLSL gaps found in the flat review (#89)\n\nScalar isnan / isinf (both languages) and isfinite (hlsl); HLSL all / any on\nnumeric vectors, matrices and scalars; select(bool, a, b) with vector\noperands; explicit bool <-> float vector conversions; hlsl::vector<T, N>.\n\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-10-24T17:16:25+09:00",
          "tree_id": "66c2c5b316b429ebf626f70cdd523d4916f44550",
          "url": "https://github.com/capsule-holdings/shader-math/commit/2a781a8bac65e42af88c1f71b874c9c4920edf71"
        },
        "date": 1792830089499,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.776,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.719,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.795,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.728,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.545,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 11.376,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.596,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.465,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.751,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.918,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.978,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.326,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 7.892,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.781,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.883,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.796,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 6.55,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.052,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.074,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.992,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.141,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.559,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.975,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.978,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.133,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 88.337,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "3bae00e9ab6556c461e891a0c9fad0ad39e26666",
          "message": "Give hlsl and glsl their own vector types (#90)\n\n* Spike: language tag on vector types (hlsl / glsl distinct)\n\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n* Make GLSL .stpq unconditional on glsl vectors; update docs\n\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n* README: compile-time ratios from CI\n\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n---------\n\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-10-24T19:59:09+09:00",
          "tree_id": "b05d0fcf89a1209095e1162b9c481ad939ff09e6",
          "url": "https://github.com/capsule-holdings/shader-math/commit/3bae00e9ab6556c461e891a0c9fad0ad39e26666"
        },
        "date": 1792839885122,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.857,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.829,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.814,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.81,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.693,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 11.748,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.616,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.512,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.993,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 3.117,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 4.104,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.519,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.978,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.873,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.954,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.711,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.896,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.333,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.366,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.648,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.167,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.747,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 3.082,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 4.121,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.192,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 90.622,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "0c5cc245aa1d5d3d198a315484a92fa7a380f266",
          "message": "Add an HLSL / GLSL conformance corpus measured against DXC and glslang (#91)\n\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-10-24T21:30:47+09:00",
          "tree_id": "c35deab23e42a222476b91a6fecdcfb32ac7aced",
          "url": "https://github.com/capsule-holdings/shader-math/commit/0c5cc245aa1d5d3d198a315484a92fa7a380f266"
        },
        "date": 1792845376489,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.844,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.834,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.812,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.775,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.679,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 10.996,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.578,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.423,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.532,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.828,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.9,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.318,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.338,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.632,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.699,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.663,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.777,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.042,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.8,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.621,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.101,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.232,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.876,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.914,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.147,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 85.634,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "25a9357e449eac114368ea17b780488193bdb8e4",
          "message": "ci: use the org-level Blacksmith runner variable for runs-on (#93)\n\nCo-authored-by: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T21:36:36+09:00",
          "tree_id": "2ac0980647ca4906c9f0469b3b813e95d1889546",
          "url": "https://github.com/capsule-holdings/shader-math/commit/25a9357e449eac114368ea17b780488193bdb8e4"
        },
        "date": 1792845731818,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.506,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.512,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.726,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.582,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.07,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 10.22,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.538,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.33,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 6.989,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.633,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.619,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.331,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 8.725,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.37,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.485,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.666,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.656,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.674,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 10.994,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.579,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.042,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 6.809,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.682,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.613,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.069,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 79.525,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "d509e9242feacdd3e40b514367507b9554eb6715",
          "message": "Fill the gaps the conformance corpus found (#92)\n\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-10-24T21:37:18+09:00",
          "tree_id": "ceb4c8dffe4d61d36a57bb771c09582abe6d5ba0",
          "url": "https://github.com/capsule-holdings/shader-math/commit/d509e9242feacdd3e40b514367507b9554eb6715"
        },
        "date": 1792846168291,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.557,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.569,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.738,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.607,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.152,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 10.365,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.543,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.343,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.092,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.666,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.658,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.34,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 8.844,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.424,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.523,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.691,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.721,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.791,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.138,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.587,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.057,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 6.906,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.721,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.663,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.056,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 80.665,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "a7e4dfa8a1f7ca8eff58c3809d3dd21ac333bd68",
          "message": "ci: build and test in parallel (#94)\n\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-10-25T06:00:00+09:00",
          "tree_id": "8c5cf48375014e926612c158ea1e973a6359c735",
          "url": "https://github.com/capsule-holdings/shader-math/commit/a7e4dfa8a1f7ca8eff58c3809d3dd21ac333bd68"
        },
        "date": 1792875913166,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.887,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 3.302,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.889,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 2.159,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.567,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 11.414,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.598,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.471,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.768,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.929,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.989,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.334,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.679,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.736,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.821,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.688,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.837,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.178,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.093,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.635,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.145,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.572,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.986,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.993,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.148,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 88.373,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "f066b80792484067f322dc5584f4fcc083ebc958",
          "message": "docs: HLSL / GLSL / shader-math mapping table (#95)\n\n* docs: HLSL / GLSL / shader-math mapping table; more conformance cases\n\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n* docs: what is tolerated, what goes beyond the languages, what depends on the toolchain\n\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n---------\n\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-10-25T07:49:49+09:00",
          "tree_id": "148e8bee7d282a384330390e42d6f8f835612795",
          "url": "https://github.com/capsule-holdings/shader-math/commit/f066b80792484067f322dc5584f4fcc083ebc958"
        },
        "date": 1792882416403,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.882,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.917,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.837,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.828,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.508,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 11.115,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.795,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.573,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.659,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.892,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.907,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.335,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.563,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.685,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.953,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.701,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.868,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.307,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.227,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.649,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.166,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.373,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.968,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.975,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.125,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 88.041,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "074bbfa38cc462f0297b71a3d30673545cdbc697",
          "message": "Extensions under shader_math::ext; language namespaces take their own language only (#96)\n\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-10-25T08:38:42+09:00",
          "tree_id": "82cef50ea7136909ae624d6f41b777f26374234e",
          "url": "https://github.com/capsule-holdings/shader-math/commit/074bbfa38cc462f0297b71a3d30673545cdbc697"
        },
        "date": 1792885324502,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.553,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.47,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.734,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.615,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.14,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 10.494,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.549,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.355,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.077,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.69,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.702,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.311,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 8.92,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.438,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.548,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.639,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.709,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.806,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.247,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.591,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.063,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 6.909,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.72,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.7,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.053,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 80.96,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "446ca991a3b6db022de2fd661764a966a503ecdb",
          "message": "Bool lane writes, ++ on components, matrix to vector, mixed half / float constructors, all / any on bool (#97)\n\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-10-25T09:48:40+09:00",
          "tree_id": "79ce1ad83500db22251a11a94d465d8ad8398871",
          "url": "https://github.com/capsule-holdings/shader-math/commit/446ca991a3b6db022de2fd661764a966a503ecdb"
        },
        "date": 1792889535460,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 3.062,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.921,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.875,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.91,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 6.12,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 12.397,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.657,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.614,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 8.515,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 3.227,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 4.385,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.372,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 10.642,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 4.199,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 4.322,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.775,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.05,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.618,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 13.163,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.699,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.258,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.335,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 3.283,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 4.383,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.239,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 97.247,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "4a71699c6d425e318b273bb4eeb19a47071d9af0",
          "message": "Release 0.6.0 (#98)\n\n* Bool lane writes, ++ on components, matrix to vector, mixed half / float constructors, all / any on bool\n\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n* Release 0.6.0\n\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n---------\n\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-10-25T09:48:56+09:00",
          "tree_id": "2bed9ccffb44193c823ea9b3c79d79b2d3e2d1b7",
          "url": "https://github.com/capsule-holdings/shader-math/commit/4a71699c6d425e318b273bb4eeb19a47071d9af0"
        },
        "date": 1792889767575,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.865,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.857,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.82,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.787,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.531,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 11.232,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.895,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.608,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.568,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.889,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 5.453,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.516,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.55,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.682,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.761,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.678,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.81,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.095,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.906,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.627,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.13,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.43,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.933,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.926,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.181,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 86.738,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "29139614+renovate[bot]@users.noreply.github.com",
            "name": "renovate[bot]",
            "username": "renovate[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "28e5016518c1110f913497c462ed35468860e5ef",
          "message": "Update dependency libsdl-org/SDL to release-3.4.20 (#100)\n\nCo-authored-by: renovate[bot] <29139614+renovate[bot]@users.noreply.github.com>",
          "timestamp": "2026-11-20T19:15:36+09:00",
          "tree_id": "03bc1df437a7b3279f4d9637d633c377d9f9a1b7",
          "url": "https://github.com/capsule-holdings/shader-math/commit/28e5016518c1110f913497c462ed35468860e5ef"
        },
        "date": 1795169958391,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 3.121,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 3.23,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.81,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 2.556,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 6.256,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 11.073,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.579,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.094,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 6.923,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 3.011,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 1.696,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.387,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.471,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 4.075,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.975,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.767,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.142,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.604,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 10.765,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.636,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.921,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.565,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.765,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 1.636,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.174,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 66.026,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "f8c8f90be248fb160d9f10f8796b7d269a58c12d",
          "message": "Declare only the swizzles of a vector's own width (#103)\n\n* Declare only the swizzles of a vector's own width\n\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n* README: compile-time ratios from CI\n\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n---------\n\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-11-23T11:17:17+09:00",
          "tree_id": "ae9148f19f5a43507374140732b3c4404b0387e0",
          "url": "https://github.com/capsule-holdings/shader-math/commit/f8c8f90be248fb160d9f10f8796b7d269a58c12d"
        },
        "date": 1795400411914,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.677,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.728,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.779,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.679,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.356,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 10.754,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.566,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.395,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.495,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.791,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.799,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.327,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.179,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.575,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.687,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.661,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.766,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.918,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.499,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.619,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.114,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.226,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.854,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.796,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.081,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 83.742,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "90d9ebe9683486bdac4a8414b6fc09b060b80ad5",
          "message": "ci: configure without FetchContent sub-builds; measure header compile time once (#101)\n\nWith CMake 3.30+ (policy CMP0168 NEW), FetchContent populates the Boost\nConfig / Predef modules in place instead of through a sub-build per\ndependency. The sub-builds were most of the Boost fetch on\nwindows-arm64-msvc, the job that bounds CI: its configure step went from\n34 s to 25 s. Older CMake behaves as before.\n\nThe header compile-time step ran bench/compile_time.py twice (plain and\nMarkdown); it now runs once and tees the Markdown table (linux-x64-gcc\nabout 70 s to 33 s, linux-x64-clang about 70-89 s to 55 s).\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T11:21:23+09:00",
          "tree_id": "28c71dc4344ccc3819f94e5d6cdc2a7fc4f4a563",
          "url": "https://github.com/capsule-holdings/shader-math/commit/90d9ebe9683486bdac4a8414b6fc09b060b80ad5"
        },
        "date": 1795400684956,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.56,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.582,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.74,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.61,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.161,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 10.484,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.55,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.355,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.129,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.685,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.684,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.307,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 8.915,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.437,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.546,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.638,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.706,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.816,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.227,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.589,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.063,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 6.977,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.755,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.699,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.06,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 81.157,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "56a5a20a014024c46c6ebe97b982acad4507830b",
          "message": "b[i] writes on bool vectors; matrices inside constructor lists (#102)\n\nAdd the last two forms both languages accept and shader-math rejected:\n\n- b[1] = true / b[1] = c[0] / b.x = c[1]: a non-const bool vector's b[i]\n  returns a proxy that reads and writes one lane, from a bool or another\n  component (not an int, like bool3(1)). Varargs need bool(b[i]), as\n  with v.x.\n- A matrix inside a constructor list: GLSL vector constructors, where\n  only the last argument may be cut short (vec4(s, m2), column by\n  column), and HLSL matrix constructors with the exact count\n  (float3x3(m22, s, s, s, s, s), row by row). GLSL matrix constructors\n  and HLSL vector constructors reject them in both languages and in\n  shader-math. detail::mat_traits gives a matrix's components in its\n  language's order.\n\nAdds case_exact_index_matrix_args to the GLSL and DXC (SPIR-V / DXIL)\ncross-checks and 10 conformance cases; HLSL 90.6% -> 91.6%, GLSL\n94.5% -> 96.1% on the 558-case corpus (Apple Clang), with no new\nover-acceptance. Updates the mapping table and both READMEs.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T11:21:47+09:00",
          "tree_id": "51807edd900d2527ae363b53c5f9d335a4cee674",
          "url": "https://github.com/capsule-holdings/shader-math/commit/56a5a20a014024c46c6ebe97b982acad4507830b"
        },
        "date": 1795400872301,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.762,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.76,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.791,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.722,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.515,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 11.521,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.627,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.539,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 8.16,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 3.073,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 4.194,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.343,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 10.217,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.927,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 4.018,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.685,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.865,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.23,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.115,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.637,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.147,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.609,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 3.008,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 4.123,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.236,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 93.199,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "d4bebf790ada0f05f021083ca400e86a769066ac",
          "message": "Let Renovate track Slang and DXC (#104)\n\nSlang and DXC were the only pinned dependencies Renovate did not see.\n\n- Slang: ci.yml pins slang_tag together with the sha256 of the Linux asset. A regex manager with the github-release-attachments datasource bumps the tag and recomputes the digest (a local dry run proposed v2026.21 with the digest GitHub records for that asset).\n- DXC: only dxc_tag is pinned (github-releases manager). CI fetches the release from the API, refuses a release that is not immutable, picks the single asset matching dxc_asset_regex, and checks the download against the asset's recorded digest, on Linux (bash) and Windows (pwsh).\n- Docs that named a verified Slang version point at the ci.yml pins.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T11:57:06+09:00",
          "tree_id": "f8241236f00f1f8637e8c9c3328f2bf342f8a794",
          "url": "https://github.com/capsule-holdings/shader-math/commit/d4bebf790ada0f05f021083ca400e86a769066ac"
        },
        "date": 1795402813028,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.554,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.437,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.731,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.641,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.12,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 10.235,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.537,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.326,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 6.966,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.654,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.637,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.307,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 8.836,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.421,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.513,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.651,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.688,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.763,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.045,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.58,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.046,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 6.812,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.694,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.652,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.055,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 79.644,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "138dbd792862ebf2fe70857badda489f909216b2",
          "message": "MSVC half: compile half code much faster (#105)\n\nMSVC's per-function codegen summary on windows-arm64 showed that almost all of the job's build time went to the half tests: the software binary16 conversion (loops and branches) was force-inlined into every lane of every half operation (to_f32 inlined 1362 times in one TU; test_funcs_half alone took 66 s to compile). The same applies to anyone compiling half code with MSVC.\n\n- binary16::to_f32 / from_f32 are no longer force-inlined.\n- MSVC on ARM64 converts halves with the base AArch64 FCVTL / FCVTN instructions (vcvt_f32_f16 / vcvt_f16_f32, written without reinterprets because MSVC's NEON vectors are untyped), as GCC and Clang already do. The all-bit-pattern conversion test checks the path on the windows-arm64 job.\n\nwindows-arm64-msvc: 156 s -> 78 s (build 112 -> 39 s); windows-x64-msvc: 110 s -> 65 s (build 82 -> 36 s).\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T11:58:04+09:00",
          "tree_id": "4fff51a3c3dec48b3267da19dffd34b224f15902",
          "url": "https://github.com/capsule-holdings/shader-math/commit/138dbd792862ebf2fe70857badda489f909216b2"
        },
        "date": 1795402948926,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.601,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.607,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.747,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.63,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.249,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 10.667,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.559,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.372,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.268,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.756,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.752,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.331,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.061,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.502,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.574,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.64,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.721,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.858,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.366,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.597,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.073,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.095,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.793,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.744,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.126,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 82.642,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "29139614+renovate[bot]@users.noreply.github.com",
            "name": "renovate[bot]",
            "username": "renovate[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "e419d993779407019e16be04218904257c7c54bb",
          "message": "Update Slang to v2026.21 (#106)\n\nRenovate's first Slang update through the github-release-attachments manager: slang_tag and the sha256 of slang-2026.21-linux-x86_64.tar.gz (GitHub's recorded digest for that asset). The Slang interop job passes on the new release.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T12:15:13+09:00",
          "tree_id": "12befb29c314576eaccd6ef8066bf521e19352f5",
          "url": "https://github.com/capsule-holdings/shader-math/commit/e419d993779407019e16be04218904257c7c54bb"
        },
        "date": 1795403839413,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.947,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.782,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.721,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 2.255,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.894,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 10.665,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.565,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.055,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 6.874,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.949,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 1.593,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.353,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.406,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.917,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.732,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.701,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.958,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.486,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 9.856,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.552,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.84,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.224,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.765,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 1.976,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.132,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 65.625,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "9d61dbe32861765311213489f7792d037cfcf6b3",
          "message": "Integer SIMD backend for int / uint vectors (#107)\n\ndocs/design/int_vectors.md is the design of 32-bit integer vectors (mixed operands follow each language's conversions, after a strict first version; results the shading languages leave undefined are the same on every backend; 32-bit vectors only for now). This is its first step, the register-level backend, with no public types yet.\n\n- ireg with iops (int32) / uops (uint32) on SSE2, NEON and the scalar backend, checked against a new SimdIntOps contract. SSE2 emulates the 32-bit multiply, unsigned compare / min / max and uint <-> float, and uses the SSE4.1 forms when available; division and SSE2's per-lane shifts go one lane at a time.\n- detail/int_lane.hpp defines the results: x / 0 and x % 0 give all bits set, INT_MIN / -1 wraps, shift counts are taken modulo 32, float -> int truncates with NaN -> 0 and saturation.\n- tests/test_int_ops.cpp checks every op on all pairs of 23 edge values against a 64-bit reference, and the float conversions on NaN, infinities and range edges.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T12:15:17+09:00",
          "tree_id": "efdfd8a29fdda7119ffdea92e10b9146cf05a671",
          "url": "https://github.com/capsule-holdings/shader-math/commit/9d61dbe32861765311213489f7792d037cfcf6b3"
        },
        "date": 1795403997200,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.593,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.591,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.742,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.614,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.191,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 10.576,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.554,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.365,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.205,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.712,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.715,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.305,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.017,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.697,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.772,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.673,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.688,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.765,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.233,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.59,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.064,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.047,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.772,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.714,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.16,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 81.706,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "39847843a470729f843ac916038144346841afdd",
          "message": "Check that README.ja.md follows README.md, and relative links in docs (#109)\n\nA docs workflow runs .github/scripts/check_docs.py on changes to Markdown, docs/ or the check itself (the changes ci.yml skips), so docs-only pull requests get a check:\n\n- README.ja.md must keep README.md's sequence of headings, code blocks and table rows, with the same code apart from comments and <placeholders>; prose is not compared.\n- Every relative link in a tracked Markdown file must resolve.\n\nAGENTS.md and the ci.yml header mention it.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T12:30:27+09:00",
          "tree_id": "75c8d243958221240b9d628e8b04f366f5b46949",
          "url": "https://github.com/capsule-holdings/shader-math/commit/39847843a470729f843ac916038144346841afdd"
        },
        "date": 1795404739259,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.802,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.801,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.733,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 2.268,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.603,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 10.19,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.559,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.055,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 6.866,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.949,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 1.589,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.353,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.424,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 4.594,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 4.197,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.758,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.065,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.759,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 10.164,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.58,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.884,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.477,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.765,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 1.973,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.132,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 65.514,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "3d8a5e6d868836f729beee599f67604f2dde7987",
          "message": "int / uint vectors with strict operators (#110)\n\nStep 2 of docs/design/int_vectors.md, on the integer backend from #107.\n\n- Types: hlsl int2-4 / uint2-4 / vector<int, N> / uint / dword, glsl ivec2-4 / uvec2-4 / uint.\n- Construction as for float vectors. Arguments convert; float -> int truncates, NaN gives 0 and out-of-range values saturate (never a UB static_cast). Conversions between element types, languages and bool stay explicit.\n- Operators: + - * / % (wrapping, with the backend's defined results for x / 0 and INT_MIN / -1), & | ^ ~, << >> (vector or scalar count modulo 32), compound forms, comparisons, HLSL ! and scalar << vector.\n- Functions: abs, sign (int), min, max, clamp, select / mix(bvec), HLSL dot / mul(v, v) / all / any, the bit casts of both languages, GLSL frexp / ldexp with int exponents.\n- The floating-point functions reject integer vectors in their constraints; scalar calls exist only where the vector form takes the lane type. std.hpp keeps integers as integers.\n- 95 int / uint conformance cases (expected.tsv refreshed with DXC / glslang): 82.0% (HLSL) / 88.9% (GLSL), the rest being the mixed operands and implicit conversions of step 4. GLSL float / half cases 96.1% -> 96.9%.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T12:54:11+09:00",
          "tree_id": "0862ab1e67ad526781c33a19bf7bcd810daf21bf",
          "url": "https://github.com/capsule-holdings/shader-math/commit/3d8a5e6d868836f729beee599f67604f2dde7987"
        },
        "date": 1795406238097,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 3.042,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 3.033,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.87,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.897,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 6.093,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 12.504,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.654,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.605,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 8.421,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 3.194,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 4.351,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.369,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 10.561,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 4.079,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 4.171,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.75,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.006,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.649,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 13.2,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.693,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.248,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.257,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 3.257,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 4.347,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.231,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 96.662,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "524f444deae77c11cbf7af015bc51130f38120d6",
          "message": "Cross-check int / uint vectors against Slang, DXC and glslang (#111)\n\nStep 3 of docs/design/int_vectors.md.\n\n- Five integer cases in the shared HLSL list (Slang CPU, DXC -> SPIR-V on lavapipe, DXC -> DXIL on WARP) and in the GLSL list (glslang on lavapipe): arithmetic, wrapping uint arithmetic, bitwise operators and shifts, comparisons and the integer functions, conversions to and from float and bit casts (GLSL also frexp / ldexp with int exponents).\n- sign on int vectors is checked against DXC only: Slang's CPU prelude has no I32_sign.\n- compare.py gains a bits_ tier: integer results travel as asfloat / intBitsToFloat and must match bit for bit, NaN patterns included.\n- The cases avoid what the languages leave undefined (division by zero, signed overflow, shifts by 32 or more, GLSL % of negative operands).\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T13:01:52+09:00",
          "tree_id": "ea2f7d0daa798d2355e08f287c437fc637499a23",
          "url": "https://github.com/capsule-holdings/shader-math/commit/524f444deae77c11cbf7af015bc51130f38120d6"
        },
        "date": 1795406632901,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.663,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.678,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.764,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.657,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.349,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 10.768,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.568,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.392,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.344,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.784,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.787,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.318,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.192,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.582,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.67,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.656,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.75,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.919,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.516,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.609,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.096,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.242,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.843,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.787,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.129,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 85.062,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "e80e88204b012119a2c884f898e1adf4c196236c",
          "message": "int / uint vectors: each language's implicit conversions and mixed operands (#112)\n\nStep 4 of docs/design/int_vectors.md.\n\n- Implicit conversions within a language: HLSL between int, uint and float either way; GLSL only int -> uint and int / uint -> float. half, bool and the other language stay explicit. Two constrained constructors carry the rule (a conditional explicit crashed Apple Clang 21 in alias-template deduction of vector r = a4).\n- Mixed operands in both languages compute in float when one side is float, else in uint for int with uint (+ - * /, & | ^ %, HLSL comparisons and float %); an int vector with a floating-point scalar computes in float. Compound assignment keeps the left type through the implicit conversion back: HLSL int3 += float3 truncates the float sum, GLSL ivec3 += vec3 does not compile.\n- HLSL's floating-point functions take int / uint vectors as float (sqrt(int3) is a float3).\n- Conformance: int / uint cases 82.0% -> 98.0% (HLSL), 88.9% -> 100% (GLSL); the remaining one is HLSL's implicit bool -> int, kept explicit like bool -> float.\n- Interop: a mixed case in the shared HLSL / GLSL lists, and a DXC-only int4 += float4 case (Slang converts the right operand to int first; noted in docs/slang_compat.md).\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T13:20:42+09:00",
          "tree_id": "ca2f8d322d4bc42ed8677cc841b4b17208d7bc56",
          "url": "https://github.com/capsule-holdings/shader-math/commit/e80e88204b012119a2c884f898e1adf4c196236c"
        },
        "date": 1795407768315,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.794,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.785,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.796,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.747,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.498,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 11.865,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.622,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.527,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 8.098,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 3.079,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 4.152,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.389,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.471,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.671,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.802,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.684,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.819,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.097,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.889,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.627,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.129,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.486,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.939,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.935,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.134,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 87.536,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "00b19ad752406ce4662870e41f25dead7495c534",
          "message": "int / uint vectors: bit-manipulation functions (#113)\n\nStep 5 (the last) of docs/design/int_vectors.md.\n\n- HLSL countbits / firstbithigh / firstbitlow / reversebits on int / uint vectors and scalars, uint results; a float argument converts to uint, as DXC accepts.\n- GLSL bitCount / findMSB / findLSB, bitfieldReverse, bitfieldExtract / bitfieldInsert (int offset and bits), uaddCarry / usubBorrow / umulExtended (uint), imulExtended (int); vectors and scalars.\n- On int, firstbithigh / findMSB give the highest bit that differs from the sign bit; -1 (0xFFFFFFFF in HLSL) where there is none. A bitfield outside the 32 bits (undefined in GLSL) ends at bit 31; negative offsets and counts count as 0.\n- The helpers live in detail, so each language namespace gains only its own names.\n- 27 corpus cases agree with DXC / glslang (int: HLSL 98.4%, GLSL 100%); the bit cases match Slang, DXC (SPIR-V and DXIL) and glslang bit for bit.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T13:38:15+09:00",
          "tree_id": "33d6d3fa8448c9491e47846a34acbe95a09645a3",
          "url": "https://github.com/capsule-holdings/shader-math/commit/00b19ad752406ce4662870e41f25dead7495c534"
        },
        "date": 1795408808567,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.692,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.713,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.79,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.736,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.541,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 11.102,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.611,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.487,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.741,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.976,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 4.039,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.356,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.68,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.712,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.843,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.705,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.878,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.223,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.097,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.639,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.164,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.467,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 3.139,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 4.17,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.188,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 88.379,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "53b02d65209c657f058efe645c3892f8e67c908c",
          "message": "Release 0.7.0 (#114)\n\nVersion 0.7.0 in project(VERSION) and include/shader_math/version.hpp; README / README.ja FetchContent and find_package examples for 0.7, a \"Migrating from 0.6\" section (0.7 only adds; the new names can collide with your own declarations under using namespace), and the package test's find_package(shader_math 0.7).\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T13:43:43+09:00",
          "tree_id": "3e7229022c7d0f818b87b9ecdec7dd7dcb3c7a75",
          "url": "https://github.com/capsule-holdings/shader-math/commit/53b02d65209c657f058efe645c3892f8e67c908c"
        },
        "date": 1795409134749,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.616,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.558,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.767,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.681,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.403,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 10.998,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.573,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.407,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.445,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.813,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.854,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.332,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.164,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.545,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.709,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.669,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.801,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.029,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.624,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.609,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.102,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.16,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.818,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.778,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.098,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 83.754,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "56e2fb628ca3c5602cd0a09d5d079ed12f5d8a80",
          "message": "Packing functions: GLSL pack / unpack, HLSL f32tof16 / f16tof32 (#115)\n\n- GLSL packHalf2x16 / unpackHalf2x16 and packUnorm2x16 / packSnorm2x16 / packUnorm4x8 / packSnorm4x8 with their unpack forms; HLSL f32tof16 / f16tof32 on vectors and scalars.\n- The binary16 <-> float conversion moves from MSVC's software half type to detail/half_bits.hpp, available on every compiler.\n- Rounding to nearest even (GLSL leaves ties to the implementation); NaN packs as 0 in the unorm / snorm forms.\n- 23 corpus cases agree with DXC / glslang; values match Slang, DXC and glslang. lavapipe (Mesa 25.2.8) does not mask negative packSnorm4x8 components other than the last to 8 bits; the shared case avoids it and docs/glsl_interop.md records it.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T14:11:51+09:00",
          "tree_id": "9ee617c4a660115dc5f684c3d0d9e7f3efc14ff1",
          "url": "https://github.com/capsule-holdings/shader-math/commit/56e2fb628ca3c5602cd0a09d5d079ed12f5d8a80"
        },
        "date": 1795410825086,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 3.028,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.893,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.867,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.895,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 6.05,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 12.258,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.649,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.594,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 8.438,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 3.209,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 4.335,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.393,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 10.529,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 4.066,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 4.156,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.75,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.999,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.637,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 13.18,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.693,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.247,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.254,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 3.254,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 4.303,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.307,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 96.087,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "1317aeee5b65d1385714a0b39fdb3b87327fcab8",
          "message": "HLSL int / uint matrices (#116)\n\n- hlsl int2x2-int4x4 and uint2x2-uint4x4: component-wise operators (with %, bitwise operators and shifts), mul (wrapping multiply-add), transpose, comparisons, abs / sign / min / max / clamp, and the implicit conversions and mixed operands of the integer vectors.\n- The component-wise intrinsics on matrices exist only where the row function does and take the row result's element type (sqrt(int3x3) is a float3x3); determinant converts int to float; ext::inverse rejects int.\n- Matrices of every element type compare with a scalar (m > 1.0 is a bool3x3).\n- GLSL has no integer matrices and gains no names.\n- 16 corpus cases agree with DXC (HLSL 93.3% over 709 cases); the int matrix case matches Slang and DXC bit for bit.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T14:17:04+09:00",
          "tree_id": "964291cca9ffcbc2e8bdf049e3f062b629822190",
          "url": "https://github.com/capsule-holdings/shader-math/commit/1317aeee5b65d1385714a0b39fdb3b87327fcab8"
        },
        "date": 1795411138918,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.848,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.756,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.786,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.746,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.506,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 11.263,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.594,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.455,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.698,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.923,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.973,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.371,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.591,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.706,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.815,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.688,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.842,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.157,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.027,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.632,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.141,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.38,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.924,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.9,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.176,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 85.576,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "a299632e266339543e80132f9868a52436680a48",
          "message": "16- and 64-bit integer vectors (#117)\n\n- HLSL int16_t2-uint16_t4 / int64_t2-uint64_t4 and GLSL i16vec2-u16vec4 / i64vec2-u64vec4, with the scalar aliases.\n- Lane backends on every ISA: 16-bit lanes in 8 bytes computed by the 32-bit int ops and wrapped back; 64-bit lanes one at a time. Defined results at each width (x / 0, MIN / -1, shift counts modulo 16 / 64, saturating float -> int).\n- Implicit conversions and mixed operands across widths per language, as DXC and glslang give them: HLSL the wider type, unsigned when either is; GLSL converts one side implicitly.\n- Bit functions, bit casts and packing stay 32-bit; mixing with half stays explicit.\n- 35 corpus cases (HLSL 89.5%, GLSL 87.5%, the misses being those limits and GLSL's int-literal promotion); values match Slang, DXC (SPIR-V / DXIL) and glslang, with the 16-bit kernels' runners now enabling shaderInt16 / shaderInt64 / Int64ShaderOps.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T14:37:35+09:00",
          "tree_id": "8e4a21b924bd6284e9f8864e14e64e211c828068",
          "url": "https://github.com/capsule-holdings/shader-math/commit/a299632e266339543e80132f9868a52436680a48"
        },
        "date": 1795412375701,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.868,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.802,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.803,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.761,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.611,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 11.501,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.63,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.5,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.9,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 3.043,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 4.03,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.353,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.777,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.785,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.847,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.693,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.849,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.24,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.179,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.669,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.193,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.68,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 3.031,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 4.036,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.172,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 89.105,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "3eea9bfb2a735790891246e753a1cd6ece4bb6ba",
          "message": "Release 0.8.0 (#118)\n\nVersion 0.8.0 in project(VERSION) and include/shader_math/version.hpp; README / README.ja FetchContent and find_package examples for 0.8, a \"Migrating from 0.7\" section (0.8 only adds; the new names can collide with your own declarations under using namespace), and the package test's find_package(shader_math 0.8).\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T14:40:34+09:00",
          "tree_id": "94207bda872925ed430019819775e1e6dea8ccc2",
          "url": "https://github.com/capsule-holdings/shader-math/commit/3eea9bfb2a735790891246e753a1cd6ece4bb6ba"
        },
        "date": 1795412558620,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.908,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.952,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.851,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.871,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.899,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 11.489,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.602,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.482,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.814,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.964,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 4.079,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.348,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.771,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.832,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 4.106,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.744,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.987,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.557,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.891,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.674,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.223,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.327,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.972,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 4.094,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.209,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 86.054,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "232f556de5a9118e54d383616532353a154459af",
          "message": "Bit functions, 16-bit casts and packing at 16 and 64 bits (#120)\n\nHLSL: countbits / firstbithigh / firstbitlow / reversebits on 16- and 64-bit\nintegers, counted at the lane's width (DXIL's Countbits / FirstbitSHi on i16\n/ i64); reversebits keeps the integer type and float / half arguments\nconvert to int, as in DXC; asint16 / asuint16 / asfloat16.\n\nGLSL: bitCount / findMSB / findLSB on 16- and 64-bit integers (a signed\nresult of the same width); bitfieldExtract / Insert / Reverse take 16-bit\nlanes as int; the 32-bit bit casts convert their argument implicitly;\nfloat16BitsToInt16 / float16BitsToUint16 / int16BitsToFloat16 /\nuint16BitsToFloat16; packInt2x16 / packUint2x16 / packInt4x16 /\npackUint4x16 / packInt2x32 / packUint2x32 / packFloat2x16 and their unpack*.\n\nConformance cases, unit tests and interop cases (Slang, DXC SPIR-V, DXIL on\nWARP, glslang on lavapipe) cover them. glslang's invalid SPIR-V for the\n16- / 64-bit counts and Slang's 32-bit countbits on int16_t are documented.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T15:47:09+09:00",
          "tree_id": "a9e35696060cb22bce36ac26830d9d06d632c183",
          "url": "https://github.com/capsule-holdings/shader-math/commit/232f556de5a9118e54d383616532353a154459af"
        },
        "date": 1795416555441,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.782,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.706,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.808,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.772,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.625,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 11.32,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.594,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.459,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.565,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.859,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.988,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.344,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.616,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.763,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.886,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.706,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.874,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.256,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.314,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.654,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.17,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.511,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.967,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 4.088,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.154,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 86.708,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "206156bd888d21adf986ba9790a49e1e515a40d0",
          "message": "Integer scalars take their language's type (#121)\n\nAn integer scalar next to an integer vector computes in the common type the\nlanguage gives the two: GLSL types every integer (i16vec3 * 2 is an ivec3,\nivec3 * 2u a uvec3, i16vec3 *= 2 does not compile); HLSL types 2u and\ncomponents (int3 * 2u is a uint3, compared and shifted as uint) while an\nunsuffixed literal takes the vector's type. Shifts keep the left type.\n\nCovers + - * / % & | ^, their compound forms and HLSL's vector-scalar\ncomparisons, with conformance cases, unit tests and interop cases (Slang,\nDXC, glslang on lavapipe).\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T15:56:36+09:00",
          "tree_id": "a9d2358c071d3a763719b19b9451822680c97c43",
          "url": "https://github.com/capsule-holdings/shader-math/commit/206156bd888d21adf986ba9790a49e1e515a40d0"
        },
        "date": 1795417116215,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.955,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.719,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.778,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.695,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.416,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 10.853,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.571,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.413,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.468,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.837,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.833,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.349,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.217,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.572,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.663,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.661,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.75,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.938,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.576,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.617,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.106,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.141,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.816,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.827,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.086,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 83.942,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "a7d490873b757f60757b2feb1dba1de7e240399d",
          "message": "Integer scalars in functions and HLSL integer matrices take their language's type (#122)\n\nmin / max / clamp, HLSL select and mul, and HLSL's integer matrix operators\nand functions with an integer scalar compute in the common type, as the\nvector operators do since #121: GLSL min(i16vec3, 2) is an ivec3 and\nclamp(ivec3, 0, 5u) a uvec3; HLSL min(int3, 2u) is a uint3 and\nint3x3 * 2u a uint3x3 (shifts keep the left type). Compound assignment on\ninteger matrices converts back.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T17:56:37+09:00",
          "tree_id": "d6277ebd2b0bf955f69c7cdc7b3dc67788478a76",
          "url": "https://github.com/capsule-holdings/shader-math/commit/a7d490873b757f60757b2feb1dba1de7e240399d"
        },
        "date": 1795424542072,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.808,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.797,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.803,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.753,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.498,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 10.97,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.573,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.412,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.403,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.791,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.806,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.335,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.209,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.57,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.664,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.659,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.764,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.988,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.586,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.609,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.098,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.262,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.845,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.819,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.099,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 84.666,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "9dc3b175c8649629dea2953006fe462ff4603220",
          "message": "hlsl::matrix takes HLSL's template arguments, matrix<T, R, C> (#123)\n\nmatrix<float, 3, 3> is a float3x3, matrix<int, 3, 3> an int3x3, and\nmatrix<> (or bare matrix) a float4x4, as in HLSL. The struct keeps its name;\nits template head becomes <class T = float, int R = 4, int C = 4> and the\nlibrary's own uses swap their arguments. Code naming hlsl::matrix<R, C, T>\nexplicitly swaps them (README: Migrating from 0.7).\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T18:21:09+09:00",
          "tree_id": "1c0e0f30c385f41768ff4678ad10c5236042984a",
          "url": "https://github.com/capsule-holdings/shader-math/commit/9dc3b175c8649629dea2953006fe462ff4603220"
        },
        "date": 1795426169171,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.76,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.757,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.795,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.741,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.661,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 11.281,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.591,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.451,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.653,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.934,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.949,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.371,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.638,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.734,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.829,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.686,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.843,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.2,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.145,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.637,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.144,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.509,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.967,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.996,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.147,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 88.257,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "412dd2e34a53e8aca0ead3a93dc16a099e0a39ea",
          "message": "HLSL one-component vectors: float1, int1, ... (vector<T, 1>) (#124)\n\nfvec<1, T, Lg> is a scalar spelled as a vector: it converts to and from its\nelement implicitly, takes part in operations as a one-component swizzle\ndoes (float1 + float3 is a float3, sqrt(f1) takes it as a float), and reads\nthrough .x / .r, .xx to .xxxx and [0]; compound assignment, ++ / -- and\nHLSL's floating-point % are members. hlsl gains float1, half1, int1, uint1,\nbool1 and the 16- / 64-bit ones.\n\nThe scalar operand rules take a scalar by its value type, so one component\nof a vector or matrix mixes as a number does (int3 * v.x is a float3,\nuint3 + i.x a uint3, m._m00 * v).\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T18:52:08+09:00",
          "tree_id": "07b91f53db2b2a6b659f550652a543bb9c2b879a",
          "url": "https://github.com/capsule-holdings/shader-math/commit/412dd2e34a53e8aca0ead3a93dc16a099e0a39ea"
        },
        "date": 1795427909621,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.781,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.745,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.874,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.713,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.578,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 11.469,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.603,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.484,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.821,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.951,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 4.139,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.345,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.737,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.833,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.936,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.734,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.998,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.635,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 13.07,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.706,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.212,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.864,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 3.103,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 4.191,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.209,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 90.302,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "a1b9aae40d6cfbea6fbc1f4c56759f6651b36cd8",
          "message": "Add HLSL 1-dimension matrices (float1x3, float3x1, float1x1) (#125)\n\n* Add HLSL 1-dimension matrices and matrix<bool, R, C>\n\nExtend hlsl::matrix<T, R, C> to dimensions 1..4 (1x1..1x4, 2x1..4x1)\nfor float, half, int, uint, and bool, unifying boolRxC as a partial\nspecialization of hlsl::matrix<bool, R, C>.\n\n- Support 1-row and 1-column matrices in constructors, shrink casts,\n  element-type conversions, element accessors (_mRC / _RC and opt-in\n  multi-element swizzles), and implicit conversions to/from matching\n  vectors (and scalars for 1x1).\n- Reuse vector rules for 1-column rows across all component-wise\n  operators, promotions, comparisons, and intrinsics, and handle all\n  1..4 shapes in mul, transpose, determinant, and ext::inverse.\n- Support HLSL binary operators and comparisons between a matrix and a\n  vector of the same component count (result takes the left operand's\n  type).\n- Add unit tests, 38 HLSL conformance cases (expected.tsv refreshed),\n  and DXC SPIR-V / DXIL interop cases.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n* Avoid eager invalid template instantiations in matrix conversions on MSVC\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n* Avoid DXC DXIL lowering crash on scalar binary op with float(float1x1)\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n* Guard constrained matrix conversion bodies with if constexpr for Clang 14\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n---------\n\nCo-authored-by: Claude Opus 5.5 <noreply@anthropic.com>\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-11-23T20:22:11+09:00",
          "tree_id": "5618bd6566b82f3eef55ce9df5be7759655829a4",
          "url": "https://github.com/capsule-holdings/shader-math/commit/a1b9aae40d6cfbea6fbc1f4c56759f6651b36cd8"
        },
        "date": 1795434895934,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.6,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.538,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.743,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.629,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.198,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 10.542,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.56,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.369,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.223,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.741,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.726,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.343,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 8.964,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.453,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.565,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.647,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.719,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.841,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.334,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.596,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.073,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.032,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.767,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.715,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.162,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 81.487,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "2a988ffad04e51f86831e20261b8930c3a87ec44",
          "message": "Optimize Linux CI apt-get and add conformance regression gate (#126)\n\nOptimize Linux CI apt-get dependency installation (IPv4, 30s timeouts, 3 retries, --no-install-recommends, per-job compiler selection, and skipping apt-get update when packages are already installed) and add a conformance regression gate to linux-x64-gcc via tests/conformance/run.py --check and tests/conformance/known_mismatches.txt.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T21:07:32+09:00",
          "tree_id": "01a4dde28a9f06018eb4ac054a6b1677f2a2484f",
          "url": "https://github.com/capsule-holdings/shader-math/commit/2a988ffad04e51f86831e20261b8930c3a87ec44"
        },
        "date": 1795435871928,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 3.179,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 3.195,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.905,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.97,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 6.344,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 12.309,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.65,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.599,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 8.489,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 3.248,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 4.395,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.364,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 10.69,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 4.18,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 4.294,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.781,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.051,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.761,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 13.656,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.716,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.293,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.404,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 3.319,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 4.429,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.333,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 98.609,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "4ee9a03a8116ff29c8b161bb95d707255c76e84f",
          "message": "Let Renovate automerge its PRs once CI passes (#130)\n\nRenovate PRs were merged by hand. Match the other capsule-holdings repositories:\nRenovate merges with a merge commit after all checks pass.\n\nCo-authored-by: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-27T21:50:55+09:00",
          "tree_id": "f4a8cab89c15546084a572e78a4c9756a80272ce",
          "url": "https://github.com/capsule-holdings/shader-math/commit/4ee9a03a8116ff29c8b161bb95d707255c76e84f"
        },
        "date": 1795784043829,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.728,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.628,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.756,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.642,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.302,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 10.924,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.573,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.405,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.412,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.84,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.855,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.328,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.741,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.54,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.637,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.65,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.731,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.886,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.527,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.605,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.098,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.091,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.791,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.749,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.061,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 82.858,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "29139614+renovate[bot]@users.noreply.github.com",
            "name": "renovate[bot]",
            "username": "renovate[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "712f13ad2f4c59a85ff70e37ec1dd5b133352b5b",
          "message": "Merge pull request #129 from capsule-holdings/renovate/shader-slang-slang-2026.x\n\nUpdate dependency shader-slang/slang to v2026.22",
          "timestamp": "2026-11-27T12:56:58Z",
          "tree_id": "b84d42129135b93f1852e05d68e90b9e8c43f1b2",
          "url": "https://github.com/capsule-holdings/shader-math/commit/712f13ad2f4c59a85ff70e37ec1dd5b133352b5b"
        },
        "date": 1795784417819,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.699,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.697,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.773,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.688,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.405,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 10.861,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.583,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.422,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.515,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.841,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.893,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.349,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.316,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.635,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.774,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.679,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.799,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.074,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.682,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.616,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.106,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.311,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.902,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.856,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.112,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 86.621,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "385074ee510fa1f354393662dd5c7db683e7a1b6",
          "message": "Add ci_succeeded as the single required check (#131)\n\nPull requests now always run ci.yml so the check is always reported; a changes\njob skips the builds when only Markdown or docs/ changed.\n\nCo-authored-by: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-27T22:01:33+09:00",
          "tree_id": "ef719c2fa1610ba55ec4f5be101b8899fc75001b",
          "url": "https://github.com/capsule-holdings/shader-math/commit/385074ee510fa1f354393662dd5c7db683e7a1b6"
        },
        "date": 1795784718562,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.798,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.798,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.804,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.781,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.599,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 11.475,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.632,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.475,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.781,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 3.066,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 4.024,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.509,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.718,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.756,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.847,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.692,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.85,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.218,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.196,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.641,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.154,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.593,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.992,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 4.003,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.16,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 88.706,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "027b25b63de89631395f0171d16b5b40cb2284d7",
          "message": "Do not automerge replacements and vulnerability fixes (#132)\n\nBoth skip minimumReleaseAge, so automerge would pull in a different package or\na just-published version without anyone looking at it.\n\nCo-authored-by: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-27T22:10:51+09:00",
          "tree_id": "f7b28112ee8fb1d8f653b5604192ad02dd566550",
          "url": "https://github.com/capsule-holdings/shader-math/commit/027b25b63de89631395f0171d16b5b40cb2284d7"
        },
        "date": 1795785314943,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.647,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.665,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.766,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.668,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.356,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 10.98,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.578,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.421,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.461,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.818,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.821,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.328,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.304,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.618,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.687,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.671,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.783,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.04,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.608,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.611,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.102,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.275,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.864,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.777,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.189,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 84.275,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "29139614+renovate[bot]@users.noreply.github.com",
            "name": "renovate[bot]",
            "username": "renovate[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "02b305342f8d71c3b74cdfcb85e91de9ee2f01bc",
          "message": "Update dependency shader-slang/slang to v2026.23 (#133)\n\nCo-authored-by: renovate[bot] <29139614+renovate[bot]@users.noreply.github.com>",
          "timestamp": "2026-11-29T07:00:02+09:00",
          "tree_id": "bc42e1a368abbe4f398e7e933382b599454092d8",
          "url": "https://github.com/capsule-holdings/shader-math/commit/02b305342f8d71c3b74cdfcb85e91de9ee2f01bc"
        },
        "date": 1795903390408,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.65,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.638,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.757,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.648,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.301,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 10.808,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.569,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.393,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.372,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.777,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.786,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.321,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.142,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.526,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.639,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.655,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.746,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.884,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.473,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.603,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.084,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.166,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.818,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.769,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.134,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 83.568,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "257651848+tf-github-apply[bot]@users.noreply.github.com",
            "name": "tf-github-apply[bot]",
            "username": "tf-github-apply[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "67e17f65d6740053a186c944534218f01c4e708f",
          "message": "chore: .github/workflows/claude-review.yml を capsule-holdings/tf-github から配布",
          "timestamp": "2026-12-05T07:44:32Z",
          "tree_id": "1567c1f0a26cadc8fff64d769c745446863d2243",
          "url": "https://github.com/capsule-holdings/shader-math/commit/67e17f65d6740053a186c944534218f01c4e708f"
        },
        "date": 1796456868421,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.586,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.607,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.76,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.624,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.191,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 10.51,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.552,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.361,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.173,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.721,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.696,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.32,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 8.988,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.46,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.56,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.643,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.719,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.845,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.301,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.594,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.072,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 6.996,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.758,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.682,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.061,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 81.946,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "257651848+tf-github-apply[bot]@users.noreply.github.com",
            "name": "tf-github-apply[bot]",
            "username": "tf-github-apply[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "a844a73a857a93a9a37ac14d617bc5c7bb2011fc",
          "message": "chore: .github/workflows/claude-review.yml を capsule-holdings/tf-github から配布",
          "timestamp": "2026-12-05T10:51:09Z",
          "tree_id": "5353cee13d756ca203f3286daebfa7a1674ae1d7",
          "url": "https://github.com/capsule-holdings/shader-math/commit/a844a73a857a93a9a37ac14d617bc5c7bb2011fc"
        },
        "date": 1796468188594,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.573,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.592,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.741,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.614,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.178,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 10.613,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.558,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.369,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.23,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.726,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.724,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.327,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.023,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.491,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.57,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.654,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.72,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.85,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.318,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.594,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.069,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.047,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.771,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.703,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.066,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 81.863,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "257651848+tf-github-apply[bot]@users.noreply.github.com",
            "name": "tf-github-apply[bot]",
            "username": "tf-github-apply[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "7662e7d910e3463333c993fda27ad25de9422292",
          "message": "chore: .github/workflows/claude-review.yml を capsule-holdings/tf-github から配布",
          "timestamp": "2026-12-05T11:47:35Z",
          "tree_id": "edb798b1df30e29eca858a28565783608bb62a88",
          "url": "https://github.com/capsule-holdings/shader-math/commit/7662e7d910e3463333c993fda27ad25de9422292"
        },
        "date": 1796471456854,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.65,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.644,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.76,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.673,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.291,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 10.743,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.565,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.388,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.252,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.762,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.767,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.337,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.182,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.552,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.636,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.656,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.763,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.96,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.528,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.613,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.102,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.168,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.83,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.791,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.073,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 84.433,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "257651848+tf-github-apply[bot]@users.noreply.github.com",
            "name": "tf-github-apply[bot]",
            "username": "tf-github-apply[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "cd1a5c921c8a754e0e95e6ae0c4d6648e34639fe",
          "message": "chore: .github/workflows/claude-review.yml を capsule-holdings/tf-github から配布",
          "timestamp": "2026-12-05T23:38:27Z",
          "tree_id": "ba8b54c5984e0325d69cbd755aefa4448bd032ad",
          "url": "https://github.com/capsule-holdings/shader-math/commit/cd1a5c921c8a754e0e95e6ae0c4d6648e34639fe"
        },
        "date": 1796514092121,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 3.005,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.999,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 1.026,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 2.606,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 6,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 12.284,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.646,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.586,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 8.394,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 3.176,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 4.309,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.378,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 10.454,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 4.034,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 4.125,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.741,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.982,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.594,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 13.078,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.688,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.236,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.202,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 3.231,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 4.321,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.222,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 95.48,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "257651848+tf-github-apply[bot]@users.noreply.github.com",
            "name": "tf-github-apply[bot]",
            "username": "tf-github-apply[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "aeba86c428cb03ee438e7d5948596f053016820a",
          "message": "chore: .github/workflows/claude-review.yml を capsule-holdings/tf-github から配布",
          "timestamp": "2026-12-07T00:30:51Z",
          "tree_id": "5ad1fea196f6e8298e04be646770590abdf4c9d8",
          "url": "https://github.com/capsule-holdings/shader-math/commit/aeba86c428cb03ee438e7d5948596f053016820a"
        },
        "date": 1796603654410,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.623,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.502,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.75,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.639,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.245,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 10.685,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.56,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.38,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.274,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.763,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.737,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.354,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.116,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.526,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.588,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.684,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.729,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.882,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.395,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.599,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.077,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.124,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.799,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.744,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.074,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 83.07,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "29139614+renovate[bot]@users.noreply.github.com",
            "name": "renovate[bot]",
            "username": "renovate[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "e26b423222b467c554fa80369dc411ca745f890f",
          "message": "Merge pull request #134 from capsule-holdings/renovate/boost-headers\n\nUpdate boost headers to boost-1.93.0",
          "timestamp": "2026-12-12T02:52:54Z",
          "tree_id": "4c7f18165ea5eae7e29012069148c0b42b2e4d41",
          "url": "https://github.com/capsule-holdings/shader-math/commit/e26b423222b467c554fa80369dc411ca745f890f"
        },
        "date": 1797044162614,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.945,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.924,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.844,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.84,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.918,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 12.076,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.631,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.55,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 8.178,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 3.101,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 4.206,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.369,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 10.216,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.943,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 4.04,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.729,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.95,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.615,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.763,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.68,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.226,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.257,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 3.244,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 4.198,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.369,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 91.628,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "257651848+tf-github-apply[bot]@users.noreply.github.com",
            "name": "tf-github-apply[bot]",
            "username": "tf-github-apply[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "6dd9f224df72a42396e9b81840edf893e95b44fc",
          "message": "chore: .github/workflows/claude-review.yml を capsule-holdings/tf-github から配布",
          "timestamp": "2026-12-13T02:56:55Z",
          "tree_id": "44686e8f1954b91e4fb8eaf916e4f9f953b6bef9",
          "url": "https://github.com/capsule-holdings/shader-math/commit/6dd9f224df72a42396e9b81840edf893e95b44fc"
        },
        "date": 1797130818514,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 3.028,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 3.019,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.865,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.881,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 6.034,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 12.382,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.649,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.594,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 8.44,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 3.181,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 4.34,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.356,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 10.546,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 4.07,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 4.162,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.749,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.999,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.64,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 13.181,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.693,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.249,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.271,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 3.255,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 4.352,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.257,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 96.466,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "29139614+renovate[bot]@users.noreply.github.com",
            "name": "renovate[bot]",
            "username": "renovate[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "3fcd2fd15a5edb5b64484d9c66638fe978e535b1",
          "message": "Merge pull request #135 from capsule-holdings/renovate/libsdl-org-sdl-3.x\n\nUpdate dependency libsdl-org/SDL to release-3.4.22",
          "timestamp": "2026-12-16T05:13:53Z",
          "tree_id": "90e170941da7c0834dd7c7f37fac986def33e4d5",
          "url": "https://github.com/capsule-holdings/shader-math/commit/3fcd2fd15a5edb5b64484d9c66638fe978e535b1"
        },
        "date": 1797398228246,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.6,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.604,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.746,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.625,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.211,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 10.688,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.563,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.393,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.319,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.76,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.755,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.321,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.135,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.538,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.62,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.651,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.742,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.907,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.466,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.602,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.086,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.1,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.791,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.735,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.125,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 83.038,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "257651848+tf-github-apply[bot]@users.noreply.github.com",
            "name": "tf-github-apply[bot]",
            "username": "tf-github-apply[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "be5ecc76e7807c2dde9ef73ca167a521bbf21aed",
          "message": "chore: .github/workflows/claude-review.yml を capsule-holdings/tf-github から配布",
          "timestamp": "2026-12-16T20:06:40Z",
          "tree_id": "80240ef3bddd147eac5c288d61df0b2f0977c8fb",
          "url": "https://github.com/capsule-holdings/shader-math/commit/be5ecc76e7807c2dde9ef73ca167a521bbf21aed"
        },
        "date": 1797451844316,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 3.147,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.977,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.896,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.968,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 6.279,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 12.884,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.673,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.645,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 8.712,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 3.35,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 4.543,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.39,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 10.969,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 4.26,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 4.345,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.811,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.279,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 6.511,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 15.737,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.824,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.499,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.45,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 3.603,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 4.924,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.443,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 106.457,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "29139614+renovate[bot]@users.noreply.github.com",
            "name": "renovate[bot]",
            "username": "renovate[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "456c019f379020dde230ac12009a9a3c6592ad30",
          "message": "Merge pull request #136 from capsule-holdings/renovate/microsoft-directxshadercompiler-1.x\n\nUpdate dependency microsoft/DirectXShaderCompiler to v1.10.2611",
          "timestamp": "2026-12-17T02:04:31Z",
          "tree_id": "817ce6b168fe0efff6265eaed97505dfd8b6b1a6",
          "url": "https://github.com/capsule-holdings/shader-math/commit/456c019f379020dde230ac12009a9a3c6592ad30"
        },
        "date": 1797473251500,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2]",
            "value": 2.701,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2]",
            "value": 2.634,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2]",
            "value": 0.778,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2]",
            "value": 1.697,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2]",
            "value": 5.442,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2]",
            "value": 11.064,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2]",
            "value": 0.578,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2]",
            "value": 1.427,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2]",
            "value": 7.517,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2]",
            "value": 2.845,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2]",
            "value": 3.879,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2]",
            "value": 0.342,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2]",
            "value": 9.381,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.626,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.717,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.67,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 1.794,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.075,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.865,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.618,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.115,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.34,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 2.89,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 3.872,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.121,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 85.85,
            "unit": "ns/elem"
          }
        ]
      }
    ],
    "linux-x64-gcc-v3": [
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "27731254dfb152bc2961e913468453c9b81d21b9",
          "message": "CI: publish the benchmark history to GitHub Pages (#74)\n\nbench.cpp gets --json (github-action-benchmark's customSmallerIsBetter\narray; names carry the backend so SIMD and scalar share a chart). The\nbenchmark step merges the SIMD and scalar JSON and, on push, uploads it as an\nartifact. A new publish-bench job (main pushes only, contents: write, after\nbuild-test unless cancelled) appends each available result to bench/ on the\ngh-pages branch with github-action-benchmark v1.22.2 (pinned), which also\nwrites bench/index.html. Nothing is gated on the numbers. README (ja / en)\nand CONTEXT.md point to https://capsule-holdings.github.io/shader-math/bench/.",
          "timestamp": "2026-10-24T07:48:49+09:00",
          "tree_id": "922c427e8713421c362bea622fc914cb344de096",
          "url": "https://github.com/capsule-holdings/shader-math/commit/27731254dfb152bc2961e913468453c9b81d21b9"
        },
        "date": 1792796399255,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.841,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.464,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.05,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.496,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 8.154,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.952,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.727,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.229,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.628,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.37,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.806,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.917,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.386,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.011,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 5.367,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.751,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 2.05,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.882,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.681,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 7.32,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 0.603,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.441,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "40dccf5b846e15980af60dc8c6ec468419b7f854",
          "message": "bench: measure inverse and normalize latency too (#75)\n\nIn the scalar twin, gcc -O3 vectorizes the inverse / normalize array loops\nacross elements (-fopt-info-vec), which made the SIMD backend look slower\nthere. Two rows now feed each result into the next call (inverse(float4x4)\nlatency, normalize(float3) latency), so neither build can batch, and the\nfile comment explains how to read the array-loop numbers.",
          "timestamp": "2026-10-24T08:02:59+09:00",
          "tree_id": "d61289a3930098805225ccad304408efe45bfec3",
          "url": "https://github.com/capsule-holdings/shader-math/commit/40dccf5b846e15980af60dc8c6ec468419b7f854"
        },
        "date": 1792797267381,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.567,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.791,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.993,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.953,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.324,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 18.728,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.713,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.56,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 8.169,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.254,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.734,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.514,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.923,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 4.185,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.97,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.976,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.799,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.319,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 13.595,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.779,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.96,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.429,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.769,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 7.567,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.468,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 5.503,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "e37f9cddd1b8578abc2f4b011bf60dd32ff7b805",
          "message": "test: cross-check HLSL through DXC's DXIL backend on D3D12 WARP (#73)\n\nThe DXC cross-check ran only through SPIR-V on lavapipe. The same HLSL now\nalso goes through DXC's DXIL backend (v1.9.2609, Windows release) and runs on\nWARP: tests/interop/d3d12_runner.cpp, SHADER_MATH_INTEROP_DXIL (Windows),\ndxil_interop_check / dxil_interop_half_check, and the windows-x64-dxil-interop\nCI job (DXC zip pinned by sha256). Every interop job now checks with\nctest --no-tests=error that its cross-check was registered, since CMake only\nwarns when a prerequisite is missing.\n\nFindings, recorded in docs/slang_compat.md:\n- lit: the DXIL backend computes (n.h)^m and matches shader-math on WARP, so\n  the SPIR-V-only defect stays excluded from the SPIR-V check alone\n- frexp: DXIL lowering builds the mantissa as (bits & 0x007fffff) | 0x3f000000\n  and drops the sign of a negative input; case_exact_frexp_dst is split into\n  case_exact_frexp (left out of DXIL) and case_exact_dst\n- frac: DXC's DXIL constant folding turns frac(-0.75) into 0.75; the DXIL\n  kernel xors its inputs with bits of the zero-initialized output buffer\n  (SM_INTEROP_OPAQUE_INPUTS) so the device evaluates every case, and WARP's\n  Frc gives 0.25\n- WARP's asin / acos / atan are about 1e-3 off libm; compare.py gains\n  --tol=<case>:<relative>, used for the two cases that call them\n\nAlso spells a half swizzle-to-float conversion as float(half(v.x)) in the\nshared cases for MSVC's software half.",
          "timestamp": "2026-10-24T08:03:56+09:00",
          "tree_id": "fd6968d65c526d8f65bf18f7e6daf1c88f49be94",
          "url": "https://github.com/capsule-holdings/shader-math/commit/e37f9cddd1b8578abc2f4b011bf60dd32ff7b805"
        },
        "date": 1792797661472,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.699,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.711,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.126,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.938,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 8.509,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 18.412,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.691,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.626,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 8.051,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.208,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.586,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.516,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.828,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.036,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.634,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.73,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.897,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.769,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.985,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.759,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.88,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.273,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.621,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 5.204,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.377,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.431,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "d268b9af19dccd1e5ecab4e92bddb113ffccd28b",
          "message": "Add opt-in multi-element matrix accessors (SHADER_MATH_MATRIX_SWIZZLE) (#70)\n\nHLSL's multi-element matrix accessor lists, opt-in like the other swizzle\nextensions. SHADER_MATH_MATRIX_SWIZZLE declares the 2-element lists in both\nspellings (m._m00_m11, m._41_42); SHADER_MATH_MATRIX_SWIZZLE3 adds the\n3-element ones (m._m30_m31_m32, m._11_22_33). Only lists inside the matrix's\nown shape exist; they convert to vectors, work with dot etc. through\nvec_traits, and are writable when free of repeats (gathered first, so\nm._m01_m10 = m._m10_m01 swaps). There are no 4-element lists. Under either\nmacro the hlsl::matrix union moves into a per-shape storage base\n(detail::hmat_store<R, C, T>); with neither, the class is unchanged.\n\nCMake options and find_package variables follow the other opt-ins, and\nbench/compile_time.py gains both configs: a TU using every matrix type takes\nabout 1.2x with 2-element lists and, with 3-element lists, about 12x on gcc\nand 4x on clang (README known deviations).\n\nTests: shader_math_tests_matrix_swizzle / _matrix_swizzle3 (reads, repeats,\nnon-square shapes, writes, swaps, compound ops, half, and static_asserts for\nthe shape limits, 4-element lists and duplicate writes), test_restrict.cpp\nfor the default build, and shared/matrix_swizzle_cases.hlsli cross-checked\nagainst Slang (CPU target) and DXC (SPIR-V on lavapipe), each against a C++\ntwin built with SHADER_MATH_MATRIX_SWIZZLE3.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T08:41:51+09:00",
          "tree_id": "f06a061a2cc669527ff97791e2b5bd07089278c8",
          "url": "https://github.com/capsule-holdings/shader-math/commit/d268b9af19dccd1e5ecab4e92bddb113ffccd28b"
        },
        "date": 1792799269873,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.313,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.323,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.894,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.741,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 6.713,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 17.709,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.436,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.557,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 8.325,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.212,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.584,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.344,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.851,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.768,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.723,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.66,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.576,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.704,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 13.121,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.773,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.883,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.273,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.82,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 5.285,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.071,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.329,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "77496ab6ca2e788c21c4622e8641ca48f9e2f33e",
          "message": "Split the matrix accessor union per first element on gcc (#77)\n\nWith SHADER_MATH_MATRIX_SWIZZLE3 the header's front-end time on gcc was\nabout 12x the default build. gcc slows down faster than linearly with the\ndata member count of one class scope (8192 members in one anonymous union:\n3.7 s; split into nested unions of 512: 0.44 s), and a 4x4 declared all of\nits 2 x 16^3 accessor lists in one union. On gcc each first element now gets\nits own nested anonymous union (SM_MX_GROUP), which brings\nbench/compile_time.cpp from 7.7 s to 2.9 s (4.4x the default). Nested\nanonymous unions are an extension that gcc accepts silently; clang warns\nunder -Wpedantic and measured slower with them, so clang and MSVC keep one\nflat union (4.1x on clang). README (ja / en) known deviations: about 4x on\nboth compilers.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T09:03:33+09:00",
          "tree_id": "862842d1b0e87b98c799c65a2ebf2d444c92b815",
          "url": "https://github.com/capsule-holdings/shader-math/commit/77496ab6ca2e788c21c4622e8641ca48f9e2f33e"
        },
        "date": 1792800555547,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.256,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.3,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.837,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.655,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.075,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 17.65,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.413,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.522,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.846,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.2,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.565,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.518,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.828,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.84,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.949,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.689,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.487,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.642,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 13.054,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.787,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.935,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.11,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.621,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 5.137,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.037,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.225,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "9adf550203bbe190bdd2363dacd21883483d6776",
          "message": "Invert float 4x4 matrices in registers on SSE2 (#76)\n\ninverse() of a float 4x4 wrote each register out lane by lane, ran the\nscalar formula, and wrote the result back lane by lane. On SSE2 it now stays\nin registers: inv4_regs applies Cramer's rule over a transposed, pair-rotated\ncopy (the Intel AP-928 arrangement), so every lane move is a single shuffle.\nhlsl and glsl share it (the inverse of the transpose is the transpose of the\ninverse). Halves, 2x2 / 3x3, NEON and the scalar backend keep the dense path.\n\nThe float backend contract (SimdFloatOps) gains six lane moves (cat_lo,\ncat_hi, even, odd, swap_pairs, swap_halves) and fnmadd (c - a*b), implemented\non SSE2, NEON and scalar.\n\nCI runners, ns (array loop / dependent chain): x64 SSE2 8.9 / 14.0 -> 5.7 /\n11.6, x86-64-v3 7.4 / 18.8 -> 5.6 / 14.0. On AArch64 (gcc) the same kernel\nmeasured 17.7 / 21.2 against 16.5 / 21.4, so NEON is left out. Accuracy over\n200k random matrices matches the dense path (mean relative error about 1e-7\non well-conditioned input).\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T09:08:54+09:00",
          "tree_id": "2d213a7fa1f1235f2ae7d8b64624508db17c3f13",
          "url": "https://github.com/capsule-holdings/shader-math/commit/9adf550203bbe190bdd2363dacd21883483d6776"
        },
        "date": 1792800890090,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.626,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.473,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.04,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.8,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 5.139,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 13.251,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.714,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.599,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 8.195,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.209,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.579,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.36,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.783,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.946,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.489,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.695,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.746,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.139,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 13.744,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.808,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.963,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.571,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.669,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 5.566,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.154,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.507,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "e0efaf1d0b26e2fa2424d8bbf2b64412ee6570ed",
          "message": "Release 0.4.0 (#78)\n\nBump project(VERSION), version.hpp, the README FetchContent / find_package\nexamples and the package consumer test to 0.4.0. 0.4 adds the opt-in\nmulti-element matrix accessors (SHADER_MATH_MATRIX_SWIZZLE / _SWIZZLE3, #70)\nwith a gcc compile-time fix (#77), converts halves with NEON on ARMv8.0 (#66),\ninverts float 4x4 matrices in registers on SSE2 (#76), cross-checks HLSL\nagainst DXC through SPIR-V (#69) and DXIL on D3D12 WARP (#73), moves to\nSlang v2026.20 (#72), adds the MIT license (#71), and records the benchmark\nhistory (#74, #75). Default builds keep 0.3's API and layout.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T09:15:44+09:00",
          "tree_id": "65d7fc5797a6eb7e60888dbfd16044694603cecd",
          "url": "https://github.com/capsule-holdings/shader-math/commit/e0efaf1d0b26e2fa2424d8bbf2b64412ee6570ed"
        },
        "date": 1792801303740,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.181,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.221,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.797,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.566,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.57,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 11.786,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.392,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.415,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.442,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.192,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.529,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.312,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.667,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.591,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.65,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.652,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.335,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.359,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.141,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.633,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.825,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.671,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.611,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 4.823,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.11,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.033,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "d03f993b2a0f7b42a1e26e1c996a5b513ab971a3",
          "message": "Name the nested swizzle lanes as template parameters (#79)\n\nEach nested swizzle member named its lanes through the enclosing proxy's\nstatic constexpr array (nswz<T, N, L_[i0], L_[i1]>), a constant evaluation\nper member across tens of thousands of members per TU. The 2- and\n3-component swz_store specializations now take the lanes as parameters\n(I0, I1, I2) and the members paste them in directly.\n\nCo-authored-by: Claude Opus 5.5 <noreply@anthropic.com>\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-10-24T12:55:29+09:00",
          "tree_id": "4202b20e6a09479a2f72ec0a64ca3a3dc876b4b1",
          "url": "https://github.com/capsule-holdings/shader-math/commit/d03f993b2a0f7b42a1e26e1c996a5b513ab971a3"
        },
        "date": 1792814439358,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.25,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.244,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.764,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.506,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.343,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 11.075,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.427,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.327,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.013,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.181,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.499,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.306,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.631,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.481,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.545,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.598,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.04,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.118,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.437,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.536,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.77,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.204,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.54,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 4.477,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 0.93,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 2.873,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "b24601b342fc1db4f3617baca298633190b4524d",
          "message": "Release 0.4.1 (#80)\n\nBump project(VERSION), version.hpp and the README FetchContent examples to\n0.4.1 (find_package keeps 0.4). 0.4.1 cuts the header front-end time with\nSHADER_MATH_NESTED_SWIZZLE (gcc 2.7x -> 2.0x, clang 4.1x -> 2.4x the default\nbuild, #79). API, layout and the generated members are unchanged.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T13:32:56+09:00",
          "tree_id": "23e506c3dae30e2f46eaa19158cf07ef423f6895",
          "url": "https://github.com/capsule-holdings/shader-math/commit/b24601b342fc1db4f3617baca298633190b4524d"
        },
        "date": 1792816734189,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.238,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.237,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.92,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.639,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.759,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 12.337,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.706,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.507,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.81,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.201,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.352,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.699,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.726,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.76,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.647,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.472,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.556,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.693,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.71,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.856,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.011,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.601,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 5.016,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.026,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.234,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "c87e2a2ee76e2df93a3a63f72f15d956a2e929c9",
          "message": "Add opt-in standard library integration (<shader_math/std.hpp>) (#81)\n\nIncluding <shader_math/std.hpp> adds, for both language surfaces:\n- operator<< for vectors, swizzles, bool vectors and matrices\n- std::formatter where <format> exists (__cpp_lib_format); the format spec\n  applies to each component\n- the tuple protocol for structured bindings (components; matrices by m[i]:\n  hlsl rows, glsl columns)\n- std::hash / std::equal_to for vectors (value equality over N components,\n  -0 and +0 as one key), so they work as unordered container keys\n- shader_math::load<V>(const T*) / shader_math::store(x, T*), matrices in\n  their constructor order (hlsl row-major, glsl column-major)\nHalf components print, format and hash through float. shader_math.hpp is\nunchanged and pulls in neither <ostream> nor <format>.\n\ntests/test_std.cpp joins the main suite (SIMD and scalar), and\ntest_restrict.cpp checks that operator<< needs the header. README (ja / en)\ngains a section.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T13:45:06+09:00",
          "tree_id": "80c2ab16a836e8f63a3e838bc522ab95cea4a9be",
          "url": "https://github.com/capsule-holdings/shader-math/commit/c87e2a2ee76e2df93a3a63f72f15d956a2e929c9"
        },
        "date": 1792817529728,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.34,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.346,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.95,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.781,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 5.154,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 13.179,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.431,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.583,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 8.419,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.218,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.602,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.368,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.756,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.948,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.971,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.72,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.877,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.921,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 13.716,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.842,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.928,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.655,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.674,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 5.415,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.152,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.427,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "eda55c30f347bd66d401d1213d4a695766178e94",
          "message": "Round halves to even, as DXC compiles HLSL round (#82)\n\nround sent halves away from zero (std::round). DXC compiles HLSL round to\nRound_ne in DXIL and RoundEven in SPIR-V, so round(0.5) = 0, round(2.5) = 2\nand round(-0.5) = -0 there, where shader-math returned 1, 3 and -1. GLSL\nleaves the halfway direction to the implementation, so glsl::round keeps\nsharing the function and now matches roundEven.\n\nround uses rnd_even; the unused rnd_away leaves the backend contract and\nevery backend (on SSE4.1 round is one roundps). DXC-only interop case\ncase_exact_round_ties checks exact halves in SPIR-V and DXIL (Slang's CPU\ntarget uses ::roundf, so the shared cases avoid halves). Tests, README\n(ja / en) and docs/slang_compat.md follow.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T15:35:05+09:00",
          "tree_id": "9daab9c183c8f9195eb09e621be881a3794810e0",
          "url": "https://github.com/capsule-holdings/shader-math/commit/eda55c30f347bd66d401d1213d4a695766178e94"
        },
        "date": 1792824030757,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.177,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.217,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.875,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.561,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.553,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 11.842,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.388,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.417,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.503,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.193,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.193,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.326,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.672,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.622,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.626,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.649,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.335,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.366,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.113,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.644,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.822,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.662,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.598,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.151,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.02,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.058,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "f20397e9dcbf3d43e4ad1c59f0ad7f9915e1320a",
          "message": "Accept scalar arguments in the component-wise functions (#83)\n\nmax(dot(n, l), 0.0f) and saturate(dot(n, l)), the most common shader idioms,\ndid not compile: the component-wise functions took vectors only. A call with\nno vector argument and at least one float / half / one-component swizzle /\nmatrix element (detail::ScalarCall) now takes a scalar path that runs the\nvector function on one lane, so rounding and edge cases match the vectors.\nOther arguments follow the vector-scalar operand rules (any arithmetic type\nnext to float, exactly half next to half); double- or int-only calls are not\ncovered. The overloads are constrained templates, so they do not clash with\nthe C library's same-named functions and abs(-2.5f) no longer reaches the C\nint abs.\n\nCovered: the shared component-wise functions, dot / length / distance and\nmodf in both languages; HLSL lerp saturate frac rcp rsqrt log10 atan2 fmod\nldexp mad, frexp, sincos, select(bool, a, b); GLSL mix fract inversesqrt\nroundEven asinh acosh atanh atan(y, x) mod fma, mix(x, y, bool). Scalar\nround is a plain function instead: libc++ and MSVC declare a global\n::round(float) (halves away from zero) that would beat a template, so an\nunqualified call is ambiguous there rather than quietly wrong; hlsl::round(x)\nalways resolves to shader-math.\n\nTests in test_funcs.cpp; interop cases case_near_scalar (Slang, DXC SPIR-V\nand DXIL) and case_approx_scalar (GLSL). README (ja / en), CONTEXT.md and\ndocs/slang_compat.md drop the vector-only rule.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T15:45:43+09:00",
          "tree_id": "9d03c8c2d368878d0b8e9de20e469c826bc9ffd1",
          "url": "https://github.com/capsule-holdings/shader-math/commit/f20397e9dcbf3d43e4ad1c59f0ad7f9915e1320a"
        },
        "date": 1792824663607,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.253,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.2,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.794,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.555,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.533,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 11.803,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.408,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.489,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.861,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.202,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.202,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.329,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.703,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.745,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.775,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.651,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.497,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.612,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.859,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.727,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.863,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.096,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.607,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.149,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.037,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.198,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "2895f46ecb6f57f1b3930695fc0a6a94e396acfb",
          "message": "Make min / max ignore a NaN operand, as D3D defines them (#84)\n\nmin / max followed each backend: SSE2 and scalar returned NaN when the second\noperand was NaN, NEON returned NaN whenever either was, so saturate(NaN) was\n0 on x86 and NaN on ARM. D3D defines min / max as IEEE minNum / maxNum and\nsaturate(NaN) = 0 (DXC emits FMin / FMax / Saturate in DXIL, NMin / NMax /\nFClamp in SPIR-V); GLSL leaves it undefined, which this satisfies. Every\nbackend now ignores a NaN operand: SSE2 replaces the lanes where b is NaN\n(cmpunordps + select), NEON uses vminnmq / vmaxnmq (vminnm_f16 / vmaxnm_f16\nfor native half), scalar checks b != b. clamp / saturate / smoothstep build\non them, so saturate(NaN) = 0 and clamp(NaN, lo, hi) = lo everywhere.\n\nTests in test_simd.cpp and test_funcs.cpp (vectors, scalars, half). Interop\ncase case_exact_nan_rules runs in the Slang and DXC SPIR-V checks; not in\nDXIL, which DXC compiles with fast-math flags that assume no NaN. README\n(ja / en) updated.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T15:53:14+09:00",
          "tree_id": "411b120f91c758fc2b398c4a1c1446ebf5efd5fc",
          "url": "https://github.com/capsule-holdings/shader-math/commit/2895f46ecb6f57f1b3930695fc0a6a94e396acfb"
        },
        "date": 1792825103936,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.23,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.232,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.824,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.617,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.724,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 12.261,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.401,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.466,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.769,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.2,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.2,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.326,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.717,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.745,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.652,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.464,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.535,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.62,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.696,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.848,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.963,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.608,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.152,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.038,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.14,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "17d0f3115690cedcd685b66f777ff51f51ba9862",
          "message": "Compute glsl::mix with GLSL's defining formula (#85)\n\nglsl::mix shared hlsl::lerp's x + a*(y - x). GLSL defines mix as\nx*(1 - a) + y*a, and the two differ at the ends: mix(1e8, 1, 1) is 1 on\nglslang / lavapipe and was 0 here, because x + a*(y - x) loses y next to a\nmuch larger x. glsl::mix now uses detail::mix_impl with the defining\nformula (vector or scalar a, float or half), exact at a = 0 and a = 1.\nhlsl::lerp keeps x + s*(y - x), which is what DXC emits for DXIL.\n\nTests in test_funcs.cpp; GLSL interop case case_exact_mix_ends (bit-exact\nagainst lavapipe). README (ja / en) and docs/glsl_interop.md describe the two\nformulas.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T15:59:30+09:00",
          "tree_id": "da5e0dc312a8e150a64bee7fa51e838e865ce17f",
          "url": "https://github.com/capsule-holdings/shader-math/commit/17d0f3115690cedcd685b66f777ff51f51ba9862"
        },
        "date": 1792825492948,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.217,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.212,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.793,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.576,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.546,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 11.757,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.39,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.41,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.432,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.193,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.193,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.313,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.669,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.611,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.639,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.628,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.244,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.349,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.102,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.628,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.815,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.634,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.574,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.142,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 0.985,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.027,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "6cc6dd9f38782b8b09afe9ba4b7ce1b3c550bbd3",
          "message": "interop: check edge values; compare infinities strictly (#86)\n\nThe cross-checks ran one fixed input set with no edge values. compare.py\nalso scaled its relative tolerance by max(1, |a|, |b|), so with an infinity\ntwo equal infinities failed and an infinity against a finite value passed;\nan infinity now matches only the same infinity, in every tier.\n\nNew cases: case_near_edges (shared HLSL; Slang, DXC SPIR-V and DXIL) for\nfmod with negative operands, step on equal bounds, clamp with reversed\nbounds, frac(-0) and smoothstep with reversed edges; case_exact_inf_edges\n(Slang and DXC SPIR-V only, as DXC compiles DXIL with fast-math flags that\nassume no infinities) for rcp / rsqrt of signed zeros; and case_near_edges\nfor GLSL (mod with negative operands, step on equal bounds, fract(-0); GLSL\nleaves inversesqrt(0) undefined). docs/glsl_interop.md and\ndocs/slang_compat.md list them.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T16:07:33+09:00",
          "tree_id": "ace6c4271d3683a656c56afb52218dfb80ddbd88",
          "url": "https://github.com/capsule-holdings/shader-math/commit/6cc6dd9f38782b8b09afe9ba4b7ce1b3c550bbd3"
        },
        "date": 1792825979815,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.306,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.339,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.765,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.513,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.369,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 11.129,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.405,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.348,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.083,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.182,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.183,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.301,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.636,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.498,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.555,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.622,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.111,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.176,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.578,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.553,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.778,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.307,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.547,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.146,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 0.955,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 2.912,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "8f78b44fbe3699d5417df9c4df91c8a12caf785f",
          "message": "Release 0.5.0 (#87)\n\nBump project(VERSION), version.hpp, the README FetchContent / find_package\nexamples and the package consumer test to 0.5.0. 0.5 fixes compatibility\ngaps found by checking edge values against DXC and glslang: round sends\nhalves to even (#82), min / max ignore a NaN operand as D3D defines them\n(#84), glsl::mix uses GLSL's defining formula (#85). It adds scalar\narguments to the component-wise functions (#83) and the opt-in\n<shader_math/std.hpp> (#81), and checks edge values in the cross-checks\n(#86). round and the NaN handling change results, hence the minor bump.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T16:25:54+09:00",
          "tree_id": "7549fa7cd2e45863df97a7f5b31e50cb3be681a7",
          "url": "https://github.com/capsule-holdings/shader-math/commit/8f78b44fbe3699d5417df9c4df91c8a12caf785f"
        },
        "date": 1792827085108,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.315,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.315,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.929,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.775,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 5.077,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 13.171,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.429,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.571,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 8.309,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.215,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.215,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.361,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.746,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.549,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.115,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.856,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.811,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.856,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 13.535,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.819,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.916,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.476,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.663,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.165,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.132,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.369,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "bb2132003ffba354ec0a96b5dcd0b7fba3e4b66e",
          "message": "chore: wait 14 days before Renovate updates and align labels (#88)\n\nCo-authored-by: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T16:26:42+09:00",
          "tree_id": "2e45eaeb5415712cdcf919188c256eff85daa9b7",
          "url": "https://github.com/capsule-holdings/shader-math/commit/bb2132003ffba354ec0a96b5dcd0b7fba3e4b66e"
        },
        "date": 1792827429162,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.224,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.224,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.865,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.631,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.708,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 11.522,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.386,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.383,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.328,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.19,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.212,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.321,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.661,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.58,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.598,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.62,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.223,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.31,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.954,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.687,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.846,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.957,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.609,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.152,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.04,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.184,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "2a781a8bac65e42af88c1f71b874c9c4920edf71",
          "message": "Fill the HLSL / GLSL gaps found in the flat review (#89)\n\nScalar isnan / isinf (both languages) and isfinite (hlsl); HLSL all / any on\nnumeric vectors, matrices and scalars; select(bool, a, b) with vector\noperands; explicit bool <-> float vector conversions; hlsl::vector<T, N>.\n\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-10-24T17:16:25+09:00",
          "tree_id": "66c2c5b316b429ebf626f70cdd523d4916f44550",
          "url": "https://github.com/capsule-holdings/shader-math/commit/2a781a8bac65e42af88c1f71b874c9c4920edf71"
        },
        "date": 1792830092109,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.193,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.187,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.789,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.538,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.474,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 11.414,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.384,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.37,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.204,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.187,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.187,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.304,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.652,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.624,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.586,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.606,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.164,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.296,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.756,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.579,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.791,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.386,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.554,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.137,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 0.946,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 2.945,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "3bae00e9ab6556c461e891a0c9fad0ad39e26666",
          "message": "Give hlsl and glsl their own vector types (#90)\n\n* Spike: language tag on vector types (hlsl / glsl distinct)\n\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n* Make GLSL .stpq unconditional on glsl vectors; update docs\n\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n* README: compile-time ratios from CI\n\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n---------\n\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-10-24T19:59:09+09:00",
          "tree_id": "b05d0fcf89a1209095e1162b9c481ad939ff09e6",
          "url": "https://github.com/capsule-holdings/shader-math/commit/3bae00e9ab6556c461e891a0c9fad0ad39e26666"
        },
        "date": 1792839887735,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.211,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.229,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.978,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.545,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.414,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 11.505,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.381,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.394,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.278,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.19,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.189,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.365,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.248,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.58,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.539,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.648,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.71,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.16,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.799,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.72,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.796,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.42,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.563,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.133,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.039,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 2.962,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "0c5cc245aa1d5d3d198a315484a92fa7a380f266",
          "message": "Add an HLSL / GLSL conformance corpus measured against DXC and glslang (#91)\n\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-10-24T21:30:47+09:00",
          "tree_id": "c35deab23e42a222476b91a6fecdcfb32ac7aced",
          "url": "https://github.com/capsule-holdings/shader-math/commit/0c5cc245aa1d5d3d198a315484a92fa7a380f266"
        },
        "date": 1792845379304,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.224,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.228,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.757,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.489,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.336,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 11.196,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.41,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.337,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.051,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.182,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.182,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.297,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.17,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.516,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.505,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.65,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.692,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.123,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.54,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.7,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.783,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.245,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.564,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.137,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 0.97,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 2.882,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "25a9357e449eac114368ea17b780488193bdb8e4",
          "message": "ci: use the org-level Blacksmith runner variable for runs-on (#93)\n\nCo-authored-by: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T21:36:36+09:00",
          "tree_id": "2ac0980647ca4906c9f0469b3b813e95d1889546",
          "url": "https://github.com/capsule-holdings/shader-math/commit/25a9357e449eac114368ea17b780488193bdb8e4"
        },
        "date": 1792845734820,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.195,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.2,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.803,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.579,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.61,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 11.904,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.389,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.428,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.419,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.194,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.194,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.317,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.299,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.652,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.632,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.672,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.797,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.321,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.123,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.733,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.815,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.656,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.576,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.135,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 0.986,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.027,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "d509e9242feacdd3e40b514367507b9554eb6715",
          "message": "Fill the gaps the conformance corpus found (#92)\n\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-10-24T21:37:18+09:00",
          "tree_id": "ceb4c8dffe4d61d36a57bb771c09582abe6d5ba0",
          "url": "https://github.com/capsule-holdings/shader-math/commit/d509e9242feacdd3e40b514367507b9554eb6715"
        },
        "date": 1792846171267,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.184,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.199,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.873,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.566,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.57,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 11.791,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.386,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.412,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.469,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.192,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.192,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.312,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.46,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.651,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.608,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.667,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.809,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.283,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.182,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.736,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.819,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.671,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.575,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.135,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.066,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.074,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "a7e4dfa8a1f7ca8eff58c3809d3dd21ac333bd68",
          "message": "ci: build and test in parallel (#94)\n\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-10-25T06:00:00+09:00",
          "tree_id": "8c5cf48375014e926612c158ea1e973a6359c735",
          "url": "https://github.com/capsule-holdings/shader-math/commit/a7e4dfa8a1f7ca8eff58c3809d3dd21ac333bd68"
        },
        "date": 1792875916044,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.543,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.543,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.006,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.554,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 5.306,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 11.296,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.568,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.106,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.138,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.205,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.205,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.41,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 3.538,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 5.435,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 5.454,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.929,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 3.654,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 7.183,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.427,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.086,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.028,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.155,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.717,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.228,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 0.993,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 5.917,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "f066b80792484067f322dc5584f4fcc083ebc958",
          "message": "docs: HLSL / GLSL / shader-math mapping table (#95)\n\n* docs: HLSL / GLSL / shader-math mapping table; more conformance cases\n\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n* docs: what is tolerated, what goes beyond the languages, what depends on the toolchain\n\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n---------\n\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-10-25T07:49:49+09:00",
          "tree_id": "148e8bee7d282a384330390e42d6f8f835612795",
          "url": "https://github.com/capsule-holdings/shader-math/commit/f066b80792484067f322dc5584f4fcc083ebc958"
        },
        "date": 1792882419286,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.252,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.346,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.78,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.553,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.453,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 11.533,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.416,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.38,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.296,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.188,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.188,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.306,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.226,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.601,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.55,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.657,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.743,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.196,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.85,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.716,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.799,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.5,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.573,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.136,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.06,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 2.977,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "074bbfa38cc462f0297b71a3d30673545cdbc697",
          "message": "Extensions under shader_math::ext; language namespaces take their own language only (#96)\n\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-10-25T08:38:42+09:00",
          "tree_id": "82cef50ea7136909ae624d6f41b777f26374234e",
          "url": "https://github.com/capsule-holdings/shader-math/commit/074bbfa38cc462f0297b71a3d30673545cdbc697"
        },
        "date": 1792885327440,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.241,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.279,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.803,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.514,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.357,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 11.288,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.404,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.353,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.123,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.184,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.184,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.309,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.187,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.541,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.533,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.648,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.704,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.14,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.636,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.705,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.787,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.309,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.559,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.133,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.081,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 2.908,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "446ca991a3b6db022de2fd661764a966a503ecdb",
          "message": "Bool lane writes, ++ on components, matrix to vector, mixed half / float constructors, all / any on bool (#97)\n\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-10-25T09:48:40+09:00",
          "tree_id": "79ce1ad83500db22251a11a94d465d8ad8398871",
          "url": "https://github.com/capsule-holdings/shader-math/commit/446ca991a3b6db022de2fd661764a966a503ecdb"
        },
        "date": 1792889538642,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.289,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.33,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.915,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.744,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 5.003,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 13.004,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.424,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.554,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 8.226,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.212,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.212,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.358,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.516,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.906,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.853,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.729,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 3.064,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.716,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 13.365,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.81,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.897,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.436,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.633,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.148,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.078,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.337,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "4a71699c6d425e318b273bb4eeb19a47071d9af0",
          "message": "Release 0.6.0 (#98)\n\n* Bool lane writes, ++ on components, matrix to vector, mixed half / float constructors, all / any on bool\n\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n* Release 0.6.0\n\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n---------\n\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-10-25T09:48:56+09:00",
          "tree_id": "2bed9ccffb44193c823ea9b3c79d79b2d3e2d1b7",
          "url": "https://github.com/capsule-holdings/shader-math/commit/4a71699c6d425e318b273bb4eeb19a47071d9af0"
        },
        "date": 1792889770771,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.337,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.337,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.871,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.255,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.599,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 10.534,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.522,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.003,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 6.526,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.188,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.188,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.369,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 3.308,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 4.89,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 4.903,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.717,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 3.347,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 6.521,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 10.291,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.941,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.89,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.548,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.669,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.209,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 0.869,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 5.425,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "29139614+renovate[bot]@users.noreply.github.com",
            "name": "renovate[bot]",
            "username": "renovate[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "28e5016518c1110f913497c462ed35468860e5ef",
          "message": "Update dependency libsdl-org/SDL to release-3.4.20 (#100)\n\nCo-authored-by: renovate[bot] <29139614+renovate[bot]@users.noreply.github.com>",
          "timestamp": "2026-11-20T19:15:36+09:00",
          "tree_id": "03bc1df437a7b3279f4d9637d633c377d9f9a1b7",
          "url": "https://github.com/capsule-holdings/shader-math/commit/28e5016518c1110f913497c462ed35468860e5ef"
        },
        "date": 1795169961614,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.331,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.366,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.9,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.783,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 5.108,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 12.752,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.427,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.555,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.866,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.206,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.207,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.336,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.445,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.836,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.107,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.767,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 3.177,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.004,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.815,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.774,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.915,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.806,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.609,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.144,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.162,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.261,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "f8c8f90be248fb160d9f10f8796b7d269a58c12d",
          "message": "Declare only the swizzles of a vector's own width (#103)\n\n* Declare only the swizzles of a vector's own width\n\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n* README: compile-time ratios from CI\n\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n---------\n\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-11-23T11:17:17+09:00",
          "tree_id": "ae9148f19f5a43507374140732b3c4404b0387e0",
          "url": "https://github.com/capsule-holdings/shader-math/commit/f8c8f90be248fb160d9f10f8796b7d269a58c12d"
        },
        "date": 1795400414915,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.408,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.408,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.879,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.374,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.604,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 11.108,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.532,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.074,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 6.871,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.202,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.202,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.395,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 3.549,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 5.163,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 5.192,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.896,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 3.599,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 6.866,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.222,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.045,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.958,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.95,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.705,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.22,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 0.912,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 5.711,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "90d9ebe9683486bdac4a8414b6fc09b060b80ad5",
          "message": "ci: configure without FetchContent sub-builds; measure header compile time once (#101)\n\nWith CMake 3.30+ (policy CMP0168 NEW), FetchContent populates the Boost\nConfig / Predef modules in place instead of through a sub-build per\ndependency. The sub-builds were most of the Boost fetch on\nwindows-arm64-msvc, the job that bounds CI: its configure step went from\n34 s to 25 s. Older CMake behaves as before.\n\nThe header compile-time step ran bench/compile_time.py twice (plain and\nMarkdown); it now runs once and tees the Markdown table (linux-x64-gcc\nabout 70 s to 33 s, linux-x64-clang about 70-89 s to 55 s).\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T11:21:23+09:00",
          "tree_id": "28c71dc4344ccc3819f94e5d6cdc2a7fc4f4a563",
          "url": "https://github.com/capsule-holdings/shader-math/commit/90d9ebe9683486bdac4a8414b6fc09b060b80ad5"
        },
        "date": 1795400688182,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.237,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.217,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.798,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.568,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.456,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 11.582,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.388,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.373,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.281,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.194,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.194,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.314,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.274,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.646,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.599,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.667,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.803,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.315,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.144,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.735,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.815,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.63,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.58,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.136,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.056,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.02,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "56a5a20a014024c46c6ebe97b982acad4507830b",
          "message": "b[i] writes on bool vectors; matrices inside constructor lists (#102)\n\nAdd the last two forms both languages accept and shader-math rejected:\n\n- b[1] = true / b[1] = c[0] / b.x = c[1]: a non-const bool vector's b[i]\n  returns a proxy that reads and writes one lane, from a bool or another\n  component (not an int, like bool3(1)). Varargs need bool(b[i]), as\n  with v.x.\n- A matrix inside a constructor list: GLSL vector constructors, where\n  only the last argument may be cut short (vec4(s, m2), column by\n  column), and HLSL matrix constructors with the exact count\n  (float3x3(m22, s, s, s, s, s), row by row). GLSL matrix constructors\n  and HLSL vector constructors reject them in both languages and in\n  shader-math. detail::mat_traits gives a matrix's components in its\n  language's order.\n\nAdds case_exact_index_matrix_args to the GLSL and DXC (SPIR-V / DXIL)\ncross-checks and 10 conformance cases; HLSL 90.6% -> 91.6%, GLSL\n94.5% -> 96.1% on the 558-case corpus (Apple Clang), with no new\nover-acceptance. Updates the mapping table and both READMEs.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T11:21:47+09:00",
          "tree_id": "51807edd900d2527ae363b53c5f9d335a4cee674",
          "url": "https://github.com/capsule-holdings/shader-math/commit/56a5a20a014024c46c6ebe97b982acad4507830b"
        },
        "date": 1795400875511,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.296,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.305,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.965,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.74,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 5.025,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 13.054,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.427,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.568,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 8.303,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.215,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.215,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.374,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.55,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.879,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.849,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.735,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 3.102,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.757,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 13.533,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.824,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.913,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.568,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.643,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.151,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.097,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.4,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "d4bebf790ada0f05f021083ca400e86a769066ac",
          "message": "Let Renovate track Slang and DXC (#104)\n\nSlang and DXC were the only pinned dependencies Renovate did not see.\n\n- Slang: ci.yml pins slang_tag together with the sha256 of the Linux asset. A regex manager with the github-release-attachments datasource bumps the tag and recomputes the digest (a local dry run proposed v2026.21 with the digest GitHub records for that asset).\n- DXC: only dxc_tag is pinned (github-releases manager). CI fetches the release from the API, refuses a release that is not immutable, picks the single asset matching dxc_asset_regex, and checks the download against the asset's recorded digest, on Linux (bash) and Windows (pwsh).\n- Docs that named a verified Slang version point at the ci.yml pins.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T11:57:06+09:00",
          "tree_id": "f8241236f00f1f8637e8c9c3328f2bf342f8a794",
          "url": "https://github.com/capsule-holdings/shader-math/commit/d4bebf790ada0f05f021083ca400e86a769066ac"
        },
        "date": 1795402816106,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.342,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.345,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.884,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.746,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 5.131,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 13.265,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.435,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.594,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 8.447,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.218,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.218,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.354,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.584,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.985,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.93,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.735,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 3.1,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.823,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 13.702,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.831,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.922,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.658,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.649,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.152,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.147,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.436,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "138dbd792862ebf2fe70857badda489f909216b2",
          "message": "MSVC half: compile half code much faster (#105)\n\nMSVC's per-function codegen summary on windows-arm64 showed that almost all of the job's build time went to the half tests: the software binary16 conversion (loops and branches) was force-inlined into every lane of every half operation (to_f32 inlined 1362 times in one TU; test_funcs_half alone took 66 s to compile). The same applies to anyone compiling half code with MSVC.\n\n- binary16::to_f32 / from_f32 are no longer force-inlined.\n- MSVC on ARM64 converts halves with the base AArch64 FCVTL / FCVTN instructions (vcvt_f32_f16 / vcvt_f16_f32, written without reinterprets because MSVC's NEON vectors are untyped), as GCC and Clang already do. The all-bit-pattern conversion test checks the path on the windows-arm64 job.\n\nwindows-arm64-msvc: 156 s -> 78 s (build 112 -> 39 s); windows-x64-msvc: 110 s -> 65 s (build 82 -> 36 s).\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T11:58:04+09:00",
          "tree_id": "4fff51a3c3dec48b3267da19dffd34b224f15902",
          "url": "https://github.com/capsule-holdings/shader-math/commit/138dbd792862ebf2fe70857badda489f909216b2"
        },
        "date": 1795402952322,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.225,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.276,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.907,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.651,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.694,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 11.885,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.401,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.486,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.509,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.194,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.195,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.34,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.317,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.684,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.782,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.705,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.92,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.537,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.214,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.757,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.844,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.672,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.587,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.139,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.102,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.147,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "29139614+renovate[bot]@users.noreply.github.com",
            "name": "renovate[bot]",
            "username": "renovate[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "e419d993779407019e16be04218904257c7c54bb",
          "message": "Update Slang to v2026.21 (#106)\n\nRenovate's first Slang update through the github-release-attachments manager: slang_tag and the sha256 of slang-2026.21-linux-x86_64.tar.gz (GitHub's recorded digest for that asset). The Slang interop job passes on the new release.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T12:15:13+09:00",
          "tree_id": "12befb29c314576eaccd6ef8066bf521e19352f5",
          "url": "https://github.com/capsule-holdings/shader-math/commit/e419d993779407019e16be04218904257c7c54bb"
        },
        "date": 1795403842446,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.348,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.353,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.997,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.789,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 5.17,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 13.382,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.438,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.603,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 8.498,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.22,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.22,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.383,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.603,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.995,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.958,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.762,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 3.173,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.886,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 13.817,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.837,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.929,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.761,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.657,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.154,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.275,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.458,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "9d61dbe32861765311213489f7792d037cfcf6b3",
          "message": "Integer SIMD backend for int / uint vectors (#107)\n\ndocs/design/int_vectors.md is the design of 32-bit integer vectors (mixed operands follow each language's conversions, after a strict first version; results the shading languages leave undefined are the same on every backend; 32-bit vectors only for now). This is its first step, the register-level backend, with no public types yet.\n\n- ireg with iops (int32) / uops (uint32) on SSE2, NEON and the scalar backend, checked against a new SimdIntOps contract. SSE2 emulates the 32-bit multiply, unsigned compare / min / max and uint <-> float, and uses the SSE4.1 forms when available; division and SSE2's per-lane shifts go one lane at a time.\n- detail/int_lane.hpp defines the results: x / 0 and x % 0 give all bits set, INT_MIN / -1 wraps, shift counts are taken modulo 32, float -> int truncates with NaN -> 0 and saturation.\n- tests/test_int_ops.cpp checks every op on all pairs of 23 edge values against a 64-bit reference, and the float conversions on NaN, infinities and range edges.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T12:15:17+09:00",
          "tree_id": "efdfd8a29fdda7119ffdea92e10b9146cf05a671",
          "url": "https://github.com/capsule-holdings/shader-math/commit/9d61dbe32861765311213489f7792d037cfcf6b3"
        },
        "date": 1795404000490,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.239,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.213,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.821,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.531,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.452,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 11.558,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.394,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.37,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.19,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.19,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.317,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.254,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.612,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.555,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.656,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.747,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.249,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.271,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.747,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.825,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.76,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.581,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.136,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.076,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.125,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "39847843a470729f843ac916038144346841afdd",
          "message": "Check that README.ja.md follows README.md, and relative links in docs (#109)\n\nA docs workflow runs .github/scripts/check_docs.py on changes to Markdown, docs/ or the check itself (the changes ci.yml skips), so docs-only pull requests get a check:\n\n- README.ja.md must keep README.md's sequence of headings, code blocks and table rows, with the same code apart from comments and <placeholders>; prose is not compared.\n- Every relative link in a tracked Markdown file must resolve.\n\nAGENTS.md and the ci.yml header mention it.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T12:30:27+09:00",
          "tree_id": "75c8d243958221240b9d628e8b04f366f5b46949",
          "url": "https://github.com/capsule-holdings/shader-math/commit/39847843a470729f843ac916038144346841afdd"
        },
        "date": 1795404742396,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.187,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.206,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.927,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.579,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.559,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 11.816,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.387,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.417,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.499,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.194,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.193,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.349,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.3,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.652,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.617,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.688,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.804,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.331,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.055,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.751,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.837,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.636,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.593,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.145,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.067,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.099,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "3d8a5e6d868836f729beee599f67604f2dde7987",
          "message": "int / uint vectors with strict operators (#110)\n\nStep 2 of docs/design/int_vectors.md, on the integer backend from #107.\n\n- Types: hlsl int2-4 / uint2-4 / vector<int, N> / uint / dword, glsl ivec2-4 / uvec2-4 / uint.\n- Construction as for float vectors. Arguments convert; float -> int truncates, NaN gives 0 and out-of-range values saturate (never a UB static_cast). Conversions between element types, languages and bool stay explicit.\n- Operators: + - * / % (wrapping, with the backend's defined results for x / 0 and INT_MIN / -1), & | ^ ~, << >> (vector or scalar count modulo 32), compound forms, comparisons, HLSL ! and scalar << vector.\n- Functions: abs, sign (int), min, max, clamp, select / mix(bvec), HLSL dot / mul(v, v) / all / any, the bit casts of both languages, GLSL frexp / ldexp with int exponents.\n- The floating-point functions reject integer vectors in their constraints; scalar calls exist only where the vector form takes the lane type. std.hpp keeps integers as integers.\n- 95 int / uint conformance cases (expected.tsv refreshed with DXC / glslang): 82.0% (HLSL) / 88.9% (GLSL), the rest being the mixed operands and implicit conversions of step 4. GLSL float / half cases 96.1% -> 96.9%.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T12:54:11+09:00",
          "tree_id": "0862ab1e67ad526781c33a19bf7bcd810daf21bf",
          "url": "https://github.com/capsule-holdings/shader-math/commit/3d8a5e6d868836f729beee599f67604f2dde7987"
        },
        "date": 1795406241317,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.655,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.329,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.062,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.731,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.708,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 12.011,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.402,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.44,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.593,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.2,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.2,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.374,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.389,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.747,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.676,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.691,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.881,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.386,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.348,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.748,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.83,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.799,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.598,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.136,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.079,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.142,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "524f444deae77c11cbf7af015bc51130f38120d6",
          "message": "Cross-check int / uint vectors against Slang, DXC and glslang (#111)\n\nStep 3 of docs/design/int_vectors.md.\n\n- Five integer cases in the shared HLSL list (Slang CPU, DXC -> SPIR-V on lavapipe, DXC -> DXIL on WARP) and in the GLSL list (glslang on lavapipe): arithmetic, wrapping uint arithmetic, bitwise operators and shifts, comparisons and the integer functions, conversions to and from float and bit casts (GLSL also frexp / ldexp with int exponents).\n- sign on int vectors is checked against DXC only: Slang's CPU prelude has no I32_sign.\n- compare.py gains a bits_ tier: integer results travel as asfloat / intBitsToFloat and must match bit for bit, NaN patterns included.\n- The cases avoid what the languages leave undefined (division by zero, signed overflow, shifts by 32 or more, GLSL % of negative operands).\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T13:01:52+09:00",
          "tree_id": "ea2f7d0daa798d2355e08f287c437fc637499a23",
          "url": "https://github.com/capsule-holdings/shader-math/commit/524f444deae77c11cbf7af015bc51130f38120d6"
        },
        "date": 1795406636990,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.215,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.206,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.802,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.581,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.46,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 11.536,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.382,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.391,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.315,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.188,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.188,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.307,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.232,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.592,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.619,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.646,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.731,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.276,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.846,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.718,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.796,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.474,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.595,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.139,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.015,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 2.985,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "e80e88204b012119a2c884f898e1adf4c196236c",
          "message": "int / uint vectors: each language's implicit conversions and mixed operands (#112)\n\nStep 4 of docs/design/int_vectors.md.\n\n- Implicit conversions within a language: HLSL between int, uint and float either way; GLSL only int -> uint and int / uint -> float. half, bool and the other language stay explicit. Two constrained constructors carry the rule (a conditional explicit crashed Apple Clang 21 in alias-template deduction of vector r = a4).\n- Mixed operands in both languages compute in float when one side is float, else in uint for int with uint (+ - * /, & | ^ %, HLSL comparisons and float %); an int vector with a floating-point scalar computes in float. Compound assignment keeps the left type through the implicit conversion back: HLSL int3 += float3 truncates the float sum, GLSL ivec3 += vec3 does not compile.\n- HLSL's floating-point functions take int / uint vectors as float (sqrt(int3) is a float3).\n- Conformance: int / uint cases 82.0% -> 98.0% (HLSL), 88.9% -> 100% (GLSL); the remaining one is HLSL's implicit bool -> int, kept explicit like bool -> float.\n- Interop: a mixed case in the shared HLSL / GLSL lists, and a DXC-only int4 += float4 case (Slang converts the right operand to int first; noted in docs/slang_compat.md).\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T13:20:42+09:00",
          "tree_id": "ca2f8d322d4bc42ed8677cc841b4b17208d7bc56",
          "url": "https://github.com/capsule-holdings/shader-math/commit/e80e88204b012119a2c884f898e1adf4c196236c"
        },
        "date": 1795407771543,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.234,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.236,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.999,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.627,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.751,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 12.325,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.402,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.476,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.795,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.201,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.201,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.374,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.382,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.757,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.71,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.692,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.908,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.471,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.679,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.767,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.85,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.993,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.599,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.14,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.022,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.185,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "00b19ad752406ce4662870e41f25dead7495c534",
          "message": "int / uint vectors: bit-manipulation functions (#113)\n\nStep 5 (the last) of docs/design/int_vectors.md.\n\n- HLSL countbits / firstbithigh / firstbitlow / reversebits on int / uint vectors and scalars, uint results; a float argument converts to uint, as DXC accepts.\n- GLSL bitCount / findMSB / findLSB, bitfieldReverse, bitfieldExtract / bitfieldInsert (int offset and bits), uaddCarry / usubBorrow / umulExtended (uint), imulExtended (int); vectors and scalars.\n- On int, firstbithigh / findMSB give the highest bit that differs from the sign bit; -1 (0xFFFFFFFF in HLSL) where there is none. A bitfield outside the 32 bits (undefined in GLSL) ends at bit 31; negative offsets and counts count as 0.\n- The helpers live in detail, so each language namespace gains only its own names.\n- 27 corpus cases agree with DXC / glslang (int: HLSL 98.4%, GLSL 100%); the bit cases match Slang, DXC (SPIR-V and DXIL) and glslang bit for bit.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T13:38:15+09:00",
          "tree_id": "33d6d3fa8448c9491e47846a34acbe95a09645a3",
          "url": "https://github.com/capsule-holdings/shader-math/commit/00b19ad752406ce4662870e41f25dead7495c534"
        },
        "date": 1795408811367,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.217,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.261,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.615,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.767,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 12.178,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.401,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.449,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.725,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.233,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.235,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.448,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.37,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.756,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.687,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.69,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.921,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.474,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.709,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.767,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.882,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.849,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.619,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.139,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.057,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.131,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "53b02d65209c657f058efe645c3892f8e67c908c",
          "message": "Release 0.7.0 (#114)\n\nVersion 0.7.0 in project(VERSION) and include/shader_math/version.hpp; README / README.ja FetchContent and find_package examples for 0.7, a \"Migrating from 0.6\" section (0.7 only adds; the new names can collide with your own declarations under using namespace), and the package test's find_package(shader_math 0.7).\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T13:43:43+09:00",
          "tree_id": "3e7229022c7d0f818b87b9ecdec7dd7dcb3c7a75",
          "url": "https://github.com/capsule-holdings/shader-math/commit/53b02d65209c657f058efe645c3892f8e67c908c"
        },
        "date": 1795409137987,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.341,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.415,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.941,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.82,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 5.232,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 13.248,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.424,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.564,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 8.194,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.214,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.215,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.346,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.504,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.033,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.104,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.788,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 3.265,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 5.014,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 13.743,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.84,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.942,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.571,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.679,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.159,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.156,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.539,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "56e2fb628ca3c5602cd0a09d5d079ed12f5d8a80",
          "message": "Packing functions: GLSL pack / unpack, HLSL f32tof16 / f16tof32 (#115)\n\n- GLSL packHalf2x16 / unpackHalf2x16 and packUnorm2x16 / packSnorm2x16 / packUnorm4x8 / packSnorm4x8 with their unpack forms; HLSL f32tof16 / f16tof32 on vectors and scalars.\n- The binary16 <-> float conversion moves from MSVC's software half type to detail/half_bits.hpp, available on every compiler.\n- Rounding to nearest even (GLSL leaves ties to the implementation); NaN packs as 0 in the unorm / snorm forms.\n- 23 corpus cases agree with DXC / glslang; values match Slang, DXC and glslang. lavapipe (Mesa 25.2.8) does not mask negative packSnorm4x8 components other than the last to 8 bits; the shared case avoids it and docs/glsl_interop.md records it.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T14:11:51+09:00",
          "tree_id": "9ee617c4a660115dc5f684c3d0d9e7f3efc14ff1",
          "url": "https://github.com/capsule-holdings/shader-math/commit/56e2fb628ca3c5602cd0a09d5d079ed12f5d8a80"
        },
        "date": 1795410828455,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.193,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.238,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.801,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.571,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.569,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 11.666,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.401,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.471,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.392,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.19,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.191,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.31,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.272,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.61,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.572,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.657,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.761,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.267,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.957,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.758,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.831,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.754,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.595,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.139,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.019,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.139,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "1317aeee5b65d1385714a0b39fdb3b87327fcab8",
          "message": "HLSL int / uint matrices (#116)\n\n- hlsl int2x2-int4x4 and uint2x2-uint4x4: component-wise operators (with %, bitwise operators and shifts), mul (wrapping multiply-add), transpose, comparisons, abs / sign / min / max / clamp, and the implicit conversions and mixed operands of the integer vectors.\n- The component-wise intrinsics on matrices exist only where the row function does and take the row result's element type (sqrt(int3x3) is a float3x3); determinant converts int to float; ext::inverse rejects int.\n- Matrices of every element type compare with a scalar (m > 1.0 is a bool3x3).\n- GLSL has no integer matrices and gains no names.\n- 16 corpus cases agree with DXC (HLSL 93.3% over 709 cases); the int matrix case matches Slang and DXC bit for bit.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T14:17:04+09:00",
          "tree_id": "964291cca9ffcbc2e8bdf049e3f062b629822190",
          "url": "https://github.com/capsule-holdings/shader-math/commit/1317aeee5b65d1385714a0b39fdb3b87327fcab8"
        },
        "date": 1795411142086,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.244,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.284,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.894,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.706,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.787,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 12.327,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.405,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.488,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.738,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.196,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.196,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.323,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.304,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.7,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.745,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.691,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.939,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.589,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.611,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.759,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.847,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.582,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.616,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.149,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.112,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.07,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "a299632e266339543e80132f9868a52436680a48",
          "message": "16- and 64-bit integer vectors (#117)\n\n- HLSL int16_t2-uint16_t4 / int64_t2-uint64_t4 and GLSL i16vec2-u16vec4 / i64vec2-u64vec4, with the scalar aliases.\n- Lane backends on every ISA: 16-bit lanes in 8 bytes computed by the 32-bit int ops and wrapped back; 64-bit lanes one at a time. Defined results at each width (x / 0, MIN / -1, shift counts modulo 16 / 64, saturating float -> int).\n- Implicit conversions and mixed operands across widths per language, as DXC and glslang give them: HLSL the wider type, unsigned when either is; GLSL converts one side implicitly.\n- Bit functions, bit casts and packing stay 32-bit; mixing with half stays explicit.\n- 35 corpus cases (HLSL 89.5%, GLSL 87.5%, the misses being those limits and GLSL's int-literal promotion); values match Slang, DXC (SPIR-V / DXIL) and glslang, with the 16-bit kernels' runners now enabling shaderInt16 / shaderInt64 / Int64ShaderOps.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T14:37:35+09:00",
          "tree_id": "8e4a21b924bd6284e9f8864e14e64e211c828068",
          "url": "https://github.com/capsule-holdings/shader-math/commit/a299632e266339543e80132f9868a52436680a48"
        },
        "date": 1795412378515,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.239,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.237,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.047,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.636,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.587,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 11.704,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.391,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.404,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.426,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.193,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.193,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.372,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.289,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.653,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.591,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.687,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.809,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.284,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.065,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.732,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.817,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.615,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.919,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.179,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.169,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.053,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "3eea9bfb2a735790891246e753a1cd6ece4bb6ba",
          "message": "Release 0.8.0 (#118)\n\nVersion 0.8.0 in project(VERSION) and include/shader_math/version.hpp; README / README.ja FetchContent and find_package examples for 0.8, a \"Migrating from 0.7\" section (0.8 only adds; the new names can collide with your own declarations under using namespace), and the package test's find_package(shader_math 0.8).\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T14:40:34+09:00",
          "tree_id": "94207bda872925ed430019819775e1e6dea8ccc2",
          "url": "https://github.com/capsule-holdings/shader-math/commit/3eea9bfb2a735790891246e753a1cd6ece4bb6ba"
        },
        "date": 1795412561382,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.673,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.224,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.854,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.628,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.72,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 12.279,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.692,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.477,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.727,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.199,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.199,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.337,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.398,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.743,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.651,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.691,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.859,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.46,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.536,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.757,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.847,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.966,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.609,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.145,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.131,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.17,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "232f556de5a9118e54d383616532353a154459af",
          "message": "Bit functions, 16-bit casts and packing at 16 and 64 bits (#120)\n\nHLSL: countbits / firstbithigh / firstbitlow / reversebits on 16- and 64-bit\nintegers, counted at the lane's width (DXIL's Countbits / FirstbitSHi on i16\n/ i64); reversebits keeps the integer type and float / half arguments\nconvert to int, as in DXC; asint16 / asuint16 / asfloat16.\n\nGLSL: bitCount / findMSB / findLSB on 16- and 64-bit integers (a signed\nresult of the same width); bitfieldExtract / Insert / Reverse take 16-bit\nlanes as int; the 32-bit bit casts convert their argument implicitly;\nfloat16BitsToInt16 / float16BitsToUint16 / int16BitsToFloat16 /\nuint16BitsToFloat16; packInt2x16 / packUint2x16 / packInt4x16 /\npackUint4x16 / packInt2x32 / packUint2x32 / packFloat2x16 and their unpack*.\n\nConformance cases, unit tests and interop cases (Slang, DXC SPIR-V, DXIL on\nWARP, glslang on lavapipe) cover them. glslang's invalid SPIR-V for the\n16- / 64-bit counts and Slang's 32-bit countbits on int16_t are documented.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T15:47:09+09:00",
          "tree_id": "a9e35696060cb22bce36ac26830d9d06d632c183",
          "url": "https://github.com/capsule-holdings/shader-math/commit/232f556de5a9118e54d383616532353a154459af"
        },
        "date": 1795416558735,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.407,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.408,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.899,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.379,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.613,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 11.085,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.531,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.055,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 6.864,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.199,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.199,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.388,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 3.479,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 5.153,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 5.154,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.754,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 3.523,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 6.866,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 10.83,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.001,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.938,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.977,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.825,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.239,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 0.922,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 5.715,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "206156bd888d21adf986ba9790a49e1e515a40d0",
          "message": "Integer scalars take their language's type (#121)\n\nAn integer scalar next to an integer vector computes in the common type the\nlanguage gives the two: GLSL types every integer (i16vec3 * 2 is an ivec3,\nivec3 * 2u a uvec3, i16vec3 *= 2 does not compile); HLSL types 2u and\ncomponents (int3 * 2u is a uint3, compared and shifted as uint) while an\nunsuffixed literal takes the vector's type. Shifts keep the left type.\n\nCovers + - * / % & | ^, their compound forms and HLSL's vector-scalar\ncomparisons, with conformance cases, unit tests and interop cases (Slang,\nDXC, glslang on lavapipe).\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T15:56:36+09:00",
          "tree_id": "a9d2358c071d3a763719b19b9451822680c97c43",
          "url": "https://github.com/capsule-holdings/shader-math/commit/206156bd888d21adf986ba9790a49e1e515a40d0"
        },
        "date": 1795417119318,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.186,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.185,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.024,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.534,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.517,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 11.574,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.389,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.383,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.319,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.189,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.189,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.375,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.244,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.597,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.554,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.654,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.732,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.195,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.901,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.727,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.807,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.558,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.579,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.139,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.081,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.03,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "a7d490873b757f60757b2feb1dba1de7e240399d",
          "message": "Integer scalars in functions and HLSL integer matrices take their language's type (#122)\n\nmin / max / clamp, HLSL select and mul, and HLSL's integer matrix operators\nand functions with an integer scalar compute in the common type, as the\nvector operators do since #121: GLSL min(i16vec3, 2) is an ivec3 and\nclamp(ivec3, 0, 5u) a uvec3; HLSL min(int3, 2u) is a uint3 and\nint3x3 * 2u a uint3x3 (shifts keep the left type). Compound assignment on\ninteger matrices converts back.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T17:56:37+09:00",
          "tree_id": "d6277ebd2b0bf955f69c7cdc7b3dc67788478a76",
          "url": "https://github.com/capsule-holdings/shader-math/commit/a7d490873b757f60757b2feb1dba1de7e240399d"
        },
        "date": 1795424545303,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.339,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.34,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.084,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.784,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 5.121,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 13.259,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.436,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.598,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 8.466,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.218,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.215,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.402,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.58,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.996,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.975,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.752,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 3.16,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.881,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 13.717,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.835,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.926,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.7,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.653,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.154,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.212,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.459,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "9dc3b175c8649629dea2953006fe462ff4603220",
          "message": "hlsl::matrix takes HLSL's template arguments, matrix<T, R, C> (#123)\n\nmatrix<float, 3, 3> is a float3x3, matrix<int, 3, 3> an int3x3, and\nmatrix<> (or bare matrix) a float4x4, as in HLSL. The struct keeps its name;\nits template head becomes <class T = float, int R = 4, int C = 4> and the\nlibrary's own uses swap their arguments. Code naming hlsl::matrix<R, C, T>\nexplicitly swaps them (README: Migrating from 0.7).\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T18:21:09+09:00",
          "tree_id": "1c0e0f30c385f41768ff4678ad10c5236042984a",
          "url": "https://github.com/capsule-holdings/shader-math/commit/9dc3b175c8649629dea2953006fe462ff4603220"
        },
        "date": 1795426172125,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.241,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.239,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.043,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.641,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.721,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 12.258,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.402,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.478,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.721,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.198,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.2,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.384,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.375,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.749,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.73,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.7,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.92,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.481,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.659,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.768,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.847,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.961,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.613,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.146,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.046,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.177,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "412dd2e34a53e8aca0ead3a93dc16a099e0a39ea",
          "message": "HLSL one-component vectors: float1, int1, ... (vector<T, 1>) (#124)\n\nfvec<1, T, Lg> is a scalar spelled as a vector: it converts to and from its\nelement implicitly, takes part in operations as a one-component swizzle\ndoes (float1 + float3 is a float3, sqrt(f1) takes it as a float), and reads\nthrough .x / .r, .xx to .xxxx and [0]; compound assignment, ++ / -- and\nHLSL's floating-point % are members. hlsl gains float1, half1, int1, uint1,\nbool1 and the 16- / 64-bit ones.\n\nThe scalar operand rules take a scalar by its value type, so one component\nof a vector or matrix mixes as a number does (int3 * v.x is a float3,\nuint3 + i.x a uint3, m._m00 * v).\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T18:52:08+09:00",
          "tree_id": "07b91f53db2b2a6b659f550652a543bb9c2b879a",
          "url": "https://github.com/capsule-holdings/shader-math/commit/412dd2e34a53e8aca0ead3a93dc16a099e0a39ea"
        },
        "date": 1795427913056,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.274,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.345,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.903,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.709,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.944,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 12.014,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.399,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.458,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.46,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.206,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.207,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.357,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.465,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.779,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.97,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.781,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 3.103,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.748,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.73,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.755,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.887,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.546,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.636,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.165,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.114,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.179,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "a1b9aae40d6cfbea6fbc1f4c56759f6651b36cd8",
          "message": "Add HLSL 1-dimension matrices (float1x3, float3x1, float1x1) (#125)\n\n* Add HLSL 1-dimension matrices and matrix<bool, R, C>\n\nExtend hlsl::matrix<T, R, C> to dimensions 1..4 (1x1..1x4, 2x1..4x1)\nfor float, half, int, uint, and bool, unifying boolRxC as a partial\nspecialization of hlsl::matrix<bool, R, C>.\n\n- Support 1-row and 1-column matrices in constructors, shrink casts,\n  element-type conversions, element accessors (_mRC / _RC and opt-in\n  multi-element swizzles), and implicit conversions to/from matching\n  vectors (and scalars for 1x1).\n- Reuse vector rules for 1-column rows across all component-wise\n  operators, promotions, comparisons, and intrinsics, and handle all\n  1..4 shapes in mul, transpose, determinant, and ext::inverse.\n- Support HLSL binary operators and comparisons between a matrix and a\n  vector of the same component count (result takes the left operand's\n  type).\n- Add unit tests, 38 HLSL conformance cases (expected.tsv refreshed),\n  and DXC SPIR-V / DXIL interop cases.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n* Avoid eager invalid template instantiations in matrix conversions on MSVC\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n* Avoid DXC DXIL lowering crash on scalar binary op with float(float1x1)\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n* Guard constrained matrix conversion bodies with if constexpr for Clang 14\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n---------\n\nCo-authored-by: Claude Opus 5.5 <noreply@anthropic.com>\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-11-23T20:22:11+09:00",
          "tree_id": "5618bd6566b82f3eef55ce9df5be7759655829a4",
          "url": "https://github.com/capsule-holdings/shader-math/commit/a1b9aae40d6cfbea6fbc1f4c56759f6651b36cd8"
        },
        "date": 1795434899503,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.75,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.982,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.171,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.023,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 5.723,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 13.126,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.774,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.62,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 8.082,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.241,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.252,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.467,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 3.902,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 4.336,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.095,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.756,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 3.266,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.594,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 13.821,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.835,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.939,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.397,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.67,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.168,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.27,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.456,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "2a988ffad04e51f86831e20261b8930c3a87ec44",
          "message": "Optimize Linux CI apt-get and add conformance regression gate (#126)\n\nOptimize Linux CI apt-get dependency installation (IPv4, 30s timeouts, 3 retries, --no-install-recommends, per-job compiler selection, and skipping apt-get update when packages are already installed) and add a conformance regression gate to linux-x64-gcc via tests/conformance/run.py --check and tests/conformance/known_mismatches.txt.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T21:07:32+09:00",
          "tree_id": "01a4dde28a9f06018eb4ac054a6b1677f2a2484f",
          "url": "https://github.com/capsule-holdings/shader-math/commit/2a988ffad04e51f86831e20261b8930c3a87ec44"
        },
        "date": 1795435875393,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.304,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.25,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.105,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.817,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 5.154,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 13.019,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.782,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.557,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 8.264,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.216,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.217,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.404,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.551,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.158,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.754,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.737,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.911,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.878,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 13.82,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.829,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.943,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.409,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.667,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.172,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.259,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.489,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "4ee9a03a8116ff29c8b161bb95d707255c76e84f",
          "message": "Let Renovate automerge its PRs once CI passes (#130)\n\nRenovate PRs were merged by hand. Match the other capsule-holdings repositories:\nRenovate merges with a merge commit after all checks pass.\n\nCo-authored-by: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-27T21:50:55+09:00",
          "tree_id": "f4a8cab89c15546084a572e78a4c9756a80272ce",
          "url": "https://github.com/capsule-holdings/shader-math/commit/4ee9a03a8116ff29c8b161bb95d707255c76e84f"
        },
        "date": 1795784047644,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.213,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.286,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.804,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.58,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.602,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 11.979,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.395,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.432,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.532,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.194,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.194,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.316,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.302,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.664,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.618,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.677,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.824,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.336,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.22,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.742,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.825,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.715,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.59,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.141,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.007,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.068,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "29139614+renovate[bot]@users.noreply.github.com",
            "name": "renovate[bot]",
            "username": "renovate[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "712f13ad2f4c59a85ff70e37ec1dd5b133352b5b",
          "message": "Merge pull request #129 from capsule-holdings/renovate/shader-slang-slang-2026.x\n\nUpdate dependency shader-slang/slang to v2026.22",
          "timestamp": "2026-11-27T12:56:58Z",
          "tree_id": "b84d42129135b93f1852e05d68e90b9e8c43f1b2",
          "url": "https://github.com/capsule-holdings/shader-math/commit/712f13ad2f4c59a85ff70e37ec1dd5b133352b5b"
        },
        "date": 1795784421307,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.273,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.274,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.85,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.654,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.822,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 12.534,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.406,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.486,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.866,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.203,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.202,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.329,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.427,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.805,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.786,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.707,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.994,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.58,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.926,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.802,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.884,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.171,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.612,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.148,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.081,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.221,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "385074ee510fa1f354393662dd5c7db683e7a1b6",
          "message": "Add ci_succeeded as the single required check (#131)\n\nPull requests now always run ci.yml so the check is always reported; a changes\njob skips the builds when only Markdown or docs/ changed.\n\nCo-authored-by: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-27T22:01:33+09:00",
          "tree_id": "ef719c2fa1610ba55ec4f5be101b8899fc75001b",
          "url": "https://github.com/capsule-holdings/shader-math/commit/385074ee510fa1f354393662dd5c7db683e7a1b6"
        },
        "date": 1795784722145,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.21,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.216,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.8,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.571,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.59,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 11.966,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.394,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.433,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.581,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.195,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.195,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.318,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.392,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.664,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.655,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.678,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.823,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.343,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.288,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.745,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.831,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.819,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.585,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.137,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.084,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.079,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "027b25b63de89631395f0171d16b5b40cb2284d7",
          "message": "Do not automerge replacements and vulnerability fixes (#132)\n\nBoth skip minimumReleaseAge, so automerge would pull in a different package or\na just-published version without anyone looking at it.\n\nCo-authored-by: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-27T22:10:51+09:00",
          "tree_id": "f7b28112ee8fb1d8f653b5604192ad02dd566550",
          "url": "https://github.com/capsule-holdings/shader-math/commit/027b25b63de89631395f0171d16b5b40cb2284d7"
        },
        "date": 1795785319129,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.206,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.239,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.82,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.616,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.658,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 11.976,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.393,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.433,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.572,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.197,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.197,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.321,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.332,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.724,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.666,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.683,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.869,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.442,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.38,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.787,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.873,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.761,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.581,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.136,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 0.992,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.095,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "29139614+renovate[bot]@users.noreply.github.com",
            "name": "renovate[bot]",
            "username": "renovate[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "02b305342f8d71c3b74cdfcb85e91de9ee2f01bc",
          "message": "Update dependency shader-slang/slang to v2026.23 (#133)\n\nCo-authored-by: renovate[bot] <29139614+renovate[bot]@users.noreply.github.com>",
          "timestamp": "2026-11-29T07:00:02+09:00",
          "tree_id": "bc42e1a368abbe4f398e7e933382b599454092d8",
          "url": "https://github.com/capsule-holdings/shader-math/commit/02b305342f8d71c3b74cdfcb85e91de9ee2f01bc"
        },
        "date": 1795903394170,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.243,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.273,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.759,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.49,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.341,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 11.145,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.41,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.338,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.065,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.182,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.182,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.297,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.167,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.507,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.503,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.642,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.678,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.107,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.57,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.701,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.785,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.253,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.136,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.036,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 2.897,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "257651848+tf-github-apply[bot]@users.noreply.github.com",
            "name": "tf-github-apply[bot]",
            "username": "tf-github-apply[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "67e17f65d6740053a186c944534218f01c4e708f",
          "message": "chore: .github/workflows/claude-review.yml を capsule-holdings/tf-github から配布",
          "timestamp": "2026-12-05T07:44:32Z",
          "tree_id": "1567c1f0a26cadc8fff64d769c745446863d2243",
          "url": "https://github.com/capsule-holdings/shader-math/commit/67e17f65d6740053a186c944534218f01c4e708f"
        },
        "date": 1796456872006,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.236,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.24,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.826,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.621,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.741,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 12.284,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.402,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.472,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.774,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.201,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.201,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.327,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.38,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.751,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.696,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.69,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.912,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.459,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.667,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.768,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.851,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.99,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.6,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.14,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.11,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.161,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "257651848+tf-github-apply[bot]@users.noreply.github.com",
            "name": "tf-github-apply[bot]",
            "username": "tf-github-apply[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "a844a73a857a93a9a37ac14d617bc5c7bb2011fc",
          "message": "chore: .github/workflows/claude-review.yml を capsule-holdings/tf-github から配布",
          "timestamp": "2026-12-05T10:51:09Z",
          "tree_id": "5353cee13d756ca203f3286daebfa7a1674ae1d7",
          "url": "https://github.com/capsule-holdings/shader-math/commit/a844a73a857a93a9a37ac14d617bc5c7bb2011fc"
        },
        "date": 1796468192264,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.459,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.641,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.06,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.106,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 6.109,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 13.23,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.433,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.609,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.649,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.196,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.196,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.321,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.692,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 3.234,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 3.697,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.034,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.121,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 6.282,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 15.776,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.955,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 1.165,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.045,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.689,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.196,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.439,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.921,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "257651848+tf-github-apply[bot]@users.noreply.github.com",
            "name": "tf-github-apply[bot]",
            "username": "tf-github-apply[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "7662e7d910e3463333c993fda27ad25de9422292",
          "message": "chore: .github/workflows/claude-review.yml を capsule-holdings/tf-github から配布",
          "timestamp": "2026-12-05T11:47:35Z",
          "tree_id": "edb798b1df30e29eca858a28565783608bb62a88",
          "url": "https://github.com/capsule-holdings/shader-math/commit/7662e7d910e3463333c993fda27ad25de9422292"
        },
        "date": 1796471460494,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.326,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.327,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.771,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.528,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.392,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 11.397,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.402,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.373,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.219,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.186,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.186,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.303,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.22,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.543,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.527,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.657,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.712,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.157,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 11.715,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.71,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.79,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.306,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.569,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.144,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.059,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 2.964,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "257651848+tf-github-apply[bot]@users.noreply.github.com",
            "name": "tf-github-apply[bot]",
            "username": "tf-github-apply[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "cd1a5c921c8a754e0e95e6ae0c4d6648e34639fe",
          "message": "chore: .github/workflows/claude-review.yml を capsule-holdings/tf-github から配布",
          "timestamp": "2026-12-05T23:38:27Z",
          "tree_id": "ba8b54c5984e0325d69cbd755aefa4448bd032ad",
          "url": "https://github.com/capsule-holdings/shader-math/commit/cd1a5c921c8a754e0e95e6ae0c4d6648e34639fe"
        },
        "date": 1796514096015,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.225,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.226,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.864,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.609,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.713,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 12.241,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.399,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.465,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.75,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.2,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.2,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.337,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.374,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.735,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.703,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.693,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.892,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.441,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.607,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.764,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.849,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.946,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.608,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.145,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.038,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.145,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "257651848+tf-github-apply[bot]@users.noreply.github.com",
            "name": "tf-github-apply[bot]",
            "username": "tf-github-apply[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "aeba86c428cb03ee438e7d5948596f053016820a",
          "message": "chore: .github/workflows/claude-review.yml を capsule-holdings/tf-github から配布",
          "timestamp": "2026-12-07T00:30:51Z",
          "tree_id": "5ad1fea196f6e8298e04be646770590abdf4c9d8",
          "url": "https://github.com/capsule-holdings/shader-math/commit/aeba86c428cb03ee438e7d5948596f053016820a"
        },
        "date": 1796603658525,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.287,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.32,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.946,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.706,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.98,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 12.828,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.415,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.527,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 8.149,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.209,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.208,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.352,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.496,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.933,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.972,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.757,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 3.122,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.844,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 13.234,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.799,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.915,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.146,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.631,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.164,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.252,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.34,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "29139614+renovate[bot]@users.noreply.github.com",
            "name": "renovate[bot]",
            "username": "renovate[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "e26b423222b467c554fa80369dc411ca745f890f",
          "message": "Merge pull request #134 from capsule-holdings/renovate/boost-headers\n\nUpdate boost headers to boost-1.93.0",
          "timestamp": "2026-12-12T02:52:54Z",
          "tree_id": "4c7f18165ea5eae7e29012069148c0b42b2e4d41",
          "url": "https://github.com/capsule-holdings/shader-math/commit/e26b423222b467c554fa80369dc411ca745f890f"
        },
        "date": 1797044166714,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.245,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.274,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.886,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.58,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.591,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 11.817,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.409,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.416,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.477,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.193,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.193,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.337,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.292,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.661,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.619,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.682,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.825,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.334,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.167,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.736,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.825,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.638,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.595,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.145,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.023,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.038,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "257651848+tf-github-apply[bot]@users.noreply.github.com",
            "name": "tf-github-apply[bot]",
            "username": "tf-github-apply[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "6dd9f224df72a42396e9b81840edf893e95b44fc",
          "message": "chore: .github/workflows/claude-review.yml を capsule-holdings/tf-github から配布",
          "timestamp": "2026-12-13T02:56:55Z",
          "tree_id": "44686e8f1954b91e4fb8eaf916e4f9f953b6bef9",
          "url": "https://github.com/capsule-holdings/shader-math/commit/6dd9f224df72a42396e9b81840edf893e95b44fc"
        },
        "date": 1797130822365,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.205,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.209,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.849,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.583,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.621,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 11.985,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.392,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.43,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.574,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.195,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.195,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.328,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.309,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.687,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.633,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.687,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.863,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.352,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.312,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.747,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.833,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.748,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.604,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.146,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.12,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.071,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "29139614+renovate[bot]@users.noreply.github.com",
            "name": "renovate[bot]",
            "username": "renovate[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "3fcd2fd15a5edb5b64484d9c66638fe978e535b1",
          "message": "Merge pull request #135 from capsule-holdings/renovate/libsdl-org-sdl-3.x\n\nUpdate dependency libsdl-org/SDL to release-3.4.22",
          "timestamp": "2026-12-16T05:13:53Z",
          "tree_id": "90e170941da7c0834dd7c7f37fac986def33e4d5",
          "url": "https://github.com/capsule-holdings/shader-math/commit/3fcd2fd15a5edb5b64484d9c66638fe978e535b1"
        },
        "date": 1797398232509,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.266,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.273,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.024,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.665,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 4.863,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 12.707,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.416,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.523,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.896,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.205,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.204,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.382,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 2.544,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.831,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.775,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.715,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.958,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.611,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.771,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.777,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.866,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 8.069,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.628,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.15,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.139,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.186,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "257651848+tf-github-apply[bot]@users.noreply.github.com",
            "name": "tf-github-apply[bot]",
            "username": "tf-github-apply[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "be5ecc76e7807c2dde9ef73ca167a521bbf21aed",
          "message": "chore: .github/workflows/claude-review.yml を capsule-holdings/tf-github から配布",
          "timestamp": "2026-12-16T20:06:40Z",
          "tree_id": "80240ef3bddd147eac5c288d61df0b2f0977c8fb",
          "url": "https://github.com/capsule-holdings/shader-math/commit/be5ecc76e7807c2dde9ef73ca167a521bbf21aed"
        },
        "date": 1797451848698,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.303,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.302,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.913,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.709,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 5.005,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 12.502,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.705,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [SSE2+SSE4.1+FMA+AVX]",
            "value": 1.52,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [SSE2+SSE4.1+FMA+AVX]",
            "value": 7.888,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.241,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.239,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [SSE2+SSE4.1+FMA+AVX]",
            "value": 0.45,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [SSE2+SSE4.1+FMA+AVX]",
            "value": 3.761,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 2.822,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 2.74,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 0.719,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 2.968,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 4.54,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 12.824,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 0.815,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 0.954,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 7.94,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.624,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.152,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 1.157,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 3.192,
            "unit": "ns/elem"
          }
        ]
      }
    ],
    "linux-arm-gcc": [
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "27731254dfb152bc2961e913468453c9b81d21b9",
          "message": "CI: publish the benchmark history to GitHub Pages (#74)\n\nbench.cpp gets --json (github-action-benchmark's customSmallerIsBetter\narray; names carry the backend so SIMD and scalar share a chart). The\nbenchmark step merges the SIMD and scalar JSON and, on push, uploads it as an\nartifact. A new publish-bench job (main pushes only, contents: write, after\nbuild-test unless cancelled) appends each available result to bench/ on the\ngh-pages branch with github-action-benchmark v1.22.2 (pinned), which also\nwrites bench/index.html. Nothing is gated on the numbers. README (ja / en)\nand CONTEXT.md point to https://capsule-holdings.github.io/shader-math/bench/.",
          "timestamp": "2026-10-24T07:48:49+09:00",
          "tree_id": "922c427e8713421c362bea622fc914cb344de096",
          "url": "https://github.com/capsule-holdings/shader-math/commit/27731254dfb152bc2961e913468453c9b81d21b9"
        },
        "date": 1792796401598,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.446,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.435,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.558,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.126,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.582,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.26,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.728,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.641,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.525,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.758,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 5.421,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 9.994,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 2.033,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.606,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 0.834,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.541,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "40dccf5b846e15980af60dc8c6ec468419b7f854",
          "message": "bench: measure inverse and normalize latency too (#75)\n\nIn the scalar twin, gcc -O3 vectorizes the inverse / normalize array loops\nacross elements (-fopt-info-vec), which made the SIMD backend look slower\nthere. Two rows now feed each result into the next call (inverse(float4x4)\nlatency, normalize(float3) latency), so neither build can batch, and the\nfile comment explains how to read the array-loop numbers.",
          "timestamp": "2026-10-24T08:02:59+09:00",
          "tree_id": "d61289a3930098805225ccad304408efe45bfec3",
          "url": "https://github.com/capsule-holdings/shader-math/commit/40dccf5b846e15980af60dc8c6ec468419b7f854"
        },
        "date": 1792797269883,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.431,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.438,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.557,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.152,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.616,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.616,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.261,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.397,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.423,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.663,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.648,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.51,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.756,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 5.579,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 9.987,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.741,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 2.006,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.617,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.72,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.48,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.539,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "e37f9cddd1b8578abc2f4b011bf60dd32ff7b805",
          "message": "test: cross-check HLSL through DXC's DXIL backend on D3D12 WARP (#73)\n\nThe DXC cross-check ran only through SPIR-V on lavapipe. The same HLSL now\nalso goes through DXC's DXIL backend (v1.9.2609, Windows release) and runs on\nWARP: tests/interop/d3d12_runner.cpp, SHADER_MATH_INTEROP_DXIL (Windows),\ndxil_interop_check / dxil_interop_half_check, and the windows-x64-dxil-interop\nCI job (DXC zip pinned by sha256). Every interop job now checks with\nctest --no-tests=error that its cross-check was registered, since CMake only\nwarns when a prerequisite is missing.\n\nFindings, recorded in docs/slang_compat.md:\n- lit: the DXIL backend computes (n.h)^m and matches shader-math on WARP, so\n  the SPIR-V-only defect stays excluded from the SPIR-V check alone\n- frexp: DXIL lowering builds the mantissa as (bits & 0x007fffff) | 0x3f000000\n  and drops the sign of a negative input; case_exact_frexp_dst is split into\n  case_exact_frexp (left out of DXIL) and case_exact_dst\n- frac: DXC's DXIL constant folding turns frac(-0.75) into 0.75; the DXIL\n  kernel xors its inputs with bits of the zero-initialized output buffer\n  (SM_INTEROP_OPAQUE_INPUTS) so the device evaluates every case, and WARP's\n  Frc gives 0.25\n- WARP's asin / acos / atan are about 1e-3 off libm; compare.py gains\n  --tol=<case>:<relative>, used for the two cases that call them\n\nAlso spells a half swizzle-to-float conversion as float(half(v.x)) in the\nshared cases for MSVC's software half.",
          "timestamp": "2026-10-24T08:03:56+09:00",
          "tree_id": "fd6968d65c526d8f65bf18f7e6daf1c88f49be94",
          "url": "https://github.com/capsule-holdings/shader-math/commit/e37f9cddd1b8578abc2f4b011bf60dd32ff7b805"
        },
        "date": 1792797664193,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.444,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.45,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.555,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.152,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.512,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.561,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.261,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.409,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.662,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.643,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.533,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.788,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 5.639,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.027,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.768,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 2.007,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.61,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.737,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.493,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.547,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "d268b9af19dccd1e5ecab4e92bddb113ffccd28b",
          "message": "Add opt-in multi-element matrix accessors (SHADER_MATH_MATRIX_SWIZZLE) (#70)\n\nHLSL's multi-element matrix accessor lists, opt-in like the other swizzle\nextensions. SHADER_MATH_MATRIX_SWIZZLE declares the 2-element lists in both\nspellings (m._m00_m11, m._41_42); SHADER_MATH_MATRIX_SWIZZLE3 adds the\n3-element ones (m._m30_m31_m32, m._11_22_33). Only lists inside the matrix's\nown shape exist; they convert to vectors, work with dot etc. through\nvec_traits, and are writable when free of repeats (gathered first, so\nm._m01_m10 = m._m10_m01 swaps). There are no 4-element lists. Under either\nmacro the hlsl::matrix union moves into a per-shape storage base\n(detail::hmat_store<R, C, T>); with neither, the class is unchanged.\n\nCMake options and find_package variables follow the other opt-ins, and\nbench/compile_time.py gains both configs: a TU using every matrix type takes\nabout 1.2x with 2-element lists and, with 3-element lists, about 12x on gcc\nand 4x on clang (README known deviations).\n\nTests: shader_math_tests_matrix_swizzle / _matrix_swizzle3 (reads, repeats,\nnon-square shapes, writes, swaps, compound ops, half, and static_asserts for\nthe shape limits, 4-element lists and duplicate writes), test_restrict.cpp\nfor the default build, and shared/matrix_swizzle_cases.hlsli cross-checked\nagainst Slang (CPU target) and DXC (SPIR-V on lavapipe), each against a C++\ntwin built with SHADER_MATH_MATRIX_SWIZZLE3.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T08:41:51+09:00",
          "tree_id": "f06a061a2cc669527ff97791e2b5bd07089278c8",
          "url": "https://github.com/capsule-holdings/shader-math/commit/d268b9af19dccd1e5ecab4e92bddb113ffccd28b"
        },
        "date": 1792799272413,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.444,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.445,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.564,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.155,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.667,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.617,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.264,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.423,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.666,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.623,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.507,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.773,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 5.585,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.007,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.743,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 2.008,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.621,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.729,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.496,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.538,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "77496ab6ca2e788c21c4622e8641ca48f9e2f33e",
          "message": "Split the matrix accessor union per first element on gcc (#77)\n\nWith SHADER_MATH_MATRIX_SWIZZLE3 the header's front-end time on gcc was\nabout 12x the default build. gcc slows down faster than linearly with the\ndata member count of one class scope (8192 members in one anonymous union:\n3.7 s; split into nested unions of 512: 0.44 s), and a 4x4 declared all of\nits 2 x 16^3 accessor lists in one union. On gcc each first element now gets\nits own nested anonymous union (SM_MX_GROUP), which brings\nbench/compile_time.cpp from 7.7 s to 2.9 s (4.4x the default). Nested\nanonymous unions are an extension that gcc accepts silently; clang warns\nunder -Wpedantic and measured slower with them, so clang and MSVC keep one\nflat union (4.1x on clang). README (ja / en) known deviations: about 4x on\nboth compilers.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T09:03:33+09:00",
          "tree_id": "862842d1b0e87b98c799c65a2ebf2d444c92b815",
          "url": "https://github.com/capsule-holdings/shader-math/commit/77496ab6ca2e788c21c4622e8641ca48f9e2f33e"
        },
        "date": 1792800558149,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.435,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.441,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.558,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.142,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.514,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.558,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.259,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.403,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.666,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.617,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.516,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.755,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 5.656,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.04,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.758,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 2.009,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.61,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.725,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.475,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.543,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "9adf550203bbe190bdd2363dacd21883483d6776",
          "message": "Invert float 4x4 matrices in registers on SSE2 (#76)\n\ninverse() of a float 4x4 wrote each register out lane by lane, ran the\nscalar formula, and wrote the result back lane by lane. On SSE2 it now stays\nin registers: inv4_regs applies Cramer's rule over a transposed, pair-rotated\ncopy (the Intel AP-928 arrangement), so every lane move is a single shuffle.\nhlsl and glsl share it (the inverse of the transpose is the transpose of the\ninverse). Halves, 2x2 / 3x3, NEON and the scalar backend keep the dense path.\n\nThe float backend contract (SimdFloatOps) gains six lane moves (cat_lo,\ncat_hi, even, odd, swap_pairs, swap_halves) and fnmadd (c - a*b), implemented\non SSE2, NEON and scalar.\n\nCI runners, ns (array loop / dependent chain): x64 SSE2 8.9 / 14.0 -> 5.7 /\n11.6, x86-64-v3 7.4 / 18.8 -> 5.6 / 14.0. On AArch64 (gcc) the same kernel\nmeasured 17.7 / 21.2 against 16.5 / 21.4, so NEON is left out. Accuracy over\n200k random matrices matches the dense path (mean relative error about 1e-7\non well-conditioned input).\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T09:08:54+09:00",
          "tree_id": "2d213a7fa1f1235f2ae7d8b64624508db17c3f13",
          "url": "https://github.com/capsule-holdings/shader-math/commit/9adf550203bbe190bdd2363dacd21883483d6776"
        },
        "date": 1792800892581,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.427,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.441,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.556,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.127,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.531,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.56,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.261,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.433,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.662,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.634,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.515,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.772,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 5.586,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.041,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.751,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 2.008,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.612,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.737,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.504,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.542,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "e0efaf1d0b26e2fa2424d8bbf2b64412ee6570ed",
          "message": "Release 0.4.0 (#78)\n\nBump project(VERSION), version.hpp, the README FetchContent / find_package\nexamples and the package consumer test to 0.4.0. 0.4 adds the opt-in\nmulti-element matrix accessors (SHADER_MATH_MATRIX_SWIZZLE / _SWIZZLE3, #70)\nwith a gcc compile-time fix (#77), converts halves with NEON on ARMv8.0 (#66),\ninverts float 4x4 matrices in registers on SSE2 (#76), cross-checks HLSL\nagainst DXC through SPIR-V (#69) and DXIL on D3D12 WARP (#73), moves to\nSlang v2026.20 (#72), adds the MIT license (#71), and records the benchmark\nhistory (#74, #75). Default builds keep 0.3's API and layout.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T09:15:44+09:00",
          "tree_id": "65d7fc5797a6eb7e60888dbfd16044694603cecd",
          "url": "https://github.com/capsule-holdings/shader-math/commit/e0efaf1d0b26e2fa2424d8bbf2b64412ee6570ed"
        },
        "date": 1792801306101,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.427,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.436,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.557,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.147,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.55,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.586,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.26,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.4,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.663,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.611,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.502,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.792,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 5.633,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.015,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.777,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 2.005,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.618,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.714,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.482,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.535,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "d03f993b2a0f7b42a1e26e1c996a5b513ab971a3",
          "message": "Name the nested swizzle lanes as template parameters (#79)\n\nEach nested swizzle member named its lanes through the enclosing proxy's\nstatic constexpr array (nswz<T, N, L_[i0], L_[i1]>), a constant evaluation\nper member across tens of thousands of members per TU. The 2- and\n3-component swz_store specializations now take the lanes as parameters\n(I0, I1, I2) and the members paste them in directly.\n\nCo-authored-by: Claude Opus 5.5 <noreply@anthropic.com>\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-10-24T12:55:29+09:00",
          "tree_id": "4202b20e6a09479a2f72ec0a64ca3a3dc876b4b1",
          "url": "https://github.com/capsule-holdings/shader-math/commit/d03f993b2a0f7b42a1e26e1c996a5b513ab971a3"
        },
        "date": 1792814441650,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.439,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.456,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.559,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.151,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.575,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.581,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.259,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.42,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.423,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.664,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.619,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.497,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.75,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 5.585,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.024,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.767,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 2.009,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.624,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.713,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.49,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.545,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "b24601b342fc1db4f3617baca298633190b4524d",
          "message": "Release 0.4.1 (#80)\n\nBump project(VERSION), version.hpp and the README FetchContent examples to\n0.4.1 (find_package keeps 0.4). 0.4.1 cuts the header front-end time with\nSHADER_MATH_NESTED_SWIZZLE (gcc 2.7x -> 2.0x, clang 4.1x -> 2.4x the default\nbuild, #79). API, layout and the generated members are unchanged.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T13:32:56+09:00",
          "tree_id": "23e506c3dae30e2f46eaa19158cf07ef423f6895",
          "url": "https://github.com/capsule-holdings/shader-math/commit/b24601b342fc1db4f3617baca298633190b4524d"
        },
        "date": 1792816736756,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.43,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.439,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.554,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.136,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.459,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.56,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.256,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.406,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.661,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.616,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.49,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.769,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 5.575,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 9.997,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.752,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 2.008,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.622,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.713,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.492,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.54,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "c87e2a2ee76e2df93a3a63f72f15d956a2e929c9",
          "message": "Add opt-in standard library integration (<shader_math/std.hpp>) (#81)\n\nIncluding <shader_math/std.hpp> adds, for both language surfaces:\n- operator<< for vectors, swizzles, bool vectors and matrices\n- std::formatter where <format> exists (__cpp_lib_format); the format spec\n  applies to each component\n- the tuple protocol for structured bindings (components; matrices by m[i]:\n  hlsl rows, glsl columns)\n- std::hash / std::equal_to for vectors (value equality over N components,\n  -0 and +0 as one key), so they work as unordered container keys\n- shader_math::load<V>(const T*) / shader_math::store(x, T*), matrices in\n  their constructor order (hlsl row-major, glsl column-major)\nHalf components print, format and hash through float. shader_math.hpp is\nunchanged and pulls in neither <ostream> nor <format>.\n\ntests/test_std.cpp joins the main suite (SIMD and scalar), and\ntest_restrict.cpp checks that operator<< needs the header. README (ja / en)\ngains a section.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T13:45:06+09:00",
          "tree_id": "80c2ab16a836e8f63a3e838bc522ab95cea4a9be",
          "url": "https://github.com/capsule-holdings/shader-math/commit/c87e2a2ee76e2df93a3a63f72f15d956a2e929c9"
        },
        "date": 1792817532040,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.426,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.439,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.558,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.15,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.556,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.543,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.253,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.383,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.668,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.618,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.504,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.742,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 5.662,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.01,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.753,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 2.009,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.62,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.715,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.486,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.537,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "eda55c30f347bd66d401d1213d4a695766178e94",
          "message": "Round halves to even, as DXC compiles HLSL round (#82)\n\nround sent halves away from zero (std::round). DXC compiles HLSL round to\nRound_ne in DXIL and RoundEven in SPIR-V, so round(0.5) = 0, round(2.5) = 2\nand round(-0.5) = -0 there, where shader-math returned 1, 3 and -1. GLSL\nleaves the halfway direction to the implementation, so glsl::round keeps\nsharing the function and now matches roundEven.\n\nround uses rnd_even; the unused rnd_away leaves the backend contract and\nevery backend (on SSE4.1 round is one roundps). DXC-only interop case\ncase_exact_round_ties checks exact halves in SPIR-V and DXIL (Slang's CPU\ntarget uses ::roundf, so the shared cases avoid halves). Tests, README\n(ja / en) and docs/slang_compat.md follow.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T15:35:05+09:00",
          "tree_id": "9daab9c183c8f9195eb09e621be881a3794810e0",
          "url": "https://github.com/capsule-holdings/shader-math/commit/eda55c30f347bd66d401d1213d4a695766178e94"
        },
        "date": 1792824033140,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.426,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.439,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.554,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.138,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.531,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.544,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.54,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.257,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.38,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.422,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.665,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.607,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.498,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.787,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 5.631,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 9.992,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.761,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 2.007,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.603,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.742,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.482,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.537,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "f20397e9dcbf3d43e4ad1c59f0ad7f9915e1320a",
          "message": "Accept scalar arguments in the component-wise functions (#83)\n\nmax(dot(n, l), 0.0f) and saturate(dot(n, l)), the most common shader idioms,\ndid not compile: the component-wise functions took vectors only. A call with\nno vector argument and at least one float / half / one-component swizzle /\nmatrix element (detail::ScalarCall) now takes a scalar path that runs the\nvector function on one lane, so rounding and edge cases match the vectors.\nOther arguments follow the vector-scalar operand rules (any arithmetic type\nnext to float, exactly half next to half); double- or int-only calls are not\ncovered. The overloads are constrained templates, so they do not clash with\nthe C library's same-named functions and abs(-2.5f) no longer reaches the C\nint abs.\n\nCovered: the shared component-wise functions, dot / length / distance and\nmodf in both languages; HLSL lerp saturate frac rcp rsqrt log10 atan2 fmod\nldexp mad, frexp, sincos, select(bool, a, b); GLSL mix fract inversesqrt\nroundEven asinh acosh atanh atan(y, x) mod fma, mix(x, y, bool). Scalar\nround is a plain function instead: libc++ and MSVC declare a global\n::round(float) (halves away from zero) that would beat a template, so an\nunqualified call is ambiguous there rather than quietly wrong; hlsl::round(x)\nalways resolves to shader-math.\n\nTests in test_funcs.cpp; interop cases case_near_scalar (Slang, DXC SPIR-V\nand DXIL) and case_approx_scalar (GLSL). README (ja / en), CONTEXT.md and\ndocs/slang_compat.md drop the vector-only rule.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T15:45:43+09:00",
          "tree_id": "9d03c8c2d368878d0b8e9de20e469c826bc9ffd1",
          "url": "https://github.com/capsule-holdings/shader-math/commit/f20397e9dcbf3d43e4ad1c59f0ad7f9915e1320a"
        },
        "date": 1792824666057,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.428,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.44,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.557,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.147,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.588,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.587,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.26,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.421,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.421,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.663,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.617,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.503,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.755,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 5.645,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 9.985,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.768,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 2.009,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.621,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.729,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.492,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.541,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "2895f46ecb6f57f1b3930695fc0a6a94e396acfb",
          "message": "Make min / max ignore a NaN operand, as D3D defines them (#84)\n\nmin / max followed each backend: SSE2 and scalar returned NaN when the second\noperand was NaN, NEON returned NaN whenever either was, so saturate(NaN) was\n0 on x86 and NaN on ARM. D3D defines min / max as IEEE minNum / maxNum and\nsaturate(NaN) = 0 (DXC emits FMin / FMax / Saturate in DXIL, NMin / NMax /\nFClamp in SPIR-V); GLSL leaves it undefined, which this satisfies. Every\nbackend now ignores a NaN operand: SSE2 replaces the lanes where b is NaN\n(cmpunordps + select), NEON uses vminnmq / vmaxnmq (vminnm_f16 / vmaxnm_f16\nfor native half), scalar checks b != b. clamp / saturate / smoothstep build\non them, so saturate(NaN) = 0 and clamp(NaN, lo, hi) = lo everywhere.\n\nTests in test_simd.cpp and test_funcs.cpp (vectors, scalars, half). Interop\ncase case_exact_nan_rules runs in the Slang and DXC SPIR-V checks; not in\nDXIL, which DXC compiles with fast-math flags that assume no NaN. README\n(ja / en) updated.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T15:53:14+09:00",
          "tree_id": "411b120f91c758fc2b398c4a1c1446ebf5efd5fc",
          "url": "https://github.com/capsule-holdings/shader-math/commit/2895f46ecb6f57f1b3930695fc0a6a94e396acfb"
        },
        "date": 1792825106290,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.428,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.443,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.558,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.147,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.565,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.562,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.258,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.392,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.419,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.662,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.609,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.494,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.766,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 5.595,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.016,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.725,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 2.008,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.608,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.723,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.481,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.535,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "17d0f3115690cedcd685b66f777ff51f51ba9862",
          "message": "Compute glsl::mix with GLSL's defining formula (#85)\n\nglsl::mix shared hlsl::lerp's x + a*(y - x). GLSL defines mix as\nx*(1 - a) + y*a, and the two differ at the ends: mix(1e8, 1, 1) is 1 on\nglslang / lavapipe and was 0 here, because x + a*(y - x) loses y next to a\nmuch larger x. glsl::mix now uses detail::mix_impl with the defining\nformula (vector or scalar a, float or half), exact at a = 0 and a = 1.\nhlsl::lerp keeps x + s*(y - x), which is what DXC emits for DXIL.\n\nTests in test_funcs.cpp; GLSL interop case case_exact_mix_ends (bit-exact\nagainst lavapipe). README (ja / en) and docs/glsl_interop.md describe the two\nformulas.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T15:59:30+09:00",
          "tree_id": "da5e0dc312a8e150a64bee7fa51e838e865ce17f",
          "url": "https://github.com/capsule-holdings/shader-math/commit/17d0f3115690cedcd685b66f777ff51f51ba9862"
        },
        "date": 1792825495328,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.427,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.435,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.556,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.141,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.502,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.599,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.258,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.401,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.662,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.631,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.49,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.763,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 5.583,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.048,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.756,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 2.007,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.628,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.737,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.483,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.539,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "6cc6dd9f38782b8b09afe9ba4b7ce1b3c550bbd3",
          "message": "interop: check edge values; compare infinities strictly (#86)\n\nThe cross-checks ran one fixed input set with no edge values. compare.py\nalso scaled its relative tolerance by max(1, |a|, |b|), so with an infinity\ntwo equal infinities failed and an infinity against a finite value passed;\nan infinity now matches only the same infinity, in every tier.\n\nNew cases: case_near_edges (shared HLSL; Slang, DXC SPIR-V and DXIL) for\nfmod with negative operands, step on equal bounds, clamp with reversed\nbounds, frac(-0) and smoothstep with reversed edges; case_exact_inf_edges\n(Slang and DXC SPIR-V only, as DXC compiles DXIL with fast-math flags that\nassume no infinities) for rcp / rsqrt of signed zeros; and case_near_edges\nfor GLSL (mod with negative operands, step on equal bounds, fract(-0); GLSL\nleaves inversesqrt(0) undefined). docs/glsl_interop.md and\ndocs/slang_compat.md list them.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T16:07:33+09:00",
          "tree_id": "ace6c4271d3683a656c56afb52218dfb80ddbd88",
          "url": "https://github.com/capsule-holdings/shader-math/commit/6cc6dd9f38782b8b09afe9ba4b7ce1b3c550bbd3"
        },
        "date": 1792825982070,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.433,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.448,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.558,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.143,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.587,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.591,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.26,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.424,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.421,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.661,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.611,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.498,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.785,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 5.638,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 9.986,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.778,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 2.007,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.608,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.736,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.496,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.534,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "8f78b44fbe3699d5417df9c4df91c8a12caf785f",
          "message": "Release 0.5.0 (#87)\n\nBump project(VERSION), version.hpp, the README FetchContent / find_package\nexamples and the package consumer test to 0.5.0. 0.5 fixes compatibility\ngaps found by checking edge values against DXC and glslang: round sends\nhalves to even (#82), min / max ignore a NaN operand as D3D defines them\n(#84), glsl::mix uses GLSL's defining formula (#85). It adds scalar\narguments to the component-wise functions (#83) and the opt-in\n<shader_math/std.hpp> (#81), and checks edge values in the cross-checks\n(#86). round and the NaN handling change results, hence the minor bump.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T16:25:54+09:00",
          "tree_id": "7549fa7cd2e45863df97a7f5b31e50cb3be681a7",
          "url": "https://github.com/capsule-holdings/shader-math/commit/8f78b44fbe3699d5417df9c4df91c8a12caf785f"
        },
        "date": 1792827087309,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.425,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.439,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.558,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.128,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.599,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.6,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.26,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.41,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.664,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.606,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.489,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.769,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 5.593,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.045,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.791,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 2.008,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.612,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.766,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.49,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.549,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "bb2132003ffba354ec0a96b5dcd0b7fba3e4b66e",
          "message": "chore: wait 14 days before Renovate updates and align labels (#88)\n\nCo-authored-by: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T16:26:42+09:00",
          "tree_id": "2e45eaeb5415712cdcf919188c256eff85daa9b7",
          "url": "https://github.com/capsule-holdings/shader-math/commit/bb2132003ffba354ec0a96b5dcd0b7fba3e4b66e"
        },
        "date": 1792827431408,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.427,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.441,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.555,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.137,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.513,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.576,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.258,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.405,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.659,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.622,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.504,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.767,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 5.594,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.061,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.761,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 2.008,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.619,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.732,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.42,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.499,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.546,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "2a781a8bac65e42af88c1f71b874c9c4920edf71",
          "message": "Fill the HLSL / GLSL gaps found in the flat review (#89)\n\nScalar isnan / isinf (both languages) and isfinite (hlsl); HLSL all / any on\nnumeric vectors, matrices and scalars; select(bool, a, b) with vector\noperands; explicit bool <-> float vector conversions; hlsl::vector<T, N>.\n\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-10-24T17:16:25+09:00",
          "tree_id": "66c2c5b316b429ebf626f70cdd523d4916f44550",
          "url": "https://github.com/capsule-holdings/shader-math/commit/2a781a8bac65e42af88c1f71b874c9c4920edf71"
        },
        "date": 1792830094475,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.428,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.434,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.553,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.123,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.542,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.584,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.258,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.423,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.668,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.604,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.5,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.754,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 5.627,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.01,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.79,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 2.007,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.611,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.739,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.485,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.542,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "3bae00e9ab6556c461e891a0c9fad0ad39e26666",
          "message": "Give hlsl and glsl their own vector types (#90)\n\n* Spike: language tag on vector types (hlsl / glsl distinct)\n\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n* Make GLSL .stpq unconditional on glsl vectors; update docs\n\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n* README: compile-time ratios from CI\n\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n---------\n\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-10-24T19:59:09+09:00",
          "tree_id": "b05d0fcf89a1209095e1162b9c481ad939ff09e6",
          "url": "https://github.com/capsule-holdings/shader-math/commit/3bae00e9ab6556c461e891a0c9fad0ad39e26666"
        },
        "date": 1792839889958,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.433,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.431,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.555,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.133,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.596,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.585,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.54,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.256,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.413,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.663,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.615,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.494,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.556,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.208,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.029,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.787,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.454,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.611,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.478,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.518,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.543,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "0c5cc245aa1d5d3d198a315484a92fa7a380f266",
          "message": "Add an HLSL / GLSL conformance corpus measured against DXC and glslang (#91)\n\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-10-24T21:30:47+09:00",
          "tree_id": "c35deab23e42a222476b91a6fecdcfb32ac7aced",
          "url": "https://github.com/capsule-holdings/shader-math/commit/0c5cc245aa1d5d3d198a315484a92fa7a380f266"
        },
        "date": 1792845381418,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.426,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.448,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.556,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.151,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.519,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.614,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.54,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.258,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.426,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.42,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.66,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.629,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.493,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.555,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.206,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.022,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.785,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.455,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.602,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.496,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.51,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.535,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "25a9357e449eac114368ea17b780488193bdb8e4",
          "message": "ci: use the org-level Blacksmith runner variable for runs-on (#93)\n\nCo-authored-by: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-10-24T21:36:36+09:00",
          "tree_id": "2ac0980647ca4906c9f0469b3b813e95d1889546",
          "url": "https://github.com/capsule-holdings/shader-math/commit/25a9357e449eac114368ea17b780488193bdb8e4"
        },
        "date": 1792845737369,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.428,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.438,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.556,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.152,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.502,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.577,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.261,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.397,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.42,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.667,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.617,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.501,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.552,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.207,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 9.992,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.757,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.455,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.608,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.444,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.42,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.483,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.537,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "d509e9242feacdd3e40b514367507b9554eb6715",
          "message": "Fill the gaps the conformance corpus found (#92)\n\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-10-24T21:37:18+09:00",
          "tree_id": "ceb4c8dffe4d61d36a57bb771c09582abe6d5ba0",
          "url": "https://github.com/capsule-holdings/shader-math/commit/d509e9242feacdd3e40b514367507b9554eb6715"
        },
        "date": 1792846174019,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.428,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.444,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.555,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.126,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.589,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.578,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.256,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.409,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.661,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.619,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.497,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.554,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.216,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 9.991,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.723,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.453,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.605,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.499,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.505,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.54,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "a7e4dfa8a1f7ca8eff58c3809d3dd21ac333bd68",
          "message": "ci: build and test in parallel (#94)\n\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-10-25T06:00:00+09:00",
          "tree_id": "8c5cf48375014e926612c158ea1e973a6359c735",
          "url": "https://github.com/capsule-holdings/shader-math/commit/a7e4dfa8a1f7ca8eff58c3809d3dd21ac333bd68"
        },
        "date": 1792875918675,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.427,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.44,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.557,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.139,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.532,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.567,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.257,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.387,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.423,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.663,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.611,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.494,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.551,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.212,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 9.995,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.78,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.454,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.613,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.467,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.488,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.546,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "f066b80792484067f322dc5584f4fcc083ebc958",
          "message": "docs: HLSL / GLSL / shader-math mapping table (#95)\n\n* docs: HLSL / GLSL / shader-math mapping table; more conformance cases\n\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n* docs: what is tolerated, what goes beyond the languages, what depends on the toolchain\n\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n---------\n\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-10-25T07:49:49+09:00",
          "tree_id": "148e8bee7d282a384330390e42d6f8f835612795",
          "url": "https://github.com/capsule-holdings/shader-math/commit/f066b80792484067f322dc5584f4fcc083ebc958"
        },
        "date": 1792882421853,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.426,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.44,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.555,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.151,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.546,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.579,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.273,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.442,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.71,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.664,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.619,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.484,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.555,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.198,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.01,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.758,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.453,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.592,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.47,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.419,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.517,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.53,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "074bbfa38cc462f0297b71a3d30673545cdbc697",
          "message": "Extensions under shader_math::ext; language namespaces take their own language only (#96)\n\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-10-25T08:38:42+09:00",
          "tree_id": "82cef50ea7136909ae624d6f41b777f26374234e",
          "url": "https://github.com/capsule-holdings/shader-math/commit/074bbfa38cc462f0297b71a3d30673545cdbc697"
        },
        "date": 1792885330115,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.439,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.434,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.557,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.132,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.579,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.48,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.537,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.244,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.359,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.555,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.417,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.694,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.659,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.597,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.486,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.552,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.208,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.028,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.703,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.451,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.603,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.459,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.555,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.419,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.492,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.528,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "446ca991a3b6db022de2fd661764a966a503ecdb",
          "message": "Bool lane writes, ++ on components, matrix to vector, mixed half / float constructors, all / any on bool (#97)\n\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-10-25T09:48:40+09:00",
          "tree_id": "79ce1ad83500db22251a11a94d465d8ad8398871",
          "url": "https://github.com/capsule-holdings/shader-math/commit/446ca991a3b6db022de2fd661764a966a503ecdb"
        },
        "date": 1792889541321,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.429,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.441,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.56,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.133,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.525,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.547,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.257,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.381,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.422,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.66,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.608,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.495,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.552,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.196,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.028,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.736,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.455,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.608,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.453,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.495,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.533,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "4a71699c6d425e318b273bb4eeb19a47071d9af0",
          "message": "Release 0.6.0 (#98)\n\n* Bool lane writes, ++ on components, matrix to vector, mixed half / float constructors, all / any on bool\n\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n* Release 0.6.0\n\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n---------\n\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-10-25T09:48:56+09:00",
          "tree_id": "2bed9ccffb44193c823ea9b3c79d79b2d3e2d1b7",
          "url": "https://github.com/capsule-holdings/shader-math/commit/4a71699c6d425e318b273bb4eeb19a47071d9af0"
        },
        "date": 1792889773368,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 4.698,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 4.7,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.553,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 6.251,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 20.557,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 24.039,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.694,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 4.657,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 11.022,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.67,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.67,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.84,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 4.007,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 11.347,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 10.865,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.561,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 5.023,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 11.288,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 19.164,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.465,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 2.794,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 9.647,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.669,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.669,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.596,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 8.93,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "29139614+renovate[bot]@users.noreply.github.com",
            "name": "renovate[bot]",
            "username": "renovate[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "28e5016518c1110f913497c462ed35468860e5ef",
          "message": "Update dependency libsdl-org/SDL to release-3.4.20 (#100)\n\nCo-authored-by: renovate[bot] <29139614+renovate[bot]@users.noreply.github.com>",
          "timestamp": "2026-11-20T19:15:36+09:00",
          "tree_id": "03bc1df437a7b3279f4d9637d633c377d9f9a1b7",
          "url": "https://github.com/capsule-holdings/shader-math/commit/28e5016518c1110f913497c462ed35468860e5ef"
        },
        "date": 1795169964375,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.433,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.437,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.555,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.141,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.593,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.614,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.265,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.414,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.664,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.614,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.502,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.551,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.205,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.038,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.796,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.453,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.601,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.487,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.505,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.545,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "f8c8f90be248fb160d9f10f8796b7d269a58c12d",
          "message": "Declare only the swizzles of a vector's own width (#103)\n\n* Declare only the swizzles of a vector's own width\n\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n* README: compile-time ratios from CI\n\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n---------\n\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-11-23T11:17:17+09:00",
          "tree_id": "ae9148f19f5a43507374140732b3c4404b0387e0",
          "url": "https://github.com/capsule-holdings/shader-math/commit/f8c8f90be248fb160d9f10f8796b7d269a58c12d"
        },
        "date": 1795400417476,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.431,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.449,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.561,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.14,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.628,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.589,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.264,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.44,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.661,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.63,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.499,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.555,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.22,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.037,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.774,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.455,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.609,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.487,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.503,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.545,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "90d9ebe9683486bdac4a8414b6fc09b060b80ad5",
          "message": "ci: configure without FetchContent sub-builds; measure header compile time once (#101)\n\nWith CMake 3.30+ (policy CMP0168 NEW), FetchContent populates the Boost\nConfig / Predef modules in place instead of through a sub-build per\ndependency. The sub-builds were most of the Boost fetch on\nwindows-arm64-msvc, the job that bounds CI: its configure step went from\n34 s to 25 s. Older CMake behaves as before.\n\nThe header compile-time step ran bench/compile_time.py twice (plain and\nMarkdown); it now runs once and tees the Markdown table (linux-x64-gcc\nabout 70 s to 33 s, linux-x64-clang about 70-89 s to 55 s).\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T11:21:23+09:00",
          "tree_id": "28c71dc4344ccc3819f94e5d6cdc2a7fc4f4a563",
          "url": "https://github.com/capsule-holdings/shader-math/commit/90d9ebe9683486bdac4a8414b6fc09b060b80ad5"
        },
        "date": 1795400690906,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.455,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.438,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.557,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.158,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.505,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.641,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.267,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.448,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.663,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.648,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.523,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.554,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.21,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.069,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.756,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.454,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.607,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.463,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.496,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.538,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "56a5a20a014024c46c6ebe97b982acad4507830b",
          "message": "b[i] writes on bool vectors; matrices inside constructor lists (#102)\n\nAdd the last two forms both languages accept and shader-math rejected:\n\n- b[1] = true / b[1] = c[0] / b.x = c[1]: a non-const bool vector's b[i]\n  returns a proxy that reads and writes one lane, from a bool or another\n  component (not an int, like bool3(1)). Varargs need bool(b[i]), as\n  with v.x.\n- A matrix inside a constructor list: GLSL vector constructors, where\n  only the last argument may be cut short (vec4(s, m2), column by\n  column), and HLSL matrix constructors with the exact count\n  (float3x3(m22, s, s, s, s, s), row by row). GLSL matrix constructors\n  and HLSL vector constructors reject them in both languages and in\n  shader-math. detail::mat_traits gives a matrix's components in its\n  language's order.\n\nAdds case_exact_index_matrix_args to the GLSL and DXC (SPIR-V / DXIL)\ncross-checks and 10 conformance cases; HLSL 90.6% -> 91.6%, GLSL\n94.5% -> 96.1% on the 558-case corpus (Apple Clang), with no new\nover-acceptance. Updates the mapping table and both READMEs.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T11:21:47+09:00",
          "tree_id": "51807edd900d2527ae363b53c5f9d335a4cee674",
          "url": "https://github.com/capsule-holdings/shader-math/commit/56a5a20a014024c46c6ebe97b982acad4507830b"
        },
        "date": 1795400878214,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.429,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.439,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.553,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.145,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.533,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.58,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.265,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.417,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.664,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.628,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.512,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.553,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.22,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.031,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.751,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.456,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.616,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.481,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.516,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.545,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "d4bebf790ada0f05f021083ca400e86a769066ac",
          "message": "Let Renovate track Slang and DXC (#104)\n\nSlang and DXC were the only pinned dependencies Renovate did not see.\n\n- Slang: ci.yml pins slang_tag together with the sha256 of the Linux asset. A regex manager with the github-release-attachments datasource bumps the tag and recomputes the digest (a local dry run proposed v2026.21 with the digest GitHub records for that asset).\n- DXC: only dxc_tag is pinned (github-releases manager). CI fetches the release from the API, refuses a release that is not immutable, picks the single asset matching dxc_asset_regex, and checks the download against the asset's recorded digest, on Linux (bash) and Windows (pwsh).\n- Docs that named a verified Slang version point at the ci.yml pins.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T11:57:06+09:00",
          "tree_id": "f8241236f00f1f8637e8c9c3328f2bf342f8a794",
          "url": "https://github.com/capsule-holdings/shader-math/commit/d4bebf790ada0f05f021083ca400e86a769066ac"
        },
        "date": 1795402818732,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.432,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.449,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.556,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.142,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.619,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.602,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.257,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.415,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.665,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.607,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.495,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.555,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.214,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.037,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.78,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.455,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.602,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.456,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.487,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.534,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "138dbd792862ebf2fe70857badda489f909216b2",
          "message": "MSVC half: compile half code much faster (#105)\n\nMSVC's per-function codegen summary on windows-arm64 showed that almost all of the job's build time went to the half tests: the software binary16 conversion (loops and branches) was force-inlined into every lane of every half operation (to_f32 inlined 1362 times in one TU; test_funcs_half alone took 66 s to compile). The same applies to anyone compiling half code with MSVC.\n\n- binary16::to_f32 / from_f32 are no longer force-inlined.\n- MSVC on ARM64 converts halves with the base AArch64 FCVTL / FCVTN instructions (vcvt_f32_f16 / vcvt_f16_f32, written without reinterprets because MSVC's NEON vectors are untyped), as GCC and Clang already do. The all-bit-pattern conversion test checks the path on the windows-arm64 job.\n\nwindows-arm64-msvc: 156 s -> 78 s (build 112 -> 39 s); windows-x64-msvc: 110 s -> 65 s (build 82 -> 36 s).\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T11:58:04+09:00",
          "tree_id": "4fff51a3c3dec48b3267da19dffd34b224f15902",
          "url": "https://github.com/capsule-holdings/shader-math/commit/138dbd792862ebf2fe70857badda489f909216b2"
        },
        "date": 1795402955021,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.429,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.436,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.553,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.148,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.561,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.619,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.261,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.422,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.666,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.623,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.534,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.556,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.223,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.022,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.792,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.455,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.587,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.447,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.495,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.541,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "29139614+renovate[bot]@users.noreply.github.com",
            "name": "renovate[bot]",
            "username": "renovate[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "e419d993779407019e16be04218904257c7c54bb",
          "message": "Update Slang to v2026.21 (#106)\n\nRenovate's first Slang update through the github-release-attachments manager: slang_tag and the sha256 of slang-2026.21-linux-x86_64.tar.gz (GitHub's recorded digest for that asset). The Slang interop job passes on the new release.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T12:15:13+09:00",
          "tree_id": "12befb29c314576eaccd6ef8066bf521e19352f5",
          "url": "https://github.com/capsule-holdings/shader-math/commit/e419d993779407019e16be04218904257c7c54bb"
        },
        "date": 1795403845072,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.429,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.442,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.557,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.11,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.526,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.628,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.262,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.416,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.662,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.614,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.498,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.555,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.202,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 9.996,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.773,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.454,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.619,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.517,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.511,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.536,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "9d61dbe32861765311213489f7792d037cfcf6b3",
          "message": "Integer SIMD backend for int / uint vectors (#107)\n\ndocs/design/int_vectors.md is the design of 32-bit integer vectors (mixed operands follow each language's conversions, after a strict first version; results the shading languages leave undefined are the same on every backend; 32-bit vectors only for now). This is its first step, the register-level backend, with no public types yet.\n\n- ireg with iops (int32) / uops (uint32) on SSE2, NEON and the scalar backend, checked against a new SimdIntOps contract. SSE2 emulates the 32-bit multiply, unsigned compare / min / max and uint <-> float, and uses the SSE4.1 forms when available; division and SSE2's per-lane shifts go one lane at a time.\n- detail/int_lane.hpp defines the results: x / 0 and x % 0 give all bits set, INT_MIN / -1 wraps, shift counts are taken modulo 32, float -> int truncates with NaN -> 0 and saturation.\n- tests/test_int_ops.cpp checks every op on all pairs of 23 edge values against a 64-bit reference, and the float conversions on NaN, infinities and range edges.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T12:15:17+09:00",
          "tree_id": "efdfd8a29fdda7119ffdea92e10b9146cf05a671",
          "url": "https://github.com/capsule-holdings/shader-math/commit/9d61dbe32861765311213489f7792d037cfcf6b3"
        },
        "date": 1795404003253,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.445,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.438,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.557,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.161,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.661,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.7,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.543,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.29,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.386,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.427,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.664,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.623,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.546,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.556,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.22,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.045,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.753,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.457,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.61,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.486,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.479,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.538,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "39847843a470729f843ac916038144346841afdd",
          "message": "Check that README.ja.md follows README.md, and relative links in docs (#109)\n\nA docs workflow runs .github/scripts/check_docs.py on changes to Markdown, docs/ or the check itself (the changes ci.yml skips), so docs-only pull requests get a check:\n\n- README.ja.md must keep README.md's sequence of headings, code blocks and table rows, with the same code apart from comments and <placeholders>; prose is not compared.\n- Every relative link in a tracked Markdown file must resolve.\n\nAGENTS.md and the ci.yml header mention it.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T12:30:27+09:00",
          "tree_id": "75c8d243958221240b9d628e8b04f366f5b46949",
          "url": "https://github.com/capsule-holdings/shader-math/commit/39847843a470729f843ac916038144346841afdd"
        },
        "date": 1795404744964,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.453,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.439,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.556,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.142,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.583,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.58,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.263,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.421,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.661,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.625,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.537,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.555,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.232,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.064,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.804,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.455,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.63,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.495,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.514,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.536,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "3d8a5e6d868836f729beee599f67604f2dde7987",
          "message": "int / uint vectors with strict operators (#110)\n\nStep 2 of docs/design/int_vectors.md, on the integer backend from #107.\n\n- Types: hlsl int2-4 / uint2-4 / vector<int, N> / uint / dword, glsl ivec2-4 / uvec2-4 / uint.\n- Construction as for float vectors. Arguments convert; float -> int truncates, NaN gives 0 and out-of-range values saturate (never a UB static_cast). Conversions between element types, languages and bool stay explicit.\n- Operators: + - * / % (wrapping, with the backend's defined results for x / 0 and INT_MIN / -1), & | ^ ~, << >> (vector or scalar count modulo 32), compound forms, comparisons, HLSL ! and scalar << vector.\n- Functions: abs, sign (int), min, max, clamp, select / mix(bvec), HLSL dot / mul(v, v) / all / any, the bit casts of both languages, GLSL frexp / ldexp with int exponents.\n- The floating-point functions reject integer vectors in their constraints; scalar calls exist only where the vector form takes the lane type. std.hpp keeps integers as integers.\n- 95 int / uint conformance cases (expected.tsv refreshed with DXC / glslang): 82.0% (HLSL) / 88.9% (GLSL), the rest being the mixed operands and implicit conversions of step 4. GLSL float / half cases 96.1% -> 96.9%.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T12:54:11+09:00",
          "tree_id": "0862ab1e67ad526781c33a19bf7bcd810daf21bf",
          "url": "https://github.com/capsule-holdings/shader-math/commit/3d8a5e6d868836f729beee599f67604f2dde7987"
        },
        "date": 1795406243924,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.433,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.441,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.559,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.155,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.544,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.58,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.257,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.4,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.423,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.663,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.636,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.491,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.551,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.198,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 9.985,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.779,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.454,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.589,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.49,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.488,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.546,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "524f444deae77c11cbf7af015bc51130f38120d6",
          "message": "Cross-check int / uint vectors against Slang, DXC and glslang (#111)\n\nStep 3 of docs/design/int_vectors.md.\n\n- Five integer cases in the shared HLSL list (Slang CPU, DXC -> SPIR-V on lavapipe, DXC -> DXIL on WARP) and in the GLSL list (glslang on lavapipe): arithmetic, wrapping uint arithmetic, bitwise operators and shifts, comparisons and the integer functions, conversions to and from float and bit casts (GLSL also frexp / ldexp with int exponents).\n- sign on int vectors is checked against DXC only: Slang's CPU prelude has no I32_sign.\n- compare.py gains a bits_ tier: integer results travel as asfloat / intBitsToFloat and must match bit for bit, NaN patterns included.\n- The cases avoid what the languages leave undefined (division by zero, signed overflow, shifts by 32 or more, GLSL % of negative operands).\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T13:01:52+09:00",
          "tree_id": "ea2f7d0daa798d2355e08f287c437fc637499a23",
          "url": "https://github.com/capsule-holdings/shader-math/commit/524f444deae77c11cbf7af015bc51130f38120d6"
        },
        "date": 1795406640385,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.428,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.439,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.557,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.122,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.536,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.554,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.54,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.258,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.389,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.667,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.623,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.492,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.552,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.2,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 9.99,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.752,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.452,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.607,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.461,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.492,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.534,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "e80e88204b012119a2c884f898e1adf4c196236c",
          "message": "int / uint vectors: each language's implicit conversions and mixed operands (#112)\n\nStep 4 of docs/design/int_vectors.md.\n\n- Implicit conversions within a language: HLSL between int, uint and float either way; GLSL only int -> uint and int / uint -> float. half, bool and the other language stay explicit. Two constrained constructors carry the rule (a conditional explicit crashed Apple Clang 21 in alias-template deduction of vector r = a4).\n- Mixed operands in both languages compute in float when one side is float, else in uint for int with uint (+ - * /, & | ^ %, HLSL comparisons and float %); an int vector with a floating-point scalar computes in float. Compound assignment keeps the left type through the implicit conversion back: HLSL int3 += float3 truncates the float sum, GLSL ivec3 += vec3 does not compile.\n- HLSL's floating-point functions take int / uint vectors as float (sqrt(int3) is a float3).\n- Conformance: int / uint cases 82.0% -> 98.0% (HLSL), 88.9% -> 100% (GLSL); the remaining one is HLSL's implicit bool -> int, kept explicit like bool -> float.\n- Interop: a mixed case in the shared HLSL / GLSL lists, and a DXC-only int4 += float4 case (Slang converts the right operand to int first; noted in docs/slang_compat.md).\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T13:20:42+09:00",
          "tree_id": "ca2f8d322d4bc42ed8677cc841b4b17208d7bc56",
          "url": "https://github.com/capsule-holdings/shader-math/commit/e80e88204b012119a2c884f898e1adf4c196236c"
        },
        "date": 1795407774357,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.431,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.449,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.557,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.134,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.567,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.556,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.254,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.428,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.664,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.647,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.491,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.556,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.207,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.006,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.764,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.455,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.605,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.453,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.487,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.547,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "00b19ad752406ce4662870e41f25dead7495c534",
          "message": "int / uint vectors: bit-manipulation functions (#113)\n\nStep 5 (the last) of docs/design/int_vectors.md.\n\n- HLSL countbits / firstbithigh / firstbitlow / reversebits on int / uint vectors and scalars, uint results; a float argument converts to uint, as DXC accepts.\n- GLSL bitCount / findMSB / findLSB, bitfieldReverse, bitfieldExtract / bitfieldInsert (int offset and bits), uaddCarry / usubBorrow / umulExtended (uint), imulExtended (int); vectors and scalars.\n- On int, firstbithigh / findMSB give the highest bit that differs from the sign bit; -1 (0xFFFFFFFF in HLSL) where there is none. A bitfield outside the 32 bits (undefined in GLSL) ends at bit 31; negative offsets and counts count as 0.\n- The helpers live in detail, so each language namespace gains only its own names.\n- 27 corpus cases agree with DXC / glslang (int: HLSL 98.4%, GLSL 100%); the bit cases match Slang, DXC (SPIR-V and DXIL) and glslang bit for bit.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T13:38:15+09:00",
          "tree_id": "33d6d3fa8448c9491e47846a34acbe95a09645a3",
          "url": "https://github.com/capsule-holdings/shader-math/commit/00b19ad752406ce4662870e41f25dead7495c534"
        },
        "date": 1795408814017,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.435,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.439,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.556,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.13,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.597,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.608,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.261,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.425,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.664,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.611,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.493,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.555,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.212,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.034,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.801,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.456,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.637,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.497,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.502,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.55,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "53b02d65209c657f058efe645c3892f8e67c908c",
          "message": "Release 0.7.0 (#114)\n\nVersion 0.7.0 in project(VERSION) and include/shader_math/version.hpp; README / README.ja FetchContent and find_package examples for 0.7, a \"Migrating from 0.6\" section (0.7 only adds; the new names can collide with your own declarations under using namespace), and the package test's find_package(shader_math 0.7).\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T13:43:43+09:00",
          "tree_id": "3e7229022c7d0f818b87b9ecdec7dd7dcb3c7a75",
          "url": "https://github.com/capsule-holdings/shader-math/commit/53b02d65209c657f058efe645c3892f8e67c908c"
        },
        "date": 1795409140747,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.426,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.438,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.557,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.123,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.571,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.568,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.257,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.406,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.67,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.621,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.499,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.553,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.205,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.03,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.819,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.456,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.618,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.492,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.501,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.547,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "56e2fb628ca3c5602cd0a09d5d079ed12f5d8a80",
          "message": "Packing functions: GLSL pack / unpack, HLSL f32tof16 / f16tof32 (#115)\n\n- GLSL packHalf2x16 / unpackHalf2x16 and packUnorm2x16 / packSnorm2x16 / packUnorm4x8 / packSnorm4x8 with their unpack forms; HLSL f32tof16 / f16tof32 on vectors and scalars.\n- The binary16 <-> float conversion moves from MSVC's software half type to detail/half_bits.hpp, available on every compiler.\n- Rounding to nearest even (GLSL leaves ties to the implementation); NaN packs as 0 in the unorm / snorm forms.\n- 23 corpus cases agree with DXC / glslang; values match Slang, DXC and glslang. lavapipe (Mesa 25.2.8) does not mask negative packSnorm4x8 components other than the last to 8 bits; the shared case avoids it and docs/glsl_interop.md records it.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T14:11:51+09:00",
          "tree_id": "9ee617c4a660115dc5f684c3d0d9e7f3efc14ff1",
          "url": "https://github.com/capsule-holdings/shader-math/commit/56e2fb628ca3c5602cd0a09d5d079ed12f5d8a80"
        },
        "date": 1795410831083,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.427,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.435,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.556,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.121,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.51,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.567,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.26,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.396,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.663,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.616,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.517,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.555,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.208,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.045,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.782,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.456,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.622,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.486,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.513,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.545,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "1317aeee5b65d1385714a0b39fdb3b87327fcab8",
          "message": "HLSL int / uint matrices (#116)\n\n- hlsl int2x2-int4x4 and uint2x2-uint4x4: component-wise operators (with %, bitwise operators and shifts), mul (wrapping multiply-add), transpose, comparisons, abs / sign / min / max / clamp, and the implicit conversions and mixed operands of the integer vectors.\n- The component-wise intrinsics on matrices exist only where the row function does and take the row result's element type (sqrt(int3x3) is a float3x3); determinant converts int to float; ext::inverse rejects int.\n- Matrices of every element type compare with a scalar (m > 1.0 is a bool3x3).\n- GLSL has no integer matrices and gains no names.\n- 16 corpus cases agree with DXC (HLSL 93.3% over 709 cases); the int matrix case matches Slang and DXC bit for bit.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T14:17:04+09:00",
          "tree_id": "964291cca9ffcbc2e8bdf049e3f062b629822190",
          "url": "https://github.com/capsule-holdings/shader-math/commit/1317aeee5b65d1385714a0b39fdb3b87327fcab8"
        },
        "date": 1795411144896,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.425,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.444,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.558,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.141,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.563,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.603,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.54,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.263,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.395,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.668,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.621,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.494,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.552,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.213,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.029,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.787,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.454,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.593,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.466,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.509,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.532,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "a299632e266339543e80132f9868a52436680a48",
          "message": "16- and 64-bit integer vectors (#117)\n\n- HLSL int16_t2-uint16_t4 / int64_t2-uint64_t4 and GLSL i16vec2-u16vec4 / i64vec2-u64vec4, with the scalar aliases.\n- Lane backends on every ISA: 16-bit lanes in 8 bytes computed by the 32-bit int ops and wrapped back; 64-bit lanes one at a time. Defined results at each width (x / 0, MIN / -1, shift counts modulo 16 / 64, saturating float -> int).\n- Implicit conversions and mixed operands across widths per language, as DXC and glslang give them: HLSL the wider type, unsigned when either is; GLSL converts one side implicitly.\n- Bit functions, bit casts and packing stay 32-bit; mixing with half stays explicit.\n- 35 corpus cases (HLSL 89.5%, GLSL 87.5%, the misses being those limits and GLSL's int-literal promotion); values match Slang, DXC (SPIR-V / DXIL) and glslang, with the 16-bit kernels' runners now enabling shaderInt16 / shaderInt64 / Int64ShaderOps.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T14:37:35+09:00",
          "tree_id": "8e4a21b924bd6284e9f8864e14e64e211c828068",
          "url": "https://github.com/capsule-holdings/shader-math/commit/a299632e266339543e80132f9868a52436680a48"
        },
        "date": 1795412380882,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.426,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.433,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.559,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.144,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.474,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.644,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.257,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.441,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.666,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.629,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.513,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.553,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.206,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.036,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.753,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.454,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.6,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.472,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.496,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.532,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "3eea9bfb2a735790891246e753a1cd6ece4bb6ba",
          "message": "Release 0.8.0 (#118)\n\nVersion 0.8.0 in project(VERSION) and include/shader_math/version.hpp; README / README.ja FetchContent and find_package examples for 0.8, a \"Migrating from 0.7\" section (0.8 only adds; the new names can collide with your own declarations under using namespace), and the package test's find_package(shader_math 0.8).\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T14:40:34+09:00",
          "tree_id": "94207bda872925ed430019819775e1e6dea8ccc2",
          "url": "https://github.com/capsule-holdings/shader-math/commit/3eea9bfb2a735790891246e753a1cd6ece4bb6ba"
        },
        "date": 1795412563932,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.427,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.447,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.556,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.157,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.574,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.567,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.262,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.403,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.666,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.613,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.491,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.554,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.21,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.018,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.78,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.454,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.588,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.493,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.494,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.544,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "232f556de5a9118e54d383616532353a154459af",
          "message": "Bit functions, 16-bit casts and packing at 16 and 64 bits (#120)\n\nHLSL: countbits / firstbithigh / firstbitlow / reversebits on 16- and 64-bit\nintegers, counted at the lane's width (DXIL's Countbits / FirstbitSHi on i16\n/ i64); reversebits keeps the integer type and float / half arguments\nconvert to int, as in DXC; asint16 / asuint16 / asfloat16.\n\nGLSL: bitCount / findMSB / findLSB on 16- and 64-bit integers (a signed\nresult of the same width); bitfieldExtract / Insert / Reverse take 16-bit\nlanes as int; the 32-bit bit casts convert their argument implicitly;\nfloat16BitsToInt16 / float16BitsToUint16 / int16BitsToFloat16 /\nuint16BitsToFloat16; packInt2x16 / packUint2x16 / packInt4x16 /\npackUint4x16 / packInt2x32 / packUint2x32 / packFloat2x16 and their unpack*.\n\nConformance cases, unit tests and interop cases (Slang, DXC SPIR-V, DXIL on\nWARP, glslang on lavapipe) cover them. glslang's invalid SPIR-V for the\n16- / 64-bit counts and Slang's 32-bit countbits on int16_t are documented.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T15:47:09+09:00",
          "tree_id": "a9e35696060cb22bce36ac26830d9d06d632c183",
          "url": "https://github.com/capsule-holdings/shader-math/commit/232f556de5a9118e54d383616532353a154459af"
        },
        "date": 1795416561293,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.43,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.435,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.561,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.132,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.487,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.535,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.258,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.395,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.42,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.662,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.615,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.502,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.553,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.194,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.03,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.742,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.455,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.597,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.457,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.486,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.532,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "206156bd888d21adf986ba9790a49e1e515a40d0",
          "message": "Integer scalars take their language's type (#121)\n\nAn integer scalar next to an integer vector computes in the common type the\nlanguage gives the two: GLSL types every integer (i16vec3 * 2 is an ivec3,\nivec3 * 2u a uvec3, i16vec3 *= 2 does not compile); HLSL types 2u and\ncomponents (int3 * 2u is a uint3, compared and shifted as uint) while an\nunsuffixed literal takes the vector's type. Shifts keep the left type.\n\nCovers + - * / % & | ^, their compound forms and HLSL's vector-scalar\ncomparisons, with conformance cases, unit tests and interop cases (Slang,\nDXC, glslang on lavapipe).\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T15:56:36+09:00",
          "tree_id": "a9d2358c071d3a763719b19b9451822680c97c43",
          "url": "https://github.com/capsule-holdings/shader-math/commit/206156bd888d21adf986ba9790a49e1e515a40d0"
        },
        "date": 1795417122016,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.426,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.439,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.557,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.127,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.57,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.596,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.263,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.419,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.663,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.65,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.502,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.551,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.222,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 9.994,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.799,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.453,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.588,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.479,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.505,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.552,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "a7d490873b757f60757b2feb1dba1de7e240399d",
          "message": "Integer scalars in functions and HLSL integer matrices take their language's type (#122)\n\nmin / max / clamp, HLSL select and mul, and HLSL's integer matrix operators\nand functions with an integer scalar compute in the common type, as the\nvector operators do since #121: GLSL min(i16vec3, 2) is an ivec3 and\nclamp(ivec3, 0, 5u) a uvec3; HLSL min(int3, 2u) is a uint3 and\nint3x3 * 2u a uint3x3 (shifts keep the left type). Compound assignment on\ninteger matrices converts back.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T17:56:37+09:00",
          "tree_id": "d6277ebd2b0bf955f69c7cdc7b3dc67788478a76",
          "url": "https://github.com/capsule-holdings/shader-math/commit/a7d490873b757f60757b2feb1dba1de7e240399d"
        },
        "date": 1795424548042,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.428,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.441,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.556,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.128,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.514,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.545,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.257,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.38,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.666,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.622,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.503,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.554,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.205,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.08,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.756,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.455,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.598,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.461,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.491,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.54,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "9dc3b175c8649629dea2953006fe462ff4603220",
          "message": "hlsl::matrix takes HLSL's template arguments, matrix<T, R, C> (#123)\n\nmatrix<float, 3, 3> is a float3x3, matrix<int, 3, 3> an int3x3, and\nmatrix<> (or bare matrix) a float4x4, as in HLSL. The struct keeps its name;\nits template head becomes <class T = float, int R = 4, int C = 4> and the\nlibrary's own uses swap their arguments. Code naming hlsl::matrix<R, C, T>\nexplicitly swaps them (README: Migrating from 0.7).\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T18:21:09+09:00",
          "tree_id": "1c0e0f30c385f41768ff4678ad10c5236042984a",
          "url": "https://github.com/capsule-holdings/shader-math/commit/9dc3b175c8649629dea2953006fe462ff4603220"
        },
        "date": 1795426174887,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.427,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.439,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.559,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.146,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.566,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.578,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.267,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.428,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.667,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.608,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.5,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.554,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.203,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.015,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.781,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.453,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.606,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.488,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.419,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.491,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.542,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "412dd2e34a53e8aca0ead3a93dc16a099e0a39ea",
          "message": "HLSL one-component vectors: float1, int1, ... (vector<T, 1>) (#124)\n\nfvec<1, T, Lg> is a scalar spelled as a vector: it converts to and from its\nelement implicitly, takes part in operations as a one-component swizzle\ndoes (float1 + float3 is a float3, sqrt(f1) takes it as a float), and reads\nthrough .x / .r, .xx to .xxxx and [0]; compound assignment, ++ / -- and\nHLSL's floating-point % are members. hlsl gains float1, half1, int1, uint1,\nbool1 and the 16- / 64-bit ones.\n\nThe scalar operand rules take a scalar by its value type, so one component\nof a vector or matrix mixes as a number does (int3 * v.x is a float3,\nuint3 + i.x a uint3, m._m00 * v).\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T18:52:08+09:00",
          "tree_id": "07b91f53db2b2a6b659f550652a543bb9c2b879a",
          "url": "https://github.com/capsule-holdings/shader-math/commit/412dd2e34a53e8aca0ead3a93dc16a099e0a39ea"
        },
        "date": 1795427915745,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.43,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.444,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.557,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.147,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.552,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.588,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.263,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.418,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.668,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.635,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.515,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.554,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.213,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 9.996,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.772,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.456,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.616,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.481,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.501,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.553,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "a1b9aae40d6cfbea6fbc1f4c56759f6651b36cd8",
          "message": "Add HLSL 1-dimension matrices (float1x3, float3x1, float1x1) (#125)\n\n* Add HLSL 1-dimension matrices and matrix<bool, R, C>\n\nExtend hlsl::matrix<T, R, C> to dimensions 1..4 (1x1..1x4, 2x1..4x1)\nfor float, half, int, uint, and bool, unifying boolRxC as a partial\nspecialization of hlsl::matrix<bool, R, C>.\n\n- Support 1-row and 1-column matrices in constructors, shrink casts,\n  element-type conversions, element accessors (_mRC / _RC and opt-in\n  multi-element swizzles), and implicit conversions to/from matching\n  vectors (and scalars for 1x1).\n- Reuse vector rules for 1-column rows across all component-wise\n  operators, promotions, comparisons, and intrinsics, and handle all\n  1..4 shapes in mul, transpose, determinant, and ext::inverse.\n- Support HLSL binary operators and comparisons between a matrix and a\n  vector of the same component count (result takes the left operand's\n  type).\n- Add unit tests, 38 HLSL conformance cases (expected.tsv refreshed),\n  and DXC SPIR-V / DXIL interop cases.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n* Avoid eager invalid template instantiations in matrix conversions on MSVC\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n* Avoid DXC DXIL lowering crash on scalar binary op with float(float1x1)\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n* Guard constrained matrix conversion bodies with if constexpr for Clang 14\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n---------\n\nCo-authored-by: Claude Opus 5.5 <noreply@anthropic.com>\nCo-authored-by: Cursor <cursoragent@cursor.com>",
          "timestamp": "2026-11-23T20:22:11+09:00",
          "tree_id": "5618bd6566b82f3eef55ce9df5be7759655829a4",
          "url": "https://github.com/capsule-holdings/shader-math/commit/a1b9aae40d6cfbea6fbc1f4c56759f6651b36cd8"
        },
        "date": 1795434902271,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.426,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.441,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.558,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.132,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.524,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.574,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.264,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.41,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.661,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.618,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.503,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.56,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.202,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.005,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.758,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.454,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.61,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.449,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.42,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.503,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.539,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "2a988ffad04e51f86831e20261b8930c3a87ec44",
          "message": "Optimize Linux CI apt-get and add conformance regression gate (#126)\n\nOptimize Linux CI apt-get dependency installation (IPv4, 30s timeouts, 3 retries, --no-install-recommends, per-job compiler selection, and skipping apt-get update when packages are already installed) and add a conformance regression gate to linux-x64-gcc via tests/conformance/run.py --check and tests/conformance/known_mismatches.txt.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-23T21:07:32+09:00",
          "tree_id": "01a4dde28a9f06018eb4ac054a6b1677f2a2484f",
          "url": "https://github.com/capsule-holdings/shader-math/commit/2a988ffad04e51f86831e20261b8930c3a87ec44"
        },
        "date": 1795435878207,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.429,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.436,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.562,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.156,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.588,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.584,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.264,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.441,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.421,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.667,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.644,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.506,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.553,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.207,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.017,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.795,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.453,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.61,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.502,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.517,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.544,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "95861d315c33c0aa898ba93310099532b7d294df",
          "message": "Add full double vector and matrix support for HLSL and GLSL (#127)\n\n* Add full double vector and matrix support for HLSL and GLSL\n\n- Add 64-bit IEEE double lane backend (detail/simd_double.hpp: dreg/dops)\n  satisfying SimdHalfOps with IEEE minNum/maxNum, std::fma, and shared mreg masks.\n- Add full-precision double -> int saturation in detail/int_lane.hpp (f2int<T>(double))\n  and update detail::elem_cast<T> to avoid float truncation.\n- Support double in vector.hpp, matrix.hpp, hlsl.hpp, glsl.hpp, and std.hpp:\n  - HLSL: double1..double4, double1x1..double4x4, bidirectional implicit numeric\n    conversions, %/%= rejection, native double arithmetic/comparisons/fma/asdouble/\n    3-arg asuint/rcp/saturate/mad/dot/select/mul/transpose/ext::inverse, and DXC-faithful\n    float lowering for floor/ceil/trunc/round/frac/fmod/lerp/step/smoothstep/sqrt/rsqrt/\n    transcendentals/geometry/modf/frexp/sincos/determinant.\n  - GLSL: float64_t, dvec2..4, f64vec2..4, dmat2..4x4, f64mat2..4x4, implicit widening\n    from float and all integer widths (including dmat = mat and mixed ops), explicit\n    narrowing, transcendental rejection, native double precision for floor..inverse/modf/\n    frexp/ldexp/fma, packDouble2x32/unpackDouble2x32, and 64-bit bitcasts.\n  - Scalar calls: keep float when plain double literals mix with float (step(0.5, s),\n    clamp(s, 0.0, 1.0)), resolve all-double calls like max(1.0, 2.0) to double.\n- Add tests/test_double.cpp and double coverage in test_std.cpp and test_global_shadow.cpp.\n\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n* Add double conformance, Vulkan/DXC interop, and documentation\n\n- Add 51 HLSL and 42 GLSL double conformance cases (100% pass rate on Apple Clang,\n  Linux GCC 13, and Linux Clang 18) and refresh expected.tsv with DXC and glslang.\n- Add bit-exact double interop cases for GLSL (dvec, dmat, fma, packDouble2x32,\n  doubleBitsToUint64) and DXC SPIR-V/DXIL (double4, fma, asdouble, 3-arg asuint,\n  double matrices), enabling shaderFloat64 in vk_runner --f16.\n- Update README.md, README.ja.md, and docs/compat_mapping.md (check_docs.py clean).\n\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n* Update known_mismatches.txt after double support\n\nRemove the three resolved conformance mismatches (h_s_double_lit_max,\ng_s_double_lit_max, g_oos_dvec3); zero new mismatches introduced across\nthe 93 new HLSL/GLSL double cases.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n* Avoid f64 FMad / Saturate in DXIL half interop for inbox Windows WARP\n\nInbox Windows WARP (pre-1.0.15) does not implement double-precision FMad\n(dx.op.tertiary.f64 opcode 46), causing DXGI_ERROR_DEVICE_REMOVED when\nDXC lowers double mad() and mul() to FMad in dxil_kernels_half.dxil.\n\n- Split out case_bits_double_dxil for SM_DXIL_HALF_CASES using only the\n  DXIL double ops inbox WARP supports (Fma, FAbs, FMin, FMax, MakeDouble,\n  SplitDouble, double2x2 transpose/add), while keeping the full\n  case_bits_double_hlsl (including mad, saturate, mul) in SM_DXC_HALF_CASES.\n- Check DoublePrecisionFloatShaderOps in d3d12_runner --f16 and create the\n  fence before ExecuteCommandLists so device removal is reported cleanly.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>\nCo-authored-by: Cursor <cursoragent@cursor.com>\n\n---------\n\nCo-authored-by: Cursor <cursoragent@cursor.com>\nCo-authored-by: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-24T05:11:19+09:00",
          "tree_id": "4d59ee7d8ebff8f7fedd65e409f391f14f25264f",
          "url": "https://github.com/capsule-holdings/shader-math/commit/95861d315c33c0aa898ba93310099532b7d294df"
        },
        "date": 1795486332846,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.43,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.434,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.556,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.127,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.512,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.572,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.257,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.398,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.662,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.607,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.536,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.553,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.202,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.052,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.782,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.455,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.617,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.474,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.495,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.55,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "4ee9a03a8116ff29c8b161bb95d707255c76e84f",
          "message": "Let Renovate automerge its PRs once CI passes (#130)\n\nRenovate PRs were merged by hand. Match the other capsule-holdings repositories:\nRenovate merges with a merge commit after all checks pass.\n\nCo-authored-by: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-27T21:50:55+09:00",
          "tree_id": "f4a8cab89c15546084a572e78a4c9756a80272ce",
          "url": "https://github.com/capsule-holdings/shader-math/commit/4ee9a03a8116ff29c8b161bb95d707255c76e84f"
        },
        "date": 1795784050714,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 5.472,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 4.694,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 2.77,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 6.972,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 20.627,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 24.029,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.693,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 4.659,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 11.012,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.67,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.67,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.84,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 4.006,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 11.393,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 10.953,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 2.418,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 5.432,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 11.512,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 19.167,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.495,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 2.798,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 9.645,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.669,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.669,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.6,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 8.931,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "29139614+renovate[bot]@users.noreply.github.com",
            "name": "renovate[bot]",
            "username": "renovate[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "712f13ad2f4c59a85ff70e37ec1dd5b133352b5b",
          "message": "Merge pull request #129 from capsule-holdings/renovate/shader-slang-slang-2026.x\n\nUpdate dependency shader-slang/slang to v2026.22",
          "timestamp": "2026-11-27T12:56:58Z",
          "tree_id": "b84d42129135b93f1852e05d68e90b9e8c43f1b2",
          "url": "https://github.com/capsule-holdings/shader-math/commit/712f13ad2f4c59a85ff70e37ec1dd5b133352b5b"
        },
        "date": 1795784424455,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.426,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.458,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.557,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.15,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.581,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.625,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.54,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.265,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.418,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.661,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.63,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.528,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.557,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.233,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 9.991,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.766,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.454,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.59,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.481,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.496,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.537,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "385074ee510fa1f354393662dd5c7db683e7a1b6",
          "message": "Add ci_succeeded as the single required check (#131)\n\nPull requests now always run ci.yml so the check is always reported; a changes\njob skips the builds when only Markdown or docs/ changed.\n\nCo-authored-by: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-27T22:01:33+09:00",
          "tree_id": "ef719c2fa1610ba55ec4f5be101b8899fc75001b",
          "url": "https://github.com/capsule-holdings/shader-math/commit/385074ee510fa1f354393662dd5c7db683e7a1b6"
        },
        "date": 1795784725327,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.436,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.44,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.557,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.152,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.541,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.578,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.259,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.417,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.425,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.661,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.633,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.495,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.554,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.213,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.022,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.747,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.455,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.599,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.493,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.506,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.547,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "emuesuenu@hotmail.com",
            "name": "Hidenori Kondo",
            "username": "emuesuenu"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "027b25b63de89631395f0171d16b5b40cb2284d7",
          "message": "Do not automerge replacements and vulnerability fixes (#132)\n\nBoth skip minimumReleaseAge, so automerge would pull in a different package or\na just-published version without anyone looking at it.\n\nCo-authored-by: Claude Opus 5.5 <noreply@anthropic.com>",
          "timestamp": "2026-11-27T22:10:51+09:00",
          "tree_id": "f7b28112ee8fb1d8f653b5604192ad02dd566550",
          "url": "https://github.com/capsule-holdings/shader-math/commit/027b25b63de89631395f0171d16b5b40cb2284d7"
        },
        "date": 1795785322469,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.43,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.44,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.554,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.171,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.576,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.611,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.257,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.429,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.662,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.613,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.502,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.556,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.209,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.021,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.756,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.454,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.602,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.483,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.517,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.534,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "29139614+renovate[bot]@users.noreply.github.com",
            "name": "renovate[bot]",
            "username": "renovate[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "02b305342f8d71c3b74cdfcb85e91de9ee2f01bc",
          "message": "Update dependency shader-slang/slang to v2026.23 (#133)\n\nCo-authored-by: renovate[bot] <29139614+renovate[bot]@users.noreply.github.com>",
          "timestamp": "2026-11-29T07:00:02+09:00",
          "tree_id": "bc42e1a368abbe4f398e7e933382b599454092d8",
          "url": "https://github.com/capsule-holdings/shader-math/commit/02b305342f8d71c3b74cdfcb85e91de9ee2f01bc"
        },
        "date": 1795903397173,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.436,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.442,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.556,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.13,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.608,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.592,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.261,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.42,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.663,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.598,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.503,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.551,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.203,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.031,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.737,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.453,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.598,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.453,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.507,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.542,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "257651848+tf-github-apply[bot]@users.noreply.github.com",
            "name": "tf-github-apply[bot]",
            "username": "tf-github-apply[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "67e17f65d6740053a186c944534218f01c4e708f",
          "message": "chore: .github/workflows/claude-review.yml を capsule-holdings/tf-github から配布",
          "timestamp": "2026-12-05T07:44:32Z",
          "tree_id": "1567c1f0a26cadc8fff64d769c745446863d2243",
          "url": "https://github.com/capsule-holdings/shader-math/commit/67e17f65d6740053a186c944534218f01c4e708f"
        },
        "date": 1796456874956,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.429,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.438,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.556,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.146,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.517,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.563,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.256,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.389,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.666,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.621,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.51,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.551,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.206,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.018,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.797,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.455,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.599,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.462,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.52,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.546,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "257651848+tf-github-apply[bot]@users.noreply.github.com",
            "name": "tf-github-apply[bot]",
            "username": "tf-github-apply[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "a844a73a857a93a9a37ac14d617bc5c7bb2011fc",
          "message": "chore: .github/workflows/claude-review.yml を capsule-holdings/tf-github から配布",
          "timestamp": "2026-12-05T10:51:09Z",
          "tree_id": "5353cee13d756ca203f3286daebfa7a1674ae1d7",
          "url": "https://github.com/capsule-holdings/shader-math/commit/a844a73a857a93a9a37ac14d617bc5c7bb2011fc"
        },
        "date": 1796468195270,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.425,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.438,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.554,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.148,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.455,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.535,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.258,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.383,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.658,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.62,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.497,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.554,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.198,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.034,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.771,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.455,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.608,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.47,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.516,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.542,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "257651848+tf-github-apply[bot]@users.noreply.github.com",
            "name": "tf-github-apply[bot]",
            "username": "tf-github-apply[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "7662e7d910e3463333c993fda27ad25de9422292",
          "message": "chore: .github/workflows/claude-review.yml を capsule-holdings/tf-github から配布",
          "timestamp": "2026-12-05T11:47:35Z",
          "tree_id": "edb798b1df30e29eca858a28565783608bb62a88",
          "url": "https://github.com/capsule-holdings/shader-math/commit/7662e7d910e3463333c993fda27ad25de9422292"
        },
        "date": 1796471463491,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.433,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.444,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.56,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.132,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.513,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.597,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.54,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.265,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.402,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.419,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.666,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.615,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.494,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.547,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.203,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 9.992,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.738,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.456,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.604,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.452,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.506,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.538,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "257651848+tf-github-apply[bot]@users.noreply.github.com",
            "name": "tf-github-apply[bot]",
            "username": "tf-github-apply[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "cd1a5c921c8a754e0e95e6ae0c4d6648e34639fe",
          "message": "chore: .github/workflows/claude-review.yml を capsule-holdings/tf-github から配布",
          "timestamp": "2026-12-05T23:38:27Z",
          "tree_id": "ba8b54c5984e0325d69cbd755aefa4448bd032ad",
          "url": "https://github.com/capsule-holdings/shader-math/commit/cd1a5c921c8a754e0e95e6ae0c4d6648e34639fe"
        },
        "date": 1796514099555,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.429,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.436,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.56,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.151,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.556,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.57,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.261,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.407,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.419,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.665,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.629,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.507,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.555,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.218,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.02,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.776,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.455,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.625,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.456,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.5,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.537,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "257651848+tf-github-apply[bot]@users.noreply.github.com",
            "name": "tf-github-apply[bot]",
            "username": "tf-github-apply[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "aeba86c428cb03ee438e7d5948596f053016820a",
          "message": "chore: .github/workflows/claude-review.yml を capsule-holdings/tf-github から配布",
          "timestamp": "2026-12-07T00:30:51Z",
          "tree_id": "5ad1fea196f6e8298e04be646770590abdf4c9d8",
          "url": "https://github.com/capsule-holdings/shader-math/commit/aeba86c428cb03ee438e7d5948596f053016820a"
        },
        "date": 1796603662066,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.425,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.446,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.558,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.122,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.529,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.557,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.255,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.405,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.667,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.61,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.504,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.556,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.214,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.023,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.761,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.456,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.603,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.495,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.49,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.545,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "29139614+renovate[bot]@users.noreply.github.com",
            "name": "renovate[bot]",
            "username": "renovate[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "e26b423222b467c554fa80369dc411ca745f890f",
          "message": "Merge pull request #134 from capsule-holdings/renovate/boost-headers\n\nUpdate boost headers to boost-1.93.0",
          "timestamp": "2026-12-12T02:52:54Z",
          "tree_id": "4c7f18165ea5eae7e29012069148c0b42b2e4d41",
          "url": "https://github.com/capsule-holdings/shader-math/commit/e26b423222b467c554fa80369dc411ca745f890f"
        },
        "date": 1797044169821,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.448,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.447,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.555,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.152,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.571,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.645,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.282,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.429,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.695,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.664,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.642,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.513,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.555,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.207,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.045,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.787,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.456,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.586,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.491,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.424,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.51,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.535,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "257651848+tf-github-apply[bot]@users.noreply.github.com",
            "name": "tf-github-apply[bot]",
            "username": "tf-github-apply[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "6dd9f224df72a42396e9b81840edf893e95b44fc",
          "message": "chore: .github/workflows/claude-review.yml を capsule-holdings/tf-github から配布",
          "timestamp": "2026-12-13T02:56:55Z",
          "tree_id": "44686e8f1954b91e4fb8eaf916e4f9f953b6bef9",
          "url": "https://github.com/capsule-holdings/shader-math/commit/6dd9f224df72a42396e9b81840edf893e95b44fc"
        },
        "date": 1797130825549,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.429,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.44,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.557,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.147,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.563,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.61,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.54,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.258,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.419,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.419,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.66,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.625,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.506,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.551,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.209,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 9.999,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.764,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.455,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.605,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.484,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.557,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.493,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.548,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "29139614+renovate[bot]@users.noreply.github.com",
            "name": "renovate[bot]",
            "username": "renovate[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "3fcd2fd15a5edb5b64484d9c66638fe978e535b1",
          "message": "Merge pull request #135 from capsule-holdings/renovate/libsdl-org-sdl-3.x\n\nUpdate dependency libsdl-org/SDL to release-3.4.22",
          "timestamp": "2026-12-16T05:13:53Z",
          "tree_id": "90e170941da7c0834dd7c7f37fac986def33e4d5",
          "url": "https://github.com/capsule-holdings/shader-math/commit/3fcd2fd15a5edb5b64484d9c66638fe978e535b1"
        },
        "date": 1797398236342,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 3.428,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 3.439,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.554,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 5.147,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 16.615,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 25.577,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.541,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 5.263,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 23.413,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.696,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 2.661,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 9.609,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 9.492,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.551,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 4.212,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 10.001,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 20.739,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.455,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 3.606,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 21.453,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.556,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.418,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.498,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 6.54,
            "unit": "ns/elem"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "257651848+tf-github-apply[bot]@users.noreply.github.com",
            "name": "tf-github-apply[bot]",
            "username": "tf-github-apply[bot]"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "be5ecc76e7807c2dde9ef73ca167a521bbf21aed",
          "message": "chore: .github/workflows/claude-review.yml を capsule-holdings/tf-github から配布",
          "timestamp": "2026-12-16T20:06:40Z",
          "tree_id": "80240ef3bddd147eac5c288d61df0b2f0977c8fb",
          "url": "https://github.com/capsule-holdings/shader-math/commit/be5ecc76e7807c2dde9ef73ca167a521bbf21aed"
        },
        "date": 1797451852221,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "hlsl mul(float4x4, float4x4) [NEON]",
            "value": 4.763,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [NEON]",
            "value": 4.703,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [NEON]",
            "value": 1.561,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [NEON]",
            "value": 6.255,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [NEON]",
            "value": 20.601,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [NEON]",
            "value": 24.063,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [NEON]",
            "value": 1.699,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [NEON]",
            "value": 4.668,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [NEON]",
            "value": 11.019,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [NEON]",
            "value": 0.672,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [NEON]",
            "value": 0.671,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [NEON]",
            "value": 0.845,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [NEON]",
            "value": 4.011,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4x4) [scalar]",
            "value": 11.384,
            "unit": "ns/elem"
          },
          {
            "name": "glsl mat4 * mat4 [scalar]",
            "value": 10.981,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4, float4x4) [scalar]",
            "value": 1.563,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl mul(float4x4, float4) [scalar]",
            "value": 5.021,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) [scalar]",
            "value": 11.55,
            "unit": "ns/elem"
          },
          {
            "name": "hlsl inverse(float4x4) latency [scalar]",
            "value": 19.177,
            "unit": "ns/elem"
          },
          {
            "name": "dot(float4, float4) [scalar]",
            "value": 1.495,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) [scalar]",
            "value": 2.806,
            "unit": "ns/elem"
          },
          {
            "name": "normalize(float3) latency [scalar]",
            "value": 9.648,
            "unit": "ns/elem"
          },
          {
            "name": "floor(float4) [scalar]",
            "value": 0.67,
            "unit": "ns/elem"
          },
          {
            "name": "round(float4) [scalar]",
            "value": 0.669,
            "unit": "ns/elem"
          },
          {
            "name": "lerp(float4, float4, float) [scalar]",
            "value": 2.618,
            "unit": "ns/elem"
          },
          {
            "name": "half4 a * b + c [scalar]",
            "value": 8.94,
            "unit": "ns/elem"
          }
        ]
      }
    ]
  }
}