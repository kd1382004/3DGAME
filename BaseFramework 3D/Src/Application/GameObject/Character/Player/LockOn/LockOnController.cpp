//---- 自分のヘッダー ----
#include "LockOnController.h"		//ロックオン

//---- 使うもの ----
#include"../../Enemy/EnemyBase.h"		//敵の基底クラス
#include"../../Enemy/EnemyManager.h"		//敵の管理
#include"../../../Camera/CameraBase.h"		//カメラの基底クラス
#include"../../../../Info/Constant/Constant.h"		//2つ以上のファイルで使う定数

namespace
{
	//ロックできる距離
	constexpr float kLockRange = 25.0f;
	//ロックを外す距離(少し長くして、境目でチカチカしないようにする)
	constexpr float kReleaseRange = 30.0f;
	//カメラの正面から何度までを候補にするか
	constexpr float kLockAngle = 60.0f;
	//選ぶときの重み(角度と近さのどちらを重視するか)
	constexpr float kAngleWeight = 1.0f;	//角度
	constexpr float kDistWeight = 0.5f;		//近さ
}

//狙える敵か(生きていて、距離が範囲内)
bool LockOnController::IsValid(const std::shared_ptr<EnemyBase>& _spEnemy, const Math::Vector3& _ownerPos, float _range) const
{
	if (!_spEnemy || _spEnemy->GetIsDead()) { return false; }

	Math::Vector3 diff = _spEnemy->GetPos() - _ownerPos;
	diff.y = 0.0f;
	return diff.LengthSquared() <= _range * _range;
}

//カメラの正面からの角度(度)を返す
float LockOnController::GetAngleFromCamera(const std::shared_ptr<EnemyBase>& _spEnemy, const Math::Vector3& _ownerPos) const
{
	std::shared_ptr<CameraBase> spCamera = m_wpCamera.lock();
	if (!spCamera) { return 0.0f; }

	//カメラの正面(水平)
	Math::Vector3 camForward = spCamera->GetRotationYMatrix().Backward();
	camForward.y = 0.0f;
	camForward.Normalize();

	//プレイヤーから敵への向き(水平)
	Math::Vector3 toEnemy = _spEnemy->GetPos() - _ownerPos;
	toEnemy.y = 0.0f;
	if (toEnemy.LengthSquared() < kMinLengthSq) { return 0.0f; }
	toEnemy.Normalize();

	return DirectX::XMConvertToDegrees(std::acos(std::clamp(camForward.Dot(toEnemy), -1.0f, 1.0f)));
}

//一番狙いやすい敵を探す
std::shared_ptr<EnemyBase> LockOnController::FindBest(const Math::Vector3& _ownerPos) const
{
	std::shared_ptr<EnemyManager> spManager = m_wpEnemyManager.lock();
	if (!spManager) { return nullptr; }

	std::shared_ptr<EnemyBase> spBest;
	float bestScore = FLT_MAX;

	for (const auto& spEnemy : spManager->GetEnemyUpdateList())
	{
		if (!IsValid(spEnemy, _ownerPos, kLockRange)) { continue; }

		float angle = GetAngleFromCamera(spEnemy, _ownerPos);
		if (angle > kLockAngle) { continue; }

		float dist = Math::Vector3::Distance(spEnemy->GetPos(), _ownerPos);

		//角度と距離を合わせた点数(小さいほど狙いやすい)
		float score = (angle / kLockAngle) * kAngleWeight + (dist / kLockRange) * kDistWeight;
		if (score < bestScore)
		{
			bestScore = score;
			spBest = spEnemy;
		}
	}
	return spBest;
}

//毎フレームの更新(死んだ・遠くなった敵を外す)
// _ownerPos ... プレイヤーの位置
void LockOnController::Update(const Math::Vector3& _ownerPos)
{
	std::shared_ptr<EnemyBase> spTarget = m_wpTarget.lock();
	if (!spTarget) { return; }

	//死んだ・遠くなったら外す
	if (!IsValid(spTarget, _ownerPos, kReleaseRange)) { Release(); }
}

//ロックする・外すを切り替える
// _ownerPos ... プレイヤーの位置
void LockOnController::Toggle(const Math::Vector3& _ownerPos)
{
	if (IsLockOn()) { Release(); return; }
	m_wpTarget = FindBest(_ownerPos);
}

//画面の左右にいる次の敵へ切り替える
// _ownerPos ... プレイヤーの位置
// _dir ... 1:右 -1:左
void LockOnController::Switch(const Math::Vector3& _ownerPos, int _dir)
{
	std::shared_ptr<EnemyBase> spNow = m_wpTarget.lock();
	std::shared_ptr<EnemyManager> spManager = m_wpEnemyManager.lock();
	std::shared_ptr<CameraBase> spCamera = m_wpCamera.lock();
	if (!spNow || !spManager || !spCamera) { return; }

	//カメラの右方向(水平)
	Math::Vector3 camRight = spCamera->GetRotationYMatrix().Right();
	camRight.y = 0.0f;
	camRight.Normalize();

	std::shared_ptr<EnemyBase> spNext;
	float nearest = FLT_MAX;

	for (const auto& spEnemy : spManager->GetEnemyUpdateList())
	{
		if (spEnemy == spNow) { continue; }
		if (!IsValid(spEnemy, _ownerPos, kLockRange)) { continue; }
		if (GetAngleFromCamera(spEnemy, _ownerPos) > kLockAngle) { continue; }

		//今の敵から見て、右(プラス)か左(マイナス)にどれだけ離れているか
		float side = (spEnemy->GetPos() - spNow->GetPos()).Dot(camRight) * _dir;
		if (side <= 0.0f) { continue; }

		if (side < nearest)
		{
			nearest = side;
			spNext = spEnemy;
		}
	}

	//その方向に敵がいなければ今のまま
	if (spNext) { m_wpTarget = spNext; }
}