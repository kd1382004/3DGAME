#pragma once

#include"../EffectBase.h"		//エフェクトの基底クラス
//被ダメージ時の画面演出
class DamageOverlay:public EffectBase
{
public:

	//---- コンストラクタ・デストラクタ ----

	//コンストラクタ
	DamageOverlay() {};

	//デストラクタ
	~DamageOverlay()override {};

	//---- 基本の処理 ----

	//初期化
	void Init()override;

	//更新前の処理
	void PreUpdate()override;

	//更新(だんだん薄くする)
	void Update()override;

	//画面の端を赤くする画像を描く
	void DrawSprite()override;

	//---- その他の処理 ----

	//ダメージを受けたときに呼ぶ(受けたダメージの割合で濃さを決める)
	// _damage ... 受けたダメージ
	// _maxHP ... 最大HP
	void OnDamaged(float _damage, float _maxHP)
	{
		// 最大体力に対してどれくらい削れたか（0〜1）
		float ratio = _damage / _maxHP;

		// 濃さを調整
		float intensity = std::min(0.7f, ratio * 2.0f);

		m_damageOverlayAlpha = intensity;
	}

	//ジャスト回避に成功したときに呼ぶ(画面の端を青白く光らせる)
	void OnJustEvade()
	{
		m_justEvadeAlpha = m_justEvadeAlphaMax;
	}

private:

	//---- メンバ変数 ----

	//画面の端を赤くする画像
	std::shared_ptr<KdTexture>m_spDamageOverlayTex;

	//今の濃さ(不透明度)
	float m_damageOverlayAlpha = 0.0f;

	//1秒で薄くなる速さ
	float m_damageOverlayFadeSpeed = 1.0f;


	//ジャスト回避の光の画像(画面の端が光る＋集中線)
	std::shared_ptr<KdTexture>m_spJustEvadeTex;


	//ジャスト回避の光の今の濃さ(不透明度)
	float m_justEvadeAlpha = 0.0f;

	//ジャスト回避の光の最初の濃さ
	float m_justEvadeAlphaMax = 0.6f;

	//ジャスト回避の光が1秒で薄くなる速さ(実際の時間で数える。スロー中でも同じ速さで消える)
	float m_justEvadeFadeSpeed = 0.8f;
};
