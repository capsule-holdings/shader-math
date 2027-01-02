#!/usr/bin/env python3
"""Compare whole shader functions with the real compilers' output.

functions.hlsl and functions.glsl hold small groups of declarations, written as
in a shader: structs, arrays, out parameters, overloads, templates, methods,
macros, loops. The same text is compiled by DXC or glslang and run on Vulkan
(lavapipe), and by a C++ compiler between the opt-in headers for shader syntax.
Every function whose parameters can be filled from numbers is called on the
same arguments, and its result and out parameters are compared.

  function_cases.py --lang hlsl|glsl --runner <vk_batch_runner> [--dxc DXC | --glslang GLSLANG]
         [--cxx CXX] [--save-ref FILE] [-- extra C++ flags]
      run both sides and compare; --save-ref writes the reference values
  function_cases.py --lang ... --stored-refs --cxx CXX [--opt=-O2] [-- extra C++ flags]
      compare with the values in function_refs/, which needs no shader compiler

Exit codes: 0 = match, 1 = mismatch or error, 77 = the device lacks a type.
"""

import argparse
import collections
import hashlib
import math
import os
import random
import re
import struct
import sys
import tempfile

sys.dont_write_bytecode = True
import run  # noqa: E402

REFS = os.path.join(run.HERE, "function_refs")
SETS = 12  # of arguments
# relative above 1, absolute below: lavapipe's sin, exp and pow are off by a few 1e-6
TOLERANCE = {"f": 2e-5, "h": 6e-3, "d": 1e-13}
TYPE = r"(?:vector|matrix)\s*<[^>]*>|\w+"

# name, text; calls: a Call for each function. Call: the statements, and (kind, name) of each number stored
Group = collections.namedtuple("Group", "name text calls")
Call = collections.namedtuple("Call", "title code results")


# ---- reading the functions ---------------------------------------------------
# groups whose order of evaluation C++ leaves open: i++ + a[i]
UNSEQUENCED = {"order_assign_order"}


def constructs_struct(g):
    """S(a, b) or (S)0 of a struct of the group: C++20, which clang has since 16"""
    names = "|".join(re.findall(r"\bstruct\s+(\w+)", g.text))
    return bool(names) and re.search(rf"(?<!struct )\b(?:{names})\s*\(|\(\s*(?:{names})\s*\)", g.text)


def split(text, sep):
    """text at every sep outside of brackets"""
    parts, depth = [""], 0
    for ch in text:
        depth += (ch in "<([{") - (ch in ">)]}")
        if ch == sep and depth == 0:
            parts.append("")
        else:
            parts[-1] += ch
    return [p for p in parts if p.strip()]


def declared(lang, text, structs):
    """[(type, name, array sizes)] of `T a, b[2]`, or None with a type that is neither numeric nor in structs"""
    m = re.match(rf"\s*(?:(?:in|out|inout|const|highp|mediump|lowp)\s+)*({TYPE})((?:\[\d+\])*)\s+(.*)$", text, re.S)
    if not m or not (m[1] in structs or run.parse_type(lang, m[1])):
        return None
    out = []
    for d in split(m[3], ","):
        n = re.fullmatch(r"\s*(\w+)\s*((?:\[\d+\])*)\s*", d)
        if not n:
            return None
        out.append((m[1], n[1], [int(x) for x in re.findall(r"\d+", m[2] + n[2])]))
    return out


def blocks(text):
    """(what comes before, inside) of the outermost braces"""
    head, depth, start = "", 0, 0
    for i, ch in enumerate(text):
        if ch == "{":
            depth += 1
            if depth == 1:
                start = i + 1
        elif ch == "}":
            depth -= 1
            if depth == 0:
                yield head.strip(), text[start:i]
                head = ""
        elif depth == 0:
            head = "" if ch == ";" else head + ch


