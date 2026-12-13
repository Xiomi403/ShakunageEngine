#pragma once

namespace Shakunage
{
    // 1秒ごとにフレーム数を数え、FPS として記録するクラス
    class FpsCounter
    {
    public:
        FpsCounter();
        ~FpsCounter();

        FpsCounter(const FpsCounter&) = delete;
        FpsCounter& operator=(const FpsCounter&) = delete;

        // 1フレーム分の時間を受け取り、1秒たったら FPS を確定する
        void Update(float deltaTime);

        int GetFps() const;
        bool IsUpdated() const;
        unsigned long long GetTotalFrameCount() const;

    private:
        // FPS を確定する間隔の秒数
        static constexpr float kUpdateInterval = 1.0f;

        // 1秒の区切りまで数えている途中の値
        float m_elapsedTime = 0.0f;
        int m_frameCount = 0;

        // 確定した結果と、このフレームで確定したかどうか
        int m_fps = 0;
        bool m_isUpdated = false;

        // 起動してからの合計フレーム数
        unsigned long long m_totalFrameCount = 0;
    };
}
