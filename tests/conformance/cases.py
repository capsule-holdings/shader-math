# Conformance corpus: (id, category, body). The body is pasted verbatim into
# a real shader function and into a C++ function with the same parameters.
# Truth (accept / reject) comes from the real compiler (expected.tsv), not
# from this file. Category "out_of_scope" holds what shader-math does not
# cover (double, bit-manipulation and packing functions, derivatives).

H_PARAMS = ("float s, float t, float2 a2, float2 b2, float3 a, float3 b, float3 c, "
            "float4 a4, float4 b4, float3x3 m, float3x3 n, float4x4 m4, float2x3 m23, "
            "float3x2 m32, bool3 bb, half3 h, half hs, int3 ia, int3 ib, uint3 ua, int ka, int3x3 im, "
            "int16_t3 sa, uint16_t3 sb, int64_t3 la, uint64_t3 lb, "
            "double ds, double dt, double3 da, double3 db, double3 dc, double3x3 dm, double3x3 dn")
G_PARAMS = ("float s, float t, vec2 a2, vec2 b2, vec3 a, vec3 b, vec3 c, vec4 a4, vec4 b4, "
            "mat3 m, mat3 n, mat4 m4, mat2x3 m23, mat3x2 m32, bvec3 bb, f16vec3 h, float16_t hs, "
            "ivec3 ia, ivec3 ib, uvec3 ua, int ka, i16vec3 sa, u16vec3 sb, i64vec3 la, u64vec3 lb, "
            "double ds, double dt, dvec3 da, dvec3 db, dvec3 dc, dmat3 dm, dmat3 dn")
# On ARM, arm_neon.h declares a global float16_t that makes the unqualified
# name ambiguous in C++ (a platform matter, not a language one), so the C++
# side names glsl::float16_t explicitly
G_CPP_PARAMS = G_PARAMS.replace("float16_t hs", "shader_math::glsl::float16_t hs")
G_CPP_PRELUDE = "using shader_math::glsl::float16_t; using namespace shader_math::glsl::int16_literals;"

HLSL = []
GLSL = []


def H(cat, cid, body):
    HLSL.append((cid, cat, body))


def G(cat, cid, body):
    GLSL.append((cid, cat, body))


# ============================ HLSL ===========================================
# constructors / conversions
for cid, body in [
    ("ctor_scalars", "float3 r = float3(1.0, 2.0, 3.0);"),
    ("ctor_int_args", "float3 r = float3(1, 2, 3);"),
    ("ctor_vec_scalar", "float3 r = float3(a2, 1.0);"),
    ("ctor_scalar_vec", "float4 r = float4(1.0, a);"),
    ("ctor_vec_vec", "float4 r = float4(a2, b2);"),
    ("ctor_scalar_vec_scalar", "float4 r = float4(s, a2, t);"),
    ("ctor_single_scalar", "float3 r = float3(s);"),
    ("ctor_too_many", "float3 r = float3(a2, b2);"),
    ("ctor_too_few", "float3 r = float3(a2);"),
    ("ctor_from_wider", "float3 r = float3(a4);"),
    ("implicit_splat_var", "float3 r = s;"),
    ("implicit_splat_lit", "float3 r = 1.0;"),
    ("assign_splat", "float3 r = a; r = 0.0;"),
    ("brace_init", "float3 r = {1.0, 2.0, 3.0};"),
    ("brace_init_flatten", "float4 r = {a, 1.0};"),
    ("implicit_trunc_init", "float3 r = a4;"),
    ("implicit_widen", "float4 r = a;"),
    ("cast_trunc", "float3 r = (float3)a4;"),
    ("cast_splat", "float3 r = (float3)s;"),
    ("vector_template", "vector<float, 3> r = a;"),
    ("vector_bare", "vector r = a4;"),
    ("matrix_template", "matrix<float, 3, 3> r = m;"),
    ("matrix_template_int", "matrix<int, 3, 3> r = im;"),
    ("matrix_template_empty", "matrix<> r = m4;"),
    ("matrix_bare", "matrix r = m4;"),
    ("float1", "float1 r = s;"),
    ("float1_to_scalar", "float r = float1(s);"),
    ("float1_plus_vec", "float3 r = float1(s) + a;"),
    ("float1_plus_float1", "float1 r = float1(s) + float1(t);"),
    ("float1_swizzle", "float4 r = float4(float1(s).xx, float1(s).r, float1(s)[0]);"),
    ("float1_swizzle4", "float4 r = float1(s).xxxx;"),
    ("float1_sqrt", "float1 r = sqrt(float1(s));"),
    ("float1_ctor_arg", "float3 r = float3(float1(s), 1.0, 2.0);"),
    ("float1_compound", "float1 r = s; r += 1.0; r *= t; r.x = 2.0; r++;"),
    ("float1_compare", "bool1 r = float1(s) < 1.0;"),
    ("float1_splat", "float2 r = float1(s);"),
    ("float1_truncate", "float1 r = a;"),
    ("float1_plus_int3", "float3 r = float1(s) + ia;"),
    ("float1_mod", "float1 r = float1(s) % 2.0;"),
    ("int1_arith", "int1 r = int1(ka) + 1;"),
    ("vector1_template", "vector<float, 1> r = s;"),
    ("half1", "half1 r = (half1)hs;"),
    ("half_explicit", "half3 r = half3(a);"),
    ("half_implicit_from_float", "half3 r = a;"),
    ("half_times_float", "half3 r = h * a;"),
    ("half_times_lit", "half3 r = h * 2.0;"),
    ("half_cast_lit", "half3 r = h * (half)2.0;"),
    ("float_from_half_explicit", "float3 r = float3(h);"),
    ("float_from_half_implicit", "float3 r = h;"),
    ("bool_from_float_explicit", "bool3 r = bool3(a);"),
    ("bool_from_float_implicit", "bool3 r = a;"),
    ("float_from_bool_explicit", "float3 r = float3(bb);"),
    ("float_from_bool_implicit", "float3 r = bb;"),
    ("bool_ctor", "bool3 r = bool3(true, false, true);"),
    ("bool_splat_init", "bool3 r = true;"),
    ("mat_ctor_scalars", "float2x2 r = float2x2(1.0, 2.0, 3.0, 4.0);"),
    ("mat_ctor_rows", "float3x3 r = float3x3(a, b, c);"),
    ("mat_ctor_mixed", "float2x2 r = float2x2(a2, 3.0, 4.0);"),
    ("mat_ctor_single_scalar", "float3x3 r = float3x3(s);"),
    ("mat_ctor_two_scalars", "float2x2 r = float2x2(1.0, 2.0);"),
    ("mat_implicit_splat", "float3x3 r = s;"),
    ("mat_cast_trunc", "float2x2 r = (float2x2)m;"),
    ("mat_ctor_trunc", "float2x2 r = float2x2(m);"),
    ("mat_implicit_trunc", "float2x2 r = m;"),
    ("mat_cast_widen", "float4x4 r = (float4x4)m;"),
    ("mat_brace", "float2x2 r = {1.0, 2.0, 3.0, 4.0};"),
    ("half_mat", "half3x3 r = (half3x3)m;"),
]:
    H("ctor", cid, body)

# swizzles / indexing
for cid, body in [
    ("swz_xy", "float2 r = a.xy;"),
    ("swz_zyx", "float3 r = a.zyx;"),
    ("swz_rgb", "float3 r = a4.rgb;"),
    ("swz_dup", "float3 r = a.xxx;"),
    ("swz_mixed_sets", "float2 r = a.xg;"),
    ("swz_stpq", "float2 r = a.st;"),
    ("swz_out_of_range", "float r = a2.z;"),
    ("swz_write", "float3 r = a; r.xy = b2;"),
    ("swz_write_dup", "float3 r = a; r.xx = b2;"),
    ("swz_write_scalar", "float3 r = a; r.x = 1.0;"),
    ("swz_compound", "float3 r = a; r.yz += b2;"),
    ("swz_write_vec", "float4 r = a4; r.xyz = a;"),
    ("swz_on_scalar", "float3 r = s.xxx;"),
    ("swz_nested", "float2 r = a.xy.yx;"),
    ("swz_of_expr", "float2 r = (a + b).xy;"),
    ("swz_component_arg", "float r = max(a.x, b.y);"),
    ("index_read", "float r = a[1];"),
    ("index_write", "float3 r = a; r[1] = 2.0;"),
    ("mat_row", "float3 r = m[0];"),
    ("mat_elem", "float r = m[0][1];"),
    ("mat_row_swz", "float2 r = m[0].xy;"),
    ("mat_m00", "float r = m._m00;"),
    ("mat_11", "float r = m._11;"),
    ("mat_multi_elem", "float2 r = m._m00_m11;"),
    ("mat_write_elem", "float3x3 r = m; r._m01 = 1.0;"),
    ("mat_write_row", "float3x3 r = m; r[1] = a;"),
    ("bool_component", "bool r = bb.x;"),
    ("bool_index", "bool r = bb[1];"),
]:
    H("swizzle", cid, body)

# operators
for cid, body in [
    ("add", "float3 r = a + b;"),
    ("sub", "float3 r = a - b;"),
    ("mul", "float3 r = a * b;"),
    ("div", "float3 r = a / b;"),
    ("vec_times_scalar", "float3 r = a * s;"),
    ("scalar_times_vec", "float3 r = s * a;"),
    ("vec_times_int", "float3 r = a * 2;"),
    ("vec_plus_lit", "float3 r = a + 1.0;"),
    ("neg", "float3 r = -a;"),
    ("unary_plus", "float3 r = +a;"),
    ("mod_vec", "float3 r = a % b;"),
    ("mod_scalar", "float3 r = a % s;"),
    ("size_mismatch_trunc", "float3 r = a + a4;"),
    ("size_mismatch_2_3", "float2 r = a2 + a;"),
    ("cmp_eq", "bool3 r = a == b;"),
    ("cmp_lt", "bool3 r = a < b;"),
    ("cmp_scalar", "bool3 r = a < 1.0;"),
    ("if_vector_cond", "float3 r = a; if (a == b) { r = b; }"),
    ("if_all", "float3 r = a; if (all(a == b)) { r = b; }"),
    ("logical_and_vec", "bool3 r = bb && bb;"),
    ("logical_not_vec", "bool3 r = !bb;"),
    ("bool_eq", "bool3 r = bb == bb;"),
    ("ternary_scalar_cond", "float3 r = s > 0.0 ? a : b;"),
    ("ternary_vector_cond", "float3 r = bb ? a : b;"),
    ("compound_add", "float3 r = a; r += b;"),
    ("compound_mul_scalar", "float3 r = a; r *= s;"),
    ("compound_div", "float3 r = a; r /= b;"),
    ("compound_mod", "float3 r = a; r %= b;"),
    ("increment", "float3 r = a; r++;"),
    ("mat_hadamard", "float3x3 r = m * n;"),
    ("mat_add", "float3x3 r = m + n;"),
    ("mat_scalar", "float3x3 r = m * s;"),
    ("scalar_mat", "float3x3 r = s * m;"),
    ("mat_neg", "float3x3 r = -m;"),
    ("mat_div", "float3x3 r = m / n;"),
    ("mat_cmp", "bool3x3 r = m == n;"),
    ("mat_mod", "float3x3 r = m % n;"),
    ("mat_times_vec_star", "float3 r = m * a;"),
    ("mat_shape_mismatch_star", "float2x3 r = m23 * m32;"),
    ("mul_mm", "float3x3 r = mul(m, n);"),
    ("mul_vm", "float3 r = mul(a, m);"),
    ("mul_mv", "float3 r = mul(m, a);"),
    ("mul_sm", "float3x3 r = mul(s, m);"),
    ("mul_ms", "float3x3 r = mul(m, s);"),
    ("mul_vv", "float r = mul(a, b);"),
    ("mul_sv", "float3 r = mul(s, a);"),
    ("mul_ss", "float r = mul(s, t);"),
    ("mul_nonsquare", "float2x2 r = mul(m23, m32);"),
    ("mul_shape_mismatch", "float3x3 r = mul(m, m23);"),
    ("mul_vec_size_mismatch", "float3 r = mul(a4, m);"),
    ("mat_compound", "float3x3 r = m; r *= n;"),
]:
    H("operator", cid, body)

# intrinsics: vector forms
UN_V = ["abs", "acos", "asin", "atan", "ceil", "cos", "cosh", "degrees", "exp", "exp2", "floor",
        "frac", "log", "log10", "log2", "normalize", "radians", "rcp", "round", "rsqrt",
        "saturate", "sign", "sin", "sinh", "sqrt", "tan", "tanh", "trunc"]
for f in UN_V:
    H("intrinsic", f"v_{f}", f"float3 r = {f}(a);")
for cid, body in [
    ("v_atan2", "float3 r = atan2(a, b);"),
    ("v_clamp", "float3 r = clamp(a, b, c);"),
    ("v_clamp_scalar", "float3 r = clamp(a, 0.0, 1.0);"),
    ("v_cross", "float3 r = cross(a, b);"),
    ("v_distance", "float r = distance(a, b);"),
    ("v_dot", "float r = dot(a, b);"),
    ("v_dst", "float4 r = dst(a4, b4);"),
    ("v_faceforward", "float3 r = faceforward(a, b, c);"),
    ("v_fmod", "float3 r = fmod(a, b);"),
    ("v_frexp", "float3 e; float3 r = frexp(a, e);"),
    ("v_isfinite", "bool3 r = isfinite(a);"),
    ("v_isinf", "bool3 r = isinf(a);"),
    ("v_isnan", "bool3 r = isnan(a);"),
    ("v_ldexp", "float3 r = ldexp(a, b);"),
    ("v_length", "float r = length(a);"),
    ("v_lerp", "float3 r = lerp(a, b, c);"),
    ("v_lerp_scalar_t", "float3 r = lerp(a, b, 0.5);"),
    ("v_lit", "float4 r = lit(s, t, 2.0);"),
    ("v_mad", "float3 r = mad(a, b, c);"),
    ("v_max", "float3 r = max(a, b);"),
    ("v_max_scalar", "float3 r = max(a, 0.0);"),
    ("v_min", "float3 r = min(a, b);"),
    ("v_modf", "float3 ip; float3 r = modf(a, ip);"),
    ("v_pow", "float3 r = pow(a, b);"),
    ("v_pow_scalar", "float3 r = pow(a, 2.0);"),
    ("v_reflect", "float3 r = reflect(a, b);"),
    ("v_refract", "float3 r = refract(a, b, 0.5);"),
    ("v_select", "float3 r = select(bb, a, b);"),
    ("v_select_scalar_cond", "float3 r = select(s > 0.0, a, b);"),
    ("v_sincos", "float3 sn; float3 cs; sincos(a, sn, cs);"),
    ("v_smoothstep", "float3 r = smoothstep(a, b, c);"),
    ("v_smoothstep_scalar", "float3 r = smoothstep(0.0, 1.0, a);"),
    ("v_step", "float3 r = step(a, b);"),
    ("v_step_scalar", "float3 r = step(0.5, a);"),
    ("v_all_numeric", "bool r = all(a);"),
    ("v_any_numeric", "bool r = any(a);"),
    ("v_all_bool", "bool r = all(bb);"),
    ("v_any_bool", "bool r = any(bb);"),
    ("v_fma_float", "float3 r = fma(a, b, c);"),
    ("v_noise", "float r = noise(a);"),
    ("g_mix", "float3 r = mix(a, b, c);"),
    ("g_fract", "float3 r = fract(a);"),
    ("g_mod", "float3 r = mod(a, b);"),
    ("g_inversesqrt", "float3 r = inversesqrt(a);"),
    ("g_roundEven", "float3 r = roundEven(a);"),
    ("g_lessThan", "bool3 r = lessThan(a, b);"),
    ("g_atan_yx", "float3 r = atan(a, b);"),
    ("half_lerp", "half3 r = lerp(h, h, (half)0.5);"),
    ("half_sqrt", "half3 r = sqrt(h);"),
    ("half_dot", "half r = dot(h, h);"),
]:
    H("intrinsic", cid, body)

