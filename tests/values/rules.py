"""What tests/values/run.py accepts as equal, and what it does not compare.

* NOT_RUN: cases one of the sides cannot run; NOT_RUN_DXIL: with --dxil;
  NOT_RUN_SPIRV: HLSL without --dxil;
  NOT_RUN_WARP: with --dxil and no --vendor.
* Tolerances: how far a floating-point result may be from the reference.
  Everything that is not listed must agree to the bit (NaN equals NaN, and a
  denormal equals zero, which Vulkan may flush).
* GPU tolerances, and skip_gpu: in addition, for the values of a GPU in gpu/.
* Skips: inputs for which the languages leave the result open, or for which
  the reference is wrong. A skip looks at the operands of the one component,
  so a special value does not hide the other components.
"""

import math
import os
import re
import struct

def read_ids(name):
    with open(os.path.join(os.path.dirname(os.path.abspath(__file__)), name)) as f:
        return {ln.strip() for ln in f if ln.strip() and ln[0] != "#"}


NOT_RUN = read_ids("not_run.txt")
# Operators on C++'s own scalars are not shader-math's: % does not exist for
# floating point (fmod is the spelling), and integer / % << >> are undefined, or
# trap, where a GPU gives some value
NOT_RUN |= {"hv_rem_float", "hv_rem_half"} | {
    f"{lang}v_{op}_{t}" for lang in "hg" for op in ("div", "rem", "shift")
    for t in ("int", "uint", "int16_t", "int64_t")}
# glslang drops the rounding of a mat3 -> f16mat3 constructor (see "Known
# reference bugs" in docs/glsl_interop.md)
NOT_RUN |= {"g_mix_mat_from_half", "g_mix_half_mat_vec", "g_mix_mat_half_mat"}

NOT_RUN_SPIRV = read_ids("not_run_spirv.txt")
# DXIL has no dot for double (DXC reports a validation error)
NOT_RUN_DXIL = {"h_double_dot"}
# WARP removes the device on DXIL's double fma (mad and the matrix products)
NOT_RUN_WARP = {"h_double_mul_mm", "h_double_mul_mixed", "h_double_mul_vm_mixed", "h_double_native_fns",
                "h_double_scalar_fns"}

EPS = {"f": 2.0 ** -23, "h": 2.0 ** -10, "d": 2.0 ** -52}
FMAX = {"f": 3.4028235e38, "h": 65504.0, "d": 1.7976931348623157e308}
FTINY = {"f": 2.0 ** -126, "h": 2.0 ** -23, "d": 2.0 ** -1022}
INT_RANGE = {"i": (-2 ** 31, 2 ** 31 - 1), "u": (0, 2 ** 32 - 1), "s": (-2 ** 15, 2 ** 15 - 1), "t": (0, 2 ** 16 - 1),
             "l": (-2 ** 63, 2 ** 63 - 1), "m": (0, 2 ** 64 - 1)}

# (functions, relative tolerance in ulps, absolute tolerance). Mesa
# evaluates these with approximations of its own: asin / acos to about 4e-4,
# atan to 2e-6, and sinh / tanh / asinh as differences, which lose the bits of
# a small argument. The logarithm of a value next to 1 is good to about 2e-7.
TOLERANCES = [
    ("asin acos", {"f": 8, "h": 4}, {"f": 5e-4, "h": 2e-3}),
    ("atan atan2", {"f": 200, "h": 4}, {}),
    ("sinh tanh asinh atanh acosh", {"f": 24, "h": 8}, {"f": 1.3e-7, "h": 1.5e-3}),
    ("sin cos tan sincos", {"f": 4, "h": 2}, {}),
    ("exp exp2 cosh", {"f": 12, "h": 4}, {}),
    ("log log2 log10", {"f": 32, "h": 4}, {"f": 2e-7}),
    ("pow", {"f": 24, "h": 6}, {}),
    ("ldexp", {"f": 4, "h": 4}, {}),
    ("smoothstep", {"f": 4, "h": 4, "d": 4}, {}),
    ("normalize length distance", {"f": 4, "h": 4, "d": 4}, {}),
]
# Sums of products: the rounding (and whether a step is fused) is relative to
# the largest intermediate value, not to the result, which can cancel out.
SUMS = "mul dot cross lerp mix mad fma distance reflect refract determinant"
SUM_ULPS = 8
# HLSL and GLSL leave the order of evaluation open there, so near the range's
# end one order overflows and another does not
ORDER = "the order of evaluation decides what overflows"


