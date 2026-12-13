#include "Graphics/AdapterSelector.h"
#include "Core/Log.h"
#include "Core/StringUtil.h"

#include <directx/d3d12.h>
#include <stdexcept>

namespace Shakunage::AdapterSelector
{
    Microsoft::WRL::ComPtr<IDXGIAdapter1> Select(IDXGIFactory6* factory)
    {
        Microsoft::WRL::ComPtr<IDXGIAdapter1> adapter;

        for (UINT i = 0; ; ++i)
        {
            // i 番目に高性能なGPUを取り出す。もう残っていなければ終わり
            if (factory->EnumAdapterByGpuPreference(
                i, DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE, IID_PPV_ARGS(&adapter)) == DXGI_ERROR_NOT_FOUND)
            {
                break;
            }

            // GPU の情報を読む
            DXGI_ADAPTER_DESC1 desc{};
            adapter->GetDesc1(&desc);

            // ソフトウェアのGPUは飛ばす
            if (desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE)
            {
                continue;
            }

            // DX12 が使えるか確かめる
            if (SUCCEEDED(D3D12CreateDevice(
                adapter.Get(), D3D_FEATURE_LEVEL_11_0, __uuidof(ID3D12Device), nullptr)))
            {
                Log::Info("使用するGPU: " + ToUtf8(desc.Description));
                return adapter;
            }
        }

        Log::Error("DX12 に対応したGPUが見つかりません");
        throw std::runtime_error("No DX12 adapter found");
    }
}