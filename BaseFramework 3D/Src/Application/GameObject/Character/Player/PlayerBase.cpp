//---- 自分のヘッダー ----
#include "PlayerBase.h"												//プレイヤー

//---- シーン ----
#include"../../../Scene/GameScene/GameScene.h"						//ゲームシーン

//---- カメラ ----
#include"../../Camera/CameraBase.h"									//カメラの基底クラス

//---- プレイヤー ----
#include"Action/NextFloorAction/NextFloorAction.h"					//次の階へ進む操作
#include"PlayerInventory/PlayerInventory.h"							//プレイヤーの所持品
#include"PlayerBuffManager/PlayerBuffManager.h"						//プレイヤーのバフ管理
#include"PlayerLV/PlayerLV.h"										//プレイヤーのレベル
#include"PlayerAccessory/PlayerAccessory.h"							//プレイヤーの装着アクセサリー

//---- 武器 ----
#include"../../Weapon/WeaponBase.h"									//武器の基底クラス

//---- アクセサリー ----
#include"../../Accessory/AccessoryManager.h"						//アクセサリーの管理
#include"../../Accessory/Flashlight/Flashlight.h"					//懐中電灯

//---- エフェクト ----
#include"../../Effect/EffectManager.h"								//エフェクトの管理
#include"../../Effect/DamageOverlay/DamageOverlay.h"				//被ダメージ時の画面演出

//---- UI ----
#include"../../UI/UIManager.h"										//UIの管理
#include"../../UI/HPBar/HPBar.h"									//HPバー
#include"../../UI/LVGauge/LVGauge.h"								//プレイヤーのレベル表示
#include"../../UI/UIMap/UIMapManager.h"								//ミニマップの管理
#include"../../UI/UIMap/UIMap_Player/UIMap_Player.h"				//ミニマップのプレイヤーアイコン
#include"../../UI/StaminaGauge/StaminaGauge.h"						//スタミナゲージ
#include"../../UI/SkillGauge/SkillGauge.h"							//スキルゲージ
#include"../../UI/ItemGetUIController/ItemGetUIController.h"		//アイテム入手の表示

//---- 便利機能 ----
#include"../../../Info/KeyInfo/KeyInfo.h"							//キー入力
#include"../../../Info/SE/SEPlayer.h"								//効果音
#include"../../../Info/JsonUtil/JsonUtil.h"		//JSONの読み書き

#include"../Enemy/EnemyBase.h"		//敵の基底クラス
#include"../../../Info/AssetPath/AssetPath.h"		//Assetのファイルのパス
#include"../../../Info/Constant/Constant.h"		//2つ以上のファイルで使う定数
#include"../../../Info/GameData/PlayerWeaponInfo.h"		//プレイヤーの武器の種類

namespace
{
	//回避の加速が終わる割合(0〜1)
	constexpr float kEvasionAccelEnd = 0.3f;

	//回避の最高速度が終わる割合(0〜1)
	constexpr float kEvasionMaxSpeedEnd = 0.8f;
	//無敵中に点滅する間隔(秒。この時間ごとに見える・消えるを切り替える)
	constexpr float kDamageBlinkInterval = 0.04f;
	//この秒数より長く空中にいたら着地の音を鳴らす
	constexpr float kLandSEAirTime = 0.3f;
	//心音を鳴らし始める HP の割合
	constexpr float kHeartbeatHPRate = 0.25f;
	//スタミナ回復力アップのエフェクトのパス
	constexpr const char* kStaminaRegenBoostEffectPath = "StaminaRegenBoost/StaminaRegenBoost.efkefc";
	//攻撃力アップのエフェクト
	constexpr const char* kAttackBoostEffectPath = "AttackBoost/AttackBoost.efkefc";
	//ジャスト回避後にまとう青いオーラのエフェクト
	constexpr const char* kJustEvadeAuraEffectPath = "JustEvadeAura/JustEvadeAura.efkefc";
	//ダメージの大きさ(最大HPに対する割合)に合わせてカメラを揺らす(最小〜最大)
	constexpr float kDamageShakeMinRatio = 0.05f;
	constexpr float kDamageShakeMaxRatio = 0.40f;
	constexpr float kDamageShakeMinPower = 0.25f;
	constexpr float kDamageShakeMaxPower = 0.90f;
	constexpr float kDamageShakeMinTime = 0.20f;
	constexpr float kDamageShakeMaxTime = 0.50f;
	constexpr float kDamageShakeCurve = 0.7f;

	//被弾のアニメに切り替えるときに混ぜる時間
	constexpr float kHitAnimeCrossFade = 0.05;
	//被弾のアニメのこの割合までは動けない
	constexpr float kHitAnimeLockRate = 0.5;

	//ダメージの大きさに合わせて画面をズームする(最小〜最大)
	constexpr float kDamageFovMinAmount = 2;
	constexpr float kDamageFovMaxAmount = 8;
	constexpr float kDamageFovMinTime = 0.18f;
	constexpr float kDamageFovMaxTime = 0.35f;

	//やられたときのスローの速さ
	constexpr double kDeathSlowTimeScale = 0.1;
	//ダメージのエフェクトの大きさ
	constexpr float kDamageEffectSize = 3.0f;
	//着地の音の大きさ
	constexpr float kLandSEVol = 0.8f;
	//スタミナ切れの音の大きさ
	constexpr float kStaminaOutSEVol = 0.8f;
	//止まっているときの速さ(0にしないための小さい値)
	constexpr double kStopSpeed = 0.00000001;
	//エフェクトを出す高さ
	constexpr float kEffectOffsetY = 0.5f;
	//ジャスト回避のエフェクトの大きさ
	constexpr float kJustEvadeEffectSize = 2.0f;
	//ジャスト回避後に反撃を受け付ける時間(秒)
	constexpr float kJustEvadeCounterTime = 2.5f;
	//反撃コンボのダメージ倍率(全段)
	constexpr float kJustEvadeDamageRate = 1.3f;
	//反撃コンボの最終段のノックバック倍率
	constexpr float kJustEvadeFinishKnockbackRate = 2.0f;
	//心臓の音の間隔の割合の最小
	constexpr float kHeartbeatRateMin = 0.5f;
}
//=============================================
// コンストラクタ・デストラクタ
//=============================================

//デストラクタ(ループしている音を止める)
PlayerBase::~PlayerBase()
{
	//ループしている心音はここで止めないとシーンが変わっても鳴り続ける
	if (m_spHeartbeatSE) { m_spHeartbeatSE->Stop(); }
}

//=============================================
// 基本の処理
//=============================================

//初期化
void PlayerBase::Init()
{
	m_keyConfigFilePath = kKeyConfigPath;
	m_charaDefaultStatusFilePath = kPlayerStatusPath;


	LoadKeyConfig(m_keyConfigFilePath);
	SaveKeyConfig(m_keyConfigFilePath);


	KeyInfo::Instance().SetKeyValid(m_keyConfig.m_moveRight);
	KeyInfo::Instance().SetKeyValid(m_keyConfig.m_moveLeft);
	KeyInfo::Instance().SetKeyValid(m_keyConfig.m_moveForward);
	KeyInfo::Instance().SetKeyValid(m_keyConfig.m_moveBackward);
	KeyInfo::Instance().SetKeyValid(m_keyConfig.m_jump);
	KeyInfo::Instance().SetKeyValid(m_keyConfig.m_dash);
	KeyInfo::Instance().SetKeyValid(m_keyConfig.m_evasion);
	KeyInfo::Instance().SetKeyValid(m_keyConfig.m_interact);
	KeyInfo::Instance().SetKeyValid(m_keyConfig.m_attack);
	KeyInfo::Instance().SetKeyValid(m_keyConfig.m_lockOn);
	KeyInfo::Instance().SetKeyValid(m_keyConfig.m_lockOnLeft);
	KeyInfo::Instance().SetKeyValid(m_keyConfig.m_lockOnRight);

	m_pos = {};

	if (!m_spCharaModel)
	{
		m_spCharaModel = std::make_shared<KdModelWork>();
		m_spCharaModel->SetModelData(kPlayerModelPath);

		//アニメータの準備
		m_spAnimator = std::make_shared<KdAnimator>();
		m_spAnimator->SetAnimation(m_spCharaModel->GetAnimation(m_playerAnimeName.m_idleAnime), true);

	}

	if (!m_spNextFloorAction)
	{
		m_spNextFloorAction = std::make_shared<NextFloorAction>();
		m_spNextFloorAction->Init();
		m_spNextFloorAction->SetActionKey(m_keyConfig.m_interact);
	}

	if (!m_spPlayerInventory)
	{
		m_spPlayerInventory = std::make_shared<PlayerInventory>();
		m_spPlayerInventory->Init();
	}


	if (!m_pCollider)
	{
		m_pCollider = std::make_unique<KdCollider>();

		// 歩きのポーズでノード行列を計算してから読む（基本姿勢だと腕を広げた形のため）
		m_spAnimator->AdvanceTime(m_spCharaModel->WorkNodes());
		m_spCharaModel->CalcNodeMatrices();

		// エンプティの位置 = 球の中心、エンプティのスケール = 半径
		const UINT bodyType = KdCollider::Type::TypeBump | KdCollider::Type::TypeDamage;
		m_pCollider->RegisterCollisionShape("Player", m_spCharaModel, bodyType);
	}

	if (!m_spPlayerBuffManager)
	{
		m_spPlayerBuffManager = std::make_shared<PlayerBuffManager>();
	}

	if (!m_spPlayerLV)
	{
		m_spPlayerLV = std::make_shared<PlayerLV>();
	}

	if (!m_pDebugWire)
	{
		m_pDebugWire = std::make_unique<KdDebugWireFrame>();
	}

	if (!m_spPlayerAccessory)
	{
		m_spPlayerAccessory = std::make_unique<PlayerAccessory>();
		m_spPlayerAccessory->Init();
	}

	if (!m_spWalkSE)
	{
		m_spWalkSE = KdAudioManager::Instance().Play("Asset/Sound/SE/Player/Walk.wav", false);
		if (m_spWalkSE) { m_spWalkSE->Stop(); }
	}
	if (!m_spDashSE)
	{
		m_spDashSE = KdAudioManager::Instance().Play("Asset/Sound/SE/Player/Dash.wav", false);
		if (m_spDashSE) { m_spDashSE->Stop(); }
	}
	if (!m_spDamageSE)
	{
		m_spDamageSE = KdAudioManager::Instance().Play("Asset/Sound/SE/Player/Damage.wav", false);
		if (m_spDamageSE) { m_spDamageSE->Stop(); }
	}
	if (!m_spRollSE)
	{
		m_spRollSE = KdAudioManager::Instance().Play("Asset/Sound/SE/Player/Roll.wav", false);
		if (m_spRollSE) { m_spRollSE->Stop(); }
	}
	if (!m_spJumpSE)
	{
		m_spJumpSE = KdAudioManager::Instance().Play("Asset/Sound/SE/Player/Jump.wav", false);
		if (m_spJumpSE) { m_spJumpSE->Stop(); }
	}
}