# intrinsics: scalar forms
for cid, body in [
    ("s_abs", "float r = abs(s);"),
    ("s_sqrt", "float r = sqrt(s);"),
    ("s_max", "float r = max(s, t);"),
    ("s_max_lit", "float r = max(s, 0.0);"),
    ("s_clamp", "float r = clamp(s, 0.0, 1.0);"),
    ("s_lerp", "float r = lerp(s, t, 0.5);"),
    ("s_saturate", "float r = saturate(s);"),
    ("s_frac", "float r = frac(s);"),
    ("s_pow", "float r = pow(s, t);"),
    ("s_sign", "float r = sign(s);"),
    ("s_step", "float r = step(s, t);"),
    ("s_smoothstep", "float r = smoothstep(0.0, 1.0, s);"),
    ("s_round", "float r = round(s);"),
    ("s_isnan", "bool r = isnan(s);"),
    ("s_isfinite", "bool r = isfinite(s);"),
    ("s_dot", "float r = dot(s, t);"),
    ("s_length", "float r = length(s);"),
    ("s_atan2", "float r = atan2(s, t);"),
    ("s_fmod", "float r = fmod(s, t);"),
    ("s_rsqrt", "float r = rsqrt(s);"),
    ("s_select", "float r = select(s > 0.0, s, t);"),
    ("s_all", "bool r = all(s);"),
    ("s_sincos", "float sn; float cs; sincos(s, sn, cs);"),
    ("s_modf", "float ip; float r = modf(s, ip);"),
    ("s_component", "float r = sqrt(a.x) + saturate(a.y);"),
    ("s_mat_elem", "float r = abs(m._m00);"),
    ("s_double_lit_max", "float r = max(1.0, 2.0);"),
    ("s_normalize", "float r = normalize(s);"),
]:
    H("scalar", cid, body)

# intrinsics: matrix forms
for cid, body in [
    ("m_transpose", "float3x3 r = transpose(m);"),
    ("m_transpose_nonsquare", "float3x2 r = transpose(m23);"),
    ("m_determinant", "float r = determinant(m);"),
    ("m_inverse", "float3x3 r = inverse(m);"),
    ("m_abs", "float3x3 r = abs(m);"),
    ("m_sin", "float3x3 r = sin(m);"),
    ("m_lerp", "float3x3 r = lerp(m, n, 0.5);"),
    ("m_max", "float3x3 r = max(m, n);"),
    ("m_clamp_scalar", "float3x3 r = clamp(m, 0.0, 1.0);"),
    ("m_saturate", "float3x3 r = saturate(m);"),
    ("m_isnan", "bool3x3 r = isnan(m);"),
    ("m_all", "bool r = all(m);"),
    ("m_any_cmp", "bool r = any(m == n);"),
    ("m_dot_err", "float r = dot(m, n);"),
    ("m_length_err", "float r = length(m);"),
]:
    H("matrix_fn", cid, body)

# int / uint vectors
for cid, body in [
    ("int3", "int3 r = int3(1, 2, 3);"),
    ("uint", "uint r = 1u;"),
    ("dword", "dword r = 1u;"),
    ("int_vector_template", "vector<int, 3> r = ia;"),
    ("int_splat", "int3 r = 5;"),
    ("int_ctor_mixed", "int4 r = int4(ia.xy, 2, ka);"),
    ("int_from_float", "int3 r = int3(a);"),
    ("int_from_float_implicit", "int3 r = a;"),
    ("float_from_int", "float3 r = float3(ia);"),
    ("float_from_int_implicit", "float3 r = ia;"),
    ("uint_from_int", "uint3 r = uint3(ia);"),
    ("uint_from_int_implicit", "uint3 r = ia;"),
    ("int_from_bool", "int3 r = int3(bb);"),
    ("int_from_bool_implicit", "int3 r = bb;"),
    ("bool_from_int", "bool3 r = bool3(ia);"),
    ("int_arith", "int3 r = ia + ib * 2 - ka;"),
    ("int_div_mod", "int3 r = ia / ib + ia % ib;"),
    ("int_bitwise", "int3 r = (ia & ib) | (ia ^ ~ib);"),
    ("int_shift_scalar", "int3 r = ia << 2;"),
    ("int_shift_vec_uint", "int3 r = ia >> ua;"),
    ("int_shift_scalar_lhs", "int3 r = ka << ia;"),
    ("int_compound", "int3 r = ia; r += ib; r %= 3; r <<= 1; r &= ib;"),
    ("int_negate", "uint3 r = -ua;"),
    ("int_increment", "int3 r = ia; r++; r.x--;"),
    ("int_not", "bool3 r = !ia;"),
    ("int_logical_and", "bool3 r = ia && ib;"),
    ("int_compare", "bool3 r = ia < ib;"),
    ("uint_compare_scalar", "bool3 r = ua > 1u;"),
    ("int_swizzle", "int2 r = ia.zx;"),
    ("int_swizzle_write", "int3 r = ia; r.yz = ib.xx;"),
    ("int_times_float", "float3 r = ia * 2.5;"),
    ("int_plus_uint", "uint3 r = ia + ua;"),
    ("int_plus_float_vec", "float3 r = ia + a;"),
    ("int_component_float", "int3 r = ia; r.x = 2.5;"),
    ("int_abs", "int3 r = abs(ia);"),
    ("int_min_max", "int3 r = max(min(ia, ib), 0);"),
    ("int_clamp", "int3 r = clamp(ia, 0, 5);"),
    ("int_sign", "int3 r = sign(ia);"),
    ("sign_float_to_int", "int3 r = sign(a);"),
    ("int_dot", "int r = dot(ia, ib);"),
    ("int_mul", "int r = mul(ia, ib);"),
    ("int_all_any", "bool r = all(ia) || any(ua);"),
    ("int_select", "int3 r = select(bb, ia, ib);"),
    ("int_sqrt", "float3 r = sqrt(ia);"),
    ("int_scalar_max", "int r = max(ia.x, ka);"),
    ("asint", "int3 r = asint(a);"),
    ("asuint", "uint3 r = asuint(a);"),
    ("asfloat", "float3 r = asfloat(uint3(1, 2, 3));"),
    ("asfloat_int", "float3 r = asfloat(ia);"),
    ("asuint_scalar", "uint r = asuint(s);"),
    ("countbits", "uint r = countbits(1u);"),
    ("countbits_vec", "uint3 r = countbits(ua);"),
    ("countbits_int", "uint3 r = countbits(ia);"),
    ("countbits_float", "uint3 r = countbits(a);"),
    ("firstbithigh", "uint3 r = firstbithigh(ia) + firstbithigh(ua);"),
    ("firstbithigh_to_int", "int3 r = firstbithigh(ia);"),
    ("firstbitlow", "uint3 r = firstbitlow(ua);"),
    ("reversebits", "uint3 r = reversebits(ua) + reversebits(ia);"),
    ("reversebits_scalar", "uint r = reversebits(ka);"),
    ("glsl_bitCount", "uint3 r = bitCount(ua);"),
    ("glsl_findMSB", "int3 r = findMSB(ia);"),
    ("int_matrix_ctor", "int3x3 r = int3x3(1, 2, 3, 4, 5, 6, 7, 8, 9);"),
    ("int_matrix_mul", "int3x3 r = mul(im, im);"),
    ("int_matrix_mul_vec", "int3 r = mul(im, ia) + mul(ia, im);"),
    ("int_matrix_from_float", "int3x3 r = m;"),
    ("float_matrix_from_int", "float3x3 r = im;"),
    ("uint_matrix_from_int", "uint3x3 r = im;"),
    ("int_matrix_plus_float", "float3x3 r = im + m;"),
    ("int_matrix_times_float", "float3x3 r = im * 2.5;"),
    ("int_matrix_compound_float", "int3x3 r = im; r += m;"),
    ("int_matrix_mod_bitwise", "int3x3 r = (im % 2) & ~im << 1;"),
    ("int_matrix_determinant", "float r = determinant(im);"),
    ("int_matrix_sqrt", "float3x3 r = sqrt(im);"),
    ("int_matrix_abs", "int3x3 r = abs(im) + clamp(im, 0, 4);"),
    ("int_matrix_compare", "bool3x3 r = im > 2;"),
    ("int_matrix_transpose", "int3x3 r = transpose(im);"),
    ("float_matrix_compare_scalar", "bool3x3 r = m > 1.0;"),
]:
    H("int", cid, body)

# 16- and 64-bit integers
for cid, body in [
    ("int16_ctor", "int16_t3 r = int16_t3(1, 2, 3);"),
    ("int16_arith", "int16_t3 r = sa + sa * 2;"),
    ("int16_plus_int", "int3 r = sa + ia;"),
    ("int16_plus_uint16", "uint16_t3 r = sa + sb;"),
    ("uint16_plus_int", "uint3 r = sb + ia;"),
    ("int_plus_int64", "int64_t3 r = ia + la;"),
    ("uint_plus_int64", "uint64_t3 r = ua + la;"),
    ("int64_plus_uint64", "uint64_t3 r = la + lb;"),
    ("int64_plus_float", "float3 r = la + a;"),
    ("int16_from_int", "int16_t3 r = ia;"),
    ("int64_from_float", "int64_t3 r = a;"),
    ("int16_plus_half", "half3 r = sa + h;"),
    ("int16_shift", "int16_t3 r = sa << 3 >> 1;"),
    ("int64_div_mod", "int64_t3 r = la / la + la % la;"),
    ("int64_compare", "bool3 r = la < la;"),
    ("int64_abs_min", "int64_t3 r = abs(la) + min(la, la);"),
    ("int16_dot", "int16_t r = dot(sa, sa);"),
    ("int64_sqrt", "float3 r = sqrt(la);"),
    ("int64_countbits", "uint3 r = countbits(lb);"),
    ("int16_countbits", "uint3 r = countbits(sa) + firstbithigh(sb) + firstbitlow(sa);"),
    ("int64_firstbit", "uint3 r = firstbithigh(la) + firstbitlow(lb) + countbits(la);"),
    ("int16_reversebits", "int16_t3 r = reversebits(sa);"),
    ("uint64_reversebits", "uint64_t3 r = reversebits(lb);"),
    ("int64_scalar_countbits", "uint r = countbits(lb.x) + firstbithigh(la.y);"),
    ("half_countbits", "uint3 r = countbits(h);"),
    ("asint16", "int16_t3 r = asint16(h) + asint16(sb);"),
    ("asuint16", "uint16_t3 r = asuint16(h) + asuint16(sa.x);"),
    ("asfloat16", "half3 r = asfloat16(sa) + asfloat16(sb);"),
    ("asuint_int16", "uint3 r = asuint(sb);"),
    ("asuint_int64", "uint3 r = asuint(lb);"),
    ("asint16_int", "int16_t3 r = asint16(ia);"),
    ("asfloat16_float", "half3 r = asfloat16(a);"),
    ("int_times_uint_literal", "uint3 r = ia * 2u + (ia & 1u) + (ia % 2u) + (2u - ia);"),
    ("int16_times_uint_literal", "uint3 r = sa * 2u;"),
    ("int_less_than_uint", "bool3 r = ia < 2u;"),
    ("int_vec_times_float_component", "float3 r = ia * a.x;"),
    ("uint_vec_plus_int_component", "uint3 r = ua + ia.x;"),
    ("mat_elem_times_vec", "float3 r = m._m00 * a;"),
    ("int_min_uint_literal", "uint3 r = min(ia, 2u) + max(ia, 2u) + clamp(ia, 0, 5u) + select(bb, ia, 2u);"),
    ("int_matrix_uint_scalar", "uint3x3 r = im * 2u + (im & 1u) + (im % 2u) + min(im, 2u);"),
]:
    H("width", cid, body)

# packing
for cid, body in [
    ("f32tof16", "uint r = f32tof16(s);"),
    ("f32tof16_vec", "uint3 r = f32tof16(a);"),
    ("f32tof16_int", "uint r = f32tof16(ka);"),
    ("f16tof32", "float r = f16tof32(1u);"),
    ("f16tof32_vec", "float3 r = f16tof32(ua);"),
    ("f16tof32_int", "float3 r = f16tof32(ia);"),
    ("glsl_packHalf2x16", "uint r = packHalf2x16(a2);"),
    ("glsl_unpackUnorm4x8", "float4 r = unpackUnorm4x8(1u);"),
]:
    H("pack", cid, body)

