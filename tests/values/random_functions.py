#!/usr/bin/env python3
"""Compare random shader functions with the values the languages define.

random_cases.py takes its reference values from the shader compilers. Here
Python computes them, so a check needs a C++ compiler only: the functions use
the operations whose result is exact in a few bits (+ - *, mul, dot, floor,
min, inverse of a matrix with determinant 1, bits, conversions ...), and one
with an inexact or undefined result is thrown away while it is made. A function
has parameters of random types, a struct or an array of them, statements (assignments to swizzles, rows and
elements, compound assignments, ++, if, loops over components, out parameters)
and nested expressions. Every variable is compared at its end, for a few sets
of arguments and for one of literals, which the compiler folds.

  random_functions.py --lang hlsl|glsl --cxx CXX [--seed 1] [--count 200] [--opt=-O2] [-- extra C++ flags]
      --special  infinities, NaN and -0 among the values
      --syntax   write the functions between the opt-in headers for shader syntax

The same options make the same functions on every platform. Where a rule of the
languages leaves the result open (the sign of a zero that a formula gives, the
minimum of 0 and -0), the function is thrown away as well.
Exit codes: 0 = match, 1 = mismatch, or a function that does not compile.
"""

import argparse
import collections
import functools
import itertools
import math
import os
import random
import re
import struct
import sys
import tempfile

sys.dont_write_bytecode = True
import run  # noqa: E402

SETS = 5  # of arguments; one more comes as literals
INF, NAN = math.inf, math.nan


class Rejected(Exception):
    """The value is inexact, undefined or left open: make something else."""


# ---- types -------------------------------------------------------------------
Type = collections.namedtuple("Type", "elem kind rows cols")  # kind: s(calar), v(ector) or m(atrix)
FLOATS = ("float", "half", "double")
INTS = {"int": 32, "uint": 32, "int16_t": 16, "uint16_t": 16, "int64_t": 64, "uint64_t": 64}
# the largest value and the smallest fraction: products of two still fit
EXACT = {"float": (65536, 64), "double": (65536, 64), "half": (256, 4)}
G_VECTOR = {"float": "vec", "half": "f16vec", "double": "dvec", "bool": "bvec", "int": "ivec", "uint": "uvec",
            "int16_t": "i16vec", "uint16_t": "u16vec", "int64_t": "i64vec", "uint64_t": "u64vec"}
G_MATRIX = {"float": "mat", "half": "f16mat", "double": "dmat"}
# an operator with two of these computes in the later one
H_RANK = ("bool", "int", "uint", "int64_t", "uint64_t", "half", "float", "double")
# what GLSL converts implicitly to each type
G_WIDENS = {"int": ("int16_t",), "uint": ("int", "uint16_t", "int16_t"), "uint16_t": ("int16_t",), "int64_t": ("int", "int16_t"),
            "uint64_t": ("int", "uint", "int64_t"), "float": ("int", "uint", "half"), "double": ("int", "uint", "float", "half")}


def scalar(elem):
    return Type(elem, "s", 1, 1)


def vector(elem, n):
    return Type(elem, "v", n, 1) if n > 1 else scalar(elem)


def matrix(elem, rows, cols):
    return Type(elem, "m", rows, cols)


def size(t):
    return t.rows * t.cols


def int_range(elem):
    w = INTS[elem]
    return (0, (1 << w) - 1) if elem[0] == "u" else (-(1 << (w - 1)), (1 << (w - 1)) - 1)


class Expr:
    """Code, its type and its values: for each set, the elements (of a matrix by rows)."""

    def __init__(self, code, type, values):
        self.code, self.type, self.values = code, type, values


class Variable(Expr):
    pass


def pick(values, index):
    return [[v[i] for i in index] for v in values]


def is_plain(elem, *args):
    """C++ computes these integers, in int if they have 16 bits: an overflow and a division by 0 are undefined.
    A component (v.x) computes like its vector instead, if it has 32."""
    if elem not in INTS or any(size(a.type) > 1 for a in args):
        return False
    return INTS[elem] != 32 or not any(re.search(r"\.[xyzwrgba]$", a.code) for a in args)


# ---- values ------------------------------------------------------------------
class Values:
    """What the languages compute. `special`: infinities, NaN and -0 take part."""

    def __init__(self, special):
        self.special = special

    def fit(self, elem, x, size=None):
        """x as an element; `size` bounds the terms it was summed from."""
        if elem == "bool":
            return bool(x)
        if elem in EXACT:
            limit, parts = EXACT[elem]
            x = float(x)
            if not math.isfinite(x):
                if self.special:
                    return x
                raise Rejected
            size = abs(x) if size is None or not math.isfinite(size) else size
            if max(abs(x), size) > limit or not (x * parts).is_integer():
                raise Rejected
            return x if self.special else x + 0.0
        w = INTS[elem]
        x = int(x) & ((1 << w) - 1)
        return x - (1 << w) if elem[0] == "i" and x >> (w - 1) else x

    def fit_plain(self, elem, x):
        """x as a C++ integer variable, whose overflow is undefined."""
        y = self.fit(elem, x)
        if elem in INTS and elem not in ("uint", "uint64_t") and y != x:
            raise Rejected
        return y

    def convert(self, to, frm, x, plain):
        """`plain`: a cast between C++ types, which has to be in range."""
        if to == frm:
            return x
        if to == "bool":
            return x != 0
        if to in INTS and frm in FLOATS:
            low, high = int_range(to)
            whole = math.trunc(x) if math.isfinite(x) else x
            if not low <= whole <= high:
                if plain or not self.special:
                    raise Rejected
                return 0 if x != x else min(max(whole, low), high)
            return whole
        return self.fit(to, x)

    def no_zero(self, x):
        """The sign of this zero depends on the formula."""
        if self.special and x == 0:
            raise Rejected
        return x

    def finite(self, values):
        if not all(map(math.isfinite, values)):
            raise Rejected

    def least(self, x, y, sign=1):
        if x != x or y != y:
            return y if x != x else x
        if x == y:
            if self.special and x == 0 and math.copysign(1, x) != math.copysign(1, y):
                raise Rejected
            return y
        return x if sign * x < sign * y else y

    def most(self, x, y):
        return self.least(x, y, -1)

    def divide(self, x, y):
        if y != 0:
            return x / y
        if not self.special:
            raise Rejected
        return NAN if x == 0 or x != x else math.copysign(INF, x) * math.copysign(1, y)

    def product(self, elem, a, rows, inner, b, cols):
        out = []
        for i, j in itertools.product(range(rows), range(cols)):
            terms = [self.fit(elem, a[i * inner + k] * b[k * cols + j]) for k in range(inner)]
            total = functools.reduce(lambda x, y: x + y, terms)
            out.append(self.fit(elem, total, sum(map(abs, terms)) if elem in FLOATS else None))
        return out

    def determinant(self, elem, m, n):
        self.finite(m)
        terms = []
        for p in itertools.permutations(range(n)):
            swaps = sum(p[i] > p[j] for j in range(n) for i in range(j))
            terms.append(math.prod((m[i * n + p[i]] for i in range(n)), start=(-1.0) ** swaps))
        return self.no_zero(self.fit(elem, sum(terms), sum(map(abs, terms))))

    def inverse(self, elem, m, n):
        d = self.determinant(elem, m, n)
        if abs(d) not in (0.25, 0.5, 1, 2, 4, 8):
            raise Rejected
        out = []
        for i, j in itertools.product(range(n), repeat=2):
            minor = [m[r * n + c] for r in range(n) if r != j for c in range(n) if c != i]
            out.append(self.fit(elem, (-1) ** (i + j) * self.determinant(elem, minor, n - 1) / d))
        return out


def rounding(f):
    """floor and the like: they keep infinities, NaN and the sign of a zero."""
    return lambda x: math.copysign(f(x), x) if math.isfinite(x) else x


def fraction(x):
    return x - math.floor(x) + 0.0 if math.isfinite(x) else NAN


def sign(x):
    return (x > 0) - (x < 0)


def quotient(x, y):
    return abs(x) // abs(y) * (1 if (x < 0) == (y < 0) else -1)


COMPARISONS = [("==", "equal", lambda x, y: x == y), ("!=", "notEqual", lambda x, y: x != y),
               ("<", "lessThan", lambda x, y: x < y), ("<=", "lessThanEqual", lambda x, y: x <= y),
               (">", "greaterThan", lambda x, y: x > y), (">=", "greaterThanEqual", lambda x, y: x >= y)]
SUMS = [("+", lambda x, y: x + y), ("-", lambda x, y: x - y)]
ARITHMETIC = [*SUMS, ("*", lambda x, y: x * y)]
BITS = [("&", lambda x, y: x & y), ("|", lambda x, y: x | y), ("^", lambda x, y: x ^ y)]


