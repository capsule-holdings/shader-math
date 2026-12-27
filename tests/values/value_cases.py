# Value cases that the conformance corpus does not have: every function on
# every element type and width it takes, so that each SIMD width and scalar
# path is compared. (id, parameters, body); run.py adds the accepted cases of
# tests/conformance/cases.py to these.

HLSL = []
GLSL = []

H_FLOAT = ["float", "float1", "float2", "float3", "float4", "half", "half2", "half3", "half4", "float2x2", "float3x3",
           "float4x4", "float2x3", "float4x3", "half3x3"]
H_DOUBLE = ["double", "double2", "double3", "double4"]
H_INT = ["int", "int2", "int3", "int4", "uint", "uint3", "uint4"]
H_INT_W = ["int16_t", "int16_t3", "int16_t4", "uint16_t3", "int64_t", "int64_t2", "int64_t3", "uint64_t3"]
G_FLOAT = ["float", "vec2", "vec3", "vec4", "float16_t", "f16vec2", "f16vec3", "f16vec4"]
G_DOUBLE = ["double", "dvec2", "dvec3", "dvec4"]
G_INT = ["int", "ivec2", "ivec3", "ivec4", "uint", "uvec3", "uvec4"]
G_INT_W = ["int16_t", "i16vec3", "i16vec4", "u16vec3", "int64_t", "i64vec2", "i64vec3", "u64vec3"]
G_MAT = ["mat2", "mat3", "mat4", "mat2x3", "mat3x2", "mat4x3", "f16mat3", "dmat3"]


def is_scalar(t):
    return t in ("float", "half", "float16_t", "double", "int", "uint", "bool") or t.endswith("_t")


def rows_cols(t):
    """(rows, cols) of an HLSL matrix type name, else None."""
    if len(t) > 3 and t[-2] == "x" and t[-1].isdigit() and t[-3].isdigit():
        return int(t[-3]), int(t[-1])
    return None


def h_bool(t):
    rc = rows_cols(t)
    if rc:
        return "bool%dx%d" % rc
    if is_scalar(t):
        return "bool"
    return "bool" + t[-1]


def g_bool(t):
    return "bool" if is_scalar(t) else "bvec" + t[-1]


def g_int(t):
    return "int" if is_scalar(t) else "ivec" + t[-1]


def h_elem(t):
    return t if is_scalar(t) else t[:-3] if rows_cols(t) else t[:-1]


def g_elem(t):
    if is_scalar(t):
        return t
    for pre, e in (("f16", "float16_t"), ("dvec", "double"), ("dmat", "double"), ("i16", "int16_t"), ("u16", "uint16_t"),
                   ("i64", "int64_t"), ("u64", "uint64_t"), ("iv", "int"), ("uv", "uint")):
        if t.startswith(pre):
            return e
    return "float"


def add(out, seen, name, params, body):
    if name not in seen:
        seen.add(name)
        out.append((name, params, body))


_seen_h, _seen_g = set(), set()


def H(name, params, body):
    add(HLSL, _seen_h, name, params, body)


def G(name, params, body):
    add(GLSL, _seen_g, name, params, body)


def fn_cases(emit, fns, types, n, ret=None, tag=""):
    for f in fns:
        for t in types:
            args = ["p", "q", "u"][:n]
            r = ret(t) if ret else t
            emit(f"{f}{tag}_{t}", ", ".join(f"{t} {a}" for a in args), f"{r} r = {f}({', '.join(args)});")


# ---------------------------- HLSL -------------------------------------------
fn_cases(H, "abs acos asin atan ceil cos cosh degrees exp exp2 floor frac log log10 log2 radians rcp round rsqrt saturate "
         "sin sinh sqrt tan tanh trunc".split(), H_FLOAT, 1)
fn_cases(H, ["isnan", "isinf", "isfinite", "isnormal"], [t for t in H_FLOAT if not rows_cols(t)], 1, h_bool)
fn_cases(H, ["any", "all"], H_FLOAT[:8] + ["float3x3", "int3", "uint", "bool", "bool3", "bool4"], 1, lambda t: "bool")
fn_cases(H, "atan2 fmod max min pow step ldexp".split(), H_FLOAT, 2)
fn_cases(H, "clamp lerp mad smoothstep".split(), H_FLOAT, 3)
fn_cases(H, "abs max min clamp mad saturate".split(), [], 1)
fn_cases(H, ["abs"], H_DOUBLE + ["int", "int2", "int3", "int4", "int16_t3", "int64_t3"], 1)
fn_cases(H, ["max", "min"], H_DOUBLE + H_INT + H_INT_W, 2)
fn_cases(H, ["clamp"], H_DOUBLE + H_INT + H_INT_W, 3)
fn_cases(H, ["mad"], H_INT + H_INT_W, 3)
fn_cases(H, ["fma"], H_DOUBLE, 3)
fn_cases(H, ["countbits"], ["uint", "uint2", "uint3", "uint4"], 1)
fn_cases(H, ["reversebits"], ["uint", "uint2", "uint3", "uint4"], 1)
fn_cases(H, ["firstbithigh", "firstbitlow"], ["int", "int3", "int4", "uint", "uint3", "uint4"], 1,
         lambda t: "u" + t.lstrip("u"))