# double vectors and matrices
for cid, body in [
    ("double_lit", "double r = 1.0L;"),
    ("double3_ctor", "double3 r = double3(1.0, 2.0, 3.0);"),
    ("double1", "double1 r = ds;"),
    ("double_vector_template", "vector<double, 3> r = da;"),
    ("double_matrix_template", "matrix<double, 3, 3> r = dm;"),
    ("double_splat", "double3 r = 1.0;"),
    ("double_from_float_implicit", "double3 r = a;"),
    ("float_from_double_implicit", "float3 r = da;"),
    ("double_from_int_implicit", "double3 r = ia;"),
    ("int_from_double_implicit", "int3 r = da;"),
    ("double_from_int64_implicit", "double3 r = la;"),
    ("double_from_half_explicit", "double3 r = double3(h);"),
    ("double_from_bool_explicit", "double3 r = double3(bb);"),
    ("double_mat_ctor", "double3x3 r = double3x3(da, db, dc);"),
    ("double_mat_from_float", "double3x3 r = m;"),
    ("float_mat_from_double", "float3x3 r = dm;"),
    ("double_mat13", "double1x3 r = da; double3x1 t = transpose(r); double1x1 p = mul(r, t);"),
    ("double_arith", "double3 r = da + db * 2.0 - ds;"),
    ("double_plus_float", "double3 r = da + a;"),
    ("double_plus_int", "double3 r = da + ia;"),
    ("double_compound", "double3 r = da; r += a; r *= 2.0; r++;"),
    ("double_compare", "bool3 r = da < db;"),
    ("double_mod_err", "double3 r = da % db;"),
    ("double_mod_assign_err", "double3 r = da; r %= db;"),
    ("double_mat_mod_err", "double3x3 r = dm % dn;"),
    ("double1_mod_err", "double1 r = double1(ds) % 2.0;"),
    ("double_mat_ops", "double3x3 r = dm + m * 2.0;"),
    ("double_mul_mm", "double3x3 r = mul(dm, dn);"),
    ("double_mul_mixed", "double3x3 r = mul(dm, m);"),
    ("double_mul_vm_mixed", "double3 r = mul(da, m) + mul(a, dm);"),
    ("double_native_fns", "double3 r = abs(da) + min(da, db) + max(da, a) + clamp(da, 0.0, 1.0) + saturate(da) + rcp(da) + mad(da, db, dc);"),
    ("double_dot", "double r = dot(da, db);"),
    ("double_select", "double3 r = select(bb, da, a);"),
    ("double_classify", "bool3 r = isnan(da) == isinf(da); bool3 q = isfinite(da);"),
    ("double_all_any", "bool r = all(da) || any(dm);"),
    ("double_fma_vec", "double3 r = fma(da, db, dc);"),
    ("double_fma_mixed_scalar", "double3 r = fma(da, ds, dt);"),
    ("double_fma_scalar", "double r = fma(ds, dt, ds);"),
    ("double_fma_mat", "double3x3 r = fma(dm, dn, dm);"),
    ("double_fma_mixed_vec_err", "double3 r = fma(da, a, dc);"),
    ("double_asdouble_asuint", "uint3 lo, hi; asuint(da, lo, hi); double3 r = asdouble(lo, hi);"),
    ("double_asdouble_int", "int3 lo, hi; asuint(da, lo, hi); double3 r = asdouble(lo, hi);"),
    ("double_asdouble_scalar", "uint lo, hi; asuint(ds, lo, hi); double r = asdouble(lo, hi);"),
    ("double_asuint_1arg_err", "uint3 r = asuint(da);"),
    ("double_float_lowered", "float3 r = floor(da) + ceil(da) + trunc(da) + round(da) + frac(da) + sqrt(da) + rsqrt(da) + sin(da) + lerp(da, db, 0.5) + step(0.5, da) + smoothstep(0.0, 1.0, da) + fmod(da, db) + pow(da, 2.0);"),
    ("double_geom_lowered", "float r = length(da) + distance(da, db); float3 v = cross(da, db) + normalize(da) + reflect(da, db) + refract(da, db, 0.5) + faceforward(da, db, dc);"),
    ("double_modf_frexp_sincos", "float3 ip, e, sn, cs; float3 r = modf(da, ip) + frexp(da, e); sincos(da, sn, cs);"),
    ("double_modf_frexp_out_double", "double3 ip, e, sn, cs; float3 r = modf(da, ip) + frexp(da, e); sincos(da, sn, cs);"),
    ("double_mat_fns", "float d = determinant(dm); float3x3 r = sqrt(dm) + lerp(dm, dn, 0.5); double3x3 t = transpose(dm) + abs(dm);"),
    ("double_scalar_fns", "double r = abs(ds) + min(ds, dt) + max(ds, 2) + clamp(ds, 0.0, 1.0) + saturate(ds) + rcp(ds) + mad(ds, dt, ds);"),
    ("double_scalar_lowered", "float r = sqrt(ds) + sin(ds) + floor(ds) + frac(ds) + lerp(ds, dt, 0.5);"),
]:
    H("double", cid, body)

# out of scope (derivatives)
for cid, body in [
    ("oos_ddx", "float3 r = ddx(a);"),
]:
    H("out_of_scope", cid, body)

# boundaries found while checking the constructor and operator additions
for cid, body in [
    ("mat_ctor_from_vec4", "float2x2 r = float2x2(a4);"),
    ("mat_implicit_from_vec4", "float2x2 r = a4;"),
    ("mat_ctor_v3_s", "float2x2 r = float2x2(a, s);"),
    ("mat_ctor_v3_v3", "float2x2 r = float2x2(a, a);"),
    ("mat_ctor_rows_v2", "float2x2 r = float2x2(a2, b2);"),
    ("mat_ctor_v2_v4", "float2x3 r = float2x3(a2, a4);"),
    ("mat_brace_mixed", "float2x2 r = {a2, 3.0, 4.0};"),
    ("mat_ctor_half_vec", "float2x2 r = float2x2(a2, h.xy);"),
    ("ctor_half_vec", "float4 r = float4(a2, h.xy);"),
    ("vec_from_mat_implicit", "float2x2 k = a4; float4 r = k;"),
    ("bool_assign_scalar", "bool3 r = bb; r = false;"),
]:
    H("ctor", cid, body)
for cid, body in [
    ("bool_component_write", "bool3 r = bb; r.x = true;"),
]:
    H("swizzle", cid, body)
for cid, body in [
    ("s_all_bool", "bool r = all(s > 0.0);"),
]:
    H("scalar", cid, body)
for cid, body in [
    ("swz_increment", "float3 r = a; r.x++;"),
]:
    H("swizzle", cid, body)
for cid, body in [
    ("bool_unary_plus", "bool3 r = +bb;"),
    ("decrement_prefix", "float3 r = a; --r;"),
    ("mat_increment", "float3x3 r = m; r++;"),
    ("mat_unary_plus", "float3x3 r = +m;"),
    ("vec_compound_mat", "float3 r = a; r *= m;"),
    ("mat_compound_vec", "float3x3 r = m; r *= a;"),
]:
    H("operator", cid, body)
for cid, body in [
    ("s_reflect", "float r = reflect(s, t);"),
    ("s_refract", "float r = refract(s, t, 0.5);"),
    ("s_faceforward", "float r = faceforward(s, t, s);"),
]:
    H("scalar", cid, body)

# bool component writes, ++ on components, matrix -> vector, mixed element
# types in a constructor, all / any on bool
for cid, body in [
    ("bool_component_copy", "bool3 r = bb; r.x = bb.y;"),
    ("bool_component_int", "bool3 r = bb; r.x = 1;"),
    ("swz_decrement", "float3 r = a; r.x--;"),
    ("swz2_increment", "float3 r = a; r.xy++;"),
    ("mat_elem_increment", "float3x3 r = m; r._11++;"),
]:
    H("swizzle", cid, body)
for cid, body in [
    ("vec_from_mat22_cast", "float2x2 k = a4; float4 r = (float4)k;"),
    ("vec_from_mat22_ctor", "float2x2 k = a4; float4 r = float4(k);"),
    ("vec3_from_mat22", "float2x2 k = a4; float3 r = k;"),
    ("ctor_half_scalar_mix", "float3 r = float3(h.xy, s);"),
    ("ctor_half_target", "half4 r = half4(a2, h.xy);"),
]:
    H("ctor", cid, body)
for cid, body in [
    ("s_any_bool", "bool r = any(s > 0.0);"),
]:
    H("scalar", cid, body)

# b[i] writes; matrices inside constructor lists
for cid, body in [
    ("bool_index_write", "bool3 r = bb; r[1] = true;"),
    ("bool_index_copy", "bool3 r = bb; r[1] = bb[0];"),
]:
    H("swizzle", cid, body)
for cid, body in [
    ("mat_ctor_mat_scalars", "float2x2 k = a4; float3x3 r = float3x3(k, s, s, s, s, s);"),
    ("vec_ctor_scalar_mat", "float2x2 k = a4; float4 r = float4(s, k);"),
]:
    H("ctor", cid, body)

# 1-dimension matrices (1xN, Nx1, 1x1) and matrix<bool, R, C>
for cid, body in [
    ("mat13_ctor_scalars", "float1x3 r = float1x3(1.0, 2.0, 3.0);"),
    ("mat31_ctor_scalars", "float3x1 r = float3x1(1.0, 2.0, 3.0);"),
    ("mat11_ctor_scalar", "float1x1 r = 2.0;"),
    ("mat13_from_vec3", "float1x3 r = a;"),
    ("mat31_from_vec3", "float3x1 r = a;"),
    ("vec3_from_mat13", "float1x3 k = a; float3 r = k;"),
    ("vec3_from_mat31", "float3x1 k = a; float3 r = k;"),
    ("scalar_from_mat11", "float1x1 k = s; float r = k;"),
    ("mat13_cast_trunc", "float1x3 r = (float1x3)m;"),
    ("mat31_cast_trunc", "float3x1 r = (float3x1)m;"),
    ("mat11_cast_trunc", "float1x1 r = (float1x1)m;"),
    ("mat13_to_mat31_err", "float1x3 k = a; float3x1 r = k;"),
    ("mat_bool_template", "matrix<bool, 1, 3> r = bool1x3(true, false, true);"),
    ("bool3_from_bool1x3", "bool1x3 k = bool1x3(true, false, true); bool3 r = k;"),
    ("bool1x1_to_bool", "bool1x1 k = true; bool r = k;"),
]:
    H("ctor", cid, body)
for cid, body in [
    ("mat13_elem", "float1x3 k = a; float r = k._m02 + k._13;"),
    ("mat31_elem", "float3x1 k = a; float r = k._m20 + k._31;"),
    ("mat13_index", "float1x3 k = a; float3 r = k[0];"),
    ("mat31_index", "float3x1 k = a; float1 r = k[0];"),
]:
    H("swizzle", cid, body)
for cid, body in [
    ("mat13_add_vec3", "float1x3 k = a; float1x3 r = k + b;"),
    ("vec3_add_mat31", "float3x1 k = a; float3 r = b + k;"),
    ("mat11_add_scalar", "float1x1 k = s; float1x1 r = k + 2.0;"),
    ("mat31_cmp_scalar", "float3x1 k = a; bool3x1 r = k < 1.0;"),
    ("mul_m13_v3", "float1x3 k = a; float1 r = mul(k, b);"),
    ("mul_v3_m31", "float3x1 k = a; float1 r = mul(b, k);"),
    ("mul_v1_m13", "float1x3 k = a; float1 v = s; float3 r = mul(v, k);"),
    ("mul_m31_v1", "float3x1 k = a; float1 v = s; float3 r = mul(k, v);"),
    ("mul_m31_m13", "float3x1 k = a; float1x3 p = b; float3x3 r = mul(k, p);"),
    ("mul_m13_m31", "float1x3 k = a; float3x1 p = b; float1x1 r = mul(k, p);"),
    ("mul_m33_m31", "float3x1 k = a; float3x1 r = mul(m, k);"),
    ("mul_s_m13", "float1x3 k = a; float1x3 r = mul(s, k);"),
]:
    H("operator", cid, body)
for cid, body in [
    ("m_transpose_13", "float1x3 k = a; float3x1 r = transpose(k);"),
    ("m_det_11", "float1x1 k = s; float r = determinant(k);"),
    ("m_sqrt_31", "float3x1 k = a; float3x1 r = sqrt(k);"),
    ("m_isnan_31", "float3x1 k = a; bool3x1 r = isnan(k);"),
]:
    H("matrix_fn", cid, body)
for cid, body in [
    ("int_mat31_uint_scalar", "int3x1 k = ia; uint3x1 r = k * 2u;"),
    ("int_mat31_bit_and", "int3x1 k = ia; uint3x1 r = k & 1u;"),
    ("int_mat31_abs", "int3x1 k = ia; int3x1 r = abs(k);"),
]:
    H("int", cid, body)

# ============================ GLSL ===========================================
for cid, body in [
    ("ctor_scalars", "vec3 r = vec3(1.0, 2.0, 3.0);"),
    ("ctor_int_args", "vec3 r = vec3(1, 2, 3);"),
    ("ctor_vec_scalar", "vec3 r = vec3(a2, 1.0);"),
    ("ctor_scalar_vec", "vec4 r = vec4(1.0, a);"),
    ("ctor_vec_vec", "vec4 r = vec4(a2, b2);"),
    ("ctor_scalar_vec_scalar", "vec4 r = vec4(s, a2, t);"),
    ("ctor_single_scalar", "vec3 r = vec3(s);"),
    ("ctor_too_many", "vec3 r = vec3(a2, b2);"),
    ("ctor_too_few", "vec3 r = vec3(a2);"),
    ("ctor_from_wider", "vec3 r = vec3(a4);"),
    ("implicit_splat_var", "vec3 r = s;"),
    ("implicit_splat_lit", "vec3 r = 1.0;"),
    ("assign_splat", "vec3 r = a; r = 0.0;"),
    ("brace_init", "vec3 r = {1.0, 2.0, 3.0};"),
    ("implicit_trunc_init", "vec3 r = a4;"),
    ("implicit_widen", "vec4 r = a;"),
    ("int_lit_suffix_f", "vec3 r = a * 2.0f;"),
    ("half_explicit", "f16vec3 r = f16vec3(a);"),
    ("half_implicit_from_float", "f16vec3 r = a;"),
    ("float_from_half_implicit", "vec3 r = h;"),
    ("half_times_float", "vec3 r = h * a;"),
    ("bvec_from_vec", "bvec3 r = bvec3(a);"),
    ("vec_from_bvec", "vec3 r = vec3(bb);"),
    ("vec_from_bvec_implicit", "vec3 r = bb;"),
    ("bvec_ctor", "bvec3 r = bvec3(true, false, true);"),
    ("mat_ctor_scalars", "mat2 r = mat2(1.0, 2.0, 3.0, 4.0);"),
    ("mat_ctor_cols", "mat3 r = mat3(a, b, c);"),
    ("mat_ctor_mixed", "mat2 r = mat2(a2, 3.0, 4.0);"),
    ("mat_ctor_single_scalar", "mat3 r = mat3(s);"),
    ("mat_ctor_two_scalars", "mat2 r = mat2(1.0, 2.0);"),
    ("mat_implicit_splat", "mat3 r = s;"),
    ("mat_from_bigger", "mat3 r = mat3(m4);"),
    ("mat_from_smaller", "mat4 r = mat4(m);"),
    ("mat_implicit_trunc", "mat2 r = m;"),
    ("mat_from_vec4", "mat2 r = mat2(a4);"),
    ("mat_nonsquare_ctor", "mat2x3 r = mat2x3(a, b);"),
    ("half_mat", "f16mat3 r = f16mat3(m);"),
    ("cast_c_style", "vec3 r = (vec3)a4;"),
]:
    G("ctor", cid, body)

for cid, body in [
    ("swz_xy", "vec2 r = a.xy;"),
    ("swz_zyx", "vec3 r = a.zyx;"),
    ("swz_rgb", "vec3 r = a4.rgb;"),
    ("swz_stp", "vec3 r = a4.stp;"),
    ("swz_dup", "vec3 r = a.xxx;"),
    ("swz_mixed_sets", "vec2 r = a.xg;"),
    ("swz_out_of_range", "float r = a2.z;"),
    ("swz_write", "vec3 r = a; r.xy = b2;"),
    ("swz_write_dup", "vec3 r = a; r.xx = b2;"),
    ("swz_write_stpq", "vec3 r = a; r.st = b2;"),
    ("swz_compound", "vec3 r = a; r.yz += b2;"),
    ("swz_on_scalar", "vec3 r = s.xxx;"),
    ("swz_nested", "vec2 r = a.xy.yx;"),
    ("swz_of_expr", "vec2 r = (a + b).xy;"),
    ("swz_component_arg", "float r = max(a.x, b.y);"),
    ("index_read", "float r = a[1];"),
    ("index_write", "vec3 r = a; r[1] = 2.0;"),
    ("length_method", "int r = a.length();"),
    ("mat_length_method", "int r = m.length();"),
    ("swz_length_method", "int r = a.xy.length() + a.zyxx.length();"),
    ("swz1_length_method_err", "int r = a.x.length();"),
    ("comp_assign_uint_err", "ivec3 r = ia; r.x = 2u;"),
    ("comp_assign_uint_comp_err", "ivec3 r = ia; r.x = ua.x;"),
    ("comp_add_float_err", "ivec3 r = ia; r.x += 2.5;"),
    ("comp_add_uint_err", "ivec3 r = ia; r.x += 2u;"),
    ("comp_mul_float_var_err", "ivec3 r = ia; r.x *= s;"),
    ("ucomp_assign_int", "uvec3 r = ua; r.x = 2; r.y += 2;"),
    ("comp_step_int", "ivec3 r = ia; r.x++; r.x -= ka;"),
    ("mat_col", "vec3 r = m[0];"),
    ("mat_elem", "float r = m[0][1];"),
    ("mat_col_swz", "vec2 r = m[0].xy;"),
    ("mat_write_col", "mat3 r = m; r[1] = a;"),
    ("mat_hlsl_elem", "float r = m._m00;"),
    ("bvec_component", "bool r = bb.x;"),
    ("bvec_index", "bool r = bb[1];"),
]:
    G("swizzle", cid, body)

