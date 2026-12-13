#include "Graphics/DebugLayer.h"
#include "Core/Log.h"

#include <directx/d3d12.h>
#include <directx/d3d12sdklayers.h>
#include <wrl/client.h>

namespace Shakunage::DebugLayer
{
    void Enable()
    {
#ifdef _DEBUG
        // デバッグレイヤーの操作口を取り出して、有効にする
        Microsoft::WRL::ComPtr<ID3D12Debug> debug;
        if (SUCCEEDED(D3D12GetDebugInterface(IID_PPV_ARGS(&debug))))
        {
            debug->EnableDebugLayer();
            Log::Info("DX12 デバッグレイヤーを有効化");
        }
        else
        {
            // グラフィックスツールが入っていない PC では失敗するので、止めずに続ける
            Log::Warning("DX12 デバッグレイヤーを有効にできません。グラフィックスツールが入っていない可能性があります");
        }
#endif
    }
}
