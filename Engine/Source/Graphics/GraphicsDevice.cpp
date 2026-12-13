#include "Graphics/GraphicsDevice.h"
#include "Core/Log.h"
#include "Graphics/AdapterSelector.h"
#include "Graphics/DebugLayer.h"
#include "Graphics/DxHelper.h"
#include "Graphics/GraphicsConstants.h"

#include <dxgi1_6.h>

// DX12 と DXGI のライブラリをリンクする
// 描画のことを Graphics の中で完結させるため、プロジェクト設定ではなくここに書く
#pragma comment(lib, "d3d12.lib")
#pragma comment(lib, "dxgi.lib")

namespace Shakunage
{
    GraphicsDevice::GraphicsDevice()
    {
        // デバイスより先に有効にしないと、デバイスの作成時の誤りを見てもらえない
        DebugLayer::Enable();

        // GPU を探すためのファクトリを作る。今はこのコンストラクタの中だけで使う
        Microsoft::WRL::ComPtr<IDXGIFactory6> factory;
        ThrowIfFailed(
            CreateDXGIFactory2(0, IID_PPV_ARGS(&factory)),
            "DXGIファクトリの作成");

        Microsoft::WRL::ComPtr<IDXGIAdapter1> adapter = AdapterSelector::Select(factory.Get());

        // 選んだ GPU の窓口を作り、m_device に受け取る
        ThrowIfFailed(
            D3D12CreateDevice(adapter.Get(), kMinFeatureLevel, IID_PPV_ARGS(&m_device)),
            "DX12デバイスの作成");

        Log::Info("DX12デバイスを作成");
    }

    GraphicsDevice::~GraphicsDevice()
    {
        // m_device は ComPtr が自動で片付ける
        Log::Info("DX12デバイスを破棄");
    }

    ID3D12Device* GraphicsDevice::GetDevice() const
    {
        return m_device.Get();
    }
}