for cid, body in [
    ("add", "vec3 r = a + b;"),
    ("sub", "vec3 r = a - b;"),
    ("mul", "vec3 r = a * b;"),
    ("div", "vec3 r = a / b;"),
    ("vec_times_scalar", "vec3 r = a * s;"),
    ("scalar_times_vec", "vec3 r = s * a;"),
    ("vec_times_int", "vec3 r = a * 2;"),
    ("vec_plus_lit", "vec3 r = a + 1.0;"),
    ("neg", "vec3 r = -a;"),
    ("unary_plus", "vec3 r = +a;"),
    ("mod_op", "vec3 r = a % b;"),
    ("size_mismatch", "vec3 r = a + a4;"),
    ("cmp_eq", "bool r = a == b;"),
    ("cmp_ne", "bool r = a != b;"),
    ("cmp_lt", "bool r = a < b;"),
    ("if_vector_eq", "vec3 r = a; if (a == b) { r = b; }"),
    ("bvec_eq", "bool r = bb == bb;"),
    ("logical_not_bvec", "bvec3 r = !bb;"),
    ("logical_and_bvec", "bool r = bb && bb;"),
    ("ternary_scalar_cond", "vec3 r = s > 0.0 ? a : b;"),
    ("ternary_bvec_cond", "vec3 r = bb ? a : b;"),
    ("compound_add", "vec3 r = a; r += b;"),
    ("compound_mul_scalar", "vec3 r = a; r *= s;"),
    ("increment", "vec3 r = a; r++;"),
    ("mat_mul", "mat3 r = m * n;"),
    ("mat_vec", "vec3 r = m * a;"),
    ("vec_mat", "vec3 r = a * m;"),
    ("mat_add", "mat3 r = m + n;"),
    ("mat_scalar", "mat3 r = m * s;"),
    ("scalar_mat", "mat3 r = s * m;"),
    ("mat_neg", "mat3 r = -m;"),
    ("mat_div", "mat3 r = m / n;"),
    ("mat_eq", "bool r = m == n;"),
    ("mat_lt", "bool r = m[0][0] < n[0][0];"),
    ("mat_nonsquare_mul", "mat3 r = m23 * m32;"),
    ("mat_shape_mismatch", "mat3 r = m * m23;"),
    ("mat_compound_mul", "mat3 r = m; r *= n;"),
    ("vec_compound_mat", "vec3 r = a; r *= m;"),
    ("mat_vec_size_mismatch", "vec3 r = m * a4;"),
]:
    G("operator", cid, body)

UN_G = ["abs", "acos", "acosh", "asin", "asinh", "atan", "atanh", "ceil", "cos", "cosh", "degrees",
        "exp", "exp2", "floor", "fract", "inversesqrt", "log", "log2", "normalize", "radians",
        "round", "roundEven", "sign", "sin", "sinh", "sqrt", "tan", "tanh", "trunc"]
for f in UN_G:
    G("intrinsic", f"v_{f}", f"vec3 r = {f}(a);")
for cid, body in [
    ("v_atan_yx", "vec3 r = atan(a, b);"),
    ("v_clamp", "vec3 r = clamp(a, b, c);"),
    ("v_clamp_scalar", "vec3 r = clamp(a, 0.0, 1.0);"),
    ("v_cross", "vec3 r = cross(a, b);"),
    ("v_distance", "float r = distance(a, b);"),
    ("v_dot", "float r = dot(a, b);"),
    ("v_faceforward", "vec3 r = faceforward(a, b, c);"),
    ("v_fma", "vec3 r = fma(a, b, c);"),
    ("v_isinf", "bvec3 r = isinf(a);"),
    ("v_isnan", "bvec3 r = isnan(a);"),
    ("v_length", "float r = length(a);"),
    ("v_max", "vec3 r = max(a, b);"),
    ("v_max_scalar", "vec3 r = max(a, 0.0);"),
    ("v_min", "vec3 r = min(a, b);"),
    ("v_mix", "vec3 r = mix(a, b, c);"),
    ("v_mix_scalar", "vec3 r = mix(a, b, 0.5);"),
    ("v_mix_bvec", "vec3 r = mix(a, b, bb);"),
    ("v_mod", "vec3 r = mod(a, b);"),
    ("v_mod_scalar", "vec3 r = mod(a, 2.0);"),
    ("v_modf", "vec3 ip; vec3 r = modf(a, ip);"),
    ("v_pow", "vec3 r = pow(a, b);"),
    ("v_reflect", "vec3 r = reflect(a, b);"),
    ("v_refract", "vec3 r = refract(a, b, 0.5);"),
    ("v_smoothstep", "vec3 r = smoothstep(a, b, c);"),
    ("v_smoothstep_scalar", "vec3 r = smoothstep(0.0, 1.0, a);"),
    ("v_step", "vec3 r = step(a, b);"),
    ("v_step_scalar", "vec3 r = step(0.5, a);"),
    ("v_lessThan", "bvec3 r = lessThan(a, b);"),
    ("v_lessThanEqual", "bvec3 r = lessThanEqual(a, b);"),
    ("v_greaterThan", "bvec3 r = greaterThan(a, b);"),
    ("v_greaterThanEqual", "bvec3 r = greaterThanEqual(a, b);"),
    ("v_equal", "bvec3 r = equal(a, b);"),
    ("v_notEqual", "bvec3 r = notEqual(a, b);"),
    ("v_any", "bool r = any(bb);"),
    ("v_all", "bool r = all(bb);"),
    ("v_not", "bvec3 r = not(bb);"),
    ("v_all_numeric", "bool r = all(a);"),
    ("v_frexp", "ivec3 e; vec3 r = frexp(a, e);"),
    ("v_ldexp", "vec3 r = ldexp(a, ivec3(1));"),
    ("h_lerp", "vec3 r = lerp(a, b, c);"),
    ("h_frac", "vec3 r = frac(a);"),
    ("h_saturate", "vec3 r = saturate(a);"),
    ("h_rsqrt", "vec3 r = rsqrt(a);"),
    ("h_fmod", "vec3 r = fmod(a, b);"),
    ("h_atan2", "vec3 r = atan2(a, b);"),
    ("h_mul", "mat3 r = mul(m, n);"),
    ("h_isfinite", "bvec3 r = isfinite(a);"),
    ("half_mix", "f16vec3 r = mix(h, h, float16_t(0.5));"),
    ("half_sqrt", "f16vec3 r = sqrt(h);"),
    ("half_dot", "float16_t r = dot(h, h);"),
]:
    G("intrinsic", cid, body)

for cid, body in [
    ("s_abs", "float r = abs(s);"),
    ("s_sqrt", "float r = sqrt(s);"),
    ("s_max", "float r = max(s, t);"),
    ("s_max_lit", "float r = max(s, 0.0);"),
    ("s_clamp", "float r = clamp(s, 0.0, 1.0);"),
    ("s_mix", "float r = mix(s, t, 0.5);"),
    ("s_mix_bool", "float r = mix(s, t, true);"),
    ("s_fract", "float r = fract(s);"),
    ("s_pow", "float r = pow(s, t);"),
    ("s_sign", "float r = sign(s);"),
    ("s_step", "float r = step(s, t);"),
    ("s_smoothstep", "float r = smoothstep(0.0, 1.0, s);"),
    ("s_round", "float r = round(s);"),
    ("s_isnan", "bool r = isnan(s);"),
    ("s_dot", "float r = dot(s, t);"),
    ("s_length", "float r = length(s);"),
    ("s_atan_yx", "float r = atan(s, t);"),
    ("s_mod", "float r = mod(s, t);"),
    ("s_inversesqrt", "float r = inversesqrt(s);"),
    ("s_modf", "float ip; float r = modf(s, ip);"),
    ("s_normalize", "float r = normalize(s);"),
    ("s_component", "float r = sqrt(a.x) + fract(a.y);"),
    ("s_double_lit_max", "float r = max(1.0, 2.0);"),
]:
    G("scalar", cid, body)

for cid, body in [
    ("m_transpose", "mat3 r = transpose(m);"),
    ("m_transpose_nonsquare", "mat3x2 r = transpose(m23);"),
    ("m_determinant", "float r = determinant(m);"),
    ("m_inverse", "mat3 r = inverse(m);"),
    ("m_compmult", "mat3 r = matrixCompMult(m, n);"),
    ("m_outer", "mat3 r = outerProduct(a, b);"),
    ("m_outer_nonsquare", "mat2x3 r = outerProduct(a, b2);"),
    ("m_abs_err", "mat3 r = abs(m);"),
    ("m_sin_err", "mat3 r = sin(m);"),
    ("m_max_err", "mat3 r = max(m, n);"),
]:
    G("matrix_fn", cid, body)

# int / uint vectors
for cid, body in [
    ("ivec3", "ivec3 r = ivec3(1, 2, 3);"),
    ("uint", "uint r = 1u;"),
    ("ivec_splat_ctor", "ivec3 r = ivec3(5);"),
    ("ivec_splat_implicit", "ivec3 r = 5;"),
    ("ivec_ctor_mixed", "ivec4 r = ivec4(ia.xy, 2, ka);"),
    ("ivec_from_vec", "ivec3 r = ivec3(a);"),
    ("ivec_from_vec_implicit", "ivec3 r = a;"),
    ("vec_from_ivec", "vec3 r = vec3(ia);"),
    ("vec_from_ivec_implicit", "vec3 r = ia;"),
    ("uvec_from_ivec", "uvec3 r = uvec3(ia);"),
    ("uvec_from_ivec_implicit", "uvec3 r = ia;"),
    ("ivec_from_uvec_implicit", "ivec3 r = ua;"),
    ("ivec_from_bvec", "ivec3 r = ivec3(bb);"),
    ("bvec_from_ivec", "bvec3 r = bvec3(ia);"),
    ("ivec_arith", "ivec3 r = ia + ib * 2 - ka;"),
    ("ivec_div_mod", "ivec3 r = ia / ib + ia % ib;"),
    ("ivec_bitwise", "ivec3 r = (ia & ib) | (ia ^ ~ib);"),
    ("ivec_shift_scalar", "ivec3 r = ia << 2;"),
    ("ivec_shift_uvec", "ivec3 r = ia >> ua;"),
    ("ivec_shift_scalar_lhs", "ivec3 r = ka << ia;"),
    ("ivec_compound", "ivec3 r = ia; r += ib; r %= 3; r <<= 1; r &= ib;"),
    ("uvec_negate", "uvec3 r = -ua;"),
    ("ivec_increment", "ivec3 r = ia; r++; r.x--;"),
    ("ivec_not", "bvec3 r = !ia;"),
    ("ivec_relational", "bool r = ia < ib;"),
    ("ivec_less_than", "bvec3 r = lessThan(ia, ib);"),
    ("ivec_equal", "bool r = ia == ib;"),
    ("ivec_swizzle", "ivec2 r = ia.zx;"),
    ("ivec_swizzle_write", "ivec3 r = ia; r.yz = ib.xx;"),
    ("ivec_times_float", "vec3 r = ia * 2.5;"),
    ("ivec_plus_uvec", "uvec3 r = ia + ua;"),
    ("ivec_plus_vec", "vec3 r = ia + a;"),
    ("ivec_component_float", "ivec3 r = ia; r.x = 2.5;"),
    ("ivec_abs_sign", "ivec3 r = abs(ia) + sign(ia);"),
    ("ivec_min_max", "ivec3 r = max(min(ia, ib), 0);"),
    ("ivec_clamp", "ivec3 r = clamp(ia, 0, 5);"),
    ("ivec_mix_bvec", "ivec3 r = mix(ia, ib, bb);"),
    ("ivec_dot", "int r = dot(ia, ib);"),
    ("ivec_sqrt", "vec3 r = sqrt(ia);"),
    ("ivec_scalar_max", "int r = max(ia.x, ka);"),
    ("floatBitsToInt", "ivec3 r = floatBitsToInt(a);"),
    ("floatBitsToUint", "uvec3 r = floatBitsToUint(a);"),
    ("intBitsToFloat", "vec3 r = intBitsToFloat(ia);"),
    ("uintBitsToFloat", "vec3 r = uintBitsToFloat(ua);"),
    ("intBitsToFloat_uvec", "vec3 r = intBitsToFloat(ua);"),
    ("bitCount", "int r = bitCount(1);"),
    ("bitCount_vec", "ivec3 r = bitCount(ia) + bitCount(ua);"),
    ("bitCount_to_uvec", "uvec3 r = bitCount(ua);"),
    ("bitCount_float", "ivec3 r = bitCount(a);"),
    ("findMSB", "ivec3 r = findMSB(ia) + findMSB(ua);"),
    ("findLSB", "ivec3 r = findLSB(ua);"),
    ("bitfieldReverse", "ivec3 r = bitfieldReverse(ia);"),
    ("bitfieldExtract", "ivec3 r = bitfieldExtract(ia, 4, ka);"),
    ("bitfieldExtract_uint_offset", "ivec3 r = bitfieldExtract(ia, 4u, 2);"),
    ("bitfieldExtract_scalar", "uint r = bitfieldExtract(7u, 1, 2);"),
    ("bitfieldInsert", "uvec3 r = bitfieldInsert(ua, ua.yzx, 3, 4);"),
    ("uaddCarry", "uvec3 cy; uvec3 r = uaddCarry(ua, ua, cy);"),
    ("uaddCarry_ivec", "ivec3 cy; ivec3 r = uaddCarry(ia, ia, cy);"),
    ("usubBorrow", "uvec3 cy; uvec3 r = usubBorrow(ua, ua, cy);"),
    ("umulExtended", "uvec3 hi, lo; umulExtended(ua, ua, hi, lo);"),
    ("imulExtended", "ivec3 hi, lo; imulExtended(ia, ia, hi, lo);"),
    ("uaddCarry_scalar", "uint cy; uint r = uaddCarry(1u, 2u, cy);"),
    ("hlsl_countbits", "uvec3 r = countbits(ua);"),
]:
    G("int", cid, body)

