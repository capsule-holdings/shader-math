// vec3(a, b, c) as vec3{a, b, c}: C++ evaluates what is in braces from left
// to right, as shaders do, and g++ and MSVC take what is in parentheses from
// right to left: vec3(rand(s), rand(s), rand(s)). Included by
// glsl_syntax_begin.hpp and syntax_end.hpp.
#if !defined(SHADER_MATH_SYNTAX_CONSTRUCTORS)
#define SHADER_MATH_SYNTAX_CONSTRUCTORS
#pragma push_macro("vec2")
#undef vec2
#define vec2(...) vec2{__VA_ARGS__}
#pragma push_macro("vec3")
#undef vec3
#define vec3(...) vec3{__VA_ARGS__}
#pragma push_macro("vec4")
#undef vec4
#define vec4(...) vec4{__VA_ARGS__}
#pragma push_macro("dvec2")
#undef dvec2
#define dvec2(...) dvec2{__VA_ARGS__}
#pragma push_macro("dvec3")
#undef dvec3
#define dvec3(...) dvec3{__VA_ARGS__}
#pragma push_macro("dvec4")
#undef dvec4
#define dvec4(...) dvec4{__VA_ARGS__}
#pragma push_macro("ivec2")
#undef ivec2
#define ivec2(...) ivec2{__VA_ARGS__}
#pragma push_macro("ivec3")
#undef ivec3
#define ivec3(...) ivec3{__VA_ARGS__}
#pragma push_macro("ivec4")
#undef ivec4
#define ivec4(...) ivec4{__VA_ARGS__}
#pragma push_macro("uvec2")
#undef uvec2
#define uvec2(...) uvec2{__VA_ARGS__}
#pragma push_macro("uvec3")
#undef uvec3
#define uvec3(...) uvec3{__VA_ARGS__}
#pragma push_macro("uvec4")
#undef uvec4
#define uvec4(...) uvec4{__VA_ARGS__}
#pragma push_macro("bvec2")
#undef bvec2
#define bvec2(...) bvec2{__VA_ARGS__}
#pragma push_macro("bvec3")
#undef bvec3
#define bvec3(...) bvec3{__VA_ARGS__}
#pragma push_macro("bvec4")
#undef bvec4
#define bvec4(...) bvec4{__VA_ARGS__}
#pragma push_macro("f16vec2")
#undef f16vec2
#define f16vec2(...) f16vec2{__VA_ARGS__}
#pragma push_macro("f16vec3")
#undef f16vec3
#define f16vec3(...) f16vec3{__VA_ARGS__}
#pragma push_macro("f16vec4")
#undef f16vec4
#define f16vec4(...) f16vec4{__VA_ARGS__}
#pragma push_macro("f32vec2")
#undef f32vec2
#define f32vec2(...) f32vec2{__VA_ARGS__}
#pragma push_macro("f32vec3")
#undef f32vec3
#define f32vec3(...) f32vec3{__VA_ARGS__}
#pragma push_macro("f32vec4")
#undef f32vec4
#define f32vec4(...) f32vec4{__VA_ARGS__}
#pragma push_macro("f64vec2")
#undef f64vec2
#define f64vec2(...) f64vec2{__VA_ARGS__}
#pragma push_macro("f64vec3")
#undef f64vec3
#define f64vec3(...) f64vec3{__VA_ARGS__}
#pragma push_macro("f64vec4")
#undef f64vec4
#define f64vec4(...) f64vec4{__VA_ARGS__}
#pragma push_macro("i16vec2")
#undef i16vec2
#define i16vec2(...) i16vec2{__VA_ARGS__}
#pragma push_macro("i16vec3")
#undef i16vec3
#define i16vec3(...) i16vec3{__VA_ARGS__}
#pragma push_macro("i16vec4")
#undef i16vec4
#define i16vec4(...) i16vec4{__VA_ARGS__}
#pragma push_macro("u16vec2")
#undef u16vec2
#define u16vec2(...) u16vec2{__VA_ARGS__}
#pragma push_macro("u16vec3")
#undef u16vec3
#define u16vec3(...) u16vec3{__VA_ARGS__}
#pragma push_macro("u16vec4")
#undef u16vec4
#define u16vec4(...) u16vec4{__VA_ARGS__}
#pragma push_macro("i32vec2")
#undef i32vec2
#define i32vec2(...) i32vec2{__VA_ARGS__}
#pragma push_macro("i32vec3")
#undef i32vec3
#define i32vec3(...) i32vec3{__VA_ARGS__}
#pragma push_macro("i32vec4")
#undef i32vec4
#define i32vec4(...) i32vec4{__VA_ARGS__}
#pragma push_macro("u32vec2")
#undef u32vec2
#define u32vec2(...) u32vec2{__VA_ARGS__}
#pragma push_macro("u32vec3")
#undef u32vec3
#define u32vec3(...) u32vec3{__VA_ARGS__}
#pragma push_macro("u32vec4")
#undef u32vec4
#define u32vec4(...) u32vec4{__VA_ARGS__}
#pragma push_macro("i64vec2")
#undef i64vec2
#define i64vec2(...) i64vec2{__VA_ARGS__}
#pragma push_macro("i64vec3")
#undef i64vec3
#define i64vec3(...) i64vec3{__VA_ARGS__}
#pragma push_macro("i64vec4")
#undef i64vec4
#define i64vec4(...) i64vec4{__VA_ARGS__}
#pragma push_macro("u64vec2")
#undef u64vec2
#define u64vec2(...) u64vec2{__VA_ARGS__}
#pragma push_macro("u64vec3")
#undef u64vec3
#define u64vec3(...) u64vec3{__VA_ARGS__}
#pragma push_macro("u64vec4")
#undef u64vec4
#define u64vec4(...) u64vec4{__VA_ARGS__}
#pragma push_macro("mat2")
#undef mat2
#define mat2(...) mat2{__VA_ARGS__}
#pragma push_macro("mat3")
#undef mat3
#define mat3(...) mat3{__VA_ARGS__}
#pragma push_macro("mat4")
#undef mat4
#define mat4(...) mat4{__VA_ARGS__}
#pragma push_macro("mat2x2")
#undef mat2x2
#define mat2x2(...) mat2x2{__VA_ARGS__}
#pragma push_macro("mat2x3")
#undef mat2x3
#define mat2x3(...) mat2x3{__VA_ARGS__}
#pragma push_macro("mat2x4")
#undef mat2x4
#define mat2x4(...) mat2x4{__VA_ARGS__}
#pragma push_macro("mat3x2")
#undef mat3x2
#define mat3x2(...) mat3x2{__VA_ARGS__}
#pragma push_macro("mat3x3")
#undef mat3x3
#define mat3x3(...) mat3x3{__VA_ARGS__}
#pragma push_macro("mat3x4")
#undef mat3x4
#define mat3x4(...) mat3x4{__VA_ARGS__}
#pragma push_macro("mat4x2")
#undef mat4x2
#define mat4x2(...) mat4x2{__VA_ARGS__}
#pragma push_macro("mat4x3")
#undef mat4x3
#define mat4x3(...) mat4x3{__VA_ARGS__}
#pragma push_macro("mat4x4")
#undef mat4x4
#define mat4x4(...) mat4x4{__VA_ARGS__}
#pragma push_macro("dmat2")
#undef dmat2
#define dmat2(...) dmat2{__VA_ARGS__}
#pragma push_macro("dmat3")
#undef dmat3
#define dmat3(...) dmat3{__VA_ARGS__}
#pragma push_macro("dmat4")
#undef dmat4
#define dmat4(...) dmat4{__VA_ARGS__}
#pragma push_macro("dmat2x2")
#undef dmat2x2
#define dmat2x2(...) dmat2x2{__VA_ARGS__}
#pragma push_macro("dmat2x3")
#undef dmat2x3
#define dmat2x3(...) dmat2x3{__VA_ARGS__}
#pragma push_macro("dmat2x4")
#undef dmat2x4
#define dmat2x4(...) dmat2x4{__VA_ARGS__}
#pragma push_macro("dmat3x2")
#undef dmat3x2
#define dmat3x2(...) dmat3x2{__VA_ARGS__}
#pragma push_macro("dmat3x3")
#undef dmat3x3
#define dmat3x3(...) dmat3x3{__VA_ARGS__}
#pragma push_macro("dmat3x4")
#undef dmat3x4
#define dmat3x4(...) dmat3x4{__VA_ARGS__}
#pragma push_macro("dmat4x2")
#undef dmat4x2
#define dmat4x2(...) dmat4x2{__VA_ARGS__}
#pragma push_macro("dmat4x3")
#undef dmat4x3
#define dmat4x3(...) dmat4x3{__VA_ARGS__}
#pragma push_macro("dmat4x4")
#undef dmat4x4
#define dmat4x4(...) dmat4x4{__VA_ARGS__}
#pragma push_macro("f16mat2")
#undef f16mat2
#define f16mat2(...) f16mat2{__VA_ARGS__}
#pragma push_macro("f16mat3")
#undef f16mat3
#define f16mat3(...) f16mat3{__VA_ARGS__}
#pragma push_macro("f16mat4")
#undef f16mat4
#define f16mat4(...) f16mat4{__VA_ARGS__}
#pragma push_macro("f16mat2x2")
#undef f16mat2x2
#define f16mat2x2(...) f16mat2x2{__VA_ARGS__}
#pragma push_macro("f16mat2x3")
#undef f16mat2x3
#define f16mat2x3(...) f16mat2x3{__VA_ARGS__}
#pragma push_macro("f16mat2x4")
#undef f16mat2x4
#define f16mat2x4(...) f16mat2x4{__VA_ARGS__}
#pragma push_macro("f16mat3x2")
#undef f16mat3x2
#define f16mat3x2(...) f16mat3x2{__VA_ARGS__}
#pragma push_macro("f16mat3x3")
#undef f16mat3x3
#define f16mat3x3(...) f16mat3x3{__VA_ARGS__}
#pragma push_macro("f16mat3x4")
#undef f16mat3x4
#define f16mat3x4(...) f16mat3x4{__VA_ARGS__}
#pragma push_macro("f16mat4x2")
#undef f16mat4x2
#define f16mat4x2(...) f16mat4x2{__VA_ARGS__}
#pragma push_macro("f16mat4x3")
#undef f16mat4x3
#define f16mat4x3(...) f16mat4x3{__VA_ARGS__}
#pragma push_macro("f16mat4x4")
#undef f16mat4x4
#define f16mat4x4(...) f16mat4x4{__VA_ARGS__}
#pragma push_macro("f32mat2")
#undef f32mat2
#define f32mat2(...) f32mat2{__VA_ARGS__}
#pragma push_macro("f32mat3")
#undef f32mat3
#define f32mat3(...) f32mat3{__VA_ARGS__}
#pragma push_macro("f32mat4")
#undef f32mat4
#define f32mat4(...) f32mat4{__VA_ARGS__}
#pragma push_macro("f32mat2x2")
#undef f32mat2x2
#define f32mat2x2(...) f32mat2x2{__VA_ARGS__}
#pragma push_macro("f32mat2x3")
#undef f32mat2x3
#define f32mat2x3(...) f32mat2x3{__VA_ARGS__}
#pragma push_macro("f32mat2x4")
#undef f32mat2x4
#define f32mat2x4(...) f32mat2x4{__VA_ARGS__}
#pragma push_macro("f32mat3x2")
#undef f32mat3x2
#define f32mat3x2(...) f32mat3x2{__VA_ARGS__}
#pragma push_macro("f32mat3x3")
#undef f32mat3x3
#define f32mat3x3(...) f32mat3x3{__VA_ARGS__}
#pragma push_macro("f32mat3x4")
#undef f32mat3x4
#define f32mat3x4(...) f32mat3x4{__VA_ARGS__}
#pragma push_macro("f32mat4x2")
#undef f32mat4x2
#define f32mat4x2(...) f32mat4x2{__VA_ARGS__}
#pragma push_macro("f32mat4x3")
#undef f32mat4x3
#define f32mat4x3(...) f32mat4x3{__VA_ARGS__}
#pragma push_macro("f32mat4x4")
#undef f32mat4x4
#define f32mat4x4(...) f32mat4x4{__VA_ARGS__}
#pragma push_macro("f64mat2")
#undef f64mat2
#define f64mat2(...) f64mat2{__VA_ARGS__}
#pragma push_macro("f64mat3")
#undef f64mat3
#define f64mat3(...) f64mat3{__VA_ARGS__}
#pragma push_macro("f64mat4")
#undef f64mat4
#define f64mat4(...) f64mat4{__VA_ARGS__}
#pragma push_macro("f64mat2x2")
#undef f64mat2x2
#define f64mat2x2(...) f64mat2x2{__VA_ARGS__}
#pragma push_macro("f64mat2x3")
#undef f64mat2x3
#define f64mat2x3(...) f64mat2x3{__VA_ARGS__}
#pragma push_macro("f64mat2x4")
#undef f64mat2x4
#define f64mat2x4(...) f64mat2x4{__VA_ARGS__}
#pragma push_macro("f64mat3x2")
#undef f64mat3x2
#define f64mat3x2(...) f64mat3x2{__VA_ARGS__}
#pragma push_macro("f64mat3x3")
#undef f64mat3x3
#define f64mat3x3(...) f64mat3x3{__VA_ARGS__}
#pragma push_macro("f64mat3x4")
#undef f64mat3x4
#define f64mat3x4(...) f64mat3x4{__VA_ARGS__}
#pragma push_macro("f64mat4x2")
#undef f64mat4x2
#define f64mat4x2(...) f64mat4x2{__VA_ARGS__}
#pragma push_macro("f64mat4x3")
#undef f64mat4x3
#define f64mat4x3(...) f64mat4x3{__VA_ARGS__}
#pragma push_macro("f64mat4x4")
#undef f64mat4x4
#define f64mat4x4(...) f64mat4x4{__VA_ARGS__}
#else
#undef SHADER_MATH_SYNTAX_CONSTRUCTORS
#undef vec2
#pragma pop_macro("vec2")
#undef vec3
#pragma pop_macro("vec3")
#undef vec4
#pragma pop_macro("vec4")
#undef dvec2
#pragma pop_macro("dvec2")
#undef dvec3
#pragma pop_macro("dvec3")
#undef dvec4
#pragma pop_macro("dvec4")
#undef ivec2
#pragma pop_macro("ivec2")
#undef ivec3
#pragma pop_macro("ivec3")
#undef ivec4
#pragma pop_macro("ivec4")
#undef uvec2
#pragma pop_macro("uvec2")
#undef uvec3
#pragma pop_macro("uvec3")
#undef uvec4
#pragma pop_macro("uvec4")
#undef bvec2
#pragma pop_macro("bvec2")
#undef bvec3
#pragma pop_macro("bvec3")
#undef bvec4
#pragma pop_macro("bvec4")
#undef f16vec2
#pragma pop_macro("f16vec2")
#undef f16vec3
#pragma pop_macro("f16vec3")
#undef f16vec4
#pragma pop_macro("f16vec4")
#undef f32vec2
#pragma pop_macro("f32vec2")
#undef f32vec3
#pragma pop_macro("f32vec3")
#undef f32vec4
#pragma pop_macro("f32vec4")
#undef f64vec2
#pragma pop_macro("f64vec2")
#undef f64vec3
#pragma pop_macro("f64vec3")
#undef f64vec4
#pragma pop_macro("f64vec4")
#undef i16vec2
#pragma pop_macro("i16vec2")
#undef i16vec3
#pragma pop_macro("i16vec3")
#undef i16vec4
#pragma pop_macro("i16vec4")
#undef u16vec2
#pragma pop_macro("u16vec2")
#undef u16vec3
#pragma pop_macro("u16vec3")
#undef u16vec4
#pragma pop_macro("u16vec4")
#undef i32vec2
#pragma pop_macro("i32vec2")
#undef i32vec3
#pragma pop_macro("i32vec3")
#undef i32vec4
#pragma pop_macro("i32vec4")
#undef u32vec2
#pragma pop_macro("u32vec2")
#undef u32vec3
#pragma pop_macro("u32vec3")
#undef u32vec4
#pragma pop_macro("u32vec4")
#undef i64vec2
#pragma pop_macro("i64vec2")
#undef i64vec3
#pragma pop_macro("i64vec3")
#undef i64vec4
#pragma pop_macro("i64vec4")
#undef u64vec2
#pragma pop_macro("u64vec2")
#undef u64vec3
#pragma pop_macro("u64vec3")
#undef u64vec4
#pragma pop_macro("u64vec4")
#undef mat2
#pragma pop_macro("mat2")
#undef mat3
#pragma pop_macro("mat3")
#undef mat4
#pragma pop_macro("mat4")
#undef mat2x2
#pragma pop_macro("mat2x2")
#undef mat2x3
#pragma pop_macro("mat2x3")
#undef mat2x4
#pragma pop_macro("mat2x4")
#undef mat3x2
#pragma pop_macro("mat3x2")
#undef mat3x3
#pragma pop_macro("mat3x3")
#undef mat3x4
#pragma pop_macro("mat3x4")
#undef mat4x2
#pragma pop_macro("mat4x2")
#undef mat4x3
#pragma pop_macro("mat4x3")
#undef mat4x4
#pragma pop_macro("mat4x4")
#undef dmat2
#pragma pop_macro("dmat2")
#undef dmat3
#pragma pop_macro("dmat3")
#undef dmat4
#pragma pop_macro("dmat4")
#undef dmat2x2
#pragma pop_macro("dmat2x2")
#undef dmat2x3
#pragma pop_macro("dmat2x3")
#undef dmat2x4
#pragma pop_macro("dmat2x4")
#undef dmat3x2
#pragma pop_macro("dmat3x2")
#undef dmat3x3
#pragma pop_macro("dmat3x3")
#undef dmat3x4
#pragma pop_macro("dmat3x4")
#undef dmat4x2
#pragma pop_macro("dmat4x2")
#undef dmat4x3
#pragma pop_macro("dmat4x3")
#undef dmat4x4
#pragma pop_macro("dmat4x4")
#undef f16mat2
#pragma pop_macro("f16mat2")
#undef f16mat3
#pragma pop_macro("f16mat3")
#undef f16mat4
#pragma pop_macro("f16mat4")
#undef f16mat2x2
#pragma pop_macro("f16mat2x2")
#undef f16mat2x3
#pragma pop_macro("f16mat2x3")
#undef f16mat2x4
#pragma pop_macro("f16mat2x4")
#undef f16mat3x2
#pragma pop_macro("f16mat3x2")
#undef f16mat3x3
#pragma pop_macro("f16mat3x3")
#undef f16mat3x4
#pragma pop_macro("f16mat3x4")
#undef f16mat4x2
#pragma pop_macro("f16mat4x2")
#undef f16mat4x3
#pragma pop_macro("f16mat4x3")
#undef f16mat4x4
#pragma pop_macro("f16mat4x4")
#undef f32mat2
#pragma pop_macro("f32mat2")
#undef f32mat3
#pragma pop_macro("f32mat3")
#undef f32mat4
#pragma pop_macro("f32mat4")
#undef f32mat2x2
#pragma pop_macro("f32mat2x2")
#undef f32mat2x3
#pragma pop_macro("f32mat2x3")
#undef f32mat2x4
#pragma pop_macro("f32mat2x4")
#undef f32mat3x2
#pragma pop_macro("f32mat3x2")
#undef f32mat3x3
#pragma pop_macro("f32mat3x3")
#undef f32mat3x4
#pragma pop_macro("f32mat3x4")
#undef f32mat4x2
#pragma pop_macro("f32mat4x2")
#undef f32mat4x3
#pragma pop_macro("f32mat4x3")
#undef f32mat4x4
#pragma pop_macro("f32mat4x4")
#undef f64mat2
#pragma pop_macro("f64mat2")
#undef f64mat3
#pragma pop_macro("f64mat3")
#undef f64mat4
#pragma pop_macro("f64mat4")
#undef f64mat2x2
#pragma pop_macro("f64mat2x2")
#undef f64mat2x3
#pragma pop_macro("f64mat2x3")
#undef f64mat2x4
#pragma pop_macro("f64mat2x4")
#undef f64mat3x2
#pragma pop_macro("f64mat3x2")
#undef f64mat3x3
#pragma pop_macro("f64mat3x3")
#undef f64mat3x4
#pragma pop_macro("f64mat3x4")
#undef f64mat4x2
#pragma pop_macro("f64mat4x2")
#undef f64mat4x3
#pragma pop_macro("f64mat4x3")
#undef f64mat4x4
#pragma pop_macro("f64mat4x4")
#endif
