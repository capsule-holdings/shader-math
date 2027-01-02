# shader-math

[English](README.md) | 日本語

正本は英語版の README.md。この日本語版は追従が遅れることがある。

HLSL / GLSL 互換のベクトル・行列ライブラリ（C++20、ヘッダオンリー、SIMD）。float / double / half のベクトルと行列、int / uint のベクトルを扱う。

シェーダに書いた式を、そのままの意味で `.cpp` に書けることを目的とする。`operator*` の意味が HLSL（成分ごと）と GLSL（行列積）で逆であるため、公開 API を二重名前空間に分離している。

```cpp
#include <shader_math/shader_math.hpp>

void hlsl_side() {
    using namespace hlsl;              // * は成分ごと、行列積は mul()
    float3x3 a = {1,2,3, 4,5,6, 7,8,9};  // 行優先で埋まる
    float3x3 h = a * a;                // Hadamard（成分ごと）
    float3x3 p = mul(a, a);            // 行列積
    float3   v = mul(float3(1,2,3), a);  // 行ベクトル × 行列
    if (all(h == h)) { /* 比較は bool3x3、all()/any() で還元 */ }
}

void glsl_side() {
    using namespace glsl;              // * が行列積
    mat3 m = {1,4,7, 2,5,8, 3,6,9};    // 列優先で埋まる
    mat3 id(1.0f);                     // スカラー ctor は対角 = 単位行列
    vec3 mv = m * vec3(1,2,3);         // 行列 × 列ベクトル
    mat3 h  = matrixCompMult(m, m);    // 成分ごとは関数
    if (m == m) { /* == はスカラー bool */ }
}
```

同一スコープに両方の名前空間を `using` しないこと。`lang_tag` が衝突するうえ、テストは1つのスコープに1つの言語という使い方で行っている。
演算子と各言語の関数（`frac`、`mix` など）は、その言語の型に対しては `using` なしでも見つかる（ADL）。
そのために各名前空間に型の言語を表す `hlsl::lang_tag` / `glsl::lang_tag` があり、`using namespace` で見える
（自前の `lang_tag` と同じスコープで使うと曖昧になる）。

## 型

- ベクトル: `hlsl::float2/3/4` と `glsl::vec2/3/4`（**別型**。中身と成分ごとの演算は同じ）。
  相互変換は explicit（`glsl::vec3(f)` / `hlsl::float3(v)`）で、混ぜた演算はコンパイルエラー
- half ベクトル: `hlsl::half2/3/4` と `glsl::f16vec2/3/4`（同じく別型）。スカラーは `hlsl::half` / `glsl::float16_t`
- double ベクトルと行列: `hlsl::double1/2/3/4`、`hlsl::double1x1`〜`double4x4`、`glsl::dvec2/3/4`（`f64vec2/3/4`）、`glsl::dmat2`〜`dmat4x4`（`f64mat2`〜`f64mat4x4`）、`glsl::float64_t`（言語ごとに別型、言語間の変換は explicit）。
  HLSL は `double`・`float`・整数の間を双方向に暗黙変換し、double への `%` / `%=` をエラーとし、算術・比較・`abs` `sign` `min` `max` `clamp` `saturate` `rcp` `mad` `dot` `select` `mul` `transpose` `ext::inverse`・`fma`（double 専用、単一丸め）・`asdouble(lo, hi)` / 3 引数 `asuint(d, lo, hi)` を double 精度のまま計算し、その他の数学/超越関数と `determinant` は DXC と同じく `float` 経由で計算する（`sqrt(double3)` は `float3`）。
  GLSL は `float` および全整数幅（16 / 32 / 64 ビット）から `double` への拡幅のみ暗黙変換し（`dmat3 = mat3`、`dvec`/`vec` や `dmat`/`mat` の混在演算）、縮小は明示のみ、超越関数（`sin`、`exp`、`pow` など）は double ベクトルをエラーとし（C++ のただの `double` は、`glsl::pow(1.0 - v.x, 5.0)` のようにリテラルとみなして float で計算する）、`floor` `ceil` `trunc` `round` `roundEven` `fract` `mod` `mix` `step` `smoothstep` `sqrt` `inversesqrt` `fma` `modf` `frexp` `ldexp` `determinant` `inverse`・幾何関数を double 精度のまま計算する。さらに `packDouble2x32` / `unpackDouble2x32` と `doubleBitsToInt64` / `doubleBitsToUint64` / `int64BitsToDouble` / `uint64BitsToDouble` を提供する
- 同じ型の別名: HLSL の `dword3`、`min16float3`、`min10float3`（half）、`min16int3`、`min12int3`、`min16uint3`（16 ビット整数。DXC の
  `-enable-16bit-types` と同じ扱い）、GLSL の `f32vec3`、`f32mat3`、`i32vec3`、`u32vec3`。それぞれスカラーとほかの大きさもある
- リテラルの接尾辞: HLSL の `1.5h`（half）、GLSL の `7s` / `7us`（16 ビット整数）。clang が受け付けるのはこれだけで、gcc と MSVC では
  `1.5H` と GLSL の `7S`、`7US`、`1.5hf`、`1.5lf` も使える。`7s` と `7us` には `using namespace shader_math::glsl::int16_literals;` が要る（`<chrono>` に同じ接尾辞があるため）
- 1 成分のベクトル（HLSL のみ）: `float1`、`double1`、`half1`、`int1`、`uint1`、`bool1` と 16 / 64 ビットのもの（`vector<T, 1>`）。ベクトルの
  綴りをしたスカラーで、要素型とは双方向に暗黙変換し、どの演算にもスカラーとして加わる（`float1 + float3` は `float3`）。
  `.x` / `.r`、`.xx`〜`.xxxx`（`bool1` を除く）、`[0]` で読める。1成分どうしの結果も1成分（`float1 + float1` と `float1 + 1.0f` は `float1` で、`float` に変換できる）
- 整数ベクトル: `hlsl::int2/3/4` / `uint2/3/4` と `glsl::ivec2/3/4` / `uvec2/3/4`（別型。スカラーの別名は `uint`、HLSL は
  `dword` も）。算術は折り返し、言語が未定義とする場合も全バックエンドで同じ結果になる: `x / 0` と `x % 0` は全ビット 1
  （int では `-1`）、`INT_MIN / -1` は折り返し、シフト量は 32 で割った余り、float → int は 0 方向への切り捨てで NaN → 0、
  範囲外は飽和（[docs/design/int_vectors.md](docs/design/int_vectors.md)）
  - 演算子: `+ - * / %`（切り捨て）、`& | ^ ~`、`<< >>`（シフト量は同じ幅の int / uint ベクトルか整数スカラー。`>>` は int で
    算術、uint で論理）、比較は float ベクトルと同じ。HLSL では `!`（0 の成分が真）と `スカラー << ベクトル` も
  - **各言語の暗黙変換と混在演算**: HLSL は int / uint / float の間を双方向に変換する（`float3 f = i;`、`int3 t = a;` は切り捨て）。
    GLSL は拡げる方向だけ（int → uint、int / uint → float。`ivec3 t = a;` はエラー）。混在した演算は両言語とも、片方が float なら
    float、int と uint なら uint で計算する（`int3 * 2.5` と `int3 + float3` は `float3`、`int3 + uint3` は `uint3`）。複合代入は
    左辺の型のままなので、戻す方向の暗黙変換が要る（HLSL の `int3 += float3` は切り捨て、GLSL の `ivec3 += vec3` はエラー）。
    整数のスカラーはその言語での型を持つ: GLSL はすべての整数に型がある（`ivec3 * 2u` は `uvec3`、`i16vec3 * 2` は `ivec3`、
    `i16vec3 *= 2` はエラー）。HLSL は `2u` と成分に型があり（`int3 * 2u` は `uint3` で、比較もシフトも uint として行う）、
    接尾辞の無いリテラルはベクトルの型になる（`int16_t3 * 2` は `int16_t3` のまま。HLSL では型を持つ `int` の変数も、ここでは
    そのリテラルとして扱う）。スカラーを取る関数（`min`、`max`、`clamp`、HLSL の `select` と `mul`）と HLSL の整数行列も
    同じ規則に従う（`clamp(ivec3, 0, 5u)` は `uvec3`、`int3x3 * 2u` は `uint3x3`）。
    スカラーだけの呼び出しでは、HLSL の `int` は `int` のまま（`max(k, s16)`、`v16.x * k`）。16 ビットの
    ベクトルの隣で `int` の変数が切り詰められる所では clang が警告するので、`v16 * (int3)k` と書く。
    HLSL では浮動小数点の関数が int ベクトルを float として受け取る（`sqrt(int3)` は `float3`）。HLSL は bool ↔ int も
    暗黙変換する。もう一方の言語との変換は明示的なまま。コンストラクタは変換する（`int3(a)`、`int4(i.xy, 2.9f, k)`）
  - 関数: `abs` `sign`（GLSL は int のみ）`min` `max` `clamp`、HLSL の `dot` `mul(v, v)` `all` `any` `select` `asint` `asuint`
    `asfloat`、GLSL の `equal` / `lessThan` / … `mix(x, y, bvec)` `floatBitsToInt` `floatBitsToUint` `intBitsToFloat`
    `uintBitsToFloat`（引数は GLSL の暗黙変換どおりに変換する: `intBitsToFloat(i16vec3)`）。GLSL では、`double` 用もある浮動小数点の関数（`sqrt`、
    `floor`、`length`、`normalize`、`dot` など）は整数ベクトルを取らない。`double` 用の無いもの（`sin`、`exp`、`pow` など）は、GLSL と同じく float に変換する
  - ビット関数: HLSL の `countbits` `firstbithigh` `firstbitlow`（結果は uint）と `reversebits`（同じ整数型。float や half の
    引数は int に変換）、GLSL の `bitCount` `findMSB` `findLSB` `bitfieldReverse` `bitfieldExtract` `bitfieldInsert`
    `uaddCarry` `usubBorrow` `umulExtended` `imulExtended`。符号付き整数の `firstbithigh` / `findMSB` は符号ビットと違う最上位
    ビットの位置で、無ければ -1（HLSL では `0xFFFFFFFF`）。`bitfieldExtract` / `bitfieldInsert` の 32 ビットをはみ出すフィールド（GLSL では未定義）は
    ビット 31 で終わり、負のオフセットとビット数は 0 として扱う
  - パック: HLSL の `f32tof16` / `f16tof32`（uint の下位 16 ビットに binary16 のビット）、GLSL の `packHalf2x16`
    `packUnorm2x16` `packSnorm2x16` `packUnorm4x8` `packSnorm4x8` とそれぞれの `unpack*`。丸めは最近接偶数（GLSL は中間値の
    扱いを実装に任せている）。unorm / snorm の形では NaN を 0 として詰める
