//---- 自分のヘッダー ----
#include "EnemyBase.h"										//敵の基底クラス

//---- シーン ----
#include"../../../Scene/SceneManager.h"						//シーンの管理
#include"../../../Scene/GameScene/GameScene.h"				//ゲームシーン

//---- カメラ ----
#include"../../Camera/CameraBase.h"							//カメラの基底クラス

//---- プレイヤー ----
#include"../Player/PlayerBase.h"							//プレイヤー

//---- 敵 ----
#include"Attack/AttackShape.h"								//敵の攻撃判定の形
#include"EnemyCrowdController/EnemyCrowdController.h"		//敵同士の押し合い・群れ制御

//---- 武器 ----
#include"../../Weapon/ComboStep/ComboStepSaveLoad.h"		//コンボの保存・読み込み

//---- アイテム ----
#include"../../DropCoin/DropCoin.h"							//敵が落とすコイン
#include"../../DropExp/DropExp.h"								//敵が落とす経験値の結晶

//---- マップ ----
#include"../../Terrains/Map/MapManager.h"					//マップの管理・経路探索

//---- UI ----
#include"../../UI/UIManager.h"								//UIの管理
#include"../../UI/HPBar/HPBar.h"							//HPバー
#include"../../UI/AttackGauge/AttackGauge.h"					//攻撃(溜め)ゲージ
#include"../../../Info/AssetPath/AssetPath.h"		//Assetのファイルのパス
#include"../../../Info/Constant/Constant.h"		//2つ以上のファイルで使う定数

#include"../../../Info/JsonUtil/JsonUtil.h"		//JSONの読み書き

namespace
{
	//標準の予兆の光のエフェクト(イベントの名前が空のときに使う)
	const std::string kDefaultGlowEffectPath = "WarnGlow/WarnGlow.efkefc";

	//気づいた声の大きさ
	constexpr float kNoticeSEVol = 0.9f;
	//当たった音の大きさ
	constexpr float kHitSEVol = 0.7f;
	//倒されたときのエフェクトの大きさ
	constexpr float kDeathEffectSize = 3.0f;
	//LV1つで増えるコインの割合
	constexpr float kCoinUpPerLV = 0.15f;
	//移動アニメの再生速度の倍率の下限・上限(速くしすぎると足がバタバタして見えるので止める)
	constexpr float kMoveAnimeRateMin = 0.5f;
	constexpr float kMoveAnimeRateMax = 3.0f;
	//レベルの数字の色(プレイヤーより高い:赤 / 同じ:白 / 低い:灰色)
	const Math::Color kLVHigherColor = { 1.0f, 0.4f, 0.35f, 1.0f };
	const Math::Color kLVSameColor = { 1.0f, 1.0f, 1.0f, 1.0f };
	const Math::Color kLVLowerColor = { 0.6f, 0.6f, 0.6f, 1.0f };
	//LV1 のときの経験値の結晶1つあたりの経験値
	constexpr int kExpOrbBaseVal = 5;
	//経験値の結晶を一度に出す最大の数(ボスで出しすぎないように)
	constexpr int kExpOrbMaxNum = 12;
	//LV1つで増えるHPの割合
	constexpr float kHPUpPerLV = 0.20f;
	//LV1つで増える攻撃力の割合
	constexpr float kEnemyAttackUpPerLV = 0.1f;
	//LV1つで増える防御力
	constexpr float kDefenseUpPerLV = 0.3f;
	//ルートモーションを止める時間(クロスフェード0.1〜0.2秒より少し長く)
	constexpr float kRootMotionCancelTime = 0.4f;
	//横のレイを出す角度の割合
	constexpr float kRayAngleRate = 0.7f;
	//壁までの距離の最小
	constexpr float kMinHitDist = 0.1f;
	//道を探し直す間隔(秒)
	constexpr float kRepathTime = 0.3f;
	//効果音が聞こえる距離
	constexpr float kSEDistance = 20.0f;
	//カメラが揺れる距離
	constexpr float kShakeDistance = 30.0f;
	//予兆の光の時間の初期値
	constexpr float kDefaultGlowTime = 0.3f;
	//移動の長さの最小
	constexpr float kMinMoveLength = 0.01f;
	//攻撃イベントのエフェクトの大きさ
	constexpr float kEventEffectSize = 2.0f;
}

//=============================================
// 基本の処理
//=============================================

//初期化
void EnemyBase::Init()
{
	if (!m_spCrowdController)
	{
		m_spCrowdController = std::make_shared<EnemyCrowdController>();
	}



	LoadCharaStatus(m_charaDefaultStatusFilePath);
	m_baseStatus = m_status;

	if (!m_spCharaModel) { return; }

	auto spData = m_spCharaModel->GetData();

	if (!spData) { return; }

	const auto& meshNodeIndices = spData->GetDrawMeshNodeIndices();

	if (meshNodeIndices.empty()) { return; }

	// 全メッシュの頂点をまとめる（複数メッシュ対応）
	std::vector<Math::Vector3> allPositions;
	for (int nodeIndex : meshNodeIndices)
	{
		const auto& node = spData->GetOriginalNodes()[nodeIndex];
		if (!node.m_spMesh) { continue; }
		const auto& positions = node.m_spMesh->GetVertexPositions();
		allPositions.insert(allPositions.end(), positions.begin(), positions.end());
	}

	if (allPositions.empty()) { return; }

	// ローカル空間の OBB を生成
	DirectX::BoundingOrientedBox localOBB;
	DirectX::BoundingOrientedBox::CreateFromPoints(
		localOBB,
		allPositions.size(),
		allPositions.data(),
		sizeof(Math::Vector3)
	);

	m_frustumBox = KdCollider::BoxInfo(0, localOBB);
}

//更新前の処理
void EnemyBase::PreUpdate()
{
	std::shared_ptr<PlayerBase>spPlayer = m_wpPlayer.lock();
	if (spPlayer)
	{
		m_playerPos = spPlayer->GetPos();
	}
}

//更新
void EnemyBase::Update()
{



}

//更新後の処理
void EnemyBase::PostUpdate()
{
	CharacterBase::PostUpdate();
	EnemyAnimeModeUpdate();



	//if (!m_isInView) { return; }
	//// プレイヤーとの距離が一定以内の場合のみ、またはボスのみライトを追加
	//Math::Vector3 diff = m_playerPos - m_pos;
	//if (diff.LengthSquared() < 25.0f * 25.0f) // 25m以内のみ
	//{
	//	KdShaderManager::Instance().WorkAmbientController().AddPointLight(
	//		{ 10, 10, 10 },
	//		10,
	//		m_pos + Math::Vector3(0, 1, 0)
	//	);
	//}
}

//描画前の処理
void EnemyBase::PreDraw()
{
	//カメラに映ってるかどうか
	std::shared_ptr<CameraBase>spCamera = m_wpCamera.lock();
	if (spCamera)
	{
		m_isInView = CheckInScreen(spCamera->GetBoundingFrustum(), m_frustumBox);


		std::shared_ptr<HPBar>spHPBar = m_wpHPBar.lock();
		if (!spHPBar) { return; }

		std::shared_ptr<AttackGauge>spAttackGauge = m_wpAttackGauge.lock();
		if (!spAttackGauge) { return; }

		if (m_isDead)
		{
			spHPBar->SetDrawFlg(false);
			spAttackGauge->SetDrawFlg(false);
			return;
		}


		//プレイヤーがロックオン中かどうか
		bool isLockOn = false;		//誰かをロックしている
		bool isLockTarget = false;	//ロックされているのが自分
		if (std::shared_ptr<PlayerBase> spPlayer = m_wpPlayer.lock())
		{
			std::shared_ptr<EnemyBase> spLockTarget = spPlayer->WorkLockOn().GetTarget();
			if (spLockTarget)
			{
				isLockOn = true;
				isLockTarget = (spLockTarget.get() == this);
			}
		}

		//ロックオン中は、ロックした敵の情報だけ見せる
		if (isLockOn && !isLockTarget)
		{
			spHPBar->SetDrawFlg(false);
			spAttackGauge->SetDrawFlg(false);
			return;
		}

		if (m_isInView)
		{
			Math::Vector3 dist = m_playerPos - m_pos;

			//ロックした敵は少し遠く(ロックできる距離)でも見せる
			if (dist.Length() < 20 || isLockTarget)
			{
				spHPBar->SetDrawFlg(true);
				spAttackGauge->SetDrawFlg(true);
			}
			else
			{
				spHPBar->SetDrawFlg(false);
				spAttackGauge->SetDrawFlg(false);
			}
		}
		else
		{
			spHPBar->SetDrawFlg(false);
			spAttackGauge->SetDrawFlg(false);
		}
	}
}

