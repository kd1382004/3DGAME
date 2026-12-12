//---- 自分のヘッダー ----
#include "HPBar.h"								//HPバー

//---- 便利機能 ----
#include"../../../Info/NumDraw/NumDraw.h"		//数字の画像描画
#include"../../../Info/Constant/Constant.h"		//2つ以上のファイルで使う定数

namespace
{
	//LVの数字を収める幅の割合
	constexpr float kLVNumWidthRate = 0.8f;
}

//=============================================
// 基本の処理
//=============================================

//初期化
void HPBar::Init()
{

	if (!m_spHPBarBackTex)
	{
		m_spHPBarBackTex = std::make_shared<KdTexture>();
		m_spHPBarBackTex->Load("Asset/Textures/GameUI/HPBar/HPBarBackTex.png");

		m_HPBarBackTexLength = { (float)m_spHPBarBackTex->GetWidth(),	(float)m_spHPBarBackTex->GetHeight() };
		m_HPBarBackTexRect = { 0,0,(long)m_HPBarBackTexLength.x,(long)m_HPBarBackTexLength.y };
	}

	if (!m_spHPMemoryTex)
	{
		m_spHPMemoryTex = std::make_shared<KdTexture>();
		m_spHPMemoryTex->Load("Asset/Textures/GameUI/HPBar/HPBarScaleTex.png");
	}

	if (!m_spHPBarTex)
	{
		m_spHPBarTex = std::make_shared<KdTexture>();
		m_spHPBarTex->Load("Asset/Textures/GameUI/HPBar/HPBarTex.png");

		m_HPBarTexLength = { (float)m_spHPBarTex->GetWidth(),	(float)m_spHPBarTex->GetHeight() };
		m_HPBarTexRect = { 0,0,(long)m_HPBarTexLength.x,(long)m_HPBarTexLength.y };
	}

	if (!m_spHPBarIconFrameTex)
	{
		m_spHPBarIconFrameTex = std::make_shared<KdTexture>();
		m_spHPBarIconFrameTex->Load("Asset/Textures/GameUI/HPBar/HPBarIconFrameTex.png");

		m_HPBarIconFrameTexLength = { (float)m_spHPBarIconFrameTex->GetWidth(),	(float)m_spHPBarIconFrameTex->GetHeight() };
		m_HPBarIconFrameTexRect = { 0,0,(long)m_HPBarIconFrameTexLength.x,(long)m_HPBarIconFrameTexLength.y };
	}

	if (!m_spHPBarIconLvTex)
	{
		m_spHPBarIconLvTex = std::make_shared<KdTexture>();
		m_spHPBarIconLvTex->Load("Asset/Textures/GameUI/HPBar/Lv.png");
		m_HPBarIconLvTexLength = { (float)m_spHPBarIconLvTex->GetWidth(),	(float)m_spHPBarIconLvTex->GetHeight() };
	}

	m_size = 1;
	m_HPBarTexPercent = std::clamp(m_HPBarTexPercent, 0.0f, 1.0f);
}

//更新
void HPBar::Update()
{

}

//描画前の処理
void HPBar::PreDraw()
{

	if (!m_drawFlg) { return; }

	HPBarDelayPreDraw();

	m_HPBarTexRect = { 0, 0, static_cast<long>(m_HPBarTexLength.x * m_HPBarTexPercent), static_cast<long>(m_HPBarTexLength.y) };

	//遅延バーの座標補正
	float hpBarDelayOffset = m_HPBarTexLength.x * m_size * m_HPBarTexPercent;
	m_HPBarDelayTex2DPos = { m_HPBarTex2DPos.x + hpBarDelayOffset, m_HPBarTex2DPos.y };
}