//更新前の処理
void PlayerBase::PreUpdate()
{
	m_oldPlayerAnimeMode = m_nowPlayerAnimeMode;

	if (m_hitStunFlg)
	{
		m_hitStunTimer -= DeltaTime::Instance().GetRealDeltaTime();
		if (m_hitStunTimer <= 0)
		{
			m_hitStunFlg = false;
		}
	}

	//被弾後の無敵の時間を減らす
	if (m_damageInvincibleTimer > 0.0f)
	{
		m_damageInvincibleTimer -= DeltaTime::Instance().GetRealDeltaTime();
		if (m_damageInvincibleTimer < 0.0f)
		{
			m_damageInvincibleTimer = 0.0f;
		}
	}

	m_isDetectedByEnemyNum = 0;


	if (m_justEvadeCounterTimer > 0.0f)
	{
		m_justEvadeCounterTimer -= DeltaTime::Instance().GetRealDeltaTime();

		if (m_justEvadeCounterTimer <= 0.0f)
		{
			m_justEvadeCounterTimer = 0.0f;
			StopJustEvadeAuraEffect();
		}
	}

}

//更新
void PlayerBase::Update()
{

	//階層移動中(暗転・階層表示・明るくなる間)はプレイヤーを動かさない
	if (auto spGameScene = m_wpGameScene.lock())
	{
		if (spGameScene->IsFloorChanging())
		{
			//次の階へ進むゲージは消しておく(Update を止めると消えずに残るため)
			if (m_spNextFloorAction) { m_spNextFloorAction->Update(false); }
			return;
		}
	}

	if (m_isDead && m_isDeadAnime)
	{
		std::shared_ptr<GameScene>spGameScene = m_wpGameScene.lock();
		if (spGameScene && !m_isGameSceneOut)
		{
			spGameScene->PlayerDefeat();
			m_isGameSceneOut = true;
		}
	}



	//バフのアップデート
	if (m_spPlayerBuffManager)
	{
		m_spPlayerBuffManager->Update();
	}

	LockOnUpdate();

	//////////////////////////////////////////////////////////////]

	//移動
	Move();

	//ジャンプ&重力処理
	JumpAndGravity();

	//回避
	EvasionUpdate();

	if (m_spNextFloorAction)
	{	//やられたらできない
		if (!m_isDead)
		{
			//次の階に行くアクション
			m_spNextFloorAction->Update(m_nextFloorActionFlg);
		}

	}


	WeaponUpdate();

	AngleUpdate();



	CharacterBase::Update();

	//座標行列を作る
	Math::Matrix tMat = Math::Matrix::CreateTranslation(m_pos);

	//回転行列
	Math::Matrix rMat = Math::Matrix::CreateRotationY(DirectX::XMConvertToRadians(m_angle));

	//行列の合成(S * R * T)
	m_mWorld = rMat * tMat;


	PlayerAnimeModeUpdate();


	if (m_spPlayerAccessory)
	{
		m_spPlayerAccessory->Update(this);
	}
}

//更新後の処理
void PlayerBase::PostUpdate()
{


	CharacterBase::PostUpdate();

	std::shared_ptr<UIMap_Player>spUIMap_Player = m_wpUIMap_Player.lock();
	if (spUIMap_Player)
	{
		spUIMap_Player->SetPlayer3DPos(m_pos);

		float miniMapAngle = -(m_angle);
		spUIMap_Player->SetAngle(miniMapAngle);
	}


	// スタミナ管理
	StaminaManager();

	// 着地・スタミナ切れ・心音
	UpdateStatusSE();


	if (m_isDetectedByEnemyNum == 0)
	{
		m_isDetectedByEnemy = false;
	}


	{
		auto spEffect = m_wpHealEffect.lock();
		if (spEffect && spEffect->IsPlaying())
		{
			spEffect->SetPos(m_pos);
		}
	}


	// まとい続けるエフェクト(1周終わるたびに再生し直す)
	const Math::Vector3 auraPos = m_pos + Math::Vector3{ 0, kEffectOffsetY, 0 };

	if (m_isAttackBoostActive)
	{
		UpdateLoopEffect(m_wpAttackBoostEffect, m_attackBoostRequestedFlg, kAttackBoostEffectPath, auraPos);
	}

	if (m_isStaminaRegenBoostActive)
	{
		UpdateLoopEffect(m_wpStaminaRegenBoostEffect, m_staminaRegenBoostRequestedFlg, kStaminaRegenBoostEffectPath, auraPos);
	}

	if (m_isDashActive && m_groundHit)
	{
		Math::Vector3 pos = m_pos;

		auto spEffect = m_wpDashEffect.lock();
		if (!spEffect || !spEffect->IsPlaying())
		{
			// 1周終わったら自分で再生し直す（毎回新しいオブジェクトを受け取る）
			m_wpDashEffect = KdEffekseerManager::GetInstance().Play(
				"Dash/Dash.efkefc", pos, 1.0f, 1.0f, false);
			spEffect = m_wpDashEffect.lock();
		}

		if (spEffect) { spEffect->SetPos(pos); }
	}
	else
	{
		auto spEffect = m_wpDashEffect.lock();
		if (spEffect && spEffect->IsPlaying())
		{
			spEffect->StopEffect();
		}
	}



	if (m_isJustEvadeAuraActive)
	{
		UpdateLoopEffect(m_wpJustEvadeAuraEffect, m_justEvadeAuraRequestedFlg, kJustEvadeAuraEffectPath, auraPos);
	}
}

//影の描画
void PlayerBase::GenerateDepthMapFromLight()
{
}

//描画(被弾後の無敵中は点滅させる)
void PlayerBase::DrawLit()
{
	if (m_damageInvincibleTimer > 0.0f)
	{
		//残り時間を間隔で区切って、奇数番目の区間は描かない
		const int phase = static_cast<int>(m_damageInvincibleTimer / kDamageBlinkInterval);
		if (phase % 2 == 1) { return; }
	}

	CharacterBase::DrawLit();
}

//=============================================
// 取得
//=============================================

//消費アイテムのインベントリリストを取得
const std::vector<Inventory>& PlayerBase::GetConsumableInventoryList()
{
	if (m_spPlayerInventory)
	{
		return m_spPlayerInventory->GetConsumableInventoryList();
	}

	return std::vector<Inventory>();
}

//武器強化素材のインベントリリストを取得
const std::vector<Inventory>& PlayerBase::GetWeaponsStrengtheningInventoryList()
{
	if (m_spPlayerInventory)
	{
		return m_spPlayerInventory->GetWeaponsStrengtheningInventoryList();
	}

	return std::vector<Inventory>();
}

//ボーンの位置(ワールド)を返す
// _boneName ... ボーンの名前
Math::Vector3 PlayerBase::GetBonePosition(std::string _boneName)
{
	if (!m_spCharaModel) return Math::Vector3::Zero;


	//
	auto* node = m_spCharaModel->FindNode(_boneName);
	Math::Vector3 pos = node->m_worldTransform.Translation();
	return pos;
}

//ボーンのワールド行列を返す
// _boneName ... ボーンの名前
//戻り値 ... ボーンのワールド行列
Math::Matrix PlayerBase::GetBoneWorldMatrix(const std::string& _boneName)
{
	if (!m_spCharaModel) { return m_mWorld; }

	auto* node = m_spCharaModel->FindNode(_boneName);
	if (!node) { return m_mWorld; }

	// ボーンの行列（モデル基準） × キャラのワールド行列
	return node->m_worldTransform * m_mWorld;
}

