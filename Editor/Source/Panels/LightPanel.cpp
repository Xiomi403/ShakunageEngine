#include "Panels/LightPanel.h"

#include <imgui.h>

namespace Shakunage
{
    namespace
    {
        // 上下の向きのスライダーの範囲。90 度で真下、-90 度で真上に進む光になる
        constexpr float kPitchMinDegrees = -90.0f;
        constexpr float kPitchMaxDegrees = 90.0f;
        // 左右の向きのスライダーの範囲
        constexpr float kYawMinDegrees = -180.0f;
        constexpr float kYawMaxDegrees = 180.0f;
        // 角度の表示。中ではラジアンで持ち、画面には度で出す
        constexpr const char* kAngleFormat = "%.0f 度";

        // 強さのスライダーの範囲。0 で光が消える
        constexpr float kIntensityMin = 0.0f;
        constexpr float kIntensityMax = 3.0f;
        // 環境光のスライダーの範囲。0 で、光の当たらない面が真っ黒になる
        constexpr float kAmbientMin = 0.0f;
        constexpr float kAmbientMax = 1.0f;
    }

    void LightPanel::Draw(DirectionalLight& light)
    {
        ImGui::Begin("Light");

        // 光の向き
        ImGui::SliderAngle("向き 上下", &light.m_pitch, kPitchMinDegrees, kPitchMaxDegrees, kAngleFormat);
        ImGui::SliderAngle("向き 左右", &light.m_yaw, kYawMinDegrees, kYawMaxDegrees, kAngleFormat);

        ImGui::Separator();

        // 光の色と強さ
        ImGui::ColorEdit3("色", &light.m_color.x);
        ImGui::SliderFloat("強さ", &light.m_intensity, kIntensityMin, kIntensityMax);

        ImGui::Separator();

        // 光が当たらない面の明るさ
        ImGui::SliderFloat("環境光", &light.m_ambient, kAmbientMin, kAmbientMax);

        ImGui::End();
    }
}
