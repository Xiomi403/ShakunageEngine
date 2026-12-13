#pragma once

#include "Core/Time.h"
#include "Core/Window.h"
#include "Graphics/GraphicsDevice.h"

namespace Shakunage
{
    // エンジン全体の本体。ウィンドウ・描画・時間を持ち、ゲームループを回す
    class Application
    {
    public:
        Application();
        ~Application();

        Application(const Application&) = delete;
        Application& operator=(const Application&) = delete;

        // ゲームループを回す。ウィンドウが閉じられたら戻ってくる
        void Run();

    private:
        // 届いている知らせをすべて処理する。終了の知らせが来たら false を返す
        bool ProcessMessages();

        // 1フレーム分の仕事をする
        void Update();

        // メンバは宣言した順に作られ、逆の順に片付けられる
        // デバイスはウィンドウの後に作る
        // Time は作られた瞬間から測り始めるので、最初のデルタタイムに準備の時間が混ざらないよう最後に置く
        Window m_window;
        GraphicsDevice m_graphicsDevice;
        Time m_time;
    };
}
