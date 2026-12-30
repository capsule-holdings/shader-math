#!/usr/bin/env python3
"""Compare the values of random expressions with the real compilers' output.

value_cases.py has every function with plain operands. The cases here mix the
types, widths, swizzles, literals and constructors of the operands at random. A
case is one function call, operator, compound assignment or constructor (id
hr..., gr...), a nested expression (hn..., gn...), one of matrices (hm...,
gm...), one of 16-bit integers next to int and uint (hi..., gi...) or a chain
of statements that take values apart to bits and put them together (hc...,
gc...). They run like those of run.py, on its sets of ordinary inputs; the
edge sets are left to run.py.

  random_cases.py --lang hlsl|glsl --runner <vk_batch_runner> [--dxc DXC | --glslang GLSLANG]
                  --cxx CXX [--seeds 1,2] [-- extra C++ flags]
      compare the cases in random_cases.txt: each has to compile on both sides
      and to agree;
  random_cases.py --lang ... --new SEED [--count N] [--shape single|nested|matrix|chain|integer] [--append]
      make N new cases, and list those that differ and those that only one side
      accepts. --append adds those that agree to random_cases.txt.
  random_cases.py --lang ... --ref FILE --cxx CXX, or --runner ... --save-ref FILE
      as in run.py, to check another compiler or platform.
  random_cases.py --lang ... --stored-refs --cxx CXX
      compare with the values of random_refs/, which needs no shader compiler. After a change of random_cases.txt,
      write them again: --lang ... --runner ... --save-ref tests/values/random_refs/<lang>.txt.xz
  --prune removes the stored cases that differ from random_cases.txt. It and
  --append allow half the tolerance, so that a stored case is not on its edge.

A difference of a new case is not always a fault: see docs/conformance.md.
Exit codes: 0 = match, 1 = mismatch or error, 77 = the device lacks a type.
"""

import argparse
import contextlib
import io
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
REFS = os.path.join(run.HERE, "random_refs")
# ?: of a half scalar and a double or int, where half is a class (MSVC), which converts both ways
NOT_CLASS_HALF = {"hn11_103", "hn11_172"}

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
        return (", ".join(f"{t} {v}" for v, t in used.items()), body) if 0 < len(used) <= run.ARGS and not re.search(r"= [\w.]+;$", body) else None


