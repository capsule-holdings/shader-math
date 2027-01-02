// HLSL language surface.
//   operator* on matrices is COMPONENT-WISE (Hadamard); mul() is the linear
//   algebra product. Comparisons return bool vectors / bool matrices which are
//   not implicitly convertible to bool: reduce with all()/any(), exactly like
//   HLSL. Import with `using namespace hlsl;` (one language per scope).
#pragma once

#include <concepts>

#include "detail/literals.hpp"
#include "matrix.hpp"

#define SM_STORE_LANG hlsl::lang_tag
#define SM_STORE_SETS2 SM_SGEN2(x, y) SM_SGEN2(r, g)
#define SM_STORE_SETS3 SM_SGEN3(x, y, z) SM_SGEN3(r, g, b)
#define SM_STORE_SETS4 SM_SGEN4(x, y, z, w) SM_SGEN4(r, g, b, a)
#include "detail/vec_store.hpp"

namespace shader_math {
namespace hlsl {

// ---- type aliases -----------------------------------------------------------
// vector<T, N> (HLSL's template spelling; vector<float, 3> is float3)
template <class T = float, int N = 4>
using vector = detail::fvec<N, T, lang_tag>;

// One-component vectors (float1 ...): scalars spelled as vectors; see
// detail::fvec<1, T, Lg>
using float1 = vector<float, 1>;
using float2 = vector<float, 2>;
using float3 = vector<float, 3>;
using float4 = vector<float, 4>;
using double1 = vector<double, 1>;
using double2 = vector<double, 2>;
using double3 = vector<double, 3>;
using double4 = vector<double, 4>;
using bool1 = vector<bool, 1>;
using bool2 = detail::bvec<2, lang_tag>;
using bool3 = detail::bvec<3, lang_tag>;
using bool4 = detail::bvec<4, lang_tag>;

// 32-bit integer vectors: arithmetic wraps; x / 0, shifts by 32 or more and
// out-of-range float -> int conversions have defined results
// (docs/design/int_vectors.md)
static_assert(sizeof(int) == 4, "shader-math: int must be 32 bits");
using uint = unsigned int;
using dword = unsigned int;
using int1 = vector<int, 1>;
using int2 = vector<int, 2>;
using int3 = vector<int, 3>;
using int4 = vector<int, 4>;
using uint1 = vector<uint, 1>;
using uint2 = vector<uint, 2>;
using uint3 = vector<uint, 3>;
using uint4 = vector<uint, 4>;
// 16- and 64-bit integers (DXC: -enable-16bit-types for the 16-bit ones);
// 16-bit lanes compute in 32 bits and wrap, 64-bit lanes one at a time
using int16_t = std::int16_t;
using uint16_t = std::uint16_t;
using int64_t = std::int64_t;
using uint64_t = std::uint64_t;
using int16_t1 = vector<int16_t, 1>;
using int16_t2 = vector<int16_t, 2>;
using int16_t3 = vector<int16_t, 3>;
using int16_t4 = vector<int16_t, 4>;
using uint16_t1 = vector<uint16_t, 1>;
using uint16_t2 = vector<uint16_t, 2>;
using uint16_t3 = vector<uint16_t, 3>;
using uint16_t4 = vector<uint16_t, 4>;
using int64_t1 = vector<int64_t, 1>;
using int64_t2 = vector<int64_t, 2>;
using int64_t3 = vector<int64_t, 3>;
using int64_t4 = vector<int64_t, 4>;
using uint64_t1 = vector<uint64_t, 1>;
using uint64_t2 = vector<uint64_t, 2>;
using uint64_t3 = vector<uint64_t, 3>;
using uint64_t4 = vector<uint64_t, 4>;

// HLSL 6.2 names of the 32- and 64-bit types
using float32_t = float;
using float32_t1 = float1;
using float32_t2 = float2;
using float32_t3 = float3;
using float32_t4 = float4;
using float64_t = double;
using float64_t1 = double1;
using float64_t2 = double2;
using float64_t3 = double3;
using float64_t4 = double4;
using int32_t = int;
using int32_t1 = int1;
using int32_t2 = int2;
using int32_t3 = int3;
using int32_t4 = int4;
using uint32_t = uint;
using uint32_t1 = uint1;
using uint32_t2 = uint2;
using uint32_t3 = uint3;
using uint32_t4 = uint4;
using dword1 = uint1;
using dword2 = uint2;
using dword3 = uint3;
using dword4 = uint4;
// Minimum-precision integers: 16 bits, as DXC treats them with -enable-16bit-types
using min16int = int16_t;
using min16int1 = int16_t1;
using min16int2 = int16_t2;
using min16int3 = int16_t3;
using min16int4 = int16_t4;
using min12int = int16_t;
using min12int1 = int16_t1;
using min12int2 = int16_t2;
using min12int3 = int16_t3;
using min12int4 = int16_t4;
using min16uint = uint16_t;
using min16uint1 = uint16_t1;
using min16uint2 = uint16_t2;
using min16uint3 = uint16_t3;
using min16uint4 = uint16_t4;

// Half vectors (HLSL half). Language-level packing: sizeof(half3) == 8
// (4 x binary16), just as sizeof(float3) == 16 — language compatibility, not
// a GPU ABI. Absent entirely on compilers without a half scalar type.
#if defined(SHADER_MATH_HAS_HALF)
using half = detail::half_t;
using half1 = vector<half, 1>;
using half2 = vector<half, 2>;
using half3 = vector<half, 3>;
using half4 = vector<half, 4>;
// On ARM, arm_neon.h declares a global float16_t: write hlsl::float16_t there
using float16_t = half;
using float16_t1 = half1;
using float16_t2 = half2;
using float16_t3 = half3;
using float16_t4 = half4;
// Minimum-precision floats: half, as DXC treats them with -enable-16bit-types
using min16float = half;
using min16float1 = half1;
using min16float2 = half2;
using min16float3 = half3;
using min16float4 = half4;
using min10float = half;
using min10float1 = half1;
using min10float2 = half2;
using min10float3 = half3;
using min10float4 = half4;

// 1.5h. clang only accepts the suffixes of the standard library (h, not H)
inline namespace literals {
SHADER_MATH_LITERALS_BEGIN
template <char... Cs>
    requires detail::FloatLiteral<Cs...>
SHADER_MATH_INLINE half operator""h() {
    constexpr double v = detail::literal<Cs...>::read_float();
    return static_cast<half>(v);
}
#if !defined(__clang__)
template <char... Cs>
    requires detail::FloatLiteral<Cs...>
SHADER_MATH_INLINE half operator""H() {
    return operator""h<Cs...>();
}
#endif
SHADER_MATH_LITERALS_END
}  // namespace literals
#endif

using float1x1 = matrix<float, 1, 1>;
using float1x2 = matrix<float, 1, 2>;
using float1x3 = matrix<float, 1, 3>;
using float1x4 = matrix<float, 1, 4>;
using float2x1 = matrix<float, 2, 1>;
using float2x2 = matrix<float, 2, 2>;
using float2x3 = matrix<float, 2, 3>;
using float2x4 = matrix<float, 2, 4>;
using float3x1 = matrix<float, 3, 1>;
using float3x2 = matrix<float, 3, 2>;
using float3x3 = matrix<float, 3, 3>;
using float3x4 = matrix<float, 3, 4>;
using float4x1 = matrix<float, 4, 1>;
using float4x2 = matrix<float, 4, 2>;
using float4x3 = matrix<float, 4, 3>;
using float4x4 = matrix<float, 4, 4>;

using double1x1 = matrix<double, 1, 1>;
using double1x2 = matrix<double, 1, 2>;
using double1x3 = matrix<double, 1, 3>;
using double1x4 = matrix<double, 1, 4>;
using double2x1 = matrix<double, 2, 1>;
using double2x2 = matrix<double, 2, 2>;
using double2x3 = matrix<double, 2, 3>;
using double2x4 = matrix<double, 2, 4>;
using double3x1 = matrix<double, 3, 1>;
using double3x2 = matrix<double, 3, 2>;
using double3x3 = matrix<double, 3, 3>;
using double3x4 = matrix<double, 3, 4>;
using double4x1 = matrix<double, 4, 1>;
using double4x2 = matrix<double, 4, 2>;
using double4x3 = matrix<double, 4, 3>;
using double4x4 = matrix<double, 4, 4>;

// Half matrices (HLSL halfRxC); same ctor order and operator contract as
// floatRxC, half and float mix as for vectors.
#if defined(SHADER_MATH_HAS_HALF)
using half1x1 = matrix<detail::half_t, 1, 1>;
using half1x2 = matrix<detail::half_t, 1, 2>;
using half1x3 = matrix<detail::half_t, 1, 3>;
using half1x4 = matrix<detail::half_t, 1, 4>;
using half2x1 = matrix<detail::half_t, 2, 1>;
using half2x2 = matrix<detail::half_t, 2, 2>;
using half2x3 = matrix<detail::half_t, 2, 3>;
using half2x4 = matrix<detail::half_t, 2, 4>;
using half3x1 = matrix<detail::half_t, 3, 1>;
using half3x2 = matrix<detail::half_t, 3, 2>;
using half3x3 = matrix<detail::half_t, 3, 3>;
using half3x4 = matrix<detail::half_t, 3, 4>;
using half4x1 = matrix<detail::half_t, 4, 1>;
using half4x2 = matrix<detail::half_t, 4, 2>;
using half4x3 = matrix<detail::half_t, 4, 3>;
using half4x4 = matrix<detail::half_t, 4, 4>;
#endif

using bool1x1 = matrix<bool, 1, 1>;
using bool1x2 = matrix<bool, 1, 2>;
using bool1x3 = matrix<bool, 1, 3>;
using bool1x4 = matrix<bool, 1, 4>;
using bool2x1 = matrix<bool, 2, 1>;
using bool2x2 = matrix<bool, 2, 2>;
using bool2x3 = matrix<bool, 2, 3>;
using bool2x4 = matrix<bool, 2, 4>;
using bool3x1 = matrix<bool, 3, 1>;
using bool3x2 = matrix<bool, 3, 2>;
using bool3x3 = matrix<bool, 3, 3>;
using bool3x4 = matrix<bool, 3, 4>;
using bool4x1 = matrix<bool, 4, 1>;
using bool4x2 = matrix<bool, 4, 2>;
using bool4x3 = matrix<bool, 4, 3>;
using bool4x4 = matrix<bool, 4, 4>;

// Integer matrices (HLSL only; GLSL has none): the int / uint vector rules
// row by row, and mul / transpose as for float
using int1x1 = matrix<int, 1, 1>;
using int1x2 = matrix<int, 1, 2>;
using int1x3 = matrix<int, 1, 3>;
using int1x4 = matrix<int, 1, 4>;
using int2x1 = matrix<int, 2, 1>;
using int2x2 = matrix<int, 2, 2>;
using int2x3 = matrix<int, 2, 3>;
using int2x4 = matrix<int, 2, 4>;
using int3x1 = matrix<int, 3, 1>;
using int3x2 = matrix<int, 3, 2>;
using int3x3 = matrix<int, 3, 3>;
using int3x4 = matrix<int, 3, 4>;
using int4x1 = matrix<int, 4, 1>;
using int4x2 = matrix<int, 4, 2>;
using int4x3 = matrix<int, 4, 3>;
using int4x4 = matrix<int, 4, 4>;
using uint1x1 = matrix<uint, 1, 1>;
using uint1x2 = matrix<uint, 1, 2>;
using uint1x3 = matrix<uint, 1, 3>;
using uint1x4 = matrix<uint, 1, 4>;
using uint2x1 = matrix<uint, 2, 1>;
using uint2x2 = matrix<uint, 2, 2>;
using uint2x3 = matrix<uint, 2, 3>;
using uint2x4 = matrix<uint, 2, 4>;
using uint3x1 = matrix<uint, 3, 1>;
using uint3x2 = matrix<uint, 3, 2>;
using uint3x3 = matrix<uint, 3, 3>;
using uint3x4 = matrix<uint, 3, 4>;
using uint4x1 = matrix<uint, 4, 1>;
using uint4x2 = matrix<uint, 4, 2>;
using uint4x3 = matrix<uint, 4, 3>;
using uint4x4 = matrix<uint, 4, 4>;

// HLSL 6.2 names of the matrices
using float32_t1x1 = float1x1;
using float32_t1x2 = float1x2;
using float32_t1x3 = float1x3;
using float32_t1x4 = float1x4;
using float32_t2x1 = float2x1;
using float32_t2x2 = float2x2;
using float32_t2x3 = float2x3;
using float32_t2x4 = float2x4;
using float32_t3x1 = float3x1;
using float32_t3x2 = float3x2;
using float32_t3x3 = float3x3;
using float32_t3x4 = float3x4;
using float32_t4x1 = float4x1;
using float32_t4x2 = float4x2;
using float32_t4x3 = float4x3;
using float32_t4x4 = float4x4;
using float64_t1x1 = double1x1;
using float64_t1x2 = double1x2;
using float64_t1x3 = double1x3;
using float64_t1x4 = double1x4;
using float64_t2x1 = double2x1;
using float64_t2x2 = double2x2;
using float64_t2x3 = double2x3;
using float64_t2x4 = double2x4;
using float64_t3x1 = double3x1;
using float64_t3x2 = double3x2;
using float64_t3x3 = double3x3;
using float64_t3x4 = double3x4;
using float64_t4x1 = double4x1;
using float64_t4x2 = double4x2;
using float64_t4x3 = double4x3;
using float64_t4x4 = double4x4;
using int32_t1x1 = int1x1;
using int32_t1x2 = int1x2;
using int32_t1x3 = int1x3;
using int32_t1x4 = int1x4;
using int32_t2x1 = int2x1;
using int32_t2x2 = int2x2;
using int32_t2x3 = int2x3;
using int32_t2x4 = int2x4;
using int32_t3x1 = int3x1;
using int32_t3x2 = int3x2;
using int32_t3x3 = int3x3;
using int32_t3x4 = int3x4;
using int32_t4x1 = int4x1;
using int32_t4x2 = int4x2;
using int32_t4x3 = int4x3;
using int32_t4x4 = int4x4;
using uint32_t1x1 = uint1x1;
using uint32_t1x2 = uint1x2;
using uint32_t1x3 = uint1x3;
using uint32_t1x4 = uint1x4;
using uint32_t2x1 = uint2x1;
using uint32_t2x2 = uint2x2;
using uint32_t2x3 = uint2x3;
using uint32_t2x4 = uint2x4;
using uint32_t3x1 = uint3x1;
using uint32_t3x2 = uint3x2;
using uint32_t3x3 = uint3x3;
using uint32_t3x4 = uint3x4;
using uint32_t4x1 = uint4x1;
using uint32_t4x2 = uint4x2;
using uint32_t4x3 = uint4x3;
using uint32_t4x4 = uint4x4;
using dword1x1 = uint1x1;
using dword1x2 = uint1x2;
using dword1x3 = uint1x3;
using dword1x4 = uint1x4;
using dword2x1 = uint2x1;
using dword2x2 = uint2x2;
using dword2x3 = uint2x3;
using dword2x4 = uint2x4;
using dword3x1 = uint3x1;
using dword3x2 = uint3x2;
using dword3x3 = uint3x3;
using dword3x4 = uint3x4;
using dword4x1 = uint4x1;
using dword4x2 = uint4x2;
using dword4x3 = uint4x3;
using dword4x4 = uint4x4;
#if defined(SHADER_MATH_HAS_HALF)
using float16_t1x1 = half1x1;
using float16_t1x2 = half1x2;
using float16_t1x3 = half1x3;
using float16_t1x4 = half1x4;
using float16_t2x1 = half2x1;
using float16_t2x2 = half2x2;
using float16_t2x3 = half2x3;
using float16_t2x4 = half2x4;
using float16_t3x1 = half3x1;
using float16_t3x2 = half3x2;
using float16_t3x3 = half3x3;
using float16_t3x4 = half3x4;
using float16_t4x1 = half4x1;
using float16_t4x2 = half4x2;
using float16_t4x3 = half4x3;
using float16_t4x4 = half4x4;
using min16float1x1 = half1x1;
using min16float1x2 = half1x2;
using min16float1x3 = half1x3;
using min16float1x4 = half1x4;
using min16float2x1 = half2x1;
using min16float2x2 = half2x2;
using min16float2x3 = half2x3;
using min16float2x4 = half2x4;
using min16float3x1 = half3x1;
using min16float3x2 = half3x2;
using min16float3x3 = half3x3;
using min16float3x4 = half3x4;
using min16float4x1 = half4x1;
using min16float4x2 = half4x2;
using min16float4x3 = half4x3;
using min16float4x4 = half4x4;
using min10float1x1 = half1x1;
using min10float1x2 = half1x2;
using min10float1x3 = half1x3;
using min10float1x4 = half1x4;
using min10float2x1 = half2x1;
using min10float2x2 = half2x2;
using min10float2x3 = half2x3;
using min10float2x4 = half2x4;
using min10float3x1 = half3x1;
using min10float3x2 = half3x2;
using min10float3x3 = half3x3;
using min10float3x4 = half3x4;
using min10float4x1 = half4x1;
using min10float4x2 = half4x2;
using min10float4x3 = half4x3;
using min10float4x4 = half4x4;
#endif

}  // namespace hlsl

// ---- arguments of operators and functions -----------------------------------
// HLSL converts the operands of an operator and the arguments of an intrinsic
// to one element type and one shape: a scalar spreads over the others, longer
// vectors and larger matrices are cut, and every numeric type and bool
// converts to every other. The declarations below classify the arguments,
// work out both (following DXC) and convert; every operator and function of
// the language then runs on registers of that one type.
namespace detail {

// (ints: comparing enums makes MSVC try the operators below on them)
struct hkind {
    static constexpr int none = 0, scalar = 1, vec = 2, mat = 3;
};

// The element type of a scalar: bool, half, float, double or an integer of
// 16, 32 or 64 bits; void for anything else
template <class V>
constexpr auto hlsl_num() {
    if constexpr (std::is_same_v<V, bool> || is_num_v<V>) {
        return std::type_identity<V>{};
    } else if constexpr (std::is_integral_v<V>) {
        using S = std::conditional_t<sizeof(V) == 2, std::int16_t,
                                     std::conditional_t<sizeof(V) == 8, std::int64_t, std::int32_t>>;
        return std::type_identity<
            std::conditional_t<std::is_signed_v<V>, S, std::make_unsigned_t<S>>>{};
    } else {
        return std::type_identity<std::conditional_t<std::is_floating_point_v<V>, double, void>>{};
    }
}
template <class V>
using hlsl_num_t = typename decltype(hlsl_num<V>())::type;

// What an argument is: its kind, rows and columns (a vector is one row) and
// element type
template <class A>
struct harg_traits {
    using value = typename scalar_value<A>::type;
    using elem = hlsl_num_t<value>;
    static constexpr int kind =
        std::is_void_v<elem> || std::is_same_v<typename scalar_lang<A>::type, glsl::lang_tag>
            ? hkind::none
            : hkind::scalar;
    static constexpr int rows = 1, cols = 1;
    // int and double are taken for literals (1, 0.5), which adapt to the
    // others; a variable of the type cannot be told apart
    static constexpr bool literal = std::is_same_v<A, int> || std::is_same_v<A, double>;
};
template <class A>
    requires(vec_size_v<A> >= 1)
struct harg_traits<A> {
    using elem = vec_elem_t<A>;
    static constexpr int kind =
        std::is_same_v<vec_lang_t<A>, hlsl::lang_tag> ? hkind::vec : hkind::none;
    static constexpr int rows = 1, cols = vec_size_v<A>;
    static constexpr bool literal = false;
};
template <class A>
    requires(bvec_size_v<A> >= 2)
struct harg_traits<A> {
    using elem = bool;
    static constexpr int kind =
        std::is_same_v<bvec_lang_t<A>, hlsl::lang_tag> ? hkind::vec : hkind::none;
    static constexpr int rows = 1, cols = bvec_size_v<A>;
    static constexpr bool literal = false;
};
struct hbool_component {
    using value = bool;
    using elem = bool;
    static constexpr int kind = hkind::scalar;
    static constexpr int rows = 1, cols = 1;
    static constexpr bool literal = false;
};
template <int N, int I>
struct harg_traits<bswz<N, I, hlsl::lang_tag>> : hbool_component {};
template <>
struct harg_traits<bref<hlsl::lang_tag>> : hbool_component {};
template <class T, int R, int C>
struct harg_traits<hlsl::matrix<T, R, C>> {
    using elem = T;
    static constexpr int kind = hkind::mat;
    static constexpr int rows = R, cols = C;
    static constexpr bool literal = false;
};
template <class A>
using harg = harg_traits<std::remove_cvref_t<A>>;
template <class A>
using helem_t = typename harg<A>::elem;
template <class A>
concept HlslArg = harg<A>::kind != hkind::none;
template <class A>
concept HlslScalar = harg<A>::kind == hkind::scalar;
template <class A>
concept HlslVec = harg<A>::kind == hkind::vec;
template <class A>
concept HlslMat = harg<A>::kind == hkind::mat;
// one component, however it is spelled (float, float1, float1x1)
template <class A>
inline constexpr bool hsingle_v = harg<A>::rows * harg<A>::cols == 1;
template <class A>
inline constexpr bool hplain_v =
    std::is_arithmetic_v<std::remove_cvref_t<A>> || is_half_elem_v<std::remove_cvref_t<A>>;

// ---- shapes: a kind, rows and columns in one number (0: none)
constexpr int hshape_vec(int n) { return 200 + n; }
constexpr int hshape_mat(int r, int c) { return 300 + r * 10 + c; }
inline constexpr int hshape_scalar = 100;
// The kind, rows and columns of an argument as values. The functions below take
// them as parameters: conditions on template arguments warn in MSVC (C4127)
struct hdim {
    int kind, rows, cols;
};
template <class A>
inline constexpr hdim hdim_v{harg<A>::kind, harg<A>::rows, harg<A>::cols};
template <class... As>
constexpr bool hall_args(const As&... a) {
    return ((a.kind != hkind::none) && ...);
}
constexpr int hshape_of(const hdim& d) {
    return d.kind == hkind::scalar ? hshape_scalar
           : d.kind == hkind::vec  ? hshape_vec(d.cols)
                                   : hshape_mat(d.rows, d.cols);
}
template <class A>
inline constexpr int hshape_v = hshape_of(hdim_v<A>);
template <int S>
inline constexpr int hrows_v = S / 100 == 3 ? S / 10 % 10 : 1;
template <int S>
inline constexpr int hcols_v = S / 100 == 1 ? 1 : S % 10;

// The shape of a function call: the smallest width of its vectors, or rows
// and columns of its matrices; vectors and matrices do not mix
template <class... Ds>
constexpr int hfn_shape_of(const Ds&... ds) {
    int width = 9, rows = 9, cols = 9;
    bool vec = false, mat = false;
    auto put = [&](const hdim& d) {
        if (d.kind == hkind::vec) {
            vec = true;
            width = d.cols < width ? d.cols : width;
        } else if (d.kind == hkind::mat) {
            mat = true;
            rows = d.rows < rows ? d.rows : rows;
            cols = d.cols < cols ? d.cols : cols;
        }
    };
    if (!hall_args(ds...)) return 0;
    (put(ds), ...);
    if (vec && mat) return 0;
    return vec ? hshape_vec(width) : mat ? hshape_mat(rows, cols) : hshape_scalar;
}
template <class... As>
constexpr int hfn_shape() {
    return hfn_shape_of(hdim_v<As>...);
}
// The shape of a binary operator: one component spreads; of two vectors the
// shorter, of two matrices the one the other contains; a vector next to a
// matrix of one row or column (or a float4 next to a 2x2) the shorter, the
// left one when they are as long
constexpr int hop_shape_of(const hdim& x, const hdim& y) {
    if (!hall_args(x, y)) return 0;
    const int a = hshape_of(x), b = hshape_of(y);
    const int n = x.rows * x.cols, m = y.rows * y.cols;
    if (m == 1) return a;
    if (n == 1) return b;
    if (x.kind == y.kind) {
        if (x.rows <= y.rows && x.cols <= y.cols) return a;
        return x.rows >= y.rows && x.cols >= y.cols ? b : 0;
    }
    if (n == m) return a;
    const hdim& mat = x.kind == hkind::mat ? x : y;
    if (mat.rows != 1 && mat.cols != 1) return 0;
    return n < m ? a : b;
}
template <class A, class B>
constexpr int hop_shape() {
    return hop_shape_of(hdim_v<A>, hdim_v<B>);
}
// Whether a value of shape b converts to shape a
constexpr bool hassignable(int a, int b) {
    const int ka = a / 100, kb = b / 100;
    const int ra = ka == 3 ? a / 10 % 10 : 1, ca = ka == 1 ? 1 : a % 10;
    const int rb = kb == 3 ? b / 10 % 10 : 1, cb = kb == 1 ? 1 : b % 10;
    if (a == 0 || b == 0) return false;
    if (ra * ca == 1 || rb * cb == 1) return true;
    if (ka == kb) return rb >= ra && cb >= ca;
    if (ra * ca == rb * cb) return true;
    return (ka == 3 ? ra == 1 || ca == 1 : rb == 1 || cb == 1) && rb * cb >= ra * ca;
}

// ---- element types
template <class... As>
struct hstrong {
    using type = void;
};
template <class A, class... As>
struct hstrong<A, As...> {
    using rest = typename hstrong<As...>::type;
    static constexpr auto pick() {
        using T = helem_t<A>;
        if constexpr (std::is_same_v<T, bool> || harg<A>::literal)
            return std::type_identity<rest>{};
        else if constexpr (std::is_void_v<rest>)
            return std::type_identity<T>{};
        else
            return std::type_identity<common_elem_t<T, rest, hlsl::lang_tag>>{};
    }
    using type = typename decltype(pick())::type;
};
// The type arguments compute in: double, float, half, then the wider integer,
// unsigned where either is; literals and bools adapt to the others. Bools
// alone are BoolAs, float in functions and int in operators.
template <class BoolAs, class... As>
constexpr auto hcommon() {
    using T = typename hstrong<As...>::type;
    constexpr bool fraction =
        ((harg<As>::literal && std::is_same_v<helem_t<As>, double>) || ...);
    if constexpr (std::is_void_v<T>) {
        if constexpr (fraction)
            return std::type_identity<std::conditional_t<(hplain_v<As> && ...), double, float>>{};
        else
            return std::type_identity<std::conditional_t<(harg<As>::literal || ...), int, BoolAs>>{};
    } else {
        return std::type_identity<std::conditional_t<fraction && is_int_elem_v<T>, float, T>>{};
    }
}
// Between scalars alone an int is an int, not a literal: next to a 16-bit
// integer a literal's type would cut the value of a variable (v.x * k and
// max(k, int16_t(5)) with k = 100000). The int a literal gives instead holds
// every result.
template <class BoolAs, class... As>
constexpr auto hcommon_int() {
    using T = typename decltype(hcommon<BoolAs, As...>())::type;
    if constexpr (is_int_elem_v<T> && sizeof(T) == 2 && ((harg<As>::kind == hkind::scalar) && ...) &&
                  (std::is_same_v<std::remove_cvref_t<As>, int> || ...))
        return std::type_identity<common_elem_t<T, int, hlsl::lang_tag>>{};
    else
        return std::type_identity<T>{};
}
template <class... As>
using hcommon_t = typename decltype(hcommon_int<float, As...>())::type;
template <class... As>
using hop_elem_t = typename decltype(hcommon_int<int, As...>())::type;
// Whether an argument of type A is an int that a 16-bit integer type E cuts
template <class E, class A>
inline constexpr bool hint_cut_v = false;
template <class E>
    requires is_int_elem_v<E>
inline constexpr bool hint_cut_v<E, int> = sizeof(E) == 2;
// ... of the functions that compute in floating point: half or float
template <class... As>
using hfloat_t =
    std::conditional_t<is_half_elem_v<hcommon_t<As...>>, hcommon_t<As...>, float>;
// ... of the ones that take half, float and double as they are
template <class A>
using hreal_t = std::conditional_t<is_int_elem_v<hcommon_t<A>>, float, hcommon_t<A>>;
// ... and of the bit functions
template <class A>
using hbits_t = std::conditional_t<is_int_elem_v<helem_t<A>>, helem_t<A>, int>;

// ---- conversion
template <int N, class E>
struct hvec_of {
    using type = hvec<N, E>;
};
template <int N>
    requires(N >= 2)
struct hvec_of<N, bool> {
    using type = bvec<N, hlsl::lang_tag>;
};
template <int N, class E>
using hvec_of_t = typename hvec_of<N, E>::type;
template <class E, int S>
constexpr auto htype() {
    if constexpr (S / 100 == 1)
        return std::type_identity<E>{};
    else if constexpr (S / 100 == 2)
        return std::type_identity<hvec_of_t<hcols_v<S>, E>>{};
    else
        return std::type_identity<hlsl::matrix<E, hrows_v<S>, hcols_v<S>>>{};
}
template <class E, int S>
using htype_t = typename decltype(htype<E, S>())::type;

template <class E, class V>
SHADER_MATH_INLINE E hcast(V v) {
    if constexpr (std::is_same_v<E, V>)
        return v;
    else if constexpr (std::is_same_v<E, bool>)
        return v != V(0);
    else if constexpr (std::is_same_v<V, bool>)
        return v ? E(1.0f) : E(0.0f);
    else
        return elem_cast<E>(v);
}
// component i of an argument (row by row)
template <class E, class A>
SHADER_MATH_INLINE E hat(const A& a, int i) {
    using X = harg<A>;
    if constexpr (X::kind == hkind::scalar) {
        return hcast<E>(static_cast<typename X::elem>(static_cast<typename X::value>(a)));
    } else if constexpr (X::kind == hkind::mat) {
        return hcast<E>(static_cast<typename X::elem>(a.row_[i / X::cols][i % X::cols]));
    } else if constexpr (bvec_size_v<A> >= 2) {
        return hcast<E>(static_cast<bool>(a[i]));
    } else {
        return hcast<E>(static_cast<typename X::elem>(to_vec(a)[i]));
    }
}
// The argument as shape S of element E
template <class E, int S, class A>
SHADER_MATH_INLINE decltype(auto) hconv(const A& a) {
    using R = htype_t<E, S>;
    using X = harg<A>;
    constexpr int rows = hrows_v<S>, cols = hcols_v<S>;
    if constexpr (std::is_same_v<A, R>) {
        return (a);
    } else if constexpr (S == hshape_scalar) {
        return hat<E>(a, 0);
    } else if constexpr (hsingle_v<A>) {
        return R(hat<E>(a, 0));
    } else if constexpr (X::kind == hkind::vec && S / 100 == 2 && cols >= 2) {
        if constexpr (bvec_size_v<A> >= 2)
            return R(to_bvec(a));
        else
            return R(to_vec(a));
    } else if constexpr (S / 100 == 2) {
        if constexpr (cols == 1) {
            return R(hat<E>(a, 0));
        } else {
            R o;
            for (int i = 0; i < cols; ++i) o[i] = hat<E>(a, i);
            return o;
        }
    } else {
        R o;
        each_row<rows>([&](int r) {
            if constexpr (X::kind == hkind::mat && cols >= 2 && X::cols >= 2)
                o.row_[r] = hconv<E, hshape_vec(cols)>(a.row_[r]);
            else
                for (int c = 0; c < cols; ++c)
                    o.row_[r][c] = hat<E>(a, X::kind == hkind::mat ? r * X::cols + c : r * cols + c);
        });
        return o;
    }
}

// A row as the vector the shared functions run on (of two lanes for one
// component), and a result of theirs as an hlsl value
template <class E>
SHADER_MATH_INLINE lvec<2, E> hlanes(const E& s) {
    return lvec<2, E>(s);
}
template <int N, class E>
SHADER_MATH_INLINE auto hlanes(const hvec<N, E>& v) {
    if constexpr (N == 1)
        return lvec<2, E>(v.comp_[0]);
    else
        return lvec<N, E>(v.q_);
}
template <int C, int N, class E>
SHADER_MATH_INLINE hvec<C, E> hresult(const lvec<N, E>& v) {
    if constexpr (C == 1)
        return hvec<1, E>(v[0]);
    else
        return hvec<C, E>(v.q_);
}
template <int C, int N>
SHADER_MATH_INLINE hvec_of_t<C, bool> hresult(const bvec<N, lane_tag>& v) {
    if constexpr (C == 1)
        return hvec<1, bool>(v[0]);
    else
        return bvec<C, hlsl::lang_tag>(v.m_);
}
template <class V>
struct hresult_elem {
    using type = bool;
};
template <int N, class E>
struct hresult_elem<lvec<N, E>> {
    using type = E;
};
// f on every row of the arguments, converted to shape S of element E
template <class E, int S, class F, class... As>
SHADER_MATH_INLINE auto hmap(F f, const As&... as) {
    if constexpr (S == hshape_scalar) {
        const auto r = f(hlanes(hat<E>(as, 0))...);
        return static_cast<typename hresult_elem<std::remove_cvref_t<decltype(r)>>::type>(r[0]);
    } else if constexpr (S / 100 == 2) {
        return hresult<hcols_v<S>>(f(hlanes(hconv<E, S>(as))...));
    } else {
        return [&f](const auto&... ms) {
            using V = std::remove_cvref_t<decltype(f(hlanes(ms.row_[0])...))>;
            hlsl::matrix<typename hresult_elem<V>::type, hrows_v<S>, hcols_v<S>> o;
            each_row<hrows_v<S>>([&](int r) { o.row_[r] = hresult<hcols_v<S>>(f(hlanes(ms.row_[r])...)); });
            return o;
        }(hconv<E, S>(as)...);
    }
}
// a bool value as a mask register, for the selection of rows
template <int N>
SHADER_MATH_INLINE bvec<N, lane_tag> hmask(const bvec<N, hlsl::lang_tag>& b) {
    return bvec<N, lane_tag>(b.m_);
}
SHADER_MATH_INLINE bvec<2, lane_tag> hmask(const hvec<1, bool>& b) {
    return bvec<2, lane_tag>(b.comp_[0]);
}
SHADER_MATH_INLINE bvec<2, lane_tag> hmask(bool b) {
    return bvec<2, lane_tag>(b);
}

// ---- calls
template <class... As>
concept HlslCall = hfn_shape<As...>() != 0;
// scalars and vectors only
template <class... As>
concept HlslVecCall = HlslCall<As...> && !(HlslMat<As> || ...);
template <int N, class... As>
concept HlslCallOf = sizeof...(As) == N && HlslCall<As...>;
template <int N, class... As>
concept HlslVecCallOf = sizeof...(As) == N && HlslVecCall<As...>;

// The operands of operators. C++ keeps its own operators for two scalars, and
// the ones the languages share take vectors of one type.
template <class A, class B>
constexpr bool hshared_op() {
    if constexpr (SameVec<A, B>)
        return true;
    else if constexpr (VecLike<A>)
        return VecScalar<B, A>;
    else if constexpr (VecLike<B>)
        return VecScalar<A, B>;
    else
        return false;
}
template <class A>
using hshift_t = std::conditional_t<std::is_same_v<helem_t<A>, bool>, int, helem_t<A>>;
// Two scalars, one of them a component (v.x): C++ converts the component and
// uses its own operator. Where that gives another type than HLSL (int for 16
// bits, a signed result for int and uint16_t), none at all (half), or leaves
// results undefined that the vectors define (integers: overflow, x / 0, a
// shift count beyond the width), the operators below take over. A plain
// double next to float stays with C++, which computes in double.
template <class A>
inline constexpr bool hint_v = std::is_same_v<helem_t<A>, bool> || is_int_elem_v<helem_t<A>>;
template <class E, class T>
inline constexpr bool hsame_builtin_v =
    std::is_same_v<E, hlsl_num_t<std::remove_cvref_t<T>>>;
template <class A, class B, bool Shift>
constexpr bool hcomponent_op() {
    if constexpr (!HlslScalar<A> || !HlslScalar<B> || (hplain_v<A> && hplain_v<B>)) {
        return false;
    } else {
        using X = helem_t<A>;
        using Y = helem_t<B>;
        if constexpr (is_half_elem_v<X> || is_half_elem_v<Y>)
            return !Shift;
        else if constexpr (Shift)
            return hint_v<A> && hint_v<B>;
        else if constexpr (std::is_same_v<A, double> || std::is_same_v<B, double>)
            return false;
        else
            return is_int_elem_v<hop_elem_t<A, B>> || !hsame_builtin_v<hop_elem_t<A, B>, decltype(X() + Y())>;
    }
}
// the scalars of syntax.hpp have operators of their own for these
template <class A, class B>
inline constexpr bool shader_scalar_pair_v =
    HlslScalar<A> && HlslScalar<B> && (is_shader_scalar_v<A> || is_shader_scalar_v<B>);
template <class A, class B, bool Shift = false>
concept HlslOp = hop_shape<A, B>() != 0 && !shader_scalar_pair_v<A, B> &&
                 (!(HlslScalar<A> && HlslScalar<B>) || hcomponent_op<A, B, Shift>());
template <class A, class B>
concept HlslArith = HlslOp<A, B> && !hshared_op<A, B>();
template <class A, class B>
concept HlslRem = (HlslOp<A, B> || (HlslScalar<A> && HlslScalar<B> && !shader_scalar_pair_v<A, B> &&
                                    !(hplain_v<A> && hplain_v<B>) && !is_int_elem_v<hop_elem_t<A, B>>)) &&
                  !std::is_same_v<hop_elem_t<A, B>, double> &&
                  !(hshared_op<A, B>() && is_int_elem_v<hop_elem_t<A, B>>);
template <class A, class B>
concept HlslBits = HlslArith<A, B> && hint_v<A> && hint_v<B>;
template <class A, class B>
concept HlslShift = HlslOp<A, B, true> && hint_v<A> && hint_v<B>;

// the operand of a unary operator: also a half or integer component
template <class A>
concept HlslUnary =
    ((HlslVec<A> || HlslMat<A>) && !VecLike<A>) ||
    (HlslScalar<A> && !hplain_v<A> && (is_half_elem_v<helem_t<A>> || is_int_elem_v<helem_t<A>>));

// Assignment to an lvalue argument: the value cut to its shape and converted
template <class A>
concept HlslLvalue = HlslArg<A> && !std::is_const_v<A> && !hplain_v<A> &&
                     requires(A& a, const htype_t<helem_t<A>, hshape_v<A>>& v) { a = v; };
// an output argument of a function: plain scalars too
// (not a temporary scalar, vector or matrix, whose value would be lost:
// modf(x, float3(0)); a temporary proxy such as ext::ref(v.xyz) writes through)
template <class A>
concept HlslOut = HlslArg<A> && !std::is_const_v<std::remove_reference_t<A>> &&
                  (hplain_v<A> || HlslLvalue<std::remove_reference_t<A>>) &&
                  (std::is_lvalue_reference_v<A> ||
                   (!hplain_v<A> && !std::is_same_v<std::remove_cvref_t<A>, htype_t<helem_t<A>, hshape_v<A>>>));
template <class A, class V>
SHADER_MATH_INLINE void hassign(A& a, const V& v) {
    a = hconv<helem_t<A>, hshape_v<A>>(v);
}
template <class A, class B>
concept HlslCompound =
    (HlslLvalue<A> ||
     (hplain_v<A> && !std::is_const_v<A> && HlslArg<A> &&
      (!HlslScalar<B> ||
       (!hplain_v<B> && (is_half_elem_v<A> || is_half_elem_v<helem_t<B>> || is_int_elem_v<A>))))) &&
    HlslArg<B> && hassignable(hshape_v<A>, hshape_v<B>);
// a += b is an operator of a's own class (syntax.hpp)
template <class A, class B>
inline constexpr bool has_own_compound_v = false;
// The type a += b computes in. A double on the left is a variable, not a literal
template <class A, class B>
using hcompound_elem_t = std::conditional_t<std::is_same_v<A, double>, double, hop_elem_t<A, B>>;
// ... and a /= b, a %= b: there the bits an int loses next to 16-bit integers matter
template <class A, class B>
using hcompound_div_t =
    typename std::conditional_t<hint_cut_v<hcompound_elem_t<A, B>, B>,
                                common_elem<hcompound_elem_t<A, B>, int, hlsl::lang_tag>,
                                std::type_identity<hcompound_elem_t<A, B>>>::type;

SHADER_MATH_INLINE std::uint32_t half_to_bits(float x) {
    return half_bits::from_f32(x);
}
// f32tof16 as D3D12 computes it: toward zero, and every bit of a NaN's mantissa set
SHADER_MATH_INLINE std::uint32_t half_to_bits_toward_zero(float x) {
    const std::uint32_t h = half_bits::from_f32(x);
    if (x != x) return h | 0x3FFu;
    return std::fabs(half_bits::to_f32(static_cast<unsigned short>(h))) > std::fabs(x) ? h - 1u : h;
}
SHADER_MATH_INLINE float half_from_bits(std::uint32_t x) {
    return half_bits::to_f32(static_cast<unsigned short>(x & 0xFFFFu));
}

}  // namespace detail
namespace hlsl {

// whether the element type (the rest) cuts the argument x of type X, an int
// variable or a constant beyond 16 bits, to 16 bits
#define SM_HLSL_CUT(X, x, ...) \
    (detail::hint_cut_v<detail::__VA_ARGS__, X> && SHADER_MATH_MAY_CUT(x))

// ---- operators ----------------------------------------------------------------
// Component-wise on scalars, vectors and matrices (float3x4 * float4x3 does
// not compile: use mul)
#define SM_HLSL_BINOP(sym, Args, Elem, cuts, expr)                                       \
    template <class A, class B>                                                          \
        requires detail::Args<A, B>                                                      \
    SHADER_MATH_INLINE auto operator sym(const A& a, const B& b)                         \
        SHADER_MATH_WARN_INT_CUT(cuts && SM_HLSL_CUT(A, a, hop_elem_t<A, B>))            \
        SHADER_MATH_WARN_INT_CUT(cuts && SM_HLSL_CUT(B, b, hop_elem_t<A, B>)) {          \
        using E = detail::Elem;                                                          \
        return detail::hmap<E, detail::hop_shape<A, B>()>(                               \
            [](const auto& x, const auto& y) { return expr; }, a, b);                    \
    }
#define SM_HLSL_CMP(fn) \
    (detail::bvec<std::remove_cvref_t<decltype(x)>::size_v, detail::lane_tag>(detail::vops<E>::fn(x.q_, y.q_)))
#define SM_HLSL_COMMON hop_elem_t<A, B>
SM_HLSL_BINOP(+, HlslArith, SM_HLSL_COMMON, true, x + y)
SM_HLSL_BINOP(-, HlslArith, SM_HLSL_COMMON, true, x - y)
SM_HLSL_BINOP(*, HlslArith, SM_HLSL_COMMON, true, x * y)
SM_HLSL_BINOP(/, HlslArith, SM_HLSL_COMMON, true, x / y)
SM_HLSL_BINOP(&, HlslBits, SM_HLSL_COMMON, true, x & y)
SM_HLSL_BINOP(|, HlslBits, SM_HLSL_COMMON, true, x | y)
SM_HLSL_BINOP(^, HlslBits, SM_HLSL_COMMON, true, x ^ y)
SM_HLSL_BINOP(<<, HlslShift, hshift_t<A>, false, x << y)
SM_HLSL_BINOP(>>, HlslShift, hshift_t<A>, false, x >> y)
// comparisons give bools per component: `if (a == b)` does not compile, use
// all() / any()
SM_HLSL_BINOP(==, HlslOp, SM_HLSL_COMMON, true, SM_HLSL_CMP(cmp_eq))
SM_HLSL_BINOP(!=, HlslOp, SM_HLSL_COMMON, true, SM_HLSL_CMP(cmp_ne))
SM_HLSL_BINOP(<, HlslOp, SM_HLSL_COMMON, true, SM_HLSL_CMP(cmp_lt))
SM_HLSL_BINOP(<=, HlslOp, SM_HLSL_COMMON, true, SM_HLSL_CMP(cmp_le))
SM_HLSL_BINOP(>, HlslOp, SM_HLSL_COMMON, true, SM_HLSL_CMP(cmp_gt))
SM_HLSL_BINOP(>=, HlslOp, SM_HLSL_COMMON, true, SM_HLSL_CMP(cmp_ge))
#undef SM_HLSL_BINOP
#undef SM_HLSL_CMP
// % on floats is fmod (the sign of the left operand); double has none
}  // namespace hlsl
namespace detail {
struct hrem_fn {
    template <class V>
    SHADER_MATH_INLINE auto operator()(const V& x, const V& y) const {
        if constexpr (is_int_elem_v<typename V::elem_t>)
            return x % y;
        else
            return core::fmod_impl(x, y);
    }
};
}  // namespace detail
namespace hlsl {
template <class A, class B>
    requires detail::HlslRem<A, B>
SHADER_MATH_INLINE auto operator%(const A& a, const B& b)
    SHADER_MATH_WARN_INT_CUT(SM_HLSL_CUT(A, a, hop_elem_t<A, B>))
    SHADER_MATH_WARN_INT_CUT(SM_HLSL_CUT(B, b, hop_elem_t<A, B>)) {
    return detail::hmap<detail::hop_elem_t<A, B>, detail::hop_shape<A, B>()>(detail::hrem_fn{}, a, b);
}

// + - ~ ! on what the shared operators do not take: matrices, one-component
// vectors and bools (which count as ints)
#define SM_HLSL_UNOP(sym, cond)                                                          \
    template <class A>                                                                   \
        requires(cond)                                                                   \
    SHADER_MATH_INLINE auto operator sym(const A& a) {                                   \
        return detail::hmap<detail::hop_elem_t<A>, detail::hshape_v<A>>(                 \
            [](const auto& x) { return sym x; }, a);                                     \
    }
SM_HLSL_UNOP(-, detail::HlslUnary<A>)
SM_HLSL_UNOP(+, detail::HlslUnary<A>)
SM_HLSL_UNOP(~, detail::HlslUnary<A> && detail::hint_v<A>)
#undef SM_HLSL_UNOP
template <class A>
    requires(detail::HlslVec<A> || detail::HlslMat<A>)
SHADER_MATH_INLINE auto operator!(const A& a) {
    using E = detail::hop_elem_t<A>;
    return detail::hmap<E, detail::hshape_v<A>>(
        [](const auto& x) {
            return detail::bvec<std::remove_cvref_t<decltype(x)>::size_v, detail::lane_tag>(
                detail::vops<E>::cmp_eq(x.q_, detail::vops<E>::zero()));
        },
        a);
}
// && and || take scalars only: use and() / or() in HLSL, & and | here
template <class A, class B>
    requires((detail::HlslVec<A> || detail::HlslMat<A> || detail::HlslVec<B> || detail::HlslMat<B>) &&
             detail::HlslArg<A> && detail::HlslArg<B>)
void operator&&(const A&, const B&) = delete;
template <class A, class B>
    requires((detail::HlslVec<A> || detail::HlslMat<A> || detail::HlslVec<B> || detail::HlslMat<B>) &&
             detail::HlslArg<A> && detail::HlslArg<B>)
void operator||(const A&, const B&) = delete;

// a += b: computed as a + b, then converted back to a's type (int3 += 0.5
// computes in float); b may be longer than a, not shorter
#define SM_HLSL_COMPOUND(sym, cond, Elem, fn)                                            \
    template <class A, class B>                                                          \
        requires(detail::HlslCompound<A, B> && !detail::has_own_compound_v<A, B> && cond) \
    SHADER_MATH_INLINE A& operator sym##=(A& a, const B& b) {                            \
        using E = Elem;                                                                  \
        detail::hassign(a, detail::hmap<E, detail::hshape_v<A>>(fn, a, b));              \
        return a;                                                                        \
    }
#define SM_HLSL_BOTH(sym) [](const auto& x, const auto& y) { return x sym y; }
#define SM_HLSL_COMPOUND_ELEM detail::hcompound_elem_t<A, B>
#define SM_HLSL_COMPOUND_DIV detail::hcompound_div_t<A, B>
#define SM_HLSL_NUM (!std::is_same_v<detail::helem_t<A>, bool>)
#define SM_HLSL_INTS (detail::hint_v<A> && detail::hint_v<B>)
// b[i] has its own &= |= ^=, which older g++ finds ambiguous with these
#define SM_HLSL_BITS (SM_HLSL_INTS && !std::is_same_v<A, detail::bref<lang_tag>>)
SM_HLSL_COMPOUND(+, SM_HLSL_NUM, SM_HLSL_COMPOUND_ELEM, SM_HLSL_BOTH(+))
SM_HLSL_COMPOUND(-, SM_HLSL_NUM, SM_HLSL_COMPOUND_ELEM, SM_HLSL_BOTH(-))
SM_HLSL_COMPOUND(*, SM_HLSL_NUM, SM_HLSL_COMPOUND_ELEM, SM_HLSL_BOTH(*))
SM_HLSL_COMPOUND(/, SM_HLSL_NUM, SM_HLSL_COMPOUND_DIV, SM_HLSL_BOTH(/))
SM_HLSL_COMPOUND(%, (SM_HLSL_NUM && !std::is_same_v<SM_HLSL_COMPOUND_ELEM, double>), SM_HLSL_COMPOUND_DIV,
                 detail::hrem_fn{})
// s %= v.x, which is no C++ operation on floats
template <class A, class B>
    requires(detail::hplain_v<A> && !std::is_const_v<A> && !std::is_same_v<A, double> &&
             !std::is_same_v<A, bool> && detail::HlslScalar<A> && detail::HlslScalar<B> &&
             !detail::HlslCompound<A, B> && detail::HlslRem<A, B>)
SHADER_MATH_INLINE A& operator%=(A& a, const B& b) {
    a = detail::hcast<A>(a % b);
    return a;
}
SM_HLSL_COMPOUND(&, SM_HLSL_BITS, detail::SM_HLSL_COMMON, SM_HLSL_BOTH(&))
SM_HLSL_COMPOUND(|, SM_HLSL_BITS, detail::SM_HLSL_COMMON, SM_HLSL_BOTH(|))
SM_HLSL_COMPOUND(^, SM_HLSL_BITS, detail::SM_HLSL_COMMON, SM_HLSL_BOTH(^))
SM_HLSL_COMPOUND(<<, (SM_HLSL_NUM && SM_HLSL_INTS), detail::hshift_t<A>, SM_HLSL_BOTH(<<))
SM_HLSL_COMPOUND(>>, (SM_HLSL_NUM && SM_HLSL_INTS), detail::hshift_t<A>, SM_HLSL_BOTH(>>))
#undef SM_HLSL_COMPOUND
#undef SM_HLSL_COMPOUND_ELEM
#undef SM_HLSL_COMPOUND_DIV
// b[i] |= v: the first component of a vector or matrix
#define SM_HLSL_BIT_COMPOUND(sym)                                                        \
    template <class B>                                                                   \
        requires(detail::HlslArg<B> && !detail::BoolArg<B, lang_tag> && detail::hint_v<B>) \
    SHADER_MATH_INLINE detail::bref<lang_tag> operator sym##=(detail::bref<lang_tag> a, const B& b) { \
        a sym##= detail::hat<detail::helem_t<B>>(b, 0);                                 \
        return a;                                                                        \
    }
