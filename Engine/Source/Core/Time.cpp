#include "Core/Time.h"
#include "Core/Log.h"

namespace Shakunage
{
	// コンストラクタ
	Time::Time()
	{
		Log::Info("Time を作成");
	}
	// デストラクタ
	Time::~Time()
	{
		Log::Info("Time を破棄");
	}

	// デルタタイム・合計時間を計算しFpsCounterも進める
	void Time::Tick()
	{
		// 現在の時刻を取る
		auto now = std::chrono::steady_clock::now();

		// 前回からの経過時間を計算
		auto elapsed = now - m_lastTime;
		// float の秒に直す
		m_deltaTime = std::chrono::duration<float>(elapsed).count();
		// double の秒に直す
		m_totalTime += std::chrono::duration<double>(elapsed).count();

		// 前の時間を更新する
		m_lastTime = now;

		// FPSを数える
		m_fpsCounter.Update(m_deltaTime);
	}
	// デルタタイムを返す
	float Time::GetDeltaTime() const
	{
		return m_deltaTime;
	}
	// 合計時間を返す
	double Time::GetTotalTime() const
	{
		return m_totalTime;
	}
	// FpsCounterのFPSをそのまま返す
	int Time::GetFps() const
	{
		return m_fpsCounter.GetFps();
	}
	// FpsCounter が今回計算し直したかを返す
	bool Time::IsFpsUpdated() const
	{
		return m_fpsCounter.IsUpdated();
	}
	// FpsCounterの合計フレーム数をそのまま返す
	unsigned long long Time::GetFrameCount() const
	{
		return m_fpsCounter.GetTotalFrameCount();
	}
}
