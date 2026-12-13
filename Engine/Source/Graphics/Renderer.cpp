#include "Graphics/Renderer.h"
#include "Core/Log.h"

namespace Shakunage
{
    Renderer::Renderer(const GraphicsDevice& device, HWND hwnd, UINT bufferCount)
        : m_swapChain(device, hwnd, bufferCount)
    {
        Log::Info("Renderer を作成");
    }

    Renderer::~Renderer()
    {
        Log::Info("Renderer を破棄");
    }

    void Renderer::Render(bool vsync)
    {
        // 今は裏の画面を表に出すだけ
        // 単元2-3で、ここに画面を塗る処理を足す
        m_swapChain.Present(vsync);
    }
}
