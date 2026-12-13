#pragma once

#include "Core/FpsCounter.h"

#include <chrono>

namespace Shakunage
{
    // フレームごとの経過時間と起動からの合計時間を測り、FPS の計測も受け持つクラス
    class Time
    {
    public:
        Time();
        ~Time();

        Time(const Time&) = delete;
        Time& operator=(const Time&) = delete;

        // 毎フレーム1回呼び、デルタタイムと合計時間を更新して FpsCounter も進める
        void Tick();

        float GetDeltaTime() const;
        double GetTotalTime() const;

        // FpsCounter の値をそのまま返す
        int GetFps() const;
        bool IsFpsUpdated() const;
        unsigned long long GetFrameCount() const;

    private:
        // 前回 Tick したときの時刻と、そこから求めた秒単位の時間
        std::chrono::steady_clock::time_point m_lastTime = std::chrono::steady_clock::now();
        float m_deltaTime = 0.0f;
        double m_totalTime = 0.0;

        // FPS を数えるクラス
        FpsCounter m_fpsCounter;
    };
}
