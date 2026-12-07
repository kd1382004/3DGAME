#pragma once
#include <chrono>
#include <algorithm>

//============================================================
// 1フレームの処理時間を測る(チャンクあり/なしの比較用)
//  ・更新(PreUpdate〜PostUpdate)と描画(PreDraw〜DrawSprite)のCPU時間を測る
//  ・StartMeasure で指定秒数ぶんを平均して、結果を枠(0 or 1)に保存する
//  ・ImGuiを開いている間はゲームが止まるので、そのフレームは数えない
//============================================================
class FrameProfiler
{
public:

	//計測結果1回分
	struct Result
	{
		//計測済みか
		bool  m_valid = false;
		//計測したフレーム数
		int   m_frames = 0;
		//平均FPS(フレームの間隔から計算。FPS上限で頭打ちになる)
		float m_avgFps = 0.0f;
		//更新の平均時間(ms)
		float m_avgUpdateMs = 0.0f;
		//描画の平均時間(ms)
		float m_avgDrawMs = 0.0f;
		//更新＋描画の平均時間(ms)
		float m_avgTotalMs = 0.0f;
		//更新＋描画の最大時間(ms)
		float m_maxTotalMs = 0.0f;
		//計測したときの更新中マップ部品数
		int   m_updateMapNum = 0;
		//計測したときの描画中マップ部品数
		int   m_drawMapNum = 0;
		//計測したときの更新中の敵の数
		int   m_updateEnemyNum = 0;
	};

	//比較用の枠の数(0:チャンクあり 1:チャンクなし)
	static constexpr int UASlotNum = 2;

	//---- 計る ----

	//フレームの最初(更新の前)に呼ぶ
	void BeginUpdate()
	{
		Clock::time_point now = Clock::now();
		if (m_hasPrevFrame) { m_frameIntervalMs = ToMs(now - m_prevFrameBegin); }
		m_prevFrameBegin = now;
		m_hasPrevFrame = true;
		m_updateBegin = now;
	}

	//更新のあとに呼ぶ
	void EndUpdate() { m_updateMs = ToMs(Clock::now() - m_updateBegin); }

	//描画の前に呼ぶ
	void BeginDraw() { m_drawBegin = Clock::now(); }

	//描画のあとに呼ぶ(ここで1フレーム分を集計する)
	// _gamePaused ... ゲームが止まっているフレームか(ImGui表示中など。止まっている間は数えない)
	void EndDraw(bool _gamePaused)
	{
		m_drawMs = ToMs(Clock::now() - m_drawBegin);

		//表示用の値はなめらかにする
		const float k = 0.1f;
		m_smoothUpdateMs += (m_updateMs - m_smoothUpdateMs) * k;
		m_smoothDrawMs += (m_drawMs - m_smoothDrawMs) * k;

		if (!m_measuring || _gamePaused) { return; }

		//計測開始直後の数フレームは、ImGuiを閉じた直後の揺れがあるので捨てる
		if (m_skipFrames > 0) { m_skipFrames--; return; }

		float total = m_updateMs + m_drawMs;
		m_sumUpdateMs += m_updateMs;
		m_sumDrawMs += m_drawMs;
		m_sumIntervalMs += m_frameIntervalMs;
		m_maxTotalMs = std::max(m_maxTotalMs, total);
		m_frames++;
		m_elapsedSec += m_frameIntervalMs / 1000.0f;

		if (m_elapsedSec >= m_measureSec) { FinishMeasure(); }
	}

	//---- 計測の開始・中止 ----

	//計測を始める
	// _slot ... 結果を入れる枠(0:チャンクあり 1:チャンクなし)
	// _sec ... 何秒計るか
	void StartMeasure(int _slot, float _sec)
	{
		m_slot = std::clamp(_slot, 0, UASlotNum - 1);
		m_measureSec = std::max(_sec, 0.5f);
		m_measuring = true;
		m_skipFrames = 10;
		m_frames = 0;
		m_elapsedSec = 0.0f;
		m_sumUpdateMs = m_sumDrawMs = m_sumIntervalMs = 0.0f;
		m_maxTotalMs = 0.0f;
	}

	//計測をやめる(結果は保存しない)
	void CancelMeasure() { m_measuring = false; }

	//計測した時点の数をセットする(結果の表に一緒に出す)
	void SetObjectCounts(int _updateMap, int _drawMap, int _updateEnemy)
	{
		m_updateMapNum = _updateMap;
		m_drawMapNum = _drawMap;
		m_updateEnemyNum = _updateEnemy;
	}

	//---- 取得 ----

	//計測中か
	bool IsMeasuring() const { return m_measuring; }

	//計測の残り秒数
	float GetRemainSec() const { return std::max(0.0f, m_measureSec - m_elapsedSec); }

	//計測中の枠
	int GetMeasuringSlot() const { return m_slot; }

	//直近の更新時間(ms、なめらか)
	float GetUpdateMs() const { return m_smoothUpdateMs; }

	//直近の描画時間(ms、なめらか)
	float GetDrawMs() const { return m_smoothDrawMs; }

	//枠の結果
	const Result& GetResult(int _slot) const { return m_results[std::clamp(_slot, 0, UASlotNum - 1)]; }

	//結果を消す
	void ClearResults() { for (Result& r : m_results) { r = Result(); } }

	//---- シングルトン ----

	static FrameProfiler& Instance()
	{
		static FrameProfiler instance;
		return instance;
	}

private:

	using Clock = std::chrono::steady_clock;

	static float ToMs(Clock::duration _d)
	{
		return std::chrono::duration<float, std::milli>(_d).count();
	}

	//計測を終えて結果を枠に入れる
	void FinishMeasure()
	{
		m_measuring = false;
		if (m_frames <= 0) { return; }

		Result& r = m_results[m_slot];
		r.m_valid = true;
		r.m_frames = m_frames;
		r.m_avgUpdateMs = m_sumUpdateMs / m_frames;
		r.m_avgDrawMs = m_sumDrawMs / m_frames;
		r.m_avgTotalMs = r.m_avgUpdateMs + r.m_avgDrawMs;
		r.m_maxTotalMs = m_maxTotalMs;
		float avgInterval = m_sumIntervalMs / m_frames;
		r.m_avgFps = avgInterval > 0.0f ? 1000.0f / avgInterval : 0.0f;
		r.m_updateMapNum = m_updateMapNum;
		r.m_drawMapNum = m_drawMapNum;
		r.m_updateEnemyNum = m_updateEnemyNum;
	}

	//---- メンバ変数 ----

	Clock::time_point m_prevFrameBegin;
	Clock::time_point m_updateBegin;
	Clock::time_point m_drawBegin;
	bool  m_hasPrevFrame = false;

	float m_frameIntervalMs = 0.0f;
	float m_updateMs = 0.0f;
	float m_drawMs = 0.0f;
	float m_smoothUpdateMs = 0.0f;
	float m_smoothDrawMs = 0.0f;

	bool  m_measuring = false;
	int   m_slot = 0;
	float m_measureSec = 5.0f;
	float m_elapsedSec = 0.0f;
	int   m_skipFrames = 0;
	int   m_frames = 0;
	float m_sumUpdateMs = 0.0f;
	float m_sumDrawMs = 0.0f;
	float m_sumIntervalMs = 0.0f;
	float m_maxTotalMs = 0.0f;

	int   m_updateMapNum = 0;
	int   m_drawMapNum = 0;
	int   m_updateEnemyNum = 0;

	Result m_results[UASlotNum];

	FrameProfiler() = default;
};
