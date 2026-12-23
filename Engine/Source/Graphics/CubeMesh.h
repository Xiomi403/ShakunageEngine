#pragma once

#include "Graphics/Vertex.h"

#include <DirectXMath.h>

#include <array>
#include <cstdint>

namespace Shakunage
{
    // 立方体の面ごとの色。どの面が見えているか分かるように変える
    inline constexpr DirectX::XMFLOAT4 kFrontColor = { 1.0f, 0.5f, 0.5f, 1.0f };
    inline constexpr DirectX::XMFLOAT4 kBackColor = { 0.5f, 1.0f, 0.5f, 1.0f };
    inline constexpr DirectX::XMFLOAT4 kRightColor = { 0.5f, 0.6f, 1.0f, 1.0f };
    inline constexpr DirectX::XMFLOAT4 kLeftColor = { 1.0f, 1.0f, 0.5f, 1.0f };
    inline constexpr DirectX::XMFLOAT4 kTopColor = { 0.5f, 1.0f, 1.0f, 1.0f };
    inline constexpr DirectX::XMFLOAT4 kBottomColor = { 1.0f, 0.5f, 1.0f, 1.0f };

    // 1辺の長さが 1 の立方体の頂点。真ん中を原点に置く
    // 同じ角でも面ごとに画像の位置が違うので、角の8つではなく、6面 × 4つの 24 個にする
    // 各面とも、外から見て左上・右上・右下・左下の順に並べる
    inline constexpr std::array<Vertex, 24> kCubeVertices = {
        // 手前の面
        Vertex{ { -0.5f, 0.5f, -0.5f }, kFrontColor, { 0.0f, 0.0f } },
        Vertex{ { 0.5f, 0.5f, -0.5f }, kFrontColor, { 1.0f, 0.0f } },
        Vertex{ { 0.5f, -0.5f, -0.5f }, kFrontColor, { 1.0f, 1.0f } },
        Vertex{ { -0.5f, -0.5f, -0.5f }, kFrontColor, { 0.0f, 1.0f } },
        // 奥の面
        Vertex{ { 0.5f, 0.5f, 0.5f }, kBackColor, { 0.0f, 0.0f } },
        Vertex{ { -0.5f, 0.5f, 0.5f }, kBackColor, { 1.0f, 0.0f } },
        Vertex{ { -0.5f, -0.5f, 0.5f }, kBackColor, { 1.0f, 1.0f } },
        Vertex{ { 0.5f, -0.5f, 0.5f }, kBackColor, { 0.0f, 1.0f } },
        // 右の面
        Vertex{ { 0.5f, 0.5f, -0.5f }, kRightColor, { 0.0f, 0.0f } },
        Vertex{ { 0.5f, 0.5f, 0.5f }, kRightColor, { 1.0f, 0.0f } },
        Vertex{ { 0.5f, -0.5f, 0.5f }, kRightColor, { 1.0f, 1.0f } },
        Vertex{ { 0.5f, -0.5f, -0.5f }, kRightColor, { 0.0f, 1.0f } },
        // 左の面
        Vertex{ { -0.5f, 0.5f, 0.5f }, kLeftColor, { 0.0f, 0.0f } },
        Vertex{ { -0.5f, 0.5f, -0.5f }, kLeftColor, { 1.0f, 0.0f } },
        Vertex{ { -0.5f, -0.5f, -0.5f }, kLeftColor, { 1.0f, 1.0f } },
        Vertex{ { -0.5f, -0.5f, 0.5f }, kLeftColor, { 0.0f, 1.0f } },
        // 上の面
        Vertex{ { -0.5f, 0.5f, 0.5f }, kTopColor, { 0.0f, 0.0f } },
        Vertex{ { 0.5f, 0.5f, 0.5f }, kTopColor, { 1.0f, 0.0f } },
        Vertex{ { 0.5f, 0.5f, -0.5f }, kTopColor, { 1.0f, 1.0f } },
        Vertex{ { -0.5f, 0.5f, -0.5f }, kTopColor, { 0.0f, 1.0f } },
        // 下の面
        Vertex{ { -0.5f, -0.5f, -0.5f }, kBottomColor, { 0.0f, 0.0f } },
        Vertex{ { 0.5f, -0.5f, -0.5f }, kBottomColor, { 1.0f, 0.0f } },
        Vertex{ { 0.5f, -0.5f, 0.5f }, kBottomColor, { 1.0f, 1.0f } },
        Vertex{ { -0.5f, -0.5f, 0.5f }, kBottomColor, { 0.0f, 1.0f } },
    };

    // 頂点を使う順番。1面につき三角形2つで、6面 × 6つの 36 個
    inline constexpr std::array<std::uint16_t, 36> kCubeIndices = {
        0, 1, 2, 0, 2, 3,
        4, 5, 6, 4, 6, 7,
        8, 9, 10, 8, 10, 11,
        12, 13, 14, 12, 14, 15,
        16, 17, 18, 16, 18, 19,
        20, 21, 22, 20, 22, 23,
    };
}