H_SIGN = {1: "int", 2: "int2", 3: "int3", 4: "int4"}
for t in ["float", "float2", "float3", "float4", "half", "half3", "int", "int3", "float3x3"]:
    rc = rows_cols(t)
    H(f"sign_{t}", f"{t} p", f"{'int%dx%d' % rc if rc else 'int' if is_scalar(t) else 'int' + t[-1]} r = sign(p);")
for base in ("float", "half"):
    for n in (2, 3, 4):
        t = f"{base}{n}"
        for f in ("dot", "distance"):
            H(f"{f}_{t}", f"{t} p, {t} q", f"{base} r = {f}(p, q);")
        H(f"length_{t}", f"{t} p", f"{base} r = length(p);")
        H(f"normalize_{t}", f"{t} p", f"{t} r = normalize(p);")
        H(f"reflect_{t}", f"{t} p, {t} q", f"{t} r = reflect(p, q);")
        H(f"refract_{t}", f"{t} p, {t} q, {base} e", f"{t} r = refract(p, q, e);")
        H(f"faceforward_{t}", f"{t} p, {t} q, {t} u", f"{t} r = faceforward(p, q, u);")
    H(f"cross_{base}3", f"{base}3 p, {base}3 q", f"{base}3 r = cross(p, q);")
for n in (2, 3, 4):
    H(f"dot_int{n}", f"int{n} p, int{n} q", "int r = dot(p, q);")
    H(f"determinant_float{n}x{n}", f"float{n}x{n} p", "float r = determinant(p);")
for r in (2, 3, 4):
    for c in (2, 3, 4):
        H(f"transpose_{r}x{c}", f"float{r}x{c} p", f"float{c}x{r} r = transpose(p);")
        H(f"mul_mv_{r}x{c}", f"float{r}x{c} p, float{c} q", f"float{r} r = mul(p, q);")
        H(f"mul_vm_{r}x{c}", f"float{r} p, float{r}x{c} q", f"float{c} r = mul(p, q);")
        for k in (2, 3, 4):
            H(f"mul_mm_{r}x{c}x{k}", f"float{r}x{c} p, float{c}x{k} q", f"float{r}x{k} r = mul(p, q);")
        H(f"mul_sm_{r}x{c}", f"float p, float{r}x{c} q", f"float{r}x{c} r = mul(p, q);")
H("mul_mv_int3x3", "int3x3 p, int3 q", "int3 r = mul(p, q);")
H("mul_mm_int3x3", "int3x3 p, int3x3 q", "int3x3 r = mul(p, q);")
H("mul_mv_half3x3", "half3x3 p, half3 q", "half3 r = mul(p, q);")
for t in ["float", "float2", "float3", "float4", "half", "half3"]:
    H(f"modf_{t}", f"{t} p", f"{t} i; {t} r = modf(p, i);")
    H(f"sincos_{t}", f"{t} p", f"{t} r, q; sincos(p, r, q);")
# a component is a scalar of the library's own type
H("outputs_comp", "float3 p", "float i, e, s, c; float r = modf(p.x, i); float q = frexp(p.y, e); sincos(p.z, s, c);")
H("modf_comp_half", "half3 p", "half i; half r = modf(p.y, i);")
G("modf_comp", "vec3 p", "float i; float r = modf(p.y, i);")
for t in ["float", "float2", "float3", "float4"]:
    H(f"frexp_{t}", f"{t} p", f"{t} e; {t} r = frexp(p, e);")
    H(f"f32tof16_{t}", f"{t} p", f"u{t.replace('float', 'int')} r = f32tof16(p);")
    H(f"f16tof32_{t}", f"u{t.replace('float', 'int')} p", f"{t} r = f16tof32(p & 0xffff);")
