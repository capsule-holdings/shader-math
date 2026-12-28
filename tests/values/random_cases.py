#!/usr/bin/env python3
"""Compare the values of random expressions with the real compilers' output.

value_cases.py has every function with plain operands. The cases here mix the
types, widths, swizzles, literals and constructors of the operands at random:
one function call, operator, compound assignment or constructor each. They run
like those of run.py, on its sets of ordinary inputs; the edge sets are left
to run.py.

  random_cases.py --lang hlsl|glsl --runner <vk_batch_runner> [--dxc DXC | --glslang GLSLANG]
                  --cxx CXX [--seeds 1,2] [-- extra C++ flags]
      compare the cases in random_cases.txt: each has to compile on both sides
      and to agree;
  random_cases.py --lang ... --new SEED [--count N] [--append]
      make N new cases, and list those that differ and those that only one side
      accepts. --append adds those that agree to random_cases.txt.
  random_cases.py --lang ... --ref FILE --cxx CXX, or --runner ... --save-ref FILE
      as in run.py, to check another compiler or platform.
  --prune removes the stored cases that differ from random_cases.txt. It and
  --append allow half the tolerance, so that a stored case is not on its edge.

A difference of a new case is not always a fault: see docs/conformance.md.
Exit codes: 0 = match, 1 = mismatch or error, 77 = the device lacks a type.
"""

import argparse
import math
import os
import random
import re
import sys
import tempfile

sys.dont_write_bytecode = True
import rules  # noqa: E402
import run  # noqa: E402

PATH = os.path.join(run.HERE, "random_cases.txt")

# ---- making cases ------------------------------------------------------------
SCALAR = {"f": "float", "h": "half", "d": "double", "i": "int", "u": "uint", "s": "int16_t", "t": "uint16_t",
          "l": "int64_t", "m": "uint64_t", "b": "bool"}
G_VECTOR = {"f": "vec", "h": "f16vec", "d": "dvec", "i": "ivec", "u": "uvec", "s": "i16vec", "t": "u16vec",
            "l": "i64vec", "m": "u64vec", "b": "bvec"}
WEIGHTS = {"f": 45, "h": 18, "i": 12, "u": 7, "d": 7, "b": 4, "s": 2.5, "l": 2, "t": 1.5, "m": 1}
RANK = "dfhlmuits"  # the type of an expression: the first of its operands' here, mostly

FUNCTIONS = {
    "hlsl": ("""abs acos asin atan ceil cos cosh degrees exp exp2 floor frac log log10 log2 radians rcp round rsqrt
             saturate sign sin sinh sqrt tan tanh trunc isnan isinf isfinite normalize length any all countbits
             reversebits firstbitlow firstbithigh asuint asint asfloat f16tof32 f32tof16""".split(),
             "min max pow atan2 fmod step ldexp dot distance reflect cross and or".split(),
             "clamp lerp mad smoothstep faceforward select".split()),
    "glsl": ("""abs acos asin atan ceil cos cosh degrees exp exp2 floor fract log log2 radians round roundEven
             inversesqrt sign sin sinh sqrt tan tanh trunc asinh acosh atanh isnan isinf normalize length any all
             bitCount bitfieldReverse findLSB findMSB floatBitsToInt floatBitsToUint intBitsToFloat
             uintBitsToFloat not""".split(),
             """min max pow atan mod step ldexp dot distance reflect cross equal notEqual lessThan
             greaterThanEqual""".split(),
             "clamp mix fma smoothstep faceforward".split()),
}
TO_SCALAR = "length dot distance any all".split()
RESULT_KIND = {name: kind for kind, names in {
    "b": "isnan isinf isfinite any all equal notEqual lessThan greaterThanEqual not and or",
    "i": "countbits firstbitlow firstbithigh asint floatBitsToInt bitCount findLSB findMSB",
    "u": "asuint f32tof16 floatBitsToUint",
    "f": "asfloat f16tof32 intBitsToFloat uintBitsToFloat"}.items() for name in names.split()}


