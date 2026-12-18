#pragma once

#include <DirectXMath.h>

namespace Shakunage
{
    // 物ごとに、全部の頂点で同じ値として使う値。定数バッファで GPU に渡す
    // HLSL の cbuffer ObjectConstants と同じ並びにする
    struct ObjectConstants
    {
        // 頂点の位置に足す移動量。x が右、y が上
        DirectX::XMFLOAT2 m_offset = { 0.0f, 0.0f };

        // その場で回る角度。ラジアンで持つ
        float m_angle = 0.0f;
    };
}