H("lit_values", "float p, float q, float u", "float4 r = lit(p, q, u);")
H("dst_values", "float4 p, float4 q", "float4 r = dst(p, q);")
H("asdouble_u", "uint p, uint q", "double r = asdouble(p, q);")
for t in ["float2", "float3", "float4", "half3", "int3", "double3", "float3x3"]:
    H(f"select_{t}", f"{h_bool(t)} k, {t} p, {t} q", f"{t} r = select(k, p, q);")
    H(f"ternary_{t}", f"bool k, {t} p, {t} q", f"{t} r = k ? p : q;")
for t in H_FLOAT + H_DOUBLE + H_INT + H_INT_W + ["int3x3"]:
    b, e = h_bool(t), h_elem(t)
    H(f"arith_{t}", f"{t} p, {t} q", f"{t} r1 = p + q; {t} r2 = p - q; {t} r3 = p * q; {t} r4 = -p;"
      if not e.startswith("u") else f"{t} r1 = p + q; {t} r2 = p - q; {t} r3 = p * q;")
    H(f"div_{t}", f"{t} p, {t} q", f"{t} r = p / q;")
    H(f"cmp_{t}", f"{t} p, {t} q", f"{b} r1 = p < q; {b} r2 = p <= q; {b} r3 = p > q; {b} r4 = p >= q; "
      f"{b} r5 = p == q; {b} r6 = p != q;")
    if e != "double":
        H(f"rem_{t}", f"{t} p, {t} q", f"{t} r = p % q;")
    if not is_scalar(t):
        H(f"scalar_ops_{t}", f"{t} p, {e} q", f"{t} r1 = p + q; {t} r2 = q - p; {t} r3 = p * q;")
        H(f"scalar_div_{t}", f"{t} p, {e} q", f"{t} r = p / q;")
        H(f"scalar_cmp_{t}", f"{t} p, {e} q", f"{b} r1 = p < q; {b} r2 = q <= p; {b} r3 = p == q;")
for t in H_INT + H_INT_W:
    H(f"bitops_{t}", f"{t} p, {t} q", f"{t} r1 = p & q; {t} r2 = p | q; {t} r3 = p ^ q; {t} r4 = ~p;")
    H(f"shift_{t}", f"{t} p, {t} q", f"{t} r1 = p << q; {t} r2 = p >> q;")
H_CONV = ["float3", "half3", "double3", "int3", "uint3", "int16_t3", "uint16_t3", "int64_t3", "uint64_t3", "bool3"]
for s in H_CONV:
    for d in H_CONV:
        if s != d:
            H(f"conv_{s}_{d}", f"{s} p", f"{d} r = {d}(p);")
            H(f"conv_{s[:-1]}_{d[:-1]}", f"{s[:-1]} p", f"{d[:-1]} r = {d[:-1]}(p);")
H("conv_float4_int4", "float4 p", "int4 r = int4(p);")
H("conv_float4_uint4", "float4 p", "uint4 r = uint4(p);")
H("conv_uint4_float4", "uint4 p", "float4 r = float4(p);")
H("conv_float3x3_int3x3", "float3x3 p", "int3x3 r = p;")
H("conv_int3x3_float3x3", "int3x3 p", "float3x3 r = p;")
# functions on a function result and on a swizzle, with an integer or bool argument
for f in "sqrt sin exp floor abs saturate rcp normalize length".split():
    r = "float" if f == "length" else "float3"
    H(f"{f}_int_arg", "int3 p", f"{r} r = {f}(p);" if f != "abs" else "int3 r = abs(p);")
    H(f"{f}_uint_arg", "uint3 p", f"{r} r = {f}(p);" if f != "abs" else "uint3 r = abs(p);")
    H(f"{f}_swz_arg", "float4 p", f"{r} r = {f}(p.wyx);")

# ---------------------------- GLSL -------------------------------------------
G_F32 = G_FLOAT
fn_cases(G, "radians degrees sin cos tan asin acos atan sinh cosh tanh asinh acosh atanh exp log exp2 log2".split(), G_F32, 1)
fn_cases(G, "sqrt inversesqrt abs sign floor trunc round roundEven ceil fract".split(), G_FLOAT + G_DOUBLE, 1)
fn_cases(G, ["isnan", "isinf"], G_FLOAT + G_DOUBLE, 1, g_bool)
fn_cases(G, ["atan", "pow"], G_F32, 2, tag="2")
fn_cases(G, "mod min max step".split(), G_FLOAT + G_DOUBLE, 2)
fn_cases(G, "clamp mix smoothstep fma".split(), G_FLOAT + G_DOUBLE, 3)
fn_cases(G, ["min", "max"], G_INT + G_INT_W, 2)
fn_cases(G, ["clamp"], G_INT + G_INT_W, 3)
fn_cases(G, ["abs", "sign"], ["int", "ivec2", "ivec3", "ivec4", "i16vec3", "i64vec3"], 1)
fn_cases(G, ["bitfieldReverse"], G_INT, 1)
fn_cases(G, ["bitCount", "findLSB", "findMSB"], G_INT, 1, g_int)
for t in ["float", "vec2", "vec3", "vec4", "double", "dvec3", "f16vec3"]:
    G(f"modf_{t}", f"{t} p", f"{t} i; {t} r = modf(p, i);")