# ---- making functions ----------------------------------------------------------
class Maker:
    def __init__(self, lang, seed, special, syntax):
        self.rng = random.Random(seed)
        self.lang, self.hlsl, self.special, self.syntax = lang, lang == "hlsl", special, syntax
        self.values = Values(special)
        self.variables = []  # those that a statement may change
        self.widths = (1, 2, 2, 3, 3, 4, 4) if self.hlsl else (2, 3, 4)  # of matrices
        self.matrix_elems = ("float", "half", "double", "int", "uint", "bool") if self.hlsl else FLOATS
        self.float_elems, self.int_elems = FLOATS, tuple(INTS)

    # -- choices
    def chance(self, p):
        return self.rng.random() < p

    def choose(self, options):
        """Call one of the (weight, function) pairs."""
        weights, functions = zip(*[o for o in options if o[0]])
        return self.rng.choices(functions, weights)[0]()

    def attempt(self, make, tries=40):
        """What `make` gives once nothing is rejected, or None; it leaves no trace of the other times."""
        for _ in range(tries):
            saved = [v.values for v in self.variables]
            try:
                return make()
            except Rejected:
                for v, values in zip(self.variables, saved):
                    v.values = values
        return None

    # -- types and literals
    def name(self, t):
        if t.kind == "s":
            return "float16_t" if t.elem == "half" and not self.hlsl else t.elem
        if self.hlsl:
            return t.elem + {"v": str(t.rows), "m": f"{t.rows}x{t.cols}"}[t.kind]
        if t.kind == "v":
            return G_VECTOR[t.elem] + str(t.rows)
        shape = str(t.rows) if t.rows == t.cols and self.chance(0.7) else f"{t.cols}x{t.rows}"
        return G_MATRIX[t.elem] + shape

    def any_type(self):
        rng = self.rng
        elem = rng.choice(["float"] * 6 + ["half", "half", "double", "int", "int", "int", "uint", "uint", "bool", "bool",
                                           "int16_t", "uint16_t", "int64_t", "uint64_t"])
        if elem in self.matrix_elems and self.chance(0.4):
            return matrix(elem, rng.choice(self.widths), rng.choice(self.widths))
        return scalar(elem) if self.chance(0.25) else vector(elem, rng.choice((2, 3, 4)))

    def value(self, elem, argument=False):
        rng = self.rng
        if elem == "bool":
            return self.chance(0.5)
        if elem in FLOATS:
            if self.special and argument:
                return rng.choice([0.0, -0.0, INF, -INF, NAN, 1.0, -1.0, 2.0, -2.0, 0.5, -0.5, 4.0, -3.0, 1.5])
            if self.special and self.chance(0.2):
                return -0.0
            return rng.choice([0.0, 1.0, -1.0, 2.0, -2.0, 3.0, 0.5, -0.5, 4.0, -3.0, 1.5, 5.0])
        some = [0, 1, 2, 3, -1, -2, 4, 5]
        if INTS[elem] == 64 and self.chance(0.5):
            some = [1 << 31, 1 << 32, (1 << 32) - 1, -(1 << 31) - 1, (1 << 40) + 5, rng.getrandbits(50)]
            if elem[0] == "u" and argument:  # they come as double
                some = some[:3] + some[4:]
        elif elem == "uint64_t" and argument:
            some = [0, 1, 2, 3, 4, 5]
        elif self.chance(0.5):
            some = [0, 1, 2, 3, -1, -2, 5, 7, 31, 100, -7, 1 << 15, 1 << 31, rng.getrandbits(32)]
        return self.values.fit(elem, rng.choice(some))

    def literal(self, elem, x):
        if elem == "bool":
            return "true" if x else "false"
        if elem == "float":
            return repr(float(x)) + ("f" if self.chance(0.5) else "")
        if elem in FLOATS:
            return f"{self.name(scalar(elem))}({float(x)!r})"
        if elem == "int64_t" and x == int_range(elem)[0]:
            return f"(int64_t({x + 1}ll) - 1)"
        suffix = ("ull" if elem[0] == "u" else "ll") if abs(x) >> 32 else ""
        return str(x) if elem == "int" and x >= 0 else f"{elem}({x}{suffix})"

    def order(self, t):
        """The indices of the elements, as a constructor takes them."""
        if self.hlsl or t.kind != "m":
            return range(size(t))
        return [r * t.cols + c for c in range(t.cols) for r in range(t.rows)]

    def constant(self, t):
        if t.kind == "s" or t.kind == "v" and self.chance(0.3):
            x = self.value(t.elem)
            code = self.literal(t.elem, x)
            return Expr(code if t.kind == "s" else f"{self.name(t)}({code})", t, [[x] * size(t)] * SETS)
        xs = [self.value(t.elem) for _ in range(size(t))]
        code = ", ".join(self.literal(t.elem, xs[i]) for i in self.order(t))
        return Expr(f"{self.name(t)}({code})", t, [xs] * SETS)

    # -- pieces of expressions
    def each(self, code, elem, f, *args, bound=None):
        """f of the elements; scalars spread."""
        t = max((a.type for a in args), key=lambda t: t.kind != "s")
        n = size(t)
        plain = is_plain(elem, *args)
        out = []
        for i in range(SETS):
            row = []
            for xs in zip(*[a.values[i] * (n if len(a.values[i]) < n else 1) for a in args]):
                x = f(*xs)
                row.append(self.values.fit_plain(elem, x) if plain else
                           self.values.fit(elem, x, bound(*xs) if bound else None))
            out.append(row)
        if n == 1 and INTS.get(elem) == 16 and not self.hlsl and code:  # C++ makes an int of it
            code = f"{elem}({code})"
        return Expr(code, t._replace(elem=elem), out)

    def whole(self, code, t, f, *args):
        """f of the elements of each argument, for one set."""
        return Expr(code, t, [f(*[a.values[i] for a in args]) for i in range(SETS)])

    def swizzle(self, index):
        names = "xyzw" if self.chance(0.8) else "rgba"
        return "." + "".join(names[i] for i in index)

    def concrete(self, a):
        """A swizzle has no swizzles of its own (they are an option)."""
        if a.type.kind == "v" and re.search(r"\.[xyzwrgba]+$|\._[m0-9_]+$", a.code):
            return f"{self.name(a.type)}({a.code})"
        return a.code

    def element(self, r, c):
        if not self.hlsl:
            return self.rng.choice([f"[{c}][{r}]", f"[{c}]{self.swizzle([r])}"])
        return self.rng.choice([f"[{r}][{c}]", f"._m{r}{c}", f"._{r + 1}{c + 1}"])

    def expr(self, t, depth):
        if depth <= 0 or self.chance(0.1):
            known = [v for v in self.variables if v.type == t]
            if known and self.chance(0.85):
                v = self.rng.choice(known)
                return Expr(v.code, t, v.values)
            return self.constant(t)
        sub = functools.partial(self.expr, depth=depth - 1)
        if t.kind == "m":
            return self.matrix_expr(t, sub)
        if self.chance(0.3):
            return self.parts_of(t, sub)
        if self.chance(0.17):
            return self.any_elem_expr(t, sub)
        if t.elem == "bool":
            return self.bool_expr(t, sub, depth)
        return self.int_expr(t, sub) if t.elem in INTS else self.float_expr(t, sub)

    # -- components, rows and constructors
    def parts_of(self, t, sub):
        rng, elem, n = self.rng, t.elem, size(t)
        in_matrix = elem in self.matrix_elems

        def of_vector():
            m = rng.choice((2, 3, 4))
            a = sub(vector(elem, m))
            index = [rng.randrange(m) for _ in range(n)]
            code = f"{a.code}[{index[0]}]" if n == 1 and self.chance(0.4) else self.concrete(a) + self.swizzle(index)
            return Expr(code, t, pick(a.values, index))

        def of_matrix():
            r, c = rng.choice(self.widths), rng.choice(self.widths)
            a = sub(matrix(elem, r, c))
            i, j = rng.randrange(r), rng.randrange(c)
            return Expr(a.code + self.element(i, j), t, pick(a.values, [i * c + j]))

        def line():
            m = rng.choice(self.widths)
            i = rng.randrange(m)
            a = sub(matrix(elem, m, n) if self.hlsl else matrix(elem, n, m))
            return Expr(f"{a.code}[{i}]", t, pick(a.values, [i * n + j if self.hlsl else j * m + i for j in range(n)]))

        def element_list():
            r, c = rng.choice(self.widths), rng.choice(self.widths)
            a = sub(matrix(elem, r, c))
            index = [(rng.randrange(r), rng.randrange(c)) for _ in range(n)]
            form = "_m{}{}" if self.chance(0.6) else "_{}{}"
            shift = 0 if "m" in form else 1
            code = "".join(form.format(i + shift, j + shift) for i, j in index)
            return Expr(f"{a.code}.{code}", t, pick(a.values, [i * c + j for i, j in index]))

        def from_matrix():
            a = sub(matrix(elem, 2, 2))
            return Expr(f"{self.name(t)}({a.code})", t, a.values)

        if n == 1:
            return self.choose([(4, of_vector), (6 * in_matrix, of_matrix)])
        return self.choose([(8, of_vector), (3 * in_matrix, line), (7, lambda: self.constructor(t, sub)),
                            (2 * (self.hlsl and in_matrix and n < 4), element_list),
                            (self.hlsl and in_matrix and n == 4, from_matrix)])

    def constructor(self, t, sub):
        """A vector or matrix from vectors and scalars, also across the rows."""
        parts, left = [], size(t)
        while left:
            m = self.rng.randint(1, min(4, left))
            parts.append(sub(vector(t.elem, m)))
            left -= m
        if len(parts) == 1:
            raise Rejected
        place = {e: k for k, e in enumerate(self.order(t))}
        return self.whole(f"{self.name(t)}({', '.join(p.code for p in parts)})", t,
                          lambda *vs: [sum(vs, [])[place[k]] for k in range(size(t))], *parts)

    # -- for every element type
    def any_elem_expr(self, t, sub):
        elem, n, rng = t.elem, size(t), self.rng

        def select():
            c, a, b = sub(t._replace(elem="bool")), sub(t), sub(t)
            if n > 1:
                code = f"select({c.code}, {a.code}, {b.code})" if self.hlsl else f"mix({b.code}, {a.code}, {c.code})"
            elif elem == "half":  # no common type with a literal
                raise Rejected
            else:
                code = f"({c.code} ? {self.name(t)}({a.code}) : {self.name(t)}({b.code}))"
            return self.each(code, elem, lambda z, x, y: x if z else y, c, a, b)

        def cast():
            frm = rng.choice([e for e in (*self.float_elems, *self.int_elems, "bool") if e != elem])
            a = sub(t._replace(elem=frm))
            return self.whole(f"{self.name(t)}({a.code})", t,
                              lambda v: [self.values.convert(elem, frm, x, n == 1) for x in v], a)

        return self.choose([(10, select), (7, cast)])

    # -- bool
    def comparison(self, n, depth):
        elem = self.rng.choice(self.float_elems if self.chance(0.6) else self.int_elems)
        a, b = self.expr(vector(elem, n), depth), self.expr(vector(elem, n), depth)
        op, function, f = self.rng.choice(COMPARISONS)
        code = f"({a.code} {op} {b.code})" if self.hlsl or n == 1 else f"{function}({a.code}, {b.code})"
        return self.each(code, "bool", f, a, b)

    def bool_expr(self, t, sub, depth):
        rng, n = self.rng, size(t)

        def invert():
            a = sub(t)
            return self.each(f"(!{a.code})" if self.hlsl or n == 1 else f"not({a.code})", "bool", lambda x: not x, a)

        def reduce():
            shape = vector("bool", rng.choice((2, 3, 4)))
            if self.hlsl and self.chance(0.4):
                shape = matrix("bool", rng.choice((2, 3, 4)), rng.choice((2, 3, 4)))
            if self.hlsl and self.chance(0.4):  # of numbers, where NaN is not 0
                shape = shape._replace(elem=rng.choice(["float", "half", "int", "uint"]))
            a, f = sub(shape), rng.choice([any, all])
            return self.whole(f"{f.__name__}({a.code})", t, lambda v: [f(x != 0 for x in v)], a)

        def classify():
            a = sub(t._replace(elem=rng.choice(["float", "half"])))
            name, f = rng.choice([("isnan", math.isnan), ("isinf", math.isinf), ("isfinite", math.isfinite)][:3 if self.hlsl else 2])
            return self.each(f"{name}({a.code})", "bool", f, a)

        def logical():
            a, b = sub(t), sub(t)
            op, f = rng.choice([("and", lambda x, y: x and y), ("or", lambda x, y: x or y)])
            return self.each(f"{op}({a.code}, {b.code})", "bool", f, a, b)

        def equal_wholes():
            u = rng.choice([vector("float", 3), vector("int", 2), matrix("float", 2, 3), matrix("double", 4, 4),
                            matrix("float", 3, 3)])
            a, b, same = sub(u), sub(u), self.chance(0.5)
            return self.whole(f"({a.code} {'==' if same else '!='} {b.code})", t,
                              lambda v, w: [all(x == y for x, y in zip(v, w)) == same], a, b)

        return self.choose([(50, lambda: self.comparison(n, depth - 1)), (12, invert), (6, classify), (25 * (n == 1), reduce),
                            (25 * (self.hlsl and n > 1), logical), (10 * (not self.hlsl and n == 1), equal_wholes)])

    # -- numbers
    def division(self, op, a, b):
        """/ or % of integers. A division by 0 gives all ones; in plain C++ it is undefined, and so is INT_MIN / -1."""
        elem = a.type.elem
        plain = is_plain(elem, a, b)

        def f(x, y):
            if plain and (y == 0 or y == -1 and x == int_range(elem)[0]):
                raise Rejected
            if y == 0:
                return -1
            return quotient(x, y) if op == "/" else x - y * quotient(x, y)
        return f

    def binary(self, t, sub):
        """+ - * of two, also of a vector and a scalar."""
        shapes = [t, t]
        if size(t) > 1 and self.chance(0.4):
            shapes[self.rng.randrange(2)] = scalar(t.elem)
        a, b = map(sub, shapes)
        op, f = self.rng.choice(ARITHMETIC)
        return self.each(f"({a.code} {op} {b.code})", t.elem, f, a, b)

    def mixed(self, t, sub):
        """+ - * with an operand of a type that converts to this one."""
        lower = G_WIDENS.get(t.elem, ())
        if self.hlsl:
            lower = H_RANK[:H_RANK.index(t.elem)] if t.elem in H_RANK else ()
            if t.elem == "int64_t":  # with a uint it is a uint64_t, as in DXC
                lower = ("bool", "int")
        if not lower:
            raise Rejected
        frm = self.rng.choice(lower)
        a, b = sub(t._replace(elem=frm) if t.kind != "v" or self.chance(0.7) else scalar(frm)), sub(t)
        op, f = self.rng.choice(ARITHMETIC)
        a.values = [[self.values.convert(t.elem, frm, x, True) for x in v] for v in a.values]
        return self.each(f"({a.code} {op} {b.code})", t.elem, f, a, b)

    def negate(self, t, sub):
        if t.elem == "uint16_t" and t.kind == "s":  # an int
            raise Rejected
        a = sub(t)
        return self.each(f"(-{a.code})" if a.code[0] != "-" else f"(-({a.code}))", t.elem, lambda x: -x, a)

    def least_or_most(self, t, sub):
        a, b = sub(t), sub(t)
        name, f = self.rng.choice([("min", self.values.least), ("max", self.values.most)])
        return self.each(f"{name}({a.code}, {b.code})", t.elem, f, a, b)

    def int_expr(self, t, sub):
        rng, elem, n, width = self.rng, t.elem, size(t), INTS[t.elem]

        def bits():
            a, b = sub(t), sub(t)
            op, f = rng.choice(BITS)
            return self.each(f"({a.code} {op} {b.code})", elem, f, a, b)

        def shift():
            a, k = sub(t), rng.randrange(width)
            op, f = rng.choice([("<<", lambda x: x << k), (">>", lambda x: x >> k)])
            by = self.literal(elem, k)
            return self.each(f"({a.code} {op} {by if n == 1 or self.chance(0.5) else f'{self.name(t)}({by})'})", elem, f, a)

        def divide():
            a, b, op = sub(t), sub(t), rng.choice("/%")
            return self.each(f"({a.code} {op} {b.code})", elem, self.division(op, a, b), a, b)

        def bit_function():
            options = [("reversebits" if self.hlsl else "bitfieldReverse", lambda x: int(f"{x:0{width}b}"[::-1], 2))]
            if self.hlsl:
                options += [("countbits", lambda x: bin(x).count("1")), ("firstbitlow", lambda x: (x & -x).bit_length() - 1),
                            ("firstbithigh", lambda x: x.bit_length() - 1)]
            a, (name, f) = sub(t), rng.choice(options)
            return self.each(f"{name}({a.code})" if width == 32 else f"{self.name(t)}({name}({a.code}))", elem, f, a)

        def bit_field():
            a, at, count = sub(t), rng.randrange(20), rng.randint(0, 12)
            low = (1 << count) - 1
            if self.chance(0.5):
                b = sub(t)
                return self.each(f"bitfieldInsert({a.code}, {b.code}, {at}, {count})", elem,
                                 lambda x, y: (x & ~(low << at)) | ((y & low) << at), a, b)

            def extract(x):
                y = (x >> at) & low
                return y - (1 << count) if elem == "int" and count and y >> (count - 1) else y
            return self.each(f"bitfieldExtract({a.code}, {at}, {count})", elem, extract, a)

        def absolute():
            a, (name, f) = sub(t), rng.choice([("abs", abs), ("sign", sign)])
            return self.each(f"{self.name(t)}({name}({a.code}))" if self.hlsl and width != 32 else f"{name}({a.code})", elem, f, a)

        def dot():
            u = vector(elem, rng.choice((2, 3, 4)))
            a, b = sub(u), sub(u)
            return self.whole(f"dot({a.code}, {b.code})", t, lambda v, w: self.values.product(elem, v, 1, size(u), w, 1), a, b)

        def product():
            m = rng.choice((2, 3, 4))
            a, v = sub(matrix(elem, n, m)), sub(vector(elem, m))
            return self.whole(f"mul({a.code}, {v.code})", t, lambda x, y: self.values.product(elem, x, n, m, y, 1), a, v)

        return self.choose([(35, lambda: self.binary(t, sub)), (7, lambda: self.mixed(t, sub)), (3, lambda: self.negate(t, sub)),
                            (6, lambda: self.least_or_most(t, sub)), (6, bits), (6, shift), (6, divide),
                            (8 * (elem == "uint" or self.hlsl and elem == "uint16_t" and n > 1), bit_function), (8 * (not self.hlsl and width == 32), bit_field),
                            (6 * (elem[0] == "i"), absolute), (4 * (self.hlsl and n == 1 and width == 32), dot),
                            (4 * (self.hlsl and n > 1 and width == 32), product)])

    def float_expr(self, t, sub):
        rng, values, elem, n = self.rng, self.values, t.elem, size(t)
        # HLSL's float functions give a float for a double
        narrows = self.hlsl and elem == "double"

        def call(name, f, *args, cast=narrows, **more):
            code = f"{name}({', '.join(a.code for a in args)})"
            return self.each(f"{self.name(t)}({code})" if cast else code, elem, f, *args, **more)

        def divide():
            a, b = sub(t), sub(t)
            return self.each(f"({a.code} / {b.code})", elem, values.divide, a, b)

        def dot():
            u = vector(elem, rng.choice((2, 3, 4)))
            a, b = sub(u), sub(u)
            return self.whole(f"dot({a.code}, {b.code})", t, lambda v, w: values.product(elem, v, 1, size(u), w, 1), a, b)

        def determinant():
            m = rng.choice((2, 3, 4))
            a = sub(matrix(elem, m, m))
            return self.whole(f"determinant({a.code})", t, lambda v: [values.determinant(elem, v, m)], a)

        def product():
            m, left = rng.choice((2, 3, 4)), self.chance(0.5)
            a, v = sub(matrix(elem, n, m) if left else matrix(elem, m, n)), sub(vector(elem, m))
            first, second = (a, v) if left else (v, a)
            code = f"mul({first.code}, {second.code})" if self.hlsl else f"({first.code} * {second.code})"
            if left:
                return self.whole(code, t, lambda x, y: values.product(elem, x, n, m, y, 1), a, v)
            return self.whole(code, t, lambda x, y: values.product(elem, y, 1, m, x, n), a, v)

        def cross():
            a, b = sub(t), sub(t)

            def f(v, w):
                pairs = [(v[i] * w[j], v[j] * w[i]) for i, j in ((1, 2), (2, 0), (0, 1))]
                return [values.fit(elem, x - y, abs(x) + abs(y)) for x, y in pairs]
            code = f"cross({a.code}, {b.code})"
            return self.whole(f"{self.name(t)}({code})" if narrows else code, t, f, a, b)

        def one_argument():
            options = [("floor", rounding(math.floor)), ("ceil", rounding(math.ceil)), ("trunc", rounding(math.trunc)),
                       ("frac" if self.hlsl else "fract", fraction), ("round" if self.hlsl else "roundEven", rounding(round)),
                       ("abs", abs), ("sign", sign)]
            if self.hlsl:
                options.append(("saturate", lambda x: values.least(values.most(x, 0.0), 1.0)))
            name, f = rng.choice(options)
            return call(name, f, sub(t), cast=narrows or self.hlsl and name == "sign")

        def step():
            return call("step", lambda x, y: float(not y < x), sub(t), sub(t))

        def clamp():
            a, b, c = sub(t), sub(t), sub(t)
            return self.each(f"clamp({a.code}, min({b.code}, {c.code}), max({b.code}, {c.code}))", elem,
                             lambda x, y, z: values.least(values.most(x, values.least(y, z)), values.most(y, z)), a, b, c)

        def mix():
            def f(x, y, z):
                values.finite((x, y, z))
                return values.no_zero(values.fit(elem, x * (1 - z)) + values.fit(elem, y * z))
            return call("lerp" if self.hlsl else "mix", f, sub(t), sub(t), sub(t),
                        bound=lambda x, y, z: (abs(x) + abs(y)) * (1 + abs(z)))

        def smoothstep():
            low, width = rng.choice([-2.0, -1.0, 0.0, 1.0, 2.0]), rng.choice([1.0, 2.0, 4.0])
            edges = [Expr(self.literal(elem, x), scalar(elem), [[x]] * SETS) for x in (low, low + width)]

            def f(x, y, z):
                values.finite([z])
                q = min(max((z - x) / (y - x), 0.0), 1.0)
                return values.no_zero(values.fit(elem, q * q) * values.fit(elem, 3 - 2 * q))
            return call("smoothstep", f, *edges, sub(t))

        def multiply_add():
            a, b, c = sub(t), sub(t), sub(t)
            code = f"mad({a.code}, {b.code}, {c.code})" if self.hlsl and not narrows else f"(({a.code} * {b.code}) + {c.code})"
            return self.each(code, elem, lambda x, y, z: values.fit(elem, x * y) + z, a, b, c,
                             bound=lambda x, y, z: abs(x * y) + abs(z))

        def reflect():
            a, b = sub(t), sub(t)

            def f(v, w):
                values.finite(v + w)
                d = 2 * values.product(elem, v, 1, n, w, 1)[0]
                return [values.no_zero(values.fit(elem, x - values.fit(elem, d * y), abs(x) + abs(d * y))) for x, y in zip(v, w)]
            return self.whole(f"reflect({a.code}, {b.code})", t, f, a, b)

        def square_root():
            a = sub(t)
            return call("sqrt", lambda x: abs(values.no_zero(x)), Expr(f"({a.code} * {a.code})", t, self.each("", elem, lambda x: x * x, a) and a.values))

        def length():
            u = vector(elem, rng.choice((2, 3, 4)))
            a = sub(u)

            def f(v):
                values.finite(v)
                parts = EXACT[elem][1]
                square = int(values.product(elem, v, 1, size(u), v, 1)[0] * parts * parts)
                if math.isqrt(square) ** 2 != square:
                    raise Rejected
                return [values.fit(elem, math.isqrt(square) / parts)]
            code = f"length({a.code})"
            return self.whole(f"{self.name(t)}({code})" if narrows else code, t, f, a)

        def modulo():
            def f(x, y):
                values.finite((x, y))
                if y == 0 or abs(x / y) > (32 if elem == "half" else 1 << 16):
                    raise Rejected
                return values.no_zero(math.fmod(x, y) if self.hlsl else x - y * math.floor(x / y))
            return call("fmod" if self.hlsl else "mod", f, sub(t), sub(t))

        def faceforward():
            a, b, c = sub(t), sub(t), sub(t)

            def f(v, i, g):
                values.finite(i + g)
                return v if values.product(elem, i, 1, n, g, 1)[0] < 0 else [values.fit(elem, -x) for x in v]
            code = f"faceforward({a.code}, {b.code}, {c.code})"
            return self.whole(f"{self.name(t)}({code})" if narrows else code, t, f, a, b, c)

        def through_bits():
            to, back = rng.choice([("asuint", "asfloat"), ("asint", "asfloat")] if self.hlsl else
                                  [("floatBitsToUint", "uintBitsToFloat"), ("floatBitsToInt", "intBitsToFloat")])
            a = sub(t)
            return self.each(f"{back}({to}({a.code}))", elem, lambda x: x, a)

        def spread():  # s.xxx
            a = sub(scalar(elem))
            code = a.code if a.code.isidentifier() else f"float({a.code})"
            return Expr(f"{code}.{rng.choice('xr') * n}", t, [v * n for v in a.values])

        def remainder():  # s % t
            def f(x, y):
                if not math.isfinite(x) or y != y or y == 0:
                    raise Rejected
                return values.no_zero(math.fmod(x, y))
            a, b = sub(t), sub(t)
            return self.each(f"(float({a.code}) % {b.code})", elem, f, a, b)

        def first():  # float(v)
            a = sub(vector(elem, rng.choice((2, 3, 4))))
            return Expr(f"float({self.concrete(a)})", t, pick(a.values, [0]))

        one, shader_float = n == 1, self.syntax and elem == "float"
        return self.choose([
            (20, lambda: self.binary(t, sub)), (6, lambda: self.mixed(t, sub)), (2, lambda: self.negate(t, sub)),
            (5, lambda: self.least_or_most(t, sub)), (3, divide), (12 * one, dot), (8 * one, determinant), (20 * (not one), product),
            (6 * (n == 3), cross), (11, one_argument), (4, step), (5, clamp), (5, multiply_add), (3, mix), (2, smoothstep),
            (4 * (not one and not narrows), reflect), (3 * (elem == "float"), through_bits),
            (3, square_root), (5 * one, length), (4, modulo), (2 * (not one), faceforward),
            (7 * (shader_float and not one), spread), (4 * (shader_float and one and self.hlsl), remainder),
            (4 * (shader_float and one), first)])

    # -- matrices
    def matrix_expr(self, t, sub):
        rng, values, (elem, _, r, c) = self.rng, self.values, t

        def lines():
            n, u = (r, vector(elem, c)) if self.hlsl else (c, vector(elem, r))
            a = [sub(u) for _ in range(n)]
            code = f"{self.name(t)}({', '.join(x.code for x in a)})"
            if self.hlsl:
                return self.whole(code, t, lambda *v: sum(v, []), *a)
            return self.whole(code, t, lambda *v: [v[j][i] for i in range(r) for j in range(c)], *a)

        def comparison():
            u = t._replace(elem=rng.choice(["float", "half", "int"]))
            a, b, (op, _, f) = sub(u), sub(u), rng.choice(COMPARISONS)
            return self.each(f"({a.code} {op} {b.code})", "bool", f, a, b)

        def cast():
            frm = {"int": "float", "float": "int"}[elem]
            a = sub(t._replace(elem=frm))
            return self.whole(f"{self.name(t)}({a.code})", t, lambda v: [values.convert(elem, frm, x, False) for x in v], a)

        def transpose():
            a = sub(matrix(elem, c, r))
            return Expr(f"transpose({a.code})", t, pick(a.values, [j * r + i for i in range(r) for j in range(c)]))

        def cut():
            rows, cols = rng.randint(r, 4), rng.randint(c, 4)
            if (rows, cols) == (r, c):
                raise Rejected
            a = sub(matrix(elem, rows, cols))
            code = f"(({self.name(t)}){a.code})" if self.hlsl else f"{self.name(t)}({a.code})"
            return Expr(code, t, pick(a.values, [i * cols + j for i in range(r) for j in range(c)]))

        def product():
            m = rng.choice(self.widths)
            a, b = sub(matrix(elem, r, m)), sub(matrix(elem, m, c))
            code = f"mul({a.code}, {b.code})" if self.hlsl else f"({a.code} * {b.code})"
            return self.whole(code, t, lambda v, w: values.product(elem, v, r, m, w, c), a, b)

        def outer_product():
            a, b = sub(vector(elem, r)), sub(vector(elem, c))
            return self.whole(f"outerProduct({a.code}, {b.code})", t, lambda v, w: values.product(elem, v, r, 1, w, c), a, b)

        def inverse():
            a = sub(t)
            return self.whole(f"inverse({a.code})", t, lambda v: values.inverse(elem, v, r), a)

        def from_scalar():
            a = sub(scalar(elem))
            if self.hlsl:
                return Expr(f"(({self.name(t)})({a.code}))", t, [v * size(t) for v in a.values])
            return Expr(f"{self.name(t)}({a.code})", t,
                        [[v[0] if i == j else 0.0 for i in range(r) for j in range(c)] for v in a.values])

        def binary():
            a, b, (op, f) = sub(t), sub(t), rng.choice(ARITHMETIC)
            if op == "*" and not self.hlsl:
                return self.each(f"matrixCompMult({a.code}, {b.code})", elem, f, a, b)
            return self.each(f"({a.code} {op} {b.code})", elem, f, a, b)

        def with_scalar():
            a, b, (op, f) = sub(t), sub(scalar(elem)), rng.choice(ARITHMETIC)
            a, b = (a, b) if self.chance(0.5) else (b, a)
            return self.each(f"({a.code} {op} {b.code})", elem, f, a, b)

        def half_of():
            a = sub(t)
            return self.each(f"({a.code} / 2.0)" if elem == "float" else f"({a.code} * {self.name(scalar(elem))}(0.5))", elem, lambda x: x / 2, a)

        shapes = [(12, lines), (5 * (size(t) > 1), lambda: self.constructor(t, sub)), (3, transpose), (8, cut)]
        if elem == "bool":
            return self.choose([*shapes, (72, comparison)])
        return self.choose([
            *shapes, (4 * (self.hlsl and elem in ("int", "float")), cast), (20, product), (6 * (not self.hlsl), outer_product),
            (5 * (not self.hlsl and r == c), inverse), (4 * (size(t) > 1), from_scalar), (22, binary),
            (8 * (size(t) > 1), with_scalar), (4, lambda: self.negate(t, sub)),
            (4 * self.hlsl, lambda: self.least_or_most(t, sub)), (3 * (not self.hlsl), half_of)])

    # -- statements
    def store(self, variable, index, values, mask):
        """values into the elements `index`, for the sets of arguments that come here."""
        out = [list(v) for v in variable.values]
        for i in range(SETS):
            for k, x in zip(index, values[i] if mask[i] else []):
                out[i][k] = x
        variable.values = out

    def any_variable(self, fits, but=None):
        """Python compares by identity here: two variables may hold the same."""
        some = [v for v in self.variables if v is not but and fits(v.type)]
        if not some:
            raise Rejected
        return self.rng.choice(some)

    def place(self):
        """What can be assigned to: an expression, the variable and the indices of the elements."""
        rng, v = self.rng, self.rng.choice(self.variables)
        elem, kind, r, c = v.type

        def at(code, t, index):
            return Expr(v.code + code, t, pick(v.values, index)), v, index

        if kind == "s" or self.chance(0.25):
            return at("", v.type, range(size(v.type)))
        if kind == "v":
            if self.chance(0.35):
                i = rng.randrange(r)
                return at(rng.choice([self.swizzle([i]), f"[{i}]"]), scalar(elem), [i])
            index = rng.sample(range(r), rng.randint(2, r))
            return at(self.swizzle(index), vector(elem, len(index)), index)

        def one():
            i, j = rng.randrange(r), rng.randrange(c)
            return at(self.element(i, j), scalar(elem), [i * c + j])

        def line(part=False):
            i, n = (rng.randrange(r), c) if self.hlsl else (rng.randrange(c), r)
            index = [i * c + k if self.hlsl else k * c + i for k in range(n)]
            if not part:
                return at(f"[{i}]", vector(elem, n), index)
            if n < 2:
                raise Rejected
            some = rng.sample(range(n), rng.randint(2, n))
            return at(f"[{i}]{self.swizzle(some)}", vector(elem, len(some)), [index[k] for k in some])

        def element_list():
            some = rng.sample(list(itertools.product(range(r), range(c))), rng.randint(2, 3))
            return at("." + "".join(f"_m{i}{j}" for i, j in some), vector(elem, len(some)), [i * c + j for i, j in some])

        return self.choose([(35, line), (25, one), (20, lambda: line(True)),
                            (20 * (self.hlsl and r * c > 2), element_list)])

    def statement(self, mask, nested=False):
        rng, values = self.rng, self.values

        def assign():
            to, v, index = self.place()
            a = self.expr(to.type, rng.choice([1, 2, 2, 3]))
            self.store(v, index, a.values, mask)
            # HLSL's determinant of doubles is a float, which v[i] of a double vector takes with a cast between the headers
            if self.hlsl and self.syntax and to.type == scalar("double") and to.code[-1] == "]":
                return f"{to.code} = double({a.code});"
            return f"{to.code} = {a.code};"

        def compound():
            to, v, index = self.place()
            elem, kind, r, c = to.type
            if elem == "bool":
                raise Rejected
            with_scalar = kind != "s" and self.chance(0.3)
            a = self.expr(scalar(elem) if with_scalar else to.type, rng.choice([0, 1, 1, 2]))
            op, f = rng.choice(ARITHMETIC + ([*BITS, ("/", None), ("%", None)] if elem in INTS and kind != "m" else []))
            f = f or self.division(op, to, a)
            if op == "*" and kind == "m" and not self.hlsl and not with_scalar:
                if r != c:
                    raise Rejected
                result = self.whole("", to.type, lambda x, y: values.product(elem, x, r, r, y, r), to, a)
            else:
                result = self.each("", elem, f, to, a)
            self.store(v, index, result.values, mask)
            return f"{to.code} {op}= {a.code};"

        def convert_and_assign():
            to, v, index = self.place()
            (elem, kind, r, c), one = to.type, size(to.type) == 1
            if one and elem == "double" and not self.syntax:  # a component does not convert to it
                raise Rejected
            some = [e for e in (*FLOATS, *INTS, "bool") if e != elem and (kind != "m" or e in self.matrix_elems)]
            frm = rng.choice(some if self.hlsl else [e for e in G_WIDENS.get(elem, ()) if e in some] or [None])
            if frm is None:
                raise Rejected
            u = Type(frm, kind, r, c)
            if self.hlsl and not one and self.chance(0.4):  # the first elements
                u = vector(frm, rng.randint(r, 4)) if kind == "v" else matrix(frm, rng.randint(r, 4), rng.randint(c, 4))
            elif self.hlsl and not one and self.chance(0.2):
                u = scalar(frm)
            a = self.expr(u, rng.choice([1, 2]))
            if one and (to.code == v.code or to.code[-1] == "]") and re.search(r"[.\]]", a.code):  # nor to any plain C++ value
                raise Rejected
            if self.syntax and one and elem in (*INTS, "bool") and frm in FLOATS and (to.code == v.code or to.code[-1] == "]"):
                raise Rejected  # int i = s needs int(s)
            if self.syntax and one and elem == "double" and frm in ("float", "half") and to.code[-1] == "]":
                raise Rejected  # v[i] = s needs double(s)
            first = [i * u.cols + j for i in range(r) for j in range(c)] if size(u) > 1 else [0] * (r * c)
            self.store(v, index, [[values.convert(elem, frm, x, size(u) == 1) for x in xs] for xs in pick(a.values, first)], mask)
            return f"{to.code} = {a.code};"

        def mixed_compound():
            """HLSL computes in the wider type and converts back; GLSL widens the right side."""
            to, v, index = self.place()
            elem, kind, r, c = to.type
            some = H_RANK if self.hlsl else (*G_WIDENS.get(elem, ()), elem)
            if elem == "bool" or elem not in some or kind == "s" and (to.code == v.code or "." not in to.code):
                raise Rejected
            frm = rng.choice([e for e in some if e != elem and (kind != "m" or e in self.matrix_elems)] or [None])
            u = scalar(frm) if kind != "s" and self.chance(0.3) else to.type._replace(elem=frm)
            if frm is None or {elem, frm} == {"uint", "int64_t"} or frm == "double" and size(u) == 1 or not self.hlsl and kind == "m":
                raise Rejected
            wide = max(elem, frm, key=some.index) if self.hlsl else elem
            a, (op, f) = self.expr(u, rng.choice([0, 1, 1, 2])), rng.choice(ARITHMETIC)
            wider = [Expr(x.code, x.type._replace(elem=wide), [[values.convert(wide, x.type.elem, e, True) for e in xs] for xs in x.values])
                     for x in (to, a)]
            result = self.each("", wide, f, *wider)
            self.store(v, index, [[values.convert(elem, wide, x, kind == "s") for x in xs] for xs in result.values], mask)
            return f"{to.code} {op}= {a.code};"

        def increment():
            to, v, index = self.place()
            if to.type.elem == "bool":
                raise Rejected
            op, by = rng.choice([("++", 1), ("--", -1)])
            self.store(v, index, self.each("", to.type.elem, lambda x: x + by, to).values, mask)
            return f"{to.code}{op};" if self.chance(0.5) else f"{op}{to.code};"

        def branch():
            if nested:
                raise Rejected
            c = self.comparison(1, 1)
            yes = [m and v[0] for m, v in zip(mask, c.values)]
            no = [m and not v[0] for m, v in zip(mask, c.values)]
            lines = [f"if ({c.code}) {{", *self.block(yes, rng.randint(1, 2)), "}"]
            other = self.block(no, rng.randint(0, 2))
            return "\n    ".join(lines + (["else {", *other, "}"] if other else []))

        def loop():
            """Over components, where a write shows in the next step."""
            v = self.any_variable(lambda t: t.kind == "v" and t.elem != "bool")
            a, b = (self.any_variable(lambda t: t == v.type) for _ in range(2))
            n, (op, f), backwards = v.type.rows, rng.choice(ARITHMETIC), self.chance(0.5)
            now = [list(x) for x in v.values]
            for i in range(SETS):
                x, y = (now[i] if e is v else e.values[i] for e in (a, b))
                for k in range(n):
                    now[i][k] = values.fit_plain(v.type.elem, f(x[n - 1 - k], y[k]) if backwards else f(now[i][k], x[(k + 1) % n]))
            self.store(v, range(n), now, mask)
            step = (f"{v.code}[i] = {a.code}[{n - 1} - i] {op} {b.code}[i];" if backwards else
                    f"{v.code}[i] {op}= {a.code}[(i + 1) % {n}];")
            return f"for (int i = 0; i < {n}; ++i) {step}"

        def loop_over_lines():
            v = self.any_variable(lambda t: t.kind == "m" and t.elem != "bool")
            elem, _, r, c = v.type
            n, width, (op, f) = (r if self.hlsl else c), (c if self.hlsl else r), rng.choice(SUMS)
            now = [list(x) for x in v.values]
            for m in now:
                for k in range(n):
                    index = [[j * c + i if self.hlsl else i * c + j for i in range(width)] for j in (k, n - 1 - k)]
                    for p, x in [(p, values.fit_plain(elem, f(m[p], m[q]))) for p, q in zip(*index)]:
                        m[p] = x
            self.store(v, range(r * c), now, mask)
            return f"for (int i = 0; i < {n}; ++i) {v.code}[i] {op}= {v.code}[{n - 1} - i];"

        return self.choose([(42, assign), (26, compound), (10, convert_and_assign), (8, mixed_compound), (5, increment), (9, branch), (8, loop), (3, loop_over_lines),
                            (9, lambda: self.out_parameters(mask)), (10 * self.syntax, lambda: self.own_functions(mask))])

    def block(self, mask, count):
        lines = [self.attempt(lambda: self.statement(mask, True)) for _ in range(count)]
        return ["    " + ln for ln in lines if ln]

    def out_parameters(self, mask):
        rng, values = self.rng, self.values

        def is_float(t):
            return t.elem == "float" and t.kind != "m"

        def save(v, xs):
            self.store(v, range(size(v.type)), xs, mask)

        def modf():
            v = self.any_variable(is_float)
            whole, a = self.any_variable(lambda t: t == v.type, but=v), self.expr(v.type, 2)
            for x in a.values:
                values.finite(x)
            rest = (lambda x: x - math.trunc(x) + 0.0) if self.hlsl else (lambda x: math.copysign(x - math.trunc(x), x))
            save(v, [[rest(x) for x in xs] for xs in a.values])
            save(whole, [[rounding(math.trunc)(x) for x in xs] for xs in a.values])
            return f"{v.code} = modf({a.code}, {whole.code});"

        def frexp():
            v = self.any_variable(is_float)
            e = self.any_variable(lambda t: t == v.type._replace(elem="float" if self.hlsl else "int"), but=v)
            a = self.expr(v.type, 2)
            for x in a.values:
                values.finite(x)
            pairs = [[math.frexp(x) for x in xs] for xs in a.values]
            # as in DXIL, HLSL's has no sign
            save(v, [[values.fit("float", abs(m) if self.hlsl else m) for m, _ in xs] for xs in pairs])
            save(e, [[values.fit(e.type.elem, k) for _, k in xs] for xs in pairs])
            return f"{v.code} = frexp({a.code}, {e.code});"

        def reference_to_swizzle():
            v = self.any_variable(lambda t: is_float(t) and t.rows >= 3)
            index, s = rng.sample(range(v.type.rows), 3), self.expr(scalar("float"), 1)
            now = []
            for xs, (k,) in zip(pick(v.values, index), s.values):
                x, y, z = (values.fit("float", x * k) for x in xs)
                now.append([y, values.fit("float", x + z), z])
            self.store(v, index, now, mask)
            return f"twist(shader_math::ext::ref({v.code}{self.swizzle(index)}), {s.code});"

        def multiply_extended():
            elem = rng.choice(["int", "uint"])
            high = self.any_variable(lambda t: t.elem == elem and t.kind != "m")
            low = self.any_variable(lambda t: t == high.type, but=high)
            a, b = self.expr(high.type, 1), self.expr(high.type, 1)
            both = [[x * y for x, y in zip(*xs)] for xs in zip(a.values, b.values)]
            save(high, [[values.fit(elem, x >> 32) for x in xs] for xs in both])
            save(low, [[values.fit(elem, x) for x in xs] for xs in both])
            return f"{elem[0]}mulExtended({a.code}, {b.code}, {high.code}, {low.code});"

        def carry():
            v = self.any_variable(lambda t: t.elem == "uint")
            out = self.any_variable(lambda t: t == v.type, but=v)
            a, b = self.expr(v.type, 1), self.expr(v.type, 1)
            name, f, over = rng.choice([("uaddCarry", lambda x, y: x + y, lambda x, y: x + y >> 32),
                                        ("usubBorrow", lambda x, y: x - y, lambda x, y: x < y)])
            pairs = [list(zip(*xs)) for xs in zip(a.values, b.values)]
            save(v, [[values.fit("uint", f(x, y)) for x, y in xs] for xs in pairs])
            save(out, [[int(over(x, y)) for x, y in xs] for xs in pairs])
            return f"{v.code} = {name}({a.code}, {b.code}, {out.code});"

        return self.choose([(3, modf), (3, frexp), (3, reference_to_swizzle), (3 * (not self.hlsl), multiply_extended),
                            (3 * (not self.hlsl), carry)])

    def own_functions(self, mask):
        """Between the syntax headers: calls of grow and split (HELPERS), and float s = v."""
        rng, values = self.rng, self.values

        def component(but=None):
            v = self.any_variable(lambda t: t.elem == "float" and t.kind != "m", but=but)
            i = rng.randrange(v.type.rows)
            return v, i, v.code if v.type.kind == "s" else v.code + "." + "xyzw"[i]

        def grow():
            (v, i, code), k = component(), self.expr(scalar("float"), 1)
            self.store(v, [i], [[values.fit("float", values.fit("float", x[i] * y) + 1.0)] for x, (y,) in zip(v.values, k.values)], mask)
            return f"grow({code}, {k.code});"

        def split():
            v = self.any_variable(lambda t: t == vector("float", 3))
            (s, i, code), a = component(v), self.expr(v.type, 1)
            dot = [values.product("float", x, 1, 3, y, 1) for x, y in zip(v.values, a.values)]
            self.store(v, range(3), self.each("", "float", lambda x, y: x - y, v, a).values, mask)
            self.store(s, [i], dot, mask)
            return f"split({v.code}, {code}, {a.code});"

        def first_component():
            v, a = self.any_variable(lambda t: t == scalar("float")), self.expr(vector("float", rng.choice((2, 3, 4))), 1)
            self.store(v, [0], pick(a.values, [0]), mask)
            return f"{{ {self.name(a.type)} q = {a.code}; float x = q; {v.code} = x; }}"

        return self.choose([(3, grow), (3, split), (3 * self.hlsl, first_component)])

    def aggregate(self):
        """An array or a struct, made of the parameters. Its elements are variables like the others."""
        rng, given = self.rng, [v for v in self.variables if v.code != "w"]

        def variables(name, members):
            return [Variable(name + code, v.type, [list(x) for x in v.values]) for code, v in members]

        def array():
            v, n = rng.choice(given), rng.randint(2, 3)
            same = [rng.choice([x for x in given if x.type == v.type]) for _ in range(n)]
            self.variables += variables("a", [(f"[{i}]", x) for i, x in enumerate(same)])
            return [f"{self.name(v.type)} a[{n}] = {{ {', '.join(x.code for x in same)} }};"]

        def struct():
            some = rng.sample(given, rng.randint(2, 3))
            members = [(f".{name}", v) for name, v in zip("pqt", some)]
            fields = " ".join(f"{self.name(v.type)} {code[1:]};" for code, v in members)
            made = f"{{ {', '.join(v.code for v in some)} }}" if self.hlsl else f"S({', '.join(v.code for v in some)})"
            lines = [f"struct S {{ {fields} }};", f"S s = {made};"]
            self.variables += variables("s", members)
            if self.chance(0.5):  # one in an array in another
                lines += [f"struct T {{ {self.name(some[0].type)} e; S n[2]; }};", "T u;", f"u.e = {some[0].code};", "u.n[1] = s;", "u.n[0] = u.n[1];"]
                self.variables += variables("u", [(".e", some[0]), *[(f".n[{i}]{code}", v) for i in range(2) for code, v in members]])
            return lines

        return self.choose([(1, array), (2, struct)])

    # -- a function
    def function(self, cid):
        params = [self.any_type() for _ in range(self.rng.randint(3, 6))]
        self.variables = [Variable(f"v{i}", t, [[self.value(t.elem, True) for _ in range(size(t))] for _ in range(SETS)])
                          for i, t in enumerate(params)]
        arguments = [v.values for v in self.variables]
        lines = []
        if self.chance(0.4):
            self.variables.append(Variable("w", params[0], arguments[0]))
            lines.append(f"{self.name(params[0])} w = v0;")
        if self.chance(0.4):
            lines += self.aggregate()
        for _ in range(self.rng.randint(2, 6)):
            lines.append(self.attempt(lambda: self.statement([True] * SETS)))
        results = list(self.variables)
        last = self.attempt(lambda: self.expr(self.any_type(), 3))
        if last:
            lines.append(f"{self.name(last.type)} z = {last.code};")
            results.append(Variable("z", last.type, last.values))
        return Function(cid, [(self.name(t), t) for t in params], arguments, [ln for ln in lines if ln],
                        [(v.code, v.type, v.values) for v in results])