//=============================================
// 設定
//=============================================

//出現位置をセット
// _pos ... 出現位置
void EnemyBase::SetSpawnPos(const Math::Vector3& _pos)
{

	m_spawnPos = _pos;
	m_pos = _pos;



	std::shared_ptr<MapManager>spMapManager = m_wpMapManager.lock();

	if (spMapManager)
	{
		Node* spawnNode = spMapManager->WorldToNode(m_spawnPos);
		if (spawnNode)
		{
			m_spawnPos = spMapManager->NodeToWorld(spawnNode);
		}
	}


	m_mWorld.Translation(m_pos);
}

//UIの管理にHPバーなどを登録する
// _spUIManager ... UIの管理
void EnemyBase::AddUIList(std::shared_ptr<UIManager> _spUIManager)
{
	if (_spUIManager)
	{
		std::shared_ptr<HPBar>spHPBar = std::make_shared<HPBar>();
		spHPBar->Init();
		spHPBar->SetLV(m_status.m_LV);
		m_wpHPBar = spHPBar;
		_spUIManager->AddUIObj(spHPBar);



		std::shared_ptr<AttackGauge>spAttackGauge = std::make_shared<AttackGauge>();
		spAttackGauge->Init();
		m_wpAttackGauge = spAttackGauge;
		_spUIManager->AddUIObj(spAttackGauge);
		SetAttackGaugePercent(1);
	}


	HPPosPostUpdate();
}

// レベル設定・取得
// _lv ... レベル
void EnemyBase::SetLV(int _lv)
{

	_lv += KdRandom::GetInt(-1, 1);

	m_status.m_LV = std::max(1, _lv);
	ApplyLevelStatus();
	auto spHPBar = m_wpHPBar.lock();
	if (spHPBar)
	{
		spHPBar->SetLV(m_status.m_LV);
		spHPBar->SetHPBarTexPercent(m_status.m_HP.m_nowHP / m_status.m_HP.m_maxHP);
	}
}

//=============================================
// その他の処理
//=============================================

//プレイヤーを探す
void EnemyBase::SearchPlayer()
{
	Math::Vector3 dir = m_mWorld.Backward();
	dir.Normalize();

	Math::Vector3 toPlayer = (m_playerPos - m_pos);
	toPlayer.Normalize();

	float dot = dir.Dot(toPlayer);

	float cosView = cosf(DirectX::XMConvertToRadians(m_viewAngle * 0.5f));

	if (dot > cosView)
	{
		// 視界に入っている
		float dist = Math::Vector3::Distance(m_pos, m_playerPos);

		if (dist < m_viewDistance)
		{
			// 敵の目線からプレイヤーへの遮蔽物（壁）チェック
			Math::Vector3 eyePos = m_pos + Math::Vector3(0, 1.0f, 0);
			Math::Vector3 toPlayerDir = (m_playerPos + Math::Vector3(0, 1.0f, 0)) - eyePos;
			float playerDist = toPlayerDir.Length();
			toPlayerDir.Normalize();
			KdCollider::RayInfo sightRay(
				KdCollider::TypeBump | KdCollider::TypeCameraOcclusion,
				eyePos,
				toPlayerDir,
				playerDist
			);
			bool isBlocked = false;
			for (auto& wpObj : m_wpHitObjectList)
			{
				if (auto spObj = wpObj.lock())
				{
					if (spObj->Intersects(sightRay, nullptr))
					{
						isBlocked = true; // 壁で遮られている！
						break;
					}
				}
			}
			// 壁で遮られていない時だけ追跡開始
			if (!isBlocked)
			{
				//見つけた瞬間だけ「気づいた」音
				if (!m_playerChaseFlg && !m_isDead)
				{
					PlayMaterialSE("Asset/Sound/SE/Enemy/Notice/", kNoticeSEVol);
				}

				m_playerChaseFlg = true;

				//アニメーション
				m_animeChangeFlg = true;
				m_enemyAnimeMode = EnemyAnimeMode::EnemyAnimeMode_Run;
			}
		}
	}

	if (m_pDebugWire)
	{
		m_pDebugWire->AddDebugLine(m_pos, dir, m_viewDistance);
	}
}

//プレイヤーを追いかける
void EnemyBase::PlayerChase()
{
	float dist = (m_playerPos - m_pos).Length();

	if (dist > m_loseSightDistance)
	{

		if (m_stayTime > 0)
		{

			if (m_stayTime == m_lostSightWaitTime)
			{
				//アニメーション
				m_animeChangeFlg = true;
				m_enemyAnimeMode = EnemyAnimeMode::EnemyAnimeMode_Idle;
			}


			m_stayTime -= DeltaTime::Instance().GetGameDeltaTime();
			return;
		}
		else
		{
			m_playerChaseFlg = false;
			m_returnSpawnPosFlg = true;

			//アニメーション
			m_animeChangeFlg = true;
			m_enemyAnimeMode = EnemyAnimeMode::EnemyAnimeMode_Walk;
		}
	}
	else
	{
		if (m_stayTime != m_lostSightWaitTime)
		{
			//アニメーション
			m_animeChangeFlg = true;
			m_enemyAnimeMode = EnemyAnimeMode::EnemyAnimeMode_Run;
		}


		m_stayTime = m_lostSightWaitTime;
	}



	if (m_pDebugWire)
	{
		m_pDebugWire->AddDebugLine(m_pos, m_moveVec, m_loseSightDistance);
	}

	std::shared_ptr<PlayerBase>spPlayer = m_wpPlayer.lock();
	if (spPlayer)
	{
		spPlayer->SetIsDetectedByEnemy(m_playerChaseFlg);
	}


	if (m_playerChaseFlg)
	{
		if (!m_spCrowdController) { return; }

		Math::Vector3 dir = m_playerPos - m_pos;

		// 止まっているときは「走り出す距離」、走っているときは「止まる距離」と比べる
		bool isStopped = (m_enemyAnimeMode == EnemyAnimeMode::EnemyAnimeMode_Idle);
		float stopDist = isStopped ? m_playerChaseResumeDir : m_playerChaseDir;

		if (stopDist > dir.Length())
		{

			if (m_enemyAnimeMode == EnemyAnimeMode::EnemyAnimeMode_Run)
			{

				m_animeChangeFlg = true;
				m_enemyAnimeMode = EnemyAnimeMode::EnemyAnimeMode_Idle;
			}
			return;
		}
		else
		{
			if (m_enemyAnimeMode == EnemyAnimeMode::EnemyAnimeMode_Idle)
			{

				m_animeChangeFlg = true;
				m_enemyAnimeMode = EnemyAnimeMode::EnemyAnimeMode_Run;
			}
		}

		m_spCrowdController->Update(this, DeltaTime::Instance().GetGameDeltaTime());
		m_pos += m_moveVec * m_status.m_moveSpeed.m_nowSpeed * DeltaTime::Instance().GetGameDeltaTime();
	}

}