//=============================================
// 設定
//=============================================

//消費アイテムのインベントリリストを設定
// _consumable ... 設定する消費アイテムのリスト
void PlayerBase::SetConsumableInventoryList(const std::vector<Inventory>& _consumable)
{
	if (m_spPlayerInventory)
	{
		m_spPlayerInventory->SetConsumableInventoryList(_consumable);
	}
}

//武器強化素材のインベントリリストを設定
// _weapons ... 設定する武器強化素材のリスト
void PlayerBase::SetWeaponsStrengtheningInventoryList(const std::vector<Inventory>& _weapons)
{
	if (m_spPlayerInventory)
	{
		m_spPlayerInventory->SetWeaponsStrengtheningInventoryList(_weapons);
	}
}

//ゲームシーンをセット
// _spGameScene ... ゲームシーン
void PlayerBase::SetGameScene(const std::shared_ptr<GameScene>& _spGameScene)
{
	m_wpGameScene = _spGameScene;

	if (m_spNextFloorAction)
	{
		m_spNextFloorAction->SetGameScene(_spGameScene);
	}

}

//次の階に行く長押しゲージのUIをセット
// _spNextFloorGaugeUI ... 長押しゲージのUI
void PlayerBase::SetNextFloorGaugeUI(const std::shared_ptr<NextFloorGaugeUI>& _spNextFloorGaugeUI)
{
	if (m_spNextFloorAction)
	{
		m_spNextFloorAction->SetNextFloorGaugeUI(_spNextFloorGaugeUI);
	}
}

//武器を持たせる(コンボも読み込む)
// _spWeapon ... 持たせる武器
void PlayerBase::SetWeapon(const std::shared_ptr<WeaponBase>& _spWeapon)
{
	m_wpWeapon = _spWeapon;

	// コンボファイルのパスは「持ち主のフォルダー + 武器のファイル名」で決めて、武器に読ませる
	m_comboFilePath = m_comboFolder + _spWeapon->GetComboFileName();
	_spWeapon->LoadCombo(m_comboFilePath);

	m_attackCombo = _spWeapon->GetComboList();
}

//座標をセット
// _pos ... 座標
void PlayerBase::SetPos(const Math::Vector3& _pos)
{
	m_pos = _pos;
	m_mWorld.Translation(m_pos);

	std::shared_ptr<UIMap_Player>spUIMap_Player = m_wpUIMap_Player.lock();
	if (spUIMap_Player)
	{
		spUIMap_Player->SetPlayer3DPos(m_pos);

		float miniMapAngle = -(m_angle);
		spUIMap_Player->SetAngle(miniMapAngle);
	}
}

//UIの管理にプレイヤーのUIを登録する
// _spUIManager ... UIの管理
void PlayerBase::AddUIList(std::shared_ptr<UIManager> _spUIManager)
{
	if (_spUIManager)
	{
		std::shared_ptr<HPBar>spHPBar = std::make_shared<HPBar>();
		spHPBar->Init();
		spHPBar->SetSize(2);
		spHPBar->SetMaxHP(m_status.m_HP.m_maxHP);
		spHPBar->Set2DPos({ 0,-260 });
		spHPBar->SetDrawFlg(true);
		spHPBar->SetLV(m_status.m_LV);
		float percent = m_status.m_HP.m_nowHP / m_status.m_HP.m_maxHP;
		spHPBar->SetHPBarTexPercentNODelayOffset(percent);
		spHPBar->SetDrawMemoryFlg(true);
		spHPBar->SetDrawLVIconFlg(false);	//レベルの枠は LVGauge が描く
		m_wpHPBar = spHPBar;
		_spUIManager->AddUIObj(spHPBar);

		//レベル表示(HPバーの左端の、今までレベルの枠があった位置に出す)
		std::shared_ptr<LVGauge>spLVGauge = std::make_shared<LVGauge>();
		spLVGauge->Init();
		spLVGauge->SetSize(2);
		spLVGauge->Set2DPosByRight(spHPBar->GetLVIconPos(), spHPBar->GetLVIconWidth());	//右端をHPバーの元のレベル枠にそろえて左へのばす
		//今のレベルの必要経験値を計算してから、演出なしで今の値に合わせる
		//(ステータスの読み込みは Init より後なので、ここで計算する。しないと最初のレベルだけ初期値の10になる)
		float expPercent = 0.0f;
		if (m_spPlayerLV)
		{
			m_spPlayerLV->CalcNextLevelExp(m_status.m_LV);
			m_spPlayerLV->SetNowExp(m_status.m_exp);	//セーブデータから読み込んだ経験値
			expPercent = m_spPlayerLV->GetExpPercent();
		}
		spLVGauge->SetExpImmediate(m_status.m_LV, expPercent);
		spLVGauge->SetPopupBasePos({ 0,-260 });	//レベルアップの表示はHPバーの上に出す(HPバーと同じ位置)
		spLVGauge->SetDrawFlg(true);
		m_wpLVGauge = spLVGauge;
		_spUIManager->AddUIObj(spLVGauge);

		m_wpUIMap_Player = _spUIManager->GetUIMapManager()->GetUIMap_Player();


		std::shared_ptr<StaminaGauge>spStaminaGauge = std::make_shared<StaminaGauge>();
		spStaminaGauge->Init();
		spStaminaGauge->SetSize(2);
		spStaminaGauge->Set2DPos({ 0,-290 });
		spStaminaGauge->SetMaxStamina(m_status.m_stamina.m_staminaMax);
		m_wpStaminaGauge = spStaminaGauge;
		_spUIManager->AddUIObj(spStaminaGauge);

		std::shared_ptr<ItemGetUIController>spItemGetUIController = std::make_shared<ItemGetUIController>();
		spItemGetUIController->Init();
		_spUIManager->AddUIObj(spItemGetUIController);
		m_spPlayerInventory->SetItemGetUIController(spItemGetUIController);
	}



}

//エフェクトマネージャー
// _spEffectManager ... エフェクトマネージャー
void PlayerBase::SetEffectManager(std::shared_ptr<EffectManager> _spEffectManager)
{

	if (!_spEffectManager) { return; }

	m_wpEffectManager = _spEffectManager;
	if (!m_spDamageOverlay)
	{
		m_spDamageOverlay = std::make_shared<DamageOverlay>();
		m_spDamageOverlay->Init();

		_spEffectManager->AddEffectList(m_spDamageOverlay);
	}


}

//HPMax増加
// _flg ... 増加分体力を回復するか
// _boost ... 増やす量
void PlayerBase::AddMaxHP(int _boost, bool _flg)
{

	m_status.m_HP.m_maxHP += _boost;

	if (_flg)
	{
		m_status.m_HP.m_nowHP += _boost;
	}

	std::shared_ptr<HPBar>spHPBar = m_wpHPBar.lock();
	if (spHPBar)
	{
		float percent = m_status.m_HP.m_nowHP / m_status.m_HP.m_maxHP;
		spHPBar->SetMaxHP(m_status.m_HP.m_maxHP);
		spHPBar->SetHPBarTexPercent(percent);
	}
}

//死んだときの処理
void PlayerBase::SetDead()
{
	m_nowPlayerAnimeMode = PlayerAnimeMode::DeathAnime;
	m_spAnimator->CrossFade(m_spCharaModel->GetAnimation(m_playerAnimeName.m_deathAnime), kAnimeBlendTime, false);

	// 倒れた音（2回呼ばれても1回だけ鳴らす）
	if (!m_isDead)
	{
		std::shared_ptr<KdSoundInstance> spSE = KdAudioManager::Instance().Play("Asset/Sound/SE/Player/Dead.wav", false);
		if (spSE) { spSE->SetVolume(VOLInfo::Instance().GetMSSEVol()); }
	}

	m_isDead = true;

	if (m_spHeartbeatSE) { m_spHeartbeatSE->Stop(); }
}

//レベルをセット
// _LV ... レベル
void PlayerBase::SetLV(int _LV)
{
	m_status.m_LV = _LV;

	//上がる量はレベルアップの表示(LVGauge)と同じ定数を使う
	m_status.m_attack.m_baseAttackPower += kLVUpAddAttack;
	m_status.m_defense.m_baseDefensePower += kLVUpAddDefense;
	m_status.m_defense.m_nowDefense = m_status.m_defense.m_baseDefensePower;
	AddMaxHP(kLVUpAddHP, true);
}

// _gainedExp ... 経験値量
void PlayerBase::AddExp(int _gainedExp)
{
	if (!m_spPlayerLV) { return; }
	

	int upLV = m_spPlayerLV->AddExp(_gainedExp, this);

	//セーブデータに書けるよう、ステータスにも今の経験値を入れておく
	m_status.m_exp = m_spPlayerLV->GetNowExp();

	auto spLVGauge = m_wpLVGauge.lock();
	if(!spLVGauge) { return; }
	spLVGauge->AddLVUpNum(upLV);
	spLVGauge->SetExpPercent(m_spPlayerLV->GetExpPercent());
}

