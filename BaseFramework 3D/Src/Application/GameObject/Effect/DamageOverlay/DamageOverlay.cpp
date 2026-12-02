//---- 自分のヘッダー ----
#include "DamageOverlay.h"		//被ダメージ時の画面演出

//初期化
void DamageOverlay::Init()
{
	//被弾用(血管の線が無い、端から滲む画像。元の絵柄に戻すときは DamageOverlay.png にする)
	if (!m_spDamageOverlayTex)
	{
		m_spDamageOverlayTex = std::make_shared<KdTexture>();
		m_spDamageOverlayTex->Load("Asset/Textures/GameUI/Effect/DamageOverlay/DamageOverlay_v2.png");
	}

	//ジャスト回避用
	if (!m_spJustEvadeTex)
	{
		m_spJustEvadeTex = std::make_shared<KdTexture>();
		m_spJustEvadeTex->Load("Asset/Textures/GameUI/Effect/JustEvade/JustEvadeOverlay.png");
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


	//ジャスト回避の光(スローの影響を受けないように実際の時間で薄くする)
	if (m_justEvadeAlpha > 0.0f)
	{
		m_justEvadeAlpha -= m_justEvadeFadeSpeed * DeltaTime::Instance().GetRealDeltaTime();
		if (m_justEvadeAlpha < 0.0f)
		{
			m_justEvadeAlpha = 0.0f;
		}
	}
}

//画面の端を赤くする画像を描く
void DamageOverlay::DrawSprite()
{
	if (!m_spDamageOverlayTex) { return; }
	Math::Color darkRed = { 0.706f, 0.0f, 0.0f, m_damageOverlayAlpha };

	KdShaderManager::Instance().m_spriteShader.DrawTex(m_spDamageOverlayTex, 0, 0, nullptr, &darkRed);

	//ジャスト回避の光(専用の画像を青白く描く)
	if (m_spJustEvadeTex && m_justEvadeAlpha > 0.0f)
	{
		Math::Color paleBlue = { 0.45f, 0.85f, 1.0f, m_justEvadeAlpha };

		KdShaderManager::Instance().m_spriteShader.DrawTex(m_spJustEvadeTex, 0, 0, nullptr, &paleBlue);
	}
}