//攻撃をくらった処理
// _damage ... ダメージ量
// _knockbackDistance ... ふっとばし距離
// _knockbackDir ... ふっとばし方向
// _hitStunTime ... のけぞり時間
// _isCritical ... クリティカルかどうか
// _ignoreRate ... 防御無視
// _hitPos ... 当たった位置(ダメージ数字を出す場所。nullptrなら頭の上)
// _isCounter ... ジャスト回避の反撃コンボの攻撃か(ダメージ数字を青くする)
void EnemyBase::OnAttackHit(float _damage, float _knockbackDistance, const Math::Vector3& _knockbackDir, float _hitStunTime, bool _isCritical, float _ignoreRate, const Math::Vector3* _hitPos, bool _isCounter)
{
	m_playerChaseFlg = true;

	//実際に減ったHPを知るために、当たる前のHPを覚えておく(ひるみ用)
	const float hpBefore = m_status.m_HP.m_nowHP;

	CharacterBase::OnAttackHit(_damage, _knockbackDistance, _knockbackDir, _hitStunTime, _isCritical, _ignoreRate, _hitPos, _isCounter);

	//ひるみ：パターン攻撃中に、最大HPの m_flinchRate 以上のダメージを受けたら攻撃を止める
	if (m_attackFlg && !m_isDead && m_flinchRate > 0.0f)
	{
		m_flinchValue += std::max(0.0f, hpBefore - m_status.m_HP.m_nowHP);
		if (m_flinchValue >= m_status.m_HP.m_maxHP * m_flinchRate)
		{
			m_flinchValue = 0.0f;
			EndPattern();	//待ち時間とクールタイムは普通に入る

			//ひるんだ音
			PlayMaterialSE("Asset/Sound/SE/Enemy/Flinch/", 1.0f);
		}
	}

	// エフェクトを出す位置：当たった位置。分からないときはキャラの座標
	const Math::Vector3 effectPos = _hitPos ? *_hitPos : m_pos;

	switch (m_material)
	{
	case EnemyMaterial::Flesh:
		KdEffekseerManager::GetInstance().Play("Hit/Material/Flesh/Hit_Flesh.efkefc", effectPos, kHitEffectSize, 1.0f, false);
		break;
	case EnemyMaterial::Stone:
		KdEffekseerManager::GetInstance().Play("Hit/Material/Stone/Hit_Stone.efkefc", effectPos, kHitEffectSize, 1.0f, false);
		break;
	case EnemyMaterial::Metal:
		KdEffekseerManager::GetInstance().Play("Hit/Material/Metal/Hit_Metal.efkefc", effectPos, kHitEffectSize, 1.0f, false);
		break;
	case EnemyMaterial::Num:
		break;
	default:
		break;
	}

	// 当たった音（質感ごと。武器の当たる音に重ねて鳴らす）
	PlayMaterialSE(kHitSEFolderPath, kHitSEVol);



}

//攻撃パターンを読み直す(エディターで保存したときに呼ぶ。パターンを使わない敵は何もしない)
void EnemyBase::ReloadAttackPatterns()
{
	//パターンを使わない敵は何もしない
	if (m_patternFilePath.empty()) { return; }

	//攻撃中なら終わらせてから読み直す(番号がずれないように)
	if (m_attackFlg)
	{
		EndPattern();
	}

	LoadAttackPatterns();
}

//=============================================
// 基本の処理
//=============================================

//解放
void EnemyBase::Release()
{
	//パターン攻撃の当たり判定が残っていたら消す
	CancelPattern();

	std::shared_ptr<HPBar>spHPBar = m_wpHPBar.lock();
	if (spHPBar)
	{
		spHPBar->Delete();
	}

	std::shared_ptr<AttackGauge>spAttackGauge = m_wpAttackGauge.lock();
	if (spAttackGauge)
	{
		spAttackGauge->Delete();
	}
}

//=============================================
// 設定
//=============================================

//死んだときの処理
void EnemyBase::SetDead()
{
	m_animeChangeFlg = true;
	m_enemyAnimeMode = EnemyAnimeMode::EnemyAnimeMode_Die;


	std::shared_ptr<GameScene>spGameScene = m_wpGameScene.lock();
	if (spGameScene)
	{
		spGameScene->AddEnemyKill();
	}


	//---- 経験値の結晶を落とす処理(コインと同じ仕組み。拾ったときに経験値が入る) ----
	{
		// LV1 で m_exp、1上がるごとに +15%
		float expScale = 1.0f + (m_status.m_LV - 1) * kCoinUpPerLV;
		int totalExp = static_cast<int>(std::round(m_exp * expScale));  // 合計exp
		totalExp = 100000;
		if (totalExp > 0)
		{
			// 1つあたりの量も同じ倍率で増やす → 数はレベルに関係なくほぼ一定(多すぎるときは上限で止める)
			int expVal = std::max(1, static_cast<int>(std::round(kExpOrbBaseVal * expScale)));
			int expNum = std::clamp(totalExp / expVal, 1, kExpOrbMaxNum);
			expVal = totalExp / expNum;
			// 割り切れなかった余りは最後の1つに足して、合計がずれないようにする
			int remainder = totalExp - expVal * expNum;

			for (int i = 0; i < expNum; i++)
			{
				std::shared_ptr<DropExp> spDropExp = std::make_shared<DropExp>();
				spDropExp->Init();
				spDropExp->SetPos(m_pos);
				spDropExp->SetValue(i == expNum - 1 ? expVal + remainder : expVal);
				spDropExp->SetPlayer(m_wpPlayer.lock());
				SceneManager::Instance().AddObject(spDropExp);
			}
		}
	}

	switch (m_material)
	{
	case EnemyMaterial::Flesh:
		KdEffekseerManager::GetInstance().Play("Death/Flesh/Death_Flesh.efkefc", m_pos, kDeathEffectSize, 1.0f, false);
		break;
	case EnemyMaterial::Stone:
		KdEffekseerManager::GetInstance().Play("Death/Stone/Death_Stone.efkefc", m_pos, kDeathEffectSize, 1.0f, false);
		break;
	case EnemyMaterial::Metal:
		KdEffekseerManager::GetInstance().Play("Death/Metal/Death_Metal.efkefc", m_pos, kDeathEffectSize, 1.0f, false);
		break;
	case EnemyMaterial::Num:
		break;
	default:
		break;
	}

	// 倒れた音（質感ごと）
	PlayMaterialSE("Asset/Sound/SE/Enemy/Death/", 1.0f);



	//---- コインを落とす処理 ----

	// LV1 で m_coin、1上がるごとに +15%
	float coinScale = 1.0f + (m_status.m_LV - 1) * kCoinUpPerLV;
	int totalCoin = static_cast<int>(std::round(m_coin * coinScale));  // 合計額

	// 0コインなら何も出さない
	if (totalCoin <= 0) { return; }

	const int baseCoinVal = 10;   // LV1 のときの1枚あたりの額

	// 1枚あたりの額も同じ倍率で増やす → 枚数はレベルに関係なくほぼ一定
	int coinVal = std::max(1, static_cast<int>(std::round(baseCoinVal * coinScale)));
	int coinNum = std::max(1, totalCoin / coinVal);
	// 枚数が決まったので、割り切れなかった余りを出す
	int remainder = totalCoin - coinVal * coinNum;

	for (int i = 0; i < coinNum; i++)
	{
		std::shared_ptr<DropCoin> spDropCoin = std::make_shared<DropCoin>();
		spDropCoin->Init();
		spDropCoin->SetPos(m_pos);
		// 余りは最後の1枚に足して、合計がずれないようにする
		spDropCoin->SetValue(i == coinNum - 1 ? coinVal + remainder : coinVal);
		spDropCoin->SetPlayer(m_wpPlayer.lock());
		SceneManager::Instance().AddObject(spDropCoin);
	}

}

//攻撃ゲージの溜まり具合をセット
// _percent ... 溜まり具合(0〜1)
void EnemyBase::SetAttackGaugePercent(float _percent)
{
	std::shared_ptr<AttackGauge>spAttackGauge = m_wpAttackGauge.lock();
	if (!spAttackGauge) { return; }
	spAttackGauge->SetAttackGaugeTexPercent(_percent);
}

//=============================================
// その他の処理
//=============================================

//レベルに合わせてステータスを決める
void EnemyBase::ApplyLevelStatus()
{
	if (m_status.m_LV <= 1) { return; }

	// 階層（LV）ごとにステータスを強化
	float hpScale = 1.0f + (m_status.m_LV - 1) * kHPUpPerLV;
	float attackScale = 1.0f + (m_status.m_LV - 1) * kEnemyAttackUpPerLV;
	float defenseAdd = static_cast<float>(m_status.m_LV - 1) * kDefenseUpPerLV;

	m_status.m_HP.m_maxHP = std::round(m_baseStatus.m_HP.m_baseHP * hpScale);
	m_status.m_HP.m_nowHP = m_status.m_HP.m_maxHP;

	m_status.m_attack.m_baseAttackPower = std::round(m_baseStatus.m_attack.m_baseAttackPower * attackScale);
	m_status.m_attack.m_nowAttack = m_status.m_attack.m_baseAttackPower + m_status.m_attack.m_addAttack;

	m_status.m_defense.m_baseDefensePower += defenseAdd;
	m_status.m_defense.m_nowDefense = m_status.m_defense.m_baseDefensePower + m_status.m_defense.m_addDefense;
}

