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

        // 大きさが変わったという印を消す。Application が作り直しを済ませたら呼ぶ
        void ResetResized();

        // 作ったウィンドウを表す番号を返す
        HWND GetHandle() const;

        // 今の中身の幅と高さを返す
        int GetWidth() const;
        int GetHeight() const;
        // 前に ResetResized を呼んでから、大きさが変わったかどうかを返す
        bool IsResized() const;
        // 最小化されているかどうかを返す
        bool IsMinimized() const;

    private:
        // Windows から届く知らせを受け取る関数
        static LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);

        // WM_SIZE が届いたときに呼ばれ、新しい大きさと最小化の状態を覚える
        void OnSize(WPARAM wParam, LPARAM lParam);

        // このプログラム自身を表す番号と、作ったウィンドウを表す番号
        HINSTANCE m_instance = nullptr;
        HWND m_hwnd = nullptr;

        // 今の中身の幅と高さ。最初の値は引数で決まるので、コンストラクタの初期化子リストで入れる
        int m_width;
        int m_height;
        // 大きさが変わったことを、Application が受け取るまで覚えておく
        bool m_isResized = false;
        // 最小化されている間は true
        bool m_isMinimized = false;
    };
}