def numbers(lang, name, path, dims, structs):
    """(Type, expression) of every scalar, vector and matrix in a variable"""
    if dims:
        for i in range(dims[0]):
            yield from numbers(lang, name, f"{path}[{i}]", dims[1:], structs)
    elif name in structs:
        for t, member, d in structs[name]:
            yield from numbers(lang, t, f"{path}.{member}", d, structs)
    else:
        yield run.parse_type(lang, name), path


def load(lang, t, arg, indexes):
    text = run.load_expr(lang, t, arg % run.ARGS)
    if indexes and t.kind in "iu":  # so that it stays inside of the arrays
        text = re.sub(r"(I_[iu]\(\d+, \d+\))", rf"(\1 & {'1' if t.kind == 'i' else '1u'})", text)
    return text


def calls_of(lang, text):
    plain = "\n".join(ln for ln in text.split("\n") if not ln.startswith("#"))
    indexes = re.search(r"\w\[[^\]]*[a-z]", plain)
    structs, calls = {}, []
    for head, body in blocks(plain):
        m = re.fullmatch(r"struct\s+(\w+)", head)
        if m:
            members = [declared(lang, d, structs) for d in split(body, ";")]
            if all(members):
                structs[m[1]] = [x for d in members for x in d]
            continue
        m = re.fullmatch(rf"(?:static\s+|inline\s+)*({TYPE})\s+(\w+)\s*\((.*)\)", head, re.S)
        if not m or not (m[1] == "void" or m[1] in structs or run.parse_type(lang, m[1])):
            continue
        params = [p.split("=")[0] for p in split(m[3], ",")]
        decls = [declared(lang, p, structs) for p in params]
        if not all(decls):
            continue
        code, results, arg = [], [], 0
        for i, (p, [(t, _, dims)]) in enumerate(zip(params, decls)):
            code.append(f"{t} zz{i}{''.join(f'[{d}]' for d in dims)};")
            for nt, path in numbers(lang, t, f"zz{i}", dims, structs):
                code.append(f"{path} = {load(lang, nt, arg, indexes)};")
                arg += 1
                if re.match(r"\s*(in)?out\b", p):
                    results.append((nt, path))
        call = f"{m[2]}({', '.join(f'zz{i}' for i in range(len(params)))});"
        if m[1] != "void":
            call = f"{m[1]} result = {call}"
            results = [*numbers(lang, m[1], "result", [], structs), *results]
        if results:
            code += [call, *(run.store_stmts(t, path) for t, path in results)]
            calls.append(Call(f"{m[1]} {m[2]}({m[3]})", " ".join(code),
                              [(t.kind, path) for t, path in results for _ in range(run.elements(t))]))
    return calls


def read_groups(lang):
    with open(os.path.join(run.HERE, f"functions.{lang}")) as f:
        parts = re.split(r"^//@ (\w+)\n", f.read(), flags=re.M)
    groups = [Group(name, text.strip() + "\n", calls_of(lang, text)) for name, text in zip(parts[1::2], parts[2::2])]
    idle = [g.name for g in groups if not g.calls]
    if idle or len({g.name for g in groups}) != len(groups):
        raise SystemExit(f"groups without a function to call, or with the name of another: {idle}")
    return groups


def words_of(g):
    return sum(run.WORDS.get(k, 1) for c in g.calls for k, _ in c.results)


# ---- the two sides -----------------------------------------------------------
def inputs():
    """The layout of run.make_inputs. No edge values: run.py has them, one operation at a time."""
    words = []
    for s in range(SETS):
        for kind in run.KINDS:
            rng = random.Random(f"{s}/{kind}")
            for _ in range(run.ARGS * run.COMPS):
                if kind == "b":
                    v = rng.random() < 0.5
                elif kind in run.FMAX:
                    v = [rng.uniform(0.02, 0.98), rng.uniform(-3, 3), rng.uniform(0.1, 6), float(rng.randint(1, 5))][s % 4]
                else:
                    v = rng.randint(0, 15)
                words += run.to_words(kind, v)
    return words


