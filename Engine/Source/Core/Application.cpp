#include "Core/Application.h"
#include "Core/Log.h"

#include <string>

namespace Shakunage
{
    namespace
    {
        // ウィンドウの初期設定
        // 単元2-2で AppConfig に移し、後からエディタで変えられるようにする
        constexpr const wchar_t* kWindowTitle = L"ShakunageEngine";
        constexpr int kWindowWidth = 1280;
        constexpr int kWindowHeight = 720;
    }

    Application::Application()
        : m_window(kWindowTitle, kWindowWidth, kWindowHeight)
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
            m_window.SetTitle(std::wstring(kWindowTitle)
                + L" | FPS: "
                + std::to_wstring(m_time.GetFps()));
        }
    }
}