- 16 / 64 ビットの整数ベクトル: HLSL の `int16_t2`〜`uint16_t4` と `int64_t2`〜`uint64_t4`、GLSL の `i16vec2`〜`u16vec4` と
  `i64vec2`〜`u64vec4`（スカラーの別名 `int16_t` 〜 `uint64_t` も）。32 ビットのベクトルと同じ演算子・比較・`abs` `sign` `min` `max`
  `clamp` `dot`（HLSL）を、それぞれの幅で折り返して計算する（シフト量は 16 / 64 で割った余り、float → int は型の範囲で飽和）。
  幅の混在は各言語に従う: HLSL は幅の広いほうで、どちらかが符号なしなら符号なし（`uint16_t3 + int3` は `uint3`）、GLSL は片方を暗黙変換
  する（`u16vec3 + ivec3` は `ivec3`、`i64vec3 + vec3` はコンパイルエラー）。16 ビットのレーンは 32 ビットで、64 ビットのレーンは
  1 つずつ計算する。ビット関数はレーンの幅で数える（HLSL の `countbits`、`firstbithigh`、`firstbitlow`、`reversebits`、GLSL の
  `bitCount`、`findMSB`、`findLSB`。GLSL の結果は同じ幅の符号付き整数）。GLSL の `bitfieldExtract` / `bitfieldInsert` /
  `bitfieldReverse` は 16 ビットのレーンを int として受け取る。16 ビットのキャストとして HLSL の `asint16` `asuint16` `asfloat16`
  と GLSL の `float16BitsToInt16` `float16BitsToUint16` `int16BitsToFloat16` `uint16BitsToFloat16`、GLSL のパックとして
  `packInt2x16` `packUint2x16` `packInt4x16` `packUint4x16` `packInt2x32` `packUint2x32` `packFloat2x16` とそれぞれの
  `unpack*`（最初の成分が下位ビット）。half と混ぜると、16 ビットの整数は half で計算する。HLSL ではそれより広い整数も half で計算する
- 整数行列（HLSL のみ。GLSL には無い）: `hlsl::int1x1`〜`int4x4` と `uint1x1`〜`uint4x4`。成分ごとの演算子（`%`、ビット演算、
  シフトを含む）、`mul`（折り返し）、`transpose`、比較、`abs` `sign` `min` `max` `clamp`、整数ベクトルと同じ暗黙変換と混在演算
  （`float3x3 f = im;`、`im + m` は `float3x3`）。浮動小数点の関数は float の行列を返し（`sqrt(int3x3)` は `float3x3`）、
  `determinant` は float に変換して計算する。どの要素型の行列もスカラーと比較できる（`m > 1.0` は `bool3x3`）
- half 行列: `hlsl::halfRxC` と `glsl::f16matCxR`（float と同じく**別型**・explicit 変換。非正方の形対応も float と同一）。
  `determinant` / `inverse` も half のまま計算する。真の fp16 は underflow / overflow が早いので、条件の悪い行列を渡さないこと
  - `sizeof(half3) == 8`（4×binary16 パック）。`sizeof(float3) == 16` と同様、**言語互換であり GPU ABI ではない**
  - **half と float を混ぜた演算は float で計算する**（`half3 * float3` と `half3 * 2.0f` は `float3`）。HLSL は戻す方向も暗黙変換し（`half3 r = h * a;`）、GLSL は拡げる方向だけ（`vec3 r = h;`）。接尾辞の無いリテラルは言語に従う: HLSL の `h * 2.0` は `half3` のまま（`double` の変数はこのリテラルと区別できない）、GLSL の `h * 2.0` は `vec3`
  - コンパイラ下限: gcc/clang は C++ で使える `_Float16` が必要（x86 では gcc 12+ / clang 15+、AArch64 では gcc 13+）。MSVC と x86 の clang-cl はビット格納のソフトウェア型で対応。未対応コンパイラでは half 型群は定義されない（float 面は無影響）
  - ARM ターゲットでは `arm_neon.h` がグローバル `float16_t` を定義するため、`using namespace glsl` 下の非修飾 `float16_t` は曖昧になる。`glsl::float16_t` と修飾するか `hlsl::half` を使う。HLSL の `float16_t` も `using namespace hlsl` の下で同じく曖昧になるので、`half` と書く。`float16_t3` などベクトルと行列の名前には影響しない
- 行列: HLSL は R,C ∈ {1,2,3,4} の全16形（`float1x1`〜`float4x4`、`double1x1`〜`double4x4`、`half1x1`〜`half4x4`、`int1x1`〜`uint4x4`、`bool1x1`〜`bool4x4`、`matrix<T, R, C>`）、GLSL は C,R ∈ {2,3,4} の全9形。`hlsl::floatRxC`（行格納・行優先 ctor）と `glsl::matCxR`（列格納・列優先 ctor）は **別型**、相互変換は explicit（R,C ≥ 2 の形）
- 対応関係は非正方で入れ替わる: `float3x4`（3行4列）≡ `mat4x3`（4列3行）
- 比較結果: `hlsl::bool1/2/3/4` と `glsl::bvec2/3/4`（別型）、`hlsl::boolRxC`（`matrix<bool, R, C>`）。スカラーの bool への暗黙変換なし（1成分の `bool1` / `bool1x1` を除く）。HLSL の演算では bool を 0 か 1 として扱う（`a * b`、`b + b` は int ベクトル、`max(b, 0.5)`）。GLSL には bool の算術は無い。
  数値のベクトルと変換できる（`float3(b)` は真で 1、`bool3(v)` / `bvec3(v)` は 0 以外で真）。HLSL では暗黙に変換し
  （`float3 f = b;`、`bool3 t = v;`）、GLSL ではコンストラクタだけ