# 16- and 64-bit integers
for cid, body in [
    ("i16vec_ctor", "i16vec3 r = i16vec3(1, 2, 3);"),
    ("i16_plus_int", "ivec3 r = sa + ia;"),
    ("i16_plus_u16", "u16vec3 r = sa + sb;"),
    ("u16_plus_int", "ivec3 r = sb + ia;"),
    ("uint_plus_i64", "i64vec3 r = ua + la;"),
    ("i64_plus_u64", "u64vec3 r = la + lb;"),
    ("i64_plus_float", "vec3 r = la + a;"),
    ("i16_from_int", "i16vec3 r = ia;"),
    ("int_from_i16", "ivec3 r = sa;"),
    ("float_from_i16", "vec3 r = sa;"),
    ("float_from_i64", "vec3 r = la;"),
    ("i64_shift", "i64vec3 r = la << 3;"),
    ("i64_less_than", "bvec3 r = lessThan(la, la);"),
    ("i64_abs_min", "i64vec3 r = abs(la) + min(la, la);"),
    ("i16_times_int_literal", "i16vec3 r = sa * 2;"),
    ("i16_plus_f16", "f16vec3 r = sa + h;"),
    ("i16_bitCount", "i16vec3 r = bitCount(sa) + findMSB(sb) + findLSB(sa);"),
    ("i64_bitCount", "i64vec3 r = bitCount(la) + findMSB(lb) + findLSB(la);"),
    ("u16_bitCount_scalar", "int16_t r = bitCount(sb.x);"),
    ("i16_bitfield", "ivec3 r = bitfieldExtract(sa, 1, 2) + bitfieldReverse(sb) + bitfieldInsert(sa, sb, 1, 2);"),
    ("i16_bitfield_to_i16", "i16vec3 r = bitfieldExtract(sa, 1, 2);"),
    ("i64_bitfield", "i64vec3 r = bitfieldExtract(la, 1, 2);"),
    ("int_uint_bitfieldInsert", "uvec3 r = bitfieldInsert(ia, ua, 1, 2);"),
    ("i16_intBitsToFloat", "vec3 r = intBitsToFloat(sa) + uintBitsToFloat(ia);"),
    ("int_floatBitsToInt", "ivec3 r = floatBitsToInt(ia);"),
    ("float16BitsToInt16", "i16vec3 r = float16BitsToInt16(h) + i16vec3(float16BitsToUint16(h));"),
    ("int16BitsToFloat16", "f16vec3 r = int16BitsToFloat16(sa) + uint16BitsToFloat16(sb) + uint16BitsToFloat16(sa);"),
    ("u16_int16BitsToFloat16", "f16vec3 r = int16BitsToFloat16(sb);"),
    ("packFloat2x16", "uint r = packFloat2x16(h.xy);"),
    ("unpackFloat2x16", "f16vec2 r = unpackFloat2x16(ka);"),
    ("packInt2x16", "int r = packInt2x16(sa.xy) + int(packUint2x16(sb.xy)) + int(packUint2x16(sa.yz));"),
    ("unpackInt2x16", "i16vec2 r = unpackInt2x16(ka) + i16vec2(unpackUint2x16(ka));"),
    ("packInt4x16", "int64_t r = packInt4x16(sa.xyzx) + int64_t(packUint4x16(sb.xyzx));"),
    ("unpackInt4x16", "i16vec4 r = unpackInt4x16(la.x) + unpackInt4x16(ua.x) + i16vec4(unpackUint4x16(ka));"),
    ("packInt2x32", "int64_t r = packInt2x32(ia.xy) + packInt2x32(sa.xy) + int64_t(packUint2x32(ua.xy));"),
    ("unpackInt2x32", "ivec2 r = unpackInt2x32(la.x) + ivec2(unpackUint2x32(lb.x));"),
    ("u64_unpackInt2x32", "ivec2 r = unpackInt2x32(lb.x);"),
    ("u16_packInt2x16", "int r = packInt2x16(sb.xy);"),
    ("vec2_packFloat2x16", "uint r = packFloat2x16(a2);"),
    ("u64_uaddCarry", "u64vec3 c; u64vec3 r = uaddCarry(lb, lb, c);"),
    ("i16_times_int16", "i16vec3 r = sa * int16_t(2);"),
    ("u16_times_int_literal", "u16vec3 r = sb * 2;"),
    ("u16_times_int_to_int", "ivec3 r = sb * 2;"),
    ("ivec_times_uint_literal", "ivec3 r = ia * 2u;"),
    ("ivec_times_uint_to_uint", "uvec3 r = ia * 2u + (ia & 1u) + (2u - ia);"),
    ("i64_times_uint_literal", "i64vec3 r = la * 2u;"),
    ("i16_mul_assign_int", "i16vec3 r = sa; r *= 2;"),
    ("uvec_mul_assign_int", "uvec3 r = ua; r *= 2;"),
    ("i16_shift_int", "i16vec3 r = sa << 2;"),
    ("i16_plus_int_component", "ivec3 r = sa + ia.x;"),
    ("uvec_plus_int_component", "uvec3 r = ua + ia.x;"),
    ("vec_times_int_component", "vec3 r = a * ia.x;"),
    ("ivec_times_float_component", "vec3 r = ia * a.x;"),
    ("i16_min_int_literal", "i16vec3 r = min(sa, 2);"),
    ("i16_min_to_int", "ivec3 r = min(sa, 2) + clamp(sb, 0, 5);"),
    ("ivec_clamp_uint", "ivec3 r = clamp(ia, 0u, 5u);"),
    ("ivec_clamp_to_uint", "uvec3 r = clamp(ia, 0, 5u) + max(ia, 2u);"),
    ("i64_min_int_literal", "i64vec3 r = min(la, 2) + max(la, 2u);"),
]:
    G("width", cid, body)

# packing
for cid, body in [
    ("packHalf2x16", "uint r = packHalf2x16(a2);"),
    ("packHalf2x16_vec3", "uint r = packHalf2x16(a);"),
    ("unpackHalf2x16", "vec2 r = unpackHalf2x16(1u);"),
    ("unpackHalf2x16_int", "vec2 r = unpackHalf2x16(ka);"),
    ("packUnorm2x16", "uint r = packUnorm2x16(a2);"),
    ("packSnorm2x16", "uint r = packSnorm2x16(a2);"),
    ("packUnorm4x8", "uint r = packUnorm4x8(a4);"),
    ("packSnorm4x8", "uint r = packSnorm4x8(a4);"),
    ("packUnorm4x8_vec3", "uint r = packUnorm4x8(a);"),
    ("unpackUnorm2x16", "vec2 r = unpackUnorm2x16(ua.x);"),
    ("unpackSnorm2x16", "vec2 r = unpackSnorm2x16(ua.y);"),
    ("unpackUnorm4x8", "vec4 r = unpackUnorm4x8(ua.z);"),
    ("unpackSnorm4x8", "vec4 r = unpackSnorm4x8(1u);"),
    ("unpack_float_arg", "vec2 r = unpackHalf2x16(s);"),
    ("hlsl_f32tof16", "uint r = f32tof16(s);"),
]:
    G("pack", cid, body)

# double vectors and matrices
for cid, body in [
    ("dvec3_ctor", "dvec3 r = dvec3(a);"),
    ("f64vec3_alias", "f64vec3 r = f64vec3(1.0, 2.0, 3.0);"),
    ("float64_t_alias", "float64_t r = ds;"),
    ("dvec_from_vec_implicit", "dvec3 r = a;"),
    ("vec_from_dvec_implicit", "vec3 r = da;"),
    ("dvec_from_ivec_implicit", "dvec3 r = ia;"),
    ("dvec_from_i16vec_implicit", "dvec3 r = sa;"),
    ("dvec_from_i64vec_implicit", "dvec3 r = la;"),
    ("dvec_from_u64vec_implicit", "dvec3 r = lb;"),
    ("dvec_from_f16vec_explicit", "dvec3 r = dvec3(h);"),
    ("dvec_from_bvec", "dvec3 r = dvec3(bb);"),
    ("dmat_ctor", "dmat3 r = dmat3(da, db, dc);"),
    ("f64mat_alias", "f64mat3 r = dm;"),
    ("dmat_from_mat_implicit", "dmat3 r = m;"),
    ("mat_from_dmat_implicit", "mat3 r = dm;"),
    ("mat_from_dmat_explicit", "mat3 r = mat3(dm);"),
    ("dvec_arith", "dvec3 r = da + db * 2.0 - ds;"),
    ("dvec_plus_vec", "dvec3 r = da + a;"),
    ("dvec_plus_i64vec", "dvec3 r = da + la;"),
    ("dvec_add_assign_vec", "dvec3 r = da; r += a;"),
    ("vec_add_assign_dvec_err", "vec3 r = a; r += da;"),
    ("dvec_eq_vec", "bool r = da == a;"),
    ("dmat_ops", "dmat3 r = dm + m; dmat3 p = dm * m + m * dm;"),
    ("dmat_vec_mixed", "dvec3 r = dm * a + a * dm + m * da + da * m;"),
    ("dmat_compound_mat", "dmat3 r = dm; r += m; r *= m;"),
    ("mat_compound_dmat_err", "mat3 r = m; r += dm;"),
    ("dmat_eq_mat", "bool r = dm == m;"),
    ("dmat_fns", "double d = determinant(dm); dmat3 r = inverse(dm) + transpose(dm) + matrixCompMult(dm, m) + outerProduct(da, a);"),
    ("dvec_native_fns", "dvec3 r = abs(da) + sign(da) + floor(da) + ceil(da) + trunc(da) + round(da) + roundEven(da) + fract(da) + mod(da, a) + min(da, a) + max(da, a) + clamp(da, s, dt) + mix(da, a, dt) + mix(da, a, bb) + step(a, da) + smoothstep(a, b, dc) + sqrt(da) + inversesqrt(da) + fma(da, a, dc);"),
    ("dvec_geom_fns", "double d = dot(da, a) + length(da) + distance(da, a); dvec3 v = cross(da, a) + normalize(da) + reflect(da, a) + refract(da, a, s) + faceforward(da, a, b);"),
    ("dvec_cmp_fns", "bvec3 r = equal(da, a); bvec3 q = lessThan(da, a);"),
    ("dvec_modf_frexp_ldexp", "dvec3 ip; ivec3 e; dvec3 r = modf(da, ip) + frexp(da, e) + ldexp(da, ia);"),
    ("dvec_classify", "bvec3 r = isnan(da); bvec3 q = isinf(da);"),
    ("dvec_sin_err", "dvec3 r = sin(da);"),
    ("dvec_exp_err", "dvec3 r = exp(da);"),
    ("dvec_pow_err", "dvec3 r = pow(da, db);"),
    ("dvec_radians_err", "dvec3 r = radians(da);"),
    ("dvec_asinh_err", "dvec3 r = asinh(da);"),
    ("double_pack_unpack", "double r = packDouble2x32(ua.xy) + packDouble2x32(ia.xy); uvec2 u = unpackDouble2x32(ds) + unpackDouble2x32(s);"),
    ("double_bitcasts", "i64vec3 i = doubleBitsToInt64(da) + doubleBitsToInt64(a); u64vec3 u = doubleBitsToUint64(da); dvec3 d = int64BitsToDouble(la) + int64BitsToDouble(ia) + uint64BitsToDouble(lb);"),
    ("double_bitcasts_scalar", "int64_t i = doubleBitsToInt64(ds); double d = int64BitsToDouble(la.x);"),
    ("double_scalar_fns", "double r = abs(ds) + floor(ds) + sqrt(ds) + inversesqrt(ds) + fract(ds) + mod(ds, dt) + mix(ds, dt, 0.5) + step(0.5, ds) + smoothstep(0.0, 1.0, ds) + fma(ds, dt, ds) + min(ds, 2) + max(1.0, 2.0);"),
]:
    G("double", cid, body)

for cid, body in [
    ("oos_double", "double r = 1.0lf;"),
]:
    G("out_of_scope", cid, body)

# boundaries found while checking the constructor and operator additions
for cid, body in [
    ("ctor_vec2_unused_arg", "vec2 r = vec2(a2, s);"),
    ("ctor_s_v2", "vec2 r = vec2(s, a2);"),
    ("ctor_v3_v3", "vec4 r = vec4(a, a);"),
    ("ctor_s_v4", "vec4 r = vec4(s, a4);"),
    ("ctor_v2_v2_s", "vec3 r = vec3(a2, a2, s);"),
    ("ctor_four_scalars", "vec3 r = vec3(s, s, s, s);"),
    ("ctor_bool_arg", "vec3 r = vec3(a2, true);"),
    ("ctor_half_vec", "vec4 r = vec4(a2, h.xy);"),
    ("mat_ctor_v3_v3", "mat2 r = mat2(a, a);"),
    ("mat_ctor_v4_s", "mat2 r = mat2(a4, s);"),
    ("mat_ctor_v3_s", "mat2 r = mat2(a, s);"),
    ("mat_ctor_v4_v4_s", "mat3 r = mat3(a4, a4, s);"),
    ("mat_implicit_from_vec4", "mat2 r = a4;"),
    ("mat_brace_mixed", "mat2 r = {a2, 3.0, 4.0};"),
    ("vec_from_mat", "vec4 r = vec4(mat2(a4));"),
    ("bvec_assign_scalar", "bvec3 r = bb; r = false;"),
]:
    G("ctor", cid, body)
for cid, body in [
    ("bvec_component_write", "bvec3 r = bb; r.x = true;"),
]:
    G("swizzle", cid, body)
for cid, body in [
    ("swz_increment", "vec3 r = a; r.x++;"),
]:
    G("swizzle", cid, body)
for cid, body in [
    ("bvec_unary_plus", "bvec3 r = +bb;"),
    ("decrement_prefix", "vec3 r = a; --r;"),
    ("mat_increment", "mat3 r = m; r++;"),
    ("mat_unary_plus", "mat3 r = +m;"),
    ("mat_compound_vec", "mat3 r = m; r *= a;"),
    ("vec_mod_assign", "vec3 r = a; r %= 2.0;"),
]:
    G("operator", cid, body)
for cid, body in [
    ("s_reflect", "float r = reflect(s, t);"),
    ("s_refract", "float r = refract(s, t, 0.5);"),
    ("s_faceforward", "float r = faceforward(s, t, s);"),
]:
    G("scalar", cid, body)

# bool component writes, ++ on components, matrix -> vector, mixed element
# types in a constructor
for cid, body in [
    ("bvec_component_copy", "bvec3 r = bb; r.x = bb.y;"),
    ("swz2_increment", "vec3 r = a; r.xy++;"),
]:
    G("swizzle", cid, body)
for cid, body in [
    ("vec3_from_mat2", "vec3 r = vec3(mat2(a4));"),
    ("vec4_from_mat3", "vec4 r = vec4(m);"),
    ("vec2_from_mat2", "vec2 r = vec2(mat2(a4));"),
    ("vec_from_mat_implicit", "vec4 r = mat2(a4);"),
    ("mat_ctor_half_vec", "mat2 r = mat2(a2, h.xy);"),
    ("ctor_half_target", "f16vec4 r = f16vec4(a2, h.xy);"),
]:
    G("ctor", cid, body)

# b[i] writes; matrices inside constructor lists
for cid, body in [
    ("bvec_index_write", "bvec3 r = bb; r[1] = true;"),
    ("bvec_index_copy", "bvec3 r = bb; r[1] = bb[0];"),
]:
    G("swizzle", cid, body)
