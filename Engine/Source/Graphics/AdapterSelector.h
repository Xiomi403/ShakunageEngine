#pragma once

#include <wrl/client.h>
#include <dxgi1_6.h>

namespace Shakunage::AdapterSelector
{
    // 高性能な順にGPUを調べ、ソフトウェアでない最初のGPUを返す
    // 見つからなければ例外を投げる
    Microsoft::WRL::ComPtr<IDXGIAdapter1> Select(IDXGIFactory6* factory);
}