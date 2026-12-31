// float3(a, b, c) as float3{a, b, c}: C++ evaluates what is in braces from left
// to right, as shaders do, and g++ and MSVC take what is in parentheses from
// right to left: float3(rand(s), rand(s), rand(s)). Included by
// hlsl_syntax_begin.hpp and syntax_end.hpp.
#if !defined(SHADER_MATH_SYNTAX_CONSTRUCTORS)
#define SHADER_MATH_SYNTAX_CONSTRUCTORS
#pragma push_macro("float2")
#undef float2
#define float2(...) float2{__VA_ARGS__}
#pragma push_macro("float3")
#undef float3
#define float3(...) float3{__VA_ARGS__}
#pragma push_macro("float4")
#undef float4
#define float4(...) float4{__VA_ARGS__}
#pragma push_macro("half2")
#undef half2
#define half2(...) half2{__VA_ARGS__}
#pragma push_macro("half3")
#undef half3
#define half3(...) half3{__VA_ARGS__}
#pragma push_macro("half4")
#undef half4
#define half4(...) half4{__VA_ARGS__}
#pragma push_macro("double2")
#undef double2
#define double2(...) double2{__VA_ARGS__}
#pragma push_macro("double3")
#undef double3
#define double3(...) double3{__VA_ARGS__}
#pragma push_macro("double4")
#undef double4
#define double4(...) double4{__VA_ARGS__}
#pragma push_macro("int2")
#undef int2
#define int2(...) int2{__VA_ARGS__}
#pragma push_macro("int3")
#undef int3
#define int3(...) int3{__VA_ARGS__}
#pragma push_macro("int4")
#undef int4
#define int4(...) int4{__VA_ARGS__}
#pragma push_macro("uint2")
#undef uint2
#define uint2(...) uint2{__VA_ARGS__}
#pragma push_macro("uint3")
#undef uint3
#define uint3(...) uint3{__VA_ARGS__}
#pragma push_macro("uint4")
#undef uint4
#define uint4(...) uint4{__VA_ARGS__}
#pragma push_macro("bool2")
#undef bool2
#define bool2(...) bool2{__VA_ARGS__}
#pragma push_macro("bool3")
#undef bool3
#define bool3(...) bool3{__VA_ARGS__}
#pragma push_macro("bool4")
#undef bool4
#define bool4(...) bool4{__VA_ARGS__}
#pragma push_macro("int16_t2")
#undef int16_t2
#define int16_t2(...) int16_t2{__VA_ARGS__}
#pragma push_macro("int16_t3")
#undef int16_t3
#define int16_t3(...) int16_t3{__VA_ARGS__}
#pragma push_macro("int16_t4")
#undef int16_t4
#define int16_t4(...) int16_t4{__VA_ARGS__}
#pragma push_macro("uint16_t2")
#undef uint16_t2
#define uint16_t2(...) uint16_t2{__VA_ARGS__}
#pragma push_macro("uint16_t3")
#undef uint16_t3
#define uint16_t3(...) uint16_t3{__VA_ARGS__}
#pragma push_macro("uint16_t4")
#undef uint16_t4
#define uint16_t4(...) uint16_t4{__VA_ARGS__}
#pragma push_macro("int32_t2")
#undef int32_t2
#define int32_t2(...) int32_t2{__VA_ARGS__}
#pragma push_macro("int32_t3")
#undef int32_t3
#define int32_t3(...) int32_t3{__VA_ARGS__}
#pragma push_macro("int32_t4")
#undef int32_t4
#define int32_t4(...) int32_t4{__VA_ARGS__}
#pragma push_macro("uint32_t2")
#undef uint32_t2
#define uint32_t2(...) uint32_t2{__VA_ARGS__}
#pragma push_macro("uint32_t3")
#undef uint32_t3
#define uint32_t3(...) uint32_t3{__VA_ARGS__}
#pragma push_macro("uint32_t4")
#undef uint32_t4
#define uint32_t4(...) uint32_t4{__VA_ARGS__}
#pragma push_macro("int64_t2")
#undef int64_t2
#define int64_t2(...) int64_t2{__VA_ARGS__}
#pragma push_macro("int64_t3")
#undef int64_t3
#define int64_t3(...) int64_t3{__VA_ARGS__}
#pragma push_macro("int64_t4")
#undef int64_t4
#define int64_t4(...) int64_t4{__VA_ARGS__}
#pragma push_macro("uint64_t2")
#undef uint64_t2
#define uint64_t2(...) uint64_t2{__VA_ARGS__}
#pragma push_macro("uint64_t3")
#undef uint64_t3
#define uint64_t3(...) uint64_t3{__VA_ARGS__}
#pragma push_macro("uint64_t4")
#undef uint64_t4
#define uint64_t4(...) uint64_t4{__VA_ARGS__}
#pragma push_macro("float16_t2")
#undef float16_t2
#define float16_t2(...) float16_t2{__VA_ARGS__}
#pragma push_macro("float16_t3")
#undef float16_t3
#define float16_t3(...) float16_t3{__VA_ARGS__}
#pragma push_macro("float16_t4")
#undef float16_t4
#define float16_t4(...) float16_t4{__VA_ARGS__}
#pragma push_macro("float32_t2")
#undef float32_t2
#define float32_t2(...) float32_t2{__VA_ARGS__}
#pragma push_macro("float32_t3")
#undef float32_t3
#define float32_t3(...) float32_t3{__VA_ARGS__}
#pragma push_macro("float32_t4")
#undef float32_t4
#define float32_t4(...) float32_t4{__VA_ARGS__}
#pragma push_macro("float64_t2")
#undef float64_t2
#define float64_t2(...) float64_t2{__VA_ARGS__}
#pragma push_macro("float64_t3")
#undef float64_t3
#define float64_t3(...) float64_t3{__VA_ARGS__}
#pragma push_macro("float64_t4")
#undef float64_t4
#define float64_t4(...) float64_t4{__VA_ARGS__}
#pragma push_macro("min16float2")
#undef min16float2
#define min16float2(...) min16float2{__VA_ARGS__}
#pragma push_macro("min16float3")
#undef min16float3
#define min16float3(...) min16float3{__VA_ARGS__}
#pragma push_macro("min16float4")
#undef min16float4
#define min16float4(...) min16float4{__VA_ARGS__}
#pragma push_macro("min10float2")
#undef min10float2
#define min10float2(...) min10float2{__VA_ARGS__}
#pragma push_macro("min10float3")
#undef min10float3
#define min10float3(...) min10float3{__VA_ARGS__}
#pragma push_macro("min10float4")
#undef min10float4
#define min10float4(...) min10float4{__VA_ARGS__}
#pragma push_macro("min16int2")
#undef min16int2
#define min16int2(...) min16int2{__VA_ARGS__}
#pragma push_macro("min16int3")
#undef min16int3
#define min16int3(...) min16int3{__VA_ARGS__}
#pragma push_macro("min16int4")
#undef min16int4
#define min16int4(...) min16int4{__VA_ARGS__}
#pragma push_macro("min12int2")
#undef min12int2
#define min12int2(...) min12int2{__VA_ARGS__}
#pragma push_macro("min12int3")
#undef min12int3
#define min12int3(...) min12int3{__VA_ARGS__}
#pragma push_macro("min12int4")
#undef min12int4
#define min12int4(...) min12int4{__VA_ARGS__}
#pragma push_macro("min16uint2")
#undef min16uint2
#define min16uint2(...) min16uint2{__VA_ARGS__}
#pragma push_macro("min16uint3")
#undef min16uint3
#define min16uint3(...) min16uint3{__VA_ARGS__}
#pragma push_macro("min16uint4")
#undef min16uint4
#define min16uint4(...) min16uint4{__VA_ARGS__}
#pragma push_macro("dword2")
#undef dword2
#define dword2(...) dword2{__VA_ARGS__}
#pragma push_macro("dword3")
#undef dword3
#define dword3(...) dword3{__VA_ARGS__}
#pragma push_macro("dword4")
#undef dword4
#define dword4(...) dword4{__VA_ARGS__}
#pragma push_macro("float1x2")
#undef float1x2
#define float1x2(...) float1x2{__VA_ARGS__}
#pragma push_macro("float1x3")
#undef float1x3
#define float1x3(...) float1x3{__VA_ARGS__}
#pragma push_macro("float1x4")
#undef float1x4
#define float1x4(...) float1x4{__VA_ARGS__}
#pragma push_macro("float2x1")
#undef float2x1
#define float2x1(...) float2x1{__VA_ARGS__}
#pragma push_macro("float2x2")
#undef float2x2
#define float2x2(...) float2x2{__VA_ARGS__}
#pragma push_macro("float2x3")
#undef float2x3
#define float2x3(...) float2x3{__VA_ARGS__}
#pragma push_macro("float2x4")
#undef float2x4
#define float2x4(...) float2x4{__VA_ARGS__}
#pragma push_macro("float3x1")
#undef float3x1
#define float3x1(...) float3x1{__VA_ARGS__}
#pragma push_macro("float3x2")
#undef float3x2
#define float3x2(...) float3x2{__VA_ARGS__}
#pragma push_macro("float3x3")
#undef float3x3
#define float3x3(...) float3x3{__VA_ARGS__}
#pragma push_macro("float3x4")
#undef float3x4
#define float3x4(...) float3x4{__VA_ARGS__}
#pragma push_macro("float4x1")
#undef float4x1
#define float4x1(...) float4x1{__VA_ARGS__}
#pragma push_macro("float4x2")
#undef float4x2
#define float4x2(...) float4x2{__VA_ARGS__}
#pragma push_macro("float4x3")
#undef float4x3
#define float4x3(...) float4x3{__VA_ARGS__}
#pragma push_macro("float4x4")
#undef float4x4
#define float4x4(...) float4x4{__VA_ARGS__}
#pragma push_macro("half1x2")
#undef half1x2
#define half1x2(...) half1x2{__VA_ARGS__}
#pragma push_macro("half1x3")
#undef half1x3
#define half1x3(...) half1x3{__VA_ARGS__}
#pragma push_macro("half1x4")
#undef half1x4
#define half1x4(...) half1x4{__VA_ARGS__}
#pragma push_macro("half2x1")
#undef half2x1
#define half2x1(...) half2x1{__VA_ARGS__}
#pragma push_macro("half2x2")
#undef half2x2
#define half2x2(...) half2x2{__VA_ARGS__}
#pragma push_macro("half2x3")
#undef half2x3
#define half2x3(...) half2x3{__VA_ARGS__}
#pragma push_macro("half2x4")
#undef half2x4
#define half2x4(...) half2x4{__VA_ARGS__}
#pragma push_macro("half3x1")
#undef half3x1
#define half3x1(...) half3x1{__VA_ARGS__}
#pragma push_macro("half3x2")
#undef half3x2
#define half3x2(...) half3x2{__VA_ARGS__}
#pragma push_macro("half3x3")
#undef half3x3
#define half3x3(...) half3x3{__VA_ARGS__}
#pragma push_macro("half3x4")
#undef half3x4
#define half3x4(...) half3x4{__VA_ARGS__}
#pragma push_macro("half4x1")
#undef half4x1
#define half4x1(...) half4x1{__VA_ARGS__}
#pragma push_macro("half4x2")
#undef half4x2
#define half4x2(...) half4x2{__VA_ARGS__}
#pragma push_macro("half4x3")
#undef half4x3
#define half4x3(...) half4x3{__VA_ARGS__}
#pragma push_macro("half4x4")
#undef half4x4
#define half4x4(...) half4x4{__VA_ARGS__}
#pragma push_macro("double1x2")
#undef double1x2
#define double1x2(...) double1x2{__VA_ARGS__}
#pragma push_macro("double1x3")
#undef double1x3
#define double1x3(...) double1x3{__VA_ARGS__}
#pragma push_macro("double1x4")
#undef double1x4
#define double1x4(...) double1x4{__VA_ARGS__}
#pragma push_macro("double2x1")
#undef double2x1
#define double2x1(...) double2x1{__VA_ARGS__}
#pragma push_macro("double2x2")
#undef double2x2
#define double2x2(...) double2x2{__VA_ARGS__}
#pragma push_macro("double2x3")
#undef double2x3
#define double2x3(...) double2x3{__VA_ARGS__}
#pragma push_macro("double2x4")
#undef double2x4
#define double2x4(...) double2x4{__VA_ARGS__}
#pragma push_macro("double3x1")
#undef double3x1
#define double3x1(...) double3x1{__VA_ARGS__}
#pragma push_macro("double3x2")
#undef double3x2
#define double3x2(...) double3x2{__VA_ARGS__}
#pragma push_macro("double3x3")
#undef double3x3
#define double3x3(...) double3x3{__VA_ARGS__}
#pragma push_macro("double3x4")
#undef double3x4
#define double3x4(...) double3x4{__VA_ARGS__}
#pragma push_macro("double4x1")
#undef double4x1
#define double4x1(...) double4x1{__VA_ARGS__}
#pragma push_macro("double4x2")
#undef double4x2
#define double4x2(...) double4x2{__VA_ARGS__}
#pragma push_macro("double4x3")
#undef double4x3
#define double4x3(...) double4x3{__VA_ARGS__}
#pragma push_macro("double4x4")
#undef double4x4
#define double4x4(...) double4x4{__VA_ARGS__}
#pragma push_macro("int1x2")
#undef int1x2
#define int1x2(...) int1x2{__VA_ARGS__}
#pragma push_macro("int1x3")
#undef int1x3
#define int1x3(...) int1x3{__VA_ARGS__}
#pragma push_macro("int1x4")
#undef int1x4
#define int1x4(...) int1x4{__VA_ARGS__}
#pragma push_macro("int2x1")
#undef int2x1
#define int2x1(...) int2x1{__VA_ARGS__}
#pragma push_macro("int2x2")
#undef int2x2
#define int2x2(...) int2x2{__VA_ARGS__}
#pragma push_macro("int2x3")
#undef int2x3
#define int2x3(...) int2x3{__VA_ARGS__}
#pragma push_macro("int2x4")
#undef int2x4
#define int2x4(...) int2x4{__VA_ARGS__}
#pragma push_macro("int3x1")
#undef int3x1
#define int3x1(...) int3x1{__VA_ARGS__}
#pragma push_macro("int3x2")
#undef int3x2
#define int3x2(...) int3x2{__VA_ARGS__}
#pragma push_macro("int3x3")
#undef int3x3
#define int3x3(...) int3x3{__VA_ARGS__}
#pragma push_macro("int3x4")
#undef int3x4
#define int3x4(...) int3x4{__VA_ARGS__}
#pragma push_macro("int4x1")
#undef int4x1
#define int4x1(...) int4x1{__VA_ARGS__}
#pragma push_macro("int4x2")
#undef int4x2
#define int4x2(...) int4x2{__VA_ARGS__}
#pragma push_macro("int4x3")
#undef int4x3
#define int4x3(...) int4x3{__VA_ARGS__}
#pragma push_macro("int4x4")
#undef int4x4
#define int4x4(...) int4x4{__VA_ARGS__}
#pragma push_macro("uint1x2")
#undef uint1x2
#define uint1x2(...) uint1x2{__VA_ARGS__}
#pragma push_macro("uint1x3")
#undef uint1x3
#define uint1x3(...) uint1x3{__VA_ARGS__}
#pragma push_macro("uint1x4")
#undef uint1x4
#define uint1x4(...) uint1x4{__VA_ARGS__}
#pragma push_macro("uint2x1")
#undef uint2x1
#define uint2x1(...) uint2x1{__VA_ARGS__}
#pragma push_macro("uint2x2")
#undef uint2x2
#define uint2x2(...) uint2x2{__VA_ARGS__}
#pragma push_macro("uint2x3")
#undef uint2x3
#define uint2x3(...) uint2x3{__VA_ARGS__}
#pragma push_macro("uint2x4")
#undef uint2x4
#define uint2x4(...) uint2x4{__VA_ARGS__}
#pragma push_macro("uint3x1")
#undef uint3x1
#define uint3x1(...) uint3x1{__VA_ARGS__}
#pragma push_macro("uint3x2")
#undef uint3x2
#define uint3x2(...) uint3x2{__VA_ARGS__}
#pragma push_macro("uint3x3")
#undef uint3x3
#define uint3x3(...) uint3x3{__VA_ARGS__}
#pragma push_macro("uint3x4")
#undef uint3x4
#define uint3x4(...) uint3x4{__VA_ARGS__}
#pragma push_macro("uint4x1")
#undef uint4x1
#define uint4x1(...) uint4x1{__VA_ARGS__}
#pragma push_macro("uint4x2")
#undef uint4x2
#define uint4x2(...) uint4x2{__VA_ARGS__}
#pragma push_macro("uint4x3")
#undef uint4x3
#define uint4x3(...) uint4x3{__VA_ARGS__}
#pragma push_macro("uint4x4")
#undef uint4x4
#define uint4x4(...) uint4x4{__VA_ARGS__}
#pragma push_macro("bool1x2")
#undef bool1x2
#define bool1x2(...) bool1x2{__VA_ARGS__}
#pragma push_macro("bool1x3")
#undef bool1x3
#define bool1x3(...) bool1x3{__VA_ARGS__}
#pragma push_macro("bool1x4")
#undef bool1x4
#define bool1x4(...) bool1x4{__VA_ARGS__}
#pragma push_macro("bool2x1")
#undef bool2x1
#define bool2x1(...) bool2x1{__VA_ARGS__}
#pragma push_macro("bool2x2")
#undef bool2x2
#define bool2x2(...) bool2x2{__VA_ARGS__}
#pragma push_macro("bool2x3")
#undef bool2x3
#define bool2x3(...) bool2x3{__VA_ARGS__}
#pragma push_macro("bool2x4")
#undef bool2x4
#define bool2x4(...) bool2x4{__VA_ARGS__}
#pragma push_macro("bool3x1")
#undef bool3x1
#define bool3x1(...) bool3x1{__VA_ARGS__}
#pragma push_macro("bool3x2")
#undef bool3x2
#define bool3x2(...) bool3x2{__VA_ARGS__}
#pragma push_macro("bool3x3")
#undef bool3x3
#define bool3x3(...) bool3x3{__VA_ARGS__}
#pragma push_macro("bool3x4")
#undef bool3x4
#define bool3x4(...) bool3x4{__VA_ARGS__}
#pragma push_macro("bool4x1")
#undef bool4x1
#define bool4x1(...) bool4x1{__VA_ARGS__}
#pragma push_macro("bool4x2")
#undef bool4x2
#define bool4x2(...) bool4x2{__VA_ARGS__}
#pragma push_macro("bool4x3")
#undef bool4x3
#define bool4x3(...) bool4x3{__VA_ARGS__}
#pragma push_macro("bool4x4")
#undef bool4x4
#define bool4x4(...) bool4x4{__VA_ARGS__}
#else
#undef SHADER_MATH_SYNTAX_CONSTRUCTORS
#undef float2
#pragma pop_macro("float2")
#undef float3
#pragma pop_macro("float3")
#undef float4
#pragma pop_macro("float4")
#undef half2
#pragma pop_macro("half2")
#undef half3
#pragma pop_macro("half3")
#undef half4
#pragma pop_macro("half4")
#undef double2
#pragma pop_macro("double2")
#undef double3
#pragma pop_macro("double3")
#undef double4
#pragma pop_macro("double4")
#undef int2
#pragma pop_macro("int2")
#undef int3
#pragma pop_macro("int3")
#undef int4
#pragma pop_macro("int4")
#undef uint2
#pragma pop_macro("uint2")
#undef uint3
#pragma pop_macro("uint3")
#undef uint4
#pragma pop_macro("uint4")
#undef bool2
#pragma pop_macro("bool2")
#undef bool3
#pragma pop_macro("bool3")
#undef bool4
#pragma pop_macro("bool4")
#undef int16_t2
#pragma pop_macro("int16_t2")
#undef int16_t3
#pragma pop_macro("int16_t3")
#undef int16_t4
#pragma pop_macro("int16_t4")
#undef uint16_t2
#pragma pop_macro("uint16_t2")
#undef uint16_t3
#pragma pop_macro("uint16_t3")
#undef uint16_t4
#pragma pop_macro("uint16_t4")
#undef int32_t2
#pragma pop_macro("int32_t2")
#undef int32_t3
#pragma pop_macro("int32_t3")
#undef int32_t4
#pragma pop_macro("int32_t4")
#undef uint32_t2
#pragma pop_macro("uint32_t2")
#undef uint32_t3
#pragma pop_macro("uint32_t3")
#undef uint32_t4
#pragma pop_macro("uint32_t4")
#undef int64_t2
#pragma pop_macro("int64_t2")
#undef int64_t3
#pragma pop_macro("int64_t3")
#undef int64_t4
#pragma pop_macro("int64_t4")
#undef uint64_t2
#pragma pop_macro("uint64_t2")
#undef uint64_t3
#pragma pop_macro("uint64_t3")
#undef uint64_t4
#pragma pop_macro("uint64_t4")
#undef float16_t2
#pragma pop_macro("float16_t2")
#undef float16_t3
#pragma pop_macro("float16_t3")
#undef float16_t4
#pragma pop_macro("float16_t4")
#undef float32_t2
#pragma pop_macro("float32_t2")
#undef float32_t3
#pragma pop_macro("float32_t3")
#undef float32_t4
#pragma pop_macro("float32_t4")
#undef float64_t2
#pragma pop_macro("float64_t2")
#undef float64_t3
#pragma pop_macro("float64_t3")
#undef float64_t4
#pragma pop_macro("float64_t4")
#undef min16float2
#pragma pop_macro("min16float2")
#undef min16float3
#pragma pop_macro("min16float3")
#undef min16float4
#pragma pop_macro("min16float4")
#undef min10float2
#pragma pop_macro("min10float2")
#undef min10float3
#pragma pop_macro("min10float3")
#undef min10float4
#pragma pop_macro("min10float4")
#undef min16int2
#pragma pop_macro("min16int2")
#undef min16int3
#pragma pop_macro("min16int3")
#undef min16int4
#pragma pop_macro("min16int4")
#undef min12int2
#pragma pop_macro("min12int2")
#undef min12int3
#pragma pop_macro("min12int3")
#undef min12int4
#pragma pop_macro("min12int4")
#undef min16uint2
#pragma pop_macro("min16uint2")
#undef min16uint3
#pragma pop_macro("min16uint3")
#undef min16uint4
#pragma pop_macro("min16uint4")
#undef dword2
#pragma pop_macro("dword2")
#undef dword3
#pragma pop_macro("dword3")
#undef dword4
#pragma pop_macro("dword4")
#undef float1x2
#pragma pop_macro("float1x2")
#undef float1x3
#pragma pop_macro("float1x3")
#undef float1x4
#pragma pop_macro("float1x4")
#undef float2x1
#pragma pop_macro("float2x1")
#undef float2x2
#pragma pop_macro("float2x2")
#undef float2x3
#pragma pop_macro("float2x3")
#undef float2x4
#pragma pop_macro("float2x4")
#undef float3x1
#pragma pop_macro("float3x1")
#undef float3x2
#pragma pop_macro("float3x2")
#undef float3x3
#pragma pop_macro("float3x3")
#undef float3x4
#pragma pop_macro("float3x4")
#undef float4x1
#pragma pop_macro("float4x1")
#undef float4x2
#pragma pop_macro("float4x2")
#undef float4x3
#pragma pop_macro("float4x3")
#undef float4x4
#pragma pop_macro("float4x4")
#undef half1x2
#pragma pop_macro("half1x2")
#undef half1x3
#pragma pop_macro("half1x3")
#undef half1x4
#pragma pop_macro("half1x4")
#undef half2x1
#pragma pop_macro("half2x1")
#undef half2x2
#pragma pop_macro("half2x2")
#undef half2x3
#pragma pop_macro("half2x3")
#undef half2x4
#pragma pop_macro("half2x4")
#undef half3x1
#pragma pop_macro("half3x1")
#undef half3x2
#pragma pop_macro("half3x2")
#undef half3x3
#pragma pop_macro("half3x3")
#undef half3x4
#pragma pop_macro("half3x4")
#undef half4x1
#pragma pop_macro("half4x1")
#undef half4x2
#pragma pop_macro("half4x2")
#undef half4x3
#pragma pop_macro("half4x3")
#undef half4x4
#pragma pop_macro("half4x4")
#undef double1x2
#pragma pop_macro("double1x2")
#undef double1x3
#pragma pop_macro("double1x3")
#undef double1x4
#pragma pop_macro("double1x4")
#undef double2x1
#pragma pop_macro("double2x1")
#undef double2x2
#pragma pop_macro("double2x2")
#undef double2x3
#pragma pop_macro("double2x3")
#undef double2x4
#pragma pop_macro("double2x4")
#undef double3x1
#pragma pop_macro("double3x1")
#undef double3x2
#pragma pop_macro("double3x2")
#undef double3x3
#pragma pop_macro("double3x3")
#undef double3x4
#pragma pop_macro("double3x4")
#undef double4x1
#pragma pop_macro("double4x1")
#undef double4x2
#pragma pop_macro("double4x2")
#undef double4x3
#pragma pop_macro("double4x3")
#undef double4x4
#pragma pop_macro("double4x4")
#undef int1x2
#pragma pop_macro("int1x2")
#undef int1x3
#pragma pop_macro("int1x3")
#undef int1x4
#pragma pop_macro("int1x4")
#undef int2x1
#pragma pop_macro("int2x1")
#undef int2x2
#pragma pop_macro("int2x2")
#undef int2x3
#pragma pop_macro("int2x3")
#undef int2x4
#pragma pop_macro("int2x4")
#undef int3x1
#pragma pop_macro("int3x1")
#undef int3x2
#pragma pop_macro("int3x2")
#undef int3x3
#pragma pop_macro("int3x3")
#undef int3x4
#pragma pop_macro("int3x4")
#undef int4x1
#pragma pop_macro("int4x1")
#undef int4x2
#pragma pop_macro("int4x2")
#undef int4x3
#pragma pop_macro("int4x3")
#undef int4x4
#pragma pop_macro("int4x4")
#undef uint1x2
#pragma pop_macro("uint1x2")
#undef uint1x3
#pragma pop_macro("uint1x3")
#undef uint1x4
#pragma pop_macro("uint1x4")
#undef uint2x1
#pragma pop_macro("uint2x1")
#undef uint2x2
#pragma pop_macro("uint2x2")
#undef uint2x3
#pragma pop_macro("uint2x3")
#undef uint2x4
#pragma pop_macro("uint2x4")
#undef uint3x1
#pragma pop_macro("uint3x1")
#undef uint3x2
#pragma pop_macro("uint3x2")
#undef uint3x3
#pragma pop_macro("uint3x3")
#undef uint3x4
#pragma pop_macro("uint3x4")
#undef uint4x1
#pragma pop_macro("uint4x1")
#undef uint4x2
#pragma pop_macro("uint4x2")
#undef uint4x3
#pragma pop_macro("uint4x3")
#undef uint4x4
#pragma pop_macro("uint4x4")
#undef bool1x2
#pragma pop_macro("bool1x2")
#undef bool1x3
#pragma pop_macro("bool1x3")
#undef bool1x4
#pragma pop_macro("bool1x4")
#undef bool2x1
#pragma pop_macro("bool2x1")
#undef bool2x2
#pragma pop_macro("bool2x2")
#undef bool2x3
#pragma pop_macro("bool2x3")
#undef bool2x4
#pragma pop_macro("bool2x4")
#undef bool3x1
#pragma pop_macro("bool3x1")
#undef bool3x2
#pragma pop_macro("bool3x2")
#undef bool3x3
#pragma pop_macro("bool3x3")
#undef bool3x4
#pragma pop_macro("bool3x4")
#undef bool4x1
#pragma pop_macro("bool4x1")
#undef bool4x2
#pragma pop_macro("bool4x2")
#undef bool4x3
#pragma pop_macro("bool4x3")
#undef bool4x4
#pragma pop_macro("bool4x4")
#endif