- `hlsl::vector<T, N>`（`vector<float, 3>` = `float3`）。`using namespace std` と `using namespace hlsl` を同じスコープで
  使うと `vector` が曖昧になるので、`std::vector` と修飾する
  `bool3(true, false, true)` / `bool3(true)`、数値（`bool3(1, 0, 1)`）、短いベクトル（`bool4(b, true)`）から
  作れる。HLSL は `bool3 b = true;` も可。
  成分は `b[i]` と swizzle（`b.x`、`b.zy`）で読む。`.x` などへは bool か別の成分を代入できる
  （`b.x = true`、`b.x = c.y`、`b[i] = true`。HLSL では数値も可）。`.xy` などへは bool ベクトルを代入できる
- Slang / HLSL と共有できる型・演算のサブセットは [docs/slang_compat.md](docs/slang_compat.md) 参照
  （Slang との相互コンパイル検証ハーネスで CI 照合済み）

## 言語セマンティクスの互換表

主な違いだけをまとめる。型・コンストラクタ・成分アクセス・演算子・組み込み関数の全項目（書けるもの、
書けないものとその理由）は [docs/compat_mapping.md](docs/compat_mapping.md)。

| 項目 | hlsl:: | glsl:: |
| --- | --- | --- |
| 行列同士の `*` | 成分ごと（同形のみ） | 行列積（内次元一致を型で強制） |
| 行列積 | `mul(a, b)` | `a * b` |
| 成分ごと積 | `a * b` | `matrixCompMult(a, b)` |
| ベクトル変換 | `mul(v, m)` / `mul(m, v)` | `v * m` / `m * v`（同じ意味） |
| スカラー1つの行列 ctor | 全成分 splat | 対角（`mat3(1.0)` = 単位行列） |
| 行列⇔行列 ctor | 縮小のみ（左上切り出し） | 拡大（単位行列で補完）/ 縮小 |
| `==` | 成分ごと bool 行列/ベクトル | 全成分一致のスカラー bool |
| `<` `>` `<=` `>=` | 成分ごと bool | ベクトルには無し（`lessThan()` 等） |
| 成分アクセス | `m[row][col]`, `_m00`, `_11`（複数成分 `_m00_m11` はオプトイン、下記） | `m[col][row]` |
| swizzle | `.xyzw` `.rgba` 全組み合わせ（読み書き） | 同左と `.stpq` |
| swizzle の重ねがけ（`v.xy.yx`） | オプトイン（下記） | 同左 |
| スカラー → ベクトル | 暗黙に変換（`float3 v = 1.0f`） | コンストラクタのみ（`vec3(1.0)`） |
| `.length()` | 無し | 成分数（行列は列数） |
| ベクトル・スカラーを混ぜた ctor | 成分数ちょうど（`float2x2(v2, 3.0, 4.0)`、`float2x2 m = v4`） | 最後の引数だけ余ってよい（`vec3(v2, w2)`、`mat2(v4)`、`mat2(v3, v3)`） |
| 単項 `+`、`++` / `--` | ベクトル・行列 | 同左 |
| 複合代入 | `%=` も可 | `v *= m`（正方行列）も可 |

`transpose` / `determinant` / `dot` / `cross` / `length` / `normalize` / `all` / `any` は両方にある。`inverse` は GLSL のみで、
HLSL の行列には拡張の `shader_math::ext::inverse(m)` を使う（言語に無い機能は `shader_math::ext` に置き、修飾して呼んだときだけ
使えるようにしている）。`ext::identity<float4x4>()` と、成分を配列へ書く `ext::store(v, p)` もここにある。`out` / `inout` 引数は C++ の参照で書くが、スウィズルは参照に渡せないので、`shader_math::ext::ref` で包む
（`void skin(vec3& p)` に `skin(ext::ref(pos.xyz))`）。`hlsl::` / `glsl::` の関数は自分の言語の引数だけを取る（`hlsl::dot(glsl のベクトル)` はエラー）。

## Restrict 設計（未定義の演算はコンパイルエラー）

- `hlsl` の `float3x4 * float4x3` → エラー（`mul` を使う）
- `glsl` の内次元不一致 `mat3 * mat4x2` → エラー
- `glsl` の `vec3 + vec4` → エラー（サイズ変換は ctor のみ）。HLSL は、DXC が警告付きでするのと同じく切り詰める: `float3 + float4` は `float3` で、
  `float3 v = f4;` と `mul(f4, m33)` も通る。広げる方向は両言語ともエラー
- `if (a == b)`（hlsl）→ エラー（`all()` / `any()` で還元）
- `v.xx = ...`（重複 swizzle への書き込み）→ エラー
- `hlsl::matrix` ⇔ `glsl::matrix`、`hlsl::float3` ⇔ `glsl::vec3` の暗黙変換・混ぜた演算 → エラー（explicit のみ）
- `glsl` の `vec3 v = 1.0;` / `mat2(1.0, 2.0)` → エラー（`vec3(1.0)` と書く）

## 標準ライブラリとの連携（オプトイン）

`#include <shader_math/std.hpp>` を足すと、C++ の標準ライブラリと組み合わせて使える（`shader_math.hpp` は
`<ostream>` / `<format>` を引き込まないので別ヘッダーにしている）。

```cpp
#include <shader_math/std.hpp>
using namespace hlsl;

std::cout << float3(1, 2, 3);              // (1, 2, 3)。swizzle（v.zyx）や bool3 も出力できる
std::format("{:.2f}", float2(1, 0.5f));    // (1.00, 0.50)。書式は各成分に効く
auto [x, y, z] = v;                        // 構造化束縛。auto& なら成分を書き換えられる
auto [row0, row1] = m;                     // 行列は m[i] の単位（hlsl は行、glsl は列）
std::unordered_map<float3, int> ids;       // std::hash と std::equal_to（N 成分の値の一致）
auto p = shader_math::load<float3>(ptr);   // float* から N 個読む
shader_math::store(m, ptr);                // 行列はコンストラクタの順（hlsl は行優先、glsl は列優先）
```

- 行列の出力も `m[i]` の単位で並ぶ: hlsl は `((行0), (行1))`、glsl は `((列0), (列1))`
- `std::format` は `<format>` のある環境だけ（gcc 13+ など）。half は float として出力・ハッシュする
- `std::hash` / `std::equal_to` は -0 と +0 を同じキーとして扱い、NaN のキーは一致しない（float のキーと同じ）
- `std::tuple_size` などは std の特殊化なので、構造化束縛や `std::hash` を使う翻訳単位ではこのヘッダーを必ず include する

## シェーダーの構文（オプトイン）

HLSL / GLSL には、そのままでは C++ で書けない構文がある。`hlsl_syntax_begin.hpp` / `glsl_syntax_begin.hpp` はいくつかの語をマクロで
定義し直して書けるようにし、`syntax_end.hpp` は元に戻す。include しないコードには何も影響しない。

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

| シェーダーのコード | ヘッダーの間での扱い |
| --- | --- |
| `s.xxx`、HLSL の `s % t`、GLSL の `float(v)` | `float` が、これらを持つクラスになる。関数と演算子は `v.x` と同じように受け取る。`half` `min16float` `min10float` と GLSL の `float16_t` も同じ |
| `double d = 0.5; d * s` | `double` もクラスになり、`float s` との `d * s` は `double` になる。（C++ では `double` の変数とリテラルの `0.5` を区別できず、リテラルは `float` として扱う必要がある） |
| `in float3 c` | `in` は無視する |
| `inout float3 p`、`out float s` | 参照になる。1 成分は `f(v.x)`、HLSL の `f(m._11)` と渡せる (bool は不可)。スウィズルと `v[i]` は `f(ext::ref(v.xyz))` と書く。`inout float a[3]` はコンパイルエラー |
| シェーダーの構造体の `inout Ray r` | 関数の前に `struct Ray; SHADER_MATH_INOUT_TYPE(Ray);` が要る。無いとコンパイルエラー |
| `precise`、`uniform`、補間の修飾子、HLSL の `row_major` `column_major` `groupshared` `export` `unorm` `snorm`、GLSL の `highp` `mediump` `lowp`、`precision highp float;`、`layout(...)`、`varying` `attribute` `shared` `invariant` | 無視する |
| HLSL の `[unroll]` `[loop]` `[branch]` `[flatten]` `[fastopt]` `[forcecase]` `[numthreads(8, 8, 1)]` | 無視する。`[unroll(4)]` はコンパイルエラー |
| HLSL の `cbuffer C { ... }`、`tbuffer` | メンバーは変数になる。`: register(b0)` はコンパイルエラー |
| HLSL の `float f = v;`、`float f = m;` | HLSL と同じく最初の成分。スウィズルからは `float(v.xy)` と書く |
| HLSL の `interface I { ... };` | 構造体になる。`struct S : I` は書けるが、型 `I` の引数を通したメソッドの呼び出しはできない |
| HLSL の `this.a` | `(*this).a` になる。C++ の `this->a` はコンパイルエラー |
| GLSL の `bool(v)`、構造体の `a == b` | 最初の成分。構造体はメンバーごとに比べる（15 個まで、配列を含むものは不可） |
| GLSL の `new`、`delete`、`signed`、`char` などの変数名 | 普通の名前になる（一覧は `glsl_syntax_begin.hpp`）。begin と end の間の C++ のコードでは、これらのキーワードを使えない |