//状態に合わせてアニメーションを変える
void EnemyBase::EnemyAnimeModeUpdate()
{
	if (!m_spAnimator) { return; }
	if (!m_spCharaModel) { return; }

	//攻撃中は段の m_speed の速さ、移動中は移動の速さに合わせた速さで再生する
	const float animeRate = m_attackFlg ? m_animeSpeedRate : m_animeSpeedRate * CalcMoveAnimeRate();
	m_spAnimator->AdvanceTime(m_spCharaModel->WorkNodes(), 60 * animeRate);

	//m_cancelRootMotion の段は、アニメ自体の前後の動き(腰の骨の x・z)を打ち消す
	//(Giant の AttackJumpSlamAnimeUpdate と同じ。上下の動きは残す)
	//攻撃が終わった後も、次のアニメへのクロスフェード中は前の攻撃の前後の動きが混ざるので、少しの間打ち消し続ける
	//(これが無いと、ジャンプ攻撃の後に一瞬すごく前へ動いて見える)
	if (!m_rootMotionNodeName.empty())
	{
		const AttackStepExtra* extra = m_attackFlg ? GetNowStepExtra() : nullptr;
		if (extra && extra->m_cancelRootMotion)
		{
			m_rootMotionCancelTimer = kRootMotionCancelTime;		// クロスフェード(0.1〜0.2秒)より少し長く
		}
		else if (m_rootMotionCancelTimer > 0.0f)
		{
			m_rootMotionCancelTimer -= DeltaTime::Instance().GetGameDeltaTime();
		}

		if (m_rootMotionCancelTimer > 0.0f)
		{
			auto* rootNode = m_spCharaModel->FindWorkNode(m_rootMotionNodeName);
			if (rootNode)
			{
				Math::Vector3 trans = rootNode->m_localTransform.Translation();
				trans.x = 0;
				trans.z = 0;
				rootNode->m_localTransform.Translation(trans);
			}
		}
	}

	m_spCharaModel->CalcNodeMatrices();
}

//移動アニメの再生速度の倍率(今の移動の速さ ÷ 足が進む速さ。移動中でなければ1)
//戻り値 ... 倍率
float EnemyBase::CalcMoveAnimeRate() const
{
	float strideSpeed = 0.0f;
	if (m_enemyAnimeMode == EnemyAnimeMode::EnemyAnimeMode_Walk) { strideSpeed = m_walkAnimeStrideSpeed; }
	else if (m_enemyAnimeMode == EnemyAnimeMode::EnemyAnimeMode_Run) { strideSpeed = m_runAnimeStrideSpeed; }

	if (strideSpeed <= 0.0f) { return 1.0f; }
	return std::clamp(m_status.m_moveSpeed.m_nowSpeed / strideSpeed, kMoveAnimeRateMin, kMoveAnimeRateMax);
}

//HPバーの位置を更新する
void EnemyBase::HPPosPostUpdate()
{

	Math::Vector3 set2DPos;

	std::shared_ptr<CameraBase>spCamera = m_wpCamera.lock();
	if (!spCamera) { return; }

	Math::Vector3 set3DPos = m_pos;
	set3DPos.y += 5;
	spCamera->GetCamera()->ConvertWorldToScreenDetail(set3DPos, set2DPos);

	std::shared_ptr<HPBar>spHPBar = m_wpHPBar.lock();
	if (spHPBar)
	{

		set2DPos.y += 40;
		std::shared_ptr<CameraBase>spCamera = m_wpCamera.lock();
		spHPBar->Set2DPos({ set2DPos.x,set2DPos.y });

		//レベルの数字の色(プレイヤーより高い:赤 / 同じ:白 / 低い:灰色)
		if (std::shared_ptr<PlayerBase> spPlayer = m_wpPlayer.lock())
		{
			const int diff = m_status.m_LV - spPlayer->GetLV();
			if (diff > 0) { spHPBar->SetLVColor(kLVHigherColor); }
			else if (diff < 0) { spHPBar->SetLVColor(kLVLowerColor); }
			else { spHPBar->SetLVColor(kLVSameColor); }
		}
	}


	//攻撃ゲージ
	std::shared_ptr<AttackGauge>spAttackGauge = m_wpAttackGauge.lock();
	if (spAttackGauge)
	{
		set2DPos.y -= 20;
		spAttackGauge->Set2DPos({ set2DPos.x,set2DPos.y });
	}
}

// 壁などの遮蔽物を考慮した視界スポットライトの有効照射距離を計算
// _eyePos ... 目の位置
// _dir ... 見ている向き
// _maxDist ... 見える最大の距離
// _halfAngleDeg ... 視界の半分の角度(度)
float EnemyBase::CalcSightLightDistance(const Math::Vector3& _eyePos, const Math::Vector3& _dir, float _maxDist, float _halfAngleDeg)
{
	float hitDist = _maxDist;

	// レイを飛ばす方向（正面、左右の視野方向）
	std::vector<Math::Vector3> rayDirs;
	rayDirs.push_back(_dir); // 正面

	// 左右の視野端へのレイ（壁に対して斜めの時にも突き抜けを防ぐ）
	float rad = DirectX::XMConvertToRadians(_halfAngleDeg * kRayAngleRate);
	Math::Matrix rotL = Math::Matrix::CreateRotationY(rad);
	Math::Matrix rotR = Math::Matrix::CreateRotationY(-rad);
	rayDirs.push_back(Math::Vector3::TransformNormal(_dir, rotL));
	rayDirs.push_back(Math::Vector3::TransformNormal(_dir, rotR));

	for (const auto& rDir : rayDirs)
	{
		KdCollider::RayInfo ray(
			KdCollider::TypeBump | KdCollider::TypeCameraOcclusion,
			_eyePos,
			rDir,
			_maxDist
		);

		for (auto& wpObj : m_wpHitObjectList)
		{
			if (auto spObj = wpObj.lock())
			{
				std::list<KdCollider::CollisionResult> results;
				if (spObj->Intersects(ray, &results))
				{
					for (const auto& ret : results)
					{
						float d = _maxDist - ret.m_overlapDistance;
						if (d < hitDist)
						{
							hitDist = d;
						}
					}
				}
			}
		}
	}

	return std::max(kMinHitDist, hitDist);
}

//出現位置に戻る
void EnemyBase::ReturnSpawnPos()
{
	// スポーン地点に到達しているか判定
	Math::Vector3 toSpawn = m_spawnPos - m_pos;
	toSpawn.y = 0;
	if (toSpawn.Length() < m_wanderRadius)
	{
		m_returnSpawnPosFlg = false;
		m_path.clear();
		m_pathIndex = 0;
		return;
	}

	std::shared_ptr<MapManager> spMapManager = m_wpMapManager.lock();
	if (spMapManager)
	{
		m_repathTimer -= DeltaTime::Instance().GetGameDeltaTime();

		// 経路が空、末尾到達、またはタイマー満了で経路再計算
		if (m_repathTimer <= 0.0f || m_path.empty() || m_pathIndex >= m_path.size())
		{
			m_repathTimer = kRepathTime;
			Node* start = spMapManager->WorldToNode(m_pos);
			Node* goal = spMapManager->WorldToNode(m_spawnPos);

			if (start && goal)
			{
				m_path = spMapManager->FindPath(start, goal);
				m_pathIndex = 0;
			}
		}

		if (!m_path.empty() && m_pathIndex < m_path.size())
		{
			Node* targetNode = m_path[m_pathIndex];
			Math::Vector3 targetPos = spMapManager->NodeToWorld(targetNode);

			Math::Vector3 dir = targetPos - m_pos;
			dir.y = 0;
			float distToNode = dir.Length();

			// ノード方向ベクトル
			Math::Vector3 toNode = targetPos - m_pos;
			toNode.y = 0;

			// 敵の進行方向とノード方向の内積
			float dot = toNode.Dot(m_moveVec);

			// 1. 距離が近い
			bool nearF = false;

			if (toNode.Length() < kArriveDist)
			{
				nearF = true;
			}

			// 2. ノードを通り過ぎた（進行方向と逆向きになった）
			bool passed = false;
			if (dot < 0.0f)
			{
				passed = true;
			}

			if (nearF || passed)
			{
				m_pathIndex++;

				if (m_pathIndex < m_path.size())
				{
					targetNode = m_path[m_pathIndex];
					targetPos = spMapManager->NodeToWorld(targetNode);

					dir = targetPos - m_pos;
					dir.y = 0;
				}
			}

			if (dir.LengthSquared() > kMinLengthSq)
			{
				dir.Normalize();
				m_moveVec = dir; // 進行方向を更新
				m_pos += m_moveVec * m_status.m_moveSpeed.m_nowSpeed * DeltaTime::Instance().GetGameDeltaTime();
			}
		}
		else
		{
			// ノードが見つからない場合はスポーン地点に向かって直線移動（フォールバック）
			if (toSpawn.LengthSquared() > kMinLengthSq)
			{
				toSpawn.Normalize();
				m_moveVec = toSpawn;
				m_pos += m_moveVec * m_status.m_moveSpeed.m_nowSpeed * DeltaTime::Instance().GetGameDeltaTime();
			}
		}
	}

	if (m_pDebugWire)
	{
		m_pDebugWire->AddDebugLine(m_pos, m_moveVec, m_loseSightDistance);


		// ノード位置に点を描く
		for (auto* node : m_path)
		{
			Math::Vector3 pos = spMapManager->NodeToWorld(node);

			// 小さな点（短い線）
			m_pDebugWire->AddDebugLine(pos, Math::Vector3(0, 1, 0), 10, { 0,0,0,1 });
		}

		// ノード間の線を描く
		for (size_t i = 0; i + 1 < m_path.size(); i++)
		{
			Math::Vector3 a = spMapManager->NodeToWorld(m_path[i]);
			Math::Vector3 b = spMapManager->NodeToWorld(m_path[i + 1]);

			m_pDebugWire->AddDebugLine(a, b - a, (b - a).Length(), { 0,1,0,1 });
		}
	}
}

