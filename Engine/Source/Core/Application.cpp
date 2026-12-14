#include "Core/Application.h"
#include "Core/Log.h"

#include <array>
#include <cmath>
#include <numbers>
#include <string>

namespace Shakunage
{
    namespace
    {
        // sin の波は -1〜1 を行き来するので、半分の幅にして真ん中を 0.5 にずらすと 0〜1 の色の値になる
        constexpr double kColorCenter = 0.5;
        constexpr double kColorAmplitude = 0.5;

        // 赤・緑・青の波を円の3分の1ずつずらし、順番に明るくなるようにする
        constexpr double kColorPhaseStep = std::numbers::pi * 2.0 / 3.0;

        // 背景は透けさせないので、透明度は常に最大にする
        constexpr float kOpaqueAlpha = 1.0f;

        // 単元2-3の確認用に、起動からの時間に合わせて背景色をゆっくり一周させる
        // 単元3-1でカラーピッカーの色に置き換える
        std::array<float, 4> CalculateBackgroundColor(double totalTime)
        {
            const double red = kColorCenter + kColorAmplitude * std::sin(totalTime);
            const double green = kColorCenter + kColorAmplitude * std::sin(totalTime + kColorPhaseStep);
            const double blue = kColorCenter + kColorAmplitude * std::sin(totalTime + kColorPhaseStep * 2.0);

            return {
                static_cast<float>(red),
                static_cast<float>(green),
                static_cast<float>(blue),
                kOpaqueAlpha };
        }
    }

    Application::Application()
        : m_window(m_config.m_title, m_config.m_width, m_config.m_height)
        , m_renderer(m_graphicsDevice, m_window.GetHandle(), m_config.m_backBufferCount)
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

        // 描画は1フレームの最後に行う
        m_renderer.Render(CalculateBackgroundColor(m_time.GetTotalTime()), m_config.m_vsync);
    }
}