def type_name(lang, kind, n):
    if lang == "hlsl":
        return SCALAR[kind] + (str(n) if n > 1 else "")
    if n > 1:
        return G_VECTOR[kind] + str(n)
    return "float16_t" if kind == "h" else SCALAR[kind]


class Maker:
    def __init__(self, lang, seed):
        self.lang, self.rng, self.used = lang, random.Random(f"{lang}/{seed}"), {}

    def kind(self):
        return self.rng.choices(list(WEIGHTS), list(WEIGHTS.values()))[0]

    def var(self, kind, n):
        name = self.rng.choice("pq") + kind + str(n)
        self.used[name] = type_name(self.lang, kind, n)
        return name

    def swizzled(self, kind, n):
        m = self.rng.choice([2, 3, 4])
        return self.var(kind, m) + "." + "".join(self.rng.choice("xyzw"[:m]) for _ in range(n))

    def literal(self, kind):
        return self.rng.choice(["0.5", "2.0", "1.5", "3.0", "0.25", "2.0f", "0.75f", "1.0"] if kind in "fdh"
                               else ["1", "2", "3", "5", "7u", "2u"])

    def operand(self, kind, n):
        r = self.rng.random()
        if n == 1:
            if r < 0.3:
                return self.var(kind, 1)
            return self.swizzled(kind, 1) if r < 0.75 or kind == "b" else self.literal(kind)
        text = self.var(kind, n) if r < 0.62 else self.swizzled(kind, n)
        if self.rng.random() < 0.08 and kind != "b":
            return "-" + text
        if self.rng.random() < 0.08:
            return f"{type_name(self.lang, self.kind(), n)}({text})"
        return text

    def divisor(self, n):
        """Integers that are not zero, and in range as a shift: anything else is undefined."""
        unsigned = self.rng.random() < 0.3
        items = [str(self.rng.randint(1, 7)) + "u" * unsigned for _ in range(n)]
        return items[0] if n == 1 else f"{type_name(self.lang, 'u' if unsigned else 'i', n)}({', '.join(items)})"

    def case(self):
        """(parameters, body), or None when nothing depends on a parameter."""
        rng, hlsl = self.rng, self.lang == "hlsl"
        self.used = {}
        n = rng.choice([1, 2, 3, 3, 4, 4] if hlsl else [2, 3, 3, 4, 4])
        first = self.kind()
        kinds = [first]

        def arg(main=False):
            kind = first if main or rng.random() < (0.6 if hlsl else 0.85) else self.kind()
            kinds.append(kind)
            return self.operand(kind, n if main or rng.random() < 0.75 else 1)

        def shuffled(*args):
            args = list(args)
            rng.shuffle(args)
            return args

        what, kind, width = rng.random(), None, n
        if what < 0.40:
            which = rng.choices([0, 1, 2], [35, 40, 25])[0]
            name = rng.choice(FUNCTIONS[self.lang][which])
            expr = f"{name}({', '.join(shuffled(arg(True), *[arg() for _ in range(which)]))})"
            kind = RESULT_KIND.get(name)
            width = 1 if name in TO_SCALAR else n
        elif what < 0.75:
            op = rng.choices(["+", "-", "*", "/", "%", "&", "|", "^", "<<", ">>"], [6, 6, 7, 5, 3, 2, 2, 2, 1, 1])[0]
            a, b = shuffled(arg(True), arg())
            if op in ("<<", ">>") or op in "/%" and not set(kinds) & set("fhd"):
                a, b = arg(True), self.divisor(n if rng.random() < 0.6 else 1)
            expr = f"{a} {op} {b}"
        elif what < 0.83:
            op = rng.choice(["<", "<=", ">", ">=", "==", "!="])
            a, b = shuffled(arg(True), arg())
            expr, kind = f"{a} {op} {b}", "b"
            width = 1 if not hlsl and op in ("==", "!=") else n
        elif what < 0.93:  # compound assignment, also through a swizzle
            op = rng.choices(["+=", "-=", "*=", "/=", "%=", "&=", "|=", "="], [4, 4, 4, 3, 1, 1, 1, 3])[0]
            other = first if rng.random() < 0.5 else self.kind()
            b = self.operand(other, n if rng.random() < 0.7 else 1)
            if op in ("/=", "%=") and not {first, other} & set("fhd"):
                b = self.divisor(n if rng.random() < 0.6 else 1)
            m = rng.choice([x for x in (2, 3, 4) if x >= n])
            source = self.var(first, m)
            swizzle = "" if m == n and rng.random() < 0.5 else "." + "".join(rng.sample("xyzw"[:m], n))
            return self.done(f"{type_name(self.lang, first, m)} r = {source}; r{swizzle} {op} {b};")
        else:
            parts, left = [], n
            while left:
                w = rng.randint(1, left)
                parts.append(self.operand(self.kind(), w))
                left -= w
            expr, kind = f"{type_name(self.lang, first, n)}({', '.join(parts)})", first
        if kind is None:
            numeric = [k for k in kinds if k != "b"] or ["i"]
            kind = min(numeric, key=RANK.index) if rng.random() < 0.8 else rng.choice(numeric + ["f"])
        return self.done(f"{type_name(self.lang, kind, width)} r = {expr};")

    def done(self, body):
        used = {v: t for v, t in self.used.items() if re.search(rf"\b{v}\b", body)}
        return (", ".join(f"{t} {v}" for v, t in used.items()), body) if used else None


