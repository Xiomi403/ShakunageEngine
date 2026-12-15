#pragma once

namespace Shakunage
{
    struct AppConfig;

    // 背景色などの設定を変えるパネル。ImGui の見本の窓の出し入れも受け持つ
    class SettingsPanel
    {
    public:
        // パネルを組む。毎フレーム、OnImGui の中で呼ぶ
        void Draw(AppConfig& config);

    private:
        // ImGui の見本の窓を出しているか
        bool m_isDemoWindowVisible = false;
    };
}