// 質感（m_material）に合わせた効果音を1回鳴らす
// _folder ... "Asset/Sound/SE/Hit/" など（中に Flesh.wav / Stone.wav がある）
// _volRate ... 音量の倍率
void EnemyBase::PlayMaterialSE(const std::string& _folder, float _volRate)
{
	// 質感ごとのファイル名（Flesh.wav / Stone.wav / Metal.wav）
	std::string file;
	switch (m_material)
	{
	case EnemyMaterial::Flesh:	file = "Flesh.wav";	break;
	case EnemyMaterial::Stone:	file = "Stone.wav";	break;
	case EnemyMaterial::Metal:	file = "Metal.wav";	break;
	default:					return;
	}

	// 1回鳴らすだけなので持っておかない（鳴り終わったら KdAudioManager が片付ける）
	std::shared_ptr<KdSoundInstance3D> spSE = KdAudioManager::Instance().Play3D(_folder + file, m_pos, false);
	if (spSE)
	{
		spSE->SetCurveDistanceScaler(kSEDistance);
		spSE->SetVolume(VOLInfo::Instance().GetMSSEVol() * _volRate);
	}
}

//=============================================
// 攻撃パターン
//=============================================

//m_patternFilePath のパターン一覧を読んで m_patternList に入れる
//戻り値 ... 1つでも読めたらtrue
bool EnemyBase::LoadAttackPatterns()
{
	m_patternList.clear();
	m_nowPatternIndex = -1;
	m_nowStepIndex = -1;
	m_lastPatternIndex = -1;

	// パスが空ならパターンを使わない敵
	if (m_patternFilePath.empty()) { return false; }

	nlohmann::json data;
	if (!JsonUtil::LoadJson(m_patternFilePath, data))
	{
		KdDebugGUI::Instance().AddLog(U8("[Error] パターン一覧が開けません : %s\n"), m_patternFilePath.c_str());
		return false;
	}

	if (!data.is_object() || !data.contains("m_patterns") || !data["m_patterns"].is_array())
	{
		KdDebugGUI::Instance().AddLog(U8("[Error] パターン一覧の形が違います : %s\n"), m_patternFilePath.c_str());
		return false;
	}


	for (const nlohmann::json& j : data["m_patterns"])
	{
		if (!j.is_object()) { continue; }

		AttackPattern pattern;
		pattern.m_name = j.value("m_name", std::string());
		pattern.m_comboFilePath = j.value("m_comboFilePath", std::string());
		pattern.m_minLV = j.value("m_minLV", 1);
		pattern.m_minDistance = j.value("m_minDistance", 0.0f);
		pattern.m_maxDistance = j.value("m_maxDistance", kDefaultMaxDistance);
		pattern.m_weight = j.value("m_weight", 1.0f);
		pattern.m_cooldown = j.value("m_cooldown", 0.0f);
		pattern.m_waitAfter = j.value("m_waitAfter", 0.0f);

		// 段の並びはコンボファイルから読む
		ComboFileData combo;
		if (!ComboStepSaveLoad::Load(pattern.m_comboFilePath, combo) || combo.m_steps.empty())
		{
			KdDebugGUI::Instance().AddLog(U8("[Error] パターン %s : コンボファイルが読めないので飛ばします : %s\n"),
				pattern.m_name.c_str(), pattern.m_comboFilePath.c_str());
			continue;
		}
		pattern.m_steps = combo.m_steps;
		const int stepNum = (int)pattern.m_steps.size();

		// 段ごとの当たり判定の骨
		if (j.contains("m_hitNodes") && j["m_hitNodes"].is_array())
		{
			for (const nlohmann::json& node : j["m_hitNodes"])
			{
				pattern.m_hitNodes.push_back(node.is_string() ? node.get<std::string>() : std::string());
			}
		}

		// 段ごとの特別な設定
		if (j.contains("m_stepExtras") && j["m_stepExtras"].is_array())
		{
			for (const nlohmann::json& extra : j["m_stepExtras"])
			{
				pattern.m_stepExtras.push_back(StepExtraFromJson(extra));
			}
		}

		// 段の数に合わせる(足りない骨は1つ前の段の骨、足りない設定は普通の単発)
		pattern.m_hitNodes.resize(stepNum);
		for (int i = 1; i < stepNum; i++)
		{
			if (pattern.m_hitNodes[i].empty()) { pattern.m_hitNodes[i] = pattern.m_hitNodes[i - 1]; }
		}
		pattern.m_stepExtras.resize(stepNum);

		// 打ち間違いの確認(見つからなくても読み込みは続ける)
		if (m_spCharaModel)
		{
			for (int i = 0; i < stepNum; i++)
			{
				const std::string& anime = pattern.m_steps[i].m_animeName;
				if (!m_spCharaModel->GetAnimation(anime))
				{
					KdDebugGUI::Instance().AddLog(U8("[Warning] パターン %s %d段目 : アニメ %s がモデルにありません\n"),
						pattern.m_name.c_str(), i + 1, anime.c_str());
				}

				const std::string& node = pattern.m_hitNodes[i];
				if (!node.empty() && !m_spCharaModel->FindNode(node))
				{
					KdDebugGUI::Instance().AddLog(U8("[Warning] パターン %s %d段目 : 骨 %s がモデルにありません\n"),
						pattern.m_name.c_str(), i + 1, node.c_str());
				}
			}
		}

		KdDebugGUI::Instance().AddLog(U8("パターン %s : %d段 (LV%d〜)\n"), pattern.m_name.c_str(), stepNum, pattern.m_minLV);
		m_patternList.push_back(pattern);
	}

	return !m_patternList.empty();
}

//全パターンのクールタイムを減らす(進め方5で使う)
void EnemyBase::UpdatePatternCooldown()
{

	float dt = DeltaTime::Instance().GetGameDeltaTime();

	for (auto& list : m_patternList)
	{
		list.m_cooldownTimer -= dt;

		if (list.m_cooldownTimer <= 0)
		{
			list.m_cooldownTimer = 0;
		}
	}
}

//距離・LV・重み・クールタイムで次のパターンを選ぶ(進め方5で使う)
// _distance ... プレイヤーとの距離
// _ignoreCooldown ... trueならクールタイム中のパターンも候補に入れる(普通に選べなかったときの2回目用)
//戻り値 ... 選んだパターンの番号(選べなければ-1)
int EnemyBase::SelectPattern(float _distance, bool _ignoreCooldown)
{
	std::vector<int> candidateList;

	int i = -1;
	for (const auto& list : m_patternList)
	{
		i++;
		if (list.m_weight <= 0)
		{
			continue;
		}
		if (list.m_minLV > GetLV())
		{
			continue;
		}
		if (_distance < list.m_minDistance || _distance > list.m_maxDistance)
		{
			continue;
		}
		if (!_ignoreCooldown && list.m_cooldownTimer > 0)
		{
			continue;
		}

		candidateList.push_back(i);
	}

	//候補が2つ以上あるなら、前に使ったパターンは外す(同じ技が続かないように)
	if (candidateList.size() >= 2)
	{
		candidateList.erase(std::remove(candidateList.begin(), candidateList.end(), m_lastPatternIndex), candidateList.end());
	}

	if (candidateList.size() == 0)
	{
		return -1;
	}


	float weight = 0;
	for (int i = 0; i < candidateList.size(); i++)
	{
		const int index = candidateList[i];
		weight += m_patternList[index].m_weight;
	}
	float weightMax = KdRandom::GetFloat(0, weight);
	for (int i = 0; i < candidateList.size(); i++)
	{
		const int index = candidateList[i];
		weightMax -= m_patternList[index].m_weight;

		if (weightMax <= 0)
		{
			return index;
		}
	}


	return candidateList[candidateList.size() - 1];
}

