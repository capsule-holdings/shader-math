// Runs compute kernels on a D3D12 device for tests/values/run.py --dxil:
// t0 is the input buffer, u0 the output buffer, both arrays of uint. The
// counterpart of vk_batch_runner.
//
//   d3d12_batch_runner [--vendor <hex>] <input.bin> <output words> <groups>
//                      (<kernel.dxil> <output.bin>)...
//
// Runs on WARP, or with --vendor on the first hardware adapter of that vendor
// (10de is NVIDIA) and fails without one. Exits 77 when the device lacks
// 16- / 64-bit types.
#ifndef NOMINMAX
#  define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#  define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

#include <d3d12.h>
#include <dxgi1_4.h>
#include <wrl/client.h>

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <vector>

using Microsoft::WRL::ComPtr;

namespace {

void check(HRESULT hr, const char* what) {
    if (SUCCEEDED(hr)) return;
    std::fprintf(stderr, "%s failed: 0x%08lx\n", what, static_cast<unsigned long>(hr));
    std::exit(1);
}

std::vector<char> read_file(const char* path) {
    std::ifstream f(path, std::ios::binary);
    std::vector<char> d((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
    if (d.empty()) {
        std::fprintf(stderr, "cannot read %s\n", path);
        std::exit(1);
    }
    return d;
}

ComPtr<IDXGIAdapter1> find_adapter(unsigned long vendor) {
    ComPtr<IDXGIFactory4> factory;
    check(CreateDXGIFactory1(IID_PPV_ARGS(&factory)), "CreateDXGIFactory1");
    ComPtr<IDXGIAdapter1> adapter;
    if (vendor == 0) {
        check(factory->EnumWarpAdapter(IID_PPV_ARGS(&adapter)), "EnumWarpAdapter");
        return adapter;
    }
    for (UINT i = 0; factory->EnumAdapters1(i, adapter.ReleaseAndGetAddressOf()) == S_OK; ++i) {
        DXGI_ADAPTER_DESC1 desc{};
        adapter->GetDesc1(&desc);
        if (desc.VendorId == vendor && !(desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE)) return adapter;
    }
    std::fprintf(stderr, "no hardware adapter of vendor %04lx\n", vendor);
    std::exit(1);
}

D3D12_RESOURCE_DESC buffer_desc(UINT64 size, D3D12_RESOURCE_FLAGS flags) {
    D3D12_RESOURCE_DESC d{};
    d.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
    d.Width = size;
    d.Height = 1;
    d.DepthOrArraySize = 1;
    d.MipLevels = 1;
    d.Format = DXGI_FORMAT_UNKNOWN;
    d.SampleDesc.Count = 1;
    d.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
    d.Flags = flags;
    return d;
}

D3D12_RESOURCE_BARRIER transition(ID3D12Resource* r, D3D12_RESOURCE_STATES from,
                                  D3D12_RESOURCE_STATES to) {
    D3D12_RESOURCE_BARRIER b{};
    b.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    b.Transition.pResource = r;
    b.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
    b.Transition.StateBefore = from;
    b.Transition.StateAfter = to;
    return b;
}

ComPtr<ID3D12Resource> make_buffer(ID3D12Device* dev, D3D12_HEAP_TYPE type, UINT64 size,
                                   D3D12_RESOURCE_FLAGS flags, D3D12_RESOURCE_STATES state) {
    D3D12_HEAP_PROPERTIES heap{};
    heap.Type = type;
    const D3D12_RESOURCE_DESC desc = buffer_desc(size, flags);
    ComPtr<ID3D12Resource> r;
    check(dev->CreateCommittedResource(&heap, D3D12_HEAP_FLAG_NONE, &desc, state, nullptr, IID_PPV_ARGS(&r)),
          "CreateCommittedResource");
    return r;
}

}  // namespace

int main(int argc, char** argv) {
    unsigned long vendor = 0;
    if (argc > 2 && std::strcmp(argv[1], "--vendor") == 0) {
        vendor = std::strtoul(argv[2], nullptr, 16);
        argc -= 2;
        argv += 2;
    }
    if (argc < 6 || argc % 2 != 0) {
        std::fprintf(stderr, "usage: d3d12_batch_runner [--vendor <hex>] <input.bin> <output words> <groups> "
                             "(<kernel.dxil> <output.bin>)...\n");
        return 1;
    }
    const std::vector<char> input = read_file(argv[1]);
    const UINT64 out_size = std::strtoull(argv[2], nullptr, 10) * 4;
    const auto groups = static_cast<UINT>(std::strtoul(argv[3], nullptr, 10));

    const ComPtr<IDXGIAdapter1> adapter = find_adapter(vendor);
    DXGI_ADAPTER_DESC1 ad{};
    adapter->GetDesc1(&ad);
    std::fprintf(stderr, "device: %ls\n", ad.Description);
    ComPtr<ID3D12Device> dev;
    check(D3D12CreateDevice(adapter.Get(), D3D_FEATURE_LEVEL_11_0, IID_PPV_ARGS(&dev)), "D3D12CreateDevice");

    // the kernels are cs_6_6 with native 16-bit types
    D3D12_FEATURE_DATA_SHADER_MODEL sm{D3D_SHADER_MODEL_6_6};
    D3D12_FEATURE_DATA_D3D12_OPTIONS o0{};
    D3D12_FEATURE_DATA_D3D12_OPTIONS1 o1{};
    D3D12_FEATURE_DATA_D3D12_OPTIONS4 o4{};
    if (FAILED(dev->CheckFeatureSupport(D3D12_FEATURE_SHADER_MODEL, &sm, sizeof(sm))) ||
        sm.HighestShaderModel < D3D_SHADER_MODEL_6_6 ||
        FAILED(dev->CheckFeatureSupport(D3D12_FEATURE_D3D12_OPTIONS, &o0, sizeof(o0))) ||
        !o0.DoublePrecisionFloatShaderOps ||
        FAILED(dev->CheckFeatureSupport(D3D12_FEATURE_D3D12_OPTIONS1, &o1, sizeof(o1))) || !o1.Int64ShaderOps ||
        FAILED(dev->CheckFeatureSupport(D3D12_FEATURE_D3D12_OPTIONS4, &o4, sizeof(o4))) ||
        !o4.Native16BitShaderOpsSupported) {
        std::fprintf(stderr, "SKIP: %ls lacks shader model 6.6 or 16- or 64-bit types\n", ad.Description);
        return 77;
    }

    D3D12_ROOT_PARAMETER params[2]{};
    params[0].ParameterType = D3D12_ROOT_PARAMETER_TYPE_SRV;
    params[1].ParameterType = D3D12_ROOT_PARAMETER_TYPE_UAV;
    D3D12_ROOT_SIGNATURE_DESC rsd{};
    rsd.NumParameters = 2;
    rsd.pParameters = params;
    ComPtr<ID3DBlob> rs_blob, rs_err;
    check(D3D12SerializeRootSignature(&rsd, D3D_ROOT_SIGNATURE_VERSION_1, &rs_blob, &rs_err),
          "D3D12SerializeRootSignature");
    ComPtr<ID3D12RootSignature> rs;
    check(dev->CreateRootSignature(0, rs_blob->GetBufferPointer(), rs_blob->GetBufferSize(), IID_PPV_ARGS(&rs)),
          "CreateRootSignature");

    const ComPtr<ID3D12Resource> in = make_buffer(dev.Get(), D3D12_HEAP_TYPE_UPLOAD, input.size(),
                                                  D3D12_RESOURCE_FLAG_NONE, D3D12_RESOURCE_STATE_GENERIC_READ);
    const ComPtr<ID3D12Resource> readback = make_buffer(dev.Get(), D3D12_HEAP_TYPE_READBACK, out_size,
                                                        D3D12_RESOURCE_FLAG_NONE, D3D12_RESOURCE_STATE_COPY_DEST);
    void* mapped = nullptr;
    const D3D12_RANGE nothing{0, 0};
    check(in->Map(0, &nothing, &mapped), "Map (input)");
    std::memcpy(mapped, input.data(), input.size());
    in->Unmap(0, nullptr);

    D3D12_COMMAND_QUEUE_DESC qd{};
    qd.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
    qd.Flags = D3D12_COMMAND_QUEUE_FLAG_DISABLE_GPU_TIMEOUT;  // WARP can take long on a large kernel
    ComPtr<ID3D12CommandQueue> queue;
    check(dev->CreateCommandQueue(&qd, IID_PPV_ARGS(&queue)), "CreateCommandQueue");
    ComPtr<ID3D12CommandAllocator> alloc;
    check(dev->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&alloc)), "CreateCommandAllocator");
    ComPtr<ID3D12GraphicsCommandList> cl;
    check(dev->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT, alloc.Get(), nullptr, IID_PPV_ARGS(&cl)),
          "CreateCommandList");
    check(cl->Close(), "Close");
    ComPtr<ID3D12Fence> fence;
    check(dev->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&fence)), "CreateFence");
    UINT64 fence_value = 0;

    for (int k = 4; k + 1 < argc; k += 2) {
        const std::vector<char> dxil = read_file(argv[k]);
        D3D12_COMPUTE_PIPELINE_STATE_DESC pd{};
        pd.pRootSignature = rs.Get();
        pd.CS.pShaderBytecode = dxil.data();
        pd.CS.BytecodeLength = dxil.size();
        ComPtr<ID3D12PipelineState> pso;
        check(dev->CreateComputePipelineState(&pd, IID_PPV_ARGS(&pso)), argv[k]);
        // a new buffer per kernel, as it starts zeroed
        const ComPtr<ID3D12Resource> out =
            make_buffer(dev.Get(), D3D12_HEAP_TYPE_DEFAULT, out_size, D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS,
                        D3D12_RESOURCE_STATE_COMMON);

        check(alloc->Reset(), "Reset (allocator)");
        check(cl->Reset(alloc.Get(), pso.Get()), "Reset");
        const D3D12_RESOURCE_BARRIER to_uav =
            transition(out.Get(), D3D12_RESOURCE_STATE_COMMON, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
        const D3D12_RESOURCE_BARRIER to_copy =
            transition(out.Get(), D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_COPY_SOURCE);
        cl->ResourceBarrier(1, &to_uav);
        cl->SetComputeRootSignature(rs.Get());
        cl->SetComputeRootShaderResourceView(0, in->GetGPUVirtualAddress());
        cl->SetComputeRootUnorderedAccessView(1, out->GetGPUVirtualAddress());
        cl->Dispatch(groups, 1, 1);
        cl->ResourceBarrier(1, &to_copy);
        cl->CopyResource(readback.Get(), out.Get());
        check(cl->Close(), "Close");
        ID3D12CommandList* lists[] = {cl.Get()};
        queue->ExecuteCommandLists(1, lists);
        check(queue->Signal(fence.Get(), ++fence_value), "Signal");
        // a null event makes the call wait
        check(fence->SetEventOnCompletion(fence_value, nullptr), "SetEventOnCompletion");
        if (FAILED(dev->GetDeviceRemovedReason())) std::fprintf(stderr, "%s: ", argv[k]);
        check(dev->GetDeviceRemovedReason(), "error: device removed,");

        const D3D12_RANGE all{0, static_cast<SIZE_T>(out_size)};
        check(readback->Map(0, &all, &mapped), "Map (output)");
        std::ofstream f(argv[k + 1], std::ios::binary);
        f.write(static_cast<const char*>(mapped), static_cast<std::streamsize>(out_size));
        f.close();
        readback->Unmap(0, &nothing);
        if (!f) {
            std::fprintf(stderr, "cannot write %s\n", argv[k + 1]);
            return 1;
        }
    }
    return 0;
}
