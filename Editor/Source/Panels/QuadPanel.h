#pragma once

#include "Core/QuadMotion.h"
#include "Graphics/Vertex.h"

#include <DirectXMath.h>

#include <span>

namespace Shakunage
{
    // 四角形の動きと、頂点ごとの位置・色を、スライダーとカラーピッカーで変えるパネル
    class QuadPanel
    {
    public:
        // パネルを組む。頂点と動きを書き換えるので、書き換えられる形で受け取る
        void Draw(std::span<Vertex> vertices, QuadMotion& motion);
    };
}
