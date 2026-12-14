#include "Core/Window.h"
#include "Core/Log.h"

#include <stdexcept>

// ImGui の Win32 のつなぎが用意している、知らせを受け取る関数
// ヘッダには Windows.h に頼らないよう書かれていないので、ここで宣言する
extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);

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
        , m_width(width)
        , m_height(height)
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
        // 最後に自分自身の住所を渡し、WindowProc からこの Window を見つけられるようにする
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
            this);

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

    void Window::ResetResized()
    {
        m_isResized = false;
    }

    HWND Window::GetHandle() const
    {
        return m_hwnd;
    }

    int Window::GetWidth() const
    {
        return m_width;
    }

    int Window::GetHeight() const
    {
        return m_height;
    }

    bool Window::IsResized() const
    {
        return m_isResized;
    }

    bool Window::IsMinimized() const
    {
        return m_isMinimized;
    }

    LRESULT CALLBACK Window::WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
    {
        // マウス・キーボードの知らせを先に ImGui に渡す
        // ImGui が使い切った知らせは、ここで終える
        if (ImGui_ImplWin32_WndProcHandler(hwnd, message, wParam, lParam))
        {
            return TRUE;
        }

        // 作られたときの最初の知らせで、CreateWindowExW に渡した Window の住所をウィンドウに覚えさせる
        if (message == WM_NCCREATE)
        {
            const CREATESTRUCTW* createStruct = reinterpret_cast<const CREATESTRUCTW*>(lParam);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(createStruct->lpCreateParams));
        }

        // 覚えさせた住所から、この知らせを受け取る Window を取り出す
        // WM_NCCREATE より前の知らせでは、まだ何も覚えていないので nullptr になる
        Window* const window = reinterpret_cast<Window*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));

        switch (message)
        {
        // 大きさが変わったら、Window に新しい大きさを覚えさせる
        case WM_SIZE:
            if (window != nullptr)
            {
                window->OnSize(wParam, lParam);
            }
            return 0;
        // ウィンドウが破棄されたら、ゲームループに終了の知らせを送る
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
        }

        // 自分で扱わない知らせは、Windows に任せる
        return DefWindowProcW(hwnd, message, wParam, lParam);
    }

    void Window::OnSize(WPARAM wParam, LPARAM lParam)
    {
        // 最小化されると幅と高さが 0 で届くので、印だけ付けて大きさは覚え直さない
        if (wParam == SIZE_MINIMIZED)
        {
            m_isMinimized = true;
            return;
        }

        m_isMinimized = false;

        // lParam の下半分に幅、上半分に高さが入っている
        const int width = LOWORD(lParam);
        const int height = HIWORD(lParam);

        // 最小化から戻したときなど、大きさが同じなら作り直さなくてよい
        if (width == m_width && height == m_height)
        {
            return;
        }

        m_width = width;
        m_height = height;
        m_isResized = true;
    }
}