SM_HLSL_BIT_COMPOUND(&)
SM_HLSL_BIT_COMPOUND(|)
SM_HLSL_BIT_COMPOUND(^)
#undef SM_HLSL_BIT_COMPOUND
// arithmetic on a bool variable does not compile (C++ would convert v.x and add)
#define SM_HLSL_NO_BOOL(sym)                                                             \
    template <class B>                                                                   \
        requires(detail::HlslArg<B> && !detail::hplain_v<B>)                             \
    void operator sym##=(bool&, const B&) = delete;
SM_HLSL_NO_BOOL(+)
SM_HLSL_NO_BOOL(-)
SM_HLSL_NO_BOOL(*)
SM_HLSL_NO_BOOL(/)
SM_HLSL_NO_BOOL(%)
SM_HLSL_NO_BOOL(<<)
SM_HLSL_NO_BOOL(>>)
#undef SM_HLSL_NO_BOOL
#undef SM_HLSL_BOTH
#undef SM_HLSL_NUM
#undef SM_HLSL_INTS
#undef SM_HLSL_BITS
#undef SM_HLSL_COMMON

#define SM_HLSL_STEP(sym)                                                                \
    template <int R, int C, class T>                                                     \
        requires(!std::is_same_v<T, bool>)                                               \
    SHADER_MATH_INLINE matrix<T, R, C>& operator sym##sym(matrix<T, R, C>& a) {          \
        a = a sym T(1.0f);                                                               \
        return a;                                                                        \
    }                                                                                    \
    template <int R, int C, class T>                                                     \
        requires(!std::is_same_v<T, bool>)                                               \
    SHADER_MATH_INLINE matrix<T, R, C> operator sym##sym(matrix<T, R, C>& a, int) {      \
        const matrix<T, R, C> old = a;                                                   \
        a = a sym T(1.0f);                                                               \
        return old;                                                                      \
    }
