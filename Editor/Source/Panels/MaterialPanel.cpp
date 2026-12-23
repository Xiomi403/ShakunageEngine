#include "Panels/MaterialPanel.h"

#include <imgui.h>

namespace Shakunage
{
    namespace
    {
        // DragFloat をマウスで1ピクセル動かしたときに変わる量
        constexpr float kDragSpeed = 0.01f;

        // シェーダーにマテリアルの値が無いときに出す文
        constexpr const char* kNoPropertiesMessage = "シェーダーに cbuffer MaterialConstants がありません";
    }

    void MaterialPanel::Draw(Material& material)
    {
        ImGui::Begin("Material");

        // シェーダーに値が無いときは、そのことだけ出す
        if (material.GetLayout().m_properties.empty())
        {
            ImGui::TextUnformatted(kNoPropertiesMessage);
            ImGui::End();
            return;
        }

        // シェーダーにある値を、型に合った部品で1つずつ並べる
        for (const MaterialProperty& property : material.GetLayout().m_properties)
        {
            float* value = material.GetValue(property);
            const char* label = property.m_name.c_str();
            switch (property.m_type)
            {
            case MaterialPropertyType::Float:
                ImGui::DragFloat(label, value, kDragSpeed);
                break;
            case MaterialPropertyType::Float2:
                ImGui::DragFloat2(label, value, kDragSpeed);
                break;
            case MaterialPropertyType::Float3:
                ImGui::DragFloat3(label, value, kDragSpeed);
                break;
            case MaterialPropertyType::Float4:
                ImGui::ColorEdit4(label, value);
                break;
            }
        }

        ImGui::End();
    }
}
