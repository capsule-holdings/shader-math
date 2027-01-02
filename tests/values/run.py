#!/usr/bin/env python3
"""Compare the values shader-math computes with the real compilers' output.

Every case (the accepted cases of tests/conformance/cases.py plus
value_cases.py) is one statement list with typed parameters. The same text is
compiled by DXC (HLSL) or glslang (GLSL) and run on Vulkan (lavapipe), and by
a C++ compiler against shader-math, on the same input sets: ordinary values,
and edge values (zeros, infinities, NaN, ties, limits). Every local variable
the case declares is compared.

  run.py --lang hlsl|glsl --runner <vk_batch_runner> [--dxc DXC | --glslang GLSLANG]
         [--cxx CXX] [--save-ref FILE] [--verbose] [-- extra C++ flags]
      run both sides and compare;
  run.py --lang ... --ref FILE [--cxx CXX] [-- extra C++ flags]
      compare with reference values saved by --save-ref (needs no GPU stack,
      so another platform or backend can be checked)
  run.py --lang ... --emit DIR [--dxc DXC | --glslang GLSLANG]
  <runner> $(cat args.txt)      (in DIR)
  run.py --lang ... --results DIR --save-ref FILE
      do the same in steps, to compile and compare on another machine than the
      one with the GPU; give --dxil and --vendor in both
  run.py --lang ... --cxx CXX --gpu-refs [--update-known]
      compare with the values of a real GPU that gpu/ holds (gpu/README.md); also together with the first two forms
  run.py --lang ... --probe [--dxc | --glslang [--runner] | --cxx]
      compile (and with --runner, run) every case on its own and list the ones that fail

  --dxil compiles the HLSL to DXIL, for d3d12_batch_runner (WARP or a GPU), in place of SPIR-V.
  --vendor picks the GPU of that PCI vendor id (10de is NVIDIA) in place of the runner's default device.
  --syntax compiles the C++ side between the opt-in headers for shader syntax.

  --seeds 1,2 also compares on other random inputs, with the kernels and the C++ code compiled once.

rules.py holds the tolerances and what is not compared, with the reasons.
Exit codes: 0 = match, 1 = mismatch or error, 77 = the device lacks a type.
"""

import argparse
import array
import collections
import concurrent.futures
import hashlib
import importlib.util
import lzma
import math
import os
import random
import re
import struct
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path[:0] = [HERE, os.path.join(ROOT, "tests", "conformance")]
sys.dont_write_bytecode = True
import cases  # noqa: E402
import rules  # noqa: E402
import value_cases  # noqa: E402

_spec = importlib.util.spec_from_file_location("conformance", os.path.join(ROOT, "tests", "conformance", "run.py"))
conformance = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(conformance)

# ---- types -------------------------------------------------------------------
KINDS = ["f", "h", "d", "i", "u", "s", "t", "l", "m", "b"]  # s / t: 16-bit, l / m: 64-bit int / uint
WORDS = {"d": 2, "l": 2, "m": 2}
H_ELEM = {"float": "f", "half": "h", "float16_t": "h", "double": "d", "int": "i", "uint": "u", "dword": "u",
          "int16_t": "s", "uint16_t": "t", "int64_t": "l", "uint64_t": "m", "bool": "b", "float32_t": "f",
          "float64_t": "d", "int32_t": "i", "uint32_t": "u", "min16float": "h", "min10float": "h", "min16int": "s", "min12int": "s",
          "min16uint": "t"}
G_VEC = {"vec": "f", "f16vec": "h", "f32vec": "f", "f64vec": "d", "dvec": "d", "ivec": "i", "uvec": "u", "i32vec": "i",
         "u32vec": "u", "i16vec": "s", "u16vec": "t", "i64vec": "l", "u64vec": "m", "bvec": "b"}
G_MAT = {"mat": "f", "f16mat": "h", "dmat": "d", "f32mat": "f", "f64mat": "d"}

Type = collections.namedtuple("Type", "name kind outer inner")  # outer x inner elements; 0 = no such dimension


def parse_type(lang, name):
    """Type of a type name, or None when it is not a numeric type."""
    if name in H_ELEM:
        return Type(name, H_ELEM[name], 0, 0)
    if lang == "hlsl":
        m = re.fullmatch(r"(?:vector|matrix)\s*<\s*(\w+)\s*,\s*(\d)\s*(?:,\s*(\d)\s*)?>", name)
        if not m:
            m = re.fullmatch(r"(\w+?)([1-4])(?:x([1-4]))?", name)
        if not m or m.group(1) not in H_ELEM:
            return None
        return Type(name, H_ELEM[m.group(1)], int(m.group(2)), int(m.group(3) or 0))
    m = re.fullmatch(r"(\w*?vec)([2-4])", name)
    if m and m.group(1) in G_VEC:
        return Type(name, G_VEC[m.group(1)], int(m.group(2)), 0)
    m = re.fullmatch(r"(\w*?mat)([2-4])(?:x([2-4]))?", name)
    if m and m.group(1) in G_MAT:
        return Type(name, G_MAT[m.group(1)], int(m.group(2)), int(m.group(3) or m.group(2)))
    return None


def elements(t):
    return max(t.outer, 1) * max(t.inner, 1)


TYPE_RE = r"(?:vector\s*<[^>]*>|matrix\s*<[^>]*>|\w+)"


def params_of(lang, text):
    out = []
    for p in text.split(","):
        tname, name = p.split()
        out.append((parse_type(lang, tname), name))
    return out


def locals_of(lang, body):
    """(Type, name) of every variable the case declares at the top level."""
    out, depth, start, stmts = [], 0, 0, []
    for i, ch in enumerate(body):
        depth += (ch in "{(") - (ch in "})")
        if ch == ";" and depth == 0:
            stmts.append(body[start:i].strip())
            start = i + 1
    for st in stmts:
        m = re.match(r"(?:const\s+)?(%s)\s+(.*)$" % TYPE_RE, st, re.S)
        t = m and parse_type(lang, re.sub(r"\s+", " ", m.group(1)))
        if not t:
            continue
        depth, cur, parts = 0, "", []
        for ch in m.group(2):
            depth += (ch in "({[") - (ch in ")}]")
            if ch == "," and depth == 0:
                parts.append(cur)
                cur = ""
            else:
                cur += ch
        for d in parts + [cur]:
            n = re.match(r"\s*(\w+)\s*(=|\[|$)", d)
            if n and n.group(2) != "[":
                out.append((t, n.group(1)))
    return out