for cid, body in [
    ("vec_ctor_scalar_mat", "vec4 r = vec4(s, mat2(a4));"),
    ("vec_ctor_vec_mat", "vec4 r = vec4(a2, mat2(a4));"),
    ("vec_ctor_mat_scalar", "vec4 r = vec4(mat2(a4), s);"),
    ("mat_ctor_mat_list", "mat3 r = mat3(mat2(a4), a4, s);"),
]:
    G("ctor", cid, body)

# ============================ mixed operands =================================
# Systematic: every function of a group on every combination below it, so that
# the choice of cases does not depend on what shader-math accepts.
# --- HLSL
for op, sym in [("add", "+"), ("mul", "*"), ("mod", "%"), ("lt", "<"), ("eq", "==")]:
    res = "bool" if op in ("lt", "eq") else "float"
    H("operator", f"mix_{op}_bool_float", f"{res}3 r = bb {sym} a;")
    if op != "eq":  # in the corpus above
        H("operator", f"mix_{op}_bool_bool", f"{res}3 r = bb {sym} bb;")
    H("operator", f"mix_{op}_bool_lit", f"{res}3 r = bb {sym} 2.0;")
    H("operator", f"mix_{op}_mat_shape", f"{res}2x2 r = ({res}2x2)(m {sym} m4);")
    H("operator", f"mix_{op}_mat_shape_cross", f"{res}2x2 r = ({res}2x2)(m23 {sym} m32);")
    H("operator", f"mix_{op}_mat_vec", f"{res}3x3 r = m {sym} a;")
    H("width", f"mix_{op}_i32_half", f"{res}3 r = ia {sym} h;")
    H("width", f"mix_{op}_trunc_half", f"{res}3 r = h {sym} a4;")
for op, sym in [("add", "+="), ("mul", "*=")]:
    H("operator", f"mix_{op}_assign_bool", f"float3 r = a; r {sym} bb;")
    H("operator", f"mix_{op}_assign_widen", f"float3 r = a; r {sym} a2;")
    H("operator", f"mix_{op}_assign_trunc", f"float3 r = a; r {sym} a4;")
    H("operator", f"mix_{op}_assign_mat_shape", f"float3x3 r = m; r {sym} m4;")
for fn in ["dot", "max", "pow", "fmod", "step", "atan2", "distance", "reflect", "cross"]:
    res = "float" if fn in ("dot", "distance") else "float3"
    for tag, args in [("trunc", "a, a4"), ("trunc_first", "a4, a"), ("bool", "a, bb"), ("int", "a, ia"),
                      ("half", "a, h"), ("half_trunc", "h, a4"), ("scalar", "a, s"), ("half_lit", "h, 2.0")]:
        H("intrinsic", f"mix_{fn}_{tag}", f"{res} r = {fn}({args});")
for fn in ["lerp", "clamp", "smoothstep", "mad"]:
    for tag, args in [("trunc", "a, b, a4"), ("trunc_first", "a4, a, b"), ("bool", "a, b, bb"), ("int", "a, b, ia"),
                      ("half", "a, h, b"), ("half_lit", "h, h, 0.5"), ("scalar", "a, b, s")]:
        H("intrinsic", f"mix_{fn}_{tag}", f"float3 r = {fn}({args});")
for fn in ["abs", "sqrt", "floor", "sign", "saturate"]:
    H("intrinsic", f"mix_{fn}_bool", f"float3 r = {fn}(bb);")
    H("intrinsic", f"mix_{fn}_trunc_result", f"float2 r = {fn}(a);")
for fn in ["max", "pow", "atan2", "step"]:
    for tag, args in [("half_lit", "hs, 1.0"), ("lit_half", "1.0, hs"), ("half_int", "hs, 1"), ("half_float", "hs, s"),
                      ("half_comp_lit", "h.x, 1.0"), ("comp_half", "a.x, hs"), ("int_var", "s, ka"), ("half_int_var", "hs, ka")]:
        H("scalar", f"mix_s_{fn}_{tag}", f"float r = {fn}({args});")
for fn in ["clamp", "lerp", "smoothstep"]:
    for tag, args in [("half_lits", "hs, 0.0, 1.0"), ("half_comp_lits", "h.x, 0.0, 1.0"), ("half_float", "hs, hs, s")]:
        H("scalar", f"mix_s_{fn}_{tag}", f"float r = {fn}({args});")
for tag, body in [("max_mat_shape", "float2x2 r = max(m, m4);"), ("lerp_mat_scalar", "float3x3 r = lerp(m, n, s);"),
                  ("max_mat_scalar", "float3x3 r = max(m, s);"), ("transpose_trunc", "float2x2 r = transpose(m);"),
                  ("determinant_nonsquare", "float r = determinant(m23);"), ("mul_bool_vec", "float3 r = mul(m, bb);"),
                  ("mul_int_vec", "float3 r = mul(m, ia);"), ("mul_half_vec", "float3 r = mul(m, h);"),
                  ("mul_mat4_mat3", "float3x3 r = mul(m4, m);"), ]:
    H("matrix_fn", f"mix_{tag}", body)
for tag, body in [("bool_swz_read", "bool2 r = bb.xy;"), ("bool_swz_yx", "bool2 r = bb.zy;"), ("bool_swz_splat", "bool3 r = bb.xxx;"),
                  ("bool_swz_write", "bool3 r = bb; r.xy = bb.yz;"), ("bool_swz_write_num", "bool3 r = bb; r.xy = a2;"),
                  ("bool_swz_dup_write", "bool3 r = bb; r.xx = bb.xy;"), ("bool_swz_out", "bool2 r = bb.xw;"),
                  ("swz_trunc_init", "float2 r = a4.xyz;"),
                  ("swz_overload", "struct W { int of(float2 v) { return 2; } int of(float3 v) { return 3; } }; W w; int r = w.of(a4.xyz);"), ("swz_widen_init", "float3 r = a4.xy;"),
                  ("swz_write_trunc", "float3 r = a; r.xy = a;"), ("swz_write_scalar", "float3 r = a; r.xy = s;"),
                  ("swz_write_bool", "float3 r = a; r.xy = bb.xy;")]:
    H("swizzle", f"mix_{tag}", body)
for tag, body in [("scalar_from_vec", "float r = a;"), ("scalar_from_swz", "float r = a.xy;"), ("scalar_from_mat", "float r = m;"),
                  ("scalar_from_bool_vec", "bool r = bb;"), ("scalar_assign_vec", "float r = s; r = a;"),
                  ("int_from_vec", "int r = a;"), ("mat_widen", "float4x4 r = m;"), ("mat_cross_trunc", "float2x2 r = m23;"),
                  ("mat_cross_shape", "float3x2 r = m23;"), ("mat_from_half_vec", "float1x3 r = h;"), ("mat_from_bool", "float1x3 r = bb;"),
                  ("mat_int_trunc", "int2x2 r = m;"), ("ctor_bool_mixed", "float4 r = float4(bb, 1.0);"),
                  ("bool_ctor_nums", "bool3 r = bool3(1, 0.0, s);"), ("bool_ctor_vec_num", "bool4 r = bool4(bb, s);"),
                  ("bool_from_int", "bool3 r = ia;"), ("bool_from_half", "bool3 r = h;"), ("half_from_bool", "half3 r = bb;"),
                  ("half_from_int", "half3 r = ia;"), ("half_from_double", "half3 r = da;"), ("int_from_half", "int3 r = h;"),
                  ("bool_splat_num", "bool3 r = 1.0;"), ("bool_widen", "bool4 r = bb;")]:
    H("ctor", f"mix_{tag}", body)
for tag, body in [("not_float", "bool3 r = !a;"), ("not_mat", "bool3x3 r = !m;"), ("neg_bool", "float3 r = -bb;"),
                  ("and_bool", "bool3 r = bb & bb;"), ("or_bool", "bool3 r = bb | bb;"), ("xor_bool", "bool3 r = bb ^ bb;"),
                  ("and_int_bool", "int3 r = ia & bb;"), ("shift_bool", "int3 r = ia << bb;"), ("and_float", "int3 r = ia & a;"),
                  ("tilde_bool", "int3 r = ~bb;"), ("select_num_cond", "float3 r = select(a, b, c);"),
                  ("select_mixed", "float3 r = select(bb, a, ia);"), ("select_trunc", "float3 r = select(bb, a, a4);"),
                  ("select_scalar", "float3 r = select(bb, a, s);"), ("any_trunc", "bool r = any(a < a4);"),
                  ("all_num", "bool r = all(ia);"),]:
    H("operator", f"mix_{tag}", body)
# --- GLSL
for op, sym in [("add", "+"), ("mul", "*")]:
    for tag, args in [("bool_float", "bb {} a"), ("bool_bool", "bb {} bb"), ("trunc", "a {} a4"), ("i32_half", "ia {} h"),
                      ("u32_half", "ua {} h"), ("u16_half", "sb {} h"), ("half_i16", "h {} sa"), ("half_lit", "h {} 2.0"),
                      ("half_int", "h {} 2"), ("half_scalar", "a {} hs"), ("half_double", "h {} da"), ("i64_half", "la {} h")]:
        G("width" if "half" in tag else "operator", f"mix_{op}_{tag}", f"vec3 r = vec3({args.format(sym)});")
    G("operator", f"mix_{op}_mat_shape", f"mat3 r = mat3(m {sym} m4);")
    G("operator", f"mix_{op}_assign_half", f"vec3 r = a; r {sym}= h;")
    G("operator", f"mix_{op}_assign_to_half", f"f16vec3 r = h; r {sym}= a;")
    G("operator", f"mix_{op}_assign_i16_to_half", f"f16vec3 r = h; r {sym}= sa;")
for fn in ["dot", "max", "pow", "mod", "step", "atan", "distance", "reflect", "cross"]:
    res = "float" if fn in ("dot", "distance") else "vec3"
    for tag, args in [("trunc", "a, a4"), ("bool", "a, bb"), ("int", "a, ia"), ("half", "a, h"), ("half_first", "h, a"),
                      ("scalar", "a, s"), ("half_lit", "h, 2.0"), ("half_scalar", "a, hs"), ("half_i16", "h, sa")]:
        G("intrinsic", f"mix_{fn}_{tag}", f"{res} r = {fn}({args});")
for fn in ["mix", "clamp", "smoothstep", "fma"]:
    for tag, args in [("trunc", "a, b, a4"), ("int", "a, b, ia"), ("half", "a, h, b"), ("half_lit", "h, h, 0.5"),
                      ("half_scalar", "a, b, hs"), ("half_all", "h, h, hs")]:
        G("intrinsic", f"mix_{fn}_{tag}", f"vec3 r = {fn}({args});")
for fn in ["max", "pow", "atan", "step"]:
    for tag, args in [("half_lit", "hs, 1.0"), ("lit_half", "1.0, hs"), ("half_int", "hs, 1"), ("half_float", "hs, s"),
                      ("half_comp_lit", "h.x, 1.0"), ("comp_half", "a.x, hs"), ("int_var", "s, ka"), ("half_int_var", "hs, ka")]:
        G("scalar", f"mix_s_{fn}_{tag}", f"float r = {fn}({args});")
for tag, body in [("mat_half_vec", "vec3 r = m * h;"), ("half_mat_vec", "vec3 r = f16mat3(m) * a;"), ("mat_int_vec", "vec3 r = m * ia;"),
                  ("mat_half_mat", "mat3 r = m * f16mat3(n);"), ("mat_from_half", "mat3 r = f16mat3(m);"),
                  ("half_from_mat", "f16mat3 r = m;"), ("mat_half_scalar", "mat3 r = m * hs;"), ("mat_int_scalar", "mat3 r = m * ka;")]:
    G("matrix_fn", f"mix_{tag}", body)
for tag, body in [("bool_swz_read", "bvec2 r = bb.xy;"), ("bool_swz_yx", "bvec2 r = bb.zy;"), ("bool_swz_splat", "bvec3 r = bb.xxx;"),
                  ("bool_swz_write", "bvec3 r = bb; r.xy = bb.yz;"), ("bool_swz_write_num", "bvec3 r = bb; r.xy = a2;"),
                  ("bool_swz_dup_write", "bvec3 r = bb; r.xx = bb.xy;"), ("bool_swz_stpq", "bvec2 r = bb.st;"),
                  ("bool_swz_out", "bvec2 r = bb.xw;"), ("swz_trunc_init", "vec2 r = a4.xyz;"), ("swz_write_half", "vec3 r = a; r.xy = h.xy;"),
                  ("swz_write_int", "vec3 r = a; r.xy = ia.xy;")]:
    G("swizzle", f"mix_{tag}", body)
for tag, body in [("scalar_from_vec", "float r = a;"), ("scalar_ctor_vec", "float r = float(a);"), ("int_ctor_vec", "int r = int(a);"),
                  ("bool_ctor_nums", "bvec3 r = bvec3(1, 0.0, s);"), ("bool_ctor_vec_num", "bvec4 r = bvec4(bb, s);"),
                  ("bool_ctor_wider", "bvec2 r = bvec2(bb);"), ("ctor_bool_mixed", "vec4 r = vec4(bb, 1.0);"),
                  ("half_from_int", "f16vec3 r = ia;"), ("half_from_i16", "f16vec3 r = sa;"), ("half_from_u16", "f16vec3 r = sb;"),
                  ("double_from_half", "dvec3 r = h;"), ("bool_from_int", "bvec3 r = ia;")]:
    G("ctor", f"mix_{tag}", body)
# --- bool matrices, bool scalars, and the functions the loops above leave out
for tag, body in [("bmat_from_mat", "bool3x3 r = m;"), ("mat_from_bmat", "float3x3 r = m < n;"),
                  ("bmat_trunc", "bool2x2 r = m < n;"), ("mat_from_bmat_trunc", "float2x2 r = m < n;"),
                  ("bmat_add", "float3x3 r = m + (m < n);"), ("bmat_bmat_add", "int3x3 r = (m < n) + (m < n);"),
                  ("bmat_scale", "float3x3 r = (m < n) * s;"), ("bmat_and", "bool3x3 r = (m < n) & (n < m);"),
                  ("bmat_eq_num", "bool3x3 r = (m < n) == 1;"), ("bmat_max", "float3x3 r = max(m < n, m);"),
                  ("bmat_mul_vec", "float3 r = mul(m < n, a);"), ("bmat_mul_mat", "float3x3 r = mul(m < n, m);"),
                  ("bmat_transpose", "bool3x3 r = transpose(m < n);"), ("bmat_neg", "int3x3 r = -(m < n);"),
                  ("bmat_abs", "int3x3 r = abs(m < n);"), ("bmat_sqrt", "float3x3 r = sqrt(m < n);"),
                  ("bmat_det", "float r = determinant(m < n);"), ("bmat_assign_add", "float3x3 r = m; r += m < n;"),
                  ("bmat_add_assign_num", "bool3x3 r = m < n; r += m;"), ("bmat_select", "float3x3 r = select(m < n, m, n);"),
                  ("mat_select_num", "float3x3 r = select(m, m, n);")]:
    H("matrix_fn", f"mix_{tag}", body)