def functions(g):
    return "".join(f"void call_{k}() {{ {c.code} }}\n" for k, c in enumerate(g.calls))


def shader_source(lang, g):
    # the names of run.py's head are ones that shaders use as well
    head = run.HLSL_HEAD if lang == "hlsl" else run.GLSL_HEAD
    head = re.sub(r"\b(A2?|In|Out|S|cur)\b", r"zz_\1", head)
    text = re.sub(r"^.*SHADER_MATH_INOUT_TYPE.*\n", "", g.text, flags=re.M)  # shader-math's own
    main = "[numthreads(1, 1, 1)] void main(uint3 zz_g : SV_GroupID)" if lang == "hlsl" else "void main()"
    group = "zz_g.x" if lang == "hlsl" else "gl_WorkGroupID.x"
    return (f"{head}{text}{functions(g)}{main}\n{{\n    zz_S = {group};\n    zz_cur = zz_S * {words_of(g)};\n"
            + "".join(f"    call_{k}();\n" for k in range(len(g.calls))) + "}\n")


def run_reference(args, groups, tmp):
    """{name of the group: words of all sets}"""
    for g in groups:
        run.write(f"{tmp}/{g.name}.{'hlsl' if args.lang == 'hlsl' else 'comp'}", shader_source(args.lang, g))
    res = run.parallel(args.jobs, [run.shader_cmd(args, f"{tmp}/{g.name}.{'hlsl' if args.lang == 'hlsl' else 'comp'}",
                                                  f"{tmp}/{g.name}.spv") for g in groups])
    run.fail_on(res, [g.name for g in groups])
    parts = run.chunks(groups, 16)
    res = run.parallel(args.jobs, [[args.runner, f"{tmp}/input.bin", str(max(map(words_of, part)) * SETS), str(SETS),
                                    *(f"{tmp}/{g.name}.{e}" for g in part for e in ("spv", "out"))] for part in parts])
    if any(rc == 77 for rc, _ in res):
        print(res[0][1].strip())
        raise SystemExit(77)
    run.fail_on(res, [f"runner {part[0].name} ..." for part in parts])
    ref = {}
    for g in groups:
        with open(f"{tmp}/{g.name}.out", "rb") as f:
            ref[g.name] = struct.unpack(f"<{words_of(g) * SETS}I", f.read(words_of(g) * SETS * 4))
    return ref


def cpp_source(lang, part, index):
    text = ""
    for g in part:
        macros = sorted(set(re.findall(r"^\s*#\s*define\s+(\w+)", g.text, re.M)))
        text += "".join(f'#pragma push_macro("{m}")\n#undef {m}\n' for m in macros)
        text += f"namespace group_{g.name} {{\n{g.text}{functions(g)}}}\n"
        text += "".join(f'#pragma pop_macro("{m}")\n' for m in macros)
    # the name first, for a program that ends in one of them
    calls = "".join(f'    std::puts("{g.name}");\n    std::fflush(stdout);\n'
                    + "".join(f"    group_{g.name}::call_{i}();\n" for i in range(len(g.calls))) for g in part)
    return (f'#include "cpp_side.hpp"\n#include <cstdio>\n#include <shader_math/syntax.hpp>\nusing namespace shader_math::{lang};\n'
            f"#include <shader_math/{lang}_syntax_begin.hpp>\n{text}#include <shader_math/syntax_end.hpp>\n"
            f"void run_chunk_{index}()\n{{\n{calls}}}\n")


