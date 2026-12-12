//---- 自分のヘッダー ----
#include "LVGauge.h"								//プレイヤーのレベル表示

//---- 便利機能 ----
#include"../../../Info/NumDraw/NumDraw.h"		//数字の画像描画
#include"../../../Info/Constant/Constant.h"		//2つ以上のファイルで使う定数
#include"../../../Info/DeltaTime/DeltaTime.h"	//経過時間

namespace
{
	//LVの数字を収める幅の割合
	constexpr float kLVNumWidthRate = 0.8f;

	//これより小さい差は同じ割合とみなす(float の誤差対策)
	constexpr float kExpPercentEpsilon = 0.001f;
}

//=============================================
// 基本の処理
//=============================================

//初期化
void LVGauge::Init()
{
	if (!m_spLVFrameTex)
	{
		m_spLVFrameTex = std::make_shared<KdTexture>();
		m_spLVFrameTex->Load("Asset/Textures/GameUI/HPBar/HPBarIconFrameTex.png");

		m_LVFrameTexLength = { (float)m_spLVFrameTex->GetWidth(),	(float)m_spLVFrameTex->GetHeight() };
		m_LVFrameTexRect = { 0,0,(long)m_LVFrameTexLength.x,(long)m_LVFrameTexLength.y };
	}

	//経験値ゲージの中身(白一色。枠の内側と同じ大きさ)
	if (!m_spExpFillTex)
	{
		m_spExpFillTex = std::make_shared<KdTexture>();
		m_spExpFillTex->Load("Asset/Textures/GameUI/HPBar/ExpFill.png");

		m_expFillTexLength = { (float)m_spExpFillTex->GetWidth(),	(float)m_spExpFillTex->GetHeight() };
		m_expFillTexRect = { 0,0,(long)m_expFillTexLength.x,(long)m_expFillTexLength.y };
	}
}

//更新(経験値ゲージのせり上がり・レベルアップの光)
void LVGauge::Update()
{
	//せり上がり中
	if (m_fillProgress < 1.0f)
	{
		UpdateFill();
		return;
	}

	//レベルアップで光っている
	if (m_flashTimer > 0.0f)
	{
		UpdateFlash();
		return;
	}

	//待機中：目標と差があれば、少し待ってからせり上がりを始める
	if (m_LVUpNum >= 1 || std::abs(m_dispExpPercent - m_expPercent) > kExpPercentEpsilon)
	{
		m_fillDelayTimer = kExpFillDelay;
		StartFill();
	}
}

//2Dの描画
void LVGauge::DrawSprite()
{
	if (!m_drawFlg) { return; }
	if (!m_spLVFrameTex) { return; }

	//レベル用フレーム
	Math::Vector2 pivot = { 0.5f, 0.5f };
	KdShaderManager::Instance().m_spriteShader.DrawTex(m_spLVFrameTex, m_2DPos.x, m_2DPos.y, m_LVFrameTexLength.x * m_size, m_LVFrameTexLength.y * m_size, &m_LVFrameTexRect, &kWhiteColor, pivot);

	//経験値ゲージの中身(下から割合分だけ)
	const float percent = std::clamp(m_dispExpPercent, 0.0f, 1.0f);
	if (m_spExpFillTex && percent > 0.0f)
	{
		//画像の下側だけを切り取る(画像の座標は上が0)
		const long fillH = static_cast<long>(std::round(m_expFillTexLength.y * percent));
		if (fillH > 0)
		{
			m_expFillTexRect = { 0, static_cast<long>(m_expFillTexLength.y) - fillH, static_cast<long>(m_expFillTexLength.x), fillH };

			//色：光っている間は白から元の色へ戻していく
			Math::Color color = m_expFillColor;
			if (m_flashTimer > 0.0f && kExpLevelUpFlashTime > 0.0f)
			{
				const float flash = std::clamp(m_flashTimer / kExpLevelUpFlashTime, 0.0f, 1.0f);
				color = Math::Color::Lerp(m_expFillColor, kWhiteColor, flash);
			}

			//枠の内側の下端にそろえる(中身の画像は枠の内側と同じ大きさで、枠の真ん中にある)
			pivot = { 0.5f, 0.0f };
			Math::Vector2 pos = m_2DPos;
			pos.y -= m_expFillTexLength.y * m_size * 0.5f;
			KdShaderManager::Instance().m_spriteShader.DrawTex(m_spExpFillTex, pos.x, pos.y, m_expFillTexLength.x * m_size, fillH * m_size, &m_expFillTexRect, &color, pivot);
		}
	}

	//レベルの数字(枠の内側(8割)に収める)
	NumDraw::GetInstance().Draw(m_LV, CAligned, m_2DPos, kWhiteColor, m_size, false, -1, { m_LVFrameTexLength.x * m_size * kLVNumWidthRate, m_LVFrameTexLength.y * m_size * kLVNumWidthRate });
}

