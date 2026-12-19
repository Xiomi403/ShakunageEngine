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

        // 大きさのスライダーの範囲。1 で元の大きさ、0 に近づくほど小さくなる
        // 0 にすると見えなくなり、マイナスにすると裏返るので、少しだけ残す
        constexpr float kScaleMin = 0.1f;
        constexpr float kScaleMax = 2.0f;

        // 角度のスライダーの範囲と表示。中ではラジアンで持ち、画面には度で出す
        constexpr float kAngleMinDegrees = -180.0f;
        constexpr float kAngleMaxDegrees = 180.0f;
        constexpr const char* kAngleFormat = "%.0f 度";
        // 回る速さのスライダーの範囲と表示。マイナスにすると逆向きに回る
        constexpr float kSpeedMinDegrees = -360.0f;
        constexpr float kSpeedMaxDegrees = 360.0f;
        constexpr const char* kSpeedFormat = "%.0f 度/秒";
        // 円の半径のスライダーの範囲。0 なら円を描かずにその場で回る
        constexpr float kOrbitRadiusMin = 0.0f;
        constexpr float kOrbitRadiusMax = 0.5f;
    }

    void QuadPanel::Draw(std::span<Vertex> vertices, QuadMotion& motion)
    {
        ImGui::Begin("Quad");

        // 円の中心の位置
        ImGui::SliderFloat2("中心", &motion.m_offset.x, kPositionMin, kPositionMax);

        // 縦と横の大きさの倍率
        ImGui::SliderFloat2("大きさ", &motion.m_scale.x, kScaleMin, kScaleMax);

        // その場で回る角度と速さ。SliderAngle は、中のラジアンを度に直して表示する
        ImGui::SliderAngle("角度", &motion.m_angle, kAngleMinDegrees, kAngleMaxDegrees, kAngleFormat);
        ImGui::SliderAngle("回る速さ", &motion.m_spinSpeed, kSpeedMinDegrees, kSpeedMaxDegrees, kSpeedFormat);

        // 円を描いて動くときの、半径・円の上の角度・速さ
        ImGui::SliderFloat("円の半径", &motion.m_orbitRadius, kOrbitRadiusMin, kOrbitRadiusMax);
        ImGui::SliderAngle("円の上の角度", &motion.m_orbitAngle, kAngleMinDegrees, kAngleMaxDegrees, kAngleFormat);
        ImGui::SliderAngle("円を回る速さ", &motion.m_orbitSpeed, kSpeedMinDegrees, kSpeedMaxDegrees, kSpeedFormat);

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