Function = collections.namedtuple("Function", "cid params arguments body results")


# ---- the C++ side --------------------------------------------------------------
HELPERS = """void grow(inout float s, in float k) { s = s * k + 1.0; }
void split(inout VEC3 p, out float s, VEC3 q) { s = dot(p, q); p -= q; }
"""
PRELUDE = """#define SHADER_MATH_MATRIX_SWIZZLE3
#include <shader_math/shader_math.hpp>
#include <cmath>
#include <cstdio>
#include <limits>
constexpr double INF_ = std::numeric_limits<double>::infinity(), NAN_ = std::numeric_limits<double>::quiet_NaN();
// Compilers change the sign of a zero when they optimize: clang makes fminnm of `a < 0.0f ? a : 0.0f` on ARM, and
// its SLP vectorizer does so in sums of the scalar backend; gcc makes a fused x * x - x of -(x - x * x)
#if defined(__OPTIMIZE__) && (defined(__clang__) || defined(__FP_FAST_FMAF))
constexpr bool compare_zeros = false;
#else
constexpr bool compare_zeros = SPECIAL;
#endif
using number = double;  // which `double` is not between the syntax headers
static int bad = 0;
static void check(int id, int set, const double* value, const double* ref, int n) {
    for (int i = 0; i < n; ++i) {
        const double v = value[i], r = ref[i];
        if ((v == r && (!compare_zeros || std::signbit(v) == std::signbit(r))) || (v != v && r != r)) continue;
        ++bad;
        std::printf("BAD %d %d %d %.17g %.17g\\n", id, set, i, v, r);
        return;
    }
}
"""


