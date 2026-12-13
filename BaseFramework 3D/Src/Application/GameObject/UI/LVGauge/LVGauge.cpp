//---- 自分のヘッダー ----
#include "LVGauge.h"								//プレイヤーのレベル表示

//---- 便利機能 ----
#include"../../../Info/NumDraw/NumDraw.h"		//数字の画像描画
#include"../../../Info/Constant/Constant.h"		//2つ以上のファイルで使う定数
#include"../../../Info/DeltaTime/DeltaTime.h"	//経過時間
#include"../../../Info/AssetPath/AssetPath.h"	//Assetのファイルのパス

namespace
{
	//---- 横長のレベル枠(左に「LV」、右に数字) ----

	//枠の縁の太さ(元の画像のピクセル。内側はここから)
	constexpr float kLVFrameBorder = 3.0f;
	//「LV」の左の空き(元の画像のピクセル)
	constexpr float kLVTextMargin = 1.0f;
	//数字の右の空き(元の画像のピクセル)
	constexpr float kLVNumMargin = 1.0f;
	//「LV」と数字のあいだの空き(元の画像のピクセル)
	constexpr float kLVTextNumGap = 2.0f;

	//これより小さい差は同じ割合とみなす(float の誤差対策)
	constexpr float kExpPercentEpsilon = 0.001f;

	//---- レベルアップの表示 ----

	//「LEVEL UP!」の位置(HPバーの中心から)
	const Math::Vector2 kLevelUpTitleOffset = { 0.0f, 500.0f };
	//上がった数値の列の位置(HPバーの中心から)
	const Math::Vector2 kLevelUpStatusOffset = { 0.0f, 450.0f };
	//出た瞬間の「LEVEL UP!」の大きさ(1.0 まで縮む)
	constexpr float kLevelUpPopScale = 1.4f;
	//大きさが 1.0 に戻るまでの時間(秒)
	constexpr float kLevelUpPopTime = 0.12f;
	//表示している間に上へ動く量
	constexpr float kLevelUpRise = 12.0f;
	//消えていく時間(秒。表示の最後のこの時間で薄くなる)
	constexpr float kLevelUpFadeTime = 0.4f;
	//アイコンの大きさ(元の画像は 64×64)
	constexpr float kLevelUpIconSize = 32.0f;
	//数字の大きさの倍率
	constexpr float kLevelUpNumSize = 2.0f;
	//アイコンと「+」のあいだ・項目どうしのあいだ
	constexpr float kLevelUpIconGap = 4.0f;
	constexpr float kLevelUpItemGap = 24.0f;
	//上がった数値の色(緑)
	const Math::Color kLevelUpNumColor = { 0.6f, 1.0f, 0.6f, 1.0f };
	//アイコンの画像の番号(ステータス画面と同じ。0:HP 2:攻撃力 3:防御力)
	constexpr int kLVUpIconIndex[] = { 0, 2, 3 };
	//レベルアップの音の大きさ
	constexpr float kLevelUpSEVol = 1.0f;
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
		m_spLVFrameTex->Load(kLVGaugeFrameTexPath);

