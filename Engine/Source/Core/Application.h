#pragma once

#include "Core/AppConfig.h"
#include "Core/Time.h"
#include "Core/Transform.h"
#include "Core/Window.h"
#include "Graphics/GraphicsDevice.h"
#include "Graphics/Material.h"
#include "Graphics/Renderer.h"
#include "Graphics/ShaderWatcher.h"
#include "UI/ImGuiLayer.h"

#include <DirectXMath.h>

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

        // 立方体の位置・回転・大きさを返す。子のクラスがパネルから動かすときに使う
        Transform& GetCubeTransform();
        // 立方体が軸ごとに1秒に回る角度を返す。子のクラスがパネルから変えるときに使う
        DirectX::XMFLOAT3& GetCubeSpinSpeed();
        // 立方体のマテリアルを返す。子のクラスがパネルから値を変えるときに使う
        Material& GetCubeMaterial();

    private:
        // 届いている知らせをすべて処理する。終了の知らせが来たら false を返す
        bool ProcessMessages();

        // 1フレーム分の仕事をする
        void Update();
        // 立方体の回転の角度を、deltaTime 秒ぶん進める
        void UpdateCubeRotation(float deltaTime);
        // シェーダーが保存し直されていたら読み込み直し、マテリアルの値の一覧を新しいシェーダーに合わせる
        void UpdateShaderHotReload(float deltaTime);

        // メンバは宣言した順に作られ、逆の順に片付けられる
        // 設定は、ほかのメンバを作るときに読むので一番先に置く
        // 立方体の Transform・回る速さ・マテリアルも、ほかのメンバに頼らない値なので設定の次に置く。7-1 で GameObject に移すまでの仮の置き場
        // Renderer はウィンドウとデバイスを使って作るので、その後に置く
        // ImGui はウィンドウとデバイスを使って作る。片付ける前に自分で GPU を待つので、Renderer の後でよい
        // シェーダーの見張り役は、保存に気付いたら Renderer に読み込み直しを頼むので、Renderer の後に置く
        // Time は作られた瞬間から測り始めるので、最初のデルタタイムに準備の時間が混ざらないよう最後に置く
        AppConfig m_config;
        Transform m_cubeTransform = {
            .m_position = { 0.0f, 0.0f, 0.5f },
            .m_rotation = { DirectX::XMConvertToRadians(-30.0f), 0.0f, 0.0f },
            .m_scale = { 0.5f, 0.5f, 0.5f },
        };
        DirectX::XMFLOAT3 m_cubeSpinSpeed = { 0.0f, DirectX::XMConvertToRadians(45.0f), 0.0f };
        Material m_cubeMaterial;
        Window m_window;
        GraphicsDevice m_graphicsDevice;
        Renderer m_renderer;
        ImGuiLayer m_imGuiLayer;
        ShaderWatcher m_shaderWatcher;
        Time m_time;
    };
}
