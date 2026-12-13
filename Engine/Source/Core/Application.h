#pragma once

#include "Core/Window.h"
#include "Core/Time.h"
#include "Graphics/GraphicsDevice.h"

namespace Shakunage
{
    // エンジン全体の「本体」。ウィンドウを持ち、ゲームループを回す
    class Application
    {
    public:
        // コンストラクタ
        Application();
        // デストラクタ
        ~Application();
        // コピーは禁止する（Window と同じく、1つしかないものを持つため）
        Application(const Application&) = delete;
        Application& operator=(const Application&) = delete;

        // ゲームループを回す。ウィンドウが閉じられたら戻ってくる
        void Run();

    private:
        // 届いている知らせを全部処理する。終了の知らせ（WM_QUIT）が来たら false を返す
        bool ProcessMessages();
        // 1フレーム分の仕事
        void Update();

        // ウィンドウクラス
        Window m_window;
        // グラフィックデバイスクラス
        GraphicsDevice m_graphicsDevice;
        // タイマークラス
        Time m_time;
    };
}