SM_HLSL_STEP(+)
SM_HLSL_STEP(-)
#undef SM_HLSL_STEP

// ---- component-wise functions -------------------------------------------------
// name(args...): N arguments of any mix of scalars and vectors, or scalars and
// matrices, computed in element Elem by the expression on x, y, z
#define SM_HLSL_FN1(name, Elem, expr)                                                    \
    template <class A>                                                                   \
        requires detail::HlslCall<A>                                                     \
    SHADER_MATH_INLINE auto name(const A& a) {                                           \
        using E = Elem;                                                                  \
        return detail::hmap<E, detail::hshape_v<A>>([](const auto& x) { return expr; }, a); \
    }
// ... for the transcendental functions, which have a path of their own for a scalar
#define SM_HLSL_LIBM_FN1(name, fn)                                                       \
    template <class A>                                                                   \
        requires detail::HlslCall<A>                                                     \
    SHADER_MATH_INLINE auto name(const A& a) {                                           \
        using E = detail::hfloat_t<A>;                                                   \
        if constexpr (detail::hshape_v<A> == detail::hshape_scalar)                      \
            return detail::core::fn##_scalar<E>(detail::hat<E>(a, 0));                   \
        else                                                                             \
            return detail::hmap<E, detail::hshape_v<A>>([](const auto& x) { return detail::core::fn(x); }, a); \
    }