//アクセサリーの管理をセット
// _spAccessoryManager ... アクセサリーの管理
void PlayerBase::SetAccessoryManager(std::shared_ptr<AccessoryManager> _spAccessoryManager)
{
	m_wpAccessoryManager = _spAccessoryManager;

	std::shared_ptr<Flashlight>spFlashlight = std::make_shared<Flashlight>();
	spFlashlight->Init();

	_spAccessoryManager->AddAccessoryList(spFlashlight);

	if (!m_spPlayerAccessory) { return; }
	m_spPlayerAccessory->SetFlashlight(spFlashlight);
}

//武器の種類に合わせて攻撃アニメーションを切り替える
// _info ... 武器の種類(PlayerWeaponInfo)
void PlayerBase::SetPlayerWeaponInfo(int _info)
{
	{
		switch (_info)
		{
		case PlayerWeaponInfo::PlayerWeaponInfo_Dagger:
			m_playerAnimeName.m_attackAnime = m_playerAnimeName.m_daggerAttackAnime;
			break;
		case PlayerWeaponInfo::PlayerWeaponInfo_Sword:
			m_playerAnimeName.m_attackAnime = m_playerAnimeName.m_swordAttackAnime;
			break;

		default:
			break;
		}
		m_playerAnimeName.m_attackAnime;
	}
}

//敵に見つかっているかをセット
// _flg ... 見つかっているか
void PlayerBase::SetIsDetectedByEnemy(bool _flg)
{
	m_isDetectedByEnemy = _flg;
	if (_flg)
	{
		m_isDetectedByEnemyNum++;
	}
}

//=============================================
// その他の処理
//=============================================

//かかっているバフを全部消す
void PlayerBase::ClearAllBuffs()
{
	if (m_spPlayerBuffManager)
	{
		m_spPlayerBuffManager->ClearAllBuffs();
	}
}

// コンボファイルを読み直す（エディターで保存した直後に呼ぶ）
void PlayerBase::ReloadCombo()
{
	std::shared_ptr<WeaponBase> spWeapon = m_wpWeapon.lock();
	if (!spWeapon) { return; }

	// 段の数や中身が変わるので、コンボの途中なら止めてから入れ替える
	CancelCombo();

	if (spWeapon->LoadCombo(m_comboFilePath))
	{
		m_attackCombo = spWeapon->GetComboList();
		KdDebugGUI::Instance().AddLog(U8("コンボを読み直しました : %s\n"), m_comboFilePath.c_str());
	}
}

//攻撃をくらった処理
// _damage ... ダメージ量
// _knockbackDistance ... ふっとばし距離
// _knockbackDir ... ふっとばし方向
// _hitStunTime ... のけぞり時間
// _isCritical ... クリティカルかどうか
// _ignoreRate ... 防御無視
// _hitPos ... 当たった位置(無ければnullptr)
// _isCounter ... ジャスト回避の反撃コンボの攻撃か(ダメージ数字を青くする)
void PlayerBase::OnAttackHit(float _damage, float _knockbackDistance, const Math::Vector3& _knockbackDir, float _hitStunTime, bool _isCritical, float _ignoreRate, const Math::Vector3* _hitPos, bool _isCounter)
{
	//無敵中(デバッグ用)はダメージを受けない
	if (m_godModeFlg) { return; }

	if (m_evasionFlg)
	{
		//この回避でもう演出を出していたら、ダメージを受けないだけ(多段攻撃対策)
		if (m_justEvadeDone) { return; }
		m_justEvadeDone = true;

		//回避で使ったスタミナを戻す
		StaminaHeal(m_evasionCost);

		//しばらくの間、次のコンボを反撃にする
		m_justEvadeCounterTimer = kJustEvadeCounterTime;
		m_isJustEvadeAuraActive = true;
		//スロー
		DeltaTime::Instance().SetTimeScale(kDeathSlowTimeScale);
		DeltaTime::Instance().SetSlowTimer(1);

		//カメラ(視野を広げる)
		std::shared_ptr<CameraBase>spCamera = m_wpCamera.lock();
		if (spCamera)
		{
			spCamera->SetEvasionCamera(1);
		}

		//エフェクト(体の真ん中あたりに出す)
		KdEffekseerManager::GetInstance().Play("JustEvade/JustEvade.efkefc", m_pos + Math::Vector3(0.0f, 1.0f, 0.0f), kJustEvadeEffectSize, 1.0f, false);

		//成功の音
		SEPlayer::Play2D("Asset/Sound/SE/Player/JustEvade.wav", 1.0f);

		//画面の端を青白く光らせる
		if (m_spDamageOverlay)
		{
			m_spDamageOverlay->OnJustEvade();
		}

		return;
	}

	//被弾後の無敵中はダメージを受けない(同じ瞬間に複数の攻撃が当たったときの対策)
	if (m_damageInvincibleTimer > 0.0f) { return; }

	const float hpBefore = m_status.m_HP.m_nowHP;

	CharacterBase::OnAttackHit(_damage, _knockbackDistance, _knockbackDir, _hitStunTime, _isCritical, _ignoreRate, _hitPos, _isCounter);

	//被弾アニメ(倒れたときは SetDead で死亡アニメになっているので、上書きしない)
	if (!m_isDead)
	{
		//攻撃中だったか(CancelCombo の中で m_nowNormalAttack が戻るので、先に調べておく)
		const bool wasAttacking = m_nowNormalAttack || m_chargeAttackFlg;

		//攻撃中なら構えたままの被弾、そうでなければ普通の被弾
		const std::string& hitAnimeName = wasAttacking
			? m_playerAnimeName.m_hitAttackingAnime
			: m_playerAnimeName.m_hitAnime;

		//攻撃中だったら、その攻撃を打ち切る
		if (wasAttacking)
		{
			CancelCombo();

			//CancelCombo では溜めのフラグは戻らないので、ここで戻す(残ると回避できなくなる・溜め攻撃の続きが出る)
			m_chargeAttackFlg = false;
			m_chargeAttackCount = 0;
			m_chargeNeedReleaseFlg = true;
		}

		//被弾アニメに切り替える(切り替えの switch は now と old が違うときしか通らないので、ここで直接流す)
		if (m_spAnimator && m_spCharaModel)
		{
			m_spAnimator->CrossFade(m_spCharaModel->GetAnimation(hitAnimeName), kHitAnimeCrossFade, false);
		}

		//状態を両方そろえる(前のアニメのロックに戻されないように。回避で攻撃を打ち切るときと同じ考え方)
		m_nowPlayerAnimeMode = PlayerAnimeMode::HitAnime;
		m_oldPlayerAnimeMode = PlayerAnimeMode::HitAnime;
	}


	float realDamage = hpBefore - m_status.m_HP.m_nowHP;

	realDamage = std::clamp(realDamage, 0.0f, m_status.m_HP.m_maxHP);

	//しばらく無敵にする
	m_damageInvincibleTimer = m_damageInvincibleTime;

	if (m_spDamageOverlay)
	{
		m_spDamageOverlay->OnDamaged(_damage, m_status.m_HP.m_maxHP);
	}

	if (m_spDamageSE)
	{
		m_spDamageSE->SetVolume(VOLInfo::Instance().GetMSSEVol());
		m_spDamageSE->Play();
	}

	KdEffekseerManager::GetInstance().Play("PlayerDamage/PlayerDamage.efkefc", m_pos, kDamageEffectSize, 1.0f, false);

	if (m_status.m_HP.m_maxHP == 0) { return; }
	float ratio = realDamage / m_status.m_HP.m_maxHP;
	if (ratio == 0) { return; }

	float t = (ratio - kDamageShakeMinRatio) / (kDamageShakeMaxRatio - kDamageShakeMinRatio);
	t = std::clamp(t, 0.0f, 1.0f);
	const float eased = std::pow(t, kDamageShakeCurve);
	const float shakePower = std::lerp(kDamageShakeMinPower, kDamageShakeMaxPower, eased);
	const float shakeTime = std::lerp(kDamageShakeMinTime, kDamageShakeMaxTime, eased);

	// 被弾で画面を揺らす
	CameraShake(shakeTime, shakePower);


	float deg = std::lerp(kDamageFovMinAmount, kDamageFovMaxAmount, eased);
	float time = std::lerp(kDamageFovMinTime, kDamageFovMaxTime, eased);

	auto spCamera =m_wpCamera.lock();
	if(spCamera)
	{
		spCamera->FovPunch(deg, time);
	}
}

//HPを回復する
// _heal ... 回復する量
void PlayerBase::HPHeal(int _heal)
{
	m_status.m_HP.m_nowHP += _heal;
	if (m_status.m_HP.m_nowHP >= m_status.m_HP.m_maxHP)
	{
		m_status.m_HP.m_nowHP = m_status.m_HP.m_maxHP;
	}


	std::shared_ptr<HPBar>spHPBar = m_wpHPBar.lock();
	if (spHPBar)
	{
		spHPBar->SetMaxHP(m_status.m_HP.m_maxHP);
		float percent = m_status.m_HP.m_nowHP / m_status.m_HP.m_maxHP;
		spHPBar->SetHPBarTexPercentNODelayOffset(percent);
	}


	if (_heal > 0)
	{
		m_wpHealEffect = KdEffekseerManager::GetInstance().Play("Heel/HealEffect.efkefc", m_pos, 1.0f, 1.0f, false);
	}
}