//今のパターン(攻撃していなければnullptr)
const AttackPattern* EnemyBase::GetNowPattern() const
{
	if (m_nowPatternIndex < 0 || m_nowPatternIndex >= (int)m_patternList.size()) { return nullptr; }
	return &m_patternList[m_nowPatternIndex];
}

//今の段(攻撃していなければnullptr)
const ComboStep* EnemyBase::GetNowStep() const
{
	const AttackPattern* pattern = GetNowPattern();
	if (!pattern) { return nullptr; }
	if (m_nowStepIndex < 0 || m_nowStepIndex >= (int)pattern->m_steps.size()) { return nullptr; }
	return &pattern->m_steps[m_nowStepIndex];
}

//今の段の特別な設定(攻撃していなければnullptr)
const AttackStepExtra* EnemyBase::GetNowStepExtra() const
{
	const AttackPattern* pattern = GetNowPattern();
	if (!pattern) { return nullptr; }
	if (m_nowStepIndex < 0 || m_nowStepIndex >= (int)pattern->m_stepExtras.size()) { return nullptr; }
	return &pattern->m_stepExtras[m_nowStepIndex];
}

//今の段の当たり判定を付ける骨の名前(なければ空)
std::string EnemyBase::GetNowHitNode() const
{
	const AttackPattern* pattern = GetNowPattern();
	if (!pattern) { return std::string(); }
	if (m_nowStepIndex < 0 || m_nowStepIndex >= (int)pattern->m_hitNodes.size()) { return std::string(); }
	return pattern->m_hitNodes[m_nowStepIndex];
}

//今の段の進行度(0〜1)
float EnemyBase::GetNowStepProgress() const
{
	if (!m_spAnimator) { return 0.0f; }

	const float length = m_spAnimator->GetMaxLength();
	if (length <= 0.0f) { return 0.0f; }

	return m_spAnimator->GetTime() / length;
}

//今の段が最後の段か
bool EnemyBase::IsLastStep() const
{
	const AttackPattern* pattern = GetNowPattern();
	if (!pattern) { return true; }
	return m_nowStepIndex >= (int)pattern->m_steps.size() - 1;
}

//段の特別な設定をjsonから作る(書いていない項目は初期値)
// _j ... 段1つ分のjson
//戻り値 ... 段の特別な設定
AttackStepExtra EnemyBase::StepExtraFromJson(const nlohmann::json& _j)
{
	AttackStepExtra extra;
	if (!_j.is_object()) { return extra; }

	// 動き方
	const std::string moveType = _j.value("m_moveType", std::string("None"));
	if (moveType == "Step") { extra.m_moveType = AttackMoveType::Step; }
	else if (moveType == "LeapToTarget") { extra.m_moveType = AttackMoveType::LeapToTarget; }

	extra.m_aimLockEnd = _j.value("m_aimLockEnd", extra.m_aimLockEnd);
	extra.m_moveStart = _j.value("m_moveStart", extra.m_moveStart);
	extra.m_moveEnd = _j.value("m_moveEnd", extra.m_moveEnd);
	extra.m_leapStopDistance = _j.value("m_leapStopDistance", extra.m_leapStopDistance);
	extra.m_cancelRootMotion = _j.value("m_cancelRootMotion", extra.m_cancelRootMotion);

	// 当たり判定の形
	const std::string hitShape = _j.value("m_hitShape", std::string("Bone"));
	if (hitShape == "Circle") { extra.m_hitShape = AttackHitShape::Circle; }
	else if (hitShape == "Box") { extra.m_hitShape = AttackHitShape::Box; }
	extra.m_hitRadius = _j.value("m_hitRadius", extra.m_hitRadius);
	extra.m_hitForward = _j.value("m_hitForward", extra.m_hitForward);

	// 箱の大きさの半分 [横, 高さ, 奥行き]
	if (_j.contains("m_hitBoxSize") && _j["m_hitBoxSize"].is_array() && _j["m_hitBoxSize"].size() == 3)
	{
		const nlohmann::json& size = _j["m_hitBoxSize"];
		extra.m_hitBoxSize = { size[0].get<float>(), size[1].get<float>(), size[2].get<float>() };
	}
	extra.m_warnStart = _j.value("m_warnStart", extra.m_warnStart);

	// イベント
	if (_j.contains("m_events") && _j["m_events"].is_array())
	{
		for (const nlohmann::json& e : _j["m_events"])
		{
			if (!e.is_object()) { continue; }

			AttackEvent ev;
			ev.m_progress = e.value("p", 0.0f);

			const std::string type = e.value("type", std::string("Effect"));
			if (type == "Sound") { ev.m_type = AttackEventType::Sound; }
			else if (type == "CameraShake") { ev.m_type = AttackEventType::CameraShake; }
			else if (type == "Glow") { ev.m_type = AttackEventType::Glow; }

			ev.m_name = e.value("name", std::string());
			ev.m_power = e.value("power", 0.0f);
			ev.m_time = e.value("time", 0.0f);
			ev.m_bone = e.value("bone", std::string());
			extra.m_events.push_back(ev);
		}
	}

	extra.m_specialType = _j.value("m_specialType", std::string());
	return extra;
}

//プレイヤーの方をすぐ向く(m_angle と m_moveVec をプレイヤーへの向きにする)
void EnemyBase::FaceToPlayer()
{
	Math::Vector3 dir = m_playerPos - m_pos;
	dir.y = 0;

	//プレイヤーと同じ位置なら向きを変えない
	if (dir.LengthSquared() < kMinLengthSq) { return; }

	dir.Normalize();

	//前が (sin, 0, cos) になる角度(度)
	m_angle = DirectX::XMConvertToDegrees(atan2(dir.x, dir.z));
	if (m_angle < 0.0f) { m_angle += kDegreePerTurn; }

	//AngleUpdate が古い向きに戻さないように
	m_moveVec = dir;
}

//今の段の踏み込み(m_stepForward)を進める
// _progress ... 今の段の進行度(0〜1)
void EnemyBase::UpdateStepForward(float _progress)
{
	const ComboStep* step = GetNowStep();
	if (!step) { return; }

	// 踏み込み：段の最初から当たり判定が始まるまでに、m_stepForward だけ前へ進む
	if (step->m_stepForward <= 0.0f) { return; }

	const float endRate = std::max(step->m_hitStart, kStepEndRateMin);
	const float target = step->m_stepForward * std::clamp(_progress / endRate, 0.0f, 1.0f);
	const float delta = target - m_stepForwardDone;
	if (delta <= 0.0f) { return; }

	// 向いている方向（m_angle は atan2(x, z) で作っているので、前は (sin, 0, cos)）
	const float rad = DirectX::XMConvertToRadians(m_angle);
	const Math::Vector3 forward = { std::sin(rad), 0.0f, std::cos(rad) };
	const Math::Vector3 nextPos = m_pos + forward * delta;

	// 壁の向こうへは進まない
	if (!RaycastFromTo(nextPos))
	{
		m_pos = nextPos;
	}
	m_stepForwardDone = target;
}

