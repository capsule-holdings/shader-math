# HLSL / GLSL / shader-math compatibility mapping

This is a list of how the constructs you can write in shaders are written in shader-math (`hlsl::` / `glsl::`). The
scope is float / double / half vectors and matrices, int / uint vectors, their operations, and built-in functions (textures,
derivatives, and so on are listed under "Out of scope" at the end).

- Symbols: **○** can be written as is, with the same meaning / **△** can be written, but the rules or the syntax
  differ (see the notes) / **×** valid in the language but cannot be written in shader-math (reason given) / **−**
  does not exist in that language (also an error in shader-math)
- Whether something compiles or is an error is checked against DXC (`-HV 2021 -enable-16bit-types`) and glslang
  using the case collection in `tests/conformance/` ([conformance.md](conformance.md)). Agreement of values is checked
  by the comparison harness in `tests/interop/` ([slang_compat.md](slang_compat.md), [glsl_interop.md](glsl_interop.md))
- Use `using namespace` for only one of the two languages in a given scope (`lang_tag` collides, and the library is tested that way)

## Types

| Concept | HLSL | GLSL | shader-math | Notes |
| --- | --- | --- | --- | --- |
| float vector | `float2` to `float4` | `vec2` to `vec4` | ○ / ○ | `hlsl::float3` and `glsl::vec3` are distinct types. Conversion is explicit (`glsl::vec3(f)`) |
| Template syntax | `vector<float, 3>` | − | ○ | `hlsl::vector<T = float, N = 4>`. `vector` without `<>` is △ (accepted by clang and gcc 14, rejected by gcc 13). `vector<bool, 3>` is `bool3` |
| half vector | `half2` to `half4` (when 16-bit types are enabled) | `f16vec2` to `f16vec4` (`GL_EXT_shader_explicit_arithmetic_types`) | ○ / ○ | Requires `_Float16` usable in C++ ("Types" in the README) |
| half scalar | `half` | `float16_t` | ○ / △ | On ARM this is ambiguous with `::float16_t` from `arm_neon.h`, so write `glsl::float16_t` |
| double vector | `double1` to `double4` | `dvec2` to `dvec4`, `f64vec2` to `f64vec4` | ○ / ○ | `sizeof(double3) == 32` (4 lanes). Distinct per language, explicit conversion across languages |
| double scalar | `double` | `double`, `float64_t` | ○ / ○ | |
| Minimum precision | `min16float3` `min10float3`, `min16int3` `min12int3` `min16uint3` | − | ○ / − | Other names of half and the 16-bit integers, as DXC treats them with `-enable-16bit-types`. DXC still tells `min16float` and `half` apart as overloads; here they are one type |
| Sized names | `float32_t3` `int32_t3` `float16_t3x3`, `dword3` | `f32vec3` `f32mat3` `i32vec3` `u32vec3` `float32_t` `int32_t` | ○ / ○ | Other names of `float3`, `vec3`, … |
| Literal suffixes | `1.5h` | `7s` `7us` | ○ / ○ | clang accepts only the suffixes of the C++ standard library. `1.5H`, `7S`, `7US`, `1.5hf` and `1.5lf` work with gcc and MSVC only (△); elsewhere write `half(1.5)`, `float16_t(1.5)` and a plain `1.5`. `7s` and `7us` need `using namespace shader_math::glsl::int16_literals;`, because `<chrono>` has the same suffixes |
| bool vector | `bool2` to `bool4` | `bvec2` to `bvec4` | ○ / ○ | Type of comparison results. No arithmetic (same in both languages) |
| Matrix | `floatRxC` (R rows, C columns) | `matCxR` (C columns, R rows) | ○ / ○ | `float3x4` and `mat4x3` have the same shape. They are distinct types, and conversion is explicit |
| double matrix | `doubleRxC` | `dmatCxR`, `f64matCxR` | ○ / ○ | HLSL covers all 1..4 × 1..4 shapes; GLSL covers 2..4 × 2..4 (`dmat3 = mat3` implicit widening) |
| half matrix | `halfRxC` | `f16matCxR` | ○ / ○ | |
| bool matrix | `boolRxC` | − | ○ / − | Result of HLSL matrix comparisons |
| Matrix template syntax | `matrix<float, R, C>`, `matrix<>` (float4x4) | − | ○ / − | Rows may have braces of their own: `float3x3 m = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}` |
| Single component | `float1`, `double1`, `int1`, `vector<float, 1>`, etc. | − | ○ / − | A scalar spelled as a vector; two of them give one again (`float1 + float1` is a `float1`, which converts to `float`) |
| 1xN, Nx1, 1x1 matrices | `float1x3`, `float3x1`, `float1x1`, etc. | − | ○ / − | `float`, `double`, `half`, `int`, `uint`, `bool` (`matrix<T, R, C>` with R, C ∈ {1..4}) |
| Language of a type | − | − | `hlsl::lang_tag` / `glsl::lang_tag` | Internal to shader-math. Used so that operators and language-specific functions are found by ADL |

## Constructors and conversions