Case = collections.namedtuple("Case", "cid lang params body locals")


def corpus(args):
    lang = args.lang
    truth = {}
    with open(os.path.join(ROOT, "tests", "conformance", "expected.tsv")) as f:
        for line in f:
            if not line.startswith("#"):
                cid, verdict, _ = line.split("\t", 2)
                truth[cid] = verdict == "ok"
    # an entry with a condition is left out only with the compilers it is about
    entries = conformance.load_known(os.path.join(ROOT, "tests", "conformance", "known_mismatches.txt"))
    met = conformance.conditions_met(args, {c for c in entries.values() if c}) if args.cxx else set()
    known = {cid for cid, c in entries.items() if c is None or c in met}
    src, text = (cases.HLSL, cases.H_PARAMS) if lang == "hlsl" else (cases.GLSL, cases.G_PARAMS)
    allp = params_of(lang, text)
    for cid, cat, body in src:
        full = f"{lang[0]}_{cid}"
        if args.syntax and SYNTAX_LEFT_OUT.search(body):
            continue
        if truth[full] and full not in known:
            used = [p for p in allp if re.search(rf"\b{p[1]}\b", body)]
            yield Case(full, lang, used, body, locals_of(lang, body))
    for cid, params, body in (value_cases.HLSL if lang == "hlsl" else value_cases.GLSL):
        yield Case(f"{lang[0]}v_{cid}", lang, params_of(lang, params), body, locals_of(lang, body))


# ---- inputs ------------------------------------------------------------------
ARGS, COMPS = 10, 16
INF, NAN = math.inf, math.nan
FMAX = {"f": struct.unpack("<f", b"\xff\xff\x7f\x7f")[0], "h": 65504.0, "d": sys.float_info.max}
FTINY = {"f": 2.0 ** -126, "h": 2.0 ** -14, "d": 2.0 ** -1022}
FBIG = {"f": 2.0 ** 24 + 2, "h": 2050.0, "d": 2.0 ** 53 + 2}
BITS = {"i": 32, "u": 32, "s": 16, "t": 16, "l": 64, "m": 64}
# (name, edge): ordinary sets are compared for every function; edge sets carry
# one special value among ordinary ones, or specials in every component
SETS = ([("small", False)] * 6 + [("unit", False)] * 4 + [("positive", False)] * 6 + [("large", False)] * 4
        + [("one_edge", True)] * 12 + [("all_edge", True)] * 12)
EDGE_FROM = next(i for i, s in enumerate(SETS) if s[1])


def specials(kind):
    if kind in FMAX:
        return [0.0, -0.0, INF, -INF, NAN, 1.0, -1.0, 0.5, 1.5, 2.5, -0.5, -1.5, -2.5, FMAX[kind], -FMAX[kind],
                FTINY[kind], -FTINY[kind], FBIG[kind], -FBIG[kind], 1e-3, 255.5, 0.49999997 if kind != "h" else 0.4998]
    n = BITS[kind]
    if kind in "isl":
        return [0, 1, -1, 2, -2, 7, -7, 2 ** (n - 1) - 1, -2 ** (n - 1), n - 1, n, n + 1, 100, -100]
    return [0, 1, 2, 3, 7, 2 ** (n - 1), 2 ** (n - 1) - 1, 2 ** n - 1, 2 ** n - 2, n - 1, n, n + 1, 100]


