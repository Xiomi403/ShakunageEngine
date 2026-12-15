#include "Panels/StatsPanel.h"
#include "Core/AppConfig.h"
#include "Core/Time.h"

#include <imgui.h>

namespace Shakunage
{
    namespace
    {
        // 秒をミリ秒に直すときに掛ける数
        constexpr float kMillisecondsPerSecond = 1000.0f;

        // 今のビルドの種類。Debug ビルドだけデバッグレイヤーが有効になり、FPS が大きく下がる
#ifdef _DEBUG
        constexpr const char* kBuildName = "Debug（デバッグレイヤー有効）";
#else
        constexpr const char* kBuildName = "Release";
#endif
    }

    void StatsPanel::Draw(const Time& time, AppConfig& config)
    {
        ImGui::Begin("Stats");

        // FPS と、1フレームにかかった時間を並べる
        const int fps = time.GetFps();
        ImGui::Text("FPS: %d", fps);

        // フレーム時間は FPS から求めた1秒間の平均にする。毎フレームのデルタタイムは揺れが大きく、文字がちらついて読めないため
        // 起動して最初の1秒は FPS がまだ 0 なので、割り算をしない
        if (fps > 0)
        {
            ImGui::Text("フレーム時間: %.3f ms", kMillisecondsPerSecond / static_cast<float>(fps));
        }

        ImGui::Text("ビルド: %s", kBuildName);

        // 線で区切ってから、VSync のチェックボックスを置く
        ImGui::Separator();
        ImGui::Checkbox("VSync", &config.m_vsync);

        ImGui::End();
    }
}