//すぐに倒れる(デバッグ用。HPを0にして死亡処理を呼ぶ)
void PlayerBase::DebugKill()
{
	if (m_isDead) { return; }

	m_status.m_HP.m_nowHP = 0;

	std::shared_ptr<HPBar>spHPBar = m_wpHPBar.lock();
	if (spHPBar)
	{
		spHPBar->SetHPBarTexPercentNODelayOffset(0.0f);
	}

	//SetDead の中で m_isDead が立つ(倒れるアニメが終わると GameScene::PlayerDefeat が呼ばれる)
	SetDead();
}

// インベントリ表示時などのSE全停止処理
void PlayerBase::StopSound()
{
	if (m_spWalkSE) { m_spWalkSE->Stop(); }
	if (m_spDashSE) { m_spDashSE->Stop(); }
	if (m_spRollSE) { m_spRollSE->Stop(); }
	if (m_spJumpSE) { m_spJumpSE->Stop(); }
	if (m_spDamageSE) { m_spDamageSE->Stop(); }
	if (m_spHeartbeatSE) { m_spHeartbeatSE->Stop(); }

	std::shared_ptr<WeaponBase> spWeapon = m_wpWeapon.lock();
	if (spWeapon)
	{
		spWeapon->StopWeaponSE();
	}

	// チャージ中に開いた場合はチャージ状態も解除
	m_chargeAttackFlg = false;
	m_chargeAttackCount = 0;
}

//鳴り続けている音(心音)の音量を今の設定に合わせる(ポーズ中も呼ばれる)
void PlayerBase::ApplySoundVolume()
{
	//心音は HP が少ないときだけ鳴っている
	if (!m_spHeartbeatSE || !m_spHeartbeatSE->IsPlaying()) { return; }

	const float maxHP = m_status.m_HP.m_maxHP;
	const float nowHP = m_status.m_HP.m_nowHP;
	if (maxHP <= 0.0f) { return; }

	// HPが減るほど大きく(0.5 〜 1.0)
	float rate = 1.0f - (nowHP / (maxHP * kHeartbeatHPRate)) * kHeartbeatRateMin;
	rate = std::clamp(rate, kHeartbeatRateMin, 1.0f);
	m_spHeartbeatSE->SetVolume(VOLInfo::Instance().GetMSSEVol() * rate);
}

//着地・スタミナ切れ・心音の更新
void PlayerBase::UpdateStatusSE()
{
	//---- 着地 ----
	// ある程度の時間 空中にいてから地面に着いたら鳴らす(段差の上り下りでは鳴らない)
	if (!m_groundHit)
	{
		m_airTime += DeltaTime::Instance().GetGameDeltaTime();
	}
	else
	{
		if (m_airTime >= kLandSEAirTime && !m_isDead)
		{
			SEPlayer::Play2D("Asset/Sound/SE/Player/Land.wav", kLandSEVol);
		}
		m_airTime = 0.0f;
	}

	//---- スタミナ切れ ----
	const float staminaNow = m_status.m_stamina.m_staminaNow;
	if (m_prevStamina > 1.0f && staminaNow <= 1.0f && !m_isDead)
	{
		SEPlayer::Play2D("Asset/Sound/SE/Player/StaminaOut.wav", kStaminaOutSEVol);
	}
	m_prevStamina = staminaNow;

	//---- HPが少ないときの心音 ----
	const float maxHP = m_status.m_HP.m_maxHP;
	const float nowHP = m_status.m_HP.m_nowHP;
	const bool danger = !m_isDead && maxHP > 0.0f && nowHP > 0.0f && nowHP <= maxHP * kHeartbeatHPRate;
	if (danger)
	{
		if (!m_spHeartbeatSE)
		{
			m_spHeartbeatSE = KdAudioManager::Instance().Play("Asset/Sound/SE/Player/Heartbeat.wav", true);
		}
		else if (!m_spHeartbeatSE->IsPlaying())
		{
			m_spHeartbeatSE->Play(true);
		}

		// HPが減るほど大きく(0.5 〜 1.0)
		ApplySoundVolume();
	}
	else if (m_spHeartbeatSE && m_spHeartbeatSE->IsPlaying())
	{
		m_spHeartbeatSE->Stop();
	}
}

//攻撃力アップEffect
void PlayerBase::PlayAttackBoostEffect()
{
	m_isAttackBoostActive = true;

	// 再生中(再生を頼んだばかりも含む)ならそのまま。終わっていれば再生し直す
	UpdateLoopEffect(m_wpAttackBoostEffect, m_attackBoostRequestedFlg, kAttackBoostEffectPath, m_pos + Math::Vector3{ 0, kEffectOffsetY, 0 });
}

//攻撃力アップのエフェクトを止める
void PlayerBase::StopAttackBoostEffect()
{
	m_isAttackBoostActive = false;

	if (auto spEffect = m_wpAttackBoostEffect.lock())
	{
		spEffect->StopEffect();   // 中で SetLoop(false) も呼ばれる
	}
	m_wpAttackBoostEffect.reset();
	m_attackBoostRequestedFlg = false;
}

//スタミナ回復力アップEffect
void PlayerBase::PlayStaminaRegenBoostEffect()
{
	m_isStaminaRegenBoostActive = true;

	// 再生中(再生を頼んだばかりも含む)ならそのまま。終わっていれば再生し直す
	UpdateLoopEffect(m_wpStaminaRegenBoostEffect, m_staminaRegenBoostRequestedFlg, kStaminaRegenBoostEffectPath, m_pos + Math::Vector3{ 0, kEffectOffsetY, 0 });
}

//スタミナ回復力アップのエフェクトを止める
void PlayerBase::StopStaminaRegenBoostEffect()
{
	m_isStaminaRegenBoostActive = false;

	if (auto spEffect = m_wpStaminaRegenBoostEffect.lock())
	{
		spEffect->StopEffect();   // 中で SetLoop(false) も呼ばれる
	}
	m_wpStaminaRegenBoostEffect.reset();
	m_staminaRegenBoostRequestedFlg = false;
}

//武器の更新
void PlayerBase::WeaponUpdate()
{


	//回避中はできない
	if (m_evasionAnimeFlg) { return; }
	//やられたらできない
	if (m_isDead) { return; }

	if (IsHitLock()) { return; }

	//攻撃力の更新
	m_status.m_attack.m_nowAttack = m_status.m_attack.m_baseAttackPower + m_status.m_attack.m_addAttack;


	ComboUpdate();

	if (KeyInfo::Instance().GetValidKeyPush(m_keyConfig.m_attack) && m_normalAttack)
	{
		if(!m_chargeNeedReleaseFlg)
		{
			m_nowPlayerAnimeMode = PlayerBase::SwordAttackAnime;
			m_normalAttackWaitNow = 0;
			m_spAnimator->SetAnimation(m_spCharaModel->GetAnimation(m_playerAnimeName.m_attackAnime), false);

			m_chargeAttackFlg = true;
			m_status.m_stamina.m_staminaRegenFlg = false;
			std::shared_ptr<WeaponBase > spWeapon = m_wpWeapon.lock();
			if (spWeapon)
			{
				float cost = spWeapon->GetChargeAttackMaxCost() * DeltaTime::Instance().GetGameDeltaTime();
				if (!spWeapon->GetChargeTimeMaxFlg())
				{
					if (ConsumeStamina(cost))
					{
						m_chargeAttackCount += DeltaTime::Instance().GetGameDeltaTime() * spWeapon->GetAddChargeTime();
					}
				}

				spWeapon->SetNowChargeTime(m_chargeAttackCount);
			}
		}
	}
	else
	{
		m_chargeNeedReleaseFlg = false;
		m_chargeAttackFlg = false;
		if (m_chargeAttackCount != 0)
		{
			m_nowNormalAttack = true;
			m_normalAttack = false;
			m_chargeAttackCount = 0;
			std::shared_ptr<WeaponBase > spWeapon = m_wpWeapon.lock();
			if (spWeapon)
			{
				m_attackCombo = spWeapon->GetComboList();

				spWeapon->SetAttackFlg(true);
				StartComboStep(0);


				// キャラの向きを一番近い敵の方向に補正
				if (auto target = GetAttackTargetPos(spWeapon))
				{
					Math::Vector3 dir = *target - GetPos();
					dir.y = 0.0f;
					if (dir.LengthSquared() > kMinLengthSq)
					{
						dir.Normalize();
						float angle = DirectX::XMConvertToDegrees(std::atan2(dir.x, dir.z));
						if (angle < 0.0f) { angle += kDegreePerTurn; }
						m_angle = angle;
						// m_moveVec = dir; // 移動にも反映したい場合だけ有効にする
					}
				}

				spWeapon->SetAngle(m_angle);
				spWeapon->ChargeAttackPlay();
			}
		}

	}


	//クールタイム回復
	//  ・溜め中でない
	//  ・攻撃アニメ再生中でない
	//  ・コンボの途中でない
	const bool isAttacking = m_chargeAttackFlg || m_nowNormalAttack || (m_comboStep >= 0);
	if (!isAttacking)
	{
		m_normalAttackWaitNow += 1 * DeltaTime::Instance().GetGameDeltaTime();

		if (m_normalAttackWaitNow > m_normalAttackWaitMax)
		{
			m_normalAttackWaitNow = m_normalAttackWaitMax;
			m_normalAttack = true;
		}
	}

	std::shared_ptr<SkillGauge>spSkillGauge = m_wpSkillGauge.lock();
	if (spSkillGauge)
	{
		spSkillGauge->SetGaugePercent(m_normalAttackWaitNow / m_normalAttackWaitMax);
	}
}

