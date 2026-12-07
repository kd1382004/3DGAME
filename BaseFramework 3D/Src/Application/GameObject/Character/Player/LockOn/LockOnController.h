#pragma once

class EnemyBase;
class EnemyManager;
class CameraBase;

//狙っている敵を決めるクラス
class LockOnController
{
public:

	//---- 設定 ----

	//候補の敵を取る相手をセット
	void SetEnemyManager(const std::shared_ptr<EnemyManager>& _sp) { m_wpEnemyManager = _sp; }

	//向きの基準にするカメラをセット
	void SetCamera(const std::shared_ptr<CameraBase>& _sp) { m_wpCamera = _sp; }

	//---- 基本の処理 ----

	//毎フレームの更新(死んだ・遠くなった敵を外す)
	// _ownerPos ... プレイヤーの位置
	void Update(const Math::Vector3& _ownerPos);

	//ロックする・外すを切り替える
	// _ownerPos ... プレイヤーの位置
	void Toggle(const Math::Vector3& _ownerPos);

	//画面の左右にいる次の敵へ切り替える
	// _ownerPos ... プレイヤーの位置
	// _dir ... 1:右 -1:左
	void Switch(const Math::Vector3& _ownerPos, int _dir);

	//ロックを外す
	void Release() { m_wpTarget.reset(); }

	//---- 取得 ----

	//狙っている敵を返す(いなければ nullptr)
	std::shared_ptr<EnemyBase> GetTarget() const { return m_wpTarget.lock(); }

	//ロック中か
	bool IsLockOn() const { return !m_wpTarget.expired(); }

private:

	//狙える敵か(生きていて、距離が範囲内)
	bool IsValid(const std::shared_ptr<EnemyBase>& _spEnemy, const Math::Vector3& _ownerPos, float _range) const;

	//カメラの正面からの角度(度)を返す
	float GetAngleFromCamera(const std::shared_ptr<EnemyBase>& _spEnemy, const Math::Vector3& _ownerPos) const;

	//一番狙いやすい敵を探す
	std::shared_ptr<EnemyBase> FindBest(const Math::Vector3& _ownerPos) const;

	//---- メンバ変数 ----

	//今ロックしている敵
	std::weak_ptr<EnemyBase>    m_wpTarget;

	//候補の敵を探すための敵の管理
	std::weak_ptr<EnemyManager> m_wpEnemyManager;

	//角度を測るためのカメラ
	std::weak_ptr<CameraBase>   m_wpCamera;

	//---- 定数 ----

	//ロックできる距離
	const float UALockRange = 25.0f;
	//ロックを外す距離(少し長くして、境目でチカチカしないようにする)
	const float UAReleaseRange = 30.0f;
	//カメラの正面から何度までを候補にするか
	const float UALockAngle = 60.0f;
	//選ぶときの重み(角度と近さのどちらを重視するか)
	const float UAAngleWeight = 1.0f;	//角度
	const float UADistWeight = 0.5f;		//近さ
};