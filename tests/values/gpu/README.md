# Values of a real GPU

What a GPU computed for the cases of `tests/values`, so that CI can compare with it without one.

| File | Route |
|---|---|
| `hlsl-dxil.txt.xz` | HLSL → DXC → DXIL → D3D12 |
| `hlsl-dxil-warp.txt.xz` | The same on WARP, D3D12's software device: the 64 cases that DXC compiles to DXIL only |
| `hlsl-spirv.txt.xz` | HLSL → DXC → SPIR-V → Vulkan |
| `glsl-spirv.txt.xz` | GLSL → glslang → SPIR-V → Vulkan |

Taken on 2026-12-28 on an NVIDIA Tesla T4 with the GRID driver 596.86 on Windows Server 2025, DXC v1.10.2611 and the
glslang of Ubuntu 24.04, by [this run](https://github.com/capsule-holdings/shader-math/actions/runs/52284061724).

The first line is a hash of the input values. Each other line is a case: its id, a hash of its text, and the words of its
results for every input set. A case whose text has changed, or that is new, is not compared until the values are taken
again; the run says how many there are. A change of the inputs makes the files useless, which is an error. One GLSL case is
missing, `g_gen_frexp_half` (`frexp` of an `f16vec3` with an `i16vec3` exponent): NVIDIA's Vulkan driver crashes on its
shader. The workflow's `run` job therefore ends as failed, after it has run the other cases of that kernel one by one.

## Comparing

```bash
python3 tests/values/run.py --lang hlsl --cxx clang++ --gpu-refs
```

`known.txt` lists the cases that differ beyond the tolerances of `../rules.py`; there are none at present. When a change to shader-math makes a case
agree, the run says so; add `--update-known` to rewrite the list, and check in the diff that no case is new.

## Taking the values again

Do so after adding or changing cases, or when DXC, glslang or the driver is updated. Start the `gpu-values` workflow on
`main` with the target `windows` (it is billed per minute), put the `*.txt.xz` files of its artifact `values` here, and
update the versions above. The target `warp` (no GPU, not billed as one) gives `hlsl-dxil.txt.xz` with WARP's values; of
those, `hlsl-dxil-warp.txt.xz` holds the cases of `../not_run_spirv.txt`, which the T4's file does not have yet.