| Syntax | HLSL | GLSL | shader-math | Notes |
| --- | --- | --- | --- | --- |
| List of scalars `float3(1, 2, 3)` / `vec3(1.0, 2.0, 3.0)` | ○ | ○ | ○ / ○ | int arguments are converted too |
| Mixing vectors and scalars `float4(v2, 0, 1)` | ○ | ○ | ○ / ○ | |
| Component count not exact `vec3(v2, w2)` | Error | ○ (only the last argument may have components left over) | ○ / ○ | GLSL requires every argument to be used (`vec2(v2, s)` is an error). shader-math does the same |
| Single scalar `float3(s)` / `vec3(s)` | Error | ○ (all components) | △ / ○ | HLSL allows the cast `(float3)s` and the implicit conversion `float3 v = s`. In C++ these go through the same constructor, so `float3(s)` also compiles |
| Implicit conversion from a scalar `float3 v = 1.0` | ○ | Error | ○ / ○ | In GLSL, write `vec3(1.0)` |
| Truncation `float3(v4)` / `vec3(v4)` | Error (the cast `(float3)v4` is allowed) | ○ | △ / ○ | HLSL `float3(v4)` cannot be distinguished from a cast in C++, so it compiles |
| Implicit truncation `float3 v = v4` | ○ (DXC warns) | Error | △ / ○ | Any element type, and matrices as well (`float2x2 m = m33`). From a swizzle only `a2 = v.xyz` and `float2(v.xyz)`: `float2 a = v.xyz` does not compile, so that `hash(v.xyz)` finds the `float3` overload next to a `float2` one |
| Widening `float4 v = v3` | Error | Error | ○ / ○ | An error in shader-math as well |
| Matrix: list of scalars | ○ (filled in row-major order) | ○ (filled in column-major order) | ○ / ○ | |
| Matrix: row / column vectors `float2x2(r0, r1)` / `mat2(c0, c1)` | ○ | ○ | ○ / ○ | |
| Matrix: mixed `float2x2(v2, 3, 4)` / `mat2(v2, 3.0, 4.0)` | ○ (exact component count) | ○ (only the last argument may have components left over) | ○ / ○ | `mat2(v4)` and `mat2(v3, v3)` are also allowed in GLSL |
| Matrix: single scalar | Error (casts and implicit conversions fill all components) | ○ (diagonal; `mat3(1.0)` = identity matrix) | △ / ○ | HLSL `float3x3(s)` compiles in C++ |
| Matrix: implicitly from a single vector `float2x2 m = v4` | ○ | Error | ○ / ○ | |
| Matrix → matrix | Narrowing cast `(float2x2)m3` | Widening (filled in from the identity matrix) and narrowing `mat2(m3)` | ○ / ○ | HLSL `float2x2(m3)` (an error) compiles in C++ as △ |
| Matrix → vector `float4 v = m22` / `vec4(m2)` | ○ (same component count, row order) | ○ (first N components in column order) | ○ / ○ | HLSL allows this whenever R×C ∈ {1..4} (implicitly as well: `2x2` ↔ `float4`, `1x3`/`3x1` ↔ `float3`, `1x1` ↔ `float1`/`float`). GLSL allows it only explicitly (`vec3(m2)`, `vec4(m3)`) |
| Matrices mixed into constructor arguments | In a matrix ctor, with an exact component count (`float3x3(m22, s, s, s, s, s)`, row order) | In a vector ctor, only the last argument may have components left over (`vec4(s, m2)`, column order). Not allowed in a matrix ctor | ○ / ○ | An HLSL vector ctor (`float4(s, m2)`) is an error because the component count does not match |
| Explicit conversion between half and float `half3(f)` / `f16vec3(v)` | ○ | ○ | ○ / ○ | |
| Implicit conversion between half and float, and mixed operations `h * a`, `float3 v = h` | ○ | Partly ○ (f16 → f32 direction) | ○ / ○ | Mixed operations compute in float. An unsuffixed literal (`h * 2.0`) keeps HLSL half vectors in half; a `double` variable cannot be told from such a literal. GLSL literals are float, so `h * 2.0` is a `vec3` |
| Mixing half and float vectors in one ctor `float4(v2, h2)` | ○ | ○ | ○ / ○ | Also when both the shape and the element type change (`float2x2 m = h4`) |
| Explicit conversion between bool and float `float3(b)` / `bool3(v)` | ○ | ○ | ○ / ○ | Nonzero is true (NaN is also true); true becomes 1 |
| Implicit conversion between bool and float `float3 v = b` | ○ | Error | ○ / ○ | Truncates like the other conversions (`bool2 t = v4`) |
| Bool vectors from lists `bool3(1, 0, s)`, `bool4(b, s)`, and `float4(b, 1.0)` | ○ | ○ | ○ / ○ | |
| Vector or matrix → scalar, explicit `float(v)` | ○ | ○ | ○ / ○ | The first component. `bool(v)` is ×: `if (a == b)` would then compile |
| Vector or matrix → scalar, implicit `float s = v` | ○ (DXC warns) | Error | × / ○ | Left out on purpose: C functions such as `fabs(v)` would compile and use one component. Write `v.x` or `float(v)` |
| Implicit bool splat `bool3 b = true` | ○ | Error | ○ / ○ | |
| Initializer list `float3 v = {1, 2, 3}` | ○ | ○ | ○ / ○ | HLSL flattening `float4 v = {v3, 1}` and `float2x2 m = {v2, 3, 4}` are also allowed. GLSL `mat2 m = {v2, 3.0, 4.0}` is an error (same in shader-math) |
| C-style cast `(float3)x` | ○ | Error (write `vec3(x)`) | ○ / △ | GLSL `(vec3)x` is valid C++ syntax, so it compiles |
| HLSL ⇔ GLSL conversion | − | − | Explicit only | `glsl::vec3(f)`, `hlsl::float3x3(gm)` (transposed, so that it is the same mathematical object) |

## Component access

| Syntax | HLSL | GLSL | shader-math | Notes |
| --- | --- | --- | --- | --- |
| `.xyzw` / `.rgba` (all combinations, read and write) | ○ | ○ | ○ / ○ | Mixing sets (`a.xg`), out-of-range components, and writes to repeated components are errors (in both languages and in shader-math) |
| `.stpq` | − | ○ | − / ○ | |
| Compound assignment to a swizzle `v.yz += w` | ○ | ○ | ○ / ○ | |
| Nested swizzle `v.xy.yx` | ○ | ○ | △ / △ | Opt-in via `SHADER_MATH_NESTED_SWIZZLE`. Reading 2- and 3-component swizzles only |
| Swizzle on a scalar `s.xxx` | ○ | ○ | △ / △ | A C++ float has no members. Opt-in via `hlsl_syntax_begin.hpp` / `glsl_syntax_begin.hpp` ("Shader syntax" in the README). `int` and `uint` variables stay C++ types and have no members there either: write `int3(i, i, i)` |
| `++` / `--` on a swizzle (`v.x++`, `v.xy--`) | ○ | ○ | ○ / ○ | HLSL matrix elements `m._11++` are also allowed |
| Index `v[i]` | ○ | ○ | ○ / ○ | |
| Index on a swizzle `v.zyx[i]` | ○ | ○ | ○ / ○ | Read and write. DXC accepts `v.zyx[i] = s` but drops the write; shader-math writes it, as GLSL does |
| Matrix index `m[i]` | ○ (row) | ○ (column) | ○ / ○ | |
| `m._m00` / `m._11` | ○ | − | ○ / − | |
| Multiple matrix components `m._m00_m11` | ○ | − | △ / − | Opt-in via `SHADER_MATH_MATRIX_SWIZZLE` (2 components) / `SHADER_MATH_MATRIX_SWIZZLE3` (3 components), for bool matrices too |
| `.length()` | − | ○ (component count; column count for matrices) | − / ○ | Also on a swizzle of two or more components (`v.xy.length()`) |
| Reading bool vector components `b.x` / `b[i]` | ○ | ○ | ○ / ○ | |
| Writing bool vector components `b.x = true`, `b.x = c.y`, `b[i] = true` | ○ | ○ | ○ / ○ | Assign a bool or another component. HLSL also takes numbers (`b.x = 1`) |
| Bool vector swizzles `b.xy`, `b.zy = c.xy` | ○ | ○ | ○ / ○ | Read, write, and `.stpq` in GLSL. Two different ones work as the branches of `?:` |
| Passing `v.x` to variadic arguments | − | − | △ | `v.x` is a proxy type, so pass `float(v.x)` to `printf` and similar functions |

## Operators

| Syntax | HLSL | GLSL | shader-math | Notes |
| --- | --- | --- | --- | --- |
| `+ - * /` (vector with vector, vector with scalar) | ○ | ○ | ○ / ○ | float vectors also accept int / double scalars. half with a `float` scalar computes in float |
| Unary `-` `+` | ○ | ○ | ○ / ○ | `+b` on a bool vector is also allowed |
| `++` `--` (vectors and matrices) | ○ | ○ | ○ / ○ | |
| Operations on vectors of different widths `a3 + a4` | ○ (truncated; DXC warns) | Error | ○ / ○ | The result has the smaller width. Matrices likewise (`m3 + m4`) when one shape contains the other |
| Operators on bool vectors and matrices `a + b`, `b * 2.0`, `i & b`, `-b` | ○ (0 and 1) | Error | ○ / ○ | `b + b` is an int vector |
| `%`, `%=` (float) | ○ (same as `fmod`; sign of x; error on `double`) | − | ○ / − | GLSL uses `mod()` (sign of y). HLSL rejects `%` / `%=` on `double` (matching DXC) |
| `==` `!=` | Per-component bool vector | bool that is true when all components are equal | ○ / ○ | Found with the meaning that matches the type, even without `using` |
| `<` `<=` `>` `>=` | Per-component bool vector | Not available for vectors (`lessThan()` and others) | ○ / ○ | |
| `if (a == b)` (vectors) | Error (`all()` / `any()`) | ○ (bool) | ○ / ○ | |
| `&&` `\|\|` on bool vectors, condition of the ternary operator | Error (`and()` / `or()` / `select()`) | Error (`mix(x, y, b)`) | ○ / ○ | HLSL `and()` / `or()` have the same names as C++ alternative tokens, so they need `-fno-operator-names -DSHADER_MATH_NO_OPERATOR_NAMES` (△, gcc and clang) |
| `!` on bool and numeric vectors, matrices | ○ | Error (`not()`) | ○ / ○ | GLSL `not(b)` is read as `!(b)` by C++, so `!b` compiles there too (△; not with `SHADER_MATH_NO_OPERATOR_NAMES`) |
| `*` between matrices | Per component (float2x3 with float3x2 is an error) | Matrix product (inner dimensions must match) | ○ / ○ | In HLSL, the matrix product is `mul()` |
| `*` between a matrix and a vector | Error (`mul()`) | `m * v` / `v * m` | ○ / ○ | |
| `mul(a, b)` (9 forms) | ○ | − | ○ / − | With mismatched inner dimensions (`mul(v4, m3)`, `mul(m3, m23)`) the longer side is truncated, as in DXC |
| Compound assignment `+= -= *= /=` | ○ | ○ | ○ / ○ | GLSL `m *= n` (square) and `v *= m` are also allowed. HLSL `v *= m` is an error |

## Built-in functions

Every vector version can also be used on scalars (`float` / `half`, `v.x`, `m._11`). Component-wise application to
matrices is HLSL only (GLSL functions take only genType).

