#pragma once
#include <chrono>
#include "Core/FpsCounter.h"

namespace Shakunage
{
    // 時間を測る係
    class Time
    {
    public:
        // コンストラクタ
        Time();
        // デストラクタ
        ~Time();
        // コピーコンストラクタは禁止
        Time(const Time&) = delete;
        Time& operator=(const Time&) = delete;

        // デルタタイム・合計時間を計算しFpsCounterも進める
        void Tick();
        // デルタタイムを返す
        float GetDeltaTime() const;
        // 合計時間を返す
        double GetTotalTime() const;
        // FpsCounterのFPSをそのまま返す
        int GetFps() const;
        // FpsCounter が今回計算し直したかを返す
        bool IsFpsUpdated() const;
        // FpsCounterの合計フレーム数をそのまま返す
        unsigned long long GetFrameCount() const;

    private:
        // 前回 Tick したときの時刻
        std::chrono::steady_clock::time_point m_lastTime = 
            std::chrono::steady_clock::now();
        // デルタタイム(秒)
        float m_deltaTime = 0.0f;
        // 合計時間(秒)
        double m_totalTime = 0.0;
        // FPS を数える係
        FpsCounter m_fpsCounter;
    };
}