def number(x):
    if x != x:
        return "NAN_"
    return ("-" * (x < 0) + "INF_") if abs(x) == INF else repr(float(x))


def result_elements(lang, results):
    """How to read each element that is compared."""
    for name, (_, kind, rows, cols), _ in results:
        for r, c in itertools.product(range(rows), range(cols)):
            index = {"s": "", "v": f"[{r}]", "m": f"[{r}][{c}]" if lang == "hlsl" else f"[{c}][{r}]"}[kind]
            yield name + index


def words(f, i):
    """The numbers to compare for a set of arguments: a 64-bit integer as its two halves."""
    for _, t, values in f.results:
        for x in values[i]:
            yield from [x & 0xFFFFFFFF, (x >> 32) & 0xFFFFFFFF] if INTS.get(t.elem) == 64 else [x]


def stores(lang, f):
    for name, t, _ in f.results:
        for e in result_elements(lang, [(name, t, None)]):
            yield from ([f"double(uint(uint64_t({e}) & 0xFFFFFFFFu))", f"double(uint(uint64_t({e}) >> 32))"]
                        if INTS.get(t.elem) == 64 else [f"double({e})"])


def arguments_of(lang, f, word):
    """The arguments of a call; word(k) is the k-th number, a matrix by rows."""
    out, at = [], 0
    for name, t in f.params:
        order = range(size(t))
        if lang == "glsl" and t.kind == "m":
            order = [r * t.cols + c for c in range(t.cols) for r in range(t.rows)]
        elem = "float16_t" if t.elem == "half" and lang == "glsl" else t.elem
        out.append(f"{name}({', '.join(f'{elem}({word(at + k)})' for k in order)})")
        at += size(t)
    return ", ".join(out)