- `syntax.hpp` はほかのヘッダーと同じ場所、どの名前空間にも入らない所で include する。begin と end の間では C++ のヘッダーを include
  しない（C++ の標準ライブラリは `float` の再定義を認めない）
- begin は名前空間スコープに置く。クラスや関数の中には置けない
- シェーダーのコードは、上の例のように専用の名前空間に入れる。`v.x * 0.1` をシェーダーの `float` にする演算子は、`syntax_end.hpp` の後もその
  名前空間に残る。そこに C++ のコードを書くと、`double d = v.x * v.y;` や `printf` に `float(v.x * v.y)` が要る
- `c ? s : 1.0` と `c ? s : dot(a, b)` は書けるが、相手が half、`uint`、ベクトルのときは、C++ では共通の型が決まらない。
  `c ? s : float(u)`、`c ? float3(s) : v`、`c ? v.xy : float2(0)` と書く。変数と、C++ の `float` である `1.0f` の
  組み合わせも同じで、`c ? s : float(1.0f)` と書く。演算子や関数の結果はどちらとも書ける（`c ? s * 2.0f : 0.0f`、`c ? dot(a, b) : 1.0f`）
- HLSL の `?:` は両側のうち大きいほうの型になる。C++ では小さいほうの型になって値が失われるので、`c ? v.x : h`、`c ? dv.x : s`、
  `c ? iv.x : b`、`c ? s * t : iv` はコンパイルできない。`float(h)`、`double(s)`、`int(b)`、`float3(iv)` と書く。`c ? v[0] : iv` と
  `c ? 0.5 : iv` はエラーにならず、`int3` になる。もう片方が長いベクトルや大きい行列のとき（`c ? v4 : iv`）も同じ。GLSL の `c ? dv.x : s` は `double(s)`、`c ? h : 0.1` は g++ では `float(h)` と書く
- 関数の引数と演算子の左右を計算する順は、C++ では決まっておらず、g++ と MSVC は右から計算することがある。片方が書き換える変数を
  もう片方が使うときに、結果が変わる。`float3(rand(seed), rand(seed), rand(seed))` は、シェーダーと同じく左から計算する（ヘッダーの間では、
  コンストラクタが `float3{...}` になるマクロだから）。`f(rand(seed), rand(seed))`、`rand(seed) - rand(seed)`、`s * next(s)`、`v.x * next(v)` は、
  エラーにならずに値が変わるので、`float a = rand(seed); float b = rand(seed);` のように文を分ける
- `int i = s;` は `int(s)` と書く。計算の結果も同じ（`int i = v.x * 8.0;`）。要素の型が違うベクトルへの `v[0] = s` にも変換が
  要る（`v.x = s` は書ける）。HLSL の `floor` `ceil` `round` `trunc` は、リテラルや互いとの計算も
  含めて、そのまま `int` にできる（`int i = clamp(floor(s) + 1, 0, 3);`）
- 計算の結果は変数と別の型になるので、`template <typename T> T add(T a, T b)` の `add(s, s * 2.0)` は `add<float>(s, s * 2.0)` と書く
- `v[0] * 0.1` と `m[0][1] * 0.1` は C++ 自身の演算子で、`double` で計算される。最後の桁が効くところ（`frac(v[0] * 43758.5453)`）では、`v.x`、
  `m._12`、`float(v[0])` と書く。`v.x * 0.1` と `v.x < 0.1` は、`s * 0.1` と同じく `float` で計算する
  （HLSL の half なら half で計算する）
- 整数の変数とリテラルの計算も C++ 自身のもので、`int i` の `i * 0.1` と `i > 16777216.0` は `double` で計算される（`iv.x * 0.1` は
  `float`）。`(c ? v.x : 0.1) * 433.7` も同じ。最後の桁が効くところでは、`float(i)`、`c ? v.x : float(0.1)` と書く
- HLSL の `sqrt(i)` や `sin(i)` などに整数の変数を渡すと C++ の `float` になるので、`sin(i) * 43758.5453` は `double` で計算される。
  `sin(float(i))` と書く。`pow(i, 2.0)`、`fmod(i, 3)`、`atan2(i, 2)` と GLSL の関数は、シェーダーの `float` になる。`floor` の結果と
  同じく、`int n = pow(2, i);` は書けて、`c ? pow(i, 2) : 0` は書けない（`0.0` と書く）
- half のベクトルの成分と `int` の `c ? hv.x : 1` はコンパイルできない。`c ? hv.x : half(1)` と書く
- HLSL は初期化子の成分を配列や構造体に順に割り当て、C++ は要素 1 つに値を 1 つずつ渡す。`float4 v` の `float a[4] = { v };` や、
  `float3` と `float` の構造体の `S s = { v, 1 };` はエラーにならず、最初の要素が `v` の先頭の成分だけを取り、次の要素は次の値から続く。
  `{ v.x, v.y, v.z, v.w }`、`{ v.xyz, v.w }` と書く。ベクトルと行列は HLSL と同じ
  （`float2x2 m = { v };`）
- HLSL の `(S)0` は、先頭のメンバーが 0 を受け取れるときに書ける。先頭が構造体のときは書けない（`S{}` と書く）。`(S)1` は先頭のメンバーだけを
  1 にする（C++ は残りを 0 にする）
- 整数の変数は C++ のもの。32 以上のシフトは未定義、`int16_t` の変数どうしの和は `int` になり（`int16_t(a + b)` と書く。`uint16_t` の `~w` と `-w` も同じ）、
  HLSL の `uint - int64_t` は変数どうしだと符号付きになり（HLSL では `uint64_t`。ベクトルか `v.x` があれば `uint64_t`）、`int i` の
  `i > 0xfffffff0` は `uint` として比べる。`0x7fffffff` より大きい整数リテラルは、GLSL では負の数（`float(0xffffffff)` は -1）、C++ と
  HLSL では正の数になる。`0xffffffffu` か `-1` と書く
- double では、`c ? d : 1.0` と `c ? d * s : 1.0` は書ける。double を返すシェーダーの関数 `f` は `c ? f(x) : double(1.0)` と書く。HLSL の
  `c ? d : s` は、互いに変換できて型が決まらないので `c ? d : double(s)` と書く
- C++ が普通の `double` にする式は、`float` の隣ではリテラルとみなす。`v[0] * v[1]`、`abs(v[0])`、`const` のベクトルの `v[0]`、
  `(c ? d : 1.0) * s` がこれに当たる。`v.x * v.y` か `double(v[0])` と書くか、`double r = c ? d : 1.0;` のように変数に入れる
- C++ のコードは、シェーダーの関数から `double` を受け取れる（`double r = f(x);`）。メンバーや変数からは `static_cast<double>(o.r)` と書く
- `vector<float, 3>` と `matrix<float, 3, 3>` は `float3`、`float3x3` と同じ型になる。ただし `vector<T, 3>` を引数に取る関数テンプレートでは、
  `T` が推論されない
- シェーダー側に `float` 用と `float3` 用のオーバーロードがある関数は、HLSL ではリテラルや `v.x` で呼ぶとあいまいになる。`f(float(2.0))` と書くか、
  begin の前に `SHADER_MATH_SYNTAX_PLAIN_FLOAT` を定義する。このとき `float` と `double` は C++ の型のまま（リテラルで呼べるが、`s.xxx` は使えない）
