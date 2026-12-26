#include "Core/Application.h"
#include "Core/Log.h"
#include "Core/PathUtil.h"
#include "Graphics/ModelLoader.h"

#include <DirectXMath.h>

#include <string>

namespace Shakunage
{
    namespace
    {
        // 最初に出すモデル。exe の横の Assets の中の、このフォルダとファイル
        constexpr const wchar_t* kModelFolderName = L"Models";
        constexpr const wchar_t* kModelFileName = L"Suzanne.fbx";
    }

    Application::Application()
        : m_window(m_config.m_title, m_config.m_width, m_config.m_height)
        , m_input(m_window.GetHandle())
        , m_modelMesh(m_graphicsDevice, ModelLoader::Load(GetAssetDirectory() / kModelFolderName / kModelFileName))
        , m_renderer(m_graphicsDevice, m_window.GetHandle(), m_config.m_backBufferCount)
        , m_imGuiLayer(
            m_graphicsDevice,
            m_window.GetHandle(),
            m_config.m_backBufferCount,
            m_config.m_fontPath,
            m_config.m_fontSize)
        , m_shaderWatcher(GetShaderDirectory())
    {
        // マテリアルの値の一覧を、最初のシェーダーに合わせる
        m_cubeMaterial.SetLayout(m_renderer.GetMaterialLayout());

        Log::Info("Application を作成");
    }

    Application::~Application()
    {
        Log::Info("Application を破棄");
    }

    void Application::Run()
    {
        Log::Info("ゲームループ開始");

        while (true)
        {
            if (!ProcessMessages())
            {
                break;
            }

            Update();
        }

        Log::Info("ゲームループ終了（"
            + std::to_string(m_time.GetFrameCount())
            + " フレーム／"
            + std::to_string(m_time.GetTotalTime())
            + " 秒）");
    }

    void Application::OnImGui()
    {
        // エンジンだけのときは、パネルを何も組まない
    }

    void Application::OnUpdate([[maybe_unused]] float deltaTime)
    {
        // エンジンだけのときは、何もしない
    }

    AppConfig& Application::GetConfig()
    {
        return m_config;
    }

    const Time& Application::GetTime() const
    {
        return m_time;
    }

    const Input& Application::GetInput() const
    {
        return m_input;
    }

    bool Application::IsUiUsingInput() const
    {
        return m_imGuiLayer.IsUsingInput();
    }

    Camera& Application::GetCamera()
    {
        return m_camera;
    }

    DirectionalLight& Application::GetLight()
    {
        return m_light;
    }

    Transform& Application::GetCubeTransform()
    {
        return m_cubeTransform;
    }

    DirectX::XMFLOAT3& Application::GetCubeSpinSpeed()
    {
        return m_cubeSpinSpeed;
    }

    Material& Application::GetCubeMaterial()
    {
        return m_cubeMaterial;
    }

    bool Application::ProcessMessages()
    {
        MSG message{};

        // 届いている知らせがある間だけ取り出し、なくなったらすぐゲームの処理に戻る
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE))
        {
            if (message.message == WM_QUIT)
            {
                return false;
            }

            TranslateMessage(&message);
            DispatchMessageW(&message);
        }

        return true;
    }

    void Application::Update()
    {
        m_time.Tick();

        // タイトルの書き換えは重いので、FPS が確定したフレームだけ行う
        if (m_time.IsFpsUpdated())
        {
            m_window.SetTitle(m_config.m_title
                + L" | FPS: "
                + std::to_wstring(m_time.GetFps()));
        }

        // 最小化されている間は画面が見えないので、描かない
        if (m_window.IsMinimized())
        {
            return;
        }

        // 大きさが変わっていたら、描く前に画面を作り直す
        if (m_window.IsResized())
        {
            m_renderer.Resize(
                static_cast<UINT>(m_window.GetWidth()),
                static_cast<UINT>(m_window.GetHeight()));
            m_window.ResetResized();
        }

        // マウスが動いた量を測り直す。入力を使う処理より先に済ませる
        m_input.Update();

        // シェーダーが保存し直されていたら、UI を組む前に読み込み直す
        // 先に済ませると、増えた値のスライダーがこのフレームの Material パネルにすぐ並ぶ
        UpdateShaderHotReload(m_time.GetDeltaTime());

        // UI を組む。何を組むかは、子のクラスが書き換えた OnImGui が決める
        m_imGuiLayer.BeginFrame();
        OnImGui();
        m_imGuiLayer.EndFrame();

        // UI が入力を使っているかが決まった後に、子のクラスの処理を呼ぶ
        OnUpdate(m_time.GetDeltaTime());

        // 立方体を回す。時間を進めるのは持ち主の Application だけなので、デルタタイムを渡す
        UpdateCubeRotation(m_time.GetDeltaTime());

        // 計算用の行列を、しまう用の型に写して GPU に渡せるようにする
        ObjectConstants objectConstants;
        DirectX::XMStoreFloat4x4(&objectConstants.m_world, m_cubeTransform.CalculateWorldMatrix());
        DirectX::XMStoreFloat4x4(&objectConstants.m_normalMatrix, m_cubeTransform.CalculateNormalMatrix());

        // 描画は1フレームの最後に行う
        m_renderer.Render(
            m_config.m_clearColor,
            m_config.m_vsync,
            m_camera,
            m_light,
            m_modelMesh,
            objectConstants,
            m_cubeMaterial,
            m_imGuiLayer);
    }

    void Application::UpdateCubeRotation(float deltaTime)
    {
        // 軸ごとに、1秒に回る角度へ前のフレームからの秒数を掛けて足す
        // 足し続けると数が大きくなって float の細かさが落ちるので、-π〜π の範囲に戻す
        DirectX::XMFLOAT3& rotation = m_cubeTransform.m_rotation;
        rotation.x = DirectX::XMScalarModAngle(rotation.x + m_cubeSpinSpeed.x * deltaTime);
        rotation.y = DirectX::XMScalarModAngle(rotation.y + m_cubeSpinSpeed.y * deltaTime);
        rotation.z = DirectX::XMScalarModAngle(rotation.z + m_cubeSpinSpeed.z * deltaTime);
    }

    void Application::UpdateShaderHotReload(float deltaTime)
    {
        // 保存し直されていなければ何もしない
        if (!m_shaderWatcher.Update(deltaTime))
        {
            return;
        }

        // 読み込み直せたときだけ、マテリアルの値の一覧を新しいシェーダーに合わせる
        // 失敗したときは前のシェーダーのままなので、一覧もそのままにする
        if (m_renderer.ReloadShaders())
        {
            m_cubeMaterial.SetLayout(m_renderer.GetMaterialLayout());
        }
    }
}
