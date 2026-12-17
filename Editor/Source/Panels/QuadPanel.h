#pragma once

#include "Graphics/Vertex.h"

#include <DirectXMath.h>

#include <span>

namespace Shakunage
{
    // 四角形の移動量と、頂点ごとの位置・色を、スライダーとカラーピッカーで変えるパネル
    class QuadPanel
    {
    public:
        // パネルを組む。頂点と移動量を書き換えるので、書き換えられる形で受け取る
        void Draw(std::span<Vertex> vertices, DirectX::XMFLOAT2& offset);
    };
}