def cpp_main(parts, total):
    names = [f"run_chunk_{i}();" for i in range(len(parts))]
    return (f'#include "cpp_side.hpp"\n#include <cstdio>\n#include <vector>\nconst std::uint32_t* in_words;\nstd::uint32_t* cur;\n'
            f"{''.join(f'void {n}' for n in names)}\nint main(int argc, char** argv)\n{{\n    if (argc != 3) return 1;\n"
            f"    std::vector<std::uint32_t> in({SETS * run.STRIDE}), out({SETS * total});\n"
            f'    std::FILE* f = std::fopen(argv[1], "rb");\n'
            f"    if (!f || std::fread(in.data(), 4, in.size(), f) != in.size()) return 1;\n    std::fclose(f);\n"
            f"    for (std::size_t s = 0; s < {SETS}; ++s) {{\n        in_words = in.data() + s * {run.STRIDE};\n"
            f"        cur = out.data() + s * {total};\n        {' '.join(names)}\n"
            f"        if (cur != out.data() + (s + 1) * {total}) return 2;\n    }}\n"
            f'    f = std::fopen(argv[2], "wb");\n'
            f"    if (!f || std::fwrite(out.data(), 4, out.size(), f) != out.size()) return 1;\n    return std::fclose(f);\n}}\n")


def compile_parts(args, parts, tmp, prefix):
    for i, part in enumerate(parts):
        run.write(f"{tmp}/{prefix}{i}.cpp", cpp_source(args.lang, part, i))
    return run.parallel(args.jobs, [run.compile_cmd(args, f"{tmp}/{prefix}{i}.cpp") for i in range(len(parts))], args.env)


def run_cpp(args, groups, tmp):
    """{name of the group: words of all sets}, without the groups that do not compile"""
    parts, rejected = run.chunks(groups, 25), set()
    failed = [i for i, (rc, _) in enumerate(compile_parts(args, parts, tmp, "c")) if rc]
    if failed:
        alone = [g for i in failed for g in parts[i]]
        for g, (rc, out) in zip(alone, compile_parts(args, [[g] for g in alone], tmp, "one")):
            if rc:
                rejected.add(g.name)
                why = [ln for ln in out.splitlines() if "error" in ln][:2] or out.splitlines()[:3]
                print(f"does not compile: {g.name}\n    " + "\n    ".join(ln[:300] for ln in why))
        groups = [g for g in groups if g.name not in rejected]
        parts = run.chunks(groups, 25)
        run.fail_on(compile_parts(args, parts, tmp, "c"), [f"c{i}.cpp" for i in range(len(parts))])
    total = sum(map(words_of, groups))
    run.write(f"{tmp}/main.cpp", cpp_main(parts, total))
    run.fail_on([run.sh(run.compile_cmd(args, f"{tmp}/main.cpp"), args.env)], ["main.cpp"])
    exe = f"{tmp}/cpp" + ".exe" * run.conformance.takes_cl_options(args.cxx)
    srcs = [f"{tmp}/main.cpp", *(f"{tmp}/c{i}.cpp" for i in range(len(parts)))]
    run.fail_on([run.sh(run.link_cmd(args, srcs, exe), args.env)], ["link"])
    rc, said = run.sh([exe, f"{tmp}/input.bin", f"{tmp}/cpp.out"])
    if rc:
        raise SystemExit(f"the C++ program ends with {rc} in {(said.split() or ['its start'])[-1]}")
    with open(f"{tmp}/cpp.out", "rb") as f:
        words = struct.unpack(f"<{total * SETS}I", f.read())
    out, at = {}, 0
    for g in groups:
        n = words_of(g)
        out[g.name] = [w for s in range(SETS) for w in words[s * total + at:s * total + at + n]]
        at += n
    return out


# ---- comparing ---------------------------------------------------------------
def same(kind, r, v):
    if r == v or r != r and v != v:
        return True
    return kind in TOLERANCE and math.isfinite(r) and math.isfinite(v) and abs(r - v) <= TOLERANCE[kind] * max(1, abs(r), abs(v))