#define SM_HLSL_FN2(name, Elem, expr)                                                    \
    template <class... As>                                                               \
        requires detail::HlslCallOf<2, As...>                                            \
    SHADER_MATH_INLINE auto name(const As&... as)                                        \
        SHADER_MATH_WARN_INT_CUT((SM_HLSL_CUT(As, as, hcommon_t<As...>) || ...)) {       \
        using E = Elem;                                                                  \
        return detail::hmap<E, detail::hfn_shape<As...>()>(                              \
            [](const auto& x, const auto& y) { return expr; }, as...);                   \
    }
#define SM_HLSL_LIBM_FN2(name, fn, scalar)                                               \
    template <class... As>                                                               \
        requires detail::HlslCallOf<2, As...>                                            \
    SHADER_MATH_INLINE auto name(const As&... as)                                        \
        SHADER_MATH_WARN_INT_CUT((SM_HLSL_CUT(As, as, hcommon_t<As...>) || ...)) {       \
        using E = detail::hfloat_t<As...>;                                               \
        constexpr int shape = detail::hfn_shape<As...>();                                \
        if constexpr (shape == detail::hshape_scalar)                                    \
            return scalar<E>(detail::hat<E>(as, 0)...);                                  \
        else                                                                             \
            return detail::hmap<E, shape>([](const auto& x, const auto& y) { return fn(x, y); }, as...); \
    }
