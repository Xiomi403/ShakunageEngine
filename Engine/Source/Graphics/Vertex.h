#pragma once

#include <DirectXMath.h>

namespace Shakunage
{
    // 頂点1つ分のデータ。GPU に送るときも、この並びのまま写す
    struct Vertex
    {
        // 画面の座標での位置。x と y は -1〜1 の範囲で、z は今は 0
        DirectX::XMFLOAT3 m_position = { 0.0f, 0.0f, 0.0f };

        // 頂点の色。赤・緑・青・透明度を 0〜1 で持つ
        DirectX::XMFLOAT4 m_color = { 1.0f, 1.0f, 1.0f, 1.0f };

        // 画像のどこを貼るか。左上が (0, 0)、右下が (1, 1)
        DirectX::XMFLOAT2 m_uv = { 0.0f, 0.0f };
    };
}