for tag, body in [("int_vec_bool", "int3 r = ia + (s > 0.0);"), ("vec_bool", "float3 r = a * (s > 0.0);"),
                  ("bool_vec_bool", "int3 r = bb + (s > 0.0);"), ("vec_bool_lt", "bool3 r = a < (s > 0.0);"),
                  ("vec_assign_bool", "float3 r = a; r *= (s > 0.0);"), ("shift_float", "int3 r = ia << a;"),
                  ("or_float_lit", "int3 r = ia | 1.0;"), ("bool_assign_num", "bool3 r = bb; r += a;"),
                  ("bool_assign_and", "bool3 r = bb; r &= bb;"), ("bool_assign_or", "bool3 r = bb; r |= a > b;"),
                  ("bool_inc", "bool3 r = bb; r++;"), ("mat_mod_shape", "float3x3 r = m % (float3x3)m4;"),
                  ("tilde_float", "int3 r = ~a;"), ("not_half", "bool3 r = !h;"), ("not_swz", "bool2 r = !bb.xy;"),
                  ("bool_swz_add", "float2 r = bb.xy + a.xy;"), ("bool_swz_eq", "bool2 r = bb.xy == bb.yz;"),
                  ("bool_ternary_swz", "bool2 r = s > 0.0 ? bb.xy : bb.yz;"), ("bool_swz_index", "bool r = bb.xy[1];"),
                  ("select_trunc_cond", "float2 r = select(bb, a.xy, b.xy);"), ("select_bools", "bool3 r = select(bb, bb, bb);"),
                  ("select_half_lit", "half3 r = select(bb, h, 0.0);"), ("select_wide_cond", "float3 r = select(a4, a, b);"),
                  ("mul_mat_trunc", "float3x3 r = mul(m, m4);"), ("mul_vec_bool", "float r = mul(a, bb);"),
                  ("lt_chain", "bool3 r = (a < b) == (b < c);"), ("bool_lt", "bool3 r = bb < bb;")]:
    H("operator", f"mix_{tag}", body)
for fn in ["length", "normalize", "exp", "frac", "rcp", "ceil", "round", "sin", "isnan", "countbits", "any", "all", "degrees"]:
    res = "float" if fn == "length" else ("bool" if fn in ("any", "all") else "float3")
    H("intrinsic", f"mix_{fn}_bool", f"{res} r = {fn}(bb);")
    H("intrinsic", f"mix_{fn}_bool_swz", f"{res.replace('3', '2')} r = {fn}(bb.xy);")
for tag, body in [("refract_trunc", "float3 r = refract(a, a4, 1.5);"), ("refract_vec_eta", "float3 r = refract(a, b, c);"),
                  ("refract_scalar", "float3 r = refract(a, s, 1.5);"), ("faceforward_trunc", "float3 r = faceforward(a, a4, b);"),
                  ("ldexp_int", "float3 r = ldexp(a, ia);"), ("ldexp_scalar", "float3 r = ldexp(a, 2);"),
                  ("sincos_trunc", "float3 r, q; sincos(a4, r, q);"), ("modf_int", "float3 q; float3 r = modf(ia, q);"),
                  ("dst_trunc", "float4 r = dst(a4, s);"), ("fma_float", "float3 r = fma(a, b, c);"),
                  ("cross_vec4", "float3 r = cross(a4, b4);"), ("cross_vec2", "float2 r = cross(a.xy, b.xy);"),
                  ("cross_vec2_vec3", "float3 r = cross(a.xy, b);"), ("dot_mat", "float r = dot(m, m);"),
                  ("dot_mat_vec", "float r = dot(m, a);"), ("length_mat", "float r = length(m);"),
                  ("max_mat_vec", "float3 r = max(m, a);"), ("max_mat_scalar_first", "float3x3 r = max(s, m);"),
                  ("clamp_mat_bool", "float3x3 r = clamp(m, m < n, n);"), ("step_mat_scalar", "float3x3 r = step(m, s);"),
                  ("lerp_scalar_first", "float3 r = lerp(s, a, 0.5);"), ("lerp_mat_cross", "float2x2 r = lerp(m23, m32, 0.5);"),
                  ("asfloat_bool", "float3 r = asfloat(bb);"), ("firstbithigh_bool", "uint3 r = firstbithigh(bb);"),
                  ("max_bools", "float3 r = max(bb, bb);"), ("min_int_uint_half", "float3 r = min(ia, h);")]:
    H("intrinsic", f"mix_{tag}", body)
for tag, body in [("bvec_from_wider", "bvec3 r = bvec3(a4);"), ("bvec_list_cut", "bvec3 r = bvec3(bb.xy, bb);"),
                  ("bvec_list_extra", "bvec3 r = bvec3(bb, bb);"), ("ivec_from_bvec", "ivec3 r = ivec3(bb);"),
                  ("vec_from_bswz", "vec2 r = vec2(bb.xy);"), ("vec_from_bvec_cut", "vec2 r = vec2(bb);"),
                  ("scalar_from_bvec", "float r = float(bb);"), ("bool_from_vec", "bool r = bool(a);"),
                  ("bool_from_bvec", "bool r = bool(bb);"), ("scalar_from_mat", "float r = float(m);"),
                  ("mat_from_bools", "mat2 r = mat2(bb.xy, a.xy);"), ("bvec_from_mat", "bvec4 r = bvec4(mat2(1.0));")]:
    G("ctor", f"mix_{tag}", body)
for tag, body in [("bswz_eq", "bool r = bb.xy == bb.yz;"), ("bswz_any", "bool r = any(bb.xy);"), ("bswz_mix", "vec2 r = mix(a.xy, b.xy, bb.zy);"),
                  ("bswz_index", "bool r = bb.xy[1];"), ("bswz_assign_num", "bvec3 r = bb; r.xy = a.xy;"),
                  ("bvec_not_op", "bvec3 r = !bb;"), ("bvec_lt", "bvec3 r = lessThan(bb, bb);"), ("bvec_equal", "bvec3 r = equal(bb, bb);"),
                  ("bvec_notequal", "bvec3 r = notEqual(bb, bvec3(true));"), ("abs_bvec", "vec3 r = abs(bb);"),
                  ("bvec_and", "bvec3 r = bb & bb;"), ("lt_half", "bvec3 r = lessThan(a, h);"), ("equal_half_int", "bvec3 r = equal(h, ia);"),
                  ("eq_half", "bool r = a == h;"), ("refract_half", "vec3 r = refract(a, h, 1.5);"),
                  ("refract_half_eta", "f16vec3 r = refract(h, h, 1.5);"), ("faceforward_half", "vec3 r = faceforward(a, h, b);"),
                  ("min_half", "vec3 r = min(a, h);"), ("min_half_scalar", "vec3 r = min(a, hs);"),
                  ("mix_half_all_int", "f16vec3 r = mix(h, h, 1);"), ("ldexp_half", "f16vec3 r = ldexp(h, ia);"),
                  ("modf_int", "vec3 q; vec3 r = modf(ia, q);"), ("outer_half", "mat3 r = outerProduct(a, h);"),
                  ("mat_half_vec", "vec3 r = m * h;"), ("mix_bvec_half", "vec3 r = mix(a, h, bb);")]:
    G("intrinsic", f"mix_{tag}", body)
for tag, body in [("isnan_int", "bool3 r = isnan(ia);"), ("isinf_int", "bool3 r = isinf(ia);"), ("isfinite_int", "bool3 r = isfinite(ia);"),
                  ("isnan_mat_bool", "bool3x3 r = isnan(m < n);"), ("cross_int4", "float3 r = cross((int4)a4, a);"),
                  ("sincos_bool", "float3 r, q; sincos(bb, r, q);"), ("max_mat_half", "float3x3 r = max(m, (half3x3)n);"),
                  ("add_mat_bool", "float3x3 r = m + (s > 0.0);"), ("dot_bools", "int r = dot(bb, bb);"),
                  ("mat_mul_bool_scalar", "float3x3 r = mul(m, s > 0.0);"), ("bool_mat_int_eq", "bool3x3 r = (int3x3)m == (s > 0.0);")]:
    H("intrinsic", f"mix_{tag}", body)
for tag, body in [("equal_half", "bvec3 r = equal(a, h);"), ("notequal_half", "bvec3 r = notEqual(h, a);"),
                  ("lt_half_int", "bvec3 r = lessThan(h, ia);"), ("lt_half_i16", "bvec3 r = lessThan(h, sa);"),
                  ("lt_int", "bvec3 r = lessThan(a, ia);"), ("equal_half_uint", "bvec3 r = equal(h, ua);"),
                  ("lt_int_half", "bvec3 r = lessThan(ia, h);"), ("outer_int", "mat3 r = outerProduct(a, ia);"),
                  ("modf_half", "vec3 q; vec3 r = modf(h, q);"), ("scalar_from_swz", "float r = float(a.yx);"),
                  ("int_from_bswz", "int r = int(bb.yx);")]:
    G("intrinsic", f"mix_{tag}", body)

# Integer scalars and vectors in the functions that take them, and functions
# with an output argument on a component (found by tests/values)
for t in ["int", "uint", "int16_t", "int64_t"]:
    H("intrinsic", f"iscalar_minmax_{t}", f"{t} r = clamp(max({t}(ka), {t}(5)), min({t}(1), {t}(2)), {t}(9));")
    G("intrinsic", f"iscalar_minmax_{t}", f"{t} r = clamp(max({t}(ka), {t}(5)), min({t}(1), {t}(2)), {t}(9));")
    H("intrinsic", f"iscalar_mad_{t}", f"{t} r = mad({t}(ka), {t}(5), {t}(3));")
H("intrinsic", "iscalar_sign", "int r = sign(ka);")
G("intrinsic", "iscalar_sign", "int r = sign(ka);")
H("intrinsic", "ivec_mad", "int3 r = mad(ia, ib, ia);")
H("intrinsic", "mat_ldexp", "float3x3 r = ldexp(m, n);")
for fn in ["sin", "atan", "tanh", "asinh", "exp", "log2", "radians", "floor"]:
    G("intrinsic", f"ivec_{fn}", f"vec3 r = {fn}(ia);")
H("intrinsic", "modf_comp", "float ip; float r = modf(a.x, ip);")
G("intrinsic", "modf_comp", "float ip; float r = modf(a.x, ip);")

# Classes of mismatch found by comparing generated combinations of argument
# types (every function and operator on scalars, components, swizzles, vectors
# and matrices of every element type)
for tag, body in [
        # one result type from every argument, over all shapes
        ("max_half_int", "half3 r = max(h, ia);"), ("max_i16_u16", "uint16_t3 r = max(sa, sb);"),
        ("max_half_i64", "half3 r = max(h, la);"), ("clamp_three", "float3 r = clamp(ia, h, a);"),
        ("clamp_double", "double3 r = clamp(a, ds, da);"), ("lerp_double", "float3 r = lerp(a, da, 0.5);"),
        ("mad_mat_scalar", "float3x3 r = mad(m, s, n);"), ("mad_int_float", "float3 r = mad(ia, a, ka);"),
        ("smoothstep_mat", "float3x3 r = smoothstep(s, m, n);"), ("step_int", "float3 r = step(ia, a);"),
        ("fmod_mixed", "float3 r = fmod(a, ia);"), ("fmod_mat_scalar", "float3x3 r = fmod(m, s);"),
        ("pow_mixed", "float3 r = pow(h, a);"), ("atan2_mat", "float3x3 r = atan2(m, n);"),
        ("ldexp_mat_scalar", "float3x3 r = ldexp(m, 2);"), ("sign_uint", "int3 r = sign(ua);"),
        ("abs_uint", "uint3 r = abs(ua);"), ("sin_int_scalar", "float r = sin(ka);"),
        ("sqrt_int_scalar", "float r = sqrt(ka);"), ("floor_i64", "float3 r = floor(la);"),
        ("saturate_int", "float3 r = saturate(ia);"), ("rcp_double", "double3 r = rcp(da);"),
        ("dot_half_int", "half r = dot(h, ia);"), ("dot_int_uint", "uint r = dot(ia, ua);"),
        ("cross_int", "float3 r = cross(ia, a);"), ("length_int", "float r = length(ia);"),
        ("distance_scalar", "float r = distance(a, s);"), ("reflect_half", "float3 r = reflect(h, a);"),
        # components of vectors and matrices as scalars
        ("comp_max", "float r = max(a.x, ia.y);"), ("comp_mat", "float r = max(m[1][2], ia[0]);"),
        ("comp_double", "double r = max(da.x, a.y);"), ("comp_vec", "float3 r = ia * a.x;"),
        ("comp_half", "float r = h.x + a.y;"), ("comp_shift", "int r = ia.x << ua.y;"),
        # conversions between shapes
        ("vec_from_row", "float3 r = (float1x3)a;"), ("row_from_vec4", "float1x3 r = (float1x3)a4;"),
        ("mat_reshape", "float3x2 r = float3x2(m23);"), ("vec4_from_mat", "float4 r = (float4)((float2x2)m);"),
        ("col_mat", "float3x1 r = (float3x1)a;"),
        # bool matrices
        ("bool_mat_elem", "bool3x3 q = m < n; bool r = q._m01;"),
        ("bool_mat_write", "bool3x3 r = m < n; r._12 = true; r._m22 = false;"),
        ("bool_mat_ctor", "bool2x2 r = bool2x2(true, false, bb.x, bb.y);"),
        ("bool_mat_col", "float3x1 q = (float3x1)a; bool3x1 r = q < s; r._m20 = true;"),
        # select, bit casts, packing
        ("select_cut", "float3 r = select(bb, a4, a);"), ("select_mat_scalar", "float3x3 r = select(m < n, s, n);"),
        ("select_mixed", "float3 r = select(bb, ia, a);"), ("asuint_comp", "uint r = asuint(a.y);"),
        ("asint_mat", "int3x3 r = asint(m);"), ("f32tof16_vec", "uint3 r = f32tof16(a);"),
        ("msad4", "uint4 r = msad4(uint(ka), ua.xy, uint4(ua, 7u));"),
        ("addu64", "uint2 r = AddUint64(ua.xy, ua.yz);"), ("addu64_4", "uint4 r = AddUint64(uint4(ua, 9u), ua.zyxx);"),
        ("d3dcolor", "int4 r = D3DCOLORtoUBYTE4(a4);"),
        ("pack_u8", "uint r = pack_u8(uint4(ua, 300u));"), ("pack_s8", "uint r = pack_s8(int4(ia, -5));"),
        ("pack_clamp_u8", "uint r = pack_clamp_u8(int4(ia, 300));"),
        ("pack_clamp_s8", "uint r = pack_clamp_s8(int4(ia, -300));"),
        ("unpack_u8u32", "uint4 r = unpack_u8u32(ua.x);"), ("unpack_s8s32", "int4 r = unpack_s8s32(ua.x);"),
        ("unpack_u8u16", "uint16_t4 r = unpack_u8u16(ua.x);"), ("unpack_s8s16", "int16_t4 r = unpack_s8s16(ua.x);"),
        ("dot4_u8", "uint r = dot4add_u8packed(ua.x, ua.y, ua.z);"),
        ("dot4_i8", "int r = dot4add_i8packed(ua.x, ua.y, ka);"),
        ("dot2add", "float r = dot2add(h.xy, h.yz, s);"),
        # one-row matrices in component lists, % and bools on components
        ("ctor_row", "float4 r = float4(s, (float1x3)a);"), ("bctor_row", "bool4 r = bool4((float1x3)a, s);"),
        ("rem_comp", "float r = s % ia.x;"), ("rem_comp_assign", "float r = s; r %= a.y;"),
        ("half_comp_assign", "half r = hs; r *= a.x;"), ("bool_comp_or", "bool3 r = bb; r[1] |= ka;"),
        ("bool_swz_fill", "bool3 r = bb; r.xy = bb.z;"),
        ("bool_elem_or_vec", "bool3 r = bb; r[1] |= ia;"), ("bool_elem_and_mat", "bool3 r = bb; r[0] &= im;"),
        # a double variable stays double next to anything
        ("dvar_add_ints", "double r = ds; r += ia;"), ("dvar_mul_vec", "double r = ds; r *= a;"),
        ("dvar_sub_mat", "double r = ds; r -= m;"), ("dvar_add_half", "double r = ds; r += h.x;"),
        ("delem_add_vec", "double3 r = da; r[1] += a;"), ("delem_mat_add", "double3x3 r = dm; r[1][2] += ia;"),
        ("cond_swz", "float2 r = s > t ? a.xy : a.yx;"), ("cond_swz_repeat", "float3 r = s > t ? a4.xxy : b4.zyx;"),
        ("cond_swz_width", "float2 r = s > t ? a2.yx : a4.zw;"), ("cond_swz_vec", "float3 r = s > t ? a4.zyx : a;"),
        ("cond_swz_op", "float2 r = (s > t ? a.xy : b.zx) * 2.0 + a2;"),
        ("sized_names", "float32_t3 r = a; int32_t3 q = ia; float32_t3x3 p = m; uint32_t2 u = ua.xy;"),
        ("sized_half", "float16_t3 r = h; float16_t2x2 q = (float16_t2x2)m; float64_t2 d = da.xy;"),
        ("asfloat16_shift", "half r = asfloat16(asuint16(hs) >> uint16_t(1));"),
        ("asfloat16_int", "half r = asfloat16(ia);"), ("modf_literal_mul", "float q; float r = modf(s * 256.0, q);"),
        ("swz_index", "float r = a4.zyx[1];"), ("swz_index_var", "float r = a4.zyx[ua.x % 3];"),
        ("swz_index_write", "float3 r = a; r.zyx[0] = s;"), ("call_swz_index", "float r = normalize(a).zyx[2];"),
        ("lit_half", "half4 r = lit(hs, h.x, h.y);"), ("lit_mixed", "float4 r = lit(hs, a.x, h.y);"),
        # rejected
        ("dvar_rem", "double r = ds; r %= a;"), ("delem_rem", "double3 r = da; r[1] %= ia;"),
        ("bool_var_add", "bool r = bb.x; r += a.x;"), ("bool_var_shift", "bool r = bb.x; r <<= ia.x;"),
        ("fma_mixed", "double3 r = fma(a, da, da);"), ("lerp_ints", "float3 r = lerp(ia, ib, 0.5);"),
        ("cross_scalar", "float3 r = cross(a, s);"), ("mat_plus_vec", "float3x3 r = m + a;"),
        ("pack_float", "uint r = pack_u8(a4);"), ("pack_vec3", "uint r = pack_u8(ua);")]:
    H("combined", f"gen_{tag}", body)