def make_case(lang, cid, params, body):
    return run.Case(cid, lang, run.params_of(lang, params), body, run.locals_of(lang, body))


def new_cases(lang, seed, count):
    maker, out, seen = Maker(lang, seed), [], set()
    while len(out) < count:
        case = maker.case()
        if case and lang == "glsl" and "%" in case[1] and re.search(r"\b[pq][isl]\d|-", case[1]):
            continue  # % of a negative operand is undefined, and glslang's versions differ
        if case and case not in seen:
            seen.add(case)
            out.append(make_case(lang, f"{lang[0]}r{seed}_{len(out)}", *case))
    return out


# ---- the file: a line with id, parameters and body for each case ---------------
def read_lines():
    if not os.path.exists(PATH):
        return []
    with open(PATH) as f:
        return f.read().splitlines()


def stored_cases(lang):
    rows = [ln.split("\t") for ln in read_lines() if ln and ln[0] != "#"]
    return [make_case(lang, *row) for row in rows if row[0].startswith(lang[0])]


def line_of(c):
    return "\t".join([c.cid, ", ".join(f"{t.name} {n}" for t, n in c.params), c.body])


# ---- comparing ---------------------------------------------------------------
# Relative above 1 and absolute below: for lavapipe's functions and for sums that cancel out
TOLERANCE = {"h": 1e-2, "f": 4e-6, "d": 1e-12}
# Mesa's approximations; and x - y * trunc(x / y), whose error is relative to x
LOOSER = [("asin acos", 1e-3), ("atan atan2", 2e-5), ("fmod mod", 2e-4)]


def tolerance_of(c):
    """That of the least precise type the case computes in."""
    kinds = {t.kind for t, _ in c.params + c.locals}
    kinds |= {t.kind for t in (run.parse_type(c.lang, name) for name in re.findall(r"\b(\w+)\(", c.body)) if t}
    if c.lang == "hlsl" or re.search(r"\d\.\d", c.body):
        kinds.add("f")  # HLSL's functions of double take a float
    looser = [t for names, t in LOOSER if rules.calls(names, c.body) or "mod" in names and "%" in c.body]
    return max([TOLERANCE.get(k, 0.0) for k in kinds] + looser), bool(kinds & set("fhd"))


def half_sum(c):
    """rules.py's bound of the intermediate values, given the inputs, of a sum of products in half; None for other cases.

    What it rounds to, and whether it overflows on the way, is left to the implementation.
    """
    if "h" not in {t.kind for t, _ in c.params + c.locals} and not re.search(r"\b(?:half\d?|f16vec\d|float16_t)\(", c.body):
        return None
    rule = rules.Rule(c)
    (_, name), = c.locals
    expr = rule.expr[name]
    return (lambda inp: rule.scale(expr, inp)) if rule.is_sum(expr) or rules.calls("faceforward", expr) else None


