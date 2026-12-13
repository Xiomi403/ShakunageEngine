#include "Core/Application.h"
#include "Core/Log.h"

#include <string>

namespace Shakunage
{
    Application::Application()
        : m_window(m_config.m_title, m_config.m_width, m_config.m_height)
        , m_renderer(m_graphicsDevice, m_window.GetHandle(), m_config.m_backBufferCount)
    {
        Log::Info("Application を作成");
    }

    Application::~Application()
    {
        // GPU が使っている途中の物を片付けないよう、メンバが片付けられる前に GPU の仕事が終わるのを待つ
        m_graphicsDevice.WaitForGpu();

        Log::Info("Application を破棄");
    }

    void Application::Run()
    {
        Log::Info("ゲームループ開始");

        while (true)
        {
            if (!ProcessMessages())
            {
                break;
            }

            Update();
        }

        Log::Info("ゲームループ終了（"
            + std::to_string(m_time.GetFrameCount())
            + " フレーム／"
            + std::to_string(m_time.GetTotalTime())
            + " 秒）");
    }

    bool Application::ProcessMessages()
    {
        MSG message{};

        // 届いている知らせがある間だけ取り出し、なくなったらすぐゲームの処理に戻る
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE))
        {
            if (message.message == WM_QUIT)
            {
                return false;
            }

            TranslateMessage(&message);
            DispatchMessageW(&message);
        }

        return true;
    }

    void Application::Update()
    {
        m_time.Tick();

        // タイトルの書き換えは重いので、FPS が確定したフレームだけ行う
        if (m_time.IsFpsUpdated())
        {
            m_window.SetTitle(m_config.m_title
                + L" | FPS: "
                + std::to_wstring(m_time.GetFps()));
        }

        // 描画は1フレームの最後に行う
        m_renderer.Render(m_config.m_vsync);
    }
}
