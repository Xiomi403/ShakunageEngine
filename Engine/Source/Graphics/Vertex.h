#pragma once

#include <DirectXMath.h>

namespace Shakunage
{
    // 頂点1つ分のデータ。GPU に送るときも、この並びのまま写す
    struct Vertex
    {
        // 物の真ん中を原点にした位置。x が右、y が上、z が奥
        DirectX::XMFLOAT3 m_position = { 0.0f, 0.0f, 0.0f };

        // 頂点の色。赤・緑・青・透明度を 0〜1 で持つ
        DirectX::XMFLOAT4 m_color = { 1.0f, 1.0f, 1.0f, 1.0f };

        // 画像のどこを貼るか。左上が (0, 0)、右下が (1, 1)
        DirectX::XMFLOAT2 m_uv = { 0.0f, 0.0f };

        // 面が向いている方向。長さ 1 で持つ
        DirectX::XMFLOAT3 m_normal = { 0.0f, 1.0f, 0.0f };
    };
}
