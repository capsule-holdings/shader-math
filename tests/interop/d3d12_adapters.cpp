// Lists the D3D12 adapters and what each supports, to check that a GPU runner
// can run the DXIL cross-check on hardware.
//
//   d3d12_adapters [<vendor id in hex>]
//
// With a vendor id (10de is NVIDIA), exits 1 unless a hardware adapter of that
// vendor creates a D3D12 device: a GPU whose driver is compute-only (TCC) does
// not, and the software adapter must not pass for it.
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

#include <cstdio>
#include <cstdlib>

using Microsoft::WRL::ComPtr;

namespace {

// 0x67 is shader model 6.7; 0 if the query fails for every version. The
// runtime rejects a version newer than it knows, so ask downwards.
unsigned highest_shader_model(ID3D12Device* dev) {
    for (int m = 0x69; m >= 0x60; --m) {
        D3D12_FEATURE_DATA_SHADER_MODEL sm{static_cast<D3D_SHADER_MODEL>(m)};
        if (SUCCEEDED(dev->CheckFeatureSupport(D3D12_FEATURE_SHADER_MODEL, &sm, sizeof(sm))))
            return static_cast<unsigned>(sm.HighestShaderModel);
    }
    return 0;
}

}  // namespace

int main(int argc, char** argv) {
    const unsigned long wanted = argc > 1 ? std::strtoul(argv[1], nullptr, 16) : 0;

    ComPtr<IDXGIFactory4> factory;
    HRESULT hr = CreateDXGIFactory1(IID_PPV_ARGS(&factory));
    if (FAILED(hr)) {
        std::fprintf(stderr, "CreateDXGIFactory1 failed: 0x%08lx\n", static_cast<unsigned long>(hr));
        return 1;
    }

    bool found = false;
    ComPtr<IDXGIAdapter1> adapter;
    for (UINT i = 0; factory->EnumAdapters1(i, adapter.ReleaseAndGetAddressOf()) == S_OK; ++i) {
        DXGI_ADAPTER_DESC1 desc{};
        adapter->GetDesc1(&desc);
        const bool software = (desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) != 0;
        std::printf("adapter %u: %ls (vendor %04x, device %04x, %s)\n", i, desc.Description, desc.VendorId,
                    desc.DeviceId, software ? "software" : "hardware");

        ComPtr<ID3D12Device> dev;
        hr = D3D12CreateDevice(adapter.Get(), D3D_FEATURE_LEVEL_11_0, IID_PPV_ARGS(&dev));
        if (FAILED(hr)) {
            std::printf("  no D3D12 device: 0x%08lx\n", static_cast<unsigned long>(hr));
            continue;
        }
        const unsigned sm = highest_shader_model(dev.Get());
        D3D12_FEATURE_DATA_D3D12_OPTIONS o{};
        D3D12_FEATURE_DATA_D3D12_OPTIONS1 o1{};
        D3D12_FEATURE_DATA_D3D12_OPTIONS4 o4{};
        dev->CheckFeatureSupport(D3D12_FEATURE_D3D12_OPTIONS, &o, sizeof(o));
        dev->CheckFeatureSupport(D3D12_FEATURE_D3D12_OPTIONS1, &o1, sizeof(o1));
        dev->CheckFeatureSupport(D3D12_FEATURE_D3D12_OPTIONS4, &o4, sizeof(o4));
        std::printf("  D3D12 device: shader model %u.%u, double %d, int64 %d, native 16-bit %d\n", sm >> 4, sm & 15,
                    o.DoublePrecisionFloatShaderOps, o1.Int64ShaderOps, o4.Native16BitShaderOpsSupported);
        if (!software && desc.VendorId == wanted) found = true;
    }

    if (wanted != 0 && !found) {
        std::fprintf(stderr, "no D3D12 device on a hardware adapter of vendor %04lx\n", wanted);
        return 1;
    }
    return 0;
}