# set by run.py: the reference is DXC's DXIL. Its SPIR-V differs in some functions,
# where shader-math follows the DXIL (docs/slang_compat.md)
DXIL = False
# set by run.py: the reference is the values of a GPU in gpu/, not lavapipe's. A
# GPU has a precision of its own, which D3D12 and Vulkan bound only loosely.
# These are what the Tesla T4 needs, with little room
GPU = False
# with DXIL: they are WARP's
WARP = False
GPU_TOLERANCES = [
    ("rcp sqrt rsqrt inversesqrt", {"f": 2, "h": 2, "d": 2}, {}),
    ("tanh", {"f": 100}, {}),
    ("pow", {"f": 64, "h": 10}, {}),
    ("unpackUnorm4x8 unpackSnorm4x8", {"f": 1}, {}),
]


def calls(names, text):
    return re.search(r"\b(?:%s)\s*\(" % "|".join(names.split()), text) is not None


def finite(*xs):
    return all(x is not None and math.isfinite(x) for x in xs)


def isnan(x):
    return isinstance(x, float) and math.isnan(x)


def split_args(text, at):
    """The arguments of the call whose '(' is text[at]."""
    out, depth, cur = [], 0, ""
    for ch in text[at:]:
        depth += (ch in "([{") - (ch in ")]}")
        if depth == 0:
            return out + [cur.strip()]
        if ch == "," and depth == 1:
            out.append(cur.strip())
            cur = ""
        elif not (ch == "(" and depth == 1 and not cur and not out):
            cur += ch
    return out


