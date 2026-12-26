#pragma once

#include <DirectXMath.h>

namespace Shakunage
{
    // 物の位置・回転・大きさ。3つをまとめた行列を作れる
    struct Transform
    {
        // 拡縮・回転・移動を1つにまとめた行列を返す
        DirectX::XMMATRIX CalculateWorldMatrix() const;

        // 法線の向きを直す行列を返す。軸ごとに大きさが違っても、法線を面に垂直なまま保つ
        DirectX::XMMATRIX CalculateNormalMatrix() const;

        // 位置。x が右、y が上、z が奥
        DirectX::XMFLOAT3 m_position = { 0.0f, 0.0f, 0.0f };

        // 軸ごとの回転の角度。ラジアンで持つ
        DirectX::XMFLOAT3 m_rotation = { 0.0f, 0.0f, 0.0f };

        // 軸ごとの大きさの倍率。1 で元の大きさ
        DirectX::XMFLOAT3 m_scale = { 1.0f, 1.0f, 1.0f };
    };
}