def same(kind, r, v, tolerance, floating):
    if r == v:
        return True
    if isinstance(r, float):
        if not math.isfinite(r) or not math.isfinite(v):
            return math.isnan(r) and math.isnan(v)
        return abs(r - v) <= tolerance * max(1.0, abs(r))
    # a float next to an integer can be cut to it or to the one below
    return kind != "b" and floating and abs(r - v) <= max(1, tolerance * abs(r))


def compare(todo, ref, cpp, values, label, show, strict):
    """The ids of the cases that differ; strict: by more than half the tolerance."""
    bad = {}
    for c in todo:
        tolerance, floating = tolerance_of(c)
        tolerance /= 2 if strict else 1
        (t, _), = c.locals
        w, size, usual = run.WORDS.get(t.kind, 1), half_sum(c), tolerance
        for s in range(run.EDGE_FROM):
            if size:
                scale = size([[values[s, t.kind, a, k] for k in range(run.elements(t))] for a, (t, _) in enumerate(c.params)])
                if scale > math.sqrt(run.FMAX["h"]) / 4:
                    continue
                tolerance = max(usual, rules.SUM_ULPS * rules.EPS["h"] * scale)
            r, v = ([run.from_words(t.kind, side[c.cid][s][i * w:i * w + w]) for i in range(run.elements(t))]
                    for side in (ref, cpp))
            if not all(same(t.kind, x, y, tolerance, floating) for x, y in zip(r, v)):
                bad.setdefault(c.cid, []).append((s, r, v))
    for c in todo:
        for s, r, v in bad.get(c.cid, [])[:show]:
            inp = [[values[s, t.kind, a, k] for k in range(run.elements(t))] for a, (t, _) in enumerate(c.params)]
            print(f"FAIL {line_of(c)}  [{len(bad[c.cid])} sets]\n     set {s} ({run.SETS[s][0]}): "
                  f"ref={run.fmt(r)} cpp={run.fmt(v)} in={' '.join(map(run.fmt, inp))}")
    print(f"{label}: {len(todo) - len(bad)}/{len(todo)} random cases match on {run.EDGE_FROM} input sets")
    return set(bad)


def precise(todo):
    """For the shader compilers, which would fuse a product and a sum."""
    return [c._replace(body="precise " + c.body) for c in todo]


