#pragma once

#include <dxgi1_6.h>
#include <wrl/client.h>

namespace Shakunage::AdapterSelector
{
    // 高性能な順に GPU を調べ、DX12 が使える最初の GPU を返す
    // 見つからなければエラーログを出して例外を投げる
    Microsoft::WRL::ComPtr<IDXGIAdapter1> Select(IDXGIFactory6* factory);
}
