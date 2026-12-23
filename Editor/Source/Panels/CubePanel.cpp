#include "Panels/CubePanel.h"

#include <imgui.h>

namespace Shakunage
{
    namespace
    {
        // 横と縦の位置のスライダーの範囲。画面の端から端まで
        constexpr float kPositionMin = -1.0f;
        constexpr float kPositionMax = 1.0f;
        // 奥行きのスライダーの範囲。0 が一番手前、1 が一番奥で、この外は描かれない
        constexpr float kDepthMin = 0.0f;
        constexpr float kDepthMax = 1.0f;

        // 大きさのスライダーの範囲
        // 大きくしすぎると、回ったときに角が奥行きの 0〜1 からはみ出し、切れて見える
        constexpr float kScaleMin = 0.1f;
        constexpr float kScaleMax = 1.0f;

        // 角度のスライダーの範囲と表示。中ではラジアンで持ち、画面には度で出す
        constexpr float kAngleMinDegrees = -180.0f;
        constexpr float kAngleMaxDegrees = 180.0f;
        constexpr const char* kAngleFormat = "%.0f 度";
        // 回る速さのスライダーの範囲と表示。マイナスにすると逆向きに回る
        constexpr float kSpeedMinDegrees = -360.0f;
        constexpr float kSpeedMaxDegrees = 360.0f;
        constexpr const char* kSpeedFormat = "%.0f 度/秒";
    }

    void CubePanel::Draw(Transform& transform, DirectX::XMFLOAT3& spinSpeed)
    {
        ImGui::Begin("Cube");

        // 位置と大きさ
        ImGui::SliderFloat2("位置", &transform.m_position.x, kPositionMin, kPositionMax);
        ImGui::SliderFloat("奥行き", &transform.m_position.z, kDepthMin, kDepthMax);
        ImGui::SliderFloat3("大きさ", &transform.m_scale.x, kScaleMin, kScaleMax);

        ImGui::Separator();

        // 軸ごとの今の角度
        ImGui::SliderAngle("角度 X", &transform.m_rotation.x, kAngleMinDegrees, kAngleMaxDegrees, kAngleFormat);
        ImGui::SliderAngle("角度 Y", &transform.m_rotation.y, kAngleMinDegrees, kAngleMaxDegrees, kAngleFormat);
        ImGui::SliderAngle("角度 Z", &transform.m_rotation.z, kAngleMinDegrees, kAngleMaxDegrees, kAngleFormat);

        ImGui::Separator();

        // 軸ごとの回る速さ
        ImGui::SliderAngle("速さ X", &spinSpeed.x, kSpeedMinDegrees, kSpeedMaxDegrees, kSpeedFormat);
        ImGui::SliderAngle("速さ Y", &spinSpeed.y, kSpeedMinDegrees, kSpeedMaxDegrees, kSpeedFormat);
        ImGui::SliderAngle("速さ Z", &spinSpeed.z, kSpeedMinDegrees, kSpeedMaxDegrees, kSpeedFormat);

        ImGui::End();
    }
}
