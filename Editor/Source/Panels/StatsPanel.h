#pragma once

namespace Shakunage
{
    class Time;
    struct AppConfig;

    // FPS などの速さを見せ、VSync を切り替えるパネル
    class StatsPanel
    {
    public:
        // パネルを組む。時間は見るだけ、設定は VSync を切り替えるので書き換えられる形で受け取る
        void Draw(const Time& time, AppConfig& config);
    };
}