- `float` 用と `int` 用（または `bool` 用）があるときは、C++ が普通の数とみなす引数では `int` 用が選ばれる。`f(2.6)` と `f(v[0])` は
  エラーにならずに `f(2)` になり、`f(2.0, 2.0)` も同じ。`f(float(2.6))`、`f(v.x)` と書くか、`SHADER_MATH_SYNTAX_PLAIN_FLOAT` を定義する
  （`f(v[0])` は正しく動き、`f(2.6)` はエラーになる）。`f(iv.x)` はあいまいになる（`f(int(iv.x))`）。`f(s, 3)` では、DXC は
  `int` 用、C++ は `float` 用を選ぶ
- 外側からは、こうした関数に普通の `float` を渡せて、結果も `float` に変換できる。ただし `out` や `inout float`（`double` も同じ）の引数は別で、
  ヘッダーの間で宣言した変数が要る
- 組み込み関数と同じ名前の自分の関数（`float round(float x)`）は、`round(s)` や `round(v)` では呼ばれるが、`v.x`、`v.zyx`、`s * 2.0`、
  `mod(v, v.x)` のような混在では、C++ がライブラリの関数を選ぶことがある。begin の後に `#define round my_round` と書いて名前を変える。
  なお DXC は、引数の型まで組み込み関数と同じなら、どの引数でも組み込みのほうを呼ぶ
- `dot`、`length`、`distance` という名前の自分の関数は、ヘッダーの間では宣言できない（この名前は、呼び出しにシェーダーの型を与えるマクロに
  なっている）。同じ名前のメンバーや変数は使える
- 関数テンプレートの `inout T a` はコンパイルエラーになる（`inout` の後の型は、ライブラリが用意した名前に限られる）。`T& a` と書く
- 補間の修飾子 `sample` はコンパイルエラーになる。HLSL では `sample` が普通の名前だから（`float3 sample(...)`）。修飾子として使う
  シェーダーでは、begin の後に `#define sample` と書く
- シェーダーが自分の名前として使う、C の標準ライブラリと `<windows.h>` のマクロは、ヘッダーの間では定義されていない。`M_PI` など、`NAN`、
  `INFINITY`、`OVERFLOW`、`FLT_MAX`、`INT_MAX`、`near`、`far` など（一覧は `detail/c_macros.hpp`）。シェーダーが自分で宣言する
  （`static const float M_PI = 3.14159;`）。`end` の後は C のものに戻る
- C++ だけが予約している語は、ヘッダーの間で名前に使えない。`concept`、`requires`、`constexpr`、`decltype`、`noexcept`、`nullptr`、
  `alignof`、`static_assert`、`thread_local`、`char16_t` など。HLSL の `precise` も使えない
- HLSL の属性の名前（`loop`、`branch`、`flatten`、`unroll`、`fastopt`、`forcecase`）は、ヘッダーの間では変数名にできない
- GLSL のグローバルな `out` 変数（`out vec4 fragColor;`）はコンパイルできない。`out` は参照になるため。`in` と `uniform` の変数は書ける
- `out` と `inout` の引数は参照で、最後に書き戻すコピーではない。`out` の引数に書いたあとで `inout` の引数を読む関数は、呼び出し側が
  両方に同じ変数を渡していると、新しい値を読む（`in` の引数はコピー）

これらのヘッダーの有無によらず、関数テンプレートは成分やスウィズルから型を推論できない。`template <typename T> T sq(T x)` は
`sq<float>(v.x)`、`sq<float2>(v.xy)` と書く（HLSL でも通る）。構造体の中の浮動小数点の定数（`static const float K = 2.0;`）は、
C++ の `static constexpr float` にするか、構造体の外に置く。

HLSL の `and(a, b)` / `or(a, b)` にはこれらのヘッダーは要らず、プログラム全体に次のコンパイラの指定が要る（gcc / clang）:
`-fno-operator-names -DSHADER_MATH_NO_OPERATOR_NAMES`。GLSL の `not(b)` もこのとき本物の関数になり、
ベクトルへの `!b` は GLSL と同じくエラーになる。

C++ は `1.0 / 3.0` を double で計算するが、シェーダーは float で計算する。gcc の `-fsingle-precision-constant` を付けると、こうした
リテラルが `float` になる（clang は無視する）。ライブラリはこの指定でコンパイルできるが、`syntax.hpp` はできない。
また `half3 * 2.0` は `float3` になる（接尾辞の無いリテラルを half に合わせるのは、C++ がそれを `double` とみなす場合だけ）。

## SIMD

- NEON（AArch64）と SSE2（x86-64）が第一級。その他アーキ（RISC-V 等）は同一 API の scalar 4-wide にフォールバックしてビルド可能
- `-DSHADER_MATH_FORCE_SCALAR=ON` で scalar を強制。CI では SIMD と scalar の両方で全テストを実行する
- Boost はヘッダのみ利用（Config / Predef による ISA 検出、Predef は 1.60+）。未インストール時、
  またはシステムの Predef が古い場合は CMake が自動取得する

### サブ機能（コンパイル時のみ、実行時切替なし）

- `SHADER_MATH_HAS_FMA` — FMA3 検出時に `ops::fmadd` が `_mm_fmadd_ps`（単一丸め）になる。
  gcc/clang は `__FMA__`（例: `-march=x86-64-v3`）、MSVC は `/arch:AVX2` で有効
- `SHADER_MATH_HAS_SSE41` — SSE4.1 検出時、`floor` / `ceil` / `trunc` / `roundEven` / `round` が
  `roundps`（1 命令）になる。それ以外の x86 は整数への変換を使う。
  gcc/clang は `__SSE4_1__`（例: `-march=x86-64-v2`）、MSVC は `/arch:AVX` 以上で有効。結果は libm と
  ビット一致（符号付きゼロ・NaN 含む）
- `SHADER_MATH_HAS_F16C` — F16C 検出時（x86 の SSE2 バックエンドのみ）、half を f32 に広げる / 戻す変換が
  それぞれ 1 命令（`vcvtph2ps` / `vcvtps2ph`）になる。gcc/clang は `__F16C__`（例: `-march=x86-64-v3`）、
  MSVC は `/arch:AVX2` で有効。結果は従来のスカラー変換とビット一致（丸めは最近接偶数）
- `SHADER_MATH_HAS_AVX` — AVX1 検出時、**FMA と併用の場合のみ** float 4x4 の行列積の内部で
  2 行（GLSL は 2 列）を 1 本の YMM に詰めて計算する（fmadd 16 回 → YMM 8 回）。
  公開型の幅は変わらず（`float4x4` は 4 本の 128-bit のまま）、結果は 128-bit 経路とビット一致。
  FMA なしの AVX1 のみ（Sandy/Ivy Bridge）は 128-bit のまま。2x2 / 3x3 / 非正方も 128-bit のまま
- `SHADER_MATH_HAS_FP16` — ARM FEAT_FP16（`-march=armv8.2-a+fp16`）検出時、half 演算が本物の
  16-bit ベクトル ALU（`float16x4_t`、`fmla v.4h`）で実行される。
  **それ以外のホスト（x86 / scalar / 古い ARM）では half はレーンを f32 に拡げて計算して戻す**。
  拡げる / 戻す変換は、ARMv8.0 では基本命令（`vcvt_f32_f16` / `vcvt_f16_f32`）、x86 では F16C か
  SSE2 の整数演算で 4 レーンまとめて行う（scalar はレーンごと）。
  この経路の丸めは GPU の half ALU とも ARM ネイティブとも一致しない（1 演算ごとに f32 丸めが 1 回入る）
- 既定ベースライン（SSE2 / ARMv8.0）は上げない。**推奨**: x86 は `-march=x86-64-v3`（FMA + SSE4.1）、
  ARM で half を速くしたい場合は `-march=armv8.2-a+fp16`
- AVX-512 / ZMM / AVX512-FP16 は非対応（対応予定なし）
- FMA の有無で fmadd 系演算の丸めが変わる（fused = 単一丸め）。テストは許容比較でこれを吸収している

## 成分ごと関数（intrinsics）

