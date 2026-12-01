//---- 自分のヘッダー ----
#include "DamageOverlay.h"		//被ダメージ時の画面演出

//初期化
void DamageOverlay::Init()
{
	if (!m_spDamageOverlayTex)
	{
		m_spDamageOverlayTex = std::make_shared<KdTexture>();
		m_spDamageOverlayTex->Load("Asset/Textures/GameUI/Effect/DamageOverlay/DamageOverlay.png");
	}
}

//更新前の処理
void DamageOverlay::PreUpdate()
{
}

//更新(だんだん薄くする)
void DamageOverlay::Update()
{
	float dt = DeltaTime::Instance().GetGameDeltaTime();

	if (m_damageOverlayAlpha > 0.0f)
	{
		m_damageOverlayAlpha -= m_damageOverlayFadeSpeed * dt;
		if (m_damageOverlayAlpha < 0.0f)
		{
			m_damageOverlayAlpha = 0.0f;
		}

	}
}

//画面の端を赤くする画像を描く
void DamageOverlay::DrawSprite()
{
	if (!m_spDamageOverlayTex) { return; }
	Math::Color darkRed = { 0.706f, 0.0f, 0.0f, m_damageOverlayAlpha };

	KdShaderManager::Instance().m_spriteShader.DrawTex(m_spDamageOverlayTex, 0, 0, nullptr, &darkRed);
}
