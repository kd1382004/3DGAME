//---- 自分のヘッダー ----
#include "EnemyCrowdController.h"		//敵同士の押し合い・群れ制御

//---- 敵 ----
#include"../EnemyBase.h"				//敵の基底クラス
#include"../EnemyManager.h"				//敵の管理
#include"../../../../Info/Constant/Constant.h"		//2つ以上のファイルで使う定数

namespace
{
	//離れる力の強さ
	constexpr float kSeparationWeight = 0.6f;
	//よける力の強さ
	constexpr float kAvoidanceWeight = 1.2f;
	//近すぎて向きが出せない距離
	constexpr float kMinDist = 0.001f;
	//近くの敵を避け始める距離
	constexpr float kCrowdRadius = 2.0f;
	//離れる力の強さ
	constexpr double kSeparationPower = 0.5;
}

//=============================================
// 基本の処理
//=============================================

//敵の移動方向を、ほかの敵とぶつからないように決める
// _enemy ... 動かす敵
// _dt ... デルタタイム(秒)
void EnemyCrowdController::Update(EnemyBase* _enemy, float _dt)
{
	Math::Vector3 toPlayer = CalcToPlayer(_enemy);
	Math::Vector3 separation = CalcSeparation(_enemy);
	Math::Vector3 avoidance = CalcAvoidance(_enemy);

	Math::Vector3 desired =
		toPlayer * 1.0f
		+ separation * kSeparationWeight
		+ avoidance * kAvoidanceWeight;

	if (desired.LengthSquared() > kMinLengthSq)
		desired.Normalize();

	_enemy->SetMoveVec(desired);
}

//=============================================
// その他の処理
//=============================================

//プレイヤーへ向かう
// _enemy ... 計算する敵
Math::Vector3 EnemyCrowdController::CalcSeparation(EnemyBase* _enemy)
{
	Math::Vector3 force = { 0,0,0 };
	float radius = kCrowdRadius;

	auto& enemies = _enemy->GetEnemyManager()->GetEnemyUpdateList();

	for (auto& spOther : enemies)
	{
		if (spOther.get() == _enemy) continue;

		Math::Vector3 diff = _enemy->GetPos() - spOther->GetPos();
		diff.y = 0;

		float dist = diff.Length();
		if (dist < radius && dist > kMinDist)
		{
			force += diff / (dist * dist) * kSeparationPower;
		}
	}

	return force;
}

//敵同士の押し返し
// _enemy ... 計算する敵
Math::Vector3 EnemyCrowdController::CalcAvoidance(EnemyBase* _enemy)
{
	Math::Vector3 force = Math::Vector3::Zero;
	if (!_enemy) return force;

	auto spManager = _enemy->GetEnemyManager();
	if (!spManager) return force;

	const float avoidDist = 0.8f;
	const float avoidDistSq = avoidDist * avoidDist;
	const float maxForce = 1.0f;   // 押し出しの上限

	const Math::Vector3 myPos = _enemy->GetPos();

	for (auto& spOther : spManager->GetEnemyUpdateList())
	{
		if (!spOther || spOther.get() == _enemy) continue;
		// if (other->IsDead()) continue;   // 死亡判定がある場合

		Math::Vector3 diff = myPos - spOther->GetPos();
		diff.y = 0.0f;

		float distSq = diff.LengthSquared();
		if (distSq >= avoidDistSq) continue;   // 遠い敵はここで除外（平方根なし）

		float dist = std::sqrt(distSq);

		Math::Vector3 dir;
		if (dist > kMinDist)
		{
			dir = diff / dist;
		}
		else
		{
			// 完全に重なっている → アドレスの大小で方向を決めてお互い逆に押す
			dir = (_enemy < spOther.get()) ? Math::Vector3(1, 0, 0) : Math::Vector3(-1, 0, 0);
			dist = 0.0f;
		}

		// 近いほど強く押す（0〜1）
		float strength = (avoidDist - dist) / avoidDist;
		force += dir * strength;
	}

	// 押し出しすぎ防止
	if (force.LengthSquared() > maxForce * maxForce)
	{
		force.Normalize();
		force *= maxForce;
	}

	return force;
}

//進行方向の敵からずれる
// _enemy ... 計算する敵
Math::Vector3 EnemyCrowdController::CalcToPlayer(EnemyBase* _enemy)
{
	Math::Vector3 toPlayer = _enemy->GetPlayerPos() - _enemy->GetPos();
	toPlayer.y = 0;
	if (toPlayer.LengthSquared() > kMinLengthSq)
		toPlayer.Normalize();

	return toPlayer;
}
