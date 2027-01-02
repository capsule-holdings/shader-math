# shader-math

English | [日本語](README.ja.md)

A vector and matrix library compatible with HLSL / GLSL (C++20, header-only, SIMD): float, double and half vectors and matrices, and int / uint vectors.

The goal is to let you write an expression from a shader in a `.cpp` file with the same meaning. Because `operator*` has opposite meanings in HLSL (component-wise) and GLSL (matrix product), the public API is split into two namespaces.

```cpp
#include <shader_math/shader_math.hpp>

void hlsl_side() {
    using namespace hlsl;              // * is component-wise, the matrix product is mul()
    float3x3 a = {1,2,3, 4,5,6, 7,8,9};  // filled in row-major order
    float3x3 h = a * a;                // Hadamard (component-wise)
    float3x3 p = mul(a, a);            // matrix product
    float3   v = mul(float3(1,2,3), a);  // row vector × matrix
    if (all(h == h)) { /* comparison yields bool3x3; reduce with all()/any() */ }
}

void glsl_side() {
    using namespace glsl;              // * is the matrix product
    mat3 m = {1,4,7, 2,5,8, 3,6,9};    // filled in column-major order
    mat3 id(1.0f);                     // scalar ctor sets the diagonal = identity matrix
    vec3 mv = m * vec3(1,2,3);         // matrix × column vector
    mat3 h  = matrixCompMult(m, m);    // component-wise is a function
    if (m == m) { /* == is a scalar bool */ }
}
```

Do not bring both namespaces into the same scope with `using`: `lang_tag` collides, and the library is tested with one language per scope.
Operators and each language's functions (`frac`, `mix`, etc.) are found for that language's types even without `using` (ADL).
For this, each namespace has `hlsl::lang_tag` / `glsl::lang_tag`, which represent the language of the types, and they become visible through `using namespace`
(using them in the same scope as your own `lang_tag` makes the name ambiguous).

## Types

- Vectors: `hlsl::float2/3/4` and `glsl::vec2/3/4` (**distinct types**; the contents and the component-wise operations are the same).
  Conversion between them is explicit (`glsl::vec3(f)` / `hlsl::float3(v)`), and mixing them in an operation is a compile error
- Half vectors: `hlsl::half2/3/4` and `glsl::f16vec2/3/4` (also distinct types). The scalars are `hlsl::half` / `glsl::float16_t`
- Double vectors and matrices: `hlsl::double1/2/3/4`, `hlsl::double1x1`–`double4x4`, `glsl::dvec2/3/4` (`f64vec2/3/4`), `glsl::dmat2`–`dmat4x4` (`f64mat2`–`f64mat4x4`), and `glsl::float64_t` (distinct per language, explicit conversion across languages).
  HLSL converts between `double`, `float` and integers implicitly either way, rejects `%` / `%=` on doubles, keeps native double precision for arithmetic, comparisons, `abs` `sign` `min` `max` `clamp` `saturate` `rcp` `mad` `dot` `select` `mul` `transpose` `ext::inverse`, `fma` (double-only, exact single rounding), and `asdouble(lo, hi)` / 3-arg `asuint(d, lo, hi)`, and lowers other math/transcendental intrinsics and `determinant` through `float` (matching DXC): `sqrt(double3)` is a `float3`.
  GLSL widens implicitly from `float` and all integer widths (16 / 32 / 64 bits) to `double` (`dmat3 = mat3`, mixed `dvec`/`vec` and `dmat`/`mat` operations), keeps narrowing explicit, rejects transcendentals (`sin`, `exp`, `pow`, …) on `double` vectors (a plain C++ `double`, as in `glsl::pow(1.0 - v.x, 5.0)`, counts as a literal and computes in float), keeps native double precision for `floor` `ceil` `trunc` `round` `roundEven` `fract` `mod` `mix` `step` `smoothstep` `sqrt` `inversesqrt` `fma` `modf` `frexp` `ldexp` `determinant` `inverse` and geometry, and provides `packDouble2x32` / `unpackDouble2x32` and `doubleBitsToInt64` / `doubleBitsToUint64` / `int64BitsToDouble` / `uint64BitsToDouble`
- Other names of the same types: HLSL `dword3`, `min16float3`, `min10float3` (half), `min16int3`, `min12int3`, `min16uint3` (16-bit
  integers, as DXC treats them with `-enable-16bit-types`), and GLSL `f32vec3`, `f32mat3`, `i32vec3`, `u32vec3`, each with its scalar and other sizes
- Literal suffixes: HLSL `1.5h` (half), GLSL `7s` / `7us` (16-bit integers). These are the ones clang accepts; with gcc and MSVC,
  `1.5H`, and GLSL `7S`, `7US`, `1.5hf`, `1.5lf` work too. `7s` and `7us` need `using namespace shader_math::glsl::int16_literals;`, because `<chrono>` has the same suffixes
- One-component vectors (HLSL only): `float1`, `double1`, `half1`, `int1`, `uint1`, `bool1` and the 16- / 64-bit ones (`vector<T, 1>`). They
  are scalars spelled as vectors: they convert to and from their element type implicitly and take part in every operation as a
  scalar (`float1 + float3` is a `float3`), with `.x` / `.r`, `.xx` to `.xxxx` (not on `bool1`) and `[0]`. Two of them give
  one again (`float1 + float1` and `float1 + 1.0f` are a `float1`, which converts to `float`)
