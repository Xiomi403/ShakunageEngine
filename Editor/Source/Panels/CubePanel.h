#pragma once

#include "Core/Transform.h"

#include <DirectXMath.h>

namespace Shakunage
{
    // 立方体の位置・回転・大きさと、回る速さを、スライダーで変えるパネル
    class CubePanel
    {
    public:
        // パネルを組む。値を書き換えるので、書き換えられる形で受け取る
        void Draw(Transform& transform, DirectX::XMFLOAT3& spinSpeed);
    };
}