class NestedMaker(Maker):
    """Expressions of expressions. A type is (kind, n), and (kind, rows, columns) for a matrix as HLSL counts them."""

    def __init__(self, lang, seed, matrix):
        super().__init__(lang, f"{'matrix' if matrix else 'nested'}/{seed}")
        self.hlsl, self.matrix = lang == "hlsl", matrix

    def pick(self, **weights):
        return self.rng.choices(list(weights), list(weights.values()))[0]

    def scalar_or(self, kind, n, depth):
        return self.expr(kind, n if self.rng.random() < 0.7 else 1, depth)

    def other(self, kind):
        """Another kind now and then: one that converts implicitly."""
        if self.rng.random() < 0.8 or kind == "b":
            return kind
        if self.hlsl:
            return self.kind()
        return {"d": "f", "f": "i", "u": "i", "m": "l", "l": "i"}.get(kind, kind)

    def condition(self, n, depth):
        kind = self.pick(f=6, h=2, i=2, u=1)
        a, b = self.expr(kind, n, depth), self.expr(kind, n, depth)
        if n > 1 and not self.hlsl:
            return f"{self.rng.choice(['lessThan', 'greaterThan', 'lessThanEqual', 'notEqual'])}({a}, {b})"
        return f"({a} {self.rng.choice(['<', '>', '<=', '>='])} {b})"

    def expr(self, kind, n, depth):
        rng, hlsl = self.rng, self.hlsl
        name = type_name(self.lang, kind, n)
        if depth <= 0 or rng.random() < 0.15:
            return self.operand(kind, n)
        sub = lambda k=None, m=None: self.expr(k or self.other(kind), m or n, depth - 1)  # noqa: E731
        if kind == "b":
            how = self.pick(compare=6, both=2, negate=1)
            if how == "both" and n == 1:
                return f"({sub('b')} {rng.choice(['&&', '||'])} {sub('b')})"
            if how == "negate" and (hlsl or n == 1):
                return f"!{sub('b')}"
            return self.condition(n, depth - 1)
        real = kind in "fhd"
        how = self.pick(binary=8, negative=1, unary=3, two=3, three=2, swizzle=3 if n > 1 else 0, index=1.5 if n == 1 else 0,
                        reduce=1.5 if n == 1 and real else 0, build=2.5 if n > 1 else 0, cast=1.5, choose=1.5, select=1.5,
                        matrix=6 if self.matrix and real else 0)
        if how == "binary":
            if not real and rng.random() < 0.3:
                op = rng.choice(["/", ">>", "<<"])
                return f"({sub(kind)} {op} {self.divisor(n if rng.random() < 0.5 else 1)})"
            op = rng.choice(("+ - * /" if real else "+ - * & | ^").split())
            # a divisor of the type itself: two integers could divide by zero, which C++ leaves undefined
            a, b = sub(), self.scalar_or(kind if op == "/" else self.other(kind), n, depth - 1)
            if rng.random() < 0.4 and op != "/":
                a, b = b, a
            return f"({a} {op} {b})"
        if how == "negative":
            return f"-{sub(kind)}"
        if how == "unary":
            if not real:
                return f"{'abs' if kind in 'isl' else '~'}({sub(kind)})"
            common = "abs floor ceil trunc sign sqrt sin cos radians degrees"
            fn = rng.choice((common + (" frac saturate exp2 atan" if hlsl else " fract inversesqrt exp2")).split())
            return f"{fn}({sub()})"
        if how == "two":
            fn = rng.choice(("min max" + (" step" if real else "") + ((" fmod" if hlsl else " mod") if real else "")).split())
            return f"{fn}({sub()}, {self.scalar_or(self.other(kind), n, depth - 1)})"
        if how == "three":
            if not real:
                return f"clamp({sub()}, {self.literal(kind)}, {rng.randint(8, 12)})"
            fn = rng.choice(["lerp", "mad", "clamp"] if hlsl else ["mix", "fma", "clamp"])
            if fn == "clamp":
                return f"clamp({sub()}, {self.literal(kind)}, 4.0)"
            return f"{fn}({sub()}, {sub()}, {self.scalar_or(kind, n, depth - 1) if fn != 'fma' else sub()})"
        if how == "swizzle":
            m = rng.choice([2, 3, 4])
            return f"({sub(kind, m)}).{''.join(rng.choice('xyzw'[:m]) for _ in range(n))}"
        if how == "index":
            m = rng.choice([2, 3, 4])
            return f"({sub(kind, m)})" + (f"[{rng.randrange(m)}]" if rng.random() < 0.4 else "." + rng.choice("xyzw"[:m]))
        if how == "reduce":
            m, fn = rng.choice([2, 3, 4]), rng.choice(["dot", "dot", "length", "distance"])
            return f"{fn}({sub(kind, m)}{', ' + sub(kind, m) if fn != 'length' else ''})"
        if how == "build":
            parts, left = [], n
            while left:
                w = rng.randint(1, left)
                parts.append(sub(None, w))
                left -= w
            return f"{name}({', '.join(parts)})"
        if how == "cast":
            other = self.kind()
            return f"({name}){'(' + sub(other) + ')'}" if hlsl and rng.random() < 0.5 else f"{name}({sub(other)})"
        if how == "choose":
            return f"({self.condition(1, depth - 1)} ? {sub(kind)} : {sub(kind)})"
        if how == "select":
            if n == 1 and not hlsl:
                return f"-({sub(kind)})"
            a, b, c = sub(kind), sub(kind), self.condition(n, depth - 1)
            return f"select({c}, {a}, {b})" if hlsl else f"mix({a}, {b}, {c})"
        rows, m = rng.choice([2, 3, 4]), n if n > 1 else rng.choice([2, 3, 4])
        if n == 1:
            how = self.pick(element=3, determinant=1, dot=1)
            if how == "determinant":
                return f"determinant({self.mat(kind, m, m, depth - 1)})"
            if how == "dot":
                return f"dot({self.expr(kind, m, depth)}, {self.expr(kind, m, 0)})"
            i, j = rng.randrange(rows), rng.randrange(m)
            text = self.mat(kind, rows, m, depth - 1)
            if hlsl and rng.random() < 0.6:
                return f"({text})." + rng.choice([f"_m{i}{j}", f"_{i + 1}{j + 1}"])
            return f"({text})[{i}][{j}]"
        how = self.pick(row=2, column=2, line=2)
        if how == "line":
            return f"({self.mat(kind, rows, n, depth - 1)})[{rng.randrange(rows)}]"
        v, a = self.expr(kind, rows, depth - 1), None
        if how == "row":  # HLSL: vector * matrix; GLSL reads the same dimensions the other way
            a = self.mat(kind, rows, n, depth - 1)
            return f"mul({v}, {a})" if hlsl else f"({a} * {v})"
        a = self.mat(kind, n, rows, depth - 1)
        return f"mul({a}, {v})" if hlsl else f"({v} * {a})"

    def mat_name(self, kind, rows, columns):
        if self.hlsl:
            return f"{SCALAR[kind]}{rows}x{columns}"
        name = {"f": "mat", "h": "f16mat", "d": "dmat"}[kind] + str(rows)
        return name if rows == columns else f"{name}x{columns}"

    def mat(self, kind, rows, columns, depth):
        """A matrix; GLSL's columns are the rows here."""
        rng, hlsl = self.rng, self.hlsl
        if depth <= 0 or rng.random() < 0.3:
            name = f"{rng.choice('pq')}m{kind}{rows}{columns}"
            self.used[name] = self.mat_name(kind, rows, columns)
            return name
        sub = lambda r=rows, c=columns: self.mat(kind, r, c, depth - 1)  # noqa: E731
        how = self.pick(binary=5, scalar=4, product=4, transpose=2, build=3, component=2, cast=2, negative=1,
                        inverse=0 if hlsl or rows != columns else 1, unary=2 if hlsl else 0)
        if how == "binary":
            op = rng.choice("+-*/" if hlsl else "+-/")
            return f"({sub()} {op} {sub()})"
        if how == "scalar":
            a, b = sub(), self.expr(kind, 1, depth - 1)
            if rng.random() < 0.4:
                a, b = b, a
            return f"({a} {rng.choice('+-*/')} {b})"
        if how == "product":
            k = rng.choice([2, 3, 4])
            a, b = sub(rows, k), sub(k, columns)
            return f"mul({a}, {b})" if hlsl else f"({b} * {a})"
        if how == "transpose":
            return f"transpose({sub(columns, rows)})"
        if how == "build":
            return f"{self.mat_name(kind, rows, columns)}({', '.join(self.expr(kind, columns, depth - 1) for _ in range(rows))})"
        if how == "component":
            if not hlsl:
                return f"matrixCompMult({sub()}, {sub()})"
            fn = rng.choice(["min", "max", "lerp", "clamp", "step", "fmod"])
            last = {"lerp": f", {sub()}", "clamp": ", 4.0"}.get(fn, "")
            return f"{fn}({sub()}, {sub() if fn != 'clamp' else '-2.0'}{last})"
        if how == "cast":
            r, c = rng.randint(rows, 4), rng.randint(columns, 4)
            other = "fhd"[rng.choices([0, 1, 2], [6, 2, 1])[0]]
            text = self.mat(other, r, c, depth - 1)
            name = self.mat_name(kind, rows, columns)
            return f"({name})({text})" if hlsl else f"{name}({text})"
        if how == "inverse":
            return f"inverse({sub()})"
        if how == "unary":
            return f"{rng.choice('abs floor saturate sin sqrt frac sign'.split())}({sub()})"
        return f"-({sub()})"

    def case(self):
        rng = self.rng
        self.used = {}
        depth = rng.choice([2, 2, 3])
        if self.matrix:
            kind = "fhd"[rng.choices([0, 1, 2], [7, 2, 1])[0]]
            if rng.random() < 0.5:
                rows, columns = rng.choice([2, 3, 4]), rng.choice([2, 3, 4])
                return self.done(f"{self.mat_name(kind, rows, columns)} r = {self.mat(kind, rows, columns, depth)};")
        else:
            kind = self.kind()
        n = rng.choice([1, 2, 3, 3, 4, 4])
        body = f"{type_name(self.lang, kind, n)} r = {self.expr(kind, n, depth)};"
        if kind != "b" and n > 1 and rng.random() < 0.2:  # and then change a part of it
            w = rng.randint(1, n)
            ops = ["+=", "-=", "*=", "="] if kind in "fhd" else ["+=", "-=", "*=", "|=", "&=", "="]
            body += f" r.{''.join(rng.sample('xyzw'[:n], w))} {rng.choice(ops)} {self.expr(kind, w, 1)};"
        return self.done(body)