- Integer vectors: `hlsl::int2/3/4` / `uint2/3/4` and `glsl::ivec2/3/4` / `uvec2/3/4` (distinct types; the scalar aliases are
  `uint`, and `dword` in HLSL). Arithmetic wraps, and the cases the languages leave undefined give the same result on every backend:
  `x / 0` and `x % 0` give all bits set (`-1` for int), `INT_MIN / -1` wraps, shift counts are taken modulo 32, and float → int
  truncates with NaN → 0 and saturation ([docs/design/int_vectors.md](docs/design/int_vectors.md))
  - Operators: `+ - * / %` (truncating), `& | ^ ~`, `<< >>` (the count is an int / uint vector of the same width or an integer
    scalar; `>>` is arithmetic on int and logical on uint), comparisons as for float vectors, and in HLSL `!` (true where zero) and
    `scalar << vector`
  - **Each language's implicit conversions and mixed operands**: HLSL converts between int, uint and float either way
    (`float3 f = i;`, `int3 t = a;` truncates); GLSL only widens (int → uint, int / uint → float; `ivec3 t = a;` is an error).
    Mixed operands compute in float when one side is float and in uint for int with uint, in both languages (`int3 * 2.5` and
    `int3 + float3` are `float3`, `int3 + uint3` is `uint3`); a compound assignment keeps the left type, so it needs the implicit
    conversion back (HLSL `int3 += float3` truncates, GLSL `ivec3 += vec3` is an error). An integer scalar has its
    language's type: GLSL types every integer (`ivec3 * 2u` is a `uvec3`, `i16vec3 * 2` an `ivec3`, and `i16vec3 *= 2` is an
    error); HLSL types `2u` and a component (`int3 * 2u` is a `uint3`, compared and shifted as uint), while an unsuffixed
    literal takes the vector's type (`int16_t3 * 2` stays `int16_t3`; an `int` variable, which HLSL types, counts as such a
    literal here). The functions taking a scalar (`min`, `max`, `clamp`, HLSL `select` and `mul`) and HLSL's integer
    matrices follow the same rule (`clamp(ivec3, 0, 5u)` is a `uvec3`, `int3x3 * 2u` a `uint3x3`); between scalars alone
    an HLSL `int` stays an `int` (`max(k, s16)`, `v16.x * k`). clang warns where an `int` variable next to a 16-bit vector is cut:
    write `v16 * (int3)k`. In HLSL the floating-point functions
    take int vectors as float (`sqrt(int3)` is a `float3`). HLSL also converts bool ↔ int implicitly; the other language stays explicit.
    Constructors convert (`int3(a)`, `int4(i.xy, 2.9f, k)`)
  - Functions: `abs` `sign` (GLSL: int only) `min` `max` `clamp`; HLSL `dot` `mul(v, v)` `all` `any` `select` `asint` `asuint`
    `asfloat`; GLSL `equal` / `lessThan` / … `mix(x, y, bvec)` `floatBitsToInt` `floatBitsToUint` `intBitsToFloat`
    `uintBitsToFloat` (the argument converts as GLSL converts implicitly: `intBitsToFloat(i16vec3)`). In GLSL the
    floating-point functions that also have a `double` form (`sqrt`, `floor`, `length`, `normalize`, `dot`, …) do not take integer
    vectors; the ones without (`sin`, `exp`, `pow`, …) convert them to float, as GLSL does
  - Bit functions: HLSL `countbits` `firstbithigh` `firstbitlow` (uint results) and `reversebits` (the same integer type; a
    float or half argument converts to int); GLSL `bitCount` `findMSB` `findLSB` `bitfieldReverse` `bitfieldExtract`
    `bitfieldInsert` `uaddCarry` `usubBorrow` `umulExtended` `imulExtended`. On signed integers, `firstbithigh` / `findMSB`
    give the highest bit that differs from the sign bit, and -1 (`0xFFFFFFFF` in HLSL) where there is no such bit. A `bitfieldExtract` / `bitfieldInsert` field outside the 32 bits
    (undefined in GLSL) ends at bit 31, and negative offsets and counts count as 0
  - Packing: HLSL `f32tof16` / `f16tof32` (the binary16 bits in the low 16 bits of a uint); GLSL `packHalf2x16`
    `packUnorm2x16` `packSnorm2x16` `packUnorm4x8` `packSnorm4x8` and their `unpack*`. `f32tof16` rounds toward zero, as D3D12 does, and the
    GLSL functions to nearest even (GLSL leaves ties to the implementation); NaN packs as 0 in the unorm / snorm forms
- 16- and 64-bit integer vectors: HLSL `int16_t2`–`uint16_t4` and `int64_t2`–`uint64_t4`, GLSL `i16vec2`–`u16vec4` and
  `i64vec2`–`u64vec4` (with the scalar aliases `int16_t` … `uint64_t`). The operators, comparisons and `abs` `sign` `min` `max`
  `clamp` `dot` (HLSL) of the 32-bit vectors, wrapping at their own width (shift counts modulo 16 / 64, float → int saturating
  to the type's range). Mixed widths follow each language: HLSL takes the wider type, unsigned when either is (`uint16_t3 + int3`
  is a `uint3`); GLSL converts one side implicitly (`u16vec3 + ivec3` is an `ivec3`; `i64vec3 + vec3` does not compile). 16-bit
  lanes compute in 32 bits; 64-bit lanes one at a time. The bit functions count at the lane's width (HLSL `countbits`,
  `firstbithigh`, `firstbitlow`, `reversebits`; GLSL `bitCount`, `findMSB`, `findLSB`, which give a signed integer of the same
  width); GLSL's `bitfieldExtract` / `bitfieldInsert` / `bitfieldReverse` take 16-bit lanes as int. The 16-bit casts HLSL
  `asint16` `asuint16` `asfloat16` and GLSL `float16BitsToInt16` `float16BitsToUint16` `int16BitsToFloat16`
  `uint16BitsToFloat16`, and GLSL's `packInt2x16` `packUint2x16` `packInt4x16` `packUint4x16` `packInt2x32` `packUint2x32`
  `packFloat2x16` and their `unpack*` (the first component in the low bits). With half, 16-bit integers
  compute in half; in HLSL wider ones do as well
- Integer matrices (HLSL only; GLSL has none): `hlsl::int1x1`–`int4x4` and `uint1x1`–`uint4x4`. Component-wise operators
  (including `%`, bitwise operators and shifts), `mul` (wrapping), `transpose`, comparisons, `abs` `sign` `min` `max` `clamp`,
  and the implicit conversions and mixed operands of the integer vectors (`float3x3 f = im;`, `im + m` is a `float3x3`). The
  floating-point functions give float matrices (`sqrt(int3x3)` is a `float3x3`), and `determinant` converts to float.
  Matrices of every element type also compare with a scalar (`m > 1.0` is a `bool3x3`)
- Half matrices: `hlsl::halfRxC` and `glsl::f16matCxR` (as with float, **distinct types** with explicit conversion; the correspondence of non-square shapes is also the same as for float).
  `determinant` / `inverse` are also computed in half. Real fp16 underflows / overflows early, so do not pass ill-conditioned matrices
  - `sizeof(half3) == 8` (four packed binary16 values). As with `sizeof(float3) == 16`, this is **language compatibility, not GPU ABI compatibility**
  - **Mixed half / float arithmetic computes in float** (`half3 * float3` and `half3 * 2.0f` are `float3`). HLSL converts back implicitly (`half3 r = h * a;`); GLSL only widens (`vec3 r = h;`). An unsuffixed literal follows the language: HLSL `h * 2.0` stays `half3` (a `double` variable cannot be told from such a literal), GLSL `h * 2.0` is a `vec3`
  - Minimum compilers: gcc/clang need a `_Float16` that works in C++ (gcc 12+ / clang 15+ on x86, gcc 13+ on AArch64). MSVC, and clang-cl on x86, are supported with a software type that stores the bits. On unsupported compilers the half types are not defined (the float surface is unaffected)
  - On ARM targets, `arm_neon.h` defines a global `float16_t`, so an unqualified `float16_t` under `using namespace glsl` is ambiguous. Qualify it as `glsl::float16_t` or use `hlsl::half`. HLSL's `float16_t` is ambiguous in the same way under `using namespace hlsl`: write `half`; `float16_t3` and the other vector and matrix names are not affected
- Matrices: HLSL has all 16 shapes with R, C ∈ {1,2,3,4} (`float1x1`–`float4x4`, `double1x1`–`double4x4`, `half1x1`–`half4x4`, `int1x1`–`uint4x4`, `bool1x1`–`bool4x4`, `matrix<T, R, C>`); GLSL has all 9 shapes with C, R ∈ {2,3,4}. `hlsl::floatRxC` (stored by rows, row-major ctor) and `glsl::matCxR` (stored by columns, column-major ctor) are **distinct types**; conversion between them is explicit (for shapes with R, C ≥ 2)
- The correspondence swaps for non-square shapes: `float3x4` (3 rows, 4 columns) ≡ `mat4x3` (4 columns, 3 rows)
- Comparison results: `hlsl::bool1/2/3/4` and `glsl::bvec2/3/4` (distinct types), and `hlsl::boolRxC` (`matrix<bool, R, C>`). No implicit conversion to a scalar bool (except 1-component `bool1` / `bool1x1`). As an HLSL operand a bool counts as 0 or 1 (`a * b`, `b + b` is an int vector, `max(b, 0.5)`); GLSL has no arithmetic on them.
  They convert to and from numeric vectors (`float3(b)` gives 1 where true; `bool3(v)` / `bvec3(v)` are true where nonzero): implicitly in HLSL
  (`float3 f = b;`, `bool3 t = v;`), only through constructors in GLSL
