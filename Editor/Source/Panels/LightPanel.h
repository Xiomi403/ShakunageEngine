#pragma once

#include "Core/DirectionalLight.h"

namespace Shakunage
{
    // 光の向き・色・強さと、環境光を変えるパネル
    class LightPanel
    {
    public:
        // パネルを組む。値を書き換えるので、書き換えられる形で受け取る
        void Draw(DirectionalLight& light);
    };
}
