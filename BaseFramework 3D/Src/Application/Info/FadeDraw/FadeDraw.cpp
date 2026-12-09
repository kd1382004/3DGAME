//---- 自分のヘッダー ----
#include "FadeDraw.h"		//画面フェードの描画
#include"../../Info/AssetPath/AssetPath.h"		//Assetのファイルのパス

//フェードを進める
void FadeDraw::Update()
{
	if (!m_fadeFlg) return;

	// 経過時間を 0.0 ～ 1.0 に正規化
	m_nowTime += DeltaTime::Instance().GetRealDeltaTime();

	float t = m_nowTime / m_time;
	if (t > 1.0f) t = 1.0f;

	// -------------------------
	// フェードタイプ別の処理
	// -------------------------
	switch (m_fadeType)
	{
	case FadeIn:
		// 黒い板の不透明度 1 → 0（画面が明るくなる）
		m_color.w = 1.0f - t;
		break;

	case FadeOut:
		// 黒い板の不透明度 0 → 1（画面が暗くなる）
		m_color.w = t;
		break;
	case NoFade:
		m_color.w = 0.0f;
		break;
	}

	// 終了判定
	if (t >= 1.0f)
	{
		m_fadeFineFlg = true;
	}
}

//フェードの画像を画面全体に描く
void FadeDraw::DrawSprite()
{
	if (!m_fadeFlg) return;
	if (!m_spTex) { return; }

	KdShaderManager::Instance().m_spriteShader.DrawTex(m_spTex, 0, 0, 1280, 720, nullptr, &m_color);

	if (m_fadeFineFlg)
	{
		m_fadeFineFlg = false;
		m_fadeFlg = false;
	}
}

//初期化(画像の読み込み)
void FadeDraw::Init()
{
	if (!m_spTex)
	{
		m_spTex = std::make_shared<KdTexture>();
		m_spTex->Load(kFadeTexPath);
	}
}

//=============================================
// 設定
//=============================================

// _type ... フェードの種類
// _time ... ↑を何秒で終わらせるか
// _color ... フェードの色
void FadeDraw::SetFadeType(FadeType _type, float _time, Math::Color _color)
{
	m_fadeType = _type;
	m_fadeFlg = true;
	//色(透明度は Update で決める)
	m_color.x = _color.x;
	m_color.y = _color.y;
	m_color.z = _color.z;
	m_time = _time;
	m_nowTime = 0.0f;
}