# ---- which new cases a compiler accepts ----------------------------------------
def accepted(args, todo, tmp, shader):
    """The cases that compile; the lines of the errors tell which do not."""
    ext, good, parts = ("hlsl" if args.lang == "hlsl" else "comp") if shader else "cpp", [], run.chunks(todo, 64)
    while parts:
        cmds, texts = [], []
        for i, part in enumerate(parts):
            path = f"{tmp}/try{i}.{ext}"
            texts.append(run.shader_source(args.lang, precise(part))[0] if shader else run.cpp_source(args.lang, part, i))
            run.write(path, texts[-1])
            cmds.append(run.shader_cmd(args, path, f"{tmp}/try{i}.spv") if shader else
                        [args.cxx, *run.cpp_flags(args), "-fmax-errors=0", "-fsyntax-only", path])
        again = []
        for i, (part, (rc, out)) in enumerate(zip(parts, run.parallel(args.jobs, cmds))):
            if rc == 0:
                good += part
                continue
            owner, k = [None], None  # the case of each line
            for ln in texts[i].split("\n"):
                m = re.match(r"(?:static )?void case_(\d+)\(", ln)
                k = int(m.group(1)) if m else k
                owner.append(k)
                k = None if ln == "}" else k
            at = re.compile(rf"try{i}\.{ext}:(\d+):.*(?:error|requested here|required from)|ERROR: .*try{i}\.{ext}:(\d+):")
            bad = {owner[int(m.group(1) or m.group(2))] for m in map(at.search, out.splitlines()) if m} - {None}
            if bad:
                rest = [c for k, c in enumerate(part) if k not in bad]
                again += [rest] if rest else []
            elif len(part) > 1:  # no line
                again += [part[:len(part) // 2], part[len(part) // 2:]]
        parts = again
    ids = {c.cid for c in good}
    return [c for c in todo if c.cid in ids]


def main():
    argv, extra = sys.argv[1:], []
    if "--" in argv:
        i = argv.index("--")
        argv, extra = argv[:i], argv[i + 1:]
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--lang", choices=["hlsl", "glsl"], required=True)
    ap.add_argument("--dxc")
    ap.add_argument("--glslang")
    ap.add_argument("--runner")
    ap.add_argument("--cxx")
    ap.add_argument("--opt", default="-O1")
    ap.add_argument("--seeds", default="", help="also compare on these random inputs, such as 1,2")
    ap.add_argument("--new", help="make new cases from this seed")
    ap.add_argument("--count", type=int, default=1000)
    ap.add_argument("--append", action="store_true", help="with --new: store the cases that agree")
    ap.add_argument("--save-ref", help="write the reference values to this file")
    ap.add_argument("--ref", help="read the reference values from this file")
    ap.add_argument("--prune", action="store_true", help="remove the stored cases that differ")
    ap.add_argument("--show", type=int, default=1, help="input sets shown per failing case")
    ap.add_argument("--jobs", type=int, default=os.cpu_count())
    args = ap.parse_args(argv)
    # HLSL's functions and() and or() are operators to C++
    args.extra = [*extra, *(["-fno-operator-names", "-DSHADER_MATH_NO_OPERATOR_NAMES"] if args.lang == "hlsl" else [])]
    args.dxil = args.syntax = False
    args.vendor = None
    if not args.runner and not args.ref:
        ap.error("--runner or --ref is needed")
    if not args.cxx and (args.new or not args.save_ref):
        ap.error("--cxx is needed")

    with tempfile.TemporaryDirectory() as tmp:
        todo = new_cases(args.lang, args.new, args.count) if args.new else stored_cases(args.lang)
        if args.new:
            by_ref, by_cpp = accepted(args, todo, tmp, True), accepted(args, todo, tmp, False)
            for name, only, others in (("the shader compiler", by_ref, by_cpp), ("shader-math", by_cpp, by_ref)):
                ids = {c.cid for c in others}
                for c in only:
                    if c.cid not in ids:
                        print(f"only {name} accepts {line_of(c)}")
            ids = {c.cid for c in by_cpp}
            todo = [c for c in by_ref if c.cid in ids]
        input_path, bad = f"{tmp}/input.bin", set()
        if args.runner:
            run.compile_kernels(args, run.chunks(precise(todo), 64), tmp)
        if args.cxx:
            run.compile_cpp(args, todo, tmp)
        for seed in [0, *map(int, filter(None, args.seeds.split(",") if args.runner else []))]:
            values = run.write_inputs(input_path, seed)
            ref = run.run_reference(args, todo, tmp, input_path) if args.runner else run.load_ref(args.ref, todo)
            if args.save_ref and seed == 0:
                run.save_ref(args.save_ref, todo, ref)
            if args.cxx:
                missing = [c.cid for c in todo if c.cid not in ref]
                if missing:
                    raise SystemExit(f"{args.ref} has no value of {len(missing)} cases")
                cpp = run.run_cpp(todo, tmp, input_path)
                bad |= compare(todo, ref, cpp, values, args.lang + (f", seed {seed}" if seed else ""), args.show,
                               args.append or args.prune)
    if args.append:
        with open(PATH, "a") as f:
            f.writelines(line_of(c) + "\n" for c in todo if c.cid not in bad)
        return 0
    if args.prune:
        run.write(PATH, "".join(ln + "\n" for ln in read_lines() if ln.split("\t")[0] not in bad))
        return 0
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
