#include "Core/Application.h"
#include "Core/Log.h"

#include <string>

namespace Shakunage
{
    Application::Application() :
        m_window(L"ShakunageEngine", 1280, 720)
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

        Log::Info("ゲームループ終了（" + std::to_string(m_frameCount) + " フレーム）");
    }

    bool Application::ProcessMessages()
    {
        MSG msg{};

        // 届いている知らせがある間だけ取り出す。無ければすぐ次へ進む（待たない）
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
            {
                return false;
            }

            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }

        return true;
    }

    void Application::Update()
    {
        ++m_frameCount;

        // タイトルバーにフレーム数を表示する
        m_window.SetTitle(L"ShakunageEngine | Frame: " + std::to_wstring(m_frameCount));
    }
}