//パターン攻撃の毎フレームの処理(待ち時間・選ぶ・段を進める・攻撃ゲージ)
//各敵の Update から呼ぶ
void EnemyBase::UpdatePatternAttack()
{
	if (m_isDead)
	{
		//倒されたら予兆の光を消す
		StopGlows();
		return;
	}

	//予兆の光を骨に付いていかせる
	UpdateGlows();

	UpdatePatternCooldown();

	//もし見失ってたら攻撃をやめる
	if (!m_playerChaseFlg)
	{
		CancelPattern();
		return;
	}

	if (m_attackFlg)
	{
		//攻撃中は段を進める
		UpdateStep();
	}
	else if (!m_patternList.empty())
	{
		if (m_attackWait > 0)
		{
			//次の攻撃までの待ち
			m_attackWait -= DeltaTime::Instance().GetGameDeltaTime();
		}
		else
		{
			//距離・LV・重み・クールタイムで選ぶ(-1なら今は出せる技がない)
			const float distance = (m_pos - m_playerPos).Length();
			int patternIndex = SelectPattern(distance);

			//クールタイムのせいでこの距離の技が全部使えないときは、クールタイムを無視してもう一度選ぶ
			//(ゲージがたまったのに何もしない、をなくす。待ち時間があるので連発にはならない)
			if (patternIndex < 0)
			{
				patternIndex = SelectPattern(distance, true);
			}

			if (patternIndex >= 0)
			{
				StartPattern(patternIndex);
			}
		}
	}

	//今回の待ちの長さで割る(0では割らない)
	const float gauge = (m_attackWaitNowMax > 0.0f) ? m_attackWait / m_attackWaitNowMax : 0.0f;
	SetAttackGaugePercent(gauge);
}

//パターンを始める
// _patternIndex ... m_patternList の番号
void EnemyBase::StartPattern(int _patternIndex)
{
	if (_patternIndex < 0 || _patternIndex >= (int)m_patternList.size()) { return; }

	m_nowPatternIndex = _patternIndex;
	m_attackFlg = true;
	m_flinchValue = 0.0f;	//ひるみ値はパターンごとに数え直す
	m_enemyAnimeMode = EnemyBase::EnemyAnimeMode_Attack;

	//敵ごとの始めの処理(叫び声など)
	OnPatternStart();

	StartStep(0);
}

//段を始める(向き直し・アニメの切り替え・当たり判定の作り直し)
// _stepIndex ... 何段目か(0が1段目)
void EnemyBase::StartStep(int _stepIndex)
{
	FaceToPlayer();

	m_nowStepIndex = _stepIndex;
	m_hitOn = false;
	m_warnSEPlayed = false;
	m_stepForwardDone = 0.0f;

	const ComboStep* step = GetNowStep();
	const AttackStepExtra* extra = GetNowStepExtra();
	if (!step || !extra)
	{
		EndPattern();
		return;
	}

	//この段の再生速度
	m_animeSpeedRate = step->m_speed;

	//段のアニメに切り替える
	if (m_spAnimator && m_spCharaModel)
	{
		//連続攻撃で同じアニメが続くときも、必ず最初から再生し直す
		//(やり直さないと前の段の途中から続きになり、進行度が最初から終盤になる。突進なら一瞬で着地点へ飛んで見える)
		m_spAnimator->CrossFade(m_spCharaModel->GetAnimation(step->m_animeName), kAttackBlendTime, false, true);
	}

	//イベントを「まだ出していない」に戻す
	m_eventDone.assign(extra->m_events.size(), false);

	//飛びかかりの始まりと着地点
	m_leapStartPos = m_pos;
	m_leapTargetPos = CalcLeapTargetPos(extra);

	//前の段の当たり判定が残っていたら消して、新しく作る
	//(段ごとに作り直すと「もう当てた」がリセットされて、連撃が全部当たる)
	if (std::shared_ptr<AttackShape> spOld = m_wpPatternAttack.lock())
	{
		spOld->FinishAttack();
	}

	std::shared_ptr<AttackShape> spAttack = std::make_shared<AttackShape>();
	m_wpPatternAttack = spAttack;
	spAttack->SetShape(extra->m_hitShape);
	spAttack->SetRadius(extra->m_hitRadius);
	spAttack->SetBoxSize(extra->m_hitBoxSize);
	spAttack->SetPos(GetStepHitCenter());
	spAttack->SetAngleY(m_angle);
	spAttack->SetPlayer(m_wpPlayer.lock());
	SceneManager::Instance().AddObject(spAttack);
}

//攻撃中の毎フレームの処理(移動・当たり判定・イベント・次の段へ・終わり)
void EnemyBase::UpdateStep()
{
	const ComboStep* step = GetNowStep();
	const AttackStepExtra* extra = GetNowStepExtra();
	if (!step || !extra)
	{
		EndPattern();
		return;
	}

	const float progress = GetNowStepProgress();

	//踏み込み(m_stepForward が0なら何もしない)
	UpdateStepForward(progress);

	//飛びかかり(LeapToTarget のときだけ)
	UpdateStepLeap(progress);

	//一品物の攻撃(m_specialType が入っている段だけ)
	if (!extra->m_specialType.empty())
	{
		UpdateSpecialStep(extra->m_specialType, progress);
	}

	std::shared_ptr<AttackShape> spAttack = m_wpPatternAttack.lock();
	if (spAttack)
	{
		//当たり判定の位置と向き
		spAttack->SetPos(GetStepHitCenter());
		spAttack->SetAngleY(m_angle);
		spAttack->SetKnockback(m_patternKnockbackDistance * step->m_knockbackRate, m_mWorld.Backward());

		//予告(Circle・Box)：m_warnStart から当たり判定が終わるまで
		const bool warn = (extra->m_hitShape != AttackHitShape::Bone) &&
			progress >= extra->m_warnStart && progress <= step->m_hitEnd;
		spAttack->SetWarnFlg(warn);

		//当たり判定を出す
		if (progress > step->m_hitStart && !m_hitOn)
		{
			m_hitOn = true;
			spAttack->SetAttackPower(m_status.m_attack.m_nowAttack * step->m_damageRate);
			spAttack->SetAttackFlg(true);
		}

		//当たり判定を止める(判定の物自体は次の段か CancelPattern で消す)
		if (progress > step->m_hitEnd)
		{
			spAttack->SetAttackFlg(false);
		}
	}

	//エフェクト・音・画面の揺れ
	UpdateStepEvents(progress);

	//最後の段はアニメの終わりで終了、それ以外は m_cancelPoint で次の段へ
	if (IsLastStep())
	{
		if (m_spAnimator && m_spAnimator->IsAnimationEnd())
		{
			EndPattern();
		}
	}
	else
	{
		if (progress >= step->m_cancelPoint)
		{
			StartStep(m_nowStepIndex + 1);
			return;
		}
	}
}

//パターンを終わる(クールタイム・待ち時間を入れて走りに戻す)
void EnemyBase::EndPattern()
{
	//次の待ち時間(パターンが分からなければ今までどおり)
	m_attackWait = m_attackWaitMax;

	//使ったパターンを記録する(番号を-1に戻す前に)
	if (m_nowPatternIndex >= 0 && m_nowPatternIndex < (int)m_patternList.size())
	{
		AttackPattern& pattern = m_patternList[m_nowPatternIndex];

		//クールタイムを始める
		pattern.m_cooldownTimer = pattern.m_cooldown;

		//同じ技を続けないために覚えておく
		m_lastPatternIndex = m_nowPatternIndex;

		//m_waitAfter が入っていればその秒数だけ休む
		if (pattern.m_waitAfter > 0.0f)
		{
			m_attackWait = pattern.m_waitAfter;
		}
	}

	//今回の待ちの長さ(攻撃ゲージ用)
	m_attackWaitNowMax = m_attackWait;

	//当たり判定を消して、番号と再生速度を戻す
	CancelPattern();

	//走りに戻す
	m_animeChangeFlg = true;
	m_enemyAnimeMode = EnemyAnimeMode::EnemyAnimeMode_Run;
}

//パターンをこの場でやめる(当たり判定を消して番号を-1に戻すだけ。アニメも待ち時間も触らない)
//死んだとき・見失ったとき・解放するときに使う
void EnemyBase::CancelPattern()
{
	//当たり判定が残っていたら消す
	if (std::shared_ptr<AttackShape> spAttack = m_wpPatternAttack.lock())
	{
		spAttack->FinishAttack();
	}
	//予兆の光も消す
	StopGlows();
	m_attackFlg = false;
	m_hitOn = false;
	m_nowPatternIndex = -1;
	m_nowStepIndex = -1;
	m_animeSpeedRate = 1.0f;

	//アニメ・待ち時間・クールタイムはここでは触らない(EndPattern との違い)
}