for t in ["float", "vec2", "vec3", "vec4", "f16vec3", "dvec3"]:
    i = g_int(t)
    G(f"frexp_{t}", f"{t} p", f"{i} e; {t} r = frexp(p, e);")
    G(f"ldexp_{t}", f"{t} p, {i} e", f"{t} r = ldexp(p, e);")
for t in ["vec2", "vec3", "vec4", "f16vec2", "f16vec3", "f16vec4", "dvec2", "dvec3", "dvec4"]:
    e = g_elem(t)
    for f in ("dot", "distance"):
        G(f"{f}_{t}", f"{t} p, {t} q", f"{e} r = {f}(p, q);")
    G(f"length_{t}", f"{t} p", f"{e} r = length(p);")
    G(f"normalize_{t}", f"{t} p", f"{t} r = normalize(p);")
    G(f"reflect_{t}", f"{t} p, {t} q", f"{t} r = reflect(p, q);")
    G(f"refract_{t}", f"{t} p, {t} q, {'float' if e == 'double' else e} e", f"{t} r = refract(p, q, e);")
    G(f"faceforward_{t}", f"{t} p, {t} q, {t} u", f"{t} r = faceforward(p, q, u);")
    G(f"mix_scalar_{t}", f"{t} p, {t} q, {e} e", f"{t} r = mix(p, q, e);")
    G(f"clamp_scalar_{t}", f"{t} p, {e} q, {e} u", f"{t} r = clamp(p, q, u);")
    G(f"minmax_scalar_{t}", f"{t} p, {e} q", f"{t} r1 = min(p, q); {t} r2 = max(p, q);")
    G(f"mod_scalar_{t}", f"{t} p, {e} q", f"{t} r = mod(p, q);")
    G(f"mix_bool_{t}", f"{t} p, {t} q, bvec{t[-1]} k", f"{t} r = mix(p, q, k);")
for t in ["vec3", "f16vec3", "dvec3"]:
    G(f"cross_{t}", f"{t} p, {t} q", f"{t} r = cross(p, q);")
for t in ["vec2", "vec3", "vec4", "f16vec3", "dvec3", "ivec3", "ivec4", "uvec3", "i16vec3", "i64vec3"]:
    b = g_bool(t)
    G(f"rel_{t}", f"{t} p, {t} q", f"{b} r1 = lessThan(p, q); {b} r2 = lessThanEqual(p, q); {b} r3 = greaterThan(p, q); "
      f"{b} r4 = greaterThanEqual(p, q); {b} r5 = equal(p, q); {b} r6 = notEqual(p, q);")
    G(f"eq_{t}", f"{t} p, {t} q", "bool r1 = p == q; bool r2 = p != q;")
for t in G_MAT:
    e, n = g_elem(t), t[-1]
    c = t[-3] if t[-2] == "x" else n
    p = {"float": "", "double": "d", "float16_t": "f16"}[e]
    G(f"transpose_{t}", f"{t} p", f"{p}mat{n}x{c} r = transpose(p);")
    G(f"matrixCompMult_{t}", f"{t} p, {t} q", f"{t} r = matrixCompMult(p, q);")
    G(f"mat_ops_{t}", f"{t} p, {t} q, {e} e", f"{t} r1 = p + q; {t} r2 = p - q; {t} r3 = p * e; {t} r4 = -p; {t} r5 = e + p;")
    G(f"mat_div_{t}", f"{t} p, {t} q", f"{t} r = p / q;")
    G(f"mat_vec_{t}", f"{t} p, {p}vec{c} q", f"{p}vec{n} r = p * q;")
    G(f"vec_mat_{t}", f"{t} p, {p}vec{n} q", f"{p}vec{c} r = q * p;")
    G(f"outerProduct_{t}", f"{p}vec{n} p, {p}vec{c} q", f"{t} r = outerProduct(p, q);")
    G(f"mat_eq_{t}", f"{t} p, {t} q", "bool r1 = p == q; bool r2 = p != q;")
    if c == n:
        G(f"determinant_{t}", f"{t} p", f"{e} r = determinant(p);")
        G(f"inverse_{t}", f"{t} p", f"{t} r = inverse(p);")
