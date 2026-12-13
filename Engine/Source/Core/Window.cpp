#include "Core/Window.h"
#include "Core/Log.h"

#include <stdexcept>

namespace Shakunage
{
    namespace
    {
        // Windows に登録するウィンドウクラスの名前
        constexpr const wchar_t* kClassName = L"ShakunageWindowClass";

        // 枠・タイトルバー・最大化ボタンなどが付いた、普通のウィンドウの見た目
        constexpr DWORD kWindowStyle = WS_OVERLAPPEDWINDOW;
    }

    Window::Window(const std::wstring& title, int width, int height)
        : m_instance(GetModuleHandleW(nullptr))
    {
        // ウィンドウクラスを Windows に登録する
        // 知らせを受け取る関数に WindowProc、カーソルに普通の矢印、背景にシステムのウィンドウ色を指定する
        WNDCLASSEXW windowClass{};
        windowClass.cbSize = sizeof(windowClass);
        windowClass.style = CS_HREDRAW | CS_VREDRAW;
        windowClass.lpfnWndProc = WindowProc;
        windowClass.hInstance = m_instance;
        windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        windowClass.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
        windowClass.lpszClassName = kClassName;

        if (RegisterClassExW(&windowClass) == 0)
        {
            Log::Error("ウィンドウクラスの登録に失敗");
            throw std::runtime_error("RegisterClassExW failed");
        }

        // 中身が width と height になるように、枠を含めた大きさを計算する
        RECT rect{ 0, 0, width, height };
        AdjustWindowRect(&rect, kWindowStyle, FALSE);

        const int windowWidth = rect.right - rect.left;
        const int windowHeight = rect.bottom - rect.top;

        // 登録したウィンドウクラスからウィンドウを作る
        // 出す位置は Windows に任せ、親ウィンドウとメニューは持たない
        m_hwnd = CreateWindowExW(
            0,
            kClassName,
            title.c_str(),
            kWindowStyle,
            CW_USEDEFAULT,
            CW_USEDEFAULT,
            windowWidth,
            windowHeight,
            nullptr,
            nullptr,
            m_instance,
            nullptr);

        if (m_hwnd == nullptr)
        {
            Log::Error("ウィンドウの作成に失敗");
            throw std::runtime_error("CreateWindowExW failed");
        }

        ShowWindow(m_hwnd, SW_SHOW);

        Log::Info("ウィンドウを作成（"
            + std::to_string(width)
            + "x"
            + std::to_string(height)
            + "）");
    }

    Window::~Window()
    {
        // ✕ボタンで閉じられた後は、もう破棄されているので確かめてから破棄する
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

    HWND Window::GetHandle() const
    {
        return m_hwnd;
    }

    LRESULT CALLBACK Window::WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
    {
        switch (message)
        {
        // ウィンドウが破棄されたら、ゲームループに終了の知らせを送る
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
        }

        // 自分で扱わない知らせは、Windows に任せる
        return DefWindowProcW(hwnd, message, wParam, lParam);
    }
}
