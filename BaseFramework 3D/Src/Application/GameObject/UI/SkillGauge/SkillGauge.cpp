//---- 自分のヘッダー ----
#include "SkillGauge.h"		//スキルゲージ

namespace
{
	//ゲージの最初の割合
	constexpr double kStartGaugePercent = 0.5;
	//ゲージの透明度
	constexpr double kGaugeAlpha = 0.5;
}

//初期化
void SkillGauge::Init()
{
	if (!m_spGaugeTexture)
	{
		m_spFrameTexture = std::make_shared<KdTexture>();
		m_spFrameTexture->Load("Asset/Textures/GameUI/SkillGage/SkillGage.png");

		m_spGaugeTexture = std::make_shared<KdTexture>();
		m_spGaugeTexture->Load("Asset/Textures/GameUI/SkillGage/FrameTexture.png");

		m_size.x = m_spGaugeTexture->GetInfo().Width;
		m_size.y = m_spGaugeTexture->GetInfo().Height;

		m_gaugePercent = kStartGaugePercent;
	}
}

//更新
void SkillGauge::Update()
{

}

//2Dの描画
void SkillGauge::DrawSprite()
{
	Math::Vector2 pivot = { 0.5f, 0.0f };

	Math::Color color = { 1,1,1,kGaugeAlpha };

	// ① 白枠を描画
	KdShaderManager::Instance().m_spriteShader.DrawTex(
		m_spFrameTexture,
		m_2DPos.x, m_2DPos.y,
		m_size.x, m_size.y,
		nullptr,
		&color,
		pivot
	);

	// ② ゲージ部分を縦に切り抜いて描画
	Math::Rectangle srcRect = {
		0,
		(long)(m_spGaugeTexture->GetHeight() * (1.0f - m_gaugePercent)), // 上から切り落とす
		(long)m_spGaugeTexture->GetWidth(),
		(long)(m_spGaugeTexture->GetHeight() * m_gaugePercent)          // 下側だけ描画
	};

	KdShaderManager::Instance().m_spriteShader.DrawTex(
		m_spGaugeTexture,
		m_2DPos.x, m_2DPos.y,   // 白枠の底に合わせる
		m_size.x, m_size.y * m_gaugePercent,
		&srcRect,
		&color,
		pivot
	);
}
