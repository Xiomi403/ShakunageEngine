#include "EditorApplication.h"
#include "EditorCameraController.h"
#include "Core/Log.h"

namespace Shakunage
{
    EditorApplication::EditorApplication()
    {
        Log::Info("EditorApplication を作成");
    }

    EditorApplication::~EditorApplication()
    {
        Log::Info("EditorApplication を破棄");
    }

    void EditorApplication::OnImGui()
    {
        // パネルを1つずつ組む。どのパネルも毎フレーム組み直す
        m_settingsPanel.Draw(GetConfig());
        m_statsPanel.Draw(GetTime(), GetConfig());
        m_consolePanel.Draw();
        m_cubePanel.Draw(GetCubeTransform(), GetCubeSpinSpeed());
        m_materialPanel.Draw(GetCubeMaterial());
        m_lightPanel.Draw(GetLight());
    }

    void EditorApplication::OnUpdate(float deltaTime)
    {
        // パネルを操作している間は、カメラを動かさない
        if (IsUiUsingInput())
        {
            return;
        }

        EditorCameraController::Update(GetInput(), deltaTime, GetCamera());
    }
}