// _filePath ... ファイルパスを書く
void PlayerBase::LoadKeyConfig(std::string _filePath)
{
	ActionKeyConfig cfg;

	nlohmann::json data;
	if (!JsonUtil::LoadJson(_filePath, data))
	{
		KdDebugGUI::Instance().AddLog(U8("[Error] キー設定ファイルが見つからないか、読み込みに失敗しました : %s\n"), _filePath.c_str());
		return;
	}

	// 安全に読み込む（存在チェック付き）
	auto getInt = [&](const char* _key, int _defaultValue = -999)
		{
			if (data.contains(_key) && data[_key].is_number())
				return data[_key].get<int>();
			return _defaultValue;
		};


	int ans = getInt("moveForward");
	if (ans != -999)
	{
		cfg.m_moveForward = ans;
	}

	ans = getInt("moveBackward");
	if (ans != -999)
	{
		cfg.m_moveBackward = ans;
	}

	ans = getInt("moveRight");
	if (ans != -999)
	{
		cfg.m_moveRight = ans;
	}

	ans = getInt("moveLeft");
	if (ans != -999)
	{
		cfg.m_moveLeft = ans;
	}

	ans = getInt("jump");
	if (ans != -999)
	{
		cfg.m_jump = ans;
	}

	ans = getInt("dash");
	if (ans != -999)
	{
		cfg.m_dash = ans;
	}

	ans = getInt("evasion");
	if (ans != -999)
	{
		cfg.m_evasion = ans;
	}

	ans = getInt("attack");
	if (ans != -999)
	{
		cfg.m_attack = ans;
	}

	ans = getInt("interact");
	if (ans != -999)
	{
		cfg.m_interact = ans;
	}

	ans = getInt("lockOn");
	if (ans != -999)
	{
		cfg.m_lockOn = ans;
	}

	ans = getInt("lockOnLeft");
	if (ans != -999)
	{
		cfg.m_lockOnLeft = ans;
	}

	ans = getInt("lockOnRight");
	if (ans != -999)
	{
		cfg.m_lockOnRight = ans;
	}

	m_keyConfig = cfg;
}

//キー設定をファイルに保存する
// _filePath ... 保存するファイルのパス
void PlayerBase::SaveKeyConfig(std::string _filePath)
{
	nlohmann::json data;

	data["moveForward"] = m_keyConfig.m_moveForward;
	data["moveBackward"] = m_keyConfig.m_moveBackward;
	data["moveRight"] = m_keyConfig.m_moveRight;
	data["moveLeft"] = m_keyConfig.m_moveLeft;
	data["jump"] = m_keyConfig.m_jump;
	data["dash"] = m_keyConfig.m_dash;
	data["evasion"] = m_keyConfig.m_evasion;
	data["attack"] = m_keyConfig.m_attack;
	data["interact"] = m_keyConfig.m_interact;
	data["lockOn"] = m_keyConfig.m_lockOn;
	data["lockOnLeft"] = m_keyConfig.m_lockOnLeft;
	data["lockOnRight"] = m_keyConfig.m_lockOnRight;

	JsonUtil::SaveJson(_filePath, data, 4);
}

//移動
void PlayerBase::Move()
{
	//スタンなら移動できない
	if (m_hitStunFlg) { return; }

	//ふっとばしなら移動できない
	if (m_isKnockbackFlg) { return; }

	//回避中は移動できない
	if (m_evasionAnimeFlg) { return; }

	//やられたら移動できない
	if (m_isDead) { return; }

	if (IsHitLock()) { return; }


	//////////////////////////////////////////////////////////////
	//どの方向に行きたいかベクトルを取る
	m_moveVec = Math::Vector3::Zero;

	if (KeyInfo::Instance().GetValidKeyPush(m_keyConfig.m_moveRight))
	{
		m_moveVec.x += 1.0f;
	}

	if (KeyInfo::Instance().GetValidKeyPush(m_keyConfig.m_moveLeft))
	{
		m_moveVec.x += -1.0f;
	}

	if (KeyInfo::Instance().GetValidKeyPush(m_keyConfig.m_moveForward))
	{
		m_moveVec.z += 1.0f;
	}

	if (KeyInfo::Instance().GetValidKeyPush(m_keyConfig.m_moveBackward))
	{
		m_moveVec.z += -1.0f;
	}

	//////////////////////////////////////////////////////////////


	//////////////////////////////////////////////////////////////
	//ベクトルの状態から動いてるかどうかを取る
	if (m_moveVec != Math::Vector3::Zero)
	{
		m_moveMode = MoveMode::MoveWalk;


		//////////////////////////////////////////////////////////////
		//動いてるならベクトルをカメラの向きに合わせる
		std::shared_ptr<CameraBase>spCamera = m_wpCamera.lock();
		if (spCamera)
		{
			m_moveVec = Math::Vector3::TransformNormal(m_moveVec, spCamera->GetRotationYMatrix());
		}
		//////////////////////////////////////////////////////////////


		//////////////////////////////////////////////////////////////
		m_moveVec.Normalize();

		//移動状態から移動速度を求める
		MoveNowSpeedDecision();

		m_moveVec *= m_status.m_moveSpeed.m_nowSpeed * DeltaTime::Instance().GetGameDeltaTime();
		m_pos += m_moveVec;


		if (m_moveMode == MoveMode::MoveWalk)
		{
			if (m_spWalkSE && !m_spWalkSE->IsPlaying() && m_groundHit)
			{
				m_spWalkSE->SetVolume(VOLInfo::Instance().GetMSSEVol());
				m_spWalkSE->Play();
			}
			if (m_spDashSE)
			{
				m_spDashSE->Stop();
			}

		}

		if (m_moveMode == MoveMode::MoveRun)
		{
			if (m_spDashSE && !m_spDashSE->IsPlaying() && m_groundHit)
			{
				m_spDashSE->SetVolume(VOLInfo::Instance().GetMSSEVol());
				m_spDashSE->Play();
			}
			if (m_spWalkSE)
			{
				m_spWalkSE->Stop();
			}

			m_isDashActive = true;
		}
		else
		{
			m_isDashActive = false;
		}


		if (!m_groundHit)
		{
			if (m_spDashSE)
			{
				m_spDashSE->Stop();
			}
			if (m_spWalkSE)
			{
				m_spWalkSE->Stop();
			}
		}


		//////////////////////////////////////////////////////////////

	}
	else
	{
		//動いてないならストップを入れる
		m_moveMode = MoveMode::MoveStop;
		m_nowPlayerAnimeMode = PlayerBase::IdleAnime;

		if (m_spWalkSE)
		{
			m_spWalkSE->Stop();
		}
		if (m_spDashSE)
		{
			m_spDashSE->Stop();
		}

		m_isDashActive = false;
	}
	//////////////////////////////////////////////////////////////
}

//m_status.moveSpeed.nowSpeedを求める
void PlayerBase::MoveNowSpeedDecision()
{
	if (m_chargeAttackFlg || m_nowPlayerAnimeMode == SwordAttackAnime)
	{
		m_moveMode = MoveStop;
	}
	else
	{
		//移動モードの切り替え
		if (KeyInfo::Instance().GetValidKeyPush(m_keyConfig.m_dash, true))
		{
			m_isDash = !m_isDash;
		}

		if (m_isDash)
		{
			if (m_isDetectedByEnemy)
			{
				if (ConsumeStamina(m_status.m_stamina.m_dashStaminaDrainPerSec * DeltaTime::Instance().GetGameDeltaTime()))
				{
					m_moveMode = MoveRun;
				}
				else
				{
					m_moveMode = MoveWalk;
					m_isDash = false;
				}

			}
			else
			{
				m_moveMode = MoveRun;
			}
		}
		else
		{
			m_moveMode = MoveWalk;
		}



	}


	switch (m_moveMode)
	{
	case PlayerBase::MoveWalk:
		m_status.m_moveSpeed.m_nowSpeed = m_status.m_moveSpeed.m_baseSpeed + m_status.m_moveSpeed.m_walkMovePower;
		m_nowPlayerAnimeMode = PlayerBase::WalkAnime;
		break;
	case PlayerBase::MoveRun:
		m_status.m_moveSpeed.m_nowSpeed = m_status.m_moveSpeed.m_baseSpeed + m_status.m_moveSpeed.m_runMovePower;
		m_nowPlayerAnimeMode = PlayerBase::RunAnime;
		break;
	case PlayerBase::MoveStop:
		m_status.m_moveSpeed.m_nowSpeed = kStopSpeed;
		m_nowPlayerAnimeMode = PlayerBase::RunAnime;
		break;
	default:
		break;
	}
}