def compare(args, groups, ref, cpp):
    """The names of the groups that differ"""
    bad, count, wrong = set(), 0, 0
    for g in groups:
        if g.name not in cpp:
            continue
        at = 0
        for c in g.calls:
            count += 1
            size = sum(run.WORDS.get(k, 1) for k, _ in c.results)
            first = None
            for s in range(SETS):
                w = s * words_of(g) + at
                for kind, path in c.results:
                    n = run.WORDS.get(kind, 1)
                    r, v = (run.from_words(kind, [*side[g.name][w:w + n], 0][:2]) for side in (ref, cpp))
                    w += n
                    if first is None and not same(kind, r, v):
                        first = f"{path} is {v!r}, not {r!r}, with the arguments {s}"
            at += size
            if first:
                wrong += 1
                bad.add(g.name)
                print(f"FAIL {g.name}: {c.title}\n    {first}")
    print(f"{args.lang}: {count - wrong}/{count} functions match, of {len(groups)} groups")
    return bad


def digest(g):
    text = f"{g.text}{[c.code for c in g.calls]}{inputs_digest()}"
    return hashlib.sha256(text.encode()).hexdigest()[:8]


def inputs_digest(cache=[]):
    if not cache:
        words = inputs()
        cache.append(hashlib.sha256(struct.pack(f"<{len(words)}I", *words)).hexdigest())
    return cache[0]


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
    ap.add_argument("--save-ref", help="write the reference values to this file")
    ap.add_argument("--ref", help="read the reference values from this file")
    ap.add_argument("--stored-refs", action="store_true", help="read them from function_refs/")
    ap.add_argument("--jobs", type=int, default=os.cpu_count())
    args = ap.parse_args(argv)
    if args.stored_refs:
        args.ref = f"{REFS}/{args.lang}.txt.xz"
    if bool(args.runner) == bool(args.ref):
        ap.error("one of --runner, --ref and --stored-refs is needed")
    if not args.cxx and not args.save_ref:
        ap.error("--cxx is needed")
    args.dxil = False
    args.extra = [*extra, "-DSHADER_MATH_NESTED_SWIZZLE", "-DSHADER_MATH_MATRIX_SWIZZLE", *run.operator_name_flags(args)]
    if args.cxx and not run.conformance.takes_cl_options(args.cxx):
        # a fused a * b + c is another number, and frac(x * 43758.5453) shows it
        args.extra.append("-ffp-contract=off")
    run.set_compiler(args)

    groups = read_groups(args.lang)
    with tempfile.TemporaryDirectory() as tmp:
        words = inputs()
        with open(f"{tmp}/input.bin", "wb") as f:
            f.write(struct.pack(f"<{len(words)}I", *words))
        if args.runner:
            ref = run_reference(args, groups, tmp)
        else:
            with run.open_ref(args.ref, "r") as f:
                lines = {name: (made, w) for name, made, w in (ln.rstrip("\n").split("\t") for ln in f)}
            old = [g.name for g in groups if lines.get(g.name, ("",))[0] != digest(g)]
            if old:
                raise SystemExit(f"{args.ref} lacks {len(old)} groups as they are now, such as {old[0]}: "
                                 "it has to be made again (--save-ref)")
            ref = {g.name: [int(w, 16) for w in lines[g.name][1].split()] for g in groups}
        if args.save_ref:
            with run.open_ref(args.save_ref, "w") as f:
                f.writelines(f"{g.name}\t{digest(g)}\t{' '.join(f'{w:x}' for w in ref[g.name])}\n" for g in groups)
        if not args.cxx:
            return 0
        wanted = groups
        if args.no_half:
            wanted = [g for g in wanted if not run.HALF_NAME.search(g.text)]
        if run.conformance.is_msvc(args.cxx):  # these are operators there
            wanted = [g for g in wanted if not re.search(r"\b(and|or|not)\(", g.text) and g.name not in UNSEQUENCED]
        if args.no_struct_ctor:
            wanted = [g for g in wanted if not constructs_struct(g)]
        if len(wanted) < len(groups):
            print(f"not compared: {len(groups) - len(wanted)} groups with what this compiler does not have")
        cpp = run_cpp(args, wanted, tmp)
        bad = compare(args, wanted, ref, cpp)
    return 1 if bad or len(cpp) < len(wanted) else 0


if __name__ == "__main__":
    sys.exit(main())