#define SM_HLSL_FN3(name, Elem, expr)                                                    \
    template <class... As>                                                               \
        requires detail::HlslCallOf<3, As...>                                            \
    SHADER_MATH_INLINE auto name(const As&... as)                                        \
        SHADER_MATH_WARN_INT_CUT((SM_HLSL_CUT(As, as, hcommon_t<As...>) || ...)) {       \
        using E = Elem;                                                                  \
        return detail::hmap<E, detail::hfn_shape<As...>()>(                              \
            [](const auto& x, const auto& y, const auto& z) { return expr; }, as...);    \
    }
// abs, min, max, clamp and mad keep every type (bools count as float);
// saturate and rcp keep half, float and double
SM_HLSL_FN1(abs, detail::hcommon_t<A>, detail::core::abs(x))
SM_HLSL_FN2(min, detail::hcommon_t<As...>, detail::core::min(x, y))
SM_HLSL_FN2(max, detail::hcommon_t<As...>, detail::core::max(x, y))
SM_HLSL_FN3(clamp, detail::hcommon_t<As...>, detail::core::clamp(x, y, z))
SM_HLSL_FN1(saturate, detail::hreal_t<A>, detail::core::saturate_impl(x))
SM_HLSL_FN1(rcp, detail::hreal_t<A>, detail::core::rcp_impl(x))
}  // namespace hlsl
namespace detail {
template <class V>
SHADER_MATH_INLINE auto hmad(const V& a, const V& b, const V& c) {
    if constexpr (is_int_elem_v<typename V::elem_t>)
        return a * b + c;
    else
        return core::mad_impl(a, b, c);
}
// -1, 0 or 1 as an int; 0 for NaN
template <int N, class T>
SHADER_MATH_INLINE auto hsign(const lvec<N, T>& v) {
    using B = bvec<N, lane_tag>;
    return lvec<N, int>(B(vops<T>::cmp_gt(v.q_, vops<T>::zero()))) -
           lvec<N, int>(B(vops<T>::cmp_lt(v.q_, vops<T>::zero())));
}
}  // namespace detail
namespace hlsl {
SM_HLSL_FN3(mad, detail::hcommon_t<As...>, detail::hmad(x, y, z))
SM_HLSL_FN1(sign, detail::hcommon_t<A>, detail::hsign(x))
// The others compute in half where every argument is half (or an integer, a
// bool or a literal next to one), in float otherwise, double included, as DXC
// lowers them
SM_HLSL_LIBM_FN1(acos, acos)
SM_HLSL_LIBM_FN1(asin, asin)
SM_HLSL_LIBM_FN1(atan, atan)
SM_HLSL_FN1(ceil, detail::hfloat_t<A>, detail::core::ceil(x))
SM_HLSL_LIBM_FN1(cos, cos)
SM_HLSL_LIBM_FN1(cosh, cosh)
SM_HLSL_FN1(degrees, detail::hfloat_t<A>, detail::core::degrees(x))
SM_HLSL_LIBM_FN1(exp, exp)
SM_HLSL_LIBM_FN1(exp2, exp2)
SM_HLSL_FN1(floor, detail::hfloat_t<A>, detail::core::floor(x))
SM_HLSL_FN1(frac, detail::hfloat_t<A>, detail::core::fract_impl(x))
SM_HLSL_LIBM_FN1(log, log)
SM_HLSL_LIBM_FN1(log10, log10_impl)
SM_HLSL_LIBM_FN1(log2, log2)
SM_HLSL_FN1(radians, detail::hfloat_t<A>, detail::core::radians(x))
SM_HLSL_FN1(rsqrt, detail::hfloat_t<A>, detail::core::rsqrt_impl(x))
SM_HLSL_LIBM_FN1(sin, sin)
SM_HLSL_LIBM_FN1(sinh, sinh)
SM_HLSL_FN1(sqrt, detail::hfloat_t<A>, detail::core::sqrt(x))
SM_HLSL_LIBM_FN1(tan, tan)
SM_HLSL_LIBM_FN1(tanh, tanh)
SM_HLSL_FN1(trunc, detail::hfloat_t<A>, detail::core::trunc(x))
SM_HLSL_LIBM_FN2(atan2, detail::core::atan2_dxil_impl, detail::core::atan2_dxil_scalar)
SM_HLSL_FN2(fmod, detail::hfloat_t<As...>, detail::core::fmod_impl(x, y))
SM_HLSL_FN2(ldexp, detail::hfloat_t<As...>, detail::core::ldexp_impl(x, y))
SM_HLSL_LIBM_FN2(pow, detail::core::pow, detail::core::pow_scalar)
SM_HLSL_FN2(step, detail::hfloat_t<As...>, detail::core::step(x, y))
SM_HLSL_FN3(lerp, detail::hfloat_t<As...>, detail::core::lerp_impl(x, y, z))
SM_HLSL_FN3(smoothstep, detail::hfloat_t<As...>, detail::core::smoothstep(x, y, z))

// round: scalars take plain functions, not the template. libc++ and MSVC
// declare ::round(float) (halves away from zero), which a template would
// quietly lose to; this way an unqualified round(x) is ambiguous there and
// qualified calls always resolve.
SHADER_MATH_INLINE float round(float a) {
    return detail::core::round_lane(a);
}
SHADER_MATH_INLINE float round(double a) {
    return detail::core::round_lane(static_cast<float>(a));
}
#if defined(SHADER_MATH_HAS_HALF)
SHADER_MATH_INLINE detail::half_t round(detail::half_t a) {
    return detail::core::round_lane(a);
}
#endif
template <class A>
    requires(detail::HlslCall<A> && !std::is_floating_point_v<A> && !detail::is_half_elem_v<A>)
SHADER_MATH_INLINE auto round(const A& a) {
    return detail::hmap<detail::hfloat_t<A>, detail::hshape_v<A>>(
        [](const auto& x) { return detail::core::round(x); }, a);
}

// libc++ declares sin(x) ... for bool and every integer type as a template, which
// neither wins nor loses against the ones above; plain functions win
#define SM_HLSL_INT_SCALAR(name, R, I) \
    SHADER_MATH_INLINE R name(I a) { return ::shader_math::hlsl::name(static_cast<float>(a)); }
#define SM_HLSL_INT_SCALARS(name, R)               \
    SM_HLSL_INT_SCALAR(name, R, bool)              \
    SM_HLSL_INT_SCALAR(name, R, short)             \
    SM_HLSL_INT_SCALAR(name, R, unsigned short)    \
    SM_HLSL_INT_SCALAR(name, R, int)               \
    SM_HLSL_INT_SCALAR(name, R, unsigned int)      \
    SM_HLSL_INT_SCALAR(name, R, long)              \
    SM_HLSL_INT_SCALAR(name, R, unsigned long)     \
    SM_HLSL_INT_SCALAR(name, R, long long)         \
    SM_HLSL_INT_SCALAR(name, R, unsigned long long)
SM_HLSL_INT_SCALARS(acos, float)
SM_HLSL_INT_SCALARS(asin, float)
SM_HLSL_INT_SCALARS(atan, float)
SM_HLSL_INT_SCALARS(ceil, float)
SM_HLSL_INT_SCALARS(cos, float)
SM_HLSL_INT_SCALARS(cosh, float)
SM_HLSL_INT_SCALARS(exp, float)
SM_HLSL_INT_SCALARS(exp2, float)
SM_HLSL_INT_SCALARS(floor, float)
SM_HLSL_INT_SCALARS(log, float)
SM_HLSL_INT_SCALARS(log10, float)
SM_HLSL_INT_SCALARS(log2, float)
SM_HLSL_INT_SCALARS(round, float)
SM_HLSL_INT_SCALARS(sin, float)
SM_HLSL_INT_SCALARS(sinh, float)
SM_HLSL_INT_SCALARS(sqrt, float)
SM_HLSL_INT_SCALARS(tan, float)
SM_HLSL_INT_SCALARS(tanh, float)
SM_HLSL_INT_SCALARS(trunc, float)

// fma: double arguments only (next to literals), exact single rounding
}  // namespace hlsl
namespace detail {
// syntax.hpp adds overloads with narrower constraints, hence the concepts here
template <class... As>
concept HlslFmaCall = HlslCallOf<3, As...> && ((std::is_same_v<helem_t<As>, double> || harg<As>::literal) && ...) &&
                      (std::is_same_v<helem_t<As>, double> || ...);
}  // namespace detail
namespace hlsl {
template <class... As>
    requires detail::HlslFmaCall<As...>
SHADER_MATH_INLINE auto fma(const As&... as) {
    return detail::hmap<double, detail::hfn_shape<As...>()>(
        [](const auto& x, const auto& y, const auto& z) { return detail::core::mad_impl(x, y, z); },
        as...);
}

// isnan / isinf / isfinite / isnormal: true or false per component. A finite double that
// float cannot hold is infinite, as DXC converts it first. The parameters
// name the types because the MSVC UCRT declares unconstrained isnan(_Ty) ...
// templates, which only a more specialized parameter beats; the scalar form
// takes its argument by value so that against those the constraint decides.
// (m._m00_m11 with SHADER_MATH_MATRIX_SWIZZLE)
#if defined(SHADER_MATH_MATRIX_SWIZZLE)
#define SM_HLSL_CLASSIFY_LISTS(name)                                                     \
    template <class T, int R, int... F>                                                  \
    SHADER_MATH_INLINE auto name(const detail::mmswz<T, R, F...>& s) {                   \
        if constexpr (detail::bvec_size_v<detail::mmswz<T, R, F...>> > 0)               \
            return ::shader_math::hlsl::name(detail::to_bvec(s));                        \
        else                                                                             \
            return ::shader_math::hlsl::name(detail::to_vec(s));                         \
    }
#else
#define SM_HLSL_CLASSIFY_LISTS(name)
#endif
#define SM_HLSL_CLASSIFY(name, impl)                                                     \
    template <int N, class T>                                                            \
    SHADER_MATH_INLINE auto name(const vector<T, N>& v) {                                \
        return detail::hmap<detail::hfloat_t<vector<T, N>>, detail::hshape_v<vector<T, N>>>( \
            [](const auto& x) { return detail::core::impl(x); }, v);                     \
    }                                                                                    \
    template <class T, int N, int... Is>                                                 \
        requires(sizeof...(Is) >= 2)                                                     \
    SHADER_MATH_INLINE auto name(const detail::swz<T, N, lang_tag, Is...>& s) {          \
        return ::shader_math::hlsl::name(detail::to_vec(s));                             \
    }                                                                                    \
    template <int N>                                                                     \
    SHADER_MATH_INLINE auto name(const detail::bvec<N, lang_tag>& b) {                   \
        return ::shader_math::hlsl::name(vector<float, N>(b));                           \
    }                                                                                    \
    template <int N, int... Is>                                                          \
    SHADER_MATH_INLINE auto name(const detail::bswzn<N, lang_tag, Is...>& b) {           \
        return ::shader_math::hlsl::name(detail::to_bvec(b));                            \
    }                                                                                    \
    SM_HLSL_CLASSIFY_LISTS(name)                                                         \
    template <class T, int R, int C>                                                     \
    SHADER_MATH_INLINE matrix<bool, R, C> name(const matrix<T, R, C>& m) {               \
        return detail::hmap<detail::hfloat_t<matrix<T, R, C>>, detail::hshape_mat(R, C)>( \
            [](const auto& x) { return detail::core::impl(x); }, m);                     \
    }                                                                                    \
    template <class A>                                                                   \
        requires detail::HlslScalar<A>                                                   \
    SHADER_MATH_INLINE bool name(A a) {                                                  \
        return detail::hmap<detail::hfloat_t<A>, detail::hshape_scalar>(                 \
            [](const auto& x) { return detail::core::impl(x); }, a);                     \
    }
SM_HLSL_CLASSIFY(isnan, isnan)
SM_HLSL_CLASSIFY(isinf, isinf)
SM_HLSL_CLASSIFY(isfinite, isfinite_impl)
SM_HLSL_CLASSIFY(isnormal, isnormal_impl)
SM_HLSL_INT_SCALARS(isnan, bool)
SM_HLSL_INT_SCALARS(isinf, bool)
SM_HLSL_INT_SCALARS(isfinite, bool)
SM_HLSL_INT_SCALARS(isnormal, bool)
// Older versions of libc++ have only a template for the floating types too
#if defined(_LIBCPP_VERSION) && _LIBCPP_VERSION < 200000
#define SM_HLSL_CLASSIFY_SCALAR(name, impl, F) \
    SHADER_MATH_INLINE bool name(F a) {        \
        return detail::hmap<detail::hfloat_t<F>, detail::hshape_scalar>( \
            [](const auto& x) { return detail::core::impl(x); }, a);     \
    }
SM_HLSL_CLASSIFY_SCALAR(isnormal, isnormal_impl, float)
SM_HLSL_CLASSIFY_SCALAR(isnormal, isnormal_impl, double)
#if _LIBCPP_VERSION < 190000
SM_HLSL_CLASSIFY_SCALAR(isfinite, isfinite_impl, float)
SM_HLSL_CLASSIFY_SCALAR(isfinite, isfinite_impl, double)
#endif
#undef SM_HLSL_CLASSIFY_SCALAR
#endif
#undef SM_HLSL_INT_SCALARS
#undef SM_HLSL_INT_SCALAR
#undef SM_HLSL_CLASSIFY
#undef SM_HLSL_CLASSIFY_LISTS

// all / any: every / some component is not zero (NaN is not)
template <class A>
    requires detail::HlslCall<A>
SHADER_MATH_INLINE bool all(const A& a) {
    if constexpr (detail::HlslMat<A>) {
        for (int r = 0; r < detail::harg<A>::rows; ++r)
            if (!::shader_math::hlsl::all(a.row_[r])) return false;
        return true;
    } else {
        return detail::core::all(detail::hmask(detail::hconv<bool, detail::hshape_v<A>>(a)));
    }
}
template <class A>
    requires detail::HlslCall<A>
SHADER_MATH_INLINE bool any(const A& a) {
    if constexpr (detail::HlslMat<A>) {
        for (int r = 0; r < detail::harg<A>::rows; ++r)
            if (::shader_math::hlsl::any(a.row_[r])) return true;
        return false;
    } else {
        return detail::core::any(detail::hmask(detail::hconv<bool, detail::hshape_v<A>>(a)));
    }
}

// ---- output arguments -----------------------------------------------------------
// An output takes the shape of the call (or is a scalar, which gets the first
// component) and any element type: the result is converted on the way out
}  // namespace hlsl
namespace detail {
template <class A, class... Outs>
concept HlslOutCall = HlslCall<A, Outs...> && (HlslOut<Outs> && ...) &&
                      ((HlslScalar<Outs> || hshape_v<Outs> == hfn_shape<A, Outs...>()) && ...);
// f(row of a, out row) returns a row of the result
template <class E, int S, class F, class A, class O>
SHADER_MATH_INLINE auto hmap_out(F f, const A& a, O& out) {
    htype_t<E, S> whole{};
    int row = 0;
    const auto part = hmap<E, S>(
        [&](const auto& x) {
            auto t = x;
            const auto r = f(x, t);
            if constexpr (S == hshape_scalar)
                whole = t[0];
            else if constexpr (S / 100 == 2)
                whole = hresult<hcols_v<S>>(t);
            else
                whole.row_[row++] = hresult<hcols_v<S>>(t);
            return r;
        },
        a);
    (void)row;
    hassign(out, whole);
    return part;
}
}  // namespace detail
namespace hlsl {
// modf(x, out ip): x - trunc(x) and trunc(x), so the fraction of an infinity is
// NaN, as in DXC's DXIL
template <class A, class O>
    requires detail::HlslOutCall<A, O>
SHADER_MATH_INLINE auto modf(const A& a, O&& ip) {
    return detail::hmap_out<detail::hfloat_t<A, O>, detail::hfn_shape<A, O>()>(
        [](const auto& x, auto& whole) {
            whole = detail::core::trunc(x);
            return x - whole;
        },
        a, ip);
}
// frexp(x, out e): the mantissa in [0.5, 1) of |x|, and the exponent; both
// float whatever the argument is. DXC's DXIL drops the sign of x
template <class A, class O>
    requires detail::HlslOutCall<A, O>
SHADER_MATH_INLINE auto frexp(const A& a, O&& e) {
    return detail::hmap_out<float, detail::hfn_shape<A, O>()>(
        [](const auto& x, auto& ex) { return detail::core::frexp_impl(x, ex); }, a, e);
}
// sincos(x, out s, out c)
template <class A, class Si, class Co>
    requires detail::HlslOutCall<A, Si, Co>
SHADER_MATH_INLINE void sincos(const A& a, Si&& s, Co&& c) {
    using E = detail::hfloat_t<A, Si, Co>;
    constexpr int shape = detail::hfn_shape<A, Si, Co>();
    if constexpr (shape == detail::hshape_scalar) {
        const E x = detail::hat<E>(a, 0);
        detail::hassign(s, detail::core::sin_scalar<E>(x));
        detail::hassign(c, detail::core::cos_scalar<E>(x));
    } else {
        detail::htype_t<E, shape> co;
        const auto si = detail::hmap_out<E, shape>(
            [](const auto& x, auto& cx) {
                auto sx = x;
                detail::core::sincos_impl(x, sx, cx);
                return sx;
            },
            a, co);
        detail::hassign(s, si);
        detail::hassign(c, co);
    }
}

// ---- geometric functions ----------------------------------------------------------
// Scalars and vectors; a scalar counts as a one-component vector
template <class... As>
    requires detail::HlslVecCallOf<2, As...>
SHADER_MATH_INLINE auto dot(const As&... as)
    SHADER_MATH_WARN_INT_CUT((SM_HLSL_CUT(As, as, hcommon_t<As...>) || ...)) {
    using E = detail::hcommon_t<As...>;
    constexpr int shape = detail::hfn_shape<As...>();
    if constexpr (detail::hcols_v<shape> == 1)
        return detail::hmap<E, detail::hshape_scalar>(
            [](const auto& x, const auto& y) { return x * y; }, as...);
    else if constexpr (detail::is_int_elem_v<E>)
        return detail::core::idot(detail::hlanes(detail::hconv<E, shape>(as))...);
    else
        return detail::core::dot(detail::hlanes(detail::hconv<E, shape>(as))...);
}
// a geometric function of detail::core on vectors, or on scalars for one component
#define SM_HLSL_GEOMETRIC(name, N, scalar_result)                                        \
    template <class... As>                                                               \
        requires detail::HlslVecCallOf<N, As...>                                         \
    SHADER_MATH_INLINE auto name(const As&... as) {                                      \
        using E = detail::hfloat_t<As...>;                                               \
        constexpr int shape = detail::hfn_shape<As...>();                                \
        constexpr int n = detail::hcols_v<shape>;                                        \
        /* a scalar is a vector of one component: normalize(s) is a float1, as DXC has it */ \
        if constexpr (n == 1 && scalar_result)                                           \
            return detail::core::name(detail::hat<E>(as, 0)...);                         \
        else if constexpr (n == 1)                                                       \
            return vector<E, 1>(detail::core::name(detail::hat<E>(as, 0)...));           \
        else if constexpr (scalar_result)                                                \
            return detail::core::name(detail::hlanes(detail::hconv<E, shape>(as))...);   \
        else                                                                             \
            return detail::hresult<n>(                                                   \
                detail::core::name(detail::hlanes(detail::hconv<E, shape>(as))...));     \
    }
SM_HLSL_GEOMETRIC(length, 1, true)
SM_HLSL_GEOMETRIC(distance, 2, true)
SM_HLSL_GEOMETRIC(normalize, 1, false)
SM_HLSL_GEOMETRIC(reflect, 2, false)
SM_HLSL_GEOMETRIC(faceforward, 3, false)
#undef SM_HLSL_GEOMETRIC
// refract(i, n, eta): eta is a scalar
template <class A, class B, class S>
    requires(detail::HlslVecCall<A, B> && detail::HlslScalar<S>)
SHADER_MATH_INLINE auto refract(const A& i, const B& n, const S& eta) {
    using E = detail::hfloat_t<A, B, S>;
    constexpr int shape = detail::hfn_shape<A, B>();
    constexpr int width = detail::hcols_v<shape>;
    if constexpr (width == 1)
        return vector<E, 1>(detail::core::refract(detail::hat<E>(i, 0), detail::hat<E>(n, 0),
                                                  detail::hat<E>(eta, 0)));
    else
        return detail::hresult<width>(detail::core::refract(
            detail::hlanes(detail::hconv<E, shape>(i)), detail::hlanes(detail::hconv<E, shape>(n)),
            detail::hat<E>(eta, 0)));
}
// cross: vectors of three components, or more, of which the first three count
template <class... As>
    requires(detail::HlslVecCallOf<2, As...> &&
             ((detail::HlslScalar<As> || detail::harg<As>::cols >= 3) && ...))
SHADER_MATH_INLINE auto cross(const As&... as) {
    using E = detail::hfloat_t<As...>;
    return detail::hresult<3>(
        detail::core::cross(detail::hlanes(detail::hconv<E, detail::hshape_vec(3)>(as))...));
}

// dst(a, b) = (1, a.y * b.y, a.z, b.w): the distance vector of the
// fixed-function lighting model, on float4s and scalars
template <class A, class B>
    requires((detail::HlslScalar<A> || (detail::HlslVec<A> && detail::harg<A>::cols == 4)) &&
             (detail::HlslScalar<B> || (detail::HlslVec<B> && detail::harg<B>::cols == 4)))
SHADER_MATH_INLINE auto dst(const A& a0, const B& b0) {
    using E = detail::hcommon_t<A, B>;
    const vector<E, 4> a = detail::hconv<E, detail::hshape_vec(4)>(a0);
    const vector<E, 4> b = detail::hconv<E, detail::hshape_vec(4)>(b0);
    return vector<E, 4>(E(1.0f), (a * b)[1], a[2], b[3]);
}
// lit(n_dot_l, n_dot_h, m) = (1, diffuse, specular, 1); specular is 0 when
// either dot product is negative
template <class S0, class S1, class S2, class T = detail::hfloat_t<S0, S1, S2>>
    requires(detail::HlslScalar<S0> && detail::HlslScalar<S1> && detail::HlslScalar<S2>)
SHADER_MATH_INLINE detail::hvec<4, T> lit(const S0& n_dot_l, const S1& n_dot_h, const S2& m) {
    const float l = detail::hat<float>(n_dot_l, 0);
    const float h = detail::hat<float>(n_dot_h, 0);
    const float diffuse = l < 0.0f ? 0.0f : l;
    const float specular = (l < 0.0f || h < 0.0f) ? 0.0f : detail::core::pow_lane(h, detail::hat<float>(m, 0));
    return detail::hvec<4, T>(detail::hvec<4, detail::lazy_t<float, S0>>(1.0f, diffuse, specular, 1.0f));
}

// ---- select -------------------------------------------------------------------------
}  // namespace hlsl
namespace detail {
// select(c, a, b): the smallest rows and columns of the three, a vector being
// one row; b decides whether that is a vector or a matrix, a scalar b by the
// rows. A vector condition takes no matrix for a, a matrix one no vector.
constexpr int hselect_shape_of(const hdim& x, const hdim& y, const hdim& z) {
    if (!hall_args(x, y, z)) return 0;
    const bool one = z.kind == hkind::scalar;
    if (x.kind != hkind::scalar && y.kind != hkind::scalar && x.kind != y.kind) return 0;
    int r = 9, c = 9;
    auto put = [&](const hdim& d) {
        if (d.kind == hkind::scalar) return;
        r = d.rows < r ? d.rows : r;
        c = d.cols < c ? d.cols : c;
    };
    put(x);
    put(y);
    put(z);
    if (r == 9 || (one && r == 1 && c == 1)) return hshape_scalar;
    if (z.kind == hkind::vec || (one && r == 1)) return hshape_vec(c);
    return hshape_mat(r, c);
}
template <class M, class A, class B>
constexpr int hselect_shape() {
    return hselect_shape_of(hdim_v<M>, hdim_v<A>, hdim_v<B>);
}
// the first S of an argument: a vector is the first row, a matrix gives a
// vector its first row
template <class E, int S, class A>
SHADER_MATH_INLINE decltype(auto) hcut(const A& a) {
    if constexpr (HlslMat<A> && S / 100 == 2 && harg<A>::cols >= 2)
        return hconv<E, S>(a.row_[0]);
    else if constexpr (HlslVec<A> && S / 100 == 3) {
        htype_t<E, S> o;
        for (int c = 0; c < hcols_v<S>; ++c) o.row_[0][c] = hat<E>(a, c);
        return o;
    } else {
        return hconv<E, S>(a);
    }
}
template <class T>
SHADER_MATH_INLINE auto hselect(const T& c, const auto& x, const auto& y) {
    return core::select_impl(hmask(c), hlanes(x), hlanes(y));
}
template <class M, class A, class B>
concept HlslSelectCall = hselect_shape<M, A, B>() != 0;
}  // namespace detail
namespace hlsl {
// select(cond, a, b) (HLSL 2021): a where cond is true (not zero), else b
template <class M, class A, class B>
    requires detail::HlslSelectCall<M, A, B>
SHADER_MATH_INLINE auto select(const M& cond, const A& a, const B& b)
    SHADER_MATH_WARN_INT_CUT(SM_HLSL_CUT(A, a, hcommon_t<A, B>))
    SHADER_MATH_WARN_INT_CUT(SM_HLSL_CUT(B, b, hcommon_t<A, B>)) {
    constexpr int S = detail::hselect_shape<M, A, B>();
    constexpr bool bools = std::is_same_v<detail::helem_t<A>, bool> && std::is_same_v<detail::helem_t<B>, bool>;
    // two plain doubles are literals (select(c, 1.0, 0.0)), which HLSL reads as floats
    constexpr bool literals = std::is_same_v<A, double> && std::is_same_v<B, double>;
    using E = std::conditional_t<bools, int, std::conditional_t<literals, float, detail::hcommon_t<A, B>>>;
    if constexpr (S == detail::hshape_scalar) {
        const E r = detail::hat<bool>(cond, 0) ? detail::hat<E>(a, 0) : detail::hat<E>(b, 0);
        return detail::hcast<std::conditional_t<bools, bool, E>>(r);
    } else {
        const detail::htype_t<bool, S> c = detail::hcut<bool, S>(cond);
        const detail::htype_t<E, S> x = detail::hcut<E, S>(a);
        const detail::htype_t<E, S> y = detail::hcut<E, S>(b);
        detail::htype_t<E, S> o;
        if constexpr (S / 100 == 2) {
            o = detail::hresult<detail::hcols_v<S>>(detail::hselect(c, x, y));
        } else {
            for (int r = 0; r < detail::hrows_v<S>; ++r)
                o.row_[r] = detail::hresult<detail::hcols_v<S>>(
                    detail::hselect(c.row_[r], x.row_[r], y.row_[r]));
        }
        if constexpr (bools)
            return detail::htype_t<bool, S>(o);
        else
            return o;
    }
}

// ---- bits ---------------------------------------------------------------------------
}  // namespace hlsl
namespace detail {
// f on each component, giving R (one-component vectors keep their kind)
template <class E, class R, class F, class A>
SHADER_MATH_INLINE auto hmap_lanes(F f, const A& a) {
    return hmap<E, hshape_v<A>>([f](const auto& x) { return map_int_lanes<R>(x, f); }, a);
}
// f on each register, as f(lvec)
template <class E, class F, class A>
SHADER_MATH_INLINE auto hmap_row(F f, const A& a) {
    return hmap<E, hshape_v<A>>(f, a);
}
// a matrix of one row as a vector, anything else as it is
template <class A>
SHADER_MATH_INLINE const auto& hrow(const A& a) {
    if constexpr (HlslMat<A> && harg<A>::rows == 1)
        return a.row_[0];
    else
        return a;
}
template <class A>
inline constexpr bool hbits32_v = is_bits32_v<helem_t<A>> || std::is_same_v<std::remove_cvref_t<A>, double>;
template <class A>
using hbits32_t = std::conditional_t<is_bits32_v<helem_t<A>>, helem_t<A>, float>;
template <class A>
inline constexpr bool hbits16_v = is_bits16_v<helem_t<A>> || std::is_same_v<std::remove_cvref_t<A>, int>;
template <class A>
using hbits16_t = std::conditional_t<is_bits16_v<helem_t<A>>, helem_t<A>, std::int16_t>;
template <class A>
concept HlslBits32Call = HlslCall<A> && hbits32_v<A>;
template <class A>
concept HlslBits16Call = HlslCall<A> && hbits16_v<A>;
}  // namespace detail
namespace hlsl {
// asint / asuint / asfloat: the same bits as another 32-bit type; asint16 /
// asuint16 / asfloat16 likewise for 16 bits. A plain int is taken for a 16-bit
// one, which C++ promotes in every operation (asfloat16(asuint16(h) >> 1))
#define SM_HLSL_BITCAST(name, U, cond, From)                                             \
    template <class A>                                                                   \
        requires cond<A>                                                                 \
    SHADER_MATH_INLINE auto name(const A& a) {                                           \
        using E = From;                                                                  \
        return detail::hmap_lanes<E, U>([](E x) { return detail::bitcast_lane<U>(x); }, a); \
    }
SM_HLSL_BITCAST(asint, int, detail::HlslBits32Call, detail::hbits32_t<A>)
SM_HLSL_BITCAST(asuint, uint, detail::HlslBits32Call, detail::hbits32_t<A>)
SM_HLSL_BITCAST(asfloat, float, detail::HlslBits32Call, detail::hbits32_t<A>)
SM_HLSL_BITCAST(asint16, int16_t, detail::HlslBits16Call, detail::hbits16_t<A>)
SM_HLSL_BITCAST(asuint16, uint16_t, detail::HlslBits16Call, detail::hbits16_t<A>)
#if defined(SHADER_MATH_HAS_HALF)
SM_HLSL_BITCAST(asfloat16, detail::half_t, detail::HlslBits16Call, detail::hbits16_t<A>)
#endif
#undef SM_HLSL_BITCAST

// asdouble(lo, hi), and asuint(d, out lo, out hi): the two halves of a double
template <class... As>
    requires detail::HlslCallOf<2, As...>
SHADER_MATH_INLINE auto asdouble(const As&... as) {
    return detail::hmap<uint, detail::hfn_shape<As...>()>(
        []<int N>(const detail::lvec<N, uint>& lo, const detail::lvec<N, uint>& hi) {
            detail::lvec<N, double> d;
            for (int i = 0; i < N; ++i)
                d[i] = detail::bitcast_lane<double>(static_cast<uint64_t>(lo[i]) |
                                                    (static_cast<uint64_t>(hi[i]) << 32));
            return d;
        },
        as...);
}
template <class A, class Lo, class Hi>
    requires detail::HlslOutCall<A, Lo, Hi>
SHADER_MATH_INLINE void asuint(const A& a, Lo&& lo, Hi&& hi) {
    constexpr int shape = detail::hfn_shape<A, Lo, Hi>();
    // Reads the halves from memory: with shifts of the 64-bit value, MSVC (19.44
    // and 19.52, /O2) gave one half for the other
    auto half = [&a](int k) {
        return detail::hmap<double, shape>(
            [k](const auto& x) {
                uint t[8];
                static_assert(sizeof t == sizeof x.q_);
                std::memcpy(t, &x.q_, sizeof t);
                return detail::lvec<std::remove_cvref_t<decltype(x)>::size_v, uint>(
                    detail::vops<uint>::set(t[k], t[2 + k], t[4 + k], t[6 + k]));
            },
            a);
    };
    const auto l = half(0);
    const auto h = half(1);
    detail::hassign(lo, l);
    detail::hassign(hi, h);
}

// countbits / firstbithigh / firstbitlow give uint and reversebits the
// argument's integer type; other arguments convert to int. firstbithigh on a
// signed integer is the highest bit that differs from the sign bit, and both
// give 0xFFFFFFFF where there is no such bit.
// (without the instructions, the registers are faster for a scalar too)
#if defined(__clang__) || defined(__POPCNT__) || !defined(SHADER_MATH_ISA_SSE2)
#  define SM_SCALAR_BITS true
#else
#  define SM_SCALAR_BITS false
#endif
#define SM_HLSL_BITFN(name, fn, R)                                                       \
    template <class A>                                                                   \
        requires detail::HlslCall<A>                                                     \
    SHADER_MATH_INLINE auto name(const A& a) {                                           \
        using E = detail::hbits_t<A>;                                                    \
        if constexpr (SM_SCALAR_BITS && detail::HlslScalar<A>)                           \
            return static_cast<R>(detail::fn{}(detail::hat<E>(a, 0)));                   \
        else                                                                             \
            return detail::hmap_lanes<E, R>(detail::fn{}, a);                            \
    }
SM_HLSL_BITFN(countbits, popcount_fn, uint)
SM_HLSL_BITFN(firstbithigh, high_fn, uint)
SM_HLSL_BITFN(firstbitlow, low_fn, uint)
SM_HLSL_BITFN(reversebits, reverse_fn, E)
#undef SM_HLSL_BITFN
#undef SM_SCALAR_BITS

// f32tof16 / f16tof32: the binary16 bits of a float in the low 16 bits of a
// uint (rounded toward zero, as D3D12 does), and back; a scalar for one
// component, a vector for a matrix of one row
template <class A>
    requires detail::HlslCall<A>
SHADER_MATH_INLINE auto f32tof16(const A& a) {
    if constexpr (!detail::HlslScalar<A> && detail::hsingle_v<A>)
        return detail::half_to_bits_toward_zero(detail::hat<float>(a, 0));
    else
        return detail::hmap_row<float>(
            []<int N>(const detail::lvec<N, float>& x) {
                return detail::lvec<N, uint>(detail::half_lanes::from_f32_toward_zero(x.q_));
            },
            detail::hrow(a));
}
template <class A>
    requires detail::HlslCall<A>
SHADER_MATH_INLINE auto f16tof32(const A& a) {
    if constexpr (!detail::HlslScalar<A> && detail::hsingle_v<A>)
        return detail::half_from_bits(detail::hat<uint>(a, 0));
    else
        return detail::hmap_row<uint>(
            []<int N>(const detail::lvec<N, uint>& x) {
                return detail::lvec<N, float>(detail::half_lanes::to_f32(x.q_));
            },
            detail::hrow(a));
}

// msad4(ref, src, accum): accum plus the sums of absolute differences between
// the bytes of ref (its zero bytes masked out) and the four bytes of src from
// byte 0, 1, 2 and 3 on
template <class A, class B, class D, class U = uint>
    requires(detail::HlslScalar<A> && (detail::HlslScalar<B> || (detail::HlslVec<B> && detail::harg<B>::cols >= 2)) &&
             (detail::HlslScalar<D> || (detail::HlslVec<D> && detail::harg<D>::cols == 4)))
SHADER_MATH_INLINE detail::hvec<4, U> msad4(const A& ref0, const B& src0, const D& accum0) {
    const uint ref = detail::hat<uint>(ref0, 0);
    const detail::hvec<2, U> src = detail::hconv<uint, detail::hshape_vec(2)>(src0);
    detail::ireg sum = detail::hvec<4, U>(detail::hconv<uint, detail::hshape_vec(4)>(accum0)).q_;
    const uint64_t bytes = src[0] | (static_cast<uint64_t>(src[1]) << 32);
    using detail::iops;
    for (int b = 0; b < 4; ++b) {
        const uint r = (ref >> (8 * b)) & 0xFFu;
        if (r == 0u) continue;
        const auto at = [&](int i) { return static_cast<int>(static_cast<uint>(bytes >> (8 * (i + b))) & 0xFFu); };
        sum = iops::add(sum, iops::abs(iops::sub(iops::set(at(0), at(1), at(2), at(3)), iops::splat(static_cast<int>(r)))));
    }
    return detail::hvec<4, U>(sum);
}

// ---- packed bytes and small dot products ------------------------------------------------
// four 8-bit integers in a uint, the first in the low byte
using uint8_t4_packed = uint;
using int8_t4_packed = uint;

// (These functions are templates on their element types so that a program
// that does not call them does not pay for the vectors they use.)

// pack_u8 / pack_s8 keep the low 8 bits of each component; the clamp ones
// limit it to 0..255 / -128..127 first
template <class A>
    requires(detail::HlslVec<A> && detail::harg<A>::cols == 4)
SHADER_MATH_INLINE uint8_t4_packed pack_u8(const A& a) {
    const auto v = detail::hconv<int, detail::hshape_vec(4)>(a);
    uint r = 0;
    for (int i = 0; i < 4; ++i) r |= (static_cast<uint>(v[i]) & 0xFFu) << (8 * i);
    return r;
}
template <class A>
    requires(detail::HlslVec<A> && detail::harg<A>::cols == 4)
SHADER_MATH_INLINE int8_t4_packed pack_s8(const A& a) {
    return ::shader_math::hlsl::pack_u8(a);
}
template <class A>
    requires(detail::HlslVec<A> && detail::harg<A>::cols == 4)
SHADER_MATH_INLINE uint8_t4_packed pack_clamp_u8(const A& a) {
    return ::shader_math::hlsl::pack_u8(
        ::shader_math::hlsl::clamp(detail::hconv<int, detail::hshape_vec(4)>(a), 0, 255));
}
template <class A>
    requires(detail::HlslVec<A> && detail::harg<A>::cols == 4)
SHADER_MATH_INLINE int8_t4_packed pack_clamp_s8(const A& a) {
    return ::shader_math::hlsl::pack_u8(
        ::shader_math::hlsl::clamp(detail::hconv<int, detail::hshape_vec(4)>(a), -128, 127));
}
template <class U = uint>
SHADER_MATH_INLINE detail::hvec<4, U> unpack_u8u32(uint8_t4_packed p) {
    return detail::hvec<4, U>(p & 0xFFu, (p >> 8) & 0xFFu, (p >> 16) & 0xFFu, p >> 24);
}
template <class I = int>
SHADER_MATH_INLINE detail::hvec<4, I> unpack_s8s32(int8_t4_packed p) {
    using U = std::make_unsigned_t<I>;
    return detail::hvec<4, I>(detail::hvec<4, U>(p << 24, p << 16, p << 8, p)) >> 24;
}
template <class U = uint16_t>
SHADER_MATH_INLINE detail::hvec<4, U> unpack_u8u16(uint8_t4_packed p) {
    using E = std::conditional_t<sizeof(U) == 2, uint, U>;
    return detail::hvec<4, U>(::shader_math::hlsl::unpack_u8u32<E>(p));
}
template <class I = int16_t>
SHADER_MATH_INLINE detail::hvec<4, I> unpack_s8s16(int8_t4_packed p) {
    using E = std::conditional_t<sizeof(I) == 2, int, I>;
    return detail::hvec<4, I>(::shader_math::hlsl::unpack_s8s32<E>(p));
}
// dot4add_*(a, b, acc): acc plus the dot product of the packed bytes
template <class U = uint>
SHADER_MATH_INLINE U dot4add_u8packed(uint a, uint b, uint acc) {
    return acc + ::shader_math::hlsl::dot(::shader_math::hlsl::unpack_u8u32<U>(a),
                                          ::shader_math::hlsl::unpack_u8u32<U>(b));
}
template <class I = int>
SHADER_MATH_INLINE I dot4add_i8packed(uint a, uint b, int acc) {
    // (added as uints: the sum wraps)
    return static_cast<I>(static_cast<uint>(acc) +
                          static_cast<uint>(::shader_math::hlsl::dot(
                              ::shader_math::hlsl::unpack_s8s32<I>(a),
                              ::shader_math::hlsl::unpack_s8s32<I>(b))));
}
#if defined(SHADER_MATH_HAS_HALF)
// dot2add(a, b, acc): the products are halves, their sum with acc is a float
template <class S, class T = half>
    requires detail::CvtScalar<S, float>
SHADER_MATH_INLINE float dot2add(const half2& a, const half2& b, const S& acc) {
    const detail::hvec<2, T> p = detail::hvec<2, T>(a) * detail::hvec<2, T>(b);
    return static_cast<float>(p[0]) + static_cast<float>(p[1]) + static_cast<float>(acc);
}
#endif
// AddUint64(a, b): 64-bit sums of the uint pairs (low, high)
template <class A, class B>
    requires(detail::HlslVec<A> && detail::HlslVec<B> &&
             std::is_same_v<detail::helem_t<A>, uint> && std::is_same_v<detail::helem_t<B>, uint> &&
             detail::harg<A>::cols == detail::harg<B>::cols &&
             (detail::harg<A>::cols == 2 || detail::harg<A>::cols == 4))
SHADER_MATH_INLINE auto AddUint64(const A& a0, const B& b0) {
    const auto a = detail::to_vec(a0);
    const auto b = detail::to_vec(b0);
    auto r = a;
    for (int i = 0; i < detail::harg<A>::cols; i += 2) {
        const uint low = a[i] + b[i];
        const uint carry = low < a[i] ? 1u : 0u;
        r[i] = low;
        r[i + 1] = a[i + 1] + b[i + 1] + carry;
    }
    return r;
}
// D3DCOLORtoUBYTE4(c): c.zyxw scaled to 0..255 as ints
template <class I = int>
SHADER_MATH_INLINE detail::hvec<4, I> D3DCOLORtoUBYTE4(const detail::hvec<4, detail::lazy_t<float, I>>& c) {
    using T = std::conditional_t<sizeof(I) == 4, float, I>;
    return detail::hvec<4, I>(detail::hvec<4, T>(c[2], c[1], c[0], c[3]) * 255.001953f);
}

// ---- mul ------------------------------------------------------------------------------
// The linear algebra product. Operands whose inner dimensions differ are cut
// to the smaller one, as DXC does (with a warning): mul(v4, m33) uses v4.xyz.
}  // namespace hlsl
namespace detail {
// row vector x matrix, on registers
template <int K, int N, class T>
SHADER_MATH_INLINE hvec<N, T> mul_row(const hvec<K, T>& v, const hvec<N, T>* m) {
    if constexpr (K == 1) {
        return hresult<N>(hlanes(m[0]) * v.comp_[0]);
    } else if constexpr (N == 1) {
        hvec<K, T> column;
        for (int k = 0; k < K; ++k) column[k] = m[k][0];
        return hvec<1, T>(hlsl::dot(v, column));
    } else {
        return hvec<N, T>(mad_accum<K>(v.q_, m));
    }
}
}  // namespace detail
namespace hlsl {
template <class A, class B>
    requires(detail::HlslArg<A> && detail::HlslArg<B>)
SHADER_MATH_INLINE auto mul(const A& a, const B& b)
    SHADER_MATH_WARN_INT_CUT(SM_HLSL_CUT(A, a, hcommon_t<A, B>))
    SHADER_MATH_WARN_INT_CUT(SM_HLSL_CUT(B, b, hcommon_t<A, B>)) {
    using X = detail::harg<A>;
    using Y = detail::harg<B>;
    using E = detail::hcommon_t<A, B>;
    if constexpr (detail::HlslScalar<A> || detail::HlslScalar<B>) {
        constexpr int shape = detail::HlslScalar<A> ? detail::hshape_v<B> : detail::hshape_v<A>;
        return detail::hmap<E, shape>([](const auto& x, const auto& y) { return x * y; }, a, b);
    } else if constexpr (detail::HlslVec<A> && detail::HlslVec<B>) {
        return ::shader_math::hlsl::dot(a, b);
    } else if constexpr (detail::HlslVec<A>) {
        // (references here and below: MSVC keeps copies of the operands in memory)
        constexpr int K = X::cols < Y::rows ? X::cols : Y::rows;
        const vector<E, K>& v = detail::hconv<E, detail::hshape_vec(K)>(a);
        const matrix<E, K, Y::cols>& m = detail::hconv<E, detail::hshape_mat(K, Y::cols)>(b);
        return detail::mul_row<K, Y::cols>(v, m.row_);
    } else if constexpr (detail::HlslVec<B>) {
        constexpr int K = X::cols < Y::cols ? X::cols : Y::cols;
        const matrix<E, X::rows, K>& m = detail::hconv<E, detail::hshape_mat(X::rows, K)>(a);
        const vector<E, K>& v = detail::hconv<E, detail::hshape_vec(K)>(b);
        if constexpr (X::rows >= 2 && K >= 2 && !std::is_same_v<E, bool>) {
            return vector<E, X::rows>(detail::dot_regs<K, X::rows>(m.row_, v));
        } else {
            vector<E, X::rows> o;
            for (int r = 0; r < X::rows; ++r) o[r] = ::shader_math::hlsl::dot(m.row_[r], v);
            return o;
        }
    } else {
        constexpr int K = X::cols < Y::rows ? X::cols : Y::rows;
        const matrix<E, X::rows, K>& l = detail::hconv<E, detail::hshape_mat(X::rows, K)>(a);
        const matrix<E, K, Y::cols>& m = detail::hconv<E, detail::hshape_mat(K, Y::cols)>(b);
        matrix<E, X::rows, Y::cols> o;
#if defined(SHADER_MATH_HAS_AVX_2ROW)
        // the shared YMM kernel (AVX1 + FMA3), bit-identical to the 128-bit path
        if constexpr (std::is_same_v<E, float> && X::rows == 4 && K == 4 && Y::cols == 4)
            detail::avx2row::mul4x4(l.row_, m.row_, o.row_);
        else
#endif
        if constexpr (K > 1 && Y::cols > 1 && detail::converts_first_v<E>)
            detail::half_mad_rows<K, X::rows>(l.row_, m.row_, o.row_);
        else
            detail::each_row<X::rows>([&](int r) { o.row_[r] = detail::mul_row<K, Y::cols>(l.row_[r], m.row_); });
        return o;
    }
}

// ---- transpose / determinant ------------------------------------------------------------
template <class A>
    requires(detail::HlslMat<A> || detail::HlslScalar<A>)
SHADER_MATH_INLINE auto transpose(const A& a) {
    constexpr int R = detail::harg<A>::rows, C = detail::harg<A>::cols;
    using T = detail::helem_t<A>;
    matrix<T, C, R> o;
    if constexpr (detail::HlslScalar<A>)
        o.row_[0][0] = detail::hat<T>(a, 0);
    else if constexpr (std::is_same_v<T, bool>)
        for (int r = 0; r < R; ++r)
            for (int c = 0; c < C; ++c) o.row_[c][r] = static_cast<bool>(a.row_[r][c]);
    else
        detail::transpose_regs<R, C>(a.row_, o.row_);
    return o;
}
// (a matrix that is not square is cut)
template <class A>
    requires(detail::HlslMat<A> || detail::HlslScalar<A>)
SHADER_MATH_INLINE auto determinant(const A& a) {
    using E = detail::hfloat_t<A>;
    constexpr int R = detail::harg<A>::rows, C = detail::harg<A>::cols;
    constexpr int N = R < C ? R : C;
    if constexpr (N == 1) {
        return detail::hat<E>(a, 0);
    } else {
        const matrix<E, N, N> m = detail::hconv<E, detail::hshape_mat(N, N)>(a);
        return detail::det_regs<N>(m.row_);
    }
}
#undef SM_HLSL_FN1
#undef SM_HLSL_LIBM_FN1
#undef SM_HLSL_LIBM_FN2
#undef SM_HLSL_FN2
#undef SM_HLSL_FN3
#undef SM_HLSL_CUT

// and(a, b) and or(a, b), which are operators in C++. With -fno-operator-names (gcc, clang)
// they are ordinary names; the preprocessor cannot see that flag, so it takes
// the macro as well.
#if defined(SHADER_MATH_NO_OPERATOR_NAMES)
#define SM_HLSL_LOGIC(name, fn)                                                                    \
    template <class A, class B>                                                                    \
        requires(detail::HlslArg<A> && detail::HlslArg<B> && detail::hop_shape<A, B>() != 0)       \
    SHADER_MATH_INLINE auto name(const A& a, const B& b) {                                         \
        using E = detail::hop_elem_t<A, B>;                                                        \
        return detail::hmap<E, detail::hop_shape<A, B>()>(                                         \
            [](const auto& x, const auto& y) {                                                     \
                const auto zero = detail::vops<E>::zero();                                         \
                return detail::bvec<std::remove_cvref_t<decltype(x)>::size_v, detail::lane_tag>(    \
                    detail::vops<float>::fn(detail::vops<E>::cmp_ne(x.q_, zero),                   \
                                            detail::vops<E>::cmp_ne(y.q_, zero)));                 \
            },                                                                                     \
            a, b);                                                                                 \
    }
SM_HLSL_LOGIC(and, m_and)
SM_HLSL_LOGIC(or, m_or)
#undef SM_HLSL_LOGIC
#endif

}  // namespace hlsl

