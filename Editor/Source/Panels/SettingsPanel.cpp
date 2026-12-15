#include "Panels/SettingsPanel.h"
#include "Core/AppConfig.h"

#include <imgui.h>

namespace Shakunage
{
    void SettingsPanel::Draw(AppConfig& config)
    {
        // 背景色を変えるカラーピッカーと、見本の窓を出すチェックボックスを並べる
        ImGui::Begin("Settings");
        ImGui::ColorEdit4("背景色", config.m_clearColor.data());
        ImGui::Checkbox("ImGui の見本を表示", &m_isDemoWindowVisible);
        ImGui::End();

        // ImGui の機能が全部並んだ見本の窓。チェックが入っている間だけ出す
        if (m_isDemoWindowVisible)
        {
            ImGui::ShowDemoWindow(&m_isDemoWindowVisible);
        }
    }
}