- `hlsl::vector<T, N>` (`vector<float, 3>` = `float3`). Using `using namespace std` and `using namespace hlsl` in the same scope
  makes `vector` ambiguous, so qualify it as `std::vector`
  Bool vectors can be created with `bool3(true, false, true)` / `bool3(true)`, from numbers (`bool3(1, 0, 1)`) and from
  shorter vectors (`bool4(b, true)`); HLSL also allows `bool3 b = true;`.
  Components are read with `b[i]` and with swizzles (`b.x`, `b.zy`). A bool or another component can be assigned to `.x` and the like
  (`b.x = true`, `b.x = c.y`, `b[i] = true`; in HLSL also a number), and a bool vector to `.xy` and the like
- For the subset of types and operations that can be shared with Slang / HLSL, see [docs/slang_compat.md](docs/slang_compat.md)
  (checked in CI with the Slang cross-compilation harness)

## Language semantics compatibility table

Only the main differences are summarized here. The full list of types, constructors, component access, operators and built-in functions (what can be written,
what cannot, and why) is in [docs/compat_mapping.md](docs/compat_mapping.md).

| Item | hlsl:: | glsl:: |
| --- | --- | --- |
| `*` between matrices | component-wise (same shape only) | matrix product (matching inner dimensions enforced by the type) |
| Matrix product | `mul(a, b)` | `a * b` |
| Component-wise product | `a * b` | `matrixCompMult(a, b)` |
| Vector transform | `mul(v, m)` / `mul(m, v)` | `v * m` / `m * v` (same meaning) |
| Matrix ctor from a single scalar | splat to all elements | diagonal (`mat3(1.0)` = identity matrix) |
| Matrix-from-matrix ctor | shrink only (upper-left block) | grow (filled from the identity matrix) / shrink |
| `==` | component-wise bool matrix/vector | scalar bool that is true when all components are equal |
| `<` `>` `<=` `>=` | component-wise bool | not available for vectors (`lessThan()` etc.) |
| Component access | `m[row][col]`, `_m00`, `_11` (multi-element `_m00_m11` is opt-in, see below) | `m[col][row]` |
| swizzle | every combination of `.xyzw` `.rgba` (read and write) | same as hlsl, plus `.stpq` |
| Nested swizzle (`v.xy.yx`) | opt-in (see below) | same as hlsl |
| Scalar → vector | implicit conversion (`float3 v = 1.0f`) | constructor only (`vec3(1.0)`) |
| `.length()` | none | number of components (number of columns for a matrix) |
| Ctor mixing vectors and scalars | exact component count (`float2x2(v2, 3.0, 4.0)`, `float2x2 m = v4`) | only the last argument may have components left over (`vec3(v2, w2)`, `mat2(v4)`, `mat2(v3, v3)`) |
| Unary `+`, `++` / `--` | vectors and matrices | same as hlsl |
| Compound assignment | `%=` is also allowed | `v *= m` (square matrix) is also allowed |

`transpose` / `determinant` / `dot` / `cross` / `length` / `normalize` / `all` / `any` exist in both. `inverse` exists only in GLSL;
for HLSL matrices, use the extension `shader_math::ext::inverse(m)` (features that the language does not have are placed in `shader_math::ext` and are available only
when called qualified). `ext::identity<float4x4>()` and `ext::store(v, p)`, which writes the components to an array, are there too. `out` / `inout` parameters are C++ references, which a swizzle cannot bind to; pass it with
`shader_math::ext::ref`: `skin(ext::ref(pos.xyz))` for `void skin(vec3& p)`. The `hlsl::` / `glsl::` functions take only arguments of their own language (`hlsl::dot(glsl vector)` is an error).

## Restricted by design (undefined operations are compile errors)

- `float3x4 * float4x3` under `hlsl` → error (use `mul`)
- Mismatched inner dimensions `mat3 * mat4x2` under `glsl` → error
- `vec3 + vec4` under `glsl` → error (size conversion only through a ctor). HLSL truncates, as DXC does with a warning: `float3 + float4` is a `float3`, and
  `float3 v = f4;` and `mul(f4, m33)` compile. Widening is an error in both
- `if (a == b)` (hlsl) → error (reduce with `all()` / `any()`)
- `v.xx = ...` (writing to a swizzle with repeated components) → error
- Implicit conversion between `hlsl::matrix` ⇔ `glsl::matrix` or `hlsl::float3` ⇔ `glsl::vec3`, and operations mixing them → error (explicit only)
- `vec3 v = 1.0;` / `mat2(1.0, 2.0)` under `glsl` → error (write `vec3(1.0)`)

## Standard library integration (opt-in)

Adding `#include <shader_math/std.hpp>` lets you use the types together with the C++ standard library (this is a separate header because `shader_math.hpp`
does not pull in `<ostream>` / `<format>`).

```cpp
#include <shader_math/std.hpp>
using namespace hlsl;

std::cout << float3(1, 2, 3);              // (1, 2, 3). Swizzles (v.zyx) and bool3 can be printed too
std::format("{:.2f}", float2(1, 0.5f));    // (1.00, 0.50). The format spec applies to each component
auto [x, y, z] = v;                        // structured binding; with auto& the components can be modified
auto [row0, row1] = m;                     // matrices bind per m[i] (rows in hlsl, columns in glsl)
std::unordered_map<float3, int> ids;       // std::hash and std::equal_to (value equality over N components)
auto p = shader_math::load<float3>(ptr);   // reads N values from a float*
shader_math::store(m, ptr);                // matrices in constructor order (row-major in hlsl, column-major in glsl)
```

- Matrix output is also laid out per `m[i]`: hlsl prints `((row0), (row1))`, glsl prints `((col0), (col1))`
- `std::format` is available only where `<format>` exists (gcc 13+ etc.). half is printed and hashed as float
- `std::hash` / `std::equal_to` treat -0 and +0 as the same key, and NaN keys never match (the same as float keys)
- `std::tuple_size` and the like are specializations in std, so always include this header in translation units that use structured bindings or `std::hash`

## Shader syntax (opt-in)

Some of HLSL and GLSL cannot be written in plain C++. `hlsl_syntax_begin.hpp` / `glsl_syntax_begin.hpp` redefine a few words with
macros so that it can, and `syntax_end.hpp` puts them back. Nothing changes for code that does not include them.

```cpp
#include <shader_math/syntax.hpp>
namespace shaders {
using namespace shader_math::hlsl;
#include <shader_math/hlsl_syntax_begin.hpp>
float3 desaturate(in float3 c, float k) {
    float luma = dot(c, float3(0.2126, 0.7152, 0.0722));
    return lerp(c, luma.xxx, k);
}
void bend(inout float3 p, float t) {
    [unroll] for (int i = 0; i < 2; i++) p.x += p.y % t;
}
#include <shader_math/syntax_end.hpp>
}  // namespace shaders
```