class IntegerMaker(Maker):
    """Nested expressions of 16-bit integers next to int and uint. The result is 32 bits wide, so that the type of
    every step shows. Three things keep to what C++ can compute as the languages do: a scalar step is converted to int
    (C++ promotes 16-bit scalars), an HLSL int next to a vector is written as a vector (alone it takes the vector's
    16-bit type), and a product or a left shift only goes on to bit operations and scalar products are of two variables (a signed
    overflow is undefined)."""

    def __init__(self, lang, seed):
        super().__init__(lang, f"integer/{seed}")
        self.hlsl = lang == "hlsl"

    def cast(self, kind, n, text):
        name = type_name(self.lang, kind, n)
        return f"({name}){text}" if self.hlsl else f"{name}({text})"

    def number(self, values, n):
        """A literal; next to scalars alone an HLSL one is typed, as C++ has no other."""
        text = self.rng.choice(values.split())
        return f"(int){text}" if self.hlsl and n == 1 and text[-1] != "u" else text

    def leaf(self, n):
        kind = self.rng.choice("ssttiu" if n > 1 else "ssttiiiu")
        if n == 1 and self.rng.random() < 0.15:
            return self.number("1 2 3 7 2u 300 1000 300u 255 31 -300", 1)
        return self.var(kind, n) if (kind in "iu" if n == 1 else self.rng.random() < 0.7) else self.swizzled(kind, n)

    def expr(self, n, depth):
        text = self.step(n, depth)
        return self.cast("i", 1, text) if n == 1 and depth > 0 else text

    def beside(self, n, depth):
        """An operand next to one of n components."""
        if n == 1 or self.rng.random() < 0.6:
            return self.expr(n, depth)
        if self.rng.random() < 0.3:
            return self.number("1 2 3 7 2u 300 1000 255 31 -1", n)
        return self.cast("i", n, self.expr(1, depth))

    def step(self, n, depth):
        rng, hlsl = self.rng, self.hlsl
        if depth <= 0:
            return self.leaf(n)
        a, d = self.expr(n, depth - 1), depth - 1
        how = rng.choices(["binary", "divide", "shift", "minmax", "clamp", "mad", "select", "not", "negate", "part", "cast"],
                          [40, 8, 7, 15, 6, 5 * hlsl, 5, 3, 3, 6 * (n == 1), 6])[0]
        if how == "binary":
            pair = [a, self.beside(n, d)]
            rng.shuffle(pair)
            op = rng.choice("&|^" if re.search(r"\w[)\]]* (\*|<<) |mad", " ".join(pair)) else "+-***&|^")
            if op == "*" and n == 1:
                pair = [self.leaf(1), self.leaf(1)]
            return f"({pair[0]} {op} {pair[1]})"
        if how == "divide":
            return f"({a} {rng.choice('/%')} {self.number('3 7 5u 300 -7 1000u', n)})"
        if how == "shift":
            return f"({a} {rng.choice(['<<', '>>', '>>'])} {rng.choice(['1', '3u', '4', '9'])})"
        if how == "minmax":
            return f"{rng.choice(['min', 'max'])}({a}, {self.beside(n, d)})"
        if how == "clamp":
            return f"clamp({a}, {self.number('-300 0 2', n)}, {self.number('300 1000 30000', n)})"
        if how == "mad":
            b, c = self.leaf(n), self.leaf(n)
            return f"mad({self.leaf(n)}, {b}, {c})"
        if how == "select":
            op, b = rng.choice(["<", ">=", "=="]), self.beside(n, d)
            if hlsl:
                return f"select({a} {op} {b}, {self.expr(n, d)}, {self.expr(n, d)})"
            return f"-({a})"
        if how == "part":
            m = rng.choice([2, 3, 4])
            return f"({self.expr(m, d)})[{rng.randrange(m)}]"
        if how == "cast":
            return self.cast(rng.choice("stiu"), n, a)
        return f"{'~' if how == 'not' else '-'}({a})"

    def case(self):
        rng = self.rng
        self.used = {}
        n = rng.choice([1, 1, 2, 3, 4])
        if n > 1 and rng.random() < 0.2:  # assigned to 16 bits
            kind, op = rng.choice("st"), rng.choice(["+=", "-=", "*=", "/=", "&=", "|=", "^=", "<<=", ">>="])
            b = {"/=": "7", "<<=": "3", ">>=": "3"}.get(op) or self.leaf(n)
            if not self.hlsl:  # nothing converts to a narrower type
                b = self.cast(kind, n, b) if b[0] in "pq" else b
            return self.done(f"{type_name(self.lang, kind, n)} r = {self.var(kind, n)}; r {op} {b};")
        kind = rng.choice("iiu")
        text = self.expr(n, rng.choice([2, 2, 3]))
        if not self.hlsl:
            text = self.cast(kind, n, text)  # a uint does not convert to int
        return self.done(f"{type_name(self.lang, kind, n)} r = {text};")


