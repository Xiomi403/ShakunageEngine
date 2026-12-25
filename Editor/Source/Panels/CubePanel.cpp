#include "Panels/CubePanel.h"

#include <imgui.h>

namespace Shakunage
{
    namespace
    {
        // 位置のスライダーの範囲。原点から前後左右と上下に動かせる
        constexpr float kPositionMin = -10.0f;
        constexpr float kPositionMax = 10.0f;

        // 大きさのスライダーの範囲
        constexpr float kScaleMin = 0.1f;
        constexpr float kScaleMax = 5.0f;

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
        ImGui::SliderFloat3("位置", &transform.m_position.x, kPositionMin, kPositionMax);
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