//今の段の当たり判定の中心(形と動き方で決まる)
//戻り値 ... 中心の位置
Math::Vector3 EnemyBase::GetStepHitCenter() const
{
	const AttackStepExtra* extra = GetNowStepExtra();
	if (!extra) { return m_pos; }

	//骨に付ける
	if (extra->m_hitShape == AttackHitShape::Bone)
	{
		const std::string hitNode = GetNowHitNode();
		if (!hitNode.empty() && m_spCharaModel)
		{
			auto* node = m_spCharaModel->FindNode(hitNode);
			if (node)
			{
				return (node->m_worldTransform * m_mWorld).Translation();
			}
		}
		return m_pos;
	}

	//飛びかかりの円は着地点に出す
	if (extra->m_moveType == AttackMoveType::LeapToTarget)
	{
		Math::Vector3 target = m_leapTargetPos;
		target.y = m_pos.y;
		return target;
	}

	//円・箱は敵の前 m_hitForward に出す
	const float rad = DirectX::XMConvertToRadians(m_angle);
	const Math::Vector3 forward = { std::sin(rad), 0.0f, std::cos(rad) };
	return m_pos + forward * extra->m_hitForward;
}

//今の段のイベント(エフェクト・音・画面の揺れ)を出す
// _progress ... 今の段の進行度(0〜1)
void EnemyBase::UpdateStepEvents(float _progress)
{
	const AttackStepExtra* extra = GetNowStepExtra();
	if (!extra) { return; }

	//エフェクト・画面の揺れは当たり判定の中心(地面の高さ)に出す
	Math::Vector3 center = GetStepHitCenter();
	center.y = m_pos.y;

	for (int i = 0; i < (int)extra->m_events.size() && i < (int)m_eventDone.size(); i++)
	{
		const AttackEvent& ev = extra->m_events[i];
		if (m_eventDone[i] || _progress < ev.m_progress) { continue; }
		m_eventDone[i] = true;

		switch (ev.m_type)
		{
		case AttackEventType::Effect:
			if (!ev.m_name.empty())
			{
				KdEffekseerManager::GetInstance().Play(ev.m_name, center, kEventEffectSize, 1.0f, false);
			}
			break;
		case AttackEventType::Sound:
			if (!ev.m_name.empty())
			{
				std::shared_ptr<KdSoundInstance3D> spSE = KdAudioManager::Instance().Play3D(ev.m_name, center, false);
				if (spSE)
				{
					spSE->SetCurveDistanceScaler(kSEDistance);
					spSE->SetVolume(VOLInfo::Instance().GetMSSEVol());
				}
			}
			break;
		case AttackEventType::CameraShake:
			CameraShakeAt(center, ev.m_time, ev.m_power, kShakeDistance);
			break;
		case AttackEventType::Glow:
			StartGlow(ev);
			break;
		default:
			break;
		}
	}
}

//予兆の光を出す(骨に付いていく)
// _ev ... イベント
void EnemyBase::StartGlow(const AttackEvent& _ev)
{
	std::string boneName = _ev.m_bone;
	if (boneName.empty())
	{
		boneName = GetNowHitNode();
	}

	std::string effectName = _ev.m_name;
	if (effectName.empty())
	{
		effectName = kDefaultGlowEffectPath;
	}


	float size = _ev.m_power;
	if (size <= 0.0f)
	{
		size = 1.0f;
	}

	float time = _ev.m_time;
	if (time <= 0.0f)
	{
		time = kDefaultGlowTime;
	}


	std::weak_ptr<KdEffekseerObject> wpEffect = KdEffekseerManager::GetInstance().Play(effectName, GetBoneWorldPos(boneName), size, 1.0f, false);
	if (wpEffect.expired()) { return; }
	GlowInfo  glow;
	glow.m_wpEffect = wpEffect;
	glow.m_bone = boneName;
	glow.m_timer = time;
	glow.m_path = effectName;
	glow.m_size = size;

	m_glows.push_back(glow);
}

//予兆の光を骨に付いていかせる・時間が来たら消す
void EnemyBase::UpdateGlows()
{
	const float dt = DeltaTime::Instance().GetGameDeltaTime();
	for (auto it = m_glows.begin(); it != m_glows.end(); )	// ← 3つ目は空
	{
		auto spEffect = it->m_wpEffect.lock();

		//1回分の再生が終わっていたら、時間が残っていればもう一度出す(自分でループさせる)
		if (!spEffect)
		{
			if (it->m_timer > 0.0f)
			{
				it->m_wpEffect = KdEffekseerManager::GetInstance().Play(it->m_path, GetBoneWorldPos(it->m_bone), it->m_size, 1.0f, false);
				spEffect = it->m_wpEffect.lock();
			}

			//出し直せなかったら消す
			if (!spEffect)
			{
				it = m_glows.erase(it);
				continue;
			}
		}

		//時間が来たら、止めて一覧から消して次へ
		it->m_timer -= dt;
		if (it->m_timer <= 0.0f)
		{
			spEffect->StopEffect();
			it = m_glows.erase(it);
			continue;
		}

		//まだ光っているので、骨の位置に合わせて次へ
		spEffect->SetPos(GetBoneWorldPos(it->m_bone));
		it++;
	}
}

//予兆の光を全部消す
void EnemyBase::StopGlows()
{
	for (auto& glow : m_glows)
	{
		auto spEffect = glow.m_wpEffect.lock();
		if (spEffect)
		{
			spEffect->StopEffect();
		}
	}
	m_glows.clear();
}

//骨のワールド座標(見つからなければ体の中心あたり)
// _bone ... 骨の名前
//戻り値 ... 位置
Math::Vector3 EnemyBase::GetBoneWorldPos(const std::string& _bone) const
{
	const Math::Vector3 bodyCenter = m_pos + Math::Vector3{ 0.0f, 1.0f, 0.0f };

	if (!m_spCharaModel || _bone.empty())
	{
		return bodyCenter;
	}
	const KdModelWork::Node* node = m_spCharaModel->FindNode(_bone);
	if (!node)
	{
		return bodyCenter;
	}

	return (node->m_worldTransform * m_mWorld).Translation();
}

//飛びかかり・突進の着地点(m_leapStopDistance があればプレイヤーの手前で止める)
Math::Vector3 EnemyBase::CalcLeapTargetPos(const AttackStepExtra* _extra) const
{
	//止まる距離が無ければ、プレイヤーの位置そのもの(飛びかかり)
	if (!_extra || _extra->m_leapStopDistance <= 0.0f) { return m_playerPos; }

	//突進：跳んだ位置からプレイヤーへの向きで、プレイヤーの手前 m_leapStopDistance で止まる
	Math::Vector3 dir = m_playerPos - m_leapStartPos;
	dir.y = 0;
	const float length = dir.Length();
	if (length <= _extra->m_leapStopDistance) { return m_leapStartPos; }

	dir /= length;
	Math::Vector3 target = m_playerPos - dir * _extra->m_leapStopDistance;
	target.y = m_playerPos.y;
	return target;
}

//今の段の飛びかかり(LeapToTarget)を進める
// _progress ... 今の段の進行度(0〜1)
void EnemyBase::UpdateStepLeap(float _progress)
{
	const AttackStepExtra* extra = GetNowStepExtra();
	if (!extra || extra->m_moveType != AttackMoveType::LeapToTarget) { return; }

	//m_aimLockEnd までは、着地点をプレイヤーに合わせ続ける
	if (_progress < extra->m_aimLockEnd)
	{
		m_leapTargetPos = CalcLeapTargetPos(extra);
	}

	//m_moveStart〜m_moveEnd の間に、跳んだ位置から着地点へ動く(高さは重力に任せる)
	if (_progress < extra->m_moveStart) { return; }

	const float moveLength = std::max(extra->m_moveEnd - extra->m_moveStart, kMinMoveLength);
	const float t = std::clamp((_progress - extra->m_moveStart) / moveLength, 0.0f, 1.0f);

	Math::Vector3 pos = m_leapStartPos + (m_leapTargetPos - m_leapStartPos) * t;
	pos.y = m_pos.y;
	m_pos = pos;

	//着地点の方を向く
	Math::Vector3 dir = m_leapTargetPos - m_leapStartPos;
	dir.y = 0;
	if (dir.LengthSquared() > kMinLengthSq)
	{
		dir.Normalize();
		m_moveVec = dir;
		m_angle = DirectX::XMConvertToDegrees(atan2(dir.x, dir.z));
		if (m_angle < 0.0f) { m_angle += kDegreePerTurn; }
	}
}