class ChainMaker(Maker):
    """Statements that take a value apart and put it together again, each on the results of the ones before. Only
    operations that do not round, so that the results are compared to the bit."""

    def __init__(self, lang, seed):
        super().__init__(lang, f"chain/{seed}")
        self.hlsl = lang == "hlsl"

    def local(self):
        self.count += 1
        return f"{'abcdegjk'[self.count % 8]}{self.count}"

    def add(self, kind, n, expr):
        name = self.local()
        self.write(f"{type_name(self.lang, kind, n)} {name} = {expr};", name)
        self.pool.append((name, kind, n))

    def write(self, statement, *sets):
        self.text.append((statement, sets))

    def outs(self, kind, n, call):
        """A call that writes two variables."""
        x, y = self.local(), self.local()
        self.write(f"{type_name(self.lang, kind, n)} {x}, {y};", x, y)
        self.write(call.format(x, y) + ";", x, y)
        self.pool += [(x, kind, n), (y, kind, n)]

    def value(self, kinds, sizes=(1, 2, 3, 4)):
        """One of the values so far, the later the likelier, or a parameter; a part of one where the size does not fit."""
        rng = self.rng
        found = [(v, k, n) for v, k, n in self.pool if k in kinds and (n in sizes or min(sizes) < n)]
        if not found or rng.random() < 0.1:
            kind, n = rng.choice(kinds), rng.choice(sizes)
            found = [(self.var(kind, n), kind, n)]
        name, kind, n = rng.choices(found, [2 ** min(k, 6) for k in range(len(found))])[0]
        if n in sizes and rng.random() < 0.8:
            return name, kind, n
        m = rng.choice([x for x in sizes if x <= n] or [min(sizes)])
        return (f"{name}.{''.join(rng.choice('xyzw'[:n]) for _ in range(m))}", kind, m) if n > 1 else (name, kind, n)

    def like(self, kind, n):
        """Another value of this type."""
        found = [v for v, k, m in self.pool if (k, m) == (kind, n)][-3:]
        return self.rng.choice(found) if found and self.rng.random() < 0.85 else self.var(kind, n)

    def bits(self):
        """A value as another type with the same bits, or as its halves, or two halves as one value."""
        rng = self.rng
        name = lambda k, n: type_name(self.lang, k, n)  # noqa: E731
        takes = ({"split": "d", "join": "u", "cast": "fiu", "cast16": "hst", "split64": "lm", "join64": "u", "pack": "iust", "unpack": "u"}
                 if self.hlsl else {"split": "d", "join": "u", "cast": "fiudlm", "cast16": "hst", "split64": "lm", "join64": "iu",
                                    "pack": "hst", "unpack": "iu"})
        ways = list(takes)
        if self.pool and rng.random() < 0.8:  # one that goes on with the last value
            ways = [w for w in ways if self.pool[-1][1] in takes[w]]
        how = rng.choice(ways)
        if self.hlsl:
            if how == "split":
                v, _, n = self.value("d", (1, 2))
                self.outs("u", n, f"asuint({v}, {{}}, {{}})")
            elif how == "join":
                v, _, n = self.value("u", (1, 2))
                self.add("d", n, f"asdouble({', '.join(rng.sample([v, self.like('u', n)], 2))})")
            elif how == "cast":
                v, kind, n = self.value("fiu")
                to = rng.choice([k for k in "fiu" if k != kind])
                self.add(to, n, f"{ {'f': 'asfloat', 'i': 'asint', 'u': 'asuint'}[to]}({v})")
            elif how == "cast16":
                v, kind, n = self.value("hst")
                to = rng.choice([k for k in "hst" if k != kind])
                self.add(to, n, f"{ {'h': 'asfloat16', 's': 'asint16', 't': 'asuint16'}[to]}({v})")
            elif how == "split64":
                v, kind, n = self.value("lm")
                self.add("u", n, f"{name('u', n)}({v})")
                self.add("u", n, f"{name('u', n)}({v} >> 32)")
            elif how == "join64":
                v, _, n = self.value("u")
                self.add("m", n, f"({name('m', n)}({v}) << 32) | {name('m', n)}({self.like('u', n)})")
            elif how == "pack":
                v, kind, _ = self.value("iust", (4,))
                self.add("u", 1, f"uint(pack_{'s' if kind in 'is' else 'u'}8({v}))")
            else:
                v, _, _ = self.value("u", (1,))
                to, text = rng.choice([("u", "u8u32"), ("i", "s8s32"), ("t", "u8u16"), ("s", "s8s16")])
                self.add(to, 4, f"unpack_{text}({'u' if to in 'ut' else ''}int8_t4_packed({v}))")
            return
        if how in ("split", "join"):
            v, kind, n = self.value("d" if how == "split" else "u", (1,) if how == "split" else (2,))
            self.add(*(("u", 2, f"unpackDouble2x32({v})") if how == "split" else ("d", 1, f"packDouble2x32({v})")))
        elif how == "cast":
            v, kind, n = self.value("fiudlm")
            to = rng.choice([k for k in ("fiu" if kind in "fiu" else "dlm") if k != kind])
            fn = {"fi": "floatBitsToInt", "fu": "floatBitsToUint", "if": "intBitsToFloat", "uf": "uintBitsToFloat",
                  "dl": "doubleBitsToInt64", "dm": "doubleBitsToUint64", "ld": "int64BitsToDouble",
                  "md": "uint64BitsToDouble"}.get(kind + to, name(to, n))
            self.add(to, n, f"{fn}({v})")
        elif how == "cast16":
            v, kind, n = self.value("hst")
            to = rng.choice([k for k in "hst" if k != kind])
            fn = {"hs": "float16BitsToInt16", "ht": "float16BitsToUint16", "sh": "int16BitsToFloat16",
                  "th": "uint16BitsToFloat16"}.get(kind + to, name(to, n))
            self.add(to, n, f"{fn}({v})")
        elif how == "split64":
            v, kind, _ = self.value("lm", (1,))
            self.add(*(("i", 2, f"unpackInt2x32({v})") if kind == "l" else ("u", 2, f"unpackUint2x32({v})")))
        elif how == "join64":
            v, kind, _ = self.value("iu", (2,))
            self.add("l" if kind == "i" else "m", 1, f"pack{'Int' if kind == 'i' else 'Uint'}2x32({v})")
        elif how == "pack":
            v, kind, _ = self.value("hst", (2,))
            to, fn = {"h": ("u", "packFloat2x16"), "s": ("i", "packInt2x16"), "t": ("u", "packUint2x16")}[kind]
            self.add(to, 1, f"{fn}({v})")
        else:
            v, kind, _ = self.value("iu", (1,))
            to, fn = ("s", "unpackInt2x16") if kind == "i" else rng.choice([("h", "unpackFloat2x16"), ("t", "unpackUint2x16")])
            self.add(to, 2, f"{fn}({v})")

    def compute(self):
        rng = self.rng
        how = self.rng.choice("int int int count shift real real modf carry build compare".split())
        if how in ("int", "count", "shift"):
            v, kind, n = self.value("iu" if how == "count" else "iulmst")
            if how == "count":
                fn = rng.choice("countbits reversebits firstbitlow firstbithigh".split() if self.hlsl else
                                "bitCount bitfieldReverse findLSB findMSB".split())
                fixed = kind if "everse" in fn else "u" if self.hlsl else "i"
                return self.add(fixed, n, f"{fn}({v})")
            if how == "shift":
                return self.add(kind, n, f"({v} {rng.choice(['<<', '>>'])} {rng.randint(1, 15)})")
            if rng.random() < 0.25:
                return self.add(kind, n, f"{rng.choice(['min', 'max'])}({v}, {self.like(kind, n)})")
            return self.add(kind, n, f"{v} {rng.choice('^+-|&*' if kind not in 'il' else '^|&')} {self.like(kind, n)}")
        if how == "real":
            v, kind, n = self.value("fhd")
            # lavapipe's trunc loses the sign of a double's zero, and its floor of a large one is infinite
            fn = rng.choice(["abs", "neg", "min", "max"] + ["floor", "trunc"] * (kind != "d"))
            if fn in ("min", "max"):
                return self.add(kind, n, f"{fn}({v}, {self.like(kind, n)})")
            return self.add(kind, n, f"-{v}" if fn == "neg" else f"{fn}({v})")
        if how == "modf":
            v, kind, n = self.value("fh" if self.hlsl else "fhd")
            whole, part = self.local(), self.local()
            t = type_name(self.lang, kind, n)
            self.write(f"{t} {whole};", whole)
            self.write(f"{t} {part} = modf({v}, {whole});", part, whole)
            self.pool += [(part, kind, n), (whole, kind, n)]
            return None
        if how == "carry":
            v, _, n = self.value("u")
            other = self.like("u", n)
            if self.hlsl:  # what uaddCarry does, by hand
                self.add("u", n, f"{v} + {other}")
                return self.add("u", n, f"{type_name('hlsl', 'u', n)}({self.pool[-1][0]} < {v})")
            if rng.random() < 0.4:
                return self.outs("u", n, f"umulExtended({v}, {other}, {{}}, {{}})")
            t, carry, total = type_name("glsl", "u", n), self.local(), self.local()
            self.write(f"{t} {carry};", carry)
            self.write(f"{t} {total} = {rng.choice(['uaddCarry', 'usubBorrow'])}({v}, {other}, {carry});", total, carry)
            self.pool += [(carry, "u", n), (total, "u", n)]
            return None
        if how == "build":
            v, kind, n = self.value("fhdiulmst", (1, 2, 3))
            m = rng.randint(1, 4 - n)
            parts = [v, self.like(kind, m)]
            rng.shuffle(parts)
            return self.add(kind, n + m, f"{type_name(self.lang, kind, n + m)}({', '.join(parts)})")
        v, kind, n = self.value("fhdiulmst", (1,))
        a, ka, na = self.value("fhdiulmst")
        return self.add(ka, na, f"({v} {rng.choice(['<', '>='])} {self.like(kind, 1)}) ? {a} : {self.like(ka, na)}")

    def case(self):
        self.used, self.pool, self.text, self.count = {}, [], [], 0
        for _ in range(self.rng.randint(2, 4)):
            self.bits()
            if self.rng.random() < 0.7:
                self.compute()
        self.bits()
        if self.rng.random() < 0.5:
            return self.done(" ".join(text for text, _ in self.text))
        # only the last value is a result, and the compiler may drop the others
        name, kind, n = self.pool[-1]
        needed, kept = {name}, []
        for text, sets in reversed(self.text):
            if needed & set(sets):
                needed |= set(re.findall(r"[a-z]\w*", text))
                kept.append(text)
        return self.done(f"{type_name(self.lang, kind, n)} r; {{ {' '.join(reversed(kept))} r = {name}; }}")