for a in (2, 3, 4):
    for b in (2, 3, 4):
        for c in (2, 3, 4):
            G(f"mat_mul_{a}{b}{c}", f"mat{a}x{b} p, mat{c}x{a} q", f"mat{c}x{b} r = p * q;")
for t in G_FLOAT + G_DOUBLE + G_INT + G_INT_W:
    e = g_elem(t)
    neg = "" if e.startswith("u") else f" {t} r4 = -p;"
    G(f"arith_{t}", f"{t} p, {t} q", f"{t} r1 = p + q; {t} r2 = p - q; {t} r3 = p * q;{neg}")
    G(f"div_{t}", f"{t} p, {t} q", f"{t} r = p / q;")
    if not is_scalar(t):
        G(f"scalar_ops_{t}", f"{t} p, {e} q", f"{t} r1 = p + q; {t} r2 = q - p; {t} r3 = p * q;")
        G(f"scalar_div_{t}", f"{t} p, {e} q", f"{t} r = p / q;")
    else:
        G(f"cmp_{t}", f"{t} p, {t} q", "bool r1 = p < q; bool r2 = p <= q; bool r3 = p > q; bool r4 = p >= q; "
          "bool r5 = p == q; bool r6 = p != q;")
for t in G_INT + G_INT_W:
    G(f"rem_{t}", f"{t} p, {t} q", f"{t} r = p % q;")
    G(f"bitops_{t}", f"{t} p, {t} q", f"{t} r1 = p & q; {t} r2 = p | q; {t} r3 = p ^ q; {t} r4 = ~p;")
    G(f"shift_{t}", f"{t} p, {t} q", f"{t} r1 = p << q; {t} r2 = p >> q;")
for t in ["int", "ivec3", "uint", "uvec3", "uvec4"]:
    G(f"bitfieldExtract_{t}", f"{t} p, int o, int w", f"{t} r = bitfieldExtract(p, o, w);")
    G(f"bitfieldInsert_{t}", f"{t} p, {t} q, int o, int w", f"{t} r = bitfieldInsert(p, q, o, w);")
for t in ["uint", "uvec2", "uvec3", "uvec4"]:
    G(f"uaddCarry_{t}", f"{t} p, {t} q", f"{t} c; {t} r = uaddCarry(p, q, c);")
    G(f"usubBorrow_{t}", f"{t} p, {t} q", f"{t} c; {t} r = usubBorrow(p, q, c);")
    G(f"umulExtended_{t}", f"{t} p, {t} q", f"{t} h, l; umulExtended(p, q, h, l);")
    s = t.replace("uvec", "ivec") if t != "uint" else "int"
    G(f"imulExtended_{t}", f"{s} p, {s} q", f"{s} h, l; imulExtended(p, q, h, l);")
for f, n in (("Unorm2x16", 2), ("Snorm2x16", 2), ("Unorm4x8", 4), ("Snorm4x8", 4), ("Half2x16", 2)):
    G(f"pack{f}_v", f"vec{n} p", f"uint r = pack{f}(p);")
    G(f"unpack{f}_v", "uint p", f"vec{n} r = unpack{f}(p);")
G("packDouble2x32_v", "uvec2 p", "double r = packDouble2x32(p);")
G("unpackDouble2x32_v", "double p", "uvec2 r = unpackDouble2x32(p);")
G("bool_vec_fns", "bvec4 p, bvec4 q", "bool r1 = any(p); bool r2 = all(p); bvec4 r3 = equal(p, q); bvec4 r4 = notEqual(p, q);")
G_CONV = ["vec3", "f16vec3", "dvec3", "ivec3", "uvec3", "i16vec3", "u16vec3", "i64vec3", "u64vec3", "bvec3"]
for s in G_CONV:
    for d in G_CONV:
        if s != d:
            G(f"conv_{s}_{d}", f"{s} p", f"{d} r = {d}(p);")
            es, ed = ("bool" if x == "bvec3" else g_elem(x) for x in (s, d))
            G(f"conv_{es}_{ed}", f"{es} p", f"{ed} r = {ed}(p);")
for f in "sqrt sin exp floor fract normalize length".split():
    r = "float" if f == "length" else "vec3"
    if f in ("sin", "exp"):  # the others are ambiguous (float or double)
        G(f"{f}_int_arg", "ivec3 p", f"{r} r = {f}(p);")
        G(f"{f}_uint_arg", "uvec3 p", f"{r} r = {f}(p);")
    G(f"{f}_swz_arg", "vec4 p", f"{r} r = {f}(p.wyx);")
