#pragma once

// Windows.h から使わない部分を省き、min と max が標準ライブラリとぶつかるのを防ぐ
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
    // Windows のウィンドウを作って表示し、寿命が尽きたら破棄するクラス
    class Window
    {
    public:
        // 中身の大きさが width と height になるウィンドウを作って表示する
        Window(const std::wstring& title, int width, int height);
        ~Window();

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

        // タイトルバーの文字を変える
        void SetTitle(const std::wstring& title);

        // 作ったウィンドウを表す番号を返す
        HWND GetHandle() const;

    private:
        // Windows から届く知らせを受け取る関数
        static LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);

        // このプログラム自身を表す番号と、作ったウィンドウを表す番号
        HINSTANCE m_instance = nullptr;
        HWND m_hwnd = nullptr;
    };
}
