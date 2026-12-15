#pragma once

#include "Core/AppConfig.h"
#include "Core/Time.h"
#include "Core/Window.h"
#include "Graphics/GraphicsDevice.h"
#include "Graphics/Renderer.h"
#include "UI/ImGuiLayer.h"

namespace Shakunage
{
    // エンジン全体の本体。ウィンドウ・描画・時間を持ち、ゲームループを回す
    // エディタなどは、このクラスを継承して OnImGui を書き換え、自分のパネルを組む
    class Application
    {
    public:
        Application();
        // 継承して使うので、子の片付けも呼ばれるように virtual にする
        virtual ~Application();

        Application(const Application&) = delete;
        Application& operator=(const Application&) = delete;

        // ゲームループを回す。ウィンドウが閉じられたら戻ってくる
        void Run();

    protected:
        // 毎フレーム、UI を組む間に呼ばれる。エンジンだけのときは何も組まない
        virtual void OnImGui();

        // 設定を返す。子のクラスがパネルから値を変えるときに使う
        AppConfig& GetConfig();

        // 時間を返す。子のクラスは見るだけで、時間を進めることはできない
        const Time& GetTime() const;

    private:
        // 届いている知らせをすべて処理する。終了の知らせが来たら false を返す
        bool ProcessMessages();

        // 1フレーム分の仕事をする
        void Update();

        // メンバは宣言した順に作られ、逆の順に片付けられる
        // 設定は、ほかのメンバを作るときに読むので一番先に置く
        // Renderer はウィンドウとデバイスを使って作るので、その後に置く
        // ImGui はウィンドウとデバイスを使って作る。片付ける前に自分で GPU を待つので、Renderer の後でよい
        // Time は作られた瞬間から測り始めるので、最初のデルタタイムに準備の時間が混ざらないよう最後に置く
        AppConfig m_config;
        Window m_window;
        GraphicsDevice m_graphicsDevice;
        Renderer m_renderer;
        ImGuiLayer m_imGuiLayer;
        Time m_time;
    };
}