def cpp_source(args, part, index):
    """The functions of a file. Their first lines and their closing braces are what run.blame looks for."""
    lang = args.lang
    out = [PRELUDE.replace("SPECIAL", "true" if args.special else "false")]
    if args.syntax:
        out.append("#include <shader_math/syntax.hpp>")
    vec3 = "float3" if lang == "hlsl" else "vec3"
    out += ["namespace shader {", f"using namespace shader_math::{lang};", f"using shader_math::{lang}::round;",
            *["using shader_math::glsl::float16_t;  // arm_neon.h has one"] * (lang == "glsl" and not args.no_half),
            f"[[maybe_unused]] static void twist({vec3}& p, float s) {{ p *= s; p.x += p.z; p.xy = p.yx; }}"]
    if args.syntax:
        out += [f"#include <shader_math/{lang}_syntax_begin.hpp>", HELPERS.replace("void", "static void").replace("VEC3", vec3)]
    for k, f in enumerate(part):
        inputs = [sum((v[i] for v in f.arguments), []) for i in range(SETS)]
        refs = [list(words(f, i)) for i in range(SETS)]
        n_in, n_out = len(inputs[0]), len(refs[0])
        params = ", ".join(f"{name} v{i}" for i, (name, _) in enumerate(f.params))
        out += [f"static void case_{k}({params}, number* o)", "{", *(swap_loops(f.body) if run.conformance.is_msvc(args.cxx) else [f"    {ln}" for ln in f.body]),
                *[f"    *o++ = {e};" for e in stores(lang, f)], "}",
                f"static const number in_{k}[] = {{{', '.join(number(x) for v in inputs for x in v)}}};",
                f"static const number ref_{k}[] = {{{', '.join(number(x) for v in refs for x in v)}}};",
                f"static void (*volatile call_{k})({', '.join(name for name, _ in f.params)}, number*) = case_{k};",
                f"static void test_{k}() {{", f"    std::printf(\"RUN {f.cid}\\n\");", f"    number o[{n_out}];",
                f"    for (int s = 0; s < {SETS}; ++s) {{", f"        const volatile number* d = in_{k} + s * {n_in};",
                f"        call_{k}({arguments_of(lang, f, lambda i: f'd[{i}]')}, o);",
                f"        check({f.cid}, s, o, ref_{k} + s * {n_out}, {n_out});", "    }",
                f"    case_{k}({arguments_of(lang, f, lambda i: number(inputs[0][i]))}, o);",
                f"    check({f.cid}, {SETS}, o, ref_{k}, {n_out});", "}"]
    if args.syntax:
        out.append("#include <shader_math/syntax_end.hpp>")
    calls = "".join(f"    shader::test_{k}();\n" for k in range(len(part)))
    return "\n".join(out) + f"\n}}  // namespace shader\nint run_{index}()\n{{\n{calls}    return bad;\n}}\n"


