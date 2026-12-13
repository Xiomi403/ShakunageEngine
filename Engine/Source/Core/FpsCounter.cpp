#include "Core/FpsCounter.h"
#include "Core/Log.h"

namespace Shakunage
{
    FpsCounter::FpsCounter()
    {
        Log::Info("FpsCounter を作成");
    }

    FpsCounter::~FpsCounter()
    {
        Log::Info("FpsCounter を破棄");
    }

    void FpsCounter::Update(float deltaTime)
    {
        // 前のフレームで立てた更新の印を下ろす
        m_isUpdated = false;

        // このフレームを数え、経過時間をためる
        ++m_frameCount;
        ++m_totalFrameCount;
        m_elapsedTime += deltaTime;

        // 1秒たっていなければ、FPS はまだ確定しない
        if (m_elapsedTime < kUpdateInterval)
        {
            return;
        }

        // 1秒間に数えたフレーム数を FPS として確定する
        m_fps = m_frameCount;
        m_frameCount = 0;
        m_isUpdated = true;

        // 0 にせず差し引くのは、1秒を超えた端数を次の1秒に持ち越すため
        m_elapsedTime -= kUpdateInterval;
    }

    int FpsCounter::GetFps() const
    {
        return m_fps;
    }

    bool FpsCounter::IsUpdated() const
    {
        return m_isUpdated;
    }

    unsigned long long FpsCounter::GetTotalFrameCount() const
    {
        return m_totalFrameCount;
    }
}
