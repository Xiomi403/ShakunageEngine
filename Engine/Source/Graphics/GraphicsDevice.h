#pragma once

#include <directx/d3d12.h>
#include <wrl/client.h>

namespace Shakunage
{
    // GPU への窓口になるデバイスを作って持つクラス
    class GraphicsDevice
    {
    public:
        // デバッグレイヤーを有効にし、GPU を選んでデバイスを作る
        GraphicsDevice();
        ~GraphicsDevice();

        GraphicsDevice(const GraphicsDevice&) = delete;
        GraphicsDevice& operator=(const GraphicsDevice&) = delete;

        // 持ち主はこのクラスのまま、デバイスを見るだけのポインタを返す
        ID3D12Device* GetDevice() const;

    private:
        // デバイス本体。持ち主はこのクラスだけ
        Microsoft::WRL::ComPtr<ID3D12Device> m_device;
    };
}
