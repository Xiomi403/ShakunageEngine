#include "Panels/QuadPanel.h"

#include <imgui.h>

#include <cstddef>
#include <format>
#include <string>

namespace Shakunage
{
    namespace
    {
        // スライダーで動かせる範囲。画面の座標は端から端まで -1〜1 なので、その範囲にする
        constexpr float kPositionMin = -1.0f;
        constexpr float kPositionMax = 1.0f;
    }

    void QuadPanel::Draw(std::span<Vertex> vertices, DirectX::XMFLOAT2& offset)
    {
        ImGui::Begin("Quad");

        // 四角形全体を動かすスライダー
        ImGui::SliderFloat2("移動", &offset.x, kPositionMin, kPositionMax);

        ImGui::Separator();

        // 頂点ごとに、位置のスライダーと色のピッカーを1つずつ並べる
        for (std::size_t i = 0; i < vertices.size(); ++i)
        {
            const std::string positionLabel = std::format("頂点 {}", i);
            const std::string colorLabel = std::format("色 {}", i);
            ImGui::SliderFloat2(positionLabel.c_str(), &vertices[i].m_position.x, kPositionMin, kPositionMax);
            ImGui::ColorEdit4(colorLabel.c_str(), &vertices[i].m_color.x);
        }

        ImGui::End();
    }
}