//=============================================
// 設定
//=============================================

//演出なしで、レベルと経験値の割合をすぐ合わせる(開始時・階の移動など)
// _LV ... レベル
// _expPercent ... 経験値の割合(0.0～1.0)
void LVGauge::SetExpImmediate(int _LV, float _expPercent)
{
	const float percent = std::clamp(_expPercent, 0.0f, 1.0f);

	m_LV = _LV;
	m_expPercent = percent;
	m_dispExpPercent = percent;
	m_fillStartPercent = percent;
	m_fillEndPercent = percent;
	m_LVUpNum = 0;
	m_fillProgress = 1.0f;
	m_fillDelayTimer = 0.0f;
	m_flashTimer = 0.0f;
}

//=============================================
// その他の処理
//=============================================

//次のせり上がりを始める(レベルアップが残っていれば満タンまで、なければ m_expPercent まで)
void LVGauge::StartFill()
{
	m_fillStartPercent = m_dispExpPercent;

	if (m_LVUpNum >= 1)
	{
		m_fillEndPercent = 1.0f;
	}
	else
	{
		m_fillEndPercent = m_expPercent;
	}
	m_fillProgress = 0.0f;
}

//せり上がりの更新
void LVGauge::UpdateFill()
{
	//上がり始めるまで待つ
	if (m_fillDelayTimer > 0.0f)
	{
		m_fillDelayTimer -= DeltaTime::Instance().GetRealDeltaTime();
		return;
	}

	m_fillProgress += DeltaTime::Instance().GetRealDeltaTime() / kExpFillTime;
	m_fillProgress = std::clamp(m_fillProgress, 0.0f, 1.0f);

	m_dispExpPercent = m_fillStartPercent + (m_fillEndPercent - m_fillStartPercent) * EaseOutCubic(m_fillProgress);

	if (m_fillProgress >= 1.0f)
	{
		//誤差を残さないよう、行き先の値ぴったりにする
		m_dispExpPercent = m_fillEndPercent;

		//満タンまで上がって、レベルアップが残っていれば光る
		if (m_fillEndPercent >= 1.0f && m_LVUpNum >= 1)
		{
			m_flashTimer = kExpLevelUpFlashTime;
		}
	}
}

//レベルアップの光の更新(光り終わったらレベル+1・中身を0に戻して次へ)
void LVGauge::UpdateFlash()
{
	m_flashTimer -= DeltaTime::Instance().GetRealDeltaTime();
	if (m_flashTimer <= 0.0f)
	{
		m_flashTimer = 0.0f;
		m_LV++;
		m_LVUpNum--;
		m_dispExpPercent = 0.0f;

		//テンポを切らないよう、待ちなしで次へ
		m_fillDelayTimer = 0.0f;
		StartFill();
	}
}

//イーズアウト(最初は速く、最後はゆっくり)
// _t ... 進行度(0.0～1.0)
//戻り値 ... 補間の割合(0.0～1.0)
float LVGauge::EaseOutCubic(float _t) const
{
	_t = std::clamp(_t, 0.0f, 1.0f);
	return 1.0f - powf(1.0f - _t, 3.0f);
}
