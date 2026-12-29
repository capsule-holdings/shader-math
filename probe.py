import glob, os, re, subprocess, sys, tempfile, types
sys.path[:0] = ["tests/values"]
import run
inc = ["-I" + d.replace(chr(92), "/") for d in glob.glob(os.getcwd() + "/build/_deps/boost_*-src/include")]
cl = sorted(glob.glob("C:/Program Files*/Microsoft Visual Studio/*/*/VC/Tools/MSVC/*/bin/Hostx64/x64/cl.exe"))[-1]
a = types.SimpleNamespace(cxx=cl, opt="-O2", extra=inc, env=None, lang="hlsl", syntax=False, jobs=2); run.set_compiler(a)
env = a.env or os.environ
print("== ", cl, flush=True)
import concurrent.futures as cf

SRC = r"""
#include <shader_math/hlsl.hpp>
#include <cstdio>
#include <cstring>
using namespace shader_math::hlsl;
namespace sm = shader_math::detail;
#define NI __declspec(noinline)
#define T(n, e) if (!(e)) std::printf("bad %s; ", n)
typedef unsigned long long u64;
static __forceinline __m128i S(u64 b, int s) { return _mm_setr_epi32((int)(unsigned)(b >> s), (int)(unsigned)(b >> s), 0, 0); }
static __forceinline __m128i U(unsigned x) { return _mm_setr_epi32((int)x, (int)x, 0, 0); }
static __forceinline unsigned L(__m128i v) { return (unsigned)_mm_cvtsi128_si32(v); }
static __forceinline u64 B(double d) { u64 b; std::memcpy(&b, &d, 8); return b; }
static __forceinline double D(unsigned l, unsigned h) { u64 b = l | ((u64)h << 32); double d; std::memcpy(&d, &b, 8); return d; }
NI void pure_shift(unsigned* o, double* r) { u64 b = B(-2.5); __m128i l = S(b, 0), h = S(b, 32); o[0] = L(l); o[1] = L(h); *r = D(o[0], o[1]); }
NI void pure_const(unsigned* o, double* r) { __m128i l = U(0), h = U(0xC0040000u); o[0] = L(l); o[1] = L(h); *r = D(o[0], o[1]); }
NI void pure_const2(double* r) { __m128i l = U(0), h = U(0xC0040000u); *r = D(L(l), L(h)); }
NI void pure_vec(double* r) { __m128i l = U(0), h = U(0xC0040000u); unsigned a[4], b[4]; _mm_storeu_si128((__m128i*)a, l); _mm_storeu_si128((__m128i*)b, h); r[0] = D(a[0], b[0]); r[1] = D(a[1], b[1]); }
NI void lib_uint(double* r) { uint2 l(0u, 0u), h(0xC0040000u, 0xC0040000u); double2 d = asdouble(l, h); r[0] = d.x; r[1] = d.y; }
NI void lib_uint3(double* r) { uint3 l(0u, 1u, 2u), h(0xC0040000u, 0x3FF00000u, 0x40000000u); double3 d = asdouble(l, h); r[0] = d.x; r[1] = d.y; r[2] = d.z; }
NI void lib_uvec(uint* o) { uint2 l(0u, 0u), h(5u, 5u); uint2 a = l + h * 2u, b = h - l; o[0] = a.x; o[1] = a.y; o[2] = b.x; o[3] = b.y; }
NI void lib_scalar(uint* o, double* r) { uint lo, hi; asuint(-2.5, lo, hi); o[0] = lo; o[1] = hi; *r = asdouble(lo, hi); }
NI void lib_scalar2(double* r) { uint lo = 0, hi = 0; asuint(-2.5, lo, hi); *r = asdouble(lo, hi); }
int main() {
    unsigned o[4]; double r[3]; uint q[4];
    pure_shift(o, r); T("pure_shift", o[0] == 0 && o[1] == 0xC0040000u && r[0] == -2.5);
    pure_const(o, r); T("pure_const", o[0] == 0 && o[1] == 0xC0040000u && r[0] == -2.5);
    pure_const2(r); T("pure_const2", r[0] == -2.5);
    pure_vec(r); T("pure_vec", r[0] == -2.5 && r[1] == -2.5);
    lib_uint(r); T("lib_uint", r[0] == -2.5 && r[1] == -2.5);
    lib_uint3(r); T("lib_uint3", r[0] == D(0, 0xC0040000u) && r[1] == D(1, 0x3FF00000u) && r[2] == D(2, 0x40000000u));
    lib_uvec(q); T("lib_uvec", q[0] == 10 && q[1] == 10 && q[2] == 5 && q[3] == 5);
    lib_scalar(q, r); T("lib_scalar", q[0] == 0 && q[1] == 0xC0040000u && r[0] == -2.5);
    lib_scalar2(r); T("lib_scalar2", r[0] == -2.5);
    std::printf("done\n");
}
"""
open("m.cpp", "w").write(SRC)
F = ["/nologo", "/std:c++20", "/EHsc", "/permissive-", "/Zc:__cplusplus", "/utf-8", "-Iinclude", *inc]
for v in ([], ["/DSM_ARR"], ["/DSM_V3"], ["/DSM_V5"], ["/DSM_V5", "/DSM_ARR"]):
    for opt in (["/O2"], ["/O2", "/arch:AVX2"], ["/O1"], ["/O2", "/Ob1"], ["/O2", "/Ob3"], ["/Od"]):
        p = subprocess.run([cl, *F, *opt, *v, "m.cpp", "/Fem.exe"], capture_output=True, text=True, env=env)
        print("==", v, opt, subprocess.run(["m.exe"], capture_output=True, text=True).stdout.strip() if p.returncode == 0 else p.stdout[-600:], flush=True)
subprocess.run([cl, *F, "/O2", "/c", "/FA", "/Fam.asm", "m.cpp"], env=env)
t = open("m.asm", errors="replace").read()
for m in re.finditer(r"^(\?(?:pure|lib)_\S*)\s+PROC.*?^\1\s+ENDP", t, re.M | re.S): print("ASM", m.group(0)[:3000], "\nASMEND", flush=True)
