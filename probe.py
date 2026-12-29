import glob, os, re, subprocess, sys, tempfile, types
sys.path[:0] = ["tests/values"]
import run
inc = ["-I" + d.replace(chr(92), "/") for d in glob.glob(os.getcwd() + "/build/_deps/boost_*-src/include")]
cl = sorted(glob.glob("C:/Program Files*/Microsoft Visual Studio/*/*/VC/Tools/MSVC/*/bin/Hostx64/x64/cl.exe"))[-1]
a = types.SimpleNamespace(cxx=cl, opt="-O2", extra=inc, env=None, lang="hlsl", syntax=False, jobs=2); run.set_compiler(a)
env = a.env or os.environ
print("== ", cl, flush=True)
import concurrent.futures as cf
m = open("tests/main.cpp").read(); m = re.sub(r"^    test_(?!double\b)\w+\(\);\n", "", m, flags=re.M); open("tests/main_d.cpp", "w").write(m)
def one(j):
    arch, opt, v = j; f = [*arch, opt, *v]; n = re.sub(r"\W", "_", "".join(f)); os.makedirs("o/" + n)
    c = [cl, "/nologo", "/std:c++20", "/EHsc", "/permissive-", "/Zc:__cplusplus", "/bigobj", "/utf-8", "/DNDEBUG", *f, "-Iinclude", *inc]
    p = subprocess.run([*c, "tests/main_d.cpp", "tests/test_double.cpp", "/Foo/" + n + "/", "/Feo/" + n + "/t.exe"], capture_output=True, text=True, env=env)
    if p.returncode: return f"== unit {f} COMPILE\n" + "\n".join("  FAIL " + x[:250] for x in p.stdout.splitlines() if "error" in x)[:900]
    q = subprocess.run(["o/" + n + "/t.exe"], capture_output=True, text=True)
    r = "== unit %s %s" % (f, "ok" if q.returncode == 0 else "WRONG " + str(re.findall(r"cpp:(\d+)", q.stdout + q.stderr)))
    if opt in ("/O2", "/O1"):
        q = subprocess.run([sys.executable, "tests/values/run.py", "--lang", "hlsl", "--gpu-refs", "--only", "h_double", "--jobs", "1", "--show", "0", "--cxx", cl, "--opt=-" + opt[1:], "--", *inc, *arch, *v], capture_output=True, text=True)
        r += "  values " + ("ok" if q.returncode == 0 else "WRONG")
    return r
V = [["/DSM_ARR"], [], ["/DSM_V3"], ["/DSM_V3", "/DSM_ARR"], ["/DSM_V5"]]
with cf.ThreadPoolExecutor(2) as ex:
    for r in ex.map(one, [(x, o, v) for v in V for x in ([], ["/arch:AVX2"]) for o in ("/O2", "/O1")]): print(r, flush=True)
open("m.cpp", "w").write("""#include <shader_math/hlsl.hpp>
using namespace shader_math::hlsl;
void split(double d, uint* o) { uint lo, hi; asuint(d, lo, hi); o[0] = lo; o[1] = hi; }
void split_const(uint* o) { uint lo, hi; asuint(-2.5, lo, hi); o[0] = lo; o[1] = hi; }
""")
for v in ([], ["/DSM_ARR"]):
    subprocess.run([cl, "/nologo", "/std:c++20", "/EHsc", "/permissive-", "/Zc:__cplusplus", "/O2", *v, "-Iinclude", *inc, "/c", "/FA", "/Fam.asm", "m.cpp"], env=env)
    t = open("m.asm", errors="replace").read()
    for m in re.finditer(r"^(\?split\S*)\s+PROC.*?^\1\s+ENDP", t, re.M | re.S): print("ASM", v, m.group(0)[:3500], "\nASMEND", flush=True)
