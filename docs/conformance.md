# Measuring HLSL / GLSL conformance

`tests/conformance/` counts whether, when a statement written for a shader is pasted as-is into C++, shader-math
accepts the same statements as the real language and rejects the same statements. CI runs it in regression-check
mode on `linux-x64-gcc` against `tests/conformance/known_mismatches.txt`.

- Cases: `cases.py`. Each case is one statement, placed in the body of a function that has the same parameters for
  HLSL and GLSL (`float3 a`, `float3x3 m`, `bool3 bb`, `half3 h`, and so on). The categories are `ctor`
  (constructors and conversions), `swizzle`, `operator`, `intrinsic`, `scalar` (functions with scalar arguments),
  `matrix_fn`, `combined` (representatives of the mismatches found by generating combinations of argument types),
  and `out_of_scope` (int / double, bit casts, derivatives, and other things outside the scope of
  shader-math).
- Expected results: `expected.tsv`. It records whether DXC (`-T cs_6_2 -HV 2021 -enable-16bit-types`) and glslang
  (`#version 450` + `GL_EXT_shader_explicit_arithmetic_types`) accepted each case. Regenerate it when you add cases.
- Known mismatches: `known_mismatches.txt`. Records the case IDs expected to mismatch under Linux GCC (`g++`,
  libstdc++) for the CI regression check.
