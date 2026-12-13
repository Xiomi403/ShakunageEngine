#pragma once

#include <wrl/client.h>
#include <directx/d3d12.h>

namespace Shakunage
{
    // GPU への窓口（デバイス）を作って持つ係
    class GraphicsDevice
    {
    public:
        // コンストラクタ（デバッグレイヤー → GPU選び → デバイス作成）
        GraphicsDevice();
        // デストラクタ
        ~GraphicsDevice();
        // コピーは禁止する
        GraphicsDevice(const GraphicsDevice&) = delete;
        GraphicsDevice& operator=(const GraphicsDevice&) = delete;

        // デバイスを見るだけとして渡す
        ID3D12Device* GetDevice() const;

    private:
        // デバイス本体。持ち主はこのクラスだけ
        Microsoft::WRL::ComPtr<ID3D12Device> m_device;
    };
}