| HLSL | GLSL | shader-math | Notes |
| --- | --- | --- | --- |
| `abs` `sign` `floor` `ceil` `trunc` | Same names | ○ / ○ | HLSL `sign` returns ints (`int3` for a `float3`), GLSL the type of the argument |
| `round` | `round` / `roundEven` | ○ / ○ | .5 rounds to even (same as DXC; GLSL `round` has an implementation-defined direction, so it is made the same as `roundEven`). An unqualified scalar `round(s)` is ambiguous with libc++ / MSVC (△; write `hlsl::round(s)`) |
| `frac` | `fract` | ○ / ○ | |
| `fmod` (trunc-based, sign of x) | `mod` (floor-based, sign of y) | ○ / ○ | The meanings differ. `fmod(-7, 3) = -1`, `mod(-7, 3) = 2` |
| `min` `max` `clamp` | Same names | ○ / ○ | A NaN operand is ignored (the D3D rule). Of two operands that compare equal, the two zeros, the second is returned. Same on all backends, except that clang for ARM may return the other zero when one operand is a constant zero (it turns `a < 0.0f ? a : 0.0f` into `fminnm`) |
| `saturate` | − | ○ / − | In GLSL, use `clamp(x, 0.0, 1.0)` |
| `lerp` (`a + t*(b - a)`) | `mix` (`x*(1 - a) + y*a`) | ○ / ○ | They differ only in rounding |
| − | `mix(x, y, bvec)` | − / ○ | y for true components. x and y are vectors of any type, bvecs included; a scalar is an error, as in GLSL |
| `select(c, a, b)` (HLSL 2021) | − | ○ / − | a for true components (the argument order is the reverse of `mix`). A scalar condition is also allowed |
| `step` `smoothstep` | Same names | ○ / ○ | The argument order of `step(edge, x)` is the same in both languages. `step` is 1 when either argument is NaN |
| `sqrt` | Same name | ○ / ○ | |
| `rsqrt` | `inversesqrt` | ○ / ○ | Exact version that does not use approximation instructions |
| `rcp` | − | ○ / − | Exact 1/x |
| `exp` `exp2` `log` `log2` `pow` | Same names | ○ / ○ | Three and four components are computed with SIMD in double precision; scalars, two components and special arguments by libm (`log` and `log2` of zero and below and `pow` of zero are set without it; with MSVC, `exp2` and `log2` of a scalar or of two components are computed with SIMD too). `pow` of a negative base or a NaN is NaN (the compilers emit `exp2(y * log2(x))`), except for the exponent 2, which DXC compiles to `x * x` |
| `log10` | − | ○ / − | |
| `sin` `cos` `tan` `asin` `acos` `atan` `sinh` `cosh` `tanh` | Same names | ○ / ○ | In GLSL, `glsl::sin(d)` of a plain C++ `double` computes in float, because `d` is taken for a literal or a value computed with one; `exp`, `log`, `pow` and the others without a `double` form do the same. An unqualified `sin(d)` calls the C function |
| − | `asinh` `acosh` `atanh` | − / ○ | |
| `atan2(y, x)` | `atan(y, x)` | ○ / ○ | y comes first in both. A y of -0 counts as positive in HLSL (as in DXIL) and is negative in GLSL |
| `degrees` `radians` | Same names | ○ / ○ | |
| `mad`, `fma` (`double` only) | `fma` | ○ / ○ | Fused on backends with FMA (`double` always uses `std::fma`). HLSL `fma` is double-only (error for float; same in shader-math) |
| `asdouble(lo, hi)`, `asuint(d, out lo, out hi)` | `packDouble2x32`, `unpackDouble2x32`, `doubleBitsToInt64` / `Uint64`, `int64` / `uint64BitsToDouble` | ○ / ○ | 64-bit double bit reinterpretation and packing |
| `modf(x, out ip)` | Same name | ○ / ○ | The fractional part of ±inf is NaN in HLSL (as in DXIL) and ±0 in GLSL |
| `frexp(x, out e)` (exponent is float) | `frexp(x, out ivec e)` | ○ / ○ | GLSL uses int exponents; works for float, double and half. The mantissa has no sign in HLSL (as in DXIL) and the sign of x in GLSL |
| `ldexp(x, e)` (exponent is float) | `ldexp(x, ivec e)` | ○ / ○ | Same as above |
| `isnan` `isinf` | Same names | ○ / ○ | Scalars are also allowed. Under `-ffast-math` they look at the bits (see [Toolchain differences](#toolchain-differences)) |
| `isfinite` `isnormal` | − | ○ / − | HLSL classifies a `double` after converting it to float, as DXC does (`isfinite(double3(1e200))` is false). An unqualified call on a plain `double` variable is `std::isfinite` |
| `sincos(x, out s, out c)` | − | ○ / − | |
| `dot` `cross` `length` `distance` `normalize` `reflect` `refract` `faceforward` | Same names | ○ / ○ | Scalar versions are also allowed. `refract` returns zero on total internal reflection |
| `transpose` `determinant` | Same names | ○ / ○ | Both products of each 2x2 minor are rounded, and the sums of products once per term where the target has the instruction, whatever the compiler fuses on its own (but see "Values" for gcc) |
| − (there is no `inverse`) | `inverse` | − / ○ | For HLSL matrices, use the extension `shader_math::ext::inverse(m)` (available only when called qualified). The float 3x3 and 4x4 inverses are the same operations on every backend |
| − | `matrixCompMult` `outerProduct` | − / ○ | In HLSL, the component-wise product is `*` |
| `all` `any` (numeric and bool vectors, matrices, scalars) | `all` `any` (bvec only) | ○ / ○ | For numeric values, nonzero is true (NaN is also true). HLSL also accepts a scalar bool (`all(c)`) |
| − | `lessThan` `lessThanEqual` `greaterThan` `greaterThanEqual` `equal` `notEqual` | − / ○ | |
| − | `not` | − / ○ | `not_()` is the older name |
| `dst` `lit` | − | ○ / − | `lit` takes scalar arguments and returns `float4` |
| `msad4` `AddUint64` `D3DCOLORtoUBYTE4` | − | ○ / − | `msad4` follows DXC's DXIL output (its SPIR-V output shifts the source the wrong way) |
| `pack_u8` `pack_s8` `pack_clamp_u8` `pack_clamp_s8` `unpack_u8u32` `unpack_s8s32` `unpack_u8u16` `unpack_s8s16` | − | ○ / − | `uint8_t4_packed` and `int8_t4_packed` are `uint` |
| `dot4add_u8packed` `dot4add_i8packed` `dot2add` | − | ○ / − | `dot2add` rounds the products to half and adds in float |
| Component-wise application to matrices, such as `abs(m)` | − | ○ / − | `abs` `sign` `floor` `ceil` `trunc` `round` `frac` `saturate` `sqrt` `rsqrt` `rcp` `exp` `exp2` `log` `log2` trigonometric / hyperbolic `radians` `degrees` `min` `max` `pow` `fmod` `atan2` `step` `lerp` `clamp` `smoothstep` `mad` `isnan` `isinf` `isfinite` |

Differences caused by C++ syntax:

- `out` / `inout` parameters are taken by reference (`ip` in `modf(x, ip)` must be an lvalue)
- GLSL `1.0lf` double literals compile with gcc only (elsewhere use plain `1.0` or `double(...)`)

## Integer vectors

| Construct | HLSL | GLSL | shader-math | Notes |
| --- | --- | --- | --- | --- |
| Types | `int3` `uint3` `vector<int, 3>`, `uint` `dword` | `ivec3` `uvec3`, `uint` | ○ / ○ | Distinct types per language, as for float |
| Splat | `int3 v = 1;` | `ivec3(1)` | ○ / ○ | Implicit in HLSL only, as for float |
| Constructors | `int4(v.xy, 2.9, k)` | same | ○ / ○ | Arguments convert; float → int truncates toward zero |
| float → int conversion | `int3(a)`, `int3 v = a;` | `ivec3(a)` (no implicit form) | ○ / ○ | NaN gives 0 and out-of-range values saturate (both languages leave them undefined) |
| One component `iv.x = s`, `iv.x += s` | Any scalar | An `int`; `uv.x` also takes an `int`. No `uint`, `float` or `bool` into `iv.x` | ○ / ○ | Between two plain variables (`int k; k += 2u`) C++ converts, where GLSL does not |
| int → float, int ↔ uint | implicit either way | implicit int → uint, int / uint → float only | ○ / ○ | |
| bool ↔ int | implicit | constructor only | ○ / ○ | As for bool ↔ float |
| `+ - * /` | ○ | ○ | ○ / ○ | Wrap around. `x / 0` gives all bits set, `INT_MIN / -1` wraps (undefined in the languages) |
| `%` | truncating | truncating (undefined for a negative operand; glslang 15.1 floors) | ○ / ○ | Sign of the dividend; `x % 0` gives all bits set |
| `& \| ^ ~` | ○ | ○ | ○ / ○ | |
| `<< >>` | count masked to 5 bits | undefined for counts ≥ 32 | ○ / ○ | Count modulo 32 in both. The count may have the other signedness (`i >> u`). `k << v` is HLSL only |
| Mixed operands | `i * 2.5` → float3, `i + u` → uint3 | `i * 2.5` → vec3, `i + u` → uvec3 | ○ / ○ | Compound assignment keeps the left type: HLSL `i += a` truncates, GLSL `i += a` is an error |
| Integer scalar operands | `i * 2u` → uint3, `s16 * 2` → int16_t3 | `i * 2u` → uvec3, `s16 * 2` → ivec3 | ○ / ○ | GLSL types every integer; HLSL types `2u` and components, an unsuffixed literal takes the vector's type. An HLSL `int` variable (`s16 * k` is an `int3`) counts as such a literal here. The same for `min` `max` `clamp`, HLSL `select` `mul`, and HLSL's integer matrices (`im * 2u` → uint3x3). So `s16 * k` is wrong where `k` or the product needs more than 16 bits: write `s16 * (int3)k`. clang warns about it (`-Wuser-defined-warnings`; about constants only where they need more than 16 bits), gcc and MSVC cannot. Between scalars alone, components included, every `int` is an `int`: `max(k, s)` and `s16.x * k` are the `int` DXC gives, and `max(s, 2)` and `s16.x * 2` are ones too, where HLSL keeps `int16_t` |
| `!` | `!i` → bool3 | − | ○ / ○ | |
| Comparisons | `i < j` → bool3 | `lessThan(i, j)`, `i == j` → bool | ○ / ○ | As for float vectors |
| `abs` `min` `max` `clamp` `sign` | ○ | ○ | ○ / ○ | `abs(INT_MIN)` wraps; GLSL's `sign` takes int, not uint (HLSL's takes both) |
| `dot` | ○ | − (floats only) | ○ / ○ | Wraps |
| Float functions on int | `sqrt(i)` → float3 | `sqrt(i)` → ambiguous (error) | ○ / ○ | |
| Bit casts | `asint` `asuint` `asfloat` | `floatBitsToInt` `floatBitsToUint` `intBitsToFloat` `uintBitsToFloat` | ○ / ○ | Vectors and scalars. GLSL converts the argument implicitly (`intBitsToFloat(i16vec3)`, `uintBitsToFloat(ivec3)`) |
| 16-bit casts | `asint16` `asuint16` `asfloat16` | `float16BitsToInt16` `float16BitsToUint16` `int16BitsToFloat16` `uint16BitsToFloat16` | ○ / ○ | Between `int16_t`, `uint16_t` and half. An int is taken for a 16-bit integer (`asfloat16(asuint16(h) >> 1)`) |
| `frexp` / `ldexp` | float exponent | int exponent | ○ / ○ | |
| Bit counts and positions | `countbits` `firstbithigh` `firstbitlow` (uint) | `bitCount` `findMSB` `findLSB` (int of the argument's width) | ○ / ○ | 16, 32 and 64 bits, counted at the lane's width. On signed integers, the highest bit that differs from the sign bit; -1 where none. HLSL also takes float and half (converted to int) |
| Bit reversal | `reversebits` (same integer type) | `bitfieldReverse` (int or uint) | ○ / ○ | HLSL: 16, 32 and 64 bits; float and half give int. GLSL: a 16-bit argument converts to int |
| Bit fields | − | `bitfieldExtract` `bitfieldInsert` (int offset / bits) | ○ / ○ | Sign-extended on int. A field outside the 32 bits (undefined in GLSL) ends at bit 31; negative values count as 0. 16-bit arguments compute as int (glslang takes int for `u16vec` too), and in their own type when offset and bits are `int16_t` as well; 64-bit ones do not compile |
| Half bits | `f32tof16` / `f16tof32` (uint low 16 bits) | `packHalf2x16` / `unpackHalf2x16` | ○ / ○ | HLSL rounds toward zero (as in DXIL), GLSL to nearest even |
| unorm / snorm packing | − | `packUnorm2x16` `packSnorm2x16` `packUnorm4x8` `packSnorm4x8`, `unpack*` | ○ / ○ | Ties to even (implementation-defined in GLSL); NaN packs as 0 |
| Integer and float16 packing | − | `packInt2x16` `packUint2x16` `packInt4x16` `packUint4x16` `packInt2x32` `packUint2x32` `packFloat2x16`, `unpack*` | − / ○ | The first component in the low bits |
| 16- / 64-bit integers | `int16_t3` `uint64_t3` (`-enable-16bit-types` for 16 bits) | `i16vec3` `u64vec3` | ○ / ○ | Operators, int functions and bit functions at their width |
| Mixed widths | the wider, unsigned when either is | one side converts implicitly | ○ / ○ | |
| 16-bit integer with half | `int16_t3 + half3` → half3 | `i16vec3 + f16vec3` → f16vec3 | ○ / ○ | In HLSL, 32- and 64-bit integers convert to half as well (an error in GLSL) |
| Integer matrices | `int3x3` `uint3x3` | − | ○ / − | `mul` wraps; `%`, bitwise operators, comparisons and the int functions row by row; float functions and `determinant` compute in float |
| Matrix compared with a scalar | `m > 1.0` → bool3x3 | − (`==` only, whole matrix) | ○ / − | Every element type |
| Carry, borrow, 64-bit product | − | `uaddCarry` `usubBorrow` `umulExtended` (uint), `imulExtended` (int) | ○ / ○ | |

## Tolerated for compatibility

Constructs that are errors in the language but compile, because C++ cannot distinguish them:

| Syntax | Language | Reason |
| --- | --- | --- |
| `float3(s)`, `float3(v4)`, `float3x3(s)`, `float2x2(m3)` | HLSL | Writing the same conversion as a cast (`(float3)v4`) or an implicit conversion (`float3 v = s`) is valid HLSL. In C++ they all go through the same constructor |
| `(vec3)x` | GLSL | C-style casts are C++ syntax |
| `if (s)`, `!s`, `&&` on floats, `?:` with a float condition, `int i = 1.5` | GLSL | Scalars are plain C++ `float`, so C++ conversions to bool and narrowing conversions apply |
| `vec3{1, 2, 3}`, `float3{1, 2, 3}` | Both | C++ brace initialization (exists in neither language) |

HLSL `int i = v.x`, `double d = v.x` and `half h = v.x` with a float vector need a cast (`int(v.x)`), as does GLSL `double d = v.x`:
C++ would otherwise make `c ? v.x : 1` an `int`.

Constructs that cannot be written because of C++ syntax: swizzles on scalars (`s.xxx`), `and()` /
`or()`, the literal suffixes `1.0lf`, `1.0hf`, `1.0H`, `7S`, `7US` (with clang), HLSL scalar `s % t` (write `fmod`), `v.x` passed to
variadic arguments, and `out` / `inout` (taken by reference; a component `v.x` or `m._11` binds to a `float&`, and a swizzle goes through
`ext::ref(v.xyz)`). The opt-in syntax headers add the scalar swizzles, `s % t`, `in`, `inout T p`, `float f = v` in HLSL, the
qualifiers, `[unroll]`, `[numthreads(...)]` and a `cbuffer` without a register, and
compiler options add `and()` / `or()` ("Shader syntax" in the README). What stays impossible: `: SV_Position`, `^^`, GLSL array
constructors (`float[]` with arguments), `float[2] a;`, `a.length()` of an array, `1.#INF`, assigning arrays, GLSL `a == b` with arrays (C++ compares their addresses, and compilers
warn), and `?:` with a vector condition.

### Arguments that need converting

- HLSL converts the arguments of a function to one type: vectors and matrices are cut to the smallest, scalars are
  splatted, bools count as 0 and 1 (`dot(a3, a4)`, `step(a, s)`, `clamp(a, b, 1.0)`, `max(a, b)`, `max(m3, m4)`).
- GLSL has `float` and `double` overloads of most functions and half converts to both, so glslang finds half next to
  `float` or a `float` literal ambiguous (`max(h, a)`, `dot(a, h)`, `max(h.x, 0.0)`), and shader-math rejects it as well.
  A `double` or a 64-bit integer makes them compute in `double` (`max(a, i64vec3)`), and so does an int next to half
  (`max(h, ivec3)`), except that shader-math rejects half and integer scalars alone (`max(h.x, 2)`, `mix(i, j, h.x)`).
  `pow` and `atan` have no `double` overload and compute in float; half with a 16-bit integer computes in half.

Differences that appear only in values: in a scalar-only expression, `1.0` is a double in C++, so `s * (1.0 / 3.0)` is
computed in double and then rounded to float (shaders compute in float). Between the syntax headers, only `1.0 / 3.0` itself is. Operations with vectors convert the scalar to
the element type before computing, so this difference does not occur there.

## Features not in the languages

| Feature | Enabled when | Notes |
| --- | --- | --- |
| `shader_math::ext::inverse` | When called qualified | Inverse of an HLSL matrix (not in HLSL). Features that are not in the languages are placed in `shader_math::ext` so that they do not compile when written the way a shader is written |
| `shader_math::ext::ref` | When called qualified | Passes a swizzle or a component to a C++ function that takes a reference, which is how `out` / `inout` parameters are written: `skin(ext::ref(pos.xyz), k)` for `void skin(vec3& p, float k)`. The function gets a copy, which is written back at the end of the full expression, so do not read the same vector elsewhere in that expression. The element type has to be the same, and the parameter cannot be a template parameter |
| `shader_math::ext::identity` | When called qualified | `ext::identity<float4x4>()`, an HLSL matrix with ones on the diagonal. The old name `float4x4::identity()` is deprecated and goes in 0.9 |
| `shader_math::ext::store` | When called qualified | `ext::store(v, p)` writes the components of a vector or a swizzle to `p[0..N)`. The old name `v.store(p)` is deprecated and goes in 0.9 |
| Explicit HLSL ⇔ GLSL conversion | Always | `glsl::vec3(f)`, `hlsl::float3x3(gm)` |
| ADL without `using` | Always | Does not increase the set of expressions that can be written (shaders have no namespaces) |
| Fixing behavior the languages leave unspecified | Always | Round-to-even in `glsl::round`, NaN handling in `min` / `max`, precision of `rcp` / `rsqrt` |
| Internal members | Always (public) | `q_` `comp_` `row_` `col_` `flat_` `m_` and the constructors from registers. Public because of union constraints. Not intended for users |
| Output, `std::format`, structured bindings, `std::hash`, `load` / `store` | `#include <shader_math/std.hpp>` | |
| Shader syntax C++ lacks (`s.xxx`, `in`, `inout T p`, `highp`, `[unroll]`) | `#include <shader_math/hlsl_syntax_begin.hpp>` / `glsl_syntax_begin.hpp` … `syntax_end.hpp` | Macros, so only between the headers |
| Nested swizzles, multi-component matrix access | `SHADER_MATH_NESTED_SWIZZLE` / `SHADER_MATH_MATRIX_SWIZZLE(3)` | Features that exist in the languages. Opt-in because of compile time |
| Forcing the scalar backend, suppressing the global aliases `hlsl` / `glsl` | `SHADER_MATH_FORCE_SCALAR` / `SHADER_MATH_NO_ALIAS` | |

Functions in a language namespace accept only arguments of their own language, even when called qualified
(`hlsl::dot(glsl vector)` and `glsl::abs(hlsl vector)` are errors).

## Toolchain differences

Whether code compiles:

| Item | Difference |
| --- | --- |
| Unqualified scalar `round(s)` | Ambiguous (an error) with libc++ and MSVC, because they have a global `::round(float)`. Compiles with libstdc++ |
| `float16_t` | Ambiguous on ARM with `::float16_t` from `arm_neon.h` |
| `vector r = v4` (without `<>`) | Compiles with clang and gcc 14, does not compile with gcc 13 |
| half types | Require `_Float16` usable in C++ (x86: gcc 12+ / clang 15+, AArch64: gcc 13+). MSVC, and clang-cl on x86, use a software implementation with the same conversions and mixed operands (`h * 2.0f` is a `float`, `h * 2` a `half`), but `c ? h : 2.0` with a `half` variable is ambiguous there (write `half(2.0)`). Without either, the types do not exist |
| `std::format` | Only in environments that have `<format>` (gcc 13+ and others) |
| `<windows.h>` | Requires `NOMINMAX`, because it conflicts with the `min` / `max` macros |

Values:

- Whether FMA is available (SSE2 only, or `x86-64-v3` / NEON) changes the rounding of `mad` / `fma` (not on `double`),
  `lerp`, `smoothstep`, and matrix products
- `dot` of four components (and `length`, `normalize`, `mul(m, v)` with four) adds the products in pairs, `(x + y) + (z + w)`.
  GPUs add in an order of their own, so the last bits can differ
- Contraction of `a * b + c` to one rounding (`-ffp-contract`) depends on the compiler. clang contracts scalar
  expressions; gcc, from `-O2` on, scalars and vectors, where the target has the instruction. It shows most in half
  vectors with `-march=armv8.2-a+fp16` (`h * 0.1h + .5h`, `mod`). `-ffp-contract=off` turns it off
- An unqualified scalar `pow(s, t)` under `using namespace` calls the C library's global `::pow` with libc++ and MSVC,
  which computes `pow(-2, 3)` as -8 instead of NaN. So does `atan2(s, t)`, which is then -π for a `y` of -0 and a negative
  `x`, and 0 or ±π for two zeros, where `hlsl::atan2` gives +π and π/2. Calls with a vector argument or a component
  (`pow(v.x, t)`), qualified ones, and those between the opt-in syntax headers do not
- Transcendental functions of scalars and of two components use each platform's libm (glibc / Apple / UCRT), so results
  differ by some ulps between platforms, and in the last bit from those of three and four components, which are computed with
  SIMD (within 0.52 ulp). They also differ from GPUs
- With ARMv8.2 FEAT_FP16, half is rounded to fp16 after every operation. Otherwise it is widened to f32, computed, and
  converted back (rounded twice)
- Under `-ffast-math` (`/fp:fast`) the compiler assumes that there is no NaN and no infinity (DXC's DXIL is also
  fast-math), so where one goes in or should come out (`log(-1.0)`, `pow(-2.0, t)`), any value can result, and the NaN
  rules of `min` / `max` may break. Finite results agree, up to rounding. `isnan` / `isinf` / `isfinite` / `isnormal` of
  vectors look at the bits and still find most NaNs and infinities; an unqualified call with a scalar is `std::isnan` and
  the like, which find none. HLSL's `isfinite` of a `double` vector is
  true for values beyond the range of `float` (`1e200`), which it otherwise takes for infinite
- Denormals: CPUs handle them by default. GPUs often flush them to zero
- The unused lanes of `floatN` (N < 4) have unspecified values. With floating-point exception trapping enabled,
  exceptions may be raised

Representation: component access uses type punning through a union (undefined behavior in ISO C++) and depends on how
gcc / clang / MSVC handle it (it cannot be `constexpr`). `sizeof(float3) == 16` is language-level compatibility, not the
GPU ABI. Shader compilers also differ from each other (Slang's CPU `round`, DXC's SPIR-V `lit` and `frexp`;
[slang_compat.md](slang_compat.md)). shader-math follows DXC (its DXIL, where its SPIR-V differs) and the official documentation.

## Out of scope

| Category | Examples |
| --- | --- |
| Other numeric types | 16- / 64-bit integer matrices, 8-bit integers (GLSL `int8_t`, `u8vec4`, `unpack8`) |
| GPU-only | Derivatives (`ddx` / `dFdx`), textures, wave / subgroup, atomics, `clip` / `discard` |
| Qualifiers and layout | `precise`, semantics, `cbuffer` / `uniform` packing (`sizeof(float3) == 16` is not the GPU ABI) |

## Conformance rate (2026-12-31)

The fraction of the 1862 cases in `tests/conformance/` (HLSL 1036, GLSL 826) for which shader-math accepts and rejects
the same code as the language. The values exclude the out-of-scope categories. The int / uint and double cases were
added with those features; the earlier columns cover the float / half cases only. The group of 617 systematic cases of operands and arguments of mixed types,
widths and kinds was added after the others and is where most of the remaining mismatches were found. The 26 cases of functions on
integers and on components came out of comparing the values ([conformance.md](conformance.md#comparing-the-values)), and
the last group represents the mismatches found by [generated combinations](#generated-combinations).

| | v0.5.0 | before int / uint | main |
| --- | --- | --- | --- |
| HLSL float / half (340) | 74.8% | 91.6% | 97.6% |
| GLSL float / half (265) | 78.5% | 96.1% | 98.1% |
| HLSL int / uint (80) | − | − | 100.0% |
| GLSL int / uint (63) | − | − | 100.0% |
| HLSL 16- / 64-bit (40) | − | − | 100.0% |
| GLSL 16- / 64-bit (58) | − | − | 100.0% |
| HLSL packing (8) | − | − | 100.0% |
| GLSL packing (15) | − | − | 100.0% |
| HLSL double (51) | − | − | 100.0% |
| GLSL double (42) | − | − | 100.0% |
| HLSL mixed operands (370) | − | − | 98.1% |
| GLSL mixed operands (247) | − | − | 98.8% |
| HLSL integers in functions (12) | − | − | 100.0% |
| GLSL integers in functions (14) | − | − | 100.0% |
| HLSL combinations (105) | − | − | 100.0% |
| GLSL combinations (100) | − | − | 100.0% |
| HLSL type names and suffixes (29) | − | − | 96.6% |
| GLSL type names and suffixes (21) | − | − | 66.7% |
| HLSL total (1035) | − | − | 98.5% |
| GLSL total (825) | − | − | 98.2% |

With the opt-in swizzle macros (`SHADER_MATH_NESTED_SWIZZLE`, `SHADER_MATH_MATRIX_SWIZZLE`) the totals are 98.6% (HLSL)
and 98.3% (GLSL). They stay opt-in because nested swizzles alone raise the front-end time about 2x on gcc and 3x on clang. What remains then
cannot be told apart or written in C++ (swizzles on scalars, `!b` and `not(b)`, functional casts that go through the same
constructor as the C-style ones), or is left out on purpose (implicit vector → scalar and
`bool(v)`).

Measured with Apple Clang. With g++ 14.2 (libstdc++) the totals without the macros are 98.6% and 99.2%: the literal suffixes that clang
rejects (`1.5hf`, `7S`, …; 8 cases) all work, and so does the scalar `round(s)` of both languages, ambiguous here because of libc++'s
global overload. Between the opt-in syntax headers, with the options for `and()` / `or()` / `not()`, the totals are 98.8% and 98.9%
(g++: 98.9% and 99.8%). The remaining mismatches correspond to the × and △ entries in
the tables above. To measure again, run `python3 tests/conformance/run.py --cxx <compiler>`.

### Generated combinations

The cases above are chosen by hand. To look for what they miss, about 104,000 expressions and statements were generated
at random: every function and operator of both languages on scalars, components, swizzles, vectors, matrices and
literals of every element type. DXC and glslang gave the verdict and the type of the result, and shader-math had to
give both. The rules were first worked out on other sets, which
left 642 and 227; the rest was fixed from what this set showed.

| | Generated | Differ before | Differ now |
| --- | --- | --- | --- |
| HLSL | 52,216 | 6,039 (11.6%) | 477 (0.9%) |
| GLSL | 51,739 | 1,693 (3.3%) | 198 (0.4%) |

Not counted are the differences C++ leaves no choice about: operations on plain scalars and literals alone (`s * i` on
two C++ variables), C-style casts, `and` / `or`, and the implicit vector → scalar conversion. Nor are 124 calls
of HLSL `modf`, `frexp` and `sincos` whose output is larger than the input and of another element type
(`int4 e; modf(a2, e)`): DXC's front end lets them pass, but using the result gives invalid or undefined code or crashes
DXC, so shader-math rejects them. What is left:

- `?:` whose branches have different element types or sizes, or whose condition is a vector (most of the HLSL ones). The
  operator cannot be overloaded; use `select`. Two swizzles of the same type do work (`c ? v.xy : v.yx`),
  unless each repeats a component where the other does not (`c ? v.xxy : v.xyy`).
  Beware of plain C++ scalars, whose conversions cannot be changed: `c ? 1.5 : iv` takes the type of the vector and
  `c ? iv.x : s16` that of the scalar, which can cut the value without an error (`c ? u.x : 1` is an `int`). Write the
  type (`int2(1.5)` or `float2(iv)`)
- A plain `double` variable next to vectors counts as an unsuffixed literal, which has the same type in C++
  (`max(half3, d)`, GLSL `vec3 + d`, HLSL `v % d`). On the left of a compound assignment it can only be a variable, and
  stays a double (HLSL `d += a`). Between the opt-in syntax headers `double` is a class, so a variable is told from a literal
- GLSL float vectors with a 64-bit integer scalar (`v * n` with a `size_t`), and 64-bit integer vectors with a float
  literal, which shader-math accepts
- GLSL functions whose arguments are all plain scalars, one of them half and one an integer or a double, and the 8-bit
  `unpack8`
- The 16-bit bit casts take an int (`asfloat16(i)`), because C++ computes 16-bit operands in int
- Operators on two plain integer variables follow C++: 16-bit ones compute in int (`~w`, `-w`, `w - j` and `w - i` can be
  negative for a `uint16_t w`), and `u - l` of a `uint` and an `int64_t` is an `int64_t` where HLSL has a `uint64_t`. With a
  vector or a component on one side the type is the shader language's (`uv.x - l`)

### Shaders in use

The bodies of the functions in published shaders were compiled as they are, with only the syntax C++ does not have
rewritten around them (`out` parameters, semantics, `cbuffer`, `uniform`, array constructors) and stand-ins for textures
and built-in variables. The programs were put together as their engines do, with the features behind `#if` switched on in
several combinations. The shaders are not part of the repository. Counted without duplicates, on Apple Clang:

| | Functions | Statements | Compile |
| --- | --- | --- | --- |
| HLSL: DirectXTK12, MiniEngine (DirectX-Graphics-Samples), FidelityFX FSR | 1,247 | 6,244 | 1,235 functions |
| GLSL: webgl-noise, three.js, glTF-Sample-Renderer, filament, FidelityFX FSR | 1,511 | 11,690 | 1,508 functions |

g++ 14 rejects the same functions. One of them calls a function that FSR does not define. The others:

- Swizzles on scalars (`luma.xxx`; 8 functions), which C++ cannot express. Write `float3(luma, luma, luma)`, or
  `(float3)luma` in HLSL
- `?:` with a bool vector as the condition (3 functions), which HLSL 2021 rejects too. Write `select`
- A swizzle passed to an `out` or `inout` parameter of the shader's own function (`skin(pos.xyz)` where C++ has
  `void skin(vec3& p)`; 3 functions). With `skin(ext::ref(pos.xyz))` they compile

Two C++ rules needed small changes in the bodies: a variable cannot be initialized by the function it is
named after (`vec3 irradiance = irradiance(n);`), and `const float M_PI = ...` collides with the macro of `<math.h>` where
that defines it (not between the opt-in syntax headers, which undefine it). No function used a nested swizzle (`v.xyz.xy`).

Between the opt-in syntax headers, with `inout` left as it is written, 2,726 of the 2,733 compile: the scalar swizzles
work, and the vector conditions, the swizzles for `inout` and the undefined function remain.

1,419 of these functions use only their parameters. They were also run on 20 sets of ordinary random inputs, against the
output of DXC and glslang. 1,383 agree within a relative error of 0.1% (2% for half). The other 36 were checked by hand
and none is an error in shader-math: they are inputs whose result the languages leave undefined (`pow` of a negative
number or of 0, shifts beyond the width), cancellation, and hash and noise functions that magnify the last bit. Two more
functions index an array with the random input and were left out.