ベクトル（float / half）に対する成分ごと関数。スカラー第 2/3 引数は演算子と同じ規則
（half ベクトルに `float` の引数を渡すと float で計算する。GLSL では下に書くとおりエラー）。
HLSL では、言語と同じく引数の幅・要素型・種類が違ってもよい。ベクトルは最も短いものに切り詰め、スカラーは全成分に広げ、
bool は 0 か 1 として扱う（`dot(v3, v4)`、`step(v, 0.5)`、`clamp(v, lo, 1.0)`、`max(v, b)`）。
GLSL では、`double` のオーバーロードがある関数で half と `float` を混ぜると曖昧になり（`max(f16vec3, vec3)`）、
glslang と同じくエラーになる。`pow` と `atan` では使える。エラーになるところは明示的に変換する。64 ビット整数のベクトルと `float`、
int ベクトルと half の組み合わせでは、これらの関数は glslang と同じく `double` で計算する（`max(vec3, i64vec3)` は `dvec3`）。

スカラーにも効く（`max(dot(n, l), 0.0)`、`saturate(v.x)`、`lerp(a, b, 0.5f)`）。ベクトル引数が無く、
少なくとも 1 つが float / double / half / 1 成分の swizzle（`v.x`）/ 行列の要素（`m._11`）の呼び出しがスカラー版になり、
ほかの引数は上と同じ規則で変換される（`0.5` のような素の `double` リテラルと `float` が混ざる場合は `float` のまま、
`max(1.0, 2.0)` のように double のみの呼び出しは `double` になる）。中身はベクトル版を
1 レーンで実行するので、丸めや境界値の扱いはベクトルと同じ。`dot` / `length` / `distance` と、
`modf` / `frexp` / `sincos`（出力引数もスカラー）、`select(bool, a, b)`、`mix(x, y, bool)` もスカラーで使える。
`isnan` / `isinf` / `isfinite` / `isnormal`、幾何関数の `normalize` / `reflect` / `refract` / `faceforward` もスカラーで使える。
HLSL の `all` / `any` は数値のベクトル・行列・スカラーも取る（0 以外かを調べる。NaN は 0 以外）。`select` は
スカラーの条件でベクトルを選べる（`select(c, v, w)`）。GLSL の `all` / `any` は bool ベクトルだけ
スカラーの `round` だけは、libc++ / MSVC がグローバルに `::round(float)`（.5 は 0 から遠い方へ）を宣言しているので、
`using namespace hlsl` 下の修飾なしの `round(x)` が曖昧でコンパイルエラーになる。`hlsl::round(x)` と書く

行列への成分ごと適用は **HLSL のみ**（HLSL の intrinsic は行列も取るが、GLSL の汎用関数は
genType = スカラー / ベクトルだけなので `glsl` で `abs(mat3)` はコンパイルエラー）。対象は
`abs` `sign` `floor` `ceil` `trunc` `round` `frac` `saturate` `sqrt` `rsqrt` `rcp` `exp` `exp2`
`log` `log2` `sin` `cos` `tan` `asin` `acos` `atan` `sinh` `cosh` `tanh` `radians` `degrees`、
`min` `max` `pow` `fmod`（行列 / スカラー）、`atan2`、`step`（`step(スカラー, 行列)` も可）、
`lerp`（`t` は行列 / スカラー）、`clamp`、`smoothstep`、`mad`、`isnan` `isinf` `isfinite` `isnormal`
（`boolRxC` を返す）。形の違う行列は共通の部分に切り詰める。演算子では一方の形がもう一方を含む必要がある
（`float2x3 + float3x2` は HLSL と同じくエラー）。

- 両言語共通: `abs` `sign` `min` `max` `clamp` `step` `smoothstep` `floor` `ceil` `trunc`
  `round` `sqrt` `exp` `exp2` `log` `log2` `pow` `sin` `cos` `tan` `asin` `acos` `atan`
  `sinh` `cosh` `tanh` `radians` `degrees` `modf` `isnan` `isinf`
- 幾何（両言語共通）: `distance` `reflect` `refract` `faceforward`（`dot` `cross` `length`
  `normalize` と同じくスカラー / ベクトルを返す）
- HLSL のみ: `lerp` `frac` `rcp` `rsqrt` `saturate` `atan2` `fmod` `mad` `isfinite` `isnormal` `sincos`
  `msad4` `AddUint64` `D3DCOLORtoUBYTE4`、バイトを詰める関数 `pack_u8` `pack_s8` `pack_clamp_u8` `pack_clamp_s8`
  `unpack_u8u32` `unpack_s8s32` `unpack_u8u16` `unpack_s8s16` `dot4add_u8packed` `dot4add_i8packed`、`dot2add`、
  `log10` `ldexp`（指数は float）`frexp`（指数を float で返す）`select`（HLSL 2021）`dst` `lit`
  （`lit` は HLSL と同じくスカラー引数で `float4` を返す）、float ベクトル / 行列の `%`（`fmod` と同じ）
- GLSL のみ: `mix` `fract` `inversesqrt` `roundEven` `atan(y, x)` `mod` `fma` `asinh` `acosh` `atanh`、
  `mix(x, y, bvec)`（選択子が真の成分は y）、`frexp` / `ldexp`（指数は int ベクトル）（GLSL に
  `saturate` / `rcp` は無い → 定義していない。逆も同様で、言語に無い名前はコンパイルエラー）
- 対象外: HLSL 2021 の
  `and()` / `or()`（C++ の代替トークン `and` / `or` と同名なので、コンパイラの指定が要る。「シェーダーの構文」を参照。bool ベクトルの
  `&&` / `||` も HLSL 2021 と同じく使えない）

意味論の注記:

- `round` は .5 を偶数へ丸める（`round(2.5) = 2`、`round(-0.5) = -0`）。HLSL は DXC の DXIL（`Round_ne`）・
  SPIR-V（`RoundEven`）と同じ。GLSL は .5 の向きを実装に任せているので `glsl::round` も `roundEven` と同じ
- `sign` は、HLSL では int を返し（`sign(float3)` は `int3`）、GLSL では引数と同じ型を返す
- `min` / `max` は片方が NaN ならもう片方を返す（IEEE の minNum / maxNum。D3D の規則）。そのため `saturate(NaN) = 0`、
  `clamp(NaN, lo, hi) = lo`。全 backend で同じ（GLSL は未定義なので、この挙動でも仕様の範囲内）
- `rcp` / `rsqrt` / `inversesqrt` は近似命令（`rcpps` / `rsqrtps`）を使わない正確版
- ベクトルの超越関数は、SIMD の倍精度で計算して最後に 1 回だけ丸める（誤差は 0.52 ulp 以内）。スカラー、scalar バックエンド、特別な引数（0、無限大、NaN、2^20 以上の sin など）は libm を呼ぶ。ただし、`log`・`log2`・`log10`・`atanh` の定義域の外の値と、0 の `pow` は、決まった結果を直接返す。また、スカラーでも、その環境の libm が SIMD の計算より遅い関数は SIMD で計算する（`atan2` と双曲線関数のほか、MSVC の `exp2`・`log2`、glibc の `tan` など）。底が負の `pow` はシェーダーと同じく NaN（シェーダーは `exp2(y * log2(x))` で計算する）。指数が 2 のときだけは例外
- `select(c, a, b)` は c が真の成分で a、`mix(x, y, bvec)` は真の成分で y（引数の順が逆）
- `lerp` は `x + s*(y - x)`（DXC の DXIL と同じ）、`mix` は `x*(1 - a) + y*a`（GLSL の定義式。`mix(x, y, 1) = y` が
  x と y の大きさに関係なく正確）。違いは丸めだけ
- `hlsl::fmod` と `glsl::mod` は**意味が違う**: `fmod` は trunc 基準で結果は x の符号
  （`fmod(-7, 3) = -1`）、`mod` は floor 基準で y の符号（`mod(-7, 3) = 2`）
- 2 引数の逆正接は HLSL が `atan2(y, x)`、GLSL が `atan(y, x)`。どちらも y が先。
  y がゼロで x が負のとき、HLSL は DXC の DXIL と同じくゼロの符号によらず +π、GLSL は -0 なら -π
- `mad` / `fma` は backend に FMA があれば融合（単一丸め）、無ければ乗算 + 加算
  （両言語とも `precise` 指定時以外は融合を保証しない）
- `refract` は全反射（k < 0）でゼロベクトル。`reflect` / `refract` の法線は正規化済みを前提
- `modf(x, ip)` の戻り値は x と同符号の小数部、`ip` に整数部。±inf の小数部は HLSL が NaN、GLSL が ±0
- `frexp` の仮数は、HLSL は DXC の DXIL と同じく |x| のもの、GLSL は x の符号付き
- `isnan` / `isinf` / `isfinite` / `isnormal` は `bool2/3/4` を返す（`-ffast-math` 下では、スカラーの判定は C++ 標準ライブラリのもので、NaN も無限大も見つけない）
- Windows で `<windows.h>` を使う場合は `NOMINMAX` が必要（`min` / `max` マクロと衝突）

