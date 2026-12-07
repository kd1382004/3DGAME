#pragma once

//ゲーム内で使うデルタタイム
class DeltaTime
{
public:

	//---- 基本の処理 ----

	//実デルタタイムを使う
	// _realDelta ... 前のフレームからの実際の経過時間(秒)
	void Update(float _realDelta)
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
			const float speed = UAHitRecoverStartSpeed + (1.0f - UAHitRecoverStartSpeed) * rate * rate;
			m_gameDeltaTime = m_realDeltaTime * m_timeScale * speed;
		}
		else
		{
			m_gameDeltaTime = m_realDeltaTime * m_timeScale;
		}
	}

	//---- 取得 ----

	//ゲーム内のデルタタイム(ヒットストップ・スロー込み)を取得
	//戻り値 ... ゲーム内のデルタタイム(秒)
	float GetGameDeltaTime() const { return m_gameDeltaTime; }

	//実際のデルタタイム(ヒットストップ・スローの影響なし)を取得
	//戻り値 ... 実際のデルタタイム(秒)
	float GetRealDeltaTime() const { return m_realDeltaTime; }

	//---- 設定 ----

	//時間の進む速さをセット
	// _scale ... 速さの倍率(1で通常、0.5で半分の速さ)
	void SetTimeScale(float _scale)
	{
		m_timeScale = _scale;
	}

	//スロー(時間の速さの変更)を続ける時間をセット。0になったら速さが1に戻る
	// _slowTimer ... 続ける時間(秒)
	void SetSlowTimer(float _slowTimer)
	{
		m_slowTimer = _slowTimer;
	}

	//---- その他の処理 ----

	//ヒットストップする(その間ゲーム内の時間が止まる)
	// _duration ... 止める時間(秒)
	void HitStop(float _duration)
	{
		// 今のヒットストップより短いなら上書きしない（とどめの長い止まりを、次の弱い当たりで縮めない）
		m_hitStopTimer = std::max(m_hitStopTimer, _duration);

		// 止まった後の戻り(止めた長さに合わせる。長く止めたほど、ゆっくり戻す)
		const float recover = std::min(_duration * UAHitRecoverRate, UAHitRecoverMax);
		if (recover > m_hitRecoverLength || m_hitRecoverTimer <= 0.0f)
		{
			m_hitRecoverLength = recover;
		}
		m_hitRecoverTimer = m_hitRecoverLength;
	}

	//---- シングルトン ----

	//インスタンスを取得する(シングルトン)
	//戻り値 ... DeltaTimeのインスタンス
	static DeltaTime& Instance() {
		static DeltaTime instance;
		return instance;
	}

private:

	//---- メンバ変数 ----

	//前のフレームの時刻(ミリ秒)
	DWORD m_prevTime = timeGetTime();

	//ゲーム内のデルタタイム(秒)
	float m_gameDeltaTime = 0.0f;

	//時間の進む速さの倍率
	float m_timeScale = 1.0f;

	//ヒットストップの残り時間(秒)
	float m_hitStopTimer = 0.0f;

	//ヒットストップの後、元の速さへ戻るまでの残り時間(秒)
	float m_hitRecoverTimer = 0.0f;

	//ヒットストップの後、元の速さへ戻るまでにかける長さ(秒)
	float m_hitRecoverLength = 0.0f;

	//戻り始めの速さ(0.3なら3割の速さから戻る)
	static constexpr float UAHitRecoverStartSpeed = 0.3f;
	//止めた長さの何倍かけて戻すか
	static constexpr float UAHitRecoverRate = 0.8f;
	//戻りにかける時間の上限(秒)
	static constexpr float UAHitRecoverMax = 0.12f;
	float m_maxDelta = 0.033f; // 最大33ms

	//実際のデルタタイム(秒)
	float m_realDeltaTime = 0;

	//スローの残り時間(秒)
	float m_slowTimer = 0;

	//---- コンストラクタ・デストラクタ ----

	DeltaTime() {}
};