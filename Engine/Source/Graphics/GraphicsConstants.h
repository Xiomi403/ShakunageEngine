#pragma once

#include <directx/d3d12.h>

namespace Shakunage
{
    // エンジンが求める DX12 の機能レベルの下限
    // GPU 選びとデバイス作成の両方で使うので、ここ1か所で決める
    inline constexpr D3D_FEATURE_LEVEL kMinFeatureLevel = D3D_FEATURE_LEVEL_11_0;
}
