#pragma once

#include <DirectXMath.h>

namespace Shakunage
{
    // 太陽のように、どこでも同じ向きから当たる光
    struct DirectionalLight
    {
        // 光が進む向きを、長さ 1 で返す
        DirectX::XMVECTOR CalculateDirection() const;

        // 上下と左右の向き。ラジアンで持つ。m_pitch は下、m_yaw は右を向くとプラス
        float m_pitch = DirectX::XMConvertToRadians(50.0f);
        float m_yaw = DirectX::XMConvertToRadians(-30.0f);

        // 光の色。赤・緑・青を 0〜1 で持つ
        DirectX::XMFLOAT3 m_color = { 1.0f, 1.0f, 1.0f };
        // 光の強さ。色に掛ける
        float m_intensity = 1.0f;

        // 環境光。光が当たらない面にも足す、最低限の明るさ
        float m_ambient = 0.2f;
    };
}