for tag, body in [
        # double when a double or 64-bit integer is there, or half with int
        ("max_half_int", "dvec3 r = max(h, ia);"), ("max_float_i64", "dvec3 r = max(a, la);"),
        ("max_half_i16", "f16vec3 r = max(h, sa);"), ("max_i16_int", "ivec3 r = max(sa, ia);"),
        ("max_int_i64", "i64vec3 r = max(ia, la);"), ("clamp_i64_scalar", "dvec3 r = clamp(a, la.x, la.y);"),
        ("mod_i64", "dvec3 r = mod(a, la);"), ("mix_three", "dvec3 r = mix(a, da, 0.5);"),
        ("step_i64", "dvec3 r = step(la, a);"), ("sqrt_i64", "dvec3 r = sqrt(la);"),
        ("pow_half_float", "vec3 r = pow(h, a);"), ("floor_i16", "f16vec3 r = floor(sa);"),
        ("dot_half_int", "double r = dot(h, ia);"), ("cross_float_i64", "dvec3 r = cross(a, la);"),
        ("reflect_i64", "dvec3 r = reflect(a, la);"), ("length_i16", "float16_t r = length(sa);"),
        ("abs_u16", "ivec3 r = abs(sb);"), ("sign_u64", "dvec3 r = sign(lb);"), ("isnan_int", "bvec3 r = isnan(ia);"),
        # comparisons and mix by a bvec
        ("lt_half_double", "bvec3 r = lessThan(h, da);"), ("lt_i64", "bvec3 r = lessThan(la, la);"),
        ("eq_i64_u64", "bvec3 r = equal(la, lb);"), ("ge_float_i64", "bvec3 r = greaterThanEqual(a, la);"),
        ("mix_bvec_half_int", "dvec3 r = mix(h, ia, bb);"), ("mix_bvec_i64", "dvec3 r = mix(la, a, bb);"),
        ("mix_bvec_ints", "ivec3 r = mix(sa, ia, bb);"),
        # components as scalars, in operators and functions
        ("comp_max", "float r = max(a.x, ia.y);"), ("comp_double", "double r = max(da.x, a.y);"),
        ("comp_abs", "float r = abs(a.x);"), ("comp_abs_u16", "int r = abs(sb.x);"),
        ("comp_round", "float r = round(a.x);"), ("comp_add_half", "float r = a.x + h.y;"),
        ("comp_i16", "int r = sa.x + sa.y;"), ("comp_vec", "vec3 r = ia * a.x;"),
        ("comp_mat", "float r = max(m[1][2], ia[0]);"), ("comp_shift", "int r = ia.x << ua.y;"),
        # outputs of any type an int or float converts to, into a swizzle
        ("frexp_float_exp", "vec3 e; vec3 r = frexp(a, e);"), ("frexp_i64_exp", "i64vec3 e; dvec3 r = frexp(da, e);"),
        ("frexp_comp", "ivec3 e; float r = frexp(a.x, e.y);"), ("frexp_half", "i16vec3 e; f16vec3 r = frexp(h, e);"),
        ("modf_swz", "vec4 q; vec3 r = modf(a, q.xyz);"), ("modf_comp_out", "vec4 q; float r = modf(a.x, q.y);"),
        ("ldexp_i16", "f16vec3 r = ldexp(h, sa);"), ("ldexp_i64", "dvec3 r = ldexp(la, ia);"),
        ("outer_i64", "dmat3 r = outerProduct(a, la);"),
        # packing and bit casts of 16 bits
        ("pack32", "int r = pack32(sa.xy);"), ("pack64", "int64_t r = pack64(ia.xy);"),
        ("pack64_16", "int64_t r = pack64(i16vec4(sa, sa.x));"), ("unpack32", "ivec2 r = unpack32(la.x);"),
        ("unpack16", "i16vec4 r = unpack16(la.x);"), ("unpack16_uint", "u16vec2 r = unpack16(ua.x);"),
        ("half_bits", "int16_t r = halfBitsToInt16(hs);"), ("half_from_bits", "float16_t r = int16BitsToHalf(sa.x);"),
        ("half_ubits", "u16vec2 r = halfBitsToUint16(h.xy);"), ("half_from_ubits", "f16vec2 r = uint16BitsToHalf(sb.xy);"),
        ("pack_half_int", "uint r = packHalf2x16(ia.xy);"),
        # mix by a bool, of bools and of scalars; int parameters given 16 bits
        ("mix_bvecs", "bvec3 r = mix(bb, bvec3(a), bb.zyx);"), ("mix_bools", "bool r = mix(bb.x, bb.y, bb.z);"),
        ("mix_comp_bool", "float r = mix(ia.x, a.y, bb.z);"), ("mix_comp_i64_bool", "double r = mix(la.x, a.y, bb.z);"),
        ("field_extract_i16", "ivec3 r = bitfieldExtract(ia, int16_t(3), uint16_t(5));"),
        ("field_insert_i16", "uvec3 r = bitfieldInsert(ua, ua.zyx, int16_t(3), 5);"),
        ("field_extract_narrow", "i16vec3 r = bitfieldExtract(sa, int16_t(3), int16_t(5));"),
        ("field_insert_narrow", "u16vec3 r = bitfieldInsert(sb, sb.zyx, int16_t(3), int16_t(5));"),
        ("swz_index", "float r = a4.zyx[1];"), ("swz_index_write", "vec3 r = a; r.zyx[0] = s;"),
        ("cond_swz", "vec2 r = s > t ? a.xy : a.yx;"), ("cond_swz_repeat", "vec3 r = s > t ? a4.xxy : b4.zyx;"),
        ("cond_swz_width", "vec2 r = s > t ? a2.yx : a4.zw;"), ("cond_bswz", "bvec2 r = s > t ? bb.xy : bb.zx;"),
        ("half_bits_shift", "float16_t r = uint16BitsToFloat16(float16BitsToUint16(hs) >> 1);"),
        ("modf_literal_mul", "float q; float r = modf(s * 256.0, q);"),
        ("not_compare", "bvec3 r = not(lessThan(a, b));"), ("any_not", "bool r = any(not(bb.xy));"),
        ("radians_literal", "float r = radians(45.0);"), ("degrees_literal", "vec3 r = a * degrees(0.5);"),
        ("bits_literal", "int r = floatBitsToInt(0.5);"), ("not_float", "bvec3 r = not(a);"),
        ("frexp_uint_scalar", "uint e; float r = frexp(s, e);"), ("frexp_float_elem", "vec3 e = a; float r = frexp(s, e[1]);"),
        ("modf_int_scalar", "float q; float r = modf(ka, q);"), ("modf_int_elem", "vec3 q = a; float r = modf(ia.x, q[1]);"),
        ("radians_elem", "float r = radians(ia[0]);"), ("sign_u16_elem", "int r = sign(sb[1]);"),
        ("half_elem_sub", "f16vec3 r = h; r[1] -= sa.x;"),
        ("u64_add_i64_elem", "u64vec3 r = lb; r += la.x;"), ("double_mul_uint_elem", "dvec3 r = da; r *= ua.x;"),
        ("mat_sub_int_elem", "mat3 r = m; r -= ia.x;"), ("half_elem_add_i64", "f16vec3 r = h; r[1] += la.x;"),
        # rejected
        ("mix_scalar_bvec", "vec3 r = mix(a, s, bb);"), ("mix_half_float_bool", "float r = mix(h.x, a.x, bb.x);"),
        ("max_half_float", "vec3 r = max(h, a);"), ("max_i16_u16", "ivec3 r = max(sa, sb);"),
        ("pow_i64", "dvec3 r = pow(a, la);"), ("sin_double", "dvec3 r = sin(da);"),
        ("sign_uint", "ivec3 r = sign(ua);"), ("abs_uint", "ivec3 r = abs(ua);"),
        ("comp_mult_half", "mat3 r = matrixCompMult(m, f16mat3(n));"),
        ("mix_bvec_half_float", "vec3 r = mix(h, a, bb);"), ("frexp_uint_i16", "i16vec3 e; vec3 r = frexp(a, e);")]:
    G("combined", f"gen_{tag}", body)

# ---- type names and literal suffixes -----------------------------------------
for tag, body in [
        ("dword_vec", "dword3 r = ua; dword2x2 q = (dword2x2)im; r.x = dword1(7u);"), ("dword_ops", "dword3 r = (ua & 3u) + dword3(1, 2, 3);"),
        ("min16float", "min16float3 r = h * 2.0; min16float q = r.x;"), ("min16float_from_float", "min16float3 r = a;"),
        ("min16float_to_float", "min16float3 q = h; float3 r = q + a;"), ("min16float_mat", "min16float3x3 q = (min16float3x3)m; min16float3 r = mul(q, h);"),
        ("min10float", "min10float3 r = saturate((min10float3)a);"), ("min16int", "min16int3 r = sa; r += 2;"),
        ("min12int", "min12int3 r = (min12int3)sa; min12int q = r.x;"), ("min16uint", "min16uint3 r = sb >> 1;"),
        ("min16int_to_int", "min16int3 q = sa; int3 r = q + ia;"),
        ("isnormal", "bool3 r = isnormal(a);"), ("isnormal_scalar", "bool r = isnormal(s);"), ("isnormal_comp", "bool r = isnormal(a.x);"),
        ("isnormal_swz", "bool2 r = isnormal(a.zx);"), ("isnormal_half", "bool3 r = isnormal(h);"), ("isnormal_int", "bool3 r = isnormal(ia);"),
        ("isnormal_double", "bool3 r = isnormal(da);"), ("isnormal_bool", "bool3 r = isnormal(bb);"), ("isnormal_mat", "bool3x3 r = isnormal(m);"),
        ("isnormal_literal", "bool r = isnormal(1.5);"),
        ("suffix_h", "half r = 1.5h;"), ("suffix_h_vec", "half3 r = h * 0.1h + .5h;"), ("suffix_h_float", "float3 r = a * 2.h;"),
        ("suffix_h_exp", "half r = 1.25e2h;"), ("suffix_h_max", "half r = max(h.x, 0.0h);"), ("suffix_h_upper", "half r = 1.5H;"),
        ("suffix_h_int", "half r = 1h;"), ("suffix_h_neg", "half3 r = half3(-1.0h, 0.333h, 65504.0h);")]:
    H("names", f"name_{tag}", body)
for tag, body in [
        ("f32vec", "f32vec3 r = a; f32vec2 q = r.zx;"), ("f32mat", "f32mat3 r = m; f32mat2x3 q = f32mat2x3(1.0);"),
        ("i32vec", "i32vec3 r = ia; u32vec3 q = u32vec3(r);"), ("scalar32", "int32_t r = ka; uint32_t q = 1u; float32_t t2 = s;"),
        ("suffix_s", "int16_t r = 7s;"), ("suffix_s_vec", "i16vec3 r = sa * 2s;"), ("suffix_s_hex", "i16vec3 r = i16vec3(0x7Fs, 017s, 0s);"),
        ("suffix_us", "u16vec3 r = sb & 0xFFus;"), ("suffix_us_big", "uint16_t r = 70000us;"), ("suffix_s_big", "int16_t r = 70000s;"),
        ("suffix_s_float", "int16_t r = 1.5s;"), ("suffix_s_shift", "i16vec3 r = sa >> 1s;"),
        ("suffix_s_upper", "int16_t r = 7S;"), ("suffix_us_upper", "uint16_t r = 7US;"),
        ("suffix_hf", "float16_t r = 1.5hf;"), ("suffix_hf_vec", "f16vec3 r = h * 0.1hf + f16vec3(.5hf);"),
        ("suffix_hf_upper", "float16_t r = 1.5HF;"), ("suffix_hf_int", "float16_t r = 1hf;"),
        ("suffix_h", "float16_t r = 1.5h;"), ("suffix_lf", "dvec3 r = da * 0.1lf;"), ("suffix_lf_upper", "double r = 1.5LF;")]:
    G("names", f"name_{tag}", body)
