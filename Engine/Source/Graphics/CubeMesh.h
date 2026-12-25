#pragma once

#include "Graphics/Vertex.h"

#include <DirectXMath.h>

#include <array>
#include <cstdint>

namespace Shakunage
{
    // 立方体の色。光の濃淡が見やすいように、どの面も白にする
    inline constexpr DirectX::XMFLOAT4 kCubeColor = { 1.0f, 1.0f, 1.0f, 1.0f };

    // 立方体の面ごとの法線。面が外を向いている方向を、長さ 1 で表す
    inline constexpr DirectX::XMFLOAT3 kFrontNormal = { 0.0f, 0.0f, -1.0f };
    inline constexpr DirectX::XMFLOAT3 kBackNormal = { 0.0f, 0.0f, 1.0f };
    inline constexpr DirectX::XMFLOAT3 kRightNormal = { 1.0f, 0.0f, 0.0f };
    inline constexpr DirectX::XMFLOAT3 kLeftNormal = { -1.0f, 0.0f, 0.0f };
    inline constexpr DirectX::XMFLOAT3 kTopNormal = { 0.0f, 1.0f, 0.0f };
    inline constexpr DirectX::XMFLOAT3 kBottomNormal = { 0.0f, -1.0f, 0.0f };

    // 1辺の長さが 1 の立方体の頂点。真ん中を原点に置く
    // 同じ角でも面ごとに画像の位置と法線が違うので、角の8つではなく、6面 × 4つの 24 個にする
    // 各面とも、外から見て左上・右上・右下・左下の順に並べる
    inline constexpr std::array<Vertex, 24> kCubeVertices = {
        // 手前の面
        Vertex{ { -0.5f, 0.5f, -0.5f }, kCubeColor, { 0.0f, 0.0f }, kFrontNormal },
        Vertex{ { 0.5f, 0.5f, -0.5f }, kCubeColor, { 1.0f, 0.0f }, kFrontNormal },
        Vertex{ { 0.5f, -0.5f, -0.5f }, kCubeColor, { 1.0f, 1.0f }, kFrontNormal },
        Vertex{ { -0.5f, -0.5f, -0.5f }, kCubeColor, { 0.0f, 1.0f }, kFrontNormal },
        // 奥の面
        Vertex{ { 0.5f, 0.5f, 0.5f }, kCubeColor, { 0.0f, 0.0f }, kBackNormal },
        Vertex{ { -0.5f, 0.5f, 0.5f }, kCubeColor, { 1.0f, 0.0f }, kBackNormal },
        Vertex{ { -0.5f, -0.5f, 0.5f }, kCubeColor, { 1.0f, 1.0f }, kBackNormal },
        Vertex{ { 0.5f, -0.5f, 0.5f }, kCubeColor, { 0.0f, 1.0f }, kBackNormal },
        // 右の面
        Vertex{ { 0.5f, 0.5f, -0.5f }, kCubeColor, { 0.0f, 0.0f }, kRightNormal },
        Vertex{ { 0.5f, 0.5f, 0.5f }, kCubeColor, { 1.0f, 0.0f }, kRightNormal },
        Vertex{ { 0.5f, -0.5f, 0.5f }, kCubeColor, { 1.0f, 1.0f }, kRightNormal },
        Vertex{ { 0.5f, -0.5f, -0.5f }, kCubeColor, { 0.0f, 1.0f }, kRightNormal },
        // 左の面
        Vertex{ { -0.5f, 0.5f, 0.5f }, kCubeColor, { 0.0f, 0.0f }, kLeftNormal },
        Vertex{ { -0.5f, 0.5f, -0.5f }, kCubeColor, { 1.0f, 0.0f }, kLeftNormal },
        Vertex{ { -0.5f, -0.5f, -0.5f }, kCubeColor, { 1.0f, 1.0f }, kLeftNormal },
        Vertex{ { -0.5f, -0.5f, 0.5f }, kCubeColor, { 0.0f, 1.0f }, kLeftNormal },
        // 上の面
        Vertex{ { -0.5f, 0.5f, 0.5f }, kCubeColor, { 0.0f, 0.0f }, kTopNormal },
        Vertex{ { 0.5f, 0.5f, 0.5f }, kCubeColor, { 1.0f, 0.0f }, kTopNormal },
        Vertex{ { 0.5f, 0.5f, -0.5f }, kCubeColor, { 1.0f, 1.0f }, kTopNormal },
        Vertex{ { -0.5f, 0.5f, -0.5f }, kCubeColor, { 0.0f, 1.0f }, kTopNormal },
        // 下の面
        Vertex{ { -0.5f, -0.5f, -0.5f }, kCubeColor, { 0.0f, 0.0f }, kBottomNormal },
        Vertex{ { 0.5f, -0.5f, -0.5f }, kCubeColor, { 1.0f, 0.0f }, kBottomNormal },
        Vertex{ { 0.5f, -0.5f, 0.5f }, kCubeColor, { 1.0f, 1.0f }, kBottomNormal },
        Vertex{ { -0.5f, -0.5f, 0.5f }, kCubeColor, { 0.0f, 1.0f }, kBottomNormal },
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