def swap_loops(body):
    """MSVC (19.44 to 19.51) computes v[i] = v[1 - i] * v[i] for i < 2 from the old v with /O2, also of a plain
    array, when two elements fill a register. Its vectorizer does that."""
    lines = "\n".join(body).split("\n")
    # `loop` is a macro between the syntax headers, for [loop]
    before = '#pragma push_macro("loop")\n#undef loop\n#pragma loop(no_vector)\n'
    return [f'{before}{ln}\n#pragma pop_macro("loop")' if re.match(r"\s*for \(int i = 0; i < 2; ", ln) else ln for ln in lines]


def show(f):
    params = ", ".join(f"{name} v{i}" for i, (name, _) in enumerate(f.params))
    return f"function {f.cid}({params}) {{\n    " + "\n    ".join(f.body) + "\n}"


def compile_functions(args, todo, tmp):
    """The program, the functions that do not compile, and those that this compiler does not take."""
    parts, texts, rejected, unfit = run.chunks(todo, args.per_file), {}, [], []
    again = list(range(len(parts)))
    while again:
        for i in again:
            texts[i] = cpp_source(args, parts[i], i)
            run.write(f"{tmp}/f{i}.cpp", texts[i])
        results = list(zip(again, run.parallel(args.jobs, [run.compile_cmd(args, f"{tmp}/f{i}.cpp") for i in again], args.env)))
        again = []
        for i, (rc, out) in results:
            if rc == 0:
                continue
            bad = run.blame(f"f{i}.cpp", texts[i], out)
            if not bad:
                run.fail_on([(rc, out)], [f"f{i}.cpp"])
            for k, why in sorted(bad.items()):
                if run.conformance.is_msvc(args.cxx) and "C2124" in why:  # a literal / 0.0, which shaders may write
                    unfit.append(parts[i][k].cid)
                    continue
                print(f"does not compile: {why[:300]}\n{show(parts[i][k])}")
                rejected.append(parts[i][k].cid)
            parts[i] = [f for k, f in enumerate(parts[i]) if k not in bad]
            again.append(i)
    declared = "".join(f"int run_{i}();\n" for i in range(len(parts)))
    total = " + ".join(f"run_{i}()" for i in range(len(parts)))
    run.write(f"{tmp}/main.cpp", f"#include <cstdio>\n{declared}int main()\n{{\n"
                                  f"    std::setvbuf(stdout, nullptr, _IONBF, 0);\n    return ({total}) != 0;\n}}\n")
    run.fail_on([run.sh(run.compile_cmd(args, f"{tmp}/main.cpp"), args.env)], ["main.cpp"])
    srcs, exe = [f"{tmp}/main.cpp", *[f"{tmp}/f{i}.cpp" for i in range(len(parts))]], f"{tmp}/functions"
    exe += ".exe" * run.conformance.takes_cl_options(args.cxx)
    run.fail_on([run.sh(run.link_cmd(args, srcs, exe), args.env)], ["link"])
    return exe, rejected, unfit


