#pragma once

#include "Graphics/SwapChain.h"

namespace Shakunage
{
    class GraphicsDevice;

    // 毎フレームの描画の流れをまとめるクラス
    // 今は画面を表に出すだけで、単元2-3で色を塗る処理を足す
    class Renderer
    {
    public:
        // hwnd のウィンドウに描くための準備をする
        Renderer(const GraphicsDevice& device, HWND hwnd, UINT bufferCount);
        ~Renderer();

        Renderer(const Renderer&) = delete;
        Renderer& operator=(const Renderer&) = delete;

        // 1フレーム分を描いて画面に出す
        void Render(bool vsync);

    private:
        // 画面の入れ替えを受け持つ部品。Renderer と同じ寿命なので直接持つ
        SwapChain m_swapChain;
    };
}
