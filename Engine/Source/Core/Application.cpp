#include "Core/Application.h"
#include "Core/Log.h"
#include "Core/PathUtil.h"

#include <DirectXMath.h>

#include <cmath>
#include <string>

namespace Shakunage
{
    Application::Application()
        : m_window(m_config.m_title, m_config.m_width, m_config.m_height)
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
        m_quadMaterial.SetLayout(m_renderer.GetMaterialLayout());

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

    AppConfig& Application::GetConfig()
    {
        return m_config;
    }

    const Time& Application::GetTime() const
    {
        return m_time;
    }

    std::span<Vertex> Application::GetQuadVertices()
    {
        return m_quadVertices;
    }

    QuadMotion& Application::GetQuadMotion()
    {
        return m_quadMotion;
    }

    Material& Application::GetQuadMaterial()
    {
        return m_quadMaterial;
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

        // シェーダーが保存し直されていたら、UI を組む前に読み込み直す
        // 先に済ませると、増えた値のスライダーがこのフレームの Material パネルにすぐ並ぶ
        UpdateShaderHotReload(m_time.GetDeltaTime());

        // UI を組む。何を組むかは、子のクラスが書き換えた OnImGui が決める
        m_imGuiLayer.BeginFrame();
        OnImGui();
        m_imGuiLayer.EndFrame();

        // 四角形を動かす。時間を進めるのは持ち主の Application だけなので、デルタタイムを渡す
        UpdateQuadMotion(m_time.GetDeltaTime());

        // 描画は1フレームの最後に行う
        // 円の上の位置は、半径 × cos が横、半径 × sin が縦。それを円の中心に足して、今の位置にする
        const float orbitX = m_quadMotion.m_orbitRadius * std::cos(m_quadMotion.m_orbitAngle);
        const float orbitY = m_quadMotion.m_orbitRadius * std::sin(m_quadMotion.m_orbitAngle);
        const DirectX::XMFLOAT2 position = { m_quadMotion.m_offset.x + orbitX, m_quadMotion.m_offset.y + orbitY };
        const ObjectConstants objectConstants{
            .m_offset = position,
            .m_scale = m_quadMotion.m_scale,
            .m_angle = m_quadMotion.m_angle,
        };
        m_renderer.Render(
            m_config.m_clearColor,
            m_config.m_vsync,
            m_quadVertices,
            kQuadIndices,
            objectConstants,
            m_quadMaterial,
            m_imGuiLayer);
    }

    void Application::UpdateQuadMotion(float deltaTime)
    {
        // 1秒に進む角度に、前のフレームからの秒数を掛けて足す
        // こうすると、FPS が高くても低くても、1秒に回る量は同じになる
        m_quadMotion.m_angle += m_quadMotion.m_spinSpeed * deltaTime;
        m_quadMotion.m_orbitAngle += m_quadMotion.m_orbitSpeed * deltaTime;

        // 足し続けると数が大きくなって float の細かさが落ちるので、-π〜π の範囲に戻す
        m_quadMotion.m_angle = DirectX::XMScalarModAngle(m_quadMotion.m_angle);
        m_quadMotion.m_orbitAngle = DirectX::XMScalarModAngle(m_quadMotion.m_orbitAngle);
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
            m_quadMaterial.SetLayout(m_renderer.GetMaterialLayout());
        }
    }
}