//2Dの描画
void HPBar::DrawSprite()
{
	if (!m_drawFlg) { return; }

	Math::Vector2 pivot = { 0.0f, 0.5f };

	//HPバー背景
	if (m_spHPBarBackTex)
	{
		KdShaderManager::Instance().m_spriteShader.DrawTex(m_spHPBarBackTex, m_HPBarBackTex2DPos.x, m_HPBarBackTex2DPos.y, m_HPBarBackTexLength.x * m_size, m_HPBarBackTexLength.y * m_size, &m_HPBarBackTexRect, &kWhiteColor, pivot);
	}

	

	//HPバー本体
	if (m_spHPBarTex)
	{
		KdShaderManager::Instance().m_spriteShader.DrawTex(m_spHPBarTex, m_HPBarTex2DPos.x, m_HPBarTex2DPos.y, m_HPBarTexLength.x * m_size * m_HPBarTexPercent, m_HPBarTexLength.y * m_size, &m_HPBarTexRect, &m_HPBarTexColor, pivot);
	}


	//HPバー遅延分
	if (m_spHPBarTex)
	{
		KdShaderManager::Instance().m_spriteShader.DrawTex(m_spHPBarTex, m_HPBarDelayTex2DPos.x, m_HPBarDelayTex2DPos.y, m_HPBarTexLength.x * m_size * m_HPBarDelayTexPercent * m_HPBarTexProgress, m_HPBarTexLength.y * m_size, &m_HPBarDelayTexRect, &m_HPBarDelayTexColor, pivot);
	}

	//Hpバーメモリ
	if (m_spHPMemoryTex&& m_drawMemoryFlg)
	{
		//バー本体の左端と横幅(画面上)
		const float barLeft = m_HPBarTex2DPos.x;
		const float barWidth = m_HPBarTexLength.x * m_size;

		//目盛りの大きさ(画像の大きさ × 拡大率)
		const int memoryW = static_cast<int>(m_spHPMemoryTex->GetWidth() * m_size);
		const int memoryH = static_cast<int>(m_spHPMemoryTex->GetHeight() * m_size);

		for (float hp = m_hpPerScale; hp < m_maxHP; hp += m_hpPerScale)
		{
			//最大HPに対する割合(0〜1)
			float rate = hp / m_maxHP;

			//バーの左端から、その割合だけ右(ドット絵なので整数に丸める)
			int x = static_cast<int>(std::round(barLeft + barWidth * rate));

			//減った部分の目盛りは少し薄くする
			Math::Color memoryColor = { 0,0,0,1 };
			if ((rate >= m_HPBarTexPercent))
			{
				memoryColor = { 0,0,0,kMemoryAlpha };
			}

			//x の位置に目盛りを描く(バーと同じく左端・上下中央を基準)
			KdShaderManager::Instance().m_spriteShader.DrawTex(m_spHPMemoryTex,
				x, m_HPBarTex2DPos.y,
				memoryW, memoryH,
				nullptr, &memoryColor, pivot);
		}
	}

	//レベル用フレーム(プレイヤーは LVGauge が描くので描かない)
	if (m_spHPBarIconFrameTex && m_drawLVIconFlg)
	{
		pivot = { 0.5f, 0.5f };
		KdShaderManager::Instance().m_spriteShader.DrawTex(m_spHPBarIconFrameTex, m_HPBarIconFrameTex2DPos.x, m_HPBarIconFrameTex2DPos.y, m_HPBarIconFrameTexLength.x * m_size, m_HPBarIconFrameTexLength.y * m_size, &m_HPBarIconFrameTexRect, &kWhiteColor, pivot);


		pivot = { 0.5f, 0};
		Math::Vector2 pos = m_HPBarIconFrameTex2DPos;
		pos.y -= m_HPBarIconLvTexLength.y * m_size * 0.5f;
		KdShaderManager::Instance().m_spriteShader.DrawTex(m_spHPBarIconLvTex, pos.x, pos.y, m_HPBarIconLvTexLength.x * m_size, m_HPBarIconLvTexLength.y * m_size, &m_HPBarIconFrameTexRect,nullptr, pivot);

		// 枠の内側(8割)に収める
		NumDraw::GetInstance().Draw(m_LV, CAligned, m_HPBarIconFrameTex2DPos, kWhiteColor, m_size, false, -1, { m_HPBarIconFrameTexLength.x * m_size * kLVNumWidthRate, m_HPBarIconFrameTexLength.y * m_size * kLVNumWidthRate });
	}
}

//=============================================
// 設定
//=============================================

//遅れて減る演出あり
// _percent ... HPの割合(0〜1)
void HPBar::SetHPBarTexPercent(float _percent)
{
	float percent = std::clamp(_percent, 0.0f, 1.0f);

	m_HPBarDelayTexPercent = m_HPBarTexPercent - percent;

	m_HPBarTexPercent = percent;

	//遅延分を計算
	float hpBarDelayOffset = m_HPBarTexLength.x * m_size * m_HPBarTexPercent;

	// 遅延バーの描画位置
	m_HPBarDelayTex2DPos.x = m_HPBarTex2DPos.x + hpBarDelayOffset;

	// rectを計算
	float totalSrcWidth = m_HPBarTexLength.x;
	long left = static_cast<long>(totalSrcWidth * percent);
	long w = static_cast<long>(totalSrcWidth * m_HPBarDelayTexPercent);
	long top = 0;
	long height = static_cast<long>(m_HPBarTexLength.y);
	m_HPBarDelayTexRect = { left, top, w, height };
	m_HPBarTexProgress = 1.0f;

}

//遅れて減る演出なし
// _percent ... HPの割合(0〜1)
void HPBar::SetHPBarTexPercentNODelayOffset(float _percent)
{
	float percent = std::clamp(_percent, 0.0f, 1.0f);

	m_HPBarDelayTexPercent = m_HPBarTexPercent - percent;

	m_HPBarTexPercent = percent;
}

//表示するレベルをセット
// _LV ... レベル
void HPBar::SetLV(int _LV)
{
	m_LV = _LV;
}

//=============================================
// その他の処理
//=============================================

//消すときの処理(今は何もしない)
void HPBar::Delete()
{
	m_isExpired = true;
}

//遅れて減るバーの描画前の処理
void HPBar::HPBarDelayPreDraw()
{
	if (m_HPBarTexProgress <= 0) { return; }

	m_HPBarTexProgress -= DeltaTime::Instance().GetGameDeltaTime() / m_HPBarDelayTexPercentDownSpeed;
	float progress = std::clamp(m_HPBarTexProgress, 0.0f, 1.0f);

	if (m_HPBarTexProgress <= 0)
	{
		m_HPBarTexProgress = 0;
	}
}

//画面上の座標をセット(バーの左端の位置も計算する)
// _pos ... 画面上の座標(バーの中心)
void HPBar::Set2DPos(const Math::Vector2& _pos)
{
	m_2DPos = _pos;
	m_HPBarBackTex2DPos = { m_2DPos.x - m_HPBarBackTexLength.x / 2.0f * m_size ,m_2DPos.y };
	m_HPBarTex2DPos = { m_2DPos.x - m_HPBarTexLength.x / 2.0f * m_size ,m_2DPos.y };
	m_HPBarDelayTex2DPos = { m_2DPos.x - m_HPBarTexLength.x / 2.0f * m_size ,m_2DPos.y };
	m_HPBarIconFrameTex2DPos = { m_HPBarBackTex2DPos.x - m_HPBarIconFrameTexLength.x / 2.0f * m_size ,m_2DPos.y };
}
