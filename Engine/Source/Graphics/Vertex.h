#pragma once

#include <DirectXMath.h>

namespace Shakunage
{
    // 頂点1つ分のデータ。GPU に送るときも、この並びのまま写す
    struct Vertex
    {
        // 画面の座標での位置。x と y は -1〜1 の範囲で、z は今は 0
        DirectX::XMFLOAT3 m_position = { 0.0f, 0.0f, 0.0f };
    };
}
