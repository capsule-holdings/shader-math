
import glob, os, re, subprocess, sys, tempfile, types
sys.path[:0] = ["tests/values"]
import run, random_cases as rc
inc = ["-I" + d.replace(chr(92), "/") for d in glob.glob(os.getcwd() + "/build/_deps/boost_*-src/include")]
if sys.argv[1] == "gcc":
    P = "f16vec3 ph3, f16vec4 ph4, f16vec3 qh3"
    B = [("glsl", P, "mat4 r = mat4(f16mat4((ph3).zxxy, (ph4 - ph4), (u16vec4(qh3.xyzy)).xyzz, (ph4 * ph4)));"),
         ("glsl", P, "f16mat4 r = f16mat4((ph3).zxxy, (ph4 - ph4), (u16vec4(qh3.xyzy)).xyzz, (ph4 * ph4));"),
         ("glsl", P, "f16mat2 r = f16mat2(ph3, 1.0);"), ("glsl", P, "mat2 r = mat2(f16mat2(ph3, 1.0));"),
         ("glsl", P, "mat4 r = mat4(f16mat4(ph3, ph3, ph3, ph3, ph4));"),
         ("glsl", P, "f16vec4 h = ph4; h[1] = ph3.x; h[2] = ph3.y; vec4 r = vec4(h);"),
         ("glsl", P, "f16vec4 h; h[0] = ph3.z; h[1] = ph3.x; h[2] = ph3.y; h[3] = ph4.x; vec4 r = vec4(h);")]
    F = [[], ["-fno-strict-aliasing"], ["-fno-tree-slp-vectorize"], ["-fno-tree-vectorize"], ["-fno-tree-pre"], ["-O2"], ["-O1"]]
    cl, base = "g++", ["-march=armv8.2-a+fp16", "-ffp-contract=off"]
    print(subprocess.run(["g++", "--version"], capture_output=True, text=True).stdout.splitlines()[0])
    with tempfile.TemporaryDirectory() as tmp:
        inp = tmp + "/input.bin"; run.write_inputs(inp)
        for n, (l, p, b) in enumerate(B):
            c = rc.make_case(l, f"p{n}", p, b); res = []
            for f in [["-O0"]] + F:
                a = types.SimpleNamespace(cxx=cl, opt="-O3", extra=base + inc + f, env=None, lang=l, syntax=False, jobs=2)
                run.compile_cpp(a, [c], tmp); res.append(repr(run.run_cpp([c], tmp, inp)[c.cid]))
            print("==", b); print("   ", *["ok" if r == res[0] else "WRONG:" + " ".join(f) for r, f in zip(res[1:], F)], sep=" | ", flush=True)
        c = rc.make_case("glsl", "p", P, B[0][2]); a = types.SimpleNamespace(cxx=cl, opt="-O3", extra=base + inc + ["-fsanitize=undefined", "-Wall", "-Wextra", "-Wstrict-aliasing=1", "-Wuninitialized", "-Wmaybe-uninitialized"], env=None, lang="glsl", syntax=False, jobs=2)
        run.compile_cpp(a, [c], tmp)
        rcode, out = run.sh(run.compile_cmd(a, tmp + "/c0.cpp")); print(out[:3000]); run.run_cpp([c], tmp, inp)
        a.extra = base + inc; run.write(tmp + "/c0.cpp", run.cpp_source("glsl", [c], 0))
        print(run.sh(["g++", *run.cpp_flags(a), "-S", "-o", "-", tmp + "/c0.cpp"])[1][:9000])
else:
    cl = sorted(glob.glob("C:/Program Files*/Microsoft Visual Studio/*/*/VC/Tools/MSVC/*/bin/Hostx64/x64/cl.exe"))
    print("== ", cl); cl = cl[-1]
    def go(only, *f, opt="-O2"):
        p = subprocess.run([sys.executable, "tests/values/run.py", "--lang", "hlsl", "--gpu-refs", "--only", only, "--show", "1", "--cxx", cl, "--opt=" + opt, "--", *inc, *f], capture_output=True, text=True)
        print("==", only, opt, f, "ok" if p.returncode == 0 else "WRONG", flush=True)
        if p.returncode: print("\n".join("  FAIL " + ln[:300] for ln in (p.stdout + p.stderr[-800:]).splitlines() if "values (" not in ln), flush=True)
    A = "/arch:AVX2"
    for f in ([A], [], ["/arch:AVX"], [A, "/DSM_MAP"], [A, "/DSM_V2"], [A, "/DSM_V3"], [A, "/Ob1"], [A, "/d2SSAOptimizer-"], [A, "/d2SLP-"], [A, "/Qvec-report:1"]):
        go("h_double_asdouble", *f)
    go("h_double", A); go("h_double", A, "/DSM_MAP"); go("h_double", A, "/DSM_V3")
    d3 = rc.make_case("hlsl", "p", "double3 da", "uint3 lo, hi; asuint(da, lo, hi); double3 r = asdouble(lo, hi);")
    a = types.SimpleNamespace(cxx=cl, opt="-O2", extra=inc + [A], env=None, lang="hlsl", syntax=False, jobs=2); run.set_compiler(a)
    with tempfile.TemporaryDirectory() as tmp:
        run.compile_cpp(a, [d3], tmp); c = run.compile_cmd(a, tmp + "/c0.cpp") + ["/FAs", "/Fa" + tmp + "/x.asm"]
        r = run.sh(c, a.env) if a.env else run.sh(c); t = open(tmp + "/x.asm", errors="replace").read()
        i = t.index("run_chunk_0"); print(r[0]); i = t.index("PROC", t.index("?run_chunk_0@@YAXXZ PROC")); print("ASM", t[i:i + 14000])