// ---- extensions: in neither language ----------------------------------------
// Only reachable qualified (shader_math::ext::inverse(m)), so shader code that
// uses them does not compile by accident.
namespace ext {

// ext::identity<float4x4>(): ones on the diagonal (HLSL has no function for it;
// GLSL has mat4(1.0)).
template <class M>
    requires(detail::harg_traits<M>::kind == detail::hkind::mat)
SHADER_MATH_INLINE M identity() {
    using T = typename detail::harg_traits<M>::elem;
    constexpr int rows = detail::harg_traits<M>::rows, cols = detail::harg_traits<M>::cols;
    M m;
    for (int i = 0; i < (rows < cols ? rows : cols); ++i) m.row_[i][i] = T(1.0f);
    return m;
}

// Inverse of an hlsl matrix (HLSL has no inverse; glsl::inverse is GLSL's
// own). Singular input yields inf/NaN components (no exceptions), matching
// shader-style arithmetic. True fp16 inputs underflow/overflow much sooner
// than float; keep half matrices well conditioned.
template <int R, int C, class T>
    requires(!std::is_same_v<T, bool> && !detail::is_int_elem_v<T>)
SHADER_MATH_INLINE hlsl::matrix<T, R, C> inverse(const hlsl::matrix<T, R, C>& m) {
    static_assert(R == C, "shader-math: inverse requires a square matrix");
    hlsl::matrix<T, R, C> o;
    detail::inv_regs<R>(m.row_, o.row_);
    return o;
}

}  // namespace ext
}  // namespace shader_math