| Shader code | Between the headers |
| --- | --- |
| `s.xxx`, HLSL `s % t`, GLSL `float(v)` | `float` is a class that has them. Functions and operators take it as they take `v.x`. So are `half` `min16float` `min10float` and GLSL's `float16_t` |
| `double d = 0.5; d * s` | `double` is a class as well, so `d * s` with a `float s` is a `double`. (C++ cannot tell a variable of its own `double` from the literal `0.5`, which has to be a `float` there) |
| `in float3 c` | `in` is nothing |
| `inout float3 p`, `out float s` | A reference. `f(v.x)` and HLSL `f(m._11)` work, but not with a bool; a swizzle or `v[i]` needs `f(ext::ref(v.xyz))`, and `inout float a[3]` does not compile |
| `inout Ray r` with a struct of the shader | Needs `struct Ray; SHADER_MATH_INOUT_TYPE(Ray);` before the function; without it, it does not compile |
| `precise`, `uniform`, interpolation qualifiers, HLSL `row_major` `column_major` `groupshared` `export` `unorm` `snorm`, GLSL `highp` `mediump` `lowp`, `precision highp float;`, `layout(...)`, `varying` `attribute` `shared` `invariant` | Ignored |
| HLSL `[unroll]` `[loop]` `[branch]` `[flatten]` `[fastopt]` `[forcecase]` `[numthreads(8, 8, 1)]` | Ignored. `[unroll(4)]` does not compile |
| HLSL `cbuffer C { ... }`, `tbuffer` | Its members are variables. `: register(b0)` does not compile |
| HLSL `float f = v;`, `float f = m;` | The first component, as in HLSL. From a swizzle write `float(v.xy)` |
| HLSL `interface I { ... };` | A struct: `struct S : I` works, calling a method through a parameter of type `I` does not |
| HLSL `this.a` | `(*this).a`. The C++ `this->a` does not compile |
| GLSL `bool(v)`, `a == b` with structs | The first component; member by member, up to 15 members and no arrays |
| GLSL variables named `new`, `delete`, `signed`, `char`, ... | Ordinary names (listed in `glsl_syntax_begin.hpp`), so C++ code between the headers cannot use the keywords |

- Include `syntax.hpp` with the other headers, outside every namespace, and no C++ header between begin and end (the C++ standard
  library does not allow a redefined `float`)
- `begin` goes at namespace scope: not inside a class or a function
- Give the shader code a namespace of its own, as above. The operators that make `v.x * 0.1` a shader `float` stay in that namespace after
  `syntax_end.hpp`, and C++ code there would need `float(v.x * v.y)` for `double d = v.x * v.y;` or `printf`
- `c ? s : 1.0` and `c ? s : dot(a, b)` work, but next to a half, a `uint` or a vector C++ finds no common type: write
  `c ? s : float(u)`, `c ? float3(s) : v`, `c ? v.xy : float2(0)`. The same holds for a variable next to `1.0f`, a C++ `float`: `c ? s : float(1.0f)`.
  What operators and functions give takes both (`c ? s * 2.0f : 0.0f`, `c ? dot(a, b) : 1.0f`)
- HLSL gives `?:` the larger type of its sides, and C++ would take the smaller one and lose the value. So `c ? v.x : h`, `c ? dv.x : s`,
  `c ? iv.x : b` and `c ? s * t : iv` do not compile: write `float(h)`, `double(s)`, `int(b)`, `float3(iv)`. `c ? v[0] : iv` and
  `c ? 0.5 : iv` compile and give an `int3`, and so does a longer vector or a bigger matrix on the other side (`c ? v4 : iv`).
  In GLSL `c ? dv.x : s` needs `double(s)`, and `c ? h : 0.1` needs `float(h)` with g++
- C++ leaves the order open in which it evaluates the arguments of a function and the two sides of an operator: g++ and MSVC can start
  on the right. This matters when one of them changes a variable that another one uses. `float3(rand(seed), rand(seed), rand(seed))`
  goes from left to right as in a shader (between the headers the constructors are macros for `float3{...}`). For
  `f(rand(seed), rand(seed))`, `rand(seed) - rand(seed)`, `s * next(s)` and `v.x * next(v)`, which give another value without an error,
  put the calls in statements of their own: `float a = rand(seed); float b = rand(seed);`
- `int i = s;` needs `int(s)`, and so does what is computed (`int i = v.x * 8.0;`). So does `v[0] = s` for a `v` of
  another element type (`v.x = s` works). HLSL's `floor` `ceil` `round` `trunc` convert, also with
  literals and with each other: `int i = clamp(floor(s) + 1, 0, 3);`
- A result has a type of its own, so `add(s, s * 2.0)` of a `template <typename T> T add(T a, T b)` needs `add<float>(s, s * 2.0)`
- `v[0] * 0.1` and `m[0][1] * 0.1` are C++'s own operators, which compute in `double`. Where the last digit counts (`frac(v[0] * 43758.5453)`),
  write `v.x`, `m._12` or `float(v[0])`. `v.x * 0.1` and `v.x < 0.1` compute in `float`, as `s * 0.1` does
  (with a half in HLSL, in half)
- An integer variable and a literal are C++'s as well: `i * 0.1` and `i > 16777216.0` with an `int i` compute in `double` (`iv.x * 0.1`
  in `float`). So does `(c ? v.x : 0.1) * 433.7`. Write `float(i)` and `c ? v.x : float(0.1)` where the last digit counts
- HLSL's `sqrt(i)`, `sin(i)` and so on of an integer variable give a C++ `float`, so `sin(i) * 43758.5453` computes in `double`: write
  `sin(float(i))`. `pow(i, 2.0)`, `fmod(i, 3)`, `atan2(i, 2)` and GLSL's functions give a shader `float`. As with what `floor` gives,
  `int n = pow(2, i);` works and `c ? pow(i, 2) : 0` does not: write `0.0`
- `c ? hv.x : 1` with a component of a half vector and an `int` does not compile. Write `c ? hv.x : half(1)`
- HLSL spreads the components of an initializer over an array or a struct, C++ gives one value to each element: `float a[4] = { v };`
  and `S s = { v, 1 };` with a `float4 v` and a struct of `float3` and `float` compile, take the first components of `v` for the first
  element and go on with the next value. Write `{ v.x, v.y, v.z, v.w }` and `{ v.xyz, v.w }`. Vectors and matrices are
  filled as in HLSL (`float2x2 m = { v };`)
- HLSL `(S)0` works while the first member takes a 0, so not with a struct as the first member (write `S{}`). `(S)1` sets the first
  member only: C++ leaves the others 0
- Integer variables are C++'s: a shift by 32 or more is undefined, two `int16_t` variables add up as `int` (write `int16_t(a + b)`; likewise `~w` and `-w` of a
  `uint16_t`), HLSL's `uint - int64_t` of two variables is signed (`uint64_t` in HLSL; with a vector or `v.x` it is), and
  `i > 0xfffffff0` with an `int i` compares as `uint`. An integer literal above `0x7fffffff` is negative in GLSL
  (`float(0xffffffff)` is -1) and positive in C++ and HLSL: write `0xffffffffu`, or `-1`
- With a double, `c ? d : 1.0` and `c ? d * s : 1.0` work. Write `c ? f(x) : double(1.0)` for a function `f` of the shader that returns a
  double, and in HLSL `c ? d : double(s)`, because both convert to each other there
- What C++ makes a plain `double` counts as a literal next to a `float`: `v[0] * v[1]`, `abs(v[0])`, `v[0]` of a `const` vector, and
  `(c ? d : 1.0) * s`. Write `v.x * v.y`, or `double(v[0])`, or put the value in a variable: `double r = c ? d : 1.0;`
- C++ code gets a `double` from a shader function (`double r = f(x);`). From a member or a variable it takes `static_cast<double>(o.r)`
- `vector<float, 3>` and `matrix<float, 3, 3>` are `float3` and `float3x3`, but a function template with a `vector<T, 3>` parameter does
  not deduce `T`
- A shader function overloaded for `float` and `float3` is ambiguous when called with a literal or `v.x` in HLSL. Write `f(float(2.0))`, or
  define `SHADER_MATH_SYNTAX_PLAIN_FLOAT` before `begin`: `float` and `double` stay the C++ types then (literals work, and there is no `s.xxx`)
