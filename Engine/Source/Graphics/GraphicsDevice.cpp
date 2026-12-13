#include "Graphics/GraphicsDevice.h"
#include "Graphics/DxHelper.h"
#include "Graphics/DebugLayer.h"
#include "Graphics/AdapterSelector.h"
#include "Core/Log.h"

#include <dxgi1_6.h>

// DX12 と DXGI のライブラリをリンクする（Claude が用意。触らなくて大丈夫です）
#pragma comment(lib, "d3d12.lib")
#pragma comment(lib, "dxgi.lib")

namespace Shakunage
{
    GraphicsDevice::GraphicsDevice()
    {
        // デバッグレイヤーを有効にする
        DebugLayer::Enable();

        // ファクトリを作る。今はこのコンストラクタの中だけで使う
        Microsoft::WRL::ComPtr<IDXGIFactory6> factory;
        ThrowIfFailed(CreateDXGIFactory2(0, IID_PPV_ARGS(&factory)), "DXGIファクトリの作成");

        // 使うGPUを選ぶ
        Microsoft::WRL::ComPtr<IDXGIAdapter1> adapter = AdapterSelector::Select(factory.Get());

        // 選んだGPUの窓口を作り、m_device に受け取る
        ThrowIfFailed(
            D3D12CreateDevice(adapter.Get(), D3D_FEATURE_LEVEL_11_0, IID_PPV_ARGS(&m_device)),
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
        // 持ち主は自分のまま、中身の住所だけを渡す
        return m_device.Get();
    }
}