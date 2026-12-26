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

        // 法線の向きを直す行列。最初は単位行列にする
        DirectX::XMFLOAT4X4 m_normalMatrix = {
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

        // 物から見て、光が来る方向。長さ 1 で持つ
        DirectX::XMFLOAT3 m_directionToLight = { 0.0f, 1.0f, 0.0f };
        // 環境光の明るさ
        float m_ambient = 0.0f;
        // 光の色に強さを掛けた値
        DirectX::XMFLOAT3 m_lightColor = { 0.0f, 0.0f, 0.0f };
    };
}
