//---- 自分のヘッダー ----
#include "HitDamage.h"							//ダメージ数字の表示

//---- カメラ ----
#include"../../Camera/CameraBase.h"				//カメラの基底クラス

//---- 便利機能 ----
#include"../../../Info/NumDraw/NumDraw.h"		//数字の画像描画

namespace
{
	//数字を出す位置のランダムの幅(横・奥)
	constexpr float kRandPosXZ = 0.3f;
	//数字を出す位置のランダムの幅(高さ)
	constexpr float kRandPosY = 0.2f;
	//動きをだんだん遅くするときの乗数
	constexpr float kEaseOutPower = 3.0f;
	//会心の数字の大きさの倍率
	constexpr float kCriticalScale = 1.3f;
	//とどめの数字の大きさの倍率
	constexpr float kKillScale = 1.6f;
	//プレイヤーが受けたダメージの数字の大きさの倍率
	constexpr float kPlayerDamageScale = 1.2f;
	//数字の影の透明度の割合
	constexpr float kShadowAlphaRate = 0.6f;
	//会心の数字の色(オレンジ)
	const Math::Color kCriticalColor = { 1.0f, 0.6f, 0.2f, 1.0f };
	//とどめの数字の色(金色)
	const Math::Color kKillColor = { 1.0f, 0.85f, 0.3f, 1.0f };
	//プレイヤーが受けたダメージの数字の色(赤)
	const Math::Color kPlayerDamageColor = { 1.0f, 0.25f, 0.25f, 1.0f };
	//ジャスト回避の反撃の数字の大きさの倍率
	constexpr float kCounterScale = 1.15f;
	//ジャスト回避の反撃の数字の色(青。オーラと同じ色)
	const Math::Color kCounterColor = { 0.45f, 0.85f, 1.0f, 1.0f };
}

//初期化
void HitDamage::Init()
{

}

//更新前の処理
void HitDamage::PreUpdate()
{
	auto it = m_hitDamageList.begin();

	while (it != m_hitDamageList.end())
	{
		if (it->m_timer >= m_popTime + m_holdTime + m_fadeTime)
		{
			// 無効なオブジェクトをリストから削除
			it = m_hitDamageList.erase(it);
		}
		else
		{
			++it;	// 次の要素へイテレータを進める
		}
	}
}

//更新
void HitDamage::Update()
{
	float gdt = DeltaTime::Instance().GetGameDeltaTime();
	float rdt = DeltaTime::Instance().GetRealDeltaTime();

	std::shared_ptr<CameraBase>spCamera = m_wpCamera.lock();
	if (spCamera)
	{
		for (auto& damage : m_hitDamageList)
		{
			Math::Vector3 set3DPos = damage.m_3DPos;
			Math::Vector3 set2DPos;
			spCamera->GetCamera()->ConvertWorldToScreenDetail(set3DPos, set2DPos);
			damage.m_2DPos = { set2DPos.x,set2DPos.y };

			damage.m_timer += rdt;

			//---------- 出た直後（0 〜 m_popTime）：大きく出て縮む ----------
			if (damage.m_timer < m_popTime)
			{
				// 割合（0 → 1）
				float t = damage.m_timer / m_popTime;

				// 最初速く、最後ゆっくり（1 - (1-t)^3）
				float ease = 1.0f - powf(1.0f - t, kEaseOutPower);

				// m_popScale → 1 に縮める
				damage.m_scale = m_popScale + (1.0f - m_popScale) * ease;
			}
			else
			{
				damage.m_scale = 1.0f;
			}

			//---------- 消える時間（m_popTime + m_holdTime 〜 + m_fadeTime）：浮きながら消える ----------
			float fadeStart = m_popTime + m_holdTime;
			if (damage.m_timer >= fadeStart)
			{
				// 割合（0 → 1）。最後は 1 で止める
				float t = (damage.m_timer - fadeStart) / m_fadeTime;
				t = std::clamp(t, 0.0f, 1.0f);

				// 上に浮く
				damage.m_floatY = m_floatDist * t;

				// だんだん透明に
				damage.m_alpha = 1.0f - t;
			}
			else
			{
				// 出た直後・見せる時間は止まって、はっきり見せる
				damage.m_floatY = 0.0f;
				damage.m_alpha = 1.0f;
			}
		}
	}
}

//描画前の処理
void HitDamage::PreDraw()
{

}

//2Dの描画
void HitDamage::DrawSprite()
{
	for (const auto& damage : m_hitDamageList)
	{
		//---------- 種類ごとの色と大きさの倍率 ----------
		Math::Color color = { 1.0f, 1.0f, 1.0f, 1.0f };	// 白
		float typeScale = 1.0f;

		switch (damage.m_type)
		{
		case HitDamageType::Normal:		// 普通：白
			color = { 1.0f, 1.0f, 1.0f, 1.0f };
			typeScale = 1.0f;
			break;
		case HitDamageType::Critical:	// 会心：オレンジ
			color = kCriticalColor;
			typeScale = kCriticalScale;
			break;
		case HitDamageType::Kill:		// とどめ：金色
			color = kKillColor;
			typeScale = kKillScale;
			break;
		case HitDamageType::Player:		// プレイヤーが受けた：赤
			color = kPlayerDamageColor;
			typeScale = kPlayerDamageScale;
			break;
		case HitDamageType::Counter:	// ジャスト回避の反撃：青
			color = kCounterColor;
			typeScale = kCounterScale;
			break;
		}
		color.w = damage.m_alpha;

		//---------- 大きさと位置 ----------
		// 大きさ = 基本 × 種類の倍率 × 出た瞬間の弾み
		float size = m_baseSize * typeScale * damage.m_scale;

		// 浮き上がる分を足す（2D は上がプラス）
		Math::Vector2 pos = damage.m_2DPos;
		pos.y += damage.m_floatY;

		//---------- 影（先に描く） ----------
		// ずらす量は文字の 1 ドット分（大きい数字でも影が見えるように）
		float shadowOff = size;
		Math::Color shadowColor = { 0.0f, 0.0f, 0.0f, damage.m_alpha * kShadowAlphaRate };
		NumDraw::GetInstance().Draw(damage.m_damage, CAligned, { pos.x + shadowOff, pos.y - shadowOff }, shadowColor, size);

		//---------- 本体 ----------
		NumDraw::GetInstance().Draw(damage.m_damage, CAligned, pos, color, size);
	}
}

//=============================================
// 設定
//=============================================

//ダメージ数字を出す
// _damage ... ダメージ量
// _3DPos ... 出す位置(ワールド)
// _type ... 数字の種類
void HitDamage::SetDamage(int _damage, Math::Vector3 _3DPos, HitDamageType _type)
{
	// 当たった位置から少しだけずらす（連続で当てても数字が重ならないように）
	float randX = KdRandom::GetFloat(-kRandPosXZ, kRandPosXZ);
	float randY = KdRandom::GetFloat(-kRandPosY, kRandPosY);
	float randZ = KdRandom::GetFloat(-kRandPosXZ, kRandPosXZ);
	_3DPos += { randX, randY, randZ };

	HitDamageDrawInfo damageInfo;
	damageInfo.m_3DPos = _3DPos;
	damageInfo.m_damage = _damage;
	damageInfo.m_type = _type;
	m_hitDamageList.push_back(damageInfo);


	if (m_hitDamageList.size() >= m_maxNum)
	{
		m_hitDamageList.erase(m_hitDamageList.begin());
	}
}
