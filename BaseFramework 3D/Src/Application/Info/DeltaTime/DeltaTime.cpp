//---- 自分のヘッダー ----
#include "DeltaTime.h"		//デルタタイム

namespace
{
	//戻り始めの速さ(0.3なら3割の速さから戻る)
	constexpr float kHitRecoverStartSpeed = 0.3f;
	//止めた長さの何倍かけて戻すか
	constexpr float kHitRecoverRate = 0.8f;
	//戻りにかける時間の上限(秒)
	constexpr float kHitRecoverMax = 0.12f;
}

//=============================================
// 基本の処理
//=============================================

//実デルタタイムを使う
// _realDelta ... 前のフレームからの実際の経過時間(秒)
void DeltaTime::Update(float _realDelta)
{
	// フレーム落ち対策
	_realDelta = std::min(_realDelta, m_maxDelta);

	m_realDeltaTime = _realDelta;

	m_slowTimer -= DeltaTime::Instance().GetRealDeltaTime();
	if (m_slowTimer <= 0.0f)
	{
		SetTimeScale(1.0f);
	}

	// ヒットストップ中なら時間を止める
	if (m_hitStopTimer > 0.0f)
	{
		m_hitStopTimer -= m_realDeltaTime;
		m_gameDeltaTime = 0.0f;
	}
	else if (m_hitRecoverTimer > 0.0f)
	{
		// 止まった後、いきなり元の速さに戻さず、遅い速さから少しずつ戻す
		m_hitRecoverTimer -= m_realDeltaTime;
		const float rate = 1.0f - std::max(m_hitRecoverTimer, 0.0f) / m_hitRecoverLength;	// 0→1
		const float speed = kHitRecoverStartSpeed + (1.0f - kHitRecoverStartSpeed) * rate * rate;
		m_gameDeltaTime = m_realDeltaTime * m_timeScale * speed;
	}
	else
	{
		m_gameDeltaTime = m_realDeltaTime * m_timeScale;
	}
}

//=============================================
// その他の処理
//=============================================

//ヒットストップする(その間ゲーム内の時間が止まる)
// _duration ... 止める時間(秒)
void DeltaTime::HitStop(float _duration)
{
	// 今のヒットストップより短いなら上書きしない（とどめの長い止まりを、次の弱い当たりで縮めない）
	m_hitStopTimer = std::max(m_hitStopTimer, _duration);

	// 止まった後の戻り(止めた長さに合わせる。長く止めたほど、ゆっくり戻す)
	const float recover = std::min(_duration * kHitRecoverRate, kHitRecoverMax);
	if (recover > m_hitRecoverLength || m_hitRecoverTimer <= 0.0f)
	{
		m_hitRecoverLength = recover;
	}
	m_hitRecoverTimer = m_hitRecoverLength;
}