- Overloaded for `float` and `int` (or `bool`), C++ takes the `int` one for what it knows as a plain number: `f(2.6)` and `f(v[0])` give `f(2)`
  without an error, and so does `f(2.0, 2.0)`. Write `f(float(2.6))` and `f(v.x)`, or define `SHADER_MATH_SYNTAX_PLAIN_FLOAT`, with which
  `f(v[0])` works and `f(2.6)` is an error. `f(iv.x)` is ambiguous (`f(int(iv.x))`). For `f(s, 3)` DXC takes the `int` one
  and C++ the `float` one
- Outside, such a function takes `float` arguments as usual, and its result converts to `float`. Not for an `out` or `inout float` (or `double`)
  parameter, which needs a variable declared between the headers
- A function of your own with the name of an intrinsic (`float round(float x)`) is called for `round(s)` and `round(v)`, but for `v.x`,
  `v.zyx`, `s * 2.0` and a mix such as `mod(v, v.x)` C++ can take the library's. Rename it after `begin`: `#define round my_round`. DXC
  itself takes the intrinsic, for every argument, when the parameters are the intrinsic's too
- A function of your own named `dot`, `length` or `distance` cannot be declared between the headers (the names are macros there
  that give the calls their shader type); a member or a variable of that name can
- `inout T a` in a function template does not compile (the types after `inout` are names of the library); write `T& a`
- The interpolation qualifier `sample` does not compile, because `sample` is an ordinary name in HLSL (`float3 sample(...)`). Write
  `#define sample` after `begin` if a shader uses the qualifier
- Between the headers, macros of the C library and of `<windows.h>` that shaders use as names of their own are not defined: `M_PI` and the
  like, `NAN`, `INFINITY`, `OVERFLOW`, `FLT_MAX`, `INT_MAX`, `near`, `far`, ... (listed in `detail/c_macros.hpp`). A shader declares them
  itself (`static const float M_PI = 3.14159;`), and after `end` they are the C ones again
- Words that only C++ reserves cannot name anything there: `concept`, `requires`, `constexpr`, `decltype`, `noexcept`, `nullptr`,
  `alignof`, `static_assert`, `thread_local`, `char16_t`, ..., nor can HLSL's `precise`
- HLSL's attribute names (`loop`, `branch`, `flatten`, `unroll`, `fastopt`, `forcecase`) cannot name a variable between the headers
- A GLSL `out` variable at global scope (`out vec4 fragColor;`) does not compile: `out` makes a reference. `in` and `uniform` ones do
- `out` and `inout` arguments are references, not copies written back at the end: a function that reads an `inout` argument after it
  wrote an `out` one sees the new value where the caller passed the same variable for both. (`in` arguments are copies.)

With and without these headers, a function template cannot deduce its type from a component or a swizzle: for
`template <typename T> T sq(T x)`, write `sq<float>(v.x)` and `sq<float2>(v.xy)`, which HLSL takes too. A constant of a
floating-point type in a struct (`static const float K = 2.0;`) needs C++'s `static constexpr float`, or a place outside the struct.

HLSL `and(a, b)` / `or(a, b)` do not need these headers but two compiler options for the whole program (gcc / clang):
`-fno-operator-names -DSHADER_MATH_NO_OPERATOR_NAMES`. GLSL `not(b)` is a real function then, and `!b` with a vector
is an error, as in GLSL.

C++ computes `1.0 / 3.0` in double, where a shader computes in float. gcc's `-fsingle-precision-constant` makes such literals `float`
(clang ignores it). The library compiles with it, but `syntax.hpp` does not,
and `half3 * 2.0` becomes a `float3`: an unsuffixed literal adapts to half only while C++ takes it for a `double`.

## SIMD

- NEON (AArch64) and SSE2 (x86-64) are first-class. Other architectures (RISC-V, etc.) build by falling back to a scalar 4-wide implementation with the same API
- `-DSHADER_MATH_FORCE_SCALAR=ON` forces scalar. CI runs all tests with both SIMD and scalar
- Boost is used header-only (ISA detection through Config / Predef; Predef 1.60+). If it is not installed,
  or if the system Predef is too old, CMake fetches it automatically

### Sub-features (compile time only, no runtime switching)

- `SHADER_MATH_HAS_FMA` — when FMA3 is detected, `ops::fmadd` becomes `_mm_fmadd_ps` (single rounding).
  Enabled by `__FMA__` on gcc/clang (e.g. `-march=x86-64-v3`) and by `/arch:AVX2` on MSVC
- `SHADER_MATH_HAS_SSE41` — when SSE4.1 is detected, `floor` / `ceil` / `trunc` / `roundEven` / `round` become
  `roundps` (one instruction). Other x86 targets go through an integer conversion.
  Enabled by `__SSE4_1__` on gcc/clang (e.g. `-march=x86-64-v2`) and by `/arch:AVX` or higher on MSVC. Results are bit-identical
  to libm (including signed zeros and NaN)
- `SHADER_MATH_HAS_F16C` — when F16C is detected (SSE2 backend on x86 only), widening half to f32 and narrowing it back
  each become one instruction (`vcvtph2ps` / `vcvtps2ph`). Enabled by `__F16C__` on gcc/clang (e.g. `-march=x86-64-v3`)
  and by `/arch:AVX2` on MSVC. Results are bit-identical to the plain scalar conversion (round to nearest even)
- `SHADER_MATH_HAS_AVX` — when AVX1 is detected, **and only together with FMA**, the float 4x4 matrix product internally
  packs 2 rows (2 columns in GLSL) into one YMM register (16 fmadds → 8 on YMM).
  The width of the public types does not change (`float4x4` stays four 128-bit registers), and results are bit-identical to the 128-bit path.
  AVX1 without FMA (Sandy/Ivy Bridge) stays at 128-bit. 2x2 / 3x3 / non-square also stay at 128-bit
- `SHADER_MATH_HAS_FP16` — when ARM FEAT_FP16 (`-march=armv8.2-a+fp16`) is detected, half arithmetic runs on a real
  16-bit vector ALU (`float16x4_t`, `fmla v.4h`).
  **On other hosts (x86 / scalar / older ARM), half widens the lanes to f32, computes, and narrows them back**.
  The widening / narrowing conversion is done four lanes at a time, with base instructions on ARMv8.0 (`vcvt_f32_f16` / `vcvt_f16_f32`) and with F16C or
  SSE2 integer operations on x86 (per lane on scalar).
  Rounding on this path matches neither a GPU half ALU nor native ARM (one f32 rounding is added per operation)
- The default baseline (SSE2 / ARMv8.0) is not raised. **Recommended**: `-march=x86-64-v3` (FMA + SSE4.1) on x86,
  and `-march=armv8.2-a+fp16` on ARM if you want faster half
- AVX-512 / ZMM / AVX512-FP16 are not supported (no plans to support them)
- Whether FMA is available changes the rounding of fmadd-type operations (fused = single rounding). The tests absorb this with tolerance comparisons

## Component-wise functions (intrinsics)

Component-wise functions on vectors (float / half). Scalar second / third arguments follow the same rules as operators
(a half vector with a `float` argument computes in float; in GLSL that call is an error, as below).
In HLSL the arguments may differ in width, element type and kind, as in the language: vectors are cut to the shortest,
scalars are splatted and bools count as 0 or 1 (`dot(v3, v4)`, `step(v, 0.5)`, `clamp(v, lo, 1.0)`, `max(v, b)`).
In GLSL, half next to `float` is ambiguous in the functions that have a `double` overload (`max(f16vec3, vec3)`),
and so an error as with glslang; `pow` and `atan` take it. Convert explicitly there. A 64-bit integer vector next to `float`,
and an int vector next to half, make those functions compute in `double` (`max(vec3, i64vec3)` is a `dvec3`), as glslang does.