def make_case(lang, cid, params, body):
    return run.Case(cid, lang, run.params_of(lang, params), body, run.locals_of(lang, body))


def new_cases(lang, seed, count, shape="single"):
    maker = Maker(lang, seed) if shape == "single" else ChainMaker(lang, seed) if shape == "chain" else \
        IntegerMaker(lang, seed) if shape == "integer" else \
        NestedMaker(lang, seed, shape == "matrix")
    out, seen, letter = [], set(), {"single": "r", "nested": "n", "matrix": "m", "chain": "c", "integer": "i"}[shape]
    while len(out) < count:
        case = maker.case()
        if case and lang == "glsl" and "%" in case[1] and re.search(r"\b[pq][isl]\d|-", case[1]):
            continue  # % of a negative operand is undefined, and glslang's versions differ
        if case and case not in seen:
            seen.add(case)
            out.append(make_case(lang, f"{lang[0]}{letter}{seed}_{len(out)}", *case))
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


NESTED_TOLERANCE = {"h": 5e-2, "f": 1e-4}


def is_nested(c):
    return c.cid[1] in "nm"


def is_chain(c):
    return c.cid[1] == "c"


def sets_of(c):
    """A nested case does without the large values, whose products leave nothing of a smaller term."""
    return [s for s in range(run.EDGE_FROM) if not (is_nested(c) and run.SETS[s][0] == "large")]