//ジャンプ&重力処理
void PlayerBase::JumpAndGravity()
{



	//スタンならorふっとばし or 回避中 なら　移動できない
	if (m_hitStunFlg || m_isKnockbackFlg || m_evasionAnimeFlg || m_isDead)
	{
		ApplyGravity();
		return;
	}

	if (m_groundHit)
	{
		m_jumpFlg = true;
	}
	m_jumpFlg = true;
	//////////////////////////////////////////////////////////////
	//ジャンプ処理
	if (KeyInfo::Instance().GetValidKeyPush(m_keyConfig.m_jump, true, true))
	{
		if (m_jumpFlg)
		{
			m_jumpPower = 60;
			m_gravity = -m_jumpPower;
			m_jumpFlg = false;

			if (m_spJumpSE)
			{
				m_spJumpSE->SetVolume(VOLInfo::Instance().GetMSSEVol());
				m_spJumpSE->Play();
			}
			if (m_spDashSE) { m_spDashSE->Stop(); }
			if (m_spWalkSE) { m_spWalkSE->Stop(); }
		}

	}
	//////////////////////////////////////////////////////////////


	//////////////////////////////////////////////////////////////
	// 重力処理
	//キャラクターには常に重力がかかる
	ApplyGravity();

	//////////////////////////////////////////////////////////////
}

//アニメーションの状態が変わったらアニメーションを切り替える
void PlayerBase::PlayerAnimeModeUpdate()
{


	if (!m_spAnimator) { return; }
	if (!m_spCharaModel) { return; }

	switch (m_oldPlayerAnimeMode)
	{
	case PlayerBase::PickUpAnime:
	case PlayerBase::SwordAttackAnime:
	case PlayerBase::PunchAttackAnime:
	case PlayerBase::RollAnime:
	case PlayerBase::HitAnime:

		if (!m_spAnimator->IsAnimationEnd())
		{
			m_nowPlayerAnimeMode = m_oldPlayerAnimeMode;
		}
		else
		{

			if (m_evasionAnimeFlg)
			{
				m_evasionAnimeFlg = false;
			}

			std::shared_ptr<WeaponBase > spWeapon = m_wpWeapon.lock();
			if (spWeapon)
			{
				spWeapon->SetAttackFlg(false);
				m_nowNormalAttack = false;
			}
		}

		break;
	default:
		break;
	}

	if (m_nowPlayerAnimeMode != m_oldPlayerAnimeMode)
	{
		switch (m_nowPlayerAnimeMode)
		{
		case PlayerBase::IdleAnime:
			m_spAnimator->CrossFade(m_spCharaModel->GetAnimation(m_playerAnimeName.m_idleAnime), kAnimeBlendTime, true);
			break;
		case PlayerBase::WalkAnime:
			m_spAnimator->CrossFade(m_spCharaModel->GetAnimation(m_playerAnimeName.m_walkAnime), kAnimeBlendTime, true);
			break;
		case PlayerBase::RunAnime:
			m_spAnimator->CrossFade(m_spCharaModel->GetAnimation(m_playerAnimeName.m_runAnime), kAnimeBlendTime, true);
			break;
		case PlayerBase::PickUpAnime:
			m_spAnimator->CrossFade(m_spCharaModel->GetAnimation(m_playerAnimeName.m_pickUpAnime), kAnimeBlendTime, false);
			break;
		case PlayerBase::SwordAttackAnime:
			m_spAnimator->CrossFade(m_spCharaModel->GetAnimation(m_playerAnimeName.m_attackAnime), kAttackBlendTime, false);
			break;
		case PlayerBase::PunchAttackAnime:
			m_spAnimator->CrossFade(m_spCharaModel->GetAnimation(m_playerAnimeName.m_punchAttackAnime), kAttackBlendTime, false);
			break;
		case PlayerBase::RollAnime:
			m_spAnimator->CrossFade(m_spCharaModel->GetAnimation(m_playerAnimeName.m_evasionAnime), kAttackBlendTime, false);
			break;
		case PlayerBase::DeathAnime:
			m_spAnimator->CrossFade(m_spCharaModel->GetAnimation(m_playerAnimeName.m_deathAnime), kAnimeBlendTime, false);
			break;
		case PlayerBase::HitAnime:
			m_spAnimator->CrossFade(m_spCharaModel->GetAnimation(m_playerAnimeName.m_hitAnime), kHitAnimeCrossFade, false);
			break;
		default:
			break;
		}
	}



	m_spAnimator->AdvanceTime(m_spCharaModel->WorkNodes(), 100 * m_animeSpeedRate);
	m_spCharaModel->CalcNodeMatrices();


	//
	auto* handNode = m_spCharaModel->FindNode("Weapon.R");
	Math::Vector3 handPos = handNode->m_worldTransform.Translation();

	// モデルのワールド行列
	Math::Matrix modelWorld = GetMatrix();

	Math::Vector3 rot = { 0,0,70 };

	Math::Matrix rMat = Math::Matrix::CreateFromYawPitchRoll(
		DirectX::XMConvertToRadians(rot.y),
		DirectX::XMConvertToRadians(rot.x),
		DirectX::XMConvertToRadians(rot.z));

	m_weaponParentMatrix = rMat * handNode->m_worldTransform * modelWorld;

	//武器の親行列を設定
	std::shared_ptr<WeaponBase > spWeapon = m_wpWeapon.lock();
	if (spWeapon)
	{
		spWeapon->SetParentMatrix(m_weaponParentMatrix);
		spWeapon->SetParentRotation(rot);
		switch (m_nowPlayerAnimeMode)
		{
		case PlayerBase::SwordAttackAnime:
			spWeapon->SetAnimePercentNow(m_spAnimator->GetAnimeProgress());
		}

	}


	if (m_nowPlayerAnimeMode == PlayerBase::DeathAnime)
	{
		if (m_spAnimator->IsAnimationEnd())
		{
			m_isDeadAnime = true;
		}
	}

}

//回避の更新
void PlayerBase::EvasionUpdate()
{

	//やられたら回避できない
	if (m_isDead) { return; }

	//攻撃中は無理
	if (m_chargeAttackFlg) { return; }

	// 攻撃中は、コンボのキャンセル可能な位置を過ぎるまで回避できない
	bool cancelByEvasion = false;
	if (m_nowNormalAttack)
	{
		if (m_comboStep < 0 || m_comboStep >= (int)m_attackCombo.size()) { return; }

		float progress = m_spAnimator->GetAnimeProgress();
		if (progress < m_attackCombo[m_comboStep].m_evasionCancel) { return; }

		cancelByEvasion = true;
	}

	//被弾アニメ中も、すぐに回避アニメへ切り替える(被弾アニメのロックで、転がるアニメが出ないのを防ぐ)
	//中の CancelCombo は、攻撃中でなければ何も起きないので通っても大丈夫
	//(m_now は Move が硬直後に歩き・待機へ書き換えることがあるので、前のフレームの状態 m_old で見る)
	if (m_oldPlayerAnimeMode == PlayerAnimeMode::HitAnime)
	{
		cancelByEvasion = true;
	}

	if (m_evasionAnimeFlg)
	{
		float t = m_spAnimator->GetAnimeProgress();

		// 回避の速度カーブ
		float evasionSpeed = 0.0f;

		if (t < kEvasionAccelEnd)
		{
			evasionSpeed = 0.0f + (m_evasionSpeed - 0.0) * t / kEvasionAccelEnd;
		}
		else if (t < kEvasionMaxSpeedEnd)
		{
			evasionSpeed = m_evasionSpeed; // 最大速度
		}
		else
		{
			m_evasionFlg = false;
			evasionSpeed = m_evasionSpeed + (0.0 - m_evasionSpeed) * (t - kEvasionMaxSpeedEnd) / (1.0 - kEvasionMaxSpeedEnd);
		}

		float dt = DeltaTime::Instance().GetGameDeltaTime();
		Math::Vector3 nextPos = m_pos + m_moveVec * evasionSpeed * dt;

		if (!RaycastFromTo(nextPos))
		{
			m_pos = nextPos;
		}
	}

	if (KeyInfo::Instance().GetValidKeyPush(m_keyConfig.m_evasion, true))
	{

		if (!m_evasionAnimeFlg && ConsumeStamina(m_evasionCost))
		{
			if (cancelByEvasion)
			{
				CancelCombo();

				// 攻撃アニメが終わっていなくても、すぐに回避アニメへ切り替える
				m_spAnimator->CrossFade(m_spCharaModel->GetAnimation(m_playerAnimeName.m_evasionAnime), kAttackBlendTime, false);
				m_oldPlayerAnimeMode = PlayerBase::RollAnime;
			}

			m_evasionAnimeFlg = true;
			m_justEvadeDone = false;
			m_evasionFlg = true;
			m_nowPlayerAnimeMode = PlayerBase::RollAnime;

			// プレイヤーの向き（m_angle）基準で前方向に回避
			const float rad = DirectX::XMConvertToRadians(m_angle);
			m_moveVec = { std::sin(rad), 0.0f, std::cos(rad) };
			m_moveVec.Normalize();

			if (m_spRollSE)
			{
				m_spRollSE->SetVolume(VOLInfo::Instance().GetMSSEVol());
				m_spRollSE->Play();
			}
		}
	}
}