def make_value(rng, kind, name, k):
    if kind == "b":
        return rng.random() < 0.5
    if name == "all_edge" or (name == "one_edge" and k == 0):
        return rng.choice(specials(kind))
    if kind in FMAX:
        if name == "unit":
            return rng.uniform(0.01, 0.99)
        if name == "positive":
            return rng.uniform(0.1, 6.0)
        if name == "large":
            return rng.uniform(-1000.0, 1000.0) if kind != "h" else rng.uniform(-100.0, 100.0)
        return rng.uniform(-3.0, 3.0)
    signed = kind in "isl"
    if name == "large":
        top = 2 ** (BITS[kind] // 2 - 1) - 1
        return rng.randint(-top if signed else 0, top)
    if name in ("unit", "positive"):
        return rng.randint(1, 15)
    return rng.randint(-20 if signed else 0, 20)


def to_words(kind, v):
    if kind == "b":
        return [int(v), 0]
    if kind == "f":
        return [*struct.unpack("<I", struct.pack("<f", v)), 0]
    if kind == "h":
        return [*struct.unpack("<H", struct.pack("<e", v)), 0]
    if kind == "d":
        return list(struct.unpack("<II", struct.pack("<d", v)))
    if kind in "lm":
        return [v & 0xFFFFFFFF, (v >> 32) & 0xFFFFFFFF]
    return [v & 0xFFFFFFFF if kind in "iu" else v & 0xFFFF, 0]


def make_inputs(seed=0):
    """words[set][kind][arg][component][2], flat; and the values for reports. The values in gpu/ are those of seed 0."""
    words, values = array.array("I"), {}
    for s, (name, _) in enumerate(SETS):
        for kind in KINDS:
            rng = random.Random(f"{seed}/{s}/{kind}" if seed else f"{s}/{kind}")
            for a in range(ARGS):
                edge_at = rng.randrange(4)
                for c in range(COMPS):
                    v = make_value(rng, kind, name, (c - edge_at) % 4 + (a != s % 3))
                    w = to_words(kind, v)
                    words.extend(w)
                    values[s, kind, a, c] = from_words(kind, w)
    return words, values


def from_words(kind, w):
    if kind == "f":
        return struct.unpack("<f", struct.pack("<I", w[0]))[0]
    if kind == "h":
        return struct.unpack("<e", struct.pack("<H", w[0] & 0xFFFF))[0]
    if kind == "d":
        return struct.unpack("<d", struct.pack("<II", *w))[0]
    if kind in "lm":
        v = w[0] | (w[1] << 32)
        return v - (1 << 64) if kind == "l" and v >> 63 else v
    v = w[0]
    if kind in "st":
        v &= 0xFFFF
        return v - (1 << 16) if kind == "s" and v >> 15 else v
    return v - (1 << 32) if kind == "i" and v >> 31 else v


# ---- source ------------------------------------------------------------------
STRIDE = len(KINDS) * ARGS * COMPS * 2
HLSL_HEAD = """
[[vk::binding(0)]] StructuredBuffer<uint> In : register(t0);
[[vk::binding(1)]] RWStructuredBuffer<uint> Out : register(u0);
static uint cur, S;
#define A(k, a, c) In[S * %d + ((k * %d + a) * %d + c) * 2]
#define A2(k, a, c) In[S * %d + ((k * %d + a) * %d + c) * 2 + 1]
#define I_f(a, c) asfloat(A(0, a, c))
#define I_h(a, c) asfloat16(uint16_t(A(1, a, c)))
#define I_d(a, c) asdouble(A(2, a, c), A2(2, a, c))
#define I_i(a, c) int(A(3, a, c))
#define I_u(a, c) A(4, a, c)
#define I_s(a, c) int16_t(A(5, a, c))
#define I_t(a, c) uint16_t(A(6, a, c))
#define I_l(a, c) int64_t(uint64_t(A(7, a, c)) | (uint64_t(A2(7, a, c)) << 32))
#define I_m(a, c) (uint64_t(A(8, a, c)) | (uint64_t(A2(8, a, c)) << 32))
#define I_b(a, c) (A(9, a, c) != 0)
void O_f(float v) { Out[cur++] = asuint(v); }
void O_h(half v) { Out[cur++] = asuint16(v); }
void O_d(double v) { uint lo, hi; asuint(v, lo, hi); Out[cur++] = lo; Out[cur++] = hi; }
void O_i(int v) { Out[cur++] = uint(v); }
void O_u(uint v) { Out[cur++] = v; }
void O_s(int16_t v) { Out[cur++] = uint(v) & 0xffff; }
void O_t(uint16_t v) { Out[cur++] = uint(v); }
void O_l(int64_t v) { Out[cur++] = uint(v); Out[cur++] = uint(v >> 32); }
void O_m(uint64_t v) { Out[cur++] = uint(v); Out[cur++] = uint(v >> 32); }
void O_b(bool v) { Out[cur++] = v ? 1u : 0u; }
""" % ((STRIDE, ARGS, COMPS) * 2)
GLSL_HEAD = """#version 450
#extension GL_EXT_shader_explicit_arithmetic_types : require
layout(local_size_x = 1) in;
layout(std430, binding = 0) readonly buffer InB { uint In[]; };
layout(std430, binding = 1) buffer OutB { uint Out[]; };
uint cur, S;
#define A(k, a, c) In[S * %d + ((k * %d + a) * %d + c) * 2]
#define A2(k, a, c) In[S * %d + ((k * %d + a) * %d + c) * 2 + 1]
#define I_f(a, c) uintBitsToFloat(A(0, a, c))
#define I_h(a, c) uint16BitsToFloat16(uint16_t(A(1, a, c)))
#define I_d(a, c) packDouble2x32(uvec2(A(2, a, c), A2(2, a, c)))
#define I_i(a, c) int(A(3, a, c))
#define I_u(a, c) A(4, a, c)
#define I_s(a, c) int16_t(A(5, a, c))
#define I_t(a, c) uint16_t(A(6, a, c))
#define I_l(a, c) packInt2x32(ivec2(int(A(7, a, c)), int(A2(7, a, c))))
#define I_m(a, c) packUint2x32(uvec2(A(8, a, c), A2(8, a, c)))
#define I_b(a, c) (A(9, a, c) != 0)
void O_f(float v) { Out[cur++] = floatBitsToUint(v); }
void O_h(float16_t v) { Out[cur++] = uint(float16BitsToUint16(v)); }
void O_d(double v) { uvec2 w = unpackDouble2x32(v); Out[cur++] = w.x; Out[cur++] = w.y; }
void O_i(int v) { Out[cur++] = uint(v); }
void O_u(uint v) { Out[cur++] = v; }
void O_s(int16_t v) { Out[cur++] = uint(int(v)) & 0xffffu; }
void O_t(uint16_t v) { Out[cur++] = uint(v); }
void O_l(int64_t v) { ivec2 w = unpackInt2x32(v); Out[cur++] = uint(w.x); Out[cur++] = uint(w.y); }
void O_m(uint64_t v) { uvec2 w = unpackUint2x32(v); Out[cur++] = w.x; Out[cur++] = w.y; }
void O_b(bool v) { Out[cur++] = v ? 1u : 0u; }
""" % ((STRIDE, ARGS, COMPS) * 2)


def load_expr(lang, t, arg):
    n = elements(t)
    items = ", ".join(f"I_{t.kind}({arg}, {c})" for c in range(n))
    if t.outer == 0:
        return items
    return f"{t.name}({items})"


def store_stmts(t, name):
    if t.outer == 0:
        return f"O_{t.kind}({name});"
    if t.inner == 0:
        return " ".join(f"O_{t.kind}({name}[{i}]);" for i in range(t.outer))
    return " ".join(f"O_{t.kind}({name}[{i}][{j}]);" for i in range(t.outer) for j in range(t.inner))


def case_words(c):
    return sum(elements(t) * WORDS.get(t.kind, 1) for t, _ in c.locals)


def case_function(c, k):
    plist = ", ".join(f"{t.name} {n}" for t, n in c.params)
    stores = " ".join(store_stmts(t, n) for t, n in c.locals)
    return f"void case_{k}({plist})\n{{\n    {c.body}\n    {stores}\n}}\n"


def call(c, k, base):
    args = ", ".join(load_expr(c.lang, t, i) for i, (t, _) in enumerate(c.params))
    return f"    cur = {base}; case_{k}({args});\n"


def shader_source(lang, chunk):
    """Source of a kernel for a list of cases, and its output words per set."""
    fns = "".join(case_function(c, k) for k, c in enumerate(chunk))
    total = sum(case_words(c) for c in chunk)
    calls, off = "", 0
    for k, c in enumerate(chunk):
        calls += call(c, k, f"S * {total} + {off}")
        off += case_words(c)
    if lang == "hlsl":
        return (f"{HLSL_HEAD}{fns}[numthreads(1, 1, 1)]\nvoid main(uint3 g : SV_GroupID)\n{{\n    S = g.x;\n"
                f"{calls}}}\n"), total
    return f"{GLSL_HEAD}{fns}void main()\n{{\n    S = gl_WorkGroupID.x;\n{calls}}}\n", total


def cpp_text(lang, s):
    # Names the C++ platform also declares globally: float16_t (arm_neon.h, see
    # tests/conformance/cases.py), and with libc++ and MSVC scalar round / atan2 / pow
    # (see "Toolchain differences" in docs/compat_mapping.md)
    s = re.sub(r"\bfloat16_t\b", "::shader_math::glsl::float16_t", s)
    return re.sub(r"\b(round|atan2|pow)\(", rf"::shader_math::{lang}::\1(", s)


# What the syntax headers cannot take (docs/conformance.md): their float is a class,
# which is no element type and needs int(s)
SYNTAX_LEFT_OUT = re.compile(r"\bint r = dot\(")


def constant_sets(c, n):
    """The n input sets a case has as constants: some of every kind over the cases."""
    rng, ordinary, edge = random.Random(c.cid), list(range(EDGE_FROM)), list(range(EDGE_FROM, len(SETS)))
    if re.fullmatch(r"[hg][rnmc]\d+_\d+", c.cid):
        edge = ordinary  # random_cases.py compares its cases on these only
    return sorted({*rng.sample(ordinary, (n + 1) // 2), *rng.sample(edge, n // 2)})


def constant_call(c, k, n, words):
    out = f"SM_CONSTANTS void constants_{k}()\n{{\n    switch (set_index) {{\n"
    for s in constant_sets(c, n):
        args = []
        for a, (t, _) in enumerate(c.params):
            items = []
            for i in range(elements(t)):
                at = s * STRIDE + ((KINDS.index(t.kind) * ARGS + a) * COMPS + i) * 2
                bits = words[at] | (words[at + 1] << 32 if WORDS.get(t.kind, 1) == 2 else 0)
                items.append(f"C_{t.kind}({bits:#x}{'ull' if WORDS.get(t.kind, 1) == 2 else 'u'})")
            args.append(", ".join(items) if t.outer == 0 else f"{t.name}({', '.join(items)})")
        out += f"    case {s}: case_{k}({', '.join(args)}); break;\n"
    return out + f"    default: cur += {case_words(c)};\n    }}\n}}\n"


def cpp_source(lang, chunk, index, syntax=False, constant=0):
    prefix = "SM_CASE " if constant else "static "
    fns = "".join(prefix + cpp_text(lang, case_function(c, k)) for k, c in enumerate(chunk))
    if constant:
        words, _ = make_inputs()
        # a function for each case: MSVC takes minutes for one that has them all
        fns = "extern int set_index;\n" + fns + "".join(constant_call(c, k, constant, words) for k, c in enumerate(chunk))
        calls = "".join(f"    constants_{k}();\n" for k in range(len(chunk)))
    else:
        calls = "".join(call(c, k, "cur") for k, c in enumerate(chunk))
    inc = begin = end = ""
    if syntax:
        inc = "#include <shader_math/syntax.hpp>\n"
        begin = f"#include <shader_math/{lang}_syntax_begin.hpp>\n"
        end = "#include <shader_math/syntax_end.hpp>\n"
    return (f'#include "cpp_side.hpp"\n{inc}using namespace {lang};\n'
            f'{"using namespace glsl::int16_literals;" if lang == "glsl" else ""}\n{begin}{fns}{end}'
            f"void run_chunk_{index}()\n{{\n{cpp_text(lang, calls)}}}\n")


def cpp_main(n, stride):
    decl = "".join(f"void run_chunk_{i}();\n" for i in range(n))
    calls = "".join(f"        run_chunk_{i}();\n" for i in range(n))
    return (f'#include "cpp_side.hpp"\n#include <cstdio>\n#include <vector>\nconst std::uint32_t* in_words;\nint set_index;\n'
            f"std::uint32_t* cur;\n{decl}int main(int argc, char** argv)\n{{\n"
            f"    if (argc != 4) return 1;\n"
            f"    const std::size_t sets = {len(SETS)}, stride = {stride}, words = std::stoul(argv[3]);\n"
            f"    std::vector<std::uint32_t> in(sets * stride), out(sets * words);\n"
            f'    std::FILE* f = std::fopen(argv[1], "rb");\n'
            f"    if (!f || std::fread(in.data(), 4, in.size(), f) != in.size()) return 1;\n    std::fclose(f);\n"
            f"    for (std::size_t s = 0; s < sets; ++s) {{\n        in_words = in.data() + s * stride;\n        set_index = int(s);\n"
            f"        cur = out.data() + s * words;\n{calls}"
            f"        if (cur != out.data() + (s + 1) * words) return 2;\n    }}\n"
            f'    f = std::fopen(argv[2], "wb");\n'
            f"    if (!f || std::fwrite(out.data(), 4, out.size(), f) != out.size()) return 1;\n"
            f"    return std::fclose(f);\n}}\n")


# ---- running -----------------------------------------------------------------
def write(path, text):
    with open(path, "w") as f:
        f.write(text)


def sh(cmd, env=None):
    p = subprocess.run(cmd, capture_output=True, text=True, errors="replace", env=env)
    return p.returncode, p.stdout + p.stderr


def shader_cmd(args, src, out):
    if args.lang == "hlsl":
        # DXIL needs 6.6 for the packing and dot4add functions; SPIR-V does not check it
        target = ["-T", "cs_6_6"] if args.dxil else ["-T", "cs_6_2", "-spirv", "-fspv-target-env=vulkan1.2"]
        # -Gis: IEEE strictness, so the compiler does not fold NaN and -0 away
        return [args.dxc, "-E", "main", "-HV", "2021", "-enable-16bit-types", "-Gis", *target,
                "-Fo", out, src]
    return [args.glslang, "-V", "--target-env", "vulkan1.2", "-o", out, src]


def runner_cmd(args, input_path, words, files):
    vendor = ["--vendor", args.vendor] if args.vendor else []
    return [args.runner, *vendor, input_path, str(words), str(len(SETS)), *files]


def parallel(jobs, cmds, env=None):
    with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as ex:
        return list(ex.map(lambda cmd: sh(cmd, env), cmds))


def chunks(seq, n):
    return [seq[i:i + n] for i in range(0, len(seq), n)]


def fail_on(results, names):
    bad = [(n, out) for n, (rc, out) in zip(names, results) if rc != 0]
    for n, out in bad[:3]:
        print(f"{n} failed:\n{out[:3000]}")
    if bad:
        raise SystemExit(1)


def compile_kernels(args, parts, tmp, prefix="k"):
    ext = "hlsl" if args.lang == "hlsl" else "comp"
    cmds = []
    for i, part in enumerate(parts):
        write(f"{tmp}/{prefix}{i}.{ext}", shader_source(args.lang, part)[0])
        cmds.append(shader_cmd(args, f"{tmp}/{prefix}{i}.{ext}", f"{tmp}/{prefix}{i}.spv"))
    fail_on(parallel(args.jobs, cmds), [f"kernel {i}" for i in range(len(parts))])


def run_reference(args, todo, tmp, input_path):
    """{case id: words of all sets} from the real compiler, of the kernels that compile_kernels made."""
    parts = chunks(todo, 64)
    totals = [sum(map(case_words, part)) for part in parts]
    groups = chunks(list(range(len(parts))), max(1, math.ceil(len(parts) / args.jobs)))
    res = parallel(args.jobs, [runner_cmd(args, input_path, max(totals) * len(SETS),
                                          [f"{tmp}/k{i}.{e}" for i in g for e in ("spv", "out")]) for g in groups])
    if any(rc == 77 for rc, _ in res):
        print(res[0][1].strip())
        raise SystemExit(77)
    fail_on(res, [f"runner {g}" for g in groups])
    return read_outputs({f"k{i}": part for i, part in enumerate(parts)}, tmp)


def read_outputs(parts, tmp):
    """{case id: words of all sets} of the parts, {name of the kernel: cases}."""
    ref = {}
    for name, part in parts.items():
        total = sum(map(case_words, part))
        words = array.array("I")
        with open(f"{tmp}/{name}.out", "rb") as f:
            words.frombytes(f.read())
        off = 0
        for c in part:
            n = case_words(c)
            ref[c.cid] = [list(words[s * total + off:s * total + off + n]) for s in range(len(SETS))]
            off += n
    return ref


def emit(args, todo):
    """The kernels, the input and the runner's arguments (one per line, relative to the directory)."""
    os.makedirs(args.emit, exist_ok=True)
    write_inputs(f"{args.emit}/input.bin")
    parts = chunks(todo, 64)
    compile_kernels(args, parts, args.emit)
    most = max(sum(map(case_words, part)) for part in parts)
    files = [f"k{i}.{e}" for i in range(len(parts)) for e in ("spv", "out")]
    write(f"{args.emit}/args.txt", "\n".join(["input.bin", str(most * len(SETS)), str(len(SETS)), *files]) + "\n")
    if args.singles:
        compile_kernels(args, [[c] for c in todo], args.emit, "c")
    print(f"{len(todo)} cases in {len(parts)} kernels")


def read_results(args, todo):
    """What the runner wrote. Of a kernel that failed there, the cases that ran on their own (--singles)."""
    ran, lost = {}, []
    for i in range(0, len(todo), 64):
        if os.path.exists(f"{args.results}/k{i // 64}.out"):
            ran[f"k{i // 64}"] = todo[i:i + 64]
            continue
        for j, c in enumerate(todo[i:i + 64], i):
            if os.path.exists(f"{args.results}/c{j}.out"):
                ran[f"c{j}"] = [c]
            else:
                lost.append(c.cid)
    if lost:
        print(f"no output of {len(lost)} cases: {' '.join(lost)}")
    return read_outputs(ran, args.results)


# ---- saved reference values: a line with the hash of the inputs, then one line
# per case with its hash and its words. A value is only good for the inputs and
# the case it was computed from.
def open_ref(path, mode):
    return lzma.open(path, mode + "t") if path.endswith(".xz") else open(path, mode)


def inputs_hash():
    return hashlib.sha256(make_inputs()[0].tobytes()).hexdigest()[:16]


def case_hash(c):
    text = f"{[(t.name, n) for t, n in c.params]} {[(t.name, n) for t, n in c.locals]} {c.body}"
    return hashlib.sha256(text.encode()).hexdigest()[:8]


def save_ref(path, todo, ref):
    with open_ref(path, "w") as f:
        f.write(f"inputs {inputs_hash()}\n")
        for c in todo:
            if c.cid in ref:
                sets = ";".join(" ".join(f"{w:x}" for w in s) for s in ref[c.cid])
                f.write(f"{c.cid}\t{case_hash(c)}\t{sets}\n")


def load_ref(path, todo):
    """The values of the cases in todo that are as they were when the file was written."""
    now, ref = {c.cid: case_hash(c) for c in todo}, {}
    with open_ref(path, "r") as f:
        if f.readline().split() != ["inputs", inputs_hash()]:
            raise SystemExit(f"{path} was made from other input values: it has to be made again")
        for line in f:
            cid, digest, sets = line.rstrip("\n").split("\t")
            if now.get(cid) == digest:
                ref[cid] = [[int(w, 16) for w in s.split()] for s in sets.split(";")]
    return ref


def cpp_flags(args):
    include = ["-I" + os.path.join(ROOT, "include"), "-I" + HERE]
    if conformance.takes_cl_options(args.cxx):
        # the defaults of CMake's Release builds; /w: the cases convert as shaders do
        return ["/nologo", "/std:c++20", "/Zc:__cplusplus", "/permissive-", "/EHsc", "/bigobj", "/utf-8", "/w",
                *({"-O0": "/Od", "-O1": "/O1", "-O2": "/O2", "-O3": "/O2"}.get(o, o) for o in args.opt.split()),
                *include, *args.extra]
    return ["-std=c++20", *args.opt.split(), *include, *args.extra]


def operator_name_flags(args):
    """HLSL's functions and() and or(), and GLSL's not(), are operators to C++, always with MSVC."""
    if args.cxx and conformance.is_msvc(args.cxx):
        return []
    clang_cl = args.cxx and conformance.takes_cl_options(args.cxx)
    return ["/clang:" * bool(clang_cl) + "-fno-operator-names", "-DSHADER_MATH_NO_OPERATOR_NAMES"]


def compile_cmd(args, src):
    out = ["/Fo" + src + ".o"] if conformance.takes_cl_options(args.cxx) else ["-o", src + ".o"]
    return [args.cxx, *cpp_flags(args), "-c", src, *out]


def link_cmd(args, srcs, exe):
    out = ["/Fe" + exe] if conformance.takes_cl_options(args.cxx) else ["-o", exe]
    return [args.cxx, *cpp_flags(args), *[s + ".o" for s in srcs], *out]


def blame(name, text, out):
    """{index of a case: its first error} from what a compiler says about the source `text` of several cases."""
    owner, k = [None], None  # the case of each line
    for ln in text.split("\n"):
        m = re.match(r"(?:static |SM_CASE )?void case_(\d+)\(", ln)
        k = int(m.group(1)) if m else k
        owner.append(k)
        k = None if ln == "}" else k
    name, bad, last = re.escape(name), {}, ""
    at = re.compile(rf"{name}:(\d+):.*(?:error|requested here|required from)|ERROR: .*{name}:(\d+):"
                    rf"|{name}\((\d+)(?:,\d+)?\): (?:fatal error|error|note: see reference)")
    for ln in out.splitlines():
        if "error" in ln:
            last = re.sub(r"^.*?error:?\s*", "", ln).strip()
        m = at.search(ln)
        if m and owner[int(m.group(1) or m.group(2) or m.group(3))] is not None:
            bad.setdefault(owner[int(m.group(1) or m.group(2) or m.group(3))], last)
    return bad


def compile_cpp(args, todo, tmp):
    """Compile and link the C++ side. Returns the cases that compile, and prints those that do not."""
    parts, texts, rejected = chunks(todo, 100), {}, set()
    write(f"{tmp}/main.cpp", cpp_main(len(parts), STRIDE))
    fail_on([sh(compile_cmd(args, f"{tmp}/main.cpp"), args.env)], ["main.cpp"])
    again = list(range(len(parts)))
    while again:
        for i in again:
            texts[i] = cpp_source(args.lang, parts[i], i, args.syntax, args.constant)
            write(f"{tmp}/c{i}.cpp", texts[i])
        results = list(zip(again, parallel(args.jobs, [compile_cmd(args, f"{tmp}/c{i}.cpp") for i in again], args.env)))
        again = []
        for i, (rc, out) in results:
            if rc:
                bad = blame(f"c{i}.cpp", texts[i], out)
                if not bad:
                    fail_on([(rc, out)], [f"c{i}.cpp"])
                for k, why in sorted(bad.items()):
                    c = parts[i][k]
                    print(f"does not compile: {c.cid}: ({', '.join(t.name + ' ' + n for t, n in c.params)}) {c.body}\n     {why[:300]}")
                    rejected.add(c.cid)
                parts[i] = [c for k, c in enumerate(parts[i]) if k not in bad]
                again.append(i)
    srcs = [f"{tmp}/main.cpp"] + [f"{tmp}/c{i}.cpp" for i in range(len(parts))]
    fail_on([sh(link_cmd(args, srcs, f"{tmp}/cpp" + ".exe" * conformance.takes_cl_options(args.cxx)), args.env)], ["link"])
    if rejected:
        print(f"{args.lang}: {len(rejected)} of {len(todo)} cases do not compile")
    return [c for c in todo if c.cid not in rejected]


HALF_NAME = re.compile(r"\b(?:half|float16_t|f16vec|f16mat|min16float|min10float|pack2x16float|packFloat2x16)|\d(?:[hH]|hf|HF)\b")


def set_compiler(args):
    """What there is to know about the C++ compiler."""
    args.env, args.no_half, args.class_half, args.no_struct_ctor = None, False, False, False
    if args.cxx:
        if conformance.is_msvc(args.cxx):
            args.env = conformance.msvc_env(args.cxx)
        probe_args = argparse.Namespace(cxx=args.cxx, env=args.env, extra=["-I" + os.path.join(ROOT, "include"), *args.extra])
        out = conformance.preprocess(probe_args, "#include <shader_math/config.hpp>\n#if defined(SHADER_MATH_HAS_HALF)\n"
                                     "has_half\n#endif\n#if defined(SHADER_MATH_HALF_IS_FLOAT16)\nis_float16\n#endif\n"
                                     "#if defined(__cpp_aggregate_paren_init)\nhas_struct_ctor\n#endif\n")
        args.no_struct_ctor = not re.search(r"^has_struct_ctor\s*$", out, re.M)
        args.no_half = not re.search(r"^has_half\s*$", out, re.M)
        args.class_half = not args.no_half and not re.search(r"^is_float16\s*$", out, re.M)


def without_half(args, todo):
    """The cases without half types, where the compiler has none (gcc before 12)."""
    if not args.no_half:
        return todo
    left = [c for c in todo if not HALF_NAME.search(c.body) and all(t.kind != "h" for t, _ in [*c.params, *c.locals])]
    print(f"not compared: {len(todo) - len(left)} cases with half, which this compiler does not have")
    return left


def run_cpp(todo, tmp, input_path):
    total = sum(case_words(c) for c in todo)
    fail_on([sh([f"{tmp}/cpp", input_path, f"{tmp}/cpp.out", str(total)])], ["C++ side"])
    words = array.array("I")
    with open(f"{tmp}/cpp.out", "rb") as f:
        words.frombytes(f.read())
    out, off = {}, 0
    for c in todo:
        n = case_words(c)
        out[c.cid] = [list(words[s * total + off:s * total + off + n]) for s in range(len(SETS))]
        off += n
    return out


def write_inputs(path, seed=0):
    words, values = make_inputs(seed)
    with open(path, "wb") as f:
        words.tofile(f)
    return values


def probe(args, todo, tmp):
    cmds = []
    for i, c in enumerate(todo):
        if args.dxc or args.glslang:
            src = f"{tmp}/p{i}.{'hlsl' if args.lang == 'hlsl' else 'comp'}"
            write(src, shader_source(args.lang, [c])[0])
            cmds.append(shader_cmd(args, src, f"{tmp}/p{i}.spv"))
        else:
            write(f"{tmp}/p{i}.cpp", cpp_source(args.lang, [c], 0, args.syntax))
            cmds.append([args.cxx, *cpp_flags(args), "/Zs" if conformance.takes_cl_options(args.cxx) else "-fsyntax-only", f"{tmp}/p{i}.cpp"])
    results = parallel(args.jobs, cmds, args.env)
    if args.runner:
        write_inputs(f"{tmp}/input.bin")
        runs = [i for i, (rc, _) in enumerate(results) if rc == 0]
        ran = parallel(args.jobs, [runner_cmd(args, f"{tmp}/input.bin", case_words(todo[i]) * len(SETS),
                                               [f"{tmp}/p{i}.spv", f"{tmp}/p{i}.out"]) for i in runs])
        for i, r in zip(runs, ran):
            results[i] = r
    bad = 0
    for c, (rc, out) in zip(todo, results):
        if rc != 0:
            bad += 1
            err = next((ln for ln in out.splitlines() if "error" in ln.lower()), f"exit {rc}")
            print(f"{c.cid}\t{c.body}\t{re.sub(r'^.*?error:?', '', err, flags=re.I).strip()[:140]}")
    print(f"{bad} of {len(todo)} cases fail")
    return 1 if bad else 0


def compare(args, todo, ref, cpp, values, label, known=frozenset(), reasons=True):
    """The ids of the cases that differ; those in known are not shown."""
    failures, slots, skipped = [], 0, collections.Counter()
    for c in todo:
        rule = rules.Rule(c)
        bad = []
        for s in constant_sets(c, args.constant) if args.constant else range(len(SETS)):
            inp = [[values[s, t.kind, a, k] for k in range(elements(t))] for a, (t, _) in enumerate(c.params)]
            off = 0
            for t, name in c.locals:
                w = WORDS.get(t.kind, 1)
                n = elements(t)
                rv = [from_words(t.kind, ref[c.cid][s][off + i * w:off + (i + 1) * w]) for i in range(n)]
                cv = [from_words(t.kind, cpp[c.cid][s][off + i * w:off + (i + 1) * w]) for i in range(n)]
                off += n * w
                ok = True
                for i, (r, v) in enumerate(zip(rv, cv)):
                    why = rule.skip(t, name, i, inp)
                    if why:
                        skipped[why] += 1
                        continue
                    slots += 1
                    ok = ok and rule.same(t, name, i, r, v, inp)
                if not ok:
                    bad.append((s, name, rv, cv, inp))
        if bad:
            failures.append((c, bad))
    for c, bad in failures:
        if c.cid in known:
            continue
        print(f"FAIL {c.cid}: ({', '.join(t.name + ' ' + n for t, n in c.params)}) {c.body}  [{len(bad)} sets]")
        for s, name, rv, cv, inp in bad[:args.show]:
            print(f"     set {s} ({SETS[s][0]}) {name}: ref={fmt(rv)} cpp={fmt(cv)} in={' '.join(map(fmt, inp))}")
    for why, n in sorted(skipped.items()) if reasons else ():
        print(f"not compared: {n} values ({why})")
    print(f"{label}: {len(todo) - len(failures)}/{len(todo)} cases match on {args.constant or len(SETS)} input sets{' as constants' * bool(args.constant)}, "
          f"{slots} values compared")
    return {c.cid for c, _ in failures}


GPU_ROUTES = {"hlsl": ["hlsl-dxil", "hlsl-spirv"], "glsl": ["glsl-spirv"]}


def route_cases(route, todo):
    """The cases to compare on a route."""
    if route == "hlsl-spirv":
        return [c for c in todo if c.cid not in rules.NOT_RUN_SPIRV]
    if route == "hlsl-dxil":
        return [c for c in todo if c.cid not in rules.NOT_RUN_DXIL]
    return todo


def compare_gpu(args, todo, cpp, values):
    """Whether shader-math agrees with the stored values of a GPU, but for the cases gpu/known.txt lists."""
    path = os.path.join(HERE, "gpu", "known.txt")
    with open(path) as f:
        lines = f.read().splitlines()
    entries = {tuple(ln.split()) for ln in lines if ln and ln[0] != "#"}
    ok, now, before = True, set(), (rules.DXIL, rules.WARP)
    rules.GPU = True
    for route in GPU_ROUTES[args.lang]:
        rules.DXIL, rules.WARP = route.endswith("-dxil"), False
        wanted = route_cases(route, todo)
        ref = load_ref(os.path.join(HERE, "gpu", f"{route}.txt.xz"), wanted)
        have = [c for c in wanted if c.cid in ref]
        known = {cid for r, cid in entries if r == route}
        bad = compare(args, have, ref, cpp, values, f"GPU, {route}", frozenset() if args.update_known else known)
        now |= {(route, cid) for cid in bad}
        left = [c.cid for c in wanted if c.cid not in ref]
        if left:
            print(f"GPU, {route}: no value of {len(left)} new, changed or failed cases ({' '.join(left[:4])}{', ...' * (len(left) > 4)})")
        # A few new cases wait for the next run on a GPU. Many without a value
        # mean that the stored ones no longer belong to the cases (an edit of
        # the parameters, say), and that nothing is compared.
        if len(left) > max(8, len(wanted) // 50):
            ok = False
            print(f"GPU, {route}: too many cases without a stored value; store them anew (docs/conformance.md)")
        better = sorted(known & {c.cid for c in have} - bad)
        if better:
            print(f"GPU, {route}: {len(better)} cases of known.txt agree now: {' '.join(better)}")
        if bad - known:
            ok = False
            print(f"GPU, {route}: {len(bad - known)} cases differ that known.txt does not list")
    rules.GPU, (rules.DXIL, rules.WARP) = False, before
    if args.update_known:
        entries = {e for e in entries if e[0] not in GPU_ROUTES[args.lang]} | now
        write(path, "\n".join([ln for ln in lines if ln.startswith("#")] + [" ".join(e) for e in sorted(entries)]) + "\n")
        return True
    return ok


def fmt(vs):
    return "[" + ", ".join(f"{v:.9g}" if isinstance(v, float) else str(v) for v in vs) + "]"


def main():
    argv = sys.argv[1:]
    extra = []
    if "--" in argv:
        i = argv.index("--")
        argv, extra = argv[:i], argv[i + 1:]
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--lang", choices=["hlsl", "glsl"], required=True)
    ap.add_argument("--dxc")
    ap.add_argument("--glslang")
    ap.add_argument("--runner")
    ap.add_argument("--dxil", action="store_true", help="HLSL: compile to DXIL in place of SPIR-V")
    ap.add_argument("--vendor", help="run on the GPU of this PCI vendor id (hexadecimal)")
    ap.add_argument("--cxx")
    ap.add_argument("--opt", default="-O1")
    ap.add_argument("--ref", help="read the reference values from this file")
    ap.add_argument("--gpu-refs", action="store_true", help="compare with the stored values of a GPU too")
    ap.add_argument("--update-known", action="store_true", help="with --gpu-refs: rewrite gpu/known.txt")
    ap.add_argument("--emit", help="only compile the kernels, into this directory")
    ap.add_argument("--singles", action="store_true",
                    help="with --emit: also a kernel c<n> for each case, to run where the kernel of 64 cases fails")
    ap.add_argument("--seeds", default="", help="with --runner: numbers of further random inputs to compare on, such as 1,2")
    ap.add_argument("--results", help="read what a runner wrote into this --emit directory")
    ap.add_argument("--save-ref", help="write the reference values to this file")
    ap.add_argument("--probe", action="store_true")
    ap.add_argument("--syntax", action="store_true",
                    help="put the cases between the opt-in headers *_syntax_begin.hpp and syntax_end.hpp")
    ap.add_argument("--constant", type=int, default=0, metavar="N",
                    help="C++: give N input sets of each case as constants, for the compiler to compute with")
    ap.add_argument("--only", help="regular expression on the case ids")
    ap.add_argument("--show", type=int, default=2, help="input sets shown per failing case")
    ap.add_argument("--jobs", type=int, default=os.cpu_count())
    args = ap.parse_args(argv)
    args.extra = extra
    set_compiler(args)

    if args.constant and args.seeds:
        ap.error("--constant has the inputs of seed 0 only")
    if args.seeds and not (args.runner and args.cxx):
        ap.error("--seeds needs --runner and --cxx")

    todo = [c for c in corpus(args) if c.locals and not (args.only and not re.search(args.only, c.cid))]
    rules.DXIL, rules.WARP = args.dxil, args.dxil and not args.vendor
    left_out = set(rules.NOT_RUN)
    if args.dxil:
        left_out |= rules.NOT_RUN_DXIL | (set() if args.vendor else rules.NOT_RUN_WARP)
    every = [c for c in todo if c.cid not in left_out]  # with the cases for DXIL only, whose values gpu/ has
    todo = every if args.dxil or args.probe else [c for c in every if c.cid not in rules.NOT_RUN_SPIRV]
    if args.emit:
        return emit(args, todo)
    with tempfile.TemporaryDirectory() as tmp:
        if args.probe:
            return probe(args, todo, tmp)
        input_path = f"{tmp}/input.bin"
        values = write_inputs(input_path)
        ref = None
        if args.ref:
            ref = load_ref(args.ref, todo)
            missing = [c.cid for c in todo if c.cid not in ref]
            if missing:
                print(f"{args.ref} has no value of {len(missing)} cases: {' '.join(missing)}")
        elif args.results:
            ref = read_results(args, todo)
        elif args.runner:
            compile_kernels(args, chunks(todo, 64), tmp)
            ref = run_reference(args, todo, tmp, input_path)
        elif not args.gpu_refs:
            ap.error("one of --runner, --ref, --results, --gpu-refs, --emit and --probe is needed")
        if args.save_ref:
            save_ref(args.save_ref, todo, ref)
        if not args.cxx:
            return 0
        run_cases = todo  # what the kernels were made of
        wanted = without_half(args, every if args.gpu_refs else todo)
        cpp_cases = compile_cpp(args, wanted, tmp)
        ok, ids = len(cpp_cases) == len(wanted), {c.cid for c in cpp_cases}
        every, todo = [c for c in every if c.cid in ids], [c for c in todo if c.cid in ids]
        cpp = run_cpp(cpp_cases, tmp, input_path)
        if ref is not None:
            # and ok: a case that no longer compiles stays a failure
            ok = not compare(args, [c for c in todo if c.cid in ref], ref, cpp, values, args.lang) and ok
        if args.gpu_refs:
            ok = compare_gpu(args, every, cpp, values) and ok
        for seed in filter(None, args.seeds.split(",")):
            values = write_inputs(input_path, int(seed))
            ref = run_reference(args, run_cases, tmp, input_path)
            cpp = run_cpp(cpp_cases, tmp, input_path)
            ok = not compare(args, todo, ref, cpp, values, f"{args.lang}, seed {seed}", reasons=False) and ok
        return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