class Rule:
    def __init__(self, c):
        self.c, self.lang = c, c.lang
        self.spirv = c.lang == "hlsl" and not DXIL
        self.names = {n: (k, t) for k, (t, n) in enumerate(c.params)}
        self.kinds = {t.kind for t, _ in c.params}
        self.expr, self.ops = {}, {}
        for t, name in c.locals:
            m = re.search(rf"\b{name}\s*=\s*([^;=][^;]*)", c.body)
            e = m.group(1) if m else ""
            again = len(re.findall(rf"\b{name}\b[\w.\[\]]*\s*[-+*/%&|^]?=[^=]", c.body)) > 1
            e = c.body if len(c.locals) == 1 or not e or again else e
            self.expr[name] = re.sub(r"\(\w+\)(?=\w)", "", e)  # without casts: (float3x3)m

    # ---- operands
    def value(self, text, t, i, inp):
        """Value of an operand at component i of a result of type t: a parameter, one of its components, a literal."""
        text = re.sub(r"^u?int16_t\((\d+)\)$", r"\1", text.strip())
        try:
            return float(text.rstrip("fFhHuUlL")) if "." in text else int(text.rstrip("uUlL"))
        except ValueError:
            pass
        m = re.fullmatch(r"(\w+)(?:\.([xyzw]+))?", text)
        if not m or m.group(1) not in self.names:
            return None
        k, pt = self.names[m.group(1)]
        v = inp[k]
        if m.group(2):
            s = m.group(2)
            return v["xyzw".index(s[i if len(s) > 1 else 0])]
        if len(v) == 1:
            return v[0]
        if pt.inner and t.inner:  # matrices of different shapes line up by row and column
            i = i // t.inner * pt.inner + i % t.inner
        return v[i] if i < len(v) else None

    def args(self, names, e, t, i, inp):
        for m in re.finditer(r"\b(?:%s)\s*(?=\()" % "|".join(names.split()), e):
            yield [self.value(a, t, i, inp) for a in split_args(e, m.end())]

    def binary(self, sym, e, t, i, inp):
        for m in re.finditer(r"(?<![\w.])([\w.]+)\s*%s=?\s*([\w.]+)" % sym, e):
            a, b = m.groups()
            if a not in self.names and a in self.expr:  # r = a; r %= b
                a = self.expr[a].split(";")[0].split("=")[-1].strip()
            yield self.value(a, t, i, inp), self.value(b, t, i, inp)

    # ---- skips
    def skip(self, t, name, i, inp):
        """Why component i of the local `name` (of type t) is not compared, or None."""
        e, kind = self.expr[name], t.kind
        near = [self.value(n, t, i, inp) for n in self.names]
        near = [x for x in near if x is not None]
        every = [x for v in inp for x in v]
        reduced = calls("any all", e)
        if any(map(isnan, every if reduced else near)):
            if "!=" in e or "!a" in e or "bool" in e or "bmat" in e or "bool" in t.name or calls("any all select", e):
                if self.spirv:
                    return "DXC's SPIR-V compares a NaN with 0 (or by !=) as equal; its DXIL, like C++, as different"
                # DXIL is fast-math. Vectors compare a NaN as C++ does; the
                # elements of a matrix were seen to compare it either way
                # (m != n false, m < n true)
                if self.lang == "hlsl" and any(re.fullmatch(r"\w+\dx\d", pt.name) and re.search(rf"\b{n}\b", e)
                                               for n, (_, pt) in self.names.items()):
                    return "DXC's DXIL assumes that there is no NaN, and compares one in a matrix either way"
        if "packSnorm" in e and any(map(isnan, every)):
            return "packSnorm of NaN is undefined"
        if kind in FMAX and kind != "d" and self.kinds & {"l", "m"} and any(
                isinstance(x, int) and abs(x) >= 2 ** 31 for x in near):
            return "lavapipe converts 64-bit integers to float through 32 bits"
        if ("h" in self.kinds or kind == "h") and any(isinstance(x, int) and abs(x) > 65504 for x in near):
            return "an integer out of half's range converts to an undefined value"
        if self.lang == "glsl" and kind in "st" and self.kinds == {"h"} and "conv" in self.c.cid and any(map(isnan, near)):
            return "a NaN converts to an undefined integer: lavapipe gives 0 or -32768 for a half, by the CPU it runs on"
        if kind in INT_RANGE and "conv" in self.c.cid and t.outer == 0:
            lo, hi = INT_RANGE[kind]
            if not all(finite(x) and lo - 1 < x < hi + 1 for x in near):
                return "C++ (a cast of its own scalars) leaves a value out of the integer's range undefined"
        if kind in INT_RANGE:
            wraps = "+=" in e and sum(near) >= 2 ** 31  # r += b; r %= 3 with a sum that wraps
            if self.lang == "glsl" and "%" in e and (wraps or any(x < 0 for x in near)):
                return "GLSL leaves % of a negative operand undefined (glslang 15.1 floors, 15.2 truncates)"
            for a, b in [*self.binary("/", e, t, i, inp), *self.binary("%", e, t, i, inp)]:
                if b == 0 or (b == -1 and a in (-2 ** 15, -2 ** 31, -2 ** 63)):
                    return "integer division by zero or overflow"
            for a in [*self.args("bitfieldExtract", e, t, i, inp), *self.args("bitfieldInsert", e, t, i, inp)]:
                if a[-2] < 0 or a[-1] < 0 or a[-2] + a[-1] > 32:
                    return "bitfields out of the 32 bits are undefined"
        for a, *_ in self.args("frexp", self.c.body, t, i, inp):
            if re.search(rf"\b{name}(\.\w+|\[\d\])?\s*\)", self.c.body) and a is not None and not finite(a):
                return "frexp's exponent of infinity and NaN is undefined"
        for a, *_ in self.args("frexp", e, t, i, inp):
            if self.spirv and "+" in e and a is not None and a < 0:
                return "DXC's SPIR-V keeps the sign of frexp's mantissa; its DXIL agrees with C++"
        for a in self.args("atan2", e, t, i, inp) if self.spirv else ():
            zero = FTINY["h"] / 2 if "h" in self.kinds else 0  # what can become one as a half
            if None not in a and abs(a[0]) <= zero and a[1] < 0:
                return "DXC's SPIR-V keeps the sign of a zero y in atan2; its DXIL agrees with C++"
        for a, *_ in [*self.args("sin cos tan sincos", e, t, i, inp)]:
            if a is not None and finite(a) and abs(a) > 1e5:
                return "lavapipe's sine loses its period for huge arguments"
        for a, *_ in self.args("firstbithigh", e, t, i, inp):
            if WARP and a == -1 and "l" in self.kinds:
                return "WARP finds a bit in an int64_t of -1, where DXIL's FirstbitSHi returns -1"
        if GPU:
            why = self.skip_gpu(e, t, i, inp, near)
            if why:
                return why
        for a, *_ in self.args("sinh cosh", e, t, i, inp):
            low = {"f": 88.7, "h": 11.0}.get(kind)
            if low and a is not None and low < abs(a) < low + 0.8:
                return "exp(x) overflows before exp(x) / 2 does"
        for a, *_ in self.args("round roundEven", e, t, i, inp):
            if kind == "d" and a is not None and finite(a) and abs(a) % 1 == 0.5:
                return "lavapipe rounds double ties toward zero"
        for a, *_ in self.args("sqrt", e, t, i, inp):
            if "d" in self.kinds and a is not None and -1e-300 < a < 0:
                return "lavapipe takes a tiny negative double for 0"
        for a, *_ in self.args("asinh acosh", e, t, i, inp):
            if a is not None and not isnan(a) and abs(a) > math.sqrt(FMAX[kind]) / 2:
                return "Mesa's asinh / acosh square the argument, which overflows"
        for a, *_ in self.args("acosh", e, t, i, inp):
            if a is not None and a < 1:
                return "acosh of less than 1 is undefined"
        for _, b in self.args("ldexp", e, t, i, inp):
            if b is not None and finite(b) and b < {"h": -14, "f": -126, "d": -1022}.get(kind, -math.inf):
                return "exp2(e) is a denormal, with few bits or flushed to 0"
        for a in self.args("atan atan2", e, t, i, inp):
            if len(a) != 2 or None in a:
                continue
            if DXIL:  # two zeros and two infinities have the values of its atan(y / x)
                if not all(map(math.isinf, a)) and (not finite(*a) or a[0] and abs(a[1]) > FMAX[kind] / 8):
                    return "the GPU divides by multiplying with the reciprocal, which underflows"
            elif a[0] == a[1] == 0 or not finite(*a):
                return "atan2 of two zeros or infinities is undefined"
        for x, y in self.args("pow", e, t, i, inp):
            if x is None or y is None:
                continue
            if x < 0 or (x == 0 and y <= 0) or not finite(x, y):
                if x < 0 and y not in (1, 2) and finite(x, y):
                    continue  # NaN on both sides
                return "pow outside x > 0 is undefined, and constant exponents are folded"
        for lo, hi, x in self.args("smoothstep", e, t, i, inp):
            if lo is not None and hi is not None and not (lo < hi and finite(lo, hi)):
                return "smoothstep needs lo < hi"
        for a, b in [*self.args("fmod", e, t, i, inp), *self.binary("%", e, t, i, inp)]:
            k = "h" if self.kinds & FMAX.keys() == {"h"} else kind
            if a is None or b is None:
                continue  # an operand that is an expression: compared
            if kind in FMAX and not (finite(a, b) and b != 0 and abs(a / b) < 0.1 / EPS[k]):
                return "the reference's a - b * trunc(a / b) is not fmod for huge or infinite quotients"
        if calls("lit", e) and (i == 2 or any(map(isnan, every))):
            return "DXC's SPIR-V computes lit wrongly (n.h * m for its power); its DXIL agrees with C++"
        if calls("msad4", e) and i > 0:
            return "DXC's SPIR-V shifts msad4's source the wrong way; its DXIL agrees with C++"
        if (self.is_sum(e) or calls("length normalize inverse", e)) and kind in FMAX:
            whole = calls("mul dot cross length distance normalize reflect refract determinant inverse", e) or any(
                t.inner for t, _ in self.c.params)
            seen = inp if whole else [near]
            k = "h" if "h" in self.kinds else kind
            if not finite(*[x for v in seen for x in v]) or not self.scale(e, seen) <= math.sqrt(FMAX[k]) / 4:
                return ORDER
        if calls("normalize", e) and max(map(abs, inp[0])) < 1e-18:
            return "the squared length underflows"
        for m in re.finditer(r"\binverse\s*(?=\()", e):
            # the matrix that is inverted, where it is an input by its name
            arg = split_args(e, m.end())[:1]
            if self.degenerate(inp[self.names[arg[0]][0]] if arg and arg[0] in self.names else inp[0]):
                return "the matrix is close to singular"
        if calls("refract", e):
            k, size = self.refract(e, inp)
            if abs(k) < 0.05 * size:
                return "refract is ill-conditioned at the critical angle"
        return None

    def skip_gpu(self, e, t, i, inp, near):
        """What the languages leave open and lavapipe happens to compute like C++."""
        kind = t.kind
        if kind in INT_RANGE and (any(map(isnan, near)) or "BitsTo" in e and any(map(isnan, [x for v in inp for x in v]))):
            return "the bits of a NaN, or a NaN converted to an integer"
        wraps = "+=" in e and sum(x for x in near if finite(x)) >= 2 ** 31  # r += b; r %= 3 with a sum that wraps
        if self.spirv and kind in INT_RANGE and "%" in e and (wraps or any(x < 0 for x in near)):
            return "Vulkan leaves % of a negative operand undefined; DXIL agrees with C++"
        if kind in INT_RANGE and ("<<" in e or ">>" in e):
            bits = {"s": 16, "t": 16, "l": 64, "m": 64}.get(kind, 32)
            for op in ("<<", ">>"):
                for _, b in self.binary(op, e, t, i, inp):
                    if b is not None and not 0 <= b < bits:
                        return "GLSL leaves shifts by the width or more undefined"
        for a, *_ in self.args("sin cos tan sincos", e, t, i, inp):
            if not DXIL and self.kinds == {"h"} and a is not None and finite(a) and abs(a) > 64:
                return "the GPU's half sine loses its period"
        for a, b in self.binary("/", e, t, i, inp):
            if a is not None and b is not None and kind in FMAX and (
                    not finite(a, b) or abs(b) > FMAX[kind] / 8 or b and abs(a / b) < FTINY[kind]):
                return "the GPU divides by multiplying with the reciprocal, which underflows"
        for a in self.args("smoothstep", e, t, i, inp):
            if finite(*a) and max(map(abs, a)) > FMAX[kind] / 8:
                return "the GPU divides by multiplying with the reciprocal, which underflows"
        if calls("faceforward", e) and max((abs(x) for v in inp[1:] for x in v if not isnan(x)), default=0) > math.sqrt(FMAX[kind]):
            return ORDER
        for a, b in self.args("mod", e, t, i, inp):
            k = "h" if self.kinds & FMAX.keys() == {"h"} else kind
            if a is not None and b is not None and not (finite(a, b) and b != 0 and abs(a / b) < 0.1 / EPS[k]):
                return "x - y * floor(x / y) is inexact for huge quotients"
            if k == "h" and a is not None and b and abs(b * math.floor(a / b)) > FMAX["h"]:
                return ORDER  # y * floor(x / y) as a half; the GPU does not round it
        return None

    def same_on_gpu(self, t, i, e, r, v, inp):
        kind = t.kind
        if self.lang == "glsl" and calls("packHalf2x16", e):  # toward zero, each half
            return all(x == y or y == x + 1 for x, y in ((r & 0xFFFF, v & 0xFFFF), (r >> 16, v >> 16)))
        if not isinstance(r, float) or isnan(r) or isnan(v):
            return False
        if kind == "h" and self.lang == "glsl" and abs(r) == FMAX["h"] and v == math.copysign(math.inf, r):
            return True  # rounded toward zero
        if self.spirv and kind == "f" and "(half" in self.c.body and v == (
                struct.unpack("<e", struct.pack("<e", r))[0] if abs(r) <= FMAX["h"] else math.copysign(math.inf, r)):
            return True  # NVIDIA's Vulkan driver leaves out the conversion to half and back
        if not finite(r, v):
            return False
        k = "h" if "h" in self.kinds and not self.widens(e) else kind
        eps, d = EPS[k], abs(r - v)
        for names, ulps, floor in GPU_TOLERANCES:
            if calls(names, e) and d <= ulps.get(k, 0) * eps * abs(r) + floor.get(k, 0):
                return True
        if "/" in e and d <= 2 * eps * abs(r):
            return True
        if kind == "h" and self.lang == "glsl" and self.kinds != {"h"} and d <= EPS["h"] * abs(v):
            return True  # rounded toward zero
        for a, *_ in self.args("sin cos tan sincos", self.c.body, t, i, inp):
            if a is None:
                continue
            most = {"f": 3.5e-7, "h": 2e-3, "d": 4e-6 if WARP else 3.5e-7}[k] * max(1.0, abs(a))
            if d <= most * (2 * (1 + r * r) if calls("tan", e) else 1):
                return True
        for a, b in self.args("mod", e, t, i, inp):
            if a is not None and b is not None and min(d, abs(d - abs(b))) <= 4 * eps * max(abs(a), abs(b)):
                return True
        return False

    def is_sum(self, e):
        return calls(SUMS, e) or any(t.inner for t, _ in self.c.params) and "*" in e or (
            re.search(r"\) [+*] |[+*] \w+\(|\* \w+ [+-]", e) is not None)

    def scale(self, e, inp):
        """Upper bound (up to a small factor) of the intermediate values."""
        mags = [max([1.0] + [abs(x) for x in v if finite(x)]) for v in inp]
        m = re.search(r"\bdeterminant\((\w+)\)", e)
        if m and m.group(1) in self.names:
            k, t = self.names[m.group(1)]
            return math.prod([mags[k]] * min(t.outer, t.inner))
        if calls("length normalize distance", e) and not calls("dot cross reflect refract", e):
            return max(mags)
        if not (calls(SUMS, e) or calls("normalize pow exp", e) or "*" in e or "/" in e):
            return 2 * sum(mags)  # additions only: f(a) + g(b), each argument at most twice
        s = math.prod(mags)
        # an argument used twice, as in mad(h, h, 0.5), or squared
        s *= math.prod(m for m, (_, n) in zip(mags, self.c.params) if len(re.findall(rf"\b{n}\b", e)) > 1)
        if calls("refract", e) and finite(*[x for v in inp for x in v]):
            # eta * i - (eta * d + sqrt(k)) * n, where sqrt(k) is no larger than sqrt(size)
            s = max(s, self.refract(e, inp)[1] * max(mags))
        for m in re.finditer(r"\breflect\s*(?=\()", e):  # i - 2 * dot(n, i) * n, with n a literal
            s *= max([1.0] + [abs(float(x)) for x in split_args(e, m.end()) if re.fullmatch(r"-?[\d.]+", x)]) ** 2
        return s * max(mags) if calls("reflect refract", e) else s

    def degenerate(self, m):
        n = int(math.sqrt(len(m)))
        a = [[float(x) for x in m[r * n:r * n + n]] for r in range(n)]
        size, det = max(1e-300, max(map(abs, m))), 1.0
        for c in range(n):
            p = max(range(c, n), key=lambda r: abs(a[r][c]))
            if a[p][c] == 0:
                return True
            a[c], a[p] = a[p], a[c]
            det *= a[c][c] / size
            for r in range(c + 1, n):
                f = a[r][c] / a[c][c]
                a[r] = [x - f * y for x, y in zip(a[r], a[c])]
        return abs(det) < 1e-2

    def refract(self, e, inp):
        """k = 1 - eta^2 * (1 - dot(n, i)^2) of the call, and the size of its terms."""
        m = re.search(r"\brefract\s*(?=\()", e)
        i, n, eta = [inp[self.names[a][0]] if a in self.names else [float(a)] for a in split_args(e, m.end())]
        width = min([len(v) for v in (i, n) if len(v) > 1] or [1])
        i, n = [v * width if len(v) == 1 else v[:width] for v in (i, n)]
        d = sum(x * y for x, y in zip(i, n))
        most, eta2 = sum(abs(x * y) for x, y in zip(i, n)), eta[0] * eta[0]  # not **, which raises on overflow
        return 1 - eta2 * (1 - d * d), 1 + eta2 * (1 + most * most)

    # ---- comparison
    def same_as_dxil(self, e, r, v):
        """Whether v is what DXIL computes where DXC's SPIR-V computes r."""
        if calls("f32tof16", e):  # to the nearest, not toward zero; another NaN
            return v == r - 1 or min(r & 0x7FFF, v & 0x7FFF) > 0x7C00
        if calls("D3DCOLORtoUBYTE4", e):  # another constant
            return abs(v - r) == 1
        if calls("frexp", e):  # with the sign of the argument; infinity and NaN as they are
            return v == -r > 0 or not finite(r) and 0.5 <= v < 1
        return calls("modf", e) and r == 0 and isnan(v)  # of an infinity

    def same(self, t, name, i, r, v, inp):
        if r == v or (isnan(r) and isnan(v)):
            return True
        if self.spirv and self.same_as_dxil(self.expr[name], r, v):
            return True
        if GPU and self.same_on_gpu(t, i, self.expr[name], r, v, inp):
            return True
        if not isinstance(r, float):
            return False
        if not finite(r, v):  # one ulp apart at the end of the range
            return calls("pow", self.expr[name]) and not isnan(r) and not isnan(v) and r * v > 0 and min(
                abs(r), abs(v)) > 0.99 * FMAX["h" if "h" in self.kinds and not self.widens(self.expr[name]) else t.kind]
        e, kind, d = self.expr[name], t.kind, abs(r - v)
        # a half function's result can be stored in a float
        k = "h" if "h" in self.kinds and not self.widens(e) else kind
        eps = EPS[k]
        if d <= 2 * FTINY[k]:
            return True
        for names, ulps, floor in TOLERANCES:
            if calls(names, e) and d <= ulps.get(k, 0) * eps * abs(r) + floor.get(k, 0):
                return True
        # Mesa computes exp and pow as exp2 of a product, whose rounding error grows with it
        for a, *_ in self.args("exp sinh cosh", e, t, i, inp):
            if a is not None and finite(a) and d <= ((12 if k == "f" else 4) + abs(a)) * eps * abs(r):
                return True
        for a, b in self.args("pow", e, t, i, inp) if r else ():
            near_1 = abs(b) if None not in (a, b) and 0.5 < a < 2 and finite(b) else 0  # the error of log2(a), times b
            if d <= ((24 if k == "f" else 6) + abs(math.log2(abs(r))) + near_1) * eps * abs(r):
                return True
        if self.is_sum(e) and d <= SUM_ULPS * eps * max(abs(r), self.scale(e, inp)):
            return True
        if calls("inverse", e):
            return d <= 500 * eps * max(1.0, abs(r))
        for a, b in [*self.args("fmod", e, t, i, inp), *self.binary("%", e, t, i, inp)]:
            # a quotient next to an integer can round to it
            if a is None or b is None:
                continue
            return min(d, abs(d - abs(b))) <= 4 * eps * max(abs(a), abs(b))
        return False

    def widens(self, e):
        return bool(self.kinds & {"f", "d"}) or self.lang == "glsl" and re.search(r"\d\.\d|\b\d+\b|\bka\b", e)