		m_LVFrameTexLength = { (float)m_spLVFrameTex->GetWidth(),	(float)m_spLVFrameTex->GetHeight() };
		m_LVFrameTexRect = { 0,0,(long)m_LVFrameTexLength.x,(long)m_LVFrameTexLength.y };
	}

	//「LV」の文字
	if (!m_spLVTextTex)
	{
		m_spLVTextTex = std::make_shared<KdTexture>();
		m_spLVTextTex->Load(kLVGaugeTextTexPath);
	}

	//レベルアップの表示
	if (!m_spLevelUpTex)
	{
		m_spLevelUpTex = std::make_shared<KdTexture>();
		m_spLevelUpTex->Load(kLevelUpTexPath);
	}
	if (!m_spPlusTex)
	{
		m_spPlusTex = std::make_shared<KdTexture>();
		m_spPlusTex->Load(kPlusTexPath);
	}
	for (int i = 0; i < kLVUpStatusNum; i++)
	{
		if (m_spLVUpIconTex[i]) { continue; }
		m_spLVUpIconTex[i] = std::make_shared<KdTexture>();
		m_spLVUpIconTex[i]->Load(std::string(kPlayerStatusIconFolderPath) + std::to_string(kLVUpIconIndex[i]) + ".png");
	}

	//経験値ゲージの中身(白一色。枠の内側と同じ大きさ)
	if (!m_spExpFillTex)
	{
		m_spExpFillTex = std::make_shared<KdTexture>();
		m_spExpFillTex->Load(kLVGaugeFillTexPath);

		m_expFillTexLength = { (float)m_spExpFillTex->GetWidth(),	(float)m_spExpFillTex->GetHeight() };
		m_expFillTexRect = { 0,0,(long)m_expFillTexLength.x,(long)m_expFillTexLength.y };
	}
}

//更新(経験値ゲージのせり上がり・レベルアップの光)
void LVGauge::Update()
{
	//レベルアップの表示の残り時間
	if (m_popupTimer > 0.0f)
	{
		m_popupTimer = std::max(0.0f, m_popupTimer - DeltaTime::Instance().GetRealDeltaTime());
	}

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

	//---- 左に「LV」、右に数字 ----
	const float innerLeftX = m_2DPos.x - (m_LVFrameTexLength.x * 0.5f - kLVFrameBorder) * m_size;
	const float innerRightX = m_2DPos.x + (m_LVFrameTexLength.x * 0.5f - kLVFrameBorder) * m_size;
	const float innerH = (m_LVFrameTexLength.y - kLVFrameBorder * 2.0f) * m_size;

	//「LV」(内側の左端にそろえる)
	float textW = 0.0f;
	if (m_spLVTextTex)
	{
		textW = m_spLVTextTex->GetWidth() * m_size;
		const float textX = innerLeftX + kLVTextMargin * m_size;
		KdShaderManager::Instance().m_spriteShader.DrawTex(m_spLVTextTex, textX, m_2DPos.y, textW, m_spLVTextTex->GetHeight() * m_size, nullptr, &kWhiteColor, { 0.0f, 0.5f });
		textW += (kLVTextMargin + kLVTextNumGap) * m_size;
	}

	//レベルの数字(「LV」の右から内側の右端までに収めて、右にそろえる)
	const float numRightX = innerRightX - kLVNumMargin * m_size;
	const float numAreaW = numRightX - (innerLeftX + textW);
	NumDraw::GetInstance().Draw(m_LV, RAligned, { numRightX, m_2DPos.y }, kWhiteColor, m_size, false, -1, { numAreaW, innerH });

	//レベルアップの表示
	DrawLevelUpPopup();
}

//=============================================
// 設定
//=============================================

//右端の位置を合わせて置く(枠が横長なので、HPバーの元のレベル枠の右端にそろえて左へのばす)
//Init と SetSize の後に呼ぶ
// _iconCenter ... HPバーの元のレベル枠の中心
// _iconWidth ... HPバーの元のレベル枠の幅(画面上)
void LVGauge::Set2DPosByRight(const Math::Vector2& _iconCenter, float _iconWidth)
{
	const float rightX = _iconCenter.x + _iconWidth * 0.5f;
	m_2DPos = { rightX - m_LVFrameTexLength.x * m_size * 0.5f, _iconCenter.y };
}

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

			//光り始めと同時に「LEVEL UP!」と音
			StartLevelUpPopup();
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

