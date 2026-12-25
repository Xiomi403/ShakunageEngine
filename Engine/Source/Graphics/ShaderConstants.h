#pragma once

#include <DirectXMath.h>

namespace Shakunage
{
    // 物ごとに、全部の頂点で同じ値として使う値。定数バッファで GPU に渡す
    // HLSL の cbuffer ObjectConstants と同じ並びにする
    struct ObjectConstants
    {
        // 物を動かす行列。拡縮・回転・移動が1つにまとまっている
        // 最初は、掛けても何も変わらない単位行列にする
        DirectX::XMFLOAT4X4 m_world = {
            1.0f, 0.0f, 0.0f, 0.0f,
            0.0f, 1.0f, 0.0f, 0.0f,
            0.0f, 0.0f, 1.0f, 0.0f,
            0.0f, 0.0f, 0.0f, 1.0f
        };
    };

    // 画面ごとに、全部の物で同じ値として使う値。定数バッファで GPU に渡す
    // HLSL の cbuffer FrameConstants と同じ並びにする
    struct FrameConstants
    {
        // シーンの中の位置を、画面の位置に直す行列。ビューとプロジェクションが1つにまとまっている
        DirectX::XMFLOAT4X4 m_viewProjection = {
            1.0f, 0.0f, 0.0f, 0.0f,
            0.0f, 1.0f, 0.0f, 0.0f,
            0.0f, 0.0f, 1.0f, 0.0f,
            0.0f, 0.0f, 0.0f, 1.0f
        };
    };
}
