#include "EditorApplication.h"
#include "Core/Log.h"

#include <imgui.h>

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
        // 背景色などの設定を変えるパネル
        // ImGui の最初の文字には日本語が無いので、パネルの文字は英語にする
        ImGui::Begin("Settings");
        ImGui::ColorEdit4("Clear Color", GetConfig().m_clearColor.data());
        ImGui::Checkbox("Show Demo Window", &m_isDemoWindowVisible);
        ImGui::End();

        // ImGui の機能が全部並んだ見本の窓。チェックが入っている間だけ出す
        if (m_isDemoWindowVisible)
        {
            ImGui::ShowDemoWindow(&m_isDemoWindowVisible);
        }
    }
}
