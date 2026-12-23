#pragma once

#include "Graphics/Material.h"

namespace Shakunage
{
    // マテリアルの値を、シェーダーの cbuffer MaterialConstants の中身に合わせて自動で並べて変えるパネル
    class MaterialPanel
    {
    public:
        // パネルを組む。値を書き換えるので、書き換えられる形で受け取る
        void Draw(Material& material);
    };
}
