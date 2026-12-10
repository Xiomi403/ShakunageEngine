#include "Core/Window.h"
#include "Core/Log.h"

#include <stdexcept>

namespace Shakunage
{
    namespace
    {
        // ウィンドウクラスの名前
        constexpr const wchar_t* kClassName = L"ShakunageWindowClass";
    }

    Window::Window(const std::wstring& title, int width, int height)
        : m_instance(GetModuleHandleW(nullptr))
    {
        //  ウィンドウクラスを Windows に登録する
        WNDCLASSEXW wc{};
        wc.cbSize        = sizeof(wc);
        wc.style         = CS_HREDRAW | CS_VREDRAW;
        wc.lpfnWndProc   = WindowProc;                                  // お知らせを受け取る関数
        wc.hInstance     = m_instance;
        wc.hCursor       = LoadCursorW(nullptr, IDC_ARROW);             // 普通の矢印カーソル
        wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
        wc.lpszClassName = kClassName;
        if (RegisterClassExW(&wc) == 0)
        {
            Log::Error("ウィンドウクラスの登録に失敗");
            throw std::runtime_error("RegisterClassExW failed");
        }

        // 中身が width x height になるよう、枠を含めた大きさを計算する
        RECT rect{ 0, 0, width, height };
        AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);

        //  設計図からウィンドウを作る
        m_hwnd = CreateWindowExW(
            0,                                      // 追加の見た目
            kClassName,                             // どの設計図から作るか
            title.c_str(),                          // タイトルバーの文字
            WS_OVERLAPPEDWINDOW,                    // 普通のウィンドウ
            CW_USEDEFAULT, CW_USEDEFAULT,           // 出す位置
            rect.right - rect.left,                 // 枠込みの幅
            rect.bottom - rect.top,                 // 枠込みの高さ
            nullptr, nullptr, m_instance, nullptr);

        if (m_hwnd == nullptr)
        {
            Log::Error("ウィンドウの作成に失敗");
            throw std::runtime_error("CreateWindowExW failed");
        }

        // 作ったウィンドウを画面に表示する
        if (IsWindow(m_hwnd))
        {
            ShowWindow(m_hwnd, SW_SHOW);
        }

        Log::Info("ウィンドウを作成（" + std::to_string(width) + "x" + std::to_string(height) + "）");
    }

    Window::~Window()
    {
        // ウィンドウがまだあれば破棄する
        if (IsWindow(m_hwnd))
        {
            DestroyWindow(m_hwnd);
        }

        UnregisterClassW(kClassName, m_instance);
        Log::Info("ウィンドウを破棄");
    }

    void Window::SetTitle(const std::wstring& title)
    {
        SetWindowTextW(m_hwnd, title.c_str());
    }

    LRESULT CALLBACK Window::WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
    {
        switch (message)
        {
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
        }

        // 自分で扱わない知らせは、Windowsに任せる
        return DefWindowProcW(hwnd, message, wParam, lParam);
    }
}
