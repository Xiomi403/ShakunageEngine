#pragma once

#include "Core/AppConfig.h"
#include "Core/QuadMotion.h"
#include "Core/Time.h"
#include "Core/Window.h"
#include "Graphics/GraphicsDevice.h"
#include "Graphics/Material.h"
#include "Graphics/Renderer.h"
#include "Graphics/ShaderWatcher.h"
#include "Graphics/Vertex.h"
#include "UI/ImGuiLayer.h"

#include <array>
#include <cstdint>
#include <span>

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

        // 四角形の頂点を返す。子のクラスがパネルから位置や色を変えるときに使う
        std::span<Vertex> GetQuadVertices();
        // 四角形の位置と動き方を返す。子のクラスがパネルから動かすときに使う
        QuadMotion& GetQuadMotion();
        // 四角形のマテリアルを返す。子のクラスがパネルから値を変えるときに使う
        Material& GetQuadMaterial();

    private:
        // 届いている知らせをすべて処理する。終了の知らせが来たら false を返す
        bool ProcessMessages();

        // 1フレーム分の仕事をする
        void Update();
        // 四角形の角度と円の上の角度を、deltaTime 秒ぶん進める
        void UpdateQuadMotion(float deltaTime);
        // シェーダーが保存し直されていたら読み込み直し、マテリアルの値の一覧を新しいシェーダーに合わせる
        void UpdateShaderHotReload(float deltaTime);

        // 四角形を三角形2つに分ける、頂点を使う順番。形が変わらないので定数にする
        // 0, 1, 2 で右上の三角形、0, 2, 3 で左下の三角形
        static constexpr std::array<std::uint16_t, 6> kQuadIndices = { 0, 1, 2, 0, 2, 3 };

        // メンバは宣言した順に作られ、逆の順に片付けられる
        // 設定は、ほかのメンバを作るときに読むので一番先に置く
        // 四角形の頂点・動き・マテリアルも、ほかのメンバに頼らない値なので設定の次に置く。7-1 で GameObject に移すまでの仮の置き場
        // Renderer はウィンドウとデバイスを使って作るので、その後に置く
        // ImGui はウィンドウとデバイスを使って作る。片付ける前に自分で GPU を待つので、Renderer の後でよい
        // シェーダーの見張り役は、保存に気付いたら Renderer に読み込み直しを頼むので、Renderer の後に置く
        // Time は作られた瞬間から測り始めるので、最初のデルタタイムに準備の時間が混ざらないよう最後に置く
        AppConfig m_config;
        std::array<Vertex, 4> m_quadVertices = {
            Vertex{ { -0.5f, 0.5f, 0.0f }, { 1.0f, 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f } },
            Vertex{ { 0.5f, 0.5f, 0.0f }, { 0.0f, 1.0f, 0.0f, 1.0f }, { 1.0f, 0.0f } },
            Vertex{ { 0.5f, -0.5f, 0.0f }, { 0.0f, 0.0f, 1.0f, 1.0f }, { 1.0f, 1.0f } },
            Vertex{ { -0.5f, -0.5f, 0.0f }, { 1.0f, 1.0f, 0.0f, 1.0f }, { 0.0f, 1.0f } }
        };
        QuadMotion m_quadMotion;
        Material m_quadMaterial;
        Window m_window;
        GraphicsDevice m_graphicsDevice;
        Renderer m_renderer;
        ImGuiLayer m_imGuiLayer;
        ShaderWatcher m_shaderWatcher;
        Time m_time;
    };
}