## 0.7 からの移行

0.8 には互換性のない変更がある。どれも DXC と glslang の動作に合わせるためのもの。`find_package(shader_math 0.7)` は `0.8` に変える。

両言語:

- 負の底の `pow` は、指数が 2 の場合を除いて NaN になる（`pow(float3(-2), 3.0)` は以前 -8）。以前の結果が必要な箇所は、掛け算で書くか
  `sign(x) * pow(abs(x), y)` を使う。`float` 変数 2 つを渡す修飾なしの `pow(s, t)` は、libc++ と MSVC では今も C ライブラリの関数を
  呼ぶので -8 になる
- 引数に NaN がある `step` は 1 になる（以前は 0）
- `c ? v.x : 1` は成分の型になる（以前は `int` で、-2.25 が -2 になっていた）。そのために、float・half のベクトルと行列の成分は、
  ほかの型へ暗黙変換されなくなった（half から float・double へは今もされる）。`int i = v.x`、`double d = v.x`、`half h = v.x` と、
  `int` の引数に `v.x` を渡す書き方は、HLSL では書けるがコンパイルできない。`int(v.x)`、`double(v.x)`、`half(v.x)` と書く
- 整数のスカラーはその言語での型を持つ（上の整数ベクトルの項を参照）: `int3 * 2u` と `max(int3, 2u)` は符号なしのベクトルになる。
  そのため HLSL の `int3(-1) < 2u` は偽になり、符号なしの結果への `>>` は論理シフトになる

HLSL:

- `hlsl::matrix` は HLSL と同じテンプレート引数 `matrix<T, R, C>` を取る（以前は `matrix<R, C, T>`）。`hlsl::matrix<3, 3>` は
  `hlsl::matrix<float, 3, 3>` に変える。`float3x3` などの別名は変わらない
- int ベクトルの `reversebits` は int ベクトルになる（以前は uint ベクトル）
- ビット関数は float の引数を uint ではなく int に変換するので、負の値の結果が変わる（`countbits(-2.0f)` は 31。以前は 0）
- HLSL の暗黙変換が、情報を失うものも含めて効くようになった: `float3 v = v4;` はエラーにならず、成分を 1 つ落とす。スウィズルが
  こうなるのは代入とキャストだけなので、`float2 a = v.xyz` ではなく `v.xy` と書く
- `sign` は HLSL と同じく int を返す（以前は引数と同じ型）。そのため `sign(v) / 2` は整数の割り算になり、
  `auto s = sign(v)` は `int3` になる
- `frexp` の仮数は x の符号を持たず、`modf(±inf, ip)` の小数部は NaN（以前は ±0）。`atan2` はゼロの y の符号を見ず
  （`atan2(-0.0, -1.0)` は +π。以前は -π）、ゼロどうしは π/2、無限大どうしは NaN。どれも DXC の DXIL と同じ

GLSL:

- `pow(vec3, float)` は GLSL と同じくコンパイルできない。`pow(v, vec3(2.0))` と書く
- `ivec3 *= 2u` は、積が `uvec3` になるのでコンパイルできない
- `float16_t` のベクトルの成分とリテラルの `pow`（`pow(h.x, 2.0)`）は `float` になる（以前は `double`）
- GLSL で half のスカラーと `int16_t` / `uint16_t` を受け取る関数（`mod(h, i16)`、`dot(h, i16)`）は half で計算する。`float` で計算するものがあった
- `abs(uvec3)` はコンパイルできない。GLSL には符号なしのオーバーロードが無く、呼び出しが曖昧になるため
- `mix(v, 1.0, bvec)` は GLSL と同じくコンパイルできない。`mix(v, vec3(1.0), b)` と書く

0.8 で非推奨になり、0.9 で無くなるもの（0.8 ではコンパイラの警告が出るが動く）:

- `float4x4::identity()`。`shader_math::ext::identity<float4x4>()` と書く
- `v.store(p)`。`shader_math::ext::store(v, p)` と書く

`using namespace hlsl` / `using namespace glsl` の下では、新しい名前が自前の宣言とぶつかることがある: double の型（`double3`、`dvec3`、
`dmat3` など）、`int2x2`〜`uint4x4`（HLSL）、`float1`、`int1`、`float1x3` など（HLSL）、`int16_t2`〜`uint64_t4`（HLSL）、
`i16vec2`〜`u64vec4`（GLSL）、`f32tof16` / `f16tof32`、`dword3`、`min16float3`、`isnormal` など（HLSL）、`f32vec3`、`i32vec3` など（GLSL）、`packHalf2x16`、`packUnorm4x8` など（GLSL）。

## 0.6 からの移行

0.7 は int / uint ベクトルを追加する。0.6 向けのコードはそのままコンパイルできるが、`using namespace hlsl` /
`using namespace glsl` の下で新しい名前と自前の宣言がぶつかる場合を除く: `uint`、`dword`（HLSL）、`int2`〜`int4`、`uint2`〜`uint4`、
`ivec2`〜`ivec4`、`uvec2`〜`uvec4`、整数の関数（`asint`、`countbits`、`bitCount`、`findMSB`、`bitfieldExtract` など）。
`unsigned int` 以外の型を指す自前の `uint` があると `uint` が曖昧になるので、どちらかを修飾する。
`find_package(shader_math 0.6)` は `0.7` に変える（0.x の間は同じマイナー版だけが互換）。

## 0.5 からの移行

0.6 は互換性のない変更を含む（0.x の間は同じマイナー版だけが互換）。

- `hlsl::float3` と `glsl::vec3`（half、bool のベクトルも）は別の型になった。混ぜていたところは明示的に変換する
  （`glsl::vec3(f)`）。`detail::fvec<N>` / `detail::bvec<N>` は `fvec<N, T, Lg>` / `bvec<N, Lg>`
- GLSL ではスカラーからベクトルへの暗黙変換が無くなった（`vec3 v = 1.0;` は `vec3 v = vec3(1.0);`）
- `.stpq` は GLSL のベクトルに常にあり、HLSL のベクトルには無い。CMake オプション `SHADER_MATH_GLSL_STPQ` は削除
- `hlsl::inverse` は `shader_math::ext::inverse` に移った（HLSL に `inverse` は無い）
- `hlsl::` / `glsl::` の関数はその言語の引数だけを取る（`hlsl::dot(glsl のベクトル)` はエラー）。演算子と各言語の
  関数は `using` なしでも ADL で見つかる

## ビルドとテスト

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
./build/sandbox                                        # 遊び場
cmake -S . -B build-scalar -DSHADER_MATH_FORCE_SCALAR=ON  # scalar 強制
```

`-DSHADER_MATH_WARNINGS_AS_ERRORS=ON` でテスト・サンプルの警告（`-Wall -Wextra -Wpedantic` / `/W4`）をエラーにする（CI は常に ON）。

### 他プロジェクトからの利用（CMake）

ターゲットはどの方法でも `shader_math::shader_math`。

```cmake
# A) サブプロジェクト（add_subdirectory / FetchContent）
include(FetchContent)
FetchContent_Declare(shader_math
    GIT_REPOSITORY https://github.com/capsule-holdings/shader-math.git
    GIT_TAG v0.8.1)
FetchContent_MakeAvailable(shader_math)

# B) インストール済みパッケージ
#    cmake --install build --prefix <prefix> したものを CMAKE_PREFIX_PATH で指す
find_package(shader_math 0.8 REQUIRED CONFIG)