//レベルアップの表示を始める(音も鳴らす)
void LVGauge::StartLevelUpPopup()
{
	m_popupTimer = kLevelUpPopupTime;

	//レベルアップの音(ゲージが光る瞬間に合わせる)
	std::shared_ptr<KdSoundInstance> spSE = KdAudioManager::Instance().Play("Asset/Sound/SE/Player/LevelUp.wav", false);
	if (spSE) { spSE->SetVolume(VOLInfo::Instance().GetMSSEVol() * kLevelUpSEVol); }
}

//レベルアップの表示を描く
void LVGauge::DrawLevelUpPopup()
{
	if (m_popupTimer <= 0.0f) { return; }

	auto& sprite = KdShaderManager::Instance().m_spriteShader;

	//経過時間と、そこから決まる動き(出た瞬間に大きく → 縮む・少しずつ上へ・最後に薄くなる)
	const float elapsed = kLevelUpPopupTime - m_popupTimer;
	const float popRate = std::clamp(elapsed / kLevelUpPopTime, 0.0f, 1.0f);
	const float scale = kLevelUpPopScale + (1.0f - kLevelUpPopScale) * EaseOutCubic(popRate);
	const float rise = kLevelUpRise * EaseOutCubic(elapsed / kLevelUpPopupTime);
	const float alpha = std::clamp(m_popupTimer / kLevelUpFadeTime, 0.0f, 1.0f);

	//「LEVEL UP!」
	if (m_spLevelUpTex)
	{
		const Math::Vector2 pos = m_popupBasePos + kLevelUpTitleOffset + Math::Vector2(0.0f, rise);
		const Math::Color color = { 1.0f, 1.0f, 1.0f, alpha };
		sprite.DrawTex(m_spLevelUpTex, pos.x, pos.y, m_spLevelUpTex->GetWidth() * scale, m_spLevelUpTex->GetHeight() * scale, nullptr, &color);
	}

	//上がった数値(アイコン +数)を横に並べる。全体の幅を先に出して真ん中にそろえる
	const int addValue[kLVUpStatusNum] = { kLVUpAddHP, kLVUpAddAttack, kLVUpAddDefense };
	const float charW = NumDraw::GetInstance().GetCharWidth() * kLevelUpNumSize;
	const float charH = NumDraw::GetInstance().GetCharHeight() * kLevelUpNumSize;

	float itemW[kLVUpStatusNum] = {};
	float totalW = 0.0f;
	for (int i = 0; i < kLVUpStatusNum; i++)
	{
		//アイコン + あいだ + 「+」 + 数字
		itemW[i] = kLevelUpIconSize + kLevelUpIconGap + charW * (1 + std::to_string(addValue[i]).size());
		totalW += itemW[i];
	}
	totalW += kLevelUpItemGap * (kLVUpStatusNum - 1);

	const float rowY = m_popupBasePos.y + kLevelUpStatusOffset.y + rise;
	float x = m_popupBasePos.x + kLevelUpStatusOffset.x - totalW * 0.5f;
	const Math::Color iconColor = { 1.0f, 1.0f, 1.0f, alpha };
	const Math::Color numColor = { kLevelUpNumColor.R(), kLevelUpNumColor.G(), kLevelUpNumColor.B(), alpha };

	for (int i = 0; i < kLVUpStatusNum; i++)
	{
		//アイコン
		if (m_spLVUpIconTex[i])
		{
			sprite.DrawTex(m_spLVUpIconTex[i], x, rowY, kLevelUpIconSize, kLevelUpIconSize, nullptr, &iconColor, { 0.0f, 0.5f });
		}

		//「+」
		const float plusX = x + kLevelUpIconSize + kLevelUpIconGap + charW * 0.5f;
		if (m_spPlusTex)
		{
			sprite.DrawTex(m_spPlusTex, plusX, rowY, charW, charH, nullptr, &numColor);
		}

		//数字
		NumDraw::GetInstance().Draw(addValue[i], LAligned, { plusX + charW * 0.5f, rowY }, numColor, kLevelUpNumSize);

		x += itemW[i] + kLevelUpItemGap;
	}
}
