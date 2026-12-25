#pragma once

#include <DirectXMath.h>

namespace Shakunage
{
    // シーンを見るカメラ。位置・向き・映る範囲を持ち、行列を作れる
    struct Camera
    {
        // カメラの前と右の向きを、長さ 1 で返す
        DirectX::XMVECTOR CalculateForward() const;
        DirectX::XMVECTOR CalculateRight() const;

        // シーン全体を、カメラから見た位置に直す行列を返す
        DirectX::XMMATRIX CalculateViewMatrix() const;
        // 遠い物ほど小さく映す行列を返す。aspectRatio は描き込む先の幅 ÷ 高さ
        DirectX::XMMATRIX CalculateProjectionMatrix(float aspectRatio) const;

        // 位置。x が右、y が上、z が奥
        DirectX::XMFLOAT3 m_position = { 0.0f, 0.0f, 0.0f };

        // 上下と左右の向き。ラジアンで持つ。m_pitch は下、m_yaw は右を向くとプラス
        float m_pitch = 0.0f;
        float m_yaw = 0.0f;

        // 縦に見える範囲の角度。ラジアンで持つ
        float m_fieldOfView = DirectX::XMConvertToRadians(60.0f);
        // 映る範囲の、一番近い所と一番遠い所までの距離
        float m_nearClip = 0.1f;
        float m_farClip = 1000.0f;
    };
}