def main():
    argv, extra = sys.argv[1:], []
    if "--" in argv:
        i = argv.index("--")
        argv, extra = argv[:i], argv[i + 1:]
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--lang", choices=["hlsl", "glsl"], required=True)
    ap.add_argument("--cxx", required=True)
    ap.add_argument("--opt", default="-O1")
    ap.add_argument("--seed", default="1")
    ap.add_argument("--count", type=int, default=200)
    ap.add_argument("--special", action="store_true", help="infinities, NaN and -0 among the values")
    ap.add_argument("--syntax", action="store_true", help="write the functions between the syntax headers")
    ap.add_argument("--show", type=int, default=5, help="failing functions shown")
    ap.add_argument("--per-file", type=int, default=25, help="functions in a C++ file")
    ap.add_argument("--jobs", type=int, default=os.cpu_count())
    args = ap.parse_args(argv)
    args.extra = [*extra, *run.operator_name_flags(args)]
    run.set_compiler(args)

    seed = f"{args.lang} {args.seed} {args.special} {args.syntax}"
    made = [Maker(args.lang, f"{seed} {k}", args.special, args.syntax).function(k) for k in range(args.count)]
    todo = made
    if args.no_half:
        todo = [f for f in todo if not run.HALF_NAME.search(show(f))]
    if run.conformance.is_msvc(args.cxx):  # these are operators there
        todo = [f for f in todo if not re.search(r"\b(and|or|not)\(", show(f))]
    with tempfile.TemporaryDirectory() as tmp:
        exe, rejected, unfit = compile_functions(args, todo, tmp)
        rc, out = run.sh([exe])
    by_id = {f.cid: f for f in made}
    bad = {}
    for ln in out.splitlines():
        if ln.startswith("BAD "):
            cid, s, i, value, ref = ln.split()[1:]
            bad.setdefault(int(cid), (int(s), int(i), value, ref))
    crashed = rc not in (0, 1) or rc == 1 and not bad
    if crashed:
        last = [ln for ln in out.splitlines() if ln.startswith("RUN ")][-1:]
        rest = [ln for ln in out.splitlines() if not ln.startswith(("RUN ", "BAD "))]
        print("\n".join([f"the program ends with {rc} in", *[show(by_id[int(ln.split()[1])]) for ln in last], *rest[:40]]))
    for cid, (s, i, value, ref) in list(bad.items())[:args.show]:
        f = by_id[cid]
        given = "; ".join(f"v{k} = {', '.join(number(x) for x in v[s % SETS])}" for k, v in enumerate(f.arguments))
        what = list(stores(args.lang, f))[i]
        print(f"FAIL {show(f)}\n    {what} is {value}, not {ref}, with {'literals ' * (s == SETS)}{given}")
    if crashed:
        return 1
    todo = [f for f in todo if f.cid not in unfit]
    good = len(todo) - len(bad) - len(rejected)
    print(f"{args.lang}{' special' * args.special}{' syntax' * args.syntax}, seed {args.seed}: {good}/{len(todo)} random functions match")
    return 1 if bad or rejected else 0


if __name__ == "__main__":
    sys.exit(main())
