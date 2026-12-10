#include "Core/FpsCounter.h"
#include "Core/Log.h"


namespace Shakunage
{
	// コンストラクタ
	FpsCounter::FpsCounter()
	{
		Log::Info("FpsCounter を作成");
	}
	// デストラクタ
	FpsCounter::~FpsCounter()
	{
		Log::Info("FpsCounter を破棄");
	}

	// 更新処理
	void FpsCounter::Update(float deltaTime)
	{
		// フラグのリセット
		m_isUpdated = false;
		// カウントを増やす
		m_frameCount += 1;
		m_totalFrameCount += 1;
		// 前回の計算からの時間を増やす
		m_elapsedTime += deltaTime;

		// 前回の計算から1秒経てば
		if (m_elapsedTime >= 1.0f)
		{
			// fpsの更新
			m_fps = m_frameCount;
			// フレームカウントのリセット
			m_frameCount = 0;
			// 前回の計算からの時間をリセット
			m_elapsedTime -= 1.0f;
			// 更新フラグを立てる
			m_isUpdated = true;
		}
	}
	// FPS取得
	int FpsCounter::GetFps() const
	{
		return m_fps;
	}
	// 更新したか
	bool FpsCounter::IsUpdated() const
	{
		return m_isUpdated;
	}
	// 合計フレームを返す
	unsigned long long FpsCounter::GetTotalFrameCount() const
	{
		return m_totalFrameCount;
	}
}
