import array, glob, os, re, subprocess, sys, tempfile
sys.path[:0] = ["tests/values"]
import run, random_cases as rc
P = "vec4 qf4, vec2 qf2, i16vec4 ps4"
B = ["vec2 r = clamp(uvec2(qf4.yx), ps4.wx, uvec2(qf2));", "uvec2 r = uvec2(ps4.wx);", "uvec2 r = max(uvec2(qf4.yx), ps4.wx);",
     "uvec2 r = clamp(uvec2(qf4.yx), uvec2(ps4.wx), uvec2(qf2));", "uvec2 r = min(uvec2(ps4.wx), uvec2(qf2));",
     "uvec2 a = uvec2(qf4.yx); uvec2 b = uvec2(ps4.wx); uvec2 c = uvec2(qf2); uvec2 d = max(a, b); uvec2 r = min(d, c);",
     "vec2 r = clamp(uvec2(qf4.yx), uvec2(qf4.zw), uvec2(qf2));", "uvec2 r = clamp(uvec2(qf4.yx), uvec2(4294967282u, 4294967278u), uvec2(qf2));",
     "vec2 r = min(max(uvec2(qf4.yx), uvec2(ivec2(-14, -18))), uvec2(qf2));", "vec2 r = vec2(min(uvec2(ps4.wx), uvec2(qf2)));",
     "ivec2 r = clamp(ivec2(qf4.yx), ivec2(ps4.wx), ivec2(qf2));"]
cl = sys.argv[1]; inc = sys.argv[2:]
env = run.conformance.msvc_env(cl) if run.conformance.is_msvc(cl) else None
import types
with tempfile.TemporaryDirectory() as tmp:
    inp = tmp + "/input.bin"; run.write_inputs(inp)
    for n, b in enumerate(B):
        c = rc.make_case("glsl", f"p{n}", P, b); res = {}
        for opt in ("-O1", "-O2"):
            a = types.SimpleNamespace(cxx=cl, opt=opt, extra=inc, env=env, lang="glsl", syntax=False, jobs=2)
            if not run.compile_cpp(a, [c], tmp): sys.exit("does not compile")
            res[opt] = run.run_cpp([c], tmp, inp)[c.cid]
            if env is not None:
                q = subprocess.run([cl, *run.cpp_flags(a), "/c", tmp + "/c0.cpp", "/FA", f"/Faasm{opt[2]}.asm", "/Fox.obj"], env=env, capture_output=True, text=True)
                if not os.path.exists(f"asm{opt[2]}.asm"): print(q.returncode, q.stdout[-800:], q.stderr[-800:])
        same = repr(res["-O1"]) == repr(res["-O2"])
        print("==", b, "same" if same else "DIFFERENT", flush=True)
        if not same or n == 1:
            for opt in ("-O1", "-O2"):
                if env is None: continue
                t = open(f"asm{opt[2]}.asm", errors="replace").read()
                m = re.search(r"(?ms)^\S*run_chunk_0\S*\s+PROC.*?ENDP", t)
                print("--", opt); print("\n".join(ln for ln in (m.group(0) if m else t[-6000:]).splitlines() if ln.strip()), flush=True)
