#pragma once

#include <DirectXMath.h>

namespace Shakunage
{
    // 四角形の位置と動き方の値。7-1 で Transform と動きの部品に移すまでの仮の置き場
    // 角度と速さはラジアンで持ち、パネルでは度で表示する
    struct QuadMotion
    {
        // 円の中心の位置。x が右、y が上
        DirectX::XMFLOAT2 m_offset = { 0.0f, 0.0f };

        // 縦と横の大きさの倍率。1 で元の大きさ
        DirectX::XMFLOAT2 m_scale = { 1.0f, 1.0f };

        // その場で回る今の角度と、1秒に回る角度
        float m_angle = 0.0f;
        float m_spinSpeed = DirectX::XMConvertToRadians(90.0f);

        // 円を描いて動くときの、円の半径・円の上の今の角度・1秒に進む角度
        float m_orbitRadius = 0.3f;
        float m_orbitAngle = 0.0f;
        float m_orbitSpeed = DirectX::XMConvertToRadians(45.0f);
    };
}