target_link_libraries(app PRIVATE shader_math::shader_math)
```

- サブプロジェクトとして取り込んだ場合、テスト・サンプル・install ルールは生成しない
  （`SHADER_MATH_BUILD_TESTS` / `SHADER_MATH_INSTALL` で上書き可）
- Boost（Config / Predef ヘッダ）はパッケージに同梱しない。`find_package` 時に利用側で探し、
  見つからなければ `SHADER_MATH_BOOST_INCLUDE`（Predef が別の場所なら
  `SHADER_MATH_BOOST_PREDEF_INCLUDE` も）を指定する
- scalar 強制: サブプロジェクトなら `-DSHADER_MATH_FORCE_SCALAR=ON`、インストール済みパッケージなら
  `find_package` の前に `set(SHADER_MATH_FORCE_SCALAR ON)`。どちらもマクロが `shader_math::shader_math`
  に付くので、リンクする全ターゲットで揃う（SIMD と scalar の翻訳単位が混ざると ODR 違反になる）。
  `SHADER_MATH_NESTED_SWIZZLE` / `SHADER_MATH_MATRIX_SWIZZLE(3)` も同じ方法で有効にする
- pkg-config: `<prefix>/share/pkgconfig/shader_math.pc`（`pkg-config --cflags shader_math`）。Boost は
  システムの Boost を使ってインストールした場合だけ含まれる（自動取得した Boost はインストールされない）
- バージョンは 0.x の間は同一マイナーのみ互換（`SameMinorVersion`）

ベンチマーク: `./build/shader_math_bench`（SIMD）と `./build/shader_math_bench_scalar`
（scalar 強制）で主要カーネルの ns / 要素を比較できる（`--markdown` で表形式、`--json` で
github-action-benchmark の形式）。CI では `linux-x64-gcc` / `linux-x64-gcc-v3` / `linux-arm-gcc` で
実行し、ジョブサマリーに出す。`main` への push ごとの値は `gh-pages` ブランチに積み、推移のグラフを
<https://capsule-holdings.github.io/shader-math/bench/> で公開する（共有ランナーの値なので参考値。
合否判定はしない）。
ヘッダのコンパイル時間: `python3 bench/compile_time.py <コンパイラ> [--markdown]` で、ライブラリを
include するだけの翻訳単位のフロントエンド時間を既定とオプトインのマクロごとに測る。CI では
`linux-x64-gcc` / `linux-x64-clang` で実行し、ジョブサマリーに出す（同じく参考値）。
ファイルの多いプロジェクトでは、プリコンパイル済みヘッダにすると各ファイルの時間が半分以下になる:
`target_precompile_headers(app PRIVATE <shader_math/hlsl.hpp>)`。
HLSL / GLSL への準拠率: `python3 tests/conformance/run.py --cxx <コンパイラ>` で、シェーダの文をそのまま
C++ に貼ったとき、DXC / glslang と同じものを受け付け・弾くかの一致率を測る（CI では実行しない）。
詳細は [docs/conformance.md](docs/conformance.md)。

デモ: `-DSHADER_MATH_DEMO_SDLGPU=ON` で SDL_GPU + FBX（ufbx）+ CPU スキニングの
サンプルをビルドできる（[examples/sdl_gpu_skinning/](examples/sdl_gpu_skinning/README.md)）。

要件: C++20（concepts）。gcc 10+ / clang 14+ / MSVC 19.30+ / clang-cl / Apple Clang。
gcc 10 と clang 14 は CI で下限として確認している（clang 11〜12 はコンパイラ内部エラー、13 は誤警告が出る）。
シェーダーのコードで構造体を `Ray(o, d)` や `(Ray)0` と書くのは C++20 の機能で、clang は 16 から対応している。それより前では `Ray{o, d}` と `Ray{}` と書く。
MSVC・clang-cl・Apple Clang は CI ランナーの既定版のみ確認。

## 既知の逸脱（HLSL/GLSL との差分）

- **行列の複数成分 swizzle**（`_m00_m11` 等）は**オプトイン**。単成分 `_m00`〜`_m33` / `_11`〜`_44` は
  既定で全対応（範囲外は使用時にコンパイルエラー）。`SHADER_MATH_MATRIX_SWIZZLE` で 2 成分
  （`m._m00_m11`、`m._41_42`）、`SHADER_MATH_MATRIX_SWIZZLE3` で 3 成分（`m._m30_m31_m32`）も有効になる。
  どちらも行列の形の範囲内だけで、重複の無いものは書き込める。4 成分は無い（行は `m[3]`、それ以外は
  `float4(m._m00, m._m11, m._m22, m._m33)` と書く）。メンバ宣言が組み合わせで増えるため、
  `bench/compile_time.py`（両言語の全ベクトル・行列型を使う翻訳単位）で 2 成分は約 1.2 倍、3 成分は
  gcc・clang とも約 3 倍
- **swizzle の重ねがけ**（`v.xy.yx`、`v.xyz.zx`）は**オプトイン**: `SHADER_MATH_NESTED_SWIZZLE` を定義すると
  2・3 成分の swizzle に対して読み出しだけ有効（GLSL では `.stpq` も）。4 成分の swizzle からの
  重ねがけ（`v.wzyx.xy`）と重ねがけ先への書き込みは無い（`float4(v.wzyx).xy` と書く）。メンバ宣言が
  組み合わせで増えるため、有効にすると全ベクトル型を使う翻訳単位のフロントエンド時間が gcc で約 2 倍、clang で
  約 3 倍になる（`bench/compile_time.py` の実測）。既定で無効なのはこのため
- GLSL の `not(b)` は、C++ が `!(b)` と読むのでそのまま使える。そのため、GLSL ではエラーになる `bvec` への `!b` もコンパイルできる
- `v.x` はプロキシ型（可変長引数に直接渡すときは `float(v.x)` にする。`printf("%f", v.x)` は警告付きでコンパイルでき、別の値を表示する）
- float・double・half・64 ビット整数のベクトルの成分は、自分の型にだけ暗黙変換される（half は float と double にも）。
  `int i = int(v.x)`、`half(v.x)`、`double(v.x)` と書く。`int` へ暗黙変換できると、C++ では `c ? v.x : 1` が `int` になり、
  値が切り捨てられる
- 対象は float・double・half（ベクトルと行列）、16 / 32 / 64 ビットの int / uint ベクトル、HLSL の 32 ビット int / uint・bool 行列（1..4 × 1..4 の全形）。
  16 / 64 ビットの整数行列、8 ビットの整数（GLSL の `int8_t`、`u8vec4` など）、GPU 専用機能（テクスチャ・微分・atomic）は対象外
- 言語互換であってメモリ ABI 互換ではない（`sizeof(float3) == 16`。定数バッファのパッキングとは別物）
- 成分アクセス・swizzle は SIMD レジスタとの union による型パンニングで実装している。
  ISO C++ では未定義動作で、gcc / clang / MSVC の実装上の扱いに依存する（gcc / clang ではプロキシ型に
  `may_alias` を付けている。CI の全構成で検証）。
  このため型は `constexpr` で使えない。詳細は [CONTEXT.md](CONTEXT.md)
- `floatN`（N < 4）や行列の行・列は 4 レーンのレジスタに格納され、**N 以上のレーンの値は不定**
  （スカラー演算や除算の結果、NaN / Inf が入ることもある）。演算結果は常に有効な N レーンだけで決まる。
  シェーダ言語でも 4 番目の成分は存在しないので意味の差はないが、浮動小数点例外をトラップする
  （`feenableexcept` 等）環境では、この不定レーンで例外が上がりうる

## GLSL との相互検証

`glsl` 面は、同じ数式を glslang で SPIR-V にして Vulkan（lavapipe）で実行した結果と照合している
（列優先 ctor、`mat3(1.0)` = 単位行列、`*` = 行列積、`mod` の floor 基準など）。
実行方法と照合範囲は [docs/glsl_interop.md](docs/glsl_interop.md)。

## DXC との相互検証

HLSL 面は Slang に加えて、公式の HLSL コンパイラ DXC でも照合している。DXC で SPIR-V にして lavapipe で
実行するものと、Windows で DXIL にして D3D12 の WARP で実行するものの 2 通り。Slang では照合できない
`frexp` / `dst` もここで照合する。詳細は [docs/slang_compat.md](docs/slang_compat.md) の DXC 節。

## Slang との相互検証

同一の数式ソースを Slang（`slangc -target cpp`、CPU 実行）と shader-math の両方で
ビルド・実行して数値照合するハーネスが `tests/interop/` にある。共有可能サブセット・
除外・意味差の対応表は [docs/slang_compat.md](docs/slang_compat.md) を参照。

```bash
cmake -S . -B build-interop -DCMAKE_BUILD_TYPE=Release \
  -DSHADER_MATH_INTEROP_SLANG=ON -DSHADER_MATH_SLANG_DIR=<slangリリース展開先>
cmake --build build-interop
ctest --test-dir build-interop -R slang_interop --output-on-failure
```

## ライセンス

[MIT](LICENSE)
