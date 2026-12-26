#pragma once

#include <directx/d3d12.h>
#include <wrl/client.h>

#include <cstddef>
#include <span>

namespace Shakunage
{
    class GraphicsDevice;

    // data を写した、GPU 専用の速いメモリのバッファを作って返す
    // 一度写したら変えない物に使う。写し終わるまで GPU を待つので、毎フレームは呼ばない
    Microsoft::WRL::ComPtr<ID3D12Resource> CreateStaticBuffer(
        GraphicsDevice& device,
        std::span<const std::byte> data);
}
