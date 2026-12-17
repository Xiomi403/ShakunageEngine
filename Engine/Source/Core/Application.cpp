#include "Core/Application.h"
#include "Core/Log.h"

#include <string>

namespace Shakunage
{
    Application::Application()
        : m_window(m_config.m_title, m_config.m_width, m_config.m_height)
        , m_renderer(m_graphicsDevice, m_window.GetHandle(), m_config.m_backBufferCount)
        , m_imGuiLayer(
            m_graphicsDevice,
            m_window.GetHandle(),
            m_config.m_backBufferCount,
            m_config.m_fontPath,
            m_config.m_fontSize)
    {
        Log::Info("Application を作成");
    }

    Application::~Application()
    {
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

    void Application::OnImGui()
    {
        // エンジンだけのときは、パネルを何も組まない
    }

    AppConfig& Application::GetConfig()
    {
        return m_config;
    }

    const Time& Application::GetTime() const
    {
        return m_time;
    }

    std::span<Vertex> Application::GetQuadVertices()
    {
        return m_quadVertices;
    }

    DirectX::XMFLOAT2& Application::GetQuadOffset()
    {
        return m_quadOffset;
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

        // 最小化されている間は画面が見えないので、描かない
        if (m_window.IsMinimized())
        {
            return;
        }

        // 大きさが変わっていたら、描く前に画面を作り直す
        if (m_window.IsResized())
        {
            m_renderer.Resize(
                static_cast<UINT>(m_window.GetWidth()),
                static_cast<UINT>(m_window.GetHeight()));
            m_window.ResetResized();
        }

        // UI を組む。何を組むかは、子のクラスが書き換えた OnImGui が決める
        m_imGuiLayer.BeginFrame();
        OnImGui();
        m_imGuiLayer.EndFrame();

        // 描画は1フレームの最後に行う
        // 移動量は、定数バッファに入れる形にまとめて渡す
        const ObjectConstants objectConstants{ m_quadOffset };
        m_renderer.Render(
            m_config.m_clearColor,
            m_config.m_vsync,
            m_quadVertices,
            kQuadIndices,
            objectConstants,
            m_imGuiLayer);
    }
}