//コンボの段を始める
// _step ... 始める段の番号
void PlayerBase::StartComboStep(int _step)
{
	if (_step < 0 || _step >= (int)m_attackCombo.size()) { return; }

	ComboStep c = m_attackCombo[_step];

	//1段目を始めた時点で、反撃コンボかどうかを決める
	if (_step == 0)
	{
		m_isJustEvadeCounter = (m_justEvadeCounterTimer > 0.0f);
		m_justEvadeCounterTimer = 0.0f;
	}

	if (m_isJustEvadeCounter)
	{
		//反撃の段の印(当てたダメージ数字を青くする)
		c.m_isCounter = true;

		//コンボ全段のダメージアップ
		c.m_damageRate *= kJustEvadeDamageRate;

		//最終段だけ大きく吹き飛ばす
		if (_step == (int)m_attackCombo.size() - 1)
		{
			c.m_knockbackRate *= kJustEvadeFinishKnockbackRate;
		}
	}

	m_comboStep = _step;
	m_comboReserved = false;
	m_stepForwardDone = 0.0f;

	m_nowPlayerAnimeMode = SwordAttackAnime;
	m_oldPlayerAnimeMode = SwordAttackAnime; // モード切替の処理でアニメを上書きされないように
	m_spAnimator->SetAnimation(m_spCharaModel->GetAnimation(c.m_animeName), false);
	m_animeSpeedRate = c.m_speed;
	m_nowNormalAttack = true;

	if (auto spWeapon = m_wpWeapon.lock())
	{
		spWeapon->SetComboStep(c);            // ダメージ・ノックバック・ヒットストップ・判定と軌跡のタイミング
		spWeapon->SetCharacterAttackPower(m_status.m_attack.m_nowAttack);
		spWeapon->SetAngle(m_angle);
		spWeapon->SetAttackFlg(true);         // 当たった敵のリストもここで空になる


		// キャラの向きを敵の方向に補正(ロック中はその敵、そうでなければ一番近い敵)
		if (auto target = GetAttackTargetPos(spWeapon))
		{
			Math::Vector3 dir = *target - GetPos();
			dir.y = 0.0f;
			if (dir.LengthSquared() > kMinLengthSq)
			{
				dir.Normalize();
				float angle = DirectX::XMConvertToDegrees(std::atan2(dir.x, dir.z));
				if (angle < 0.0f) { angle += kDegreePerTurn; }
				m_angle = angle;
			}
		}
	}
}

//コンボの更新
void PlayerBase::ComboUpdate()
{
	if (m_comboStep < 0 || m_comboStep >= (int)m_attackCombo.size()) { return; }

	const ComboStep& c = m_attackCombo[m_comboStep];
	float progress = m_spAnimator->GetAnimeProgress();

	// 踏み込み：段の最初から当たり判定が始まるまでに、stepForward だけ前へ進む
	if (c.m_stepForward > 0.0f)
	{
		const float endRate = std::max(c.m_hitStart, kStepEndRateMin);
		const float target = c.m_stepForward * std::clamp(progress / endRate, 0.0f, 1.0f);
		const float delta = target - m_stepForwardDone;
		if (delta > 0.0f)
		{
			// 向いている方向（m_angle は atan2(x, z) で作っているので、前は (sin, 0, cos)）
			const float rad = DirectX::XMConvertToRadians(m_angle);
			const Math::Vector3 forward = { std::sin(rad), 0.0f, std::cos(rad) };
			const Math::Vector3 nextPos = m_pos + forward * delta;

			// 壁の向こうへは進まない（回避と同じ判定）
			if (!RaycastFromTo(nextPos))
			{
				m_pos = nextPos;
			}
			m_stepForwardDone = target;
		}
	}

	// 入力の予約（押した瞬間だけ反応させる）
	if (progress >= c.m_acceptStart &&
		KeyInfo::Instance().GetValidKeyPush(m_keyConfig.m_attack, true))
	{
		m_comboReserved = true;
	}

	// キャンセルポイントを過ぎていて予約があれば、次の段へ
	if (m_comboReserved && progress >= c.m_cancelPoint &&
		m_comboStep + 1 < (int)m_attackCombo.size())
	{
		const ComboStep& next = m_attackCombo[m_comboStep + 1];

		if (ConsumeStamina(next.m_staminaCost))
		{
			StartComboStep(m_comboStep + 1);
			return;
		}

		// スタミナが足りない → 予約を取り消して、今の段で終わる
		m_comboReserved = false;
	}

	// 予約がないまま最後まで再生したら終了
	if (m_spAnimator->IsAnimationEnd())
	{
		m_comboStep = -1;
		m_animeSpeedRate = 1.0f;
		m_isJustEvadeCounter = false;
		StopJustEvadeAuraEffect();
		if (auto spWeapon = m_wpWeapon.lock())
		{
			spWeapon->ClearComboStep();   // 武器の値をコンボ以外の攻撃用に戻す
		}
		// 攻撃フラグを下ろす処理と待機アニメへの切り替えは、
		// 今の PlayerAnimeModeUpdate() の終了処理がそのままやってくれる
	}
}

//コンボをやめる
void PlayerBase::CancelCombo()
{
	m_comboStep = -1;
	m_comboReserved = false;
	m_animeSpeedRate = 1.0f;
	m_nowNormalAttack = false;
	m_isJustEvadeCounter = false;
	StopJustEvadeAuraEffect();
	if (auto spWeapon = m_wpWeapon.lock())
	{
		spWeapon->SetAttackFlg(false);   // 当たり判定と軌跡を止める
		spWeapon->ClearComboStep();      // 武器の値をコンボ以外の攻撃用に戻す
	}
}

//ロックオンの入力
void PlayerBase::LockOnUpdate()
{
	//押した瞬間だけ(第2引数 true)
	if (KeyInfo::Instance().GetValidKeyPush(m_keyConfig.m_lockOn, true))
	{
		m_lockOn.Toggle(m_pos);
	}
	if (KeyInfo::Instance().GetValidKeyPush(m_keyConfig.m_lockOnLeft, true))
	{
		m_lockOn.Switch(m_pos, -1);
	}
	if (KeyInfo::Instance().GetValidKeyPush(m_keyConfig.m_lockOnRight, true))
	{
		m_lockOn.Switch(m_pos, 1);
	}

	//死んだ・遠くなった敵を外す
	m_lockOn.Update(m_pos);

	//カメラに今の相手を渡す(いなければ nullptr)
	if (std::shared_ptr<CameraBase> spCamera = m_wpCamera.lock())
	{
		spCamera->SetLockOnTarget(m_lockOn.GetTarget());
	}
}

//攻撃で向く相手の位置(ロック中ならその敵、そうでなければエイムアシスト)
std::optional<Math::Vector3> PlayerBase::GetAttackTargetPos(const std::shared_ptr<WeaponBase>& _spWeapon)
{
	if (std::shared_ptr<EnemyBase> spTarget = m_lockOn.GetTarget())
	{
		return spTarget->GetPos();
	}
	return _spWeapon->FindAimAssistTarget(m_pos);
}

//被弾のアニメ中で動けないか
//戻り値 ... 動けないならtrue
bool PlayerBase::IsHitLock() const
{
	if (!m_spAnimator) { return false; }

	if (m_nowPlayerAnimeMode == PlayerAnimeMode::HitAnime&& m_spAnimator->GetAnimeProgress()< kHitAnimeLockRate)
	{
		return true;
	}


	return false;
}

//ジャスト回避の青いオーラを止める(フラグを下ろして、出ているエフェクトも止める)
void PlayerBase::StopJustEvadeAuraEffect()
{
	m_isJustEvadeAuraActive = false;

	auto spEffect = m_wpJustEvadeAuraEffect.lock();
	if (spEffect)
	{
		spEffect->StopEffect();
	}
	m_wpJustEvadeAuraEffect.reset();
	m_justEvadeAuraRequestedFlg = false;
}

//まとい続けるエフェクトを、1周終わるたびに再生し直してプレイヤーに付いていかせる
// (KdEffekseerManager は最初に読み込んだときのオブジェクトをキャッシュに持ち続けるので、
//  「オブジェクトが残っているか」ではなく「再生中か」で終わったかを判断する)
// _wpEffect ... 再生中のエフェクト(再生し直したら新しいものに入れ替わる)
// _requestedFlg ... 再生を頼んだばかりで、まだ始まっていないか
// _path ... エフェクトのファイル
// _pos ... 出す位置
void PlayerBase::UpdateLoopEffect(std::weak_ptr<KdEffekseerObject>& _wpEffect, bool& _requestedFlg, const std::string& _path, const Math::Vector3& _pos)
{
	std::shared_ptr<KdEffekseerObject> spEffect = _wpEffect.lock();

	if (spEffect && spEffect->IsPlaying())
	{
		// 再生が始まった(頼んだばかりの状態は終わり)
		_requestedFlg = false;
	}
	else if (!spEffect || !_requestedFlg)
	{
		// まだ再生していない、または1周終わった → 再生し直す
		_wpEffect = KdEffekseerManager::GetInstance().Play(_path, _pos, 1.0f, 1.0f, false);
		_requestedFlg = true;
		spEffect = _wpEffect.lock();
	}
	// それ以外は、頼んだばかりでまだ始まっていないので待つ(ここで頼み直すと二重に出る)

	if (spEffect) { spEffect->SetPos(_pos); }
}
