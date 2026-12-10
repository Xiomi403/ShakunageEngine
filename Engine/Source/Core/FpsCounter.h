#pragma once

namespace Shakunage
{
    // FPSを数える係
    class FpsCounter
    {
    public:
        // コンストラクタ
        FpsCounter();
        // デストラクタ
        ~FpsCounter();
        // コピーコンストラクタは禁止
        FpsCounter(const FpsCounter&) = delete;
        FpsCounter& operator=(const FpsCounter&) = delete;

        // 更新処理
        void Update(float deltaTime);
        // FPS取得
        int GetFps() const;
        // 更新したか
        bool IsUpdated() const;
        // 合計フレーム数を返す
        unsigned long long GetTotalFrameCount() const;

    private:
        // 前回の計算から経った時間
        float m_elapsedTime = 0.0f;
        // 前回の計算から回ったフレーム数
        int m_frameCount = 0;
        // 計算したFPS
        int m_fps = 0;
        // 起動からの合計フレーム数
        unsigned long long m_totalFrameCount = 0;
        // 今回計算しなおしたか
        bool m_isUpdated = false;
    };
}
