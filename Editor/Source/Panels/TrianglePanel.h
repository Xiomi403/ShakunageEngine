#pragma once

#include "Graphics/Vertex.h"

#include <span>

namespace Shakunage
{
    // 三角形の頂点の位置を、スライダーで動かすパネル
    class TrianglePanel
    {
    public:
        // パネルを組む。頂点の位置を書き換えるので、書き換えられる形で受け取る
        void Draw(std::span<Vertex> vertices);
    };
}
