#include "Graphics/AdapterSelector.h"
#include "Core/Log.h"
#include "Core/StringUtil.h"
#include "Graphics/GraphicsConstants.h"

#include <directx/d3d12.h>

#include <stdexcept>

namespace Shakunage::AdapterSelector
{
    Microsoft::WRL::ComPtr<IDXGIAdapter1> Select(IDXGIFactory6* factory)
    {
        Microsoft::WRL::ComPtr<IDXGIAdapter1> adapter;

        for (UINT i = 0; ; ++i)
        {
            // i 番目に高性能な GPU を取り出す。もう残っていなければ探すのをやめる
            const HRESULT enumResult = factory->EnumAdapterByGpuPreference(
                i,
                DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE,
                IID_PPV_ARGS(&adapter));

            if (enumResult == DXGI_ERROR_NOT_FOUND)
            {
                break;
            }

            // GPU の情報を読み、ソフトウェアで動く GPU は飛ばす
            DXGI_ADAPTER_DESC1 desc{};
            adapter->GetDesc1(&desc);

            const bool isSoftware = (desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) != 0;
            if (isSoftware)
            {
                continue;
            }

            // デバイスの入れ物を渡さずに呼び、作れるかどうかだけを確かめる
            const HRESULT createResult = D3D12CreateDevice(
                adapter.Get(),
                kMinFeatureLevel,
                __uuidof(ID3D12Device),
                nullptr);

            if (SUCCEEDED(createResult))
            {
                Log::Info("使用するGPU: " + ToUtf8(desc.Description));

                // ローカル変数を返すので、コピーではなく持ち主の引っ越しになる
                return adapter;
            }
        }

        Log::Error("DX12 に対応したGPUが見つかりません");
        throw std::runtime_error("No DX12 adapter found");
    }
}
