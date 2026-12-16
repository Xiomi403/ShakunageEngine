#include "Panels/TrianglePanel.h"
#include "Graphics/Vertex.h"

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

    void TrianglePanel::Draw(std::span<Vertex> vertices)
    {
        ImGui::Begin("Triangle");

        // 頂点ごとに、x と y を動かすスライダーを1本ずつ並べる
        for (std::size_t i = 0; i < vertices.size(); ++i)
        {
            const std::string label = std::format("頂点 {}", i);
            ImGui::SliderFloat2(label.c_str(), &vertices[i].m_position.x, kPositionMin, kPositionMax);
        }

        ImGui::End();
    }
}