- Agreement: the language accepts and shader-math also accepts, or both reject. Values are compared
  separately ([Comparing the values](#comparing-the-values)).
- The rate changes with how the cases are chosen. What should be compared is the difference between versions on the
  same case set, and the contents of the mismatches.
- The item-by-item mapping (which forms mismatch, and why) is in [compat_mapping.md](compat_mapping.md).

## Usage

```bash
# Measure with a C++ compiler only (if Boost is not in a standard location, pass -I after --)
python3 tests/conformance/run.py --cxx g++
python3 tests/conformance/run.py --cxx clang++ --verbose -- -I<boost>/include
# the opt-in shader syntax (syntax.hpp) instead of the plain library
python3 tests/conformance/run.py --cxx g++ --syntax -- -fno-operator-names -DSHADER_MATH_NO_OPERATOR_NAMES

# each case with only its own language's header (hlsl.hpp or glsl.hpp) instead of shader_math.hpp
python3 tests/conformance/run.py --cxx g++ --single

# Check for regressions against the CI baseline (fails on any unexpected mismatch)
python3 tests/conformance/run.py --cxx g++ --check tests/conformance/known_mismatches.txt

# The same between the opt-in headers for shader syntax, which have a baseline of their own
python3 tests/conformance/run.py --cxx g++ --syntax --check tests/conformance/known_mismatches_syntax.txt

# Strict check (also fails when entries in known_mismatches.txt now agree or were removed)
python3 tests/conformance/run.py --cxx g++ --check tests/conformance/known_mismatches.txt --strict

# Update the baseline after intentional changes or conformance improvements
python3 tests/conformance/run.py --cxx g++ --update-known tests/conformance/known_mismatches.txt

# Compare against the include/ of another version and list the cases that changed
git worktree add /tmp/sm-old v0.5.0
python3 tests/conformance/run.py --cxx g++ --compare /tmp/sm-old/include

# After adding cases, regenerate the expected results with the real compilers
python3 tests/conformance/run.py --refresh --dxc <dxc> --glslang glslangValidator
```

The output is a Markdown table (agreement rate per language and agreement rate per category) and a list of
mismatches (statements the language accepts but shader-math rejects, and the reverse). `--verbose` also prints the
first error.

## CI regression check

The `linux-x64-gcc` job in `.github/workflows/ci.yml` runs:

```bash
python3 tests/conformance/run.py --cxx g++ --check tests/conformance/known_mismatches.txt
```

- Any previously-agreeing case that starts mismatching, or any newly added case that unexpectedly mismatches, fails
  the check (non-zero exit code) and prints the failing case along with its compiler diagnostic.
- Known mismatches that start agreeing (conformance improvements) are reported so the baseline can be tightened,
  but do not fail CI by default. Use `--strict` locally to verify there are no stale entries, and `--update-known`
  (or edit `known_mismatches.txt` directly) to lock in improvements.
- An entry can name the compilers it is about with a preprocessor condition (`h_s_round if defined(_LIBCPP_VERSION)`).
  Elsewhere the case has to agree, so it stays guarded against regression. `h_s_round` and `g_s_round` are known for
  libc++ only, where scalar `round(s)` collides with `::round(float)`, and `h_vector_bare` for gcc before 14.
- The baseline passes with `--strict` on gcc 13, gcc 14 and Apple Clang. `--update-known` keeps the conditions, and the
  entries about other compilers.

## Comparing the values

The corpus above asks whether a statement compiles. `tests/values/run.py` asks whether it computes the same: every
accepted case, and about 2,500 systematic ones (`tests/values/value_cases.py`: each function and operator × element type
× width), is compiled by DXC or glslang to SPIR-V and run on Vulkan (lavapipe), and compiled as C++ against shader-math.
Both read the same 44 input sets (20 of ordinary values, 24 with zeros, infinities, NaN, ties and the limits of each
type), and every variable a case declares is compared.

```bash
# In a build with -DSHADER_MATH_INTEROP_DXC=ON / -DSHADER_MATH_INTEROP_GLSL=ON (part of those CI jobs)
ctest --test-dir build -R interop_values --output-on-failure

# Save the reference values once, then compare other compilers, flags or platforms without a GPU stack
python3 tests/values/run.py --lang hlsl --dxc <path to dxc> --runner build/dxc_interop_values_check_runner --save-ref hlsl.txt
python3 tests/values/run.py --lang hlsl --ref hlsl.txt --cxx clang++ -- -DSHADER_MATH_FORCE_SCALAR
```

`--seeds 1,2` compares on other random inputs as well, each a full round of the 44 sets, with the kernels and the C++ code
compiled only once. CI does so with these two. Other numbers give other inputs; 1 to 24 agree. The tolerances for `exp` and
`pow` grow with the exponent, because lavapipe computes both as `exp2` of a product.

`--syntax` compiles the C++ side between the opt-in headers for shader syntax. `int r = dot(...)` is left out then, because
the `float` there is a class that needs `int(s)`. On Apple Clang all others (2,197 HLSL and 1,654 GLSL) agree.

`tests/values/rules.py` holds the tolerances and the inputs that are not compared, each with its reason: the languages
leave the result undefined (`smoothstep` with `lo >= hi`, bit fields outside the 32 bits), or the reference is wrong
(lavapipe's 64-bit integer conversions). Everything not listed there must agree to the bit. The run prints how many
values each reason left out. The cases that DXC compiles to DXIL only (`tests/values/not_run_spirv.txt`: matrix
comparisons, arithmetic of bool matrices, 16- and 64-bit bit functions) are compared with the stored values of
a GPU (`--gpu-refs`). `tests/values/not_run.txt` lists the few that are not compared.

`--dxil` compiles the HLSL cases to DXIL instead, and `d3d12_batch_runner` runs them on D3D12: on WARP, or with `--vendor`
on a GPU. The `gpu-values` workflow, started by hand, compares through DXIL and SPIR-V on an NVIDIA GPU. CI does not
require agreement there: on WARP about 9 % of the HLSL cases differ, mostly in the precision of `sin`, `atan` and the
like and in how `float` rounds to `half`. Where DXC's DXIL and SPIR-V compute different values (`frexp`, `modf`,
`atan2`, `f32tof16`, `D3DCOLORtoUBYTE4`; [slang_compat.md](slang_compat.md)), shader-math follows the DXIL, and the
comparison with the SPIR-V expects that difference.

### Random expressions

`tests/values/random_cases.txt` holds about 2,150 random cases for each language: one function call, operator, compound
assignment or constructor each, nested expressions, expressions of matrices, expressions of 16-bit integers next to `int`
and `uint`, and chains of statements that take values
apart to their bits and put them together again (`asuint(d, lo, hi)`, then `asdouble(lo, hi)`). Their operands mix types, widths,
swizzles, literals and casts. `random_cases.py` compares
them on the 20 sets of ordinary inputs, and on those of two further seeds; the interop CI jobs run it for HLSL through
SPIR-V and for GLSL.

```bash
# compare the stored cases
python3 tests/values/random_cases.py --lang hlsl --dxc <path to dxc> --runner build/dxc_interop_values_check_runner --cxx g++
# look for differences in 500 new ones, made from the seed 7
python3 tests/values/random_cases.py --lang hlsl --dxc <path to dxc> --runner build/dxc_interop_values_check_runner --cxx g++ --new 7 --count 500
# ... of nested expressions; --shape matrix makes expressions of matrices, --shape chain chains
python3 tests/values/random_cases.py --lang hlsl --dxc <path to dxc> --runner build/dxc_interop_values_check_runner --cxx g++ --new 7 --count 500 --shape nested
```

`tests/values/random_refs` holds lavapipe's values of the stored cases. A build with `-DSHADER_MATH_STORED_VALUES=ON` compares with them
and with the values of the GPU (below) on any platform (`ctest -R stored_values`); it needs neither the shader compilers nor
Vulkan. The CI jobs for macOS, MSVC, clang-cl, clang, ARM, `x86-64-v3` and the oldest gcc and clang do so.
`-DSHADER_MATH_STORED_VALUES_OPT=-O1,-O2` sets the optimization levels, each with tests of its own (`-O1` by default;
`/O1` or `/O2` with MSVC). A level can carry more flags: the job for ARM's half arithmetic runs `-O3 -ffp-contract=off`,
as gcc otherwise rounds `h * a + b` once, which shows in the last bits of a half, and three jobs use link-time
optimization (`-O2 -flto`, `-O2 /GL`).
`-DSHADER_MATH_STORED_VALUES_CONSTANT=4` adds tests that give 4 of the input sets of each case as literals
(`--constant 4`), so that the compiler computes the results rather than the CPU. Four of the CI
jobs do this, with 2 sets. A case that does not compile is listed and fails the test. Left out are the cases with `half` where the
compiler has no such type, with MSVC HLSL's `and()` and `or()`, which are operators there, and with a software `half` (MSVC, clang-cl)
two cases that mix it with a `double` or an `int` in `?:`. After changing `random_cases.txt`, write the values again for each language:

```bash
python3 tests/values/random_cases.py --lang hlsl --dxc <path to dxc> --runner build/dxc_interop_values_check_runner --save-ref tests/values/random_refs/hlsl.txt.xz
```

The stored cases are the ones that both sides accept and that agree, with SSE2, AVX2, NEON and the scalar backend. About 1 to 2 % of the
new cases that compile differ, so look at each one. Known reasons are writes through an index of a swizzle (`v.zy[0] = 5`), which DXC drops, and results that the languages leave undefined (`clamp` with
min > max, a negative `float` converted to `uint`, integers beyond `half`), sums that cancel out, lavapipe's precision, a 64-bit integer to `float` (DXC's SPIR-V goes through 32 bits, its DXIL does
not), and plain C++ scalars, which follow C++ (`~` of a `uint16_t` is an `int`).
The tolerance is wider than that of `run.py` (relative 4e-6 for `float` and 1e-2 for `half`, absolute below 1; sums of products in `half`
follow the rule of `run.py`): this check is for wrong types,
components and conversions, not for the last bits.

### Random functions

`random_functions.py` needs no reference compiler: Python computes the values. It makes whole functions with parameters of random types,
assignments to swizzles, rows and elements, compound assignments, `++`, `if`, loops over components, `out` parameters and nested
expressions, and compares every variable at the end. The types are floats of 16, 32 and 64 bits, integers of the same widths and
bools, also mixed in one operation or assignment where the language converts implicitly. It uses the operations whose results are exact in a few bits (`+ - *`,
`mul`, `dot`, `floor`, `min`, `fmod`, `sqrt` of a square, integers, conversions and the like); a function that would round, or whose result the
languages leave open, is thrown away while it is made.

```bash
# 300 functions with infinities, NaN and -0 among the values, written between the syntax headers
python3 tests/values/random_functions.py --lang glsl --cxx g++ --opt=-O2 --seed 7 --count 300 --special --syntax -- -DSHADER_MATH_FORCE_SCALAR
```

Division of integers by 0 and overflow follow [design/int_vectors.md](design/int_vectors.md) for vectors and their
32-bit components; those of plain C++ integers are undefined, and are left out. The sign of a zero is not compared where the compiler
changes it: with an optimizing clang, and with gcc when it fuses a product and a sum.
MSVC (19.44 to 19.51) computes `for (int i = 0; i < 2; ++i) v[i] = v[1 - i] * v[i];` from the old `v` with `/O2`, also for a plain
`double v[2]`, so the check turns its vectorizer off for these loops (`#pragma loop(no_vector)`). Shader code with such a loop needs the same.
`-DSHADER_MATH_RANDOM_FUNCTIONS=300` adds the check to `ctest` (`-R random_functions`), for each language with ordinary values and with
`--special --syntax`; `-DSHADER_MATH_RANDOM_FUNCTIONS_OPT` sets the optimization level. Eight CI jobs run it: gcc on ARM, the scalar backend
on x64 and ARM, clang for `x86-64-v2`, the sanitizers, MSVC on x64 and ARM64, and gcc 10.

### Whole functions

`tests/values/functions.hlsl` and `functions.glsl` hold more than 900 small groups of declarations written as in a shader: structs and their
methods, arrays, `out` parameters, overloads, templates, namespaces, macros and loops. `function_cases.py` gives each group to DXC or
glslang and, between the opt-in syntax headers, to a C++ compiler. It calls each function whose parameters can be filled from numbers
(about 1900) with the same 12 sets of arguments on both sides, and compares the result and the `out` parameters. The arguments are
ordinary values: the edge values are in `run.py`, one operation at a time. A function that indexes an array gets 0 and 1 for its integers.

```bash
# next to the compiler
python3 tests/values/function_cases.py --lang hlsl --dxc <path to dxc> --runner build/dxc_interop_values_check_runner --cxx g++
# next to the stored values
python3 tests/values/function_cases.py --lang hlsl --stored-refs --cxx g++ --opt=-O2
```

The interop jobs run the first form, and `-DSHADER_MATH_STORED_VALUES=ON` adds the second at each optimization level
(`ctest -R functions`). `tests/values/function_refs` holds lavapipe's values. After changing a group, write them again
with `--save-ref tests/values/function_refs/hlsl.txt.xz`; the check stops when they are of an older text.
A new group has to compile on both sides, and its results have to be defined by the language: no global that keeps its value
between two calls, no `pow` of a negative number, no `out` parameter left unwritten. What shader-math cannot take is in the
corpus above, not here.

### The values of a real GPU

`tests/values/gpu` holds what an NVIDIA Tesla T4 computed for these cases on three routes: HLSL through DXIL and D3D12,
HLSL through SPIR-V and Vulkan, and GLSL through SPIR-V and Vulkan. The interop CI jobs compare shader-math with them on
every push, with `--gpu-refs`; that needs no GPU. A GPU is less precise than lavapipe, so `rules.py` has tolerances of
its own for it, and `gpu/known.txt` lists the cases that differ beyond them (none at present). A case that is not listed there fails the job.
[gpu/README.md](../tests/values/gpu/README.md) tells when and how to take the values again.

## Reading the results

- The results vary slightly with the compiler and standard library (for example, libc++ declares `::round(float)`,
  so the scalar call `round(s)` under `using namespace hlsl` becomes ambiguous).
- Statements that need an opt-in macro (nested swizzles and multi-component matrix swizzles) are also counted as
  mismatches. To measure with them enabled, pass
  `-- -DSHADER_MATH_NESTED_SWIZZLE -DSHADER_MATH_MATRIX_SWIZZLE`.
- Things that cannot be expressed in C++ (swizzles on scalars such as `s.xxx`, the `!b` that `not(b)` brings along, calls whose only arguments
  are `1.0`, which becomes double, and the fact that GLSL rejects the C-style cast `(vec3)v`) are also counted as
  mismatches.
