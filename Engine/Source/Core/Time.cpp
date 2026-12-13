#include "Core/Time.h"
#include "Core/Log.h"

namespace Shakunage
{
    Time::Time()
    {
        Log::Info("Time を作成");
    }

    Time::~Time()
    {
        Log::Info("Time を破棄");
    }

    void Time::Tick()
    {
        // 前回の Tick から経った時間を求める
        const auto now = std::chrono::steady_clock::now();
        const auto elapsed = now - m_lastTime;

        // デルタタイムは1フレーム分なので float、合計時間は長く足し続けるので誤差の小さい double にする
        m_deltaTime = std::chrono::duration<float>(elapsed).count();
        m_totalTime += std::chrono::duration<double>(elapsed).count();

        // 次の Tick のために、今の時刻を覚えておく
        m_lastTime = now;

        m_fpsCounter.Update(m_deltaTime);
    }

    float Time::GetDeltaTime() const
    {
        return m_deltaTime;
    }

    double Time::GetTotalTime() const
    {
        return m_totalTime;
    }

    int Time::GetFps() const
    {
        return m_fpsCounter.GetFps();
    }

    bool Time::IsFpsUpdated() const
    {
        return m_fpsCounter.IsUpdated();
    }

    unsigned long long Time::GetFrameCount() const
    {
        return m_fpsCounter.GetTotalFrameCount();
    }
}
