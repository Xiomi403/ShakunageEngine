#pragma once

// Windows.h から使わない部分を省く／min・max の衝突を防ぐ（Log.cpp と同じ設定）
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <string>

namespace Shakunage
{
    class Window
    {
    public:
        Window(const std::wstring& title, int width, int height);
        ~Window();

        // コピーは禁止する
        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

        // 作ったウィンドウのハンドル
        HWND GetHandle() const { return m_hwnd; }

        // タイトルバーの文字を変える
        void SetTitle(const std::wstring& title);

    private:
        // Windows から届く知らせを受け取る関数
        static LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);

        HINSTANCE m_instance = nullptr;  // このプログラム自身を表す番号
        HWND      m_hwnd     = nullptr;  // 作ったウィンドウを表す番号（ハンドル）
    };
}