def tolerance_of(c):
    """That of the least precise type the case computes in, in the text or in what it converts."""
    if is_chain(c):  # nothing rounds
        return 0.0, False
    kinds = {t.kind for t, _ in c.params + c.locals}
    kinds |= {t.kind for t in (run.parse_type(c.lang, name) for name in re.findall(r"\b(\w+)\(", c.body)) if t}
    if is_nested(c):  # errors add up, and grow with the values in between
        return max(NESTED_TOLERANCE.get(k, 0.0) for k in kinds | {"f"}), bool(kinds & set("fhd"))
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


def compare(todo, ref, cpp, values, label, show, strict, constant=0):
    """The ids of the cases that differ; strict: by more than half the tolerance."""
    bad = {}
    for c in todo:
        tolerance, floating = tolerance_of(c)
        tolerance /= 2 if strict else 1
        size, usual = None if is_nested(c) or is_chain(c) else half_sum(c), tolerance
        for s in sorted({*sets_of(c)} & {*run.constant_sets(c, constant)}) if constant else sets_of(c):
            if size:
                scale = size([[values[s, t.kind, a, k] for k in range(run.elements(t))] for a, (t, _) in enumerate(c.params)])
                if scale > math.sqrt(run.FMAX["h"]) / 4:
                    continue
                tolerance = max(usual, rules.SUM_ULPS * rules.EPS["h"] * scale)
            r, v, ok, at = [], [], True, 0
            for t, _ in c.locals:
                w = run.WORDS.get(t.kind, 1)
                for _ in range(run.elements(t)):
                    x, y = (run.from_words(t.kind, side[c.cid][s][at:at + w]) for side in (ref, cpp))
                    r, v, ok, at = [*r, x], [*v, y], ok and same(t.kind, x, y, tolerance, floating), at + w
            if not ok:
                bad.setdefault(c.cid, []).append((s, r, v))
    for c in todo:
        for s, r, v in bad.get(c.cid, [])[:show]:
            inp = [[values[s, t.kind, a, k] for k in range(run.elements(t))] for a, (t, _) in enumerate(c.params)]
            print(f"FAIL {line_of(c)}  [{len(bad[c.cid])} sets]\n     set {s} ({run.SETS[s][0]}): "
                  f"ref={run.fmt(r)} cpp={run.fmt(v)} in={' '.join(map(run.fmt, inp))}")
    print(f"{label}: {len(todo) - len(bad)}/{len(todo)} random cases match on ordinary inputs{' as constants' * bool(constant)}")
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
            bad = run.blame(f"try{i}.{ext}", texts[i], out)
            if bad:
                rest = [c for k, c in enumerate(part) if k not in bad]
                again += [rest] if rest else []
            elif len(part) > 1:  # no line
                again += [part[:len(part) // 2], part[len(part) // 2:]]
        parts = again
    ids = {c.cid for c in good}
    return [c for c in todo if c.cid in ids]


def runnable(args, todo, tmp, input_path):
    """The cases that the runner can run: lavapipe fails on a few kernels."""
    good = []
    for part in run.chunks(todo, 64):
        parts = [part]
        while parts:
            part = parts.pop()
            out = io.StringIO()
            try:
                with contextlib.redirect_stdout(out):
                    run.compile_kernels(args, [precise(part)], tmp)
                    run.run_reference(args, part, tmp, input_path)
                good += part
            except SystemExit as e:
                if e.code == 77:
                    raise
                if len(part) == 1:
                    print(f"the runner fails on {line_of(part[0])}")
                else:
                    parts += [part[:len(part) // 2], part[len(part) // 2:]]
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
    ap.add_argument("--shape", choices=["single", "nested", "matrix", "chain", "integer"], default="single", help="with --new: what the cases are")
    ap.add_argument("--append", action="store_true", help="with --new: store the cases that agree")
    ap.add_argument("--save-ref", help="write the reference values to this file")
    ap.add_argument("--ref", help="read the reference values from this file")
    ap.add_argument("--stored-refs", action="store_true", help="read them from random_refs/")
    ap.add_argument("--prune", action="store_true", help="remove the stored cases that differ")
    ap.add_argument("--constant", type=int, default=0, metavar="N", help="give N input sets as constants, as in run.py")
    ap.add_argument("--show", type=int, default=1, help="input sets shown per failing case")
    ap.add_argument("--jobs", type=int, default=os.cpu_count())
    args = ap.parse_args(argv)
    if args.stored_refs:
        args.ref = f"{REFS}/{args.lang}.txt.xz"
    # HLSL's functions and() and or() are operators to C++, always with MSVC
    clang_cl = args.cxx and run.conformance.takes_cl_options(args.cxx)
    args.extra = [*extra, *(["/clang:" * bool(clang_cl) + "-fno-operator-names", "-DSHADER_MATH_NO_OPERATOR_NAMES"]
                             if args.lang == "hlsl" and not (args.cxx and run.conformance.is_msvc(args.cxx)) else [])]
    args.dxil = args.syntax = False
    args.vendor = None
    if not args.runner and not args.ref:
        ap.error("--runner or --ref is needed")
    run.set_compiler(args)
    if not args.cxx and (args.new or not args.save_ref):
        ap.error("--cxx is needed")

    with tempfile.TemporaryDirectory() as tmp:
        input_path, bad = f"{tmp}/input.bin", set()
        todo = new_cases(args.lang, args.new, args.count, args.shape) if args.new else stored_cases(args.lang)
        if args.new:
            by_ref, by_cpp = accepted(args, todo, tmp, True), accepted(args, todo, tmp, False)
            for name, only, others in (("the shader compiler", by_ref, by_cpp), ("shader-math", by_cpp, by_ref)):
                ids = {c.cid for c in others}
                for c in only:
                    if c.cid not in ids:
                        print(f"only {name} accepts {line_of(c)}")
            ids = {c.cid for c in by_cpp}
            run.write_inputs(input_path)
            todo = runnable(args, [c for c in by_ref if c.cid in ids], tmp, input_path)
        if args.runner:
            run.compile_kernels(args, run.chunks(precise(todo), 64), tmp)
        run_cases = todo  # what the kernels were made of
        if args.cxx:
            wanted = run.without_half(args, todo)
            if args.class_half:
                wanted = [c for c in wanted if c.cid not in NOT_CLASS_HALF]
            if run.conformance.is_msvc(args.cxx):
                wanted = [c for c in wanted if not re.search(r"\b(and|or)\(", c.body)]
            todo = run.compile_cpp(args, wanted, tmp)
            bad |= {c.cid for c in wanted} - {c.cid for c in todo}
        for seed in [0, *map(int, filter(None, args.seeds.split(",") if args.runner else []))]:
            values = run.write_inputs(input_path, seed)
            ref = run.run_reference(args, run_cases, tmp, input_path) if args.runner else run.load_ref(args.ref, todo)
            if args.save_ref and seed == 0:
                run.save_ref(args.save_ref, run_cases, ref)
            if args.cxx:
                missing = [c.cid for c in todo if c.cid not in ref]
                if missing:
                    raise SystemExit(f"{args.ref} has no value of {len(missing)} cases, such as {missing[0]}: "
                                     "it has to be made again (--save-ref)")
                cpp = run.run_cpp(todo, tmp, input_path)
                bad |= compare(todo, ref, cpp, values, args.lang + (f", seed {seed}" if seed else ""), args.show,
                               args.append or args.prune, args.constant)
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
