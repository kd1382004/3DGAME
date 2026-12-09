//---- 自分のヘッダー ----
#include "FrameProfiler.h"		//処理時間の計測

namespace
{
	//1秒のミリ秒
	constexpr float kMsPerSec = 1000.0f;
}

//=============================================
// 基本の処理
//=============================================

//フレームの最初(更新の前)に呼ぶ
void FrameProfiler::BeginUpdate()
{
	Clock::time_point now = Clock::now();
	if (m_hasPrevFrame) { m_frameIntervalMs = ToMs(now - m_prevFrameBegin); }
	m_prevFrameBegin = now;
	m_hasPrevFrame = true;
	m_updateBegin = now;
}

//描画のあとに呼ぶ(ここで1フレーム分を集計する)
// _gamePaused ... ゲームが止まっているフレームか(ImGui表示中など。止まっている間は数えない)
void FrameProfiler::EndDraw(bool _gamePaused)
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
	m_elapsedSec += m_frameIntervalMs / kMsPerSec;

	if (m_elapsedSec >= m_measureSec) { FinishMeasure(); }
}

//=============================================
// その他の処理
//=============================================

//計測を始める
// _slot ... 結果を入れる枠(0:チャンクあり 1:チャンクなし)
// _sec ... 何秒計るか
void FrameProfiler::StartMeasure(int _slot, float _sec)
{
	m_slot = std::clamp(_slot, 0, kSlotNum - 1);
	m_measureSec = std::max(_sec, 0.5f);
	m_measuring = true;
	m_skipFrames = 10;
	m_frames = 0;
	m_elapsedSec = 0.0f;
	m_sumUpdateMs = m_sumDrawMs = m_sumIntervalMs = 0.0f;
	m_maxTotalMs = 0.0f;
}

//計測を終えて結果を枠に入れる
void FrameProfiler::FinishMeasure()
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
	r.m_avgFps = avgInterval > 0.0f ? kMsPerSec / avgInterval : 0.0f;
	r.m_updateMapNum = m_updateMapNum;
	r.m_drawMapNum = m_drawMapNum;
	r.m_updateEnemyNum = m_updateEnemyNum;
}