They also work on scalars (`max(dot(n, l), 0.0)`, `saturate(v.x)`, `lerp(a, b, 0.5f)`). A call with no vector argument and
at least one float / double / half / one-component swizzle (`v.x`) / matrix element (`m._11`) argument becomes the scalar version,
and the other arguments are converted by the same rules as above (when a plain `double` literal like `0.5` is mixed with `float`,
the result stays `float`; all-double calls like `max(1.0, 2.0)` resolve to `double`). Internally it runs the vector version
on one lane, so rounding and edge-case handling are the same as for vectors. `dot` / `length` / `distance`,
`modf` / `frexp` / `sincos` (the output arguments are scalars too), `select(bool, a, b)` and `mix(x, y, bool)` can also be used on scalars.
`isnan` / `isinf` / `isfinite` / `isnormal` and the geometric functions `normalize` / `reflect` / `refract` / `faceforward` can also be used on scalars.
HLSL's `all` / `any` also take numeric vectors, matrices and scalars (they test for nonzero; NaN is nonzero). `select` can
choose between vectors with a scalar condition (`select(c, v, w)`). GLSL's `all` / `any` take bool vectors only.
Scalar `round` is the one exception: libc++ / MSVC declare a global `::round(float)` (which rounds .5 away from zero), so
an unqualified `round(x)` under `using namespace hlsl` is ambiguous and fails to compile. Write `hlsl::round(x)`

Component-wise application to matrices is **HLSL only** (HLSL intrinsics also take matrices, but GLSL's generic functions take only
genType = scalar / vector, so `abs(mat3)` under `glsl` is a compile error). The functions covered are
`abs` `sign` `floor` `ceil` `trunc` `round` `frac` `saturate` `sqrt` `rsqrt` `rcp` `exp` `exp2`
`log` `log2` `sin` `cos` `tan` `asin` `acos` `atan` `sinh` `cosh` `tanh` `radians` `degrees`,
`min` `max` `pow` `fmod` (matrix / scalar), `atan2`, `step` (`step(scalar, matrix)` is also allowed),
`lerp` (`t` is a matrix / scalar), `clamp`, `smoothstep`, `mad`, and `isnan` `isinf` `isfinite` `isnormal`
(which return `boolRxC`). Matrices of different shapes are cut to the part they share; the operators need one shape to contain the other
(`float2x3 + float3x2` is an error, as in HLSL).

- Both languages: `abs` `sign` `min` `max` `clamp` `step` `smoothstep` `floor` `ceil` `trunc`
  `round` `sqrt` `exp` `exp2` `log` `log2` `pow` `sin` `cos` `tan` `asin` `acos` `atan`
  `sinh` `cosh` `tanh` `radians` `degrees` `modf` `isnan` `isinf`
- Geometry (both languages): `distance` `reflect` `refract` `faceforward` (like `dot` `cross` `length`
  `normalize`, they return a scalar / vector)
- HLSL only: `lerp` `frac` `rcp` `rsqrt` `saturate` `atan2` `fmod` `mad` `isfinite` `isnormal` `sincos`
  `msad4` `AddUint64` `D3DCOLORtoUBYTE4`, the packed-byte functions `pack_u8` `pack_s8` `pack_clamp_u8` `pack_clamp_s8`
  `unpack_u8u32` `unpack_s8s32` `unpack_u8u16` `unpack_s8s16` `dot4add_u8packed` `dot4add_i8packed`, `dot2add`,
  `log10` `ldexp` (float exponent) `frexp` (returns the exponent as float) `select` (HLSL 2021) `dst` `lit`
  (`lit` takes scalar arguments and returns `float4`, as in HLSL), and `%` on float vectors / matrices (same as `fmod`)
- GLSL only: `mix` `fract` `inversesqrt` `roundEven` `atan(y, x)` `mod` `fma` `asinh` `acosh` `atanh`,
  `mix(x, y, bvec)` (y in the components where the selector is true), `frexp` / `ldexp` (the exponent is an int vector) (GLSL has no
  `saturate` / `rcp`, so they are not defined. The same holds in the other direction: names that do not exist in the language are compile errors)
- Not covered: HLSL 2021's
  `and()` / `or()` (they have the same names as the C++ alternative tokens `and` / `or`, so they need compiler options: see "Shader syntax". As in HLSL 2021,
  `&&` / `||` on bool vectors are not available either)

Semantic notes:

- `round` rounds .5 to even (`round(2.5) = 2`, `round(-0.5) = -0`). For HLSL this matches DXC's DXIL (`Round_ne`) and
  SPIR-V (`RoundEven`). GLSL leaves the direction of .5 to the implementation, so `glsl::round` is also the same as `roundEven`
- `sign` returns ints in HLSL (`sign(float3)` is an `int3`) and the type of its argument in GLSL
- `min` / `max` return the other operand when one is NaN (IEEE minNum / maxNum; the D3D rule). Therefore `saturate(NaN) = 0` and
  `clamp(NaN, lo, hi) = lo`. This is the same on every backend (GLSL leaves it undefined, so this behavior is within the spec)
- `rcp` / `rsqrt` / `inversesqrt` are exact versions that do not use the approximation instructions (`rcpps` / `rsqrtps`)
- Transcendental functions of vectors are computed with SIMD in double precision and rounded once, within 0.52 ulp. Scalars, the scalar backend and special arguments (zeros, infinities, NaN, sines of 2^20 and more) call libm, except for the fixed results of `log`, `log2`, `log10` and `atanh` outside their domains and of `pow` of zero, and for the functions of a scalar that the platform's libm takes longer for than SIMD (`atan2` and the hyperbolic functions, and others such as `exp2` and `log2` with MSVC and `tan` with glibc). `pow` of a negative base is NaN, as in shaders (they compute `exp2(y * log2(x))`), except for the exponent 2
- `select(c, a, b)` gives a in the components where c is true; `mix(x, y, bvec)` gives y where true (the argument order is reversed)
- `lerp` is `x + s*(y - x)` (the same as DXC's DXIL), and `mix` is `x*(1 - a) + y*a` (GLSL's defining formula; `mix(x, y, 1) = y` is
  exact regardless of the magnitudes of x and y). They differ only in rounding
- `hlsl::fmod` and `glsl::mod` **have different meanings**: `fmod` is based on trunc and the result has the sign of x
  (`fmod(-7, 3) = -1`); `mod` is based on floor and the result has the sign of y (`mod(-7, 3) = 2`)
- The two-argument arctangent is `atan2(y, x)` in HLSL and `atan(y, x)` in GLSL. In both, y comes first.
  With a zero y and a negative x, HLSL returns +π whatever the sign of the zero, as DXC's DXIL does; GLSL returns -π for -0
- `mad` / `fma` are fused (single rounding) if the backend has FMA, and are a multiply plus an add otherwise
  (neither language guarantees fusion unless `precise` is specified)
