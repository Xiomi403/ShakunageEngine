#pragma once

#include <DirectXMath.h>

namespace Shakunage
{
    // 物ごとに、全部の頂点で同じ値として使う値。定数バッファで GPU に渡す
    // HLSL の cbuffer ObjectConstants と同じ並びにする
    // HLSL では float2 が 16 バイトの区切りをまたげないので、float2 を2つ並べてから float を置く
    struct ObjectConstants
    {
        // 頂点の位置に足す移動量。x が右、y が上
        DirectX::XMFLOAT2 m_offset = { 0.0f, 0.0f };

        // 縦と横の大きさの倍率。1 で元の大きさ
        DirectX::XMFLOAT2 m_scale = { 1.0f, 1.0f };

        // その場で回る角度。ラジアンで持つ
        float m_angle = 0.0f;
    };

    // 画面ごとに、全部の物で同じ値として使う値。定数バッファで GPU に渡す
    // HLSL の cbuffer FrameConstants と同じ並びにする。5-2 でカメラの行列もここに入れる
    struct FrameConstants
    {
        // 描き込む先の幅 ÷ 高さ
        float m_aspectRatio = 1.0f;
    };
}