- `refract` returns the zero vector on total internal reflection (k < 0). `reflect` / `refract` assume the normal is normalized
- `modf(x, ip)` returns the fractional part, with the same sign as x, and stores the integer part in `ip`. For ±inf the fractional part is NaN in HLSL and ±0 in GLSL
- `frexp` returns the mantissa of |x| in HLSL, as DXC's DXIL does, and one with the sign of x in GLSL
- `isnan` / `isinf` / `isfinite` / `isnormal` return `bool2/3/4` (under `-ffast-math`, those of scalars are the C++ library's, which find neither NaN nor infinity)
- When using `<windows.h>` on Windows, `NOMINMAX` is required (it collides with the `min` / `max` macros)

## Migrating from 0.7

0.8 contains incompatible changes, all of them to match what DXC and glslang do. Update `find_package(shader_math 0.7)` to `0.8`.

Both languages:

- `pow` of a negative base is NaN, except for the exponent 2: `pow(float3(-2), 3.0)` was -8. Where the old result was meant, write
  the multiplication out or use `sign(x) * pow(abs(x), y)`. An unqualified `pow(s, t)` on two `float` variables still calls the C
  library's function with libc++ and MSVC and gives -8
- `step` with a NaN argument is 1; it was 0
- `c ? v.x : 1` has the type of the component; it was an `int`, so -2.25 became -2. For this, a component of a float or half vector or
  matrix no longer converts implicitly to other types (half still does to float and double). `int i = v.x`, `double d = v.x`,
  `half h = v.x` and passing `v.x` to an `int` parameter do not compile, although HLSL accepts them; write `int(v.x)`, `double(v.x)`,
  `half(v.x)`
- An integer scalar has its language's type (see the integer vectors above): `int3 * 2u` and `max(int3, 2u)` are unsigned vectors.
  In HLSL, `int3(-1) < 2u` is therefore false, and `>>` on the unsigned result is a logical shift

HLSL:

- `hlsl::matrix` takes HLSL's template arguments, `matrix<T, R, C>`; it was `matrix<R, C, T>`. `hlsl::matrix<3, 3>` becomes
  `hlsl::matrix<float, 3, 3>`; the `float3x3`-style aliases are unchanged
- `reversebits` on an int vector is an int vector; it was a uint vector
- The bit functions convert a float argument to int instead of uint, which changes negative values (`countbits(-2.0f)` is 31; it was 0)
- HLSL's implicit conversions apply, including the ones that lose data: `float3 v = v4;` drops a component without an error. A swizzle does so
  only in an assignment or a cast: write `float2 a = v.xy`, not `v.xyz`
- `sign` returns ints, as in HLSL; it returned the type of its argument. `sign(v) / 2` is therefore an integer division, and
  `auto s = sign(v)` is an `int3`

- `frexp` returns the mantissa without the sign of x, the fraction of `modf(±inf, ip)` is NaN (it was ±0), and `atan2` ignores the
  sign of a zero y (`atan2(-0.0, -1.0)` is +π; it was -π), gives π/2 for two zeros and NaN for two infinities, as DXC's DXIL does

GLSL:

- `pow(vec3, float)` does not compile, as in GLSL; write `pow(v, vec3(2.0))`
- `ivec3 *= 2u` does not compile, because the product is a `uvec3`
- `pow` of a component of a `float16_t` vector and a literal (`pow(h.x, 2.0)`) is a `float`; it was a `double`
- GLSL functions of a half scalar and an `int16_t` or `uint16_t` (`mod(h, i16)`, `dot(h, i16)`) compute in half; some computed in `float`
- `abs(uvec3)` does not compile, because GLSL has no unsigned overload and finds the call ambiguous
- `mix(v, 1.0, bvec)` does not compile, as in GLSL; write `mix(v, vec3(1.0), b)`

Deprecated in 0.8 and removed in 0.9 (both still work, with a compiler warning):

- `float4x4::identity()`; write `shader_math::ext::identity<float4x4>()`
- `v.store(p)`; write `shader_math::ext::store(v, p)`

New names can collide with your own declarations under `using namespace hlsl` / `using namespace glsl`: the double types
(`double3`, `dvec3`, `dmat3`, …), `int2x2`–`uint4x4` (HLSL), `float1`, `int1`, `float1x3`, … (HLSL), `int16_t2`–`uint64_t4` (HLSL),
`i16vec2`–`u64vec4` (GLSL), `f32tof16` / `f16tof32`, `dword3`, `min16float3`, `isnormal`, … (HLSL), `f32vec3`, `i32vec3`, … (GLSL), and `packHalf2x16`, `packUnorm4x8`, … (GLSL).

## Migrating from 0.6

0.7 adds the int / uint vectors. Code written for 0.6 compiles unchanged, except where the new names collide with your own
declarations under `using namespace hlsl` / `using namespace glsl`: `uint`, `dword` (HLSL), `int2`–`int4`, `uint2`–`uint4`,
`ivec2`–`ivec4`, `uvec2`–`uvec4`, and the integer functions (`asint`, `countbits`, `bitCount`, `findMSB`, `bitfieldExtract`, …).
A `uint` of your own that names a different type than `unsigned int` makes `uint` ambiguous; qualify one of them. Update
`find_package(shader_math 0.6)` to `0.7` (during 0.x, only the same minor version is compatible).

## Migrating from 0.5

0.6 contains incompatible changes (during 0.x, only the same minor version is compatible).

- `hlsl::float3` and `glsl::vec3` (and the half and bool vectors) became distinct types. Where they were mixed, convert explicitly
  (`glsl::vec3(f)`). `detail::fvec<N>` / `detail::bvec<N>` are now `fvec<N, T, Lg>` / `bvec<N, Lg>`
- GLSL no longer converts a scalar to a vector implicitly (`vec3 v = 1.0;` becomes `vec3 v = vec3(1.0);`)
- `.stpq` always exists on GLSL vectors and does not exist on HLSL vectors. The CMake option `SHADER_MATH_GLSL_STPQ` has been removed
- `hlsl::inverse` moved to `shader_math::ext::inverse` (HLSL has no `inverse`)
- The `hlsl::` / `glsl::` functions take only arguments of their own language (`hlsl::dot(glsl vector)` is an error). Operators and each language's
  functions are found by ADL without `using`

## Build and test

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
./build/sandbox                                        # playground
cmake -S . -B build-scalar -DSHADER_MATH_FORCE_SCALAR=ON  # force scalar
```

`-DSHADER_MATH_WARNINGS_AS_ERRORS=ON` turns warnings in the tests and samples (`-Wall -Wextra -Wpedantic` / `/W4`) into errors (always ON in CI).

### Using it from other projects (CMake)

The target is `shader_math::shader_math` with every method.

```cmake
# A) Subproject (add_subdirectory / FetchContent)
include(FetchContent)
FetchContent_Declare(shader_math
    GIT_REPOSITORY https://github.com/capsule-holdings/shader-math.git
    GIT_TAG v0.8.1)
FetchContent_MakeAvailable(shader_math)

# B) Installed package
#    point CMAKE_PREFIX_PATH at what cmake --install build --prefix <prefix> installed
find_package(shader_math 0.8 REQUIRED CONFIG)

target_link_libraries(app PRIVATE shader_math::shader_math)
```

- When it is included as a subproject, no test, sample or install rules are generated
  (this can be overridden with `SHADER_MATH_BUILD_TESTS` / `SHADER_MATH_INSTALL`)
- Boost (the Config / Predef headers) is not bundled with the package. It is searched for on the consumer side at `find_package` time;
  if it is not found, set `SHADER_MATH_BOOST_INCLUDE` (and also
  `SHADER_MATH_BOOST_PREDEF_INCLUDE` if Predef is in a different location)
- Forcing scalar: `-DSHADER_MATH_FORCE_SCALAR=ON` for a subproject; for an installed package,
  `set(SHADER_MATH_FORCE_SCALAR ON)` before `find_package`. In both cases the macro is attached to `shader_math::shader_math`,
  so it is consistent across all targets that link it (mixing SIMD and scalar translation units is an ODR violation).
  `SHADER_MATH_NESTED_SWIZZLE` / `SHADER_MATH_MATRIX_SWIZZLE(3)` are enabled the same way
- pkg-config: `<prefix>/share/pkgconfig/shader_math.pc` (`pkg-config --cflags shader_math`). Boost is
  included only when the package was installed using the system Boost (an automatically fetched Boost is not installed)
- During 0.x, versions are compatible only within the same minor version (`SameMinorVersion`)

Benchmarks: `./build/shader_math_bench` (SIMD) and `./build/shader_math_bench_scalar`
(scalar forced) compare ns / element for the main kernels (`--markdown` for table output, `--json` for
the github-action-benchmark format). CI runs them on `linux-x64-gcc` / `linux-x64-gcc-v3` / `linux-arm-gcc`
and shows the results in the job summary. The values from each push to `main` are accumulated on the `gh-pages` branch, and a graph of the trend
is published at <https://capsule-holdings.github.io/shader-math/bench/> (the values come from shared runners, so they are for reference only;
there is no pass/fail judgment).
Header compile time: `python3 bench/compile_time.py <compiler> [--markdown]` measures the front-end time of a translation unit that only
includes the library, for the default and for each opt-in macro. CI runs it on
`linux-x64-gcc` / `linux-x64-clang` and shows the results in the job summary (also for reference only).
In a project with many files, a precompiled header saves more than half of it in each of them:
`target_precompile_headers(app PRIVATE <shader_math/hlsl.hpp>)`.
Conformance to HLSL / GLSL: `python3 tests/conformance/run.py --cxx <compiler>` measures, for shader statements pasted as-is
into C++, the rate of agreement with DXC / glslang on what is accepted and what is rejected (not run in CI).
See [docs/conformance.md](docs/conformance.md) for details.

Demo: `-DSHADER_MATH_DEMO_SDLGPU=ON` builds a sample with SDL_GPU + FBX (ufbx) + CPU skinning
([examples/sdl_gpu_skinning/](examples/sdl_gpu_skinning/README.md)).

Requirements: C++20 (concepts). gcc 10+ / clang 14+ / MSVC 19.30+ / clang-cl / Apple Clang.
gcc 10 and clang 14 are checked in CI as the minimum versions (clang 11 to 12 hit internal compiler errors, and 13 produces false warnings).
Writing a struct as `Ray(o, d)` or `(Ray)0` in shader code is C++20 that clang has since version 16; before, write `Ray{o, d}` and `Ray{}`.
MSVC, clang-cl and Apple Clang are checked only at the CI runners' default versions.

## Known deviations (differences from HLSL/GLSL)

- **Multi-element matrix swizzles** (`_m00_m11` etc.) are **opt-in**. The single-element `_m00` to `_m33` / `_11` to `_44` are
  all supported by default (out-of-range ones are a compile error when used). `SHADER_MATH_MATRIX_SWIZZLE` enables 2-element ones
  (`m._m00_m11`, `m._41_42`), and `SHADER_MATH_MATRIX_SWIZZLE3` also enables 3-element ones (`m._m30_m31_m32`).
  Both are limited to the range of the matrix's shape, and those without repeated elements are writable. There are no 4-element ones (write `m[3]` for a row, and
  `float4(m._m00, m._m11, m._m22, m._m33)` otherwise). Because the member declarations multiply combinatorially,
  in `bench/compile_time.py` (a translation unit that uses every vector and matrix type of both languages) 2-element costs about 1.2x, and 3-element costs
  about 3x on both gcc and clang
- **Nested swizzles** (`v.xy.yx`, `v.xyz.zx`) are **opt-in**: defining `SHADER_MATH_NESTED_SWIZZLE`
  enables reads only, on 2- and 3-component swizzles (also `.stpq` in GLSL). Nesting on a 4-component swizzle
  (`v.wzyx.xy`) and writing to a nested swizzle are not available (write `float4(v.wzyx).xy`). Because the member declarations
  multiply combinatorially, enabling it makes the front-end time of a translation unit that uses every vector type about 2x on gcc
  and about 3x on clang (measured with `bench/compile_time.py`). This is why it is disabled by default
- GLSL's `not(b)` works because C++ reads it as `!(b)`; `!b` on a `bvec`, which GLSL rejects, therefore compiles too
- `v.x` is a proxy type (when passing it directly to variadic arguments, write `float(v.x)`: `printf("%f", v.x)` compiles with a warning and prints something else)
- A component of a float, double, half or 64-bit integer vector converts implicitly only to its own type (half also to float and
  double). Write `int i = int(v.x)`, `half(v.x)` and `double(v.x)`. If it converted to `int`, C++ would make `c ? v.x : 1` an `int` and
  cut the value
- The covered types are float, double and half (vectors and matrices), 16- / 32- / 64-bit int / uint vectors, and HLSL's 32-bit int / uint and bool matrices (all 1..4 × 1..4 shapes).
  16- / 64-bit integer matrices, 8-bit integers (GLSL's `int8_t`, `u8vec4`, …) and GPU-only features (textures, derivatives, atomics) are out of scope
- Language-compatible, not memory-ABI-compatible (`sizeof(float3) == 16`; this is unrelated to constant buffer packing)
- Component access and swizzles are implemented with type punning through a union with the SIMD register.
  This is undefined behavior in ISO C++ and depends on how gcc / clang / MSVC handle it in practice (on gcc / clang the proxy types
  are marked `may_alias`; verified in every CI configuration).
  For this reason the types cannot be used in `constexpr`. See [CONTEXT.md](CONTEXT.md) for details
- `floatN` (N < 4) and matrix rows / columns are stored in 4-lane registers, and **the values of lanes N and above are unspecified**
  (they may contain NaN / Inf as a result of scalar operations or division). Results are always determined only by the valid N lanes.
  Shader languages have no 4th component either, so there is no semantic difference, but in environments that trap floating-point exceptions
  (`feenableexcept` etc.), these unspecified lanes can raise exceptions

## Cross-checking against GLSL

The `glsl` surface is checked against the results of compiling the same expressions to SPIR-V with glslang and running them on Vulkan (lavapipe)
(column-major ctor, `mat3(1.0)` = identity matrix, `*` = matrix product, floor-based `mod`, etc.).
See [docs/glsl_interop.md](docs/glsl_interop.md) for how to run it and what it covers.

## Cross-checking against DXC

In addition to Slang, the HLSL surface is also checked with DXC, the official HLSL compiler, in two ways: compiling to SPIR-V with DXC and running on lavapipe,
and compiling to DXIL on Windows and running on D3D12 WARP. `frexp` / `dst`, which cannot be checked with Slang,
are also checked here. See the DXC section of [docs/slang_compat.md](docs/slang_compat.md) for details.

## Cross-checking against Slang

A harness in `tests/interop/` builds and runs the same expression source with both Slang (`slangc -target cpp`, run on the CPU) and shader-math
and compares the numeric results. For the table of the shareable subset,
exclusions and semantic differences, see [docs/slang_compat.md](docs/slang_compat.md).

```bash
cmake -S . -B build-interop -DCMAKE_BUILD_TYPE=Release \
  -DSHADER_MATH_INTEROP_SLANG=ON -DSHADER_MATH_SLANG_DIR=<extracted-slang-release-dir>
cmake --build build-interop
ctest --test-dir build-interop -R slang_interop --output-on-failure
```

## License

[MIT](LICENSE)
