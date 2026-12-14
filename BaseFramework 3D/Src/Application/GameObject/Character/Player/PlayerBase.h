#pragma once
#include"../CharacterBase.h"		//キャラクターの基底クラス
#include"../../Weapon/ComboStep/ComboStep.h"		//ファイル1つ分の中身
#include"LockOn/LockOnController.h"		//ロックオン

class CameraBase;
class GameScene;

//次の階シリーズ
class NextFloorAction;
class NextFloorGaugeUI;

//インベントリ
class PlayerInventory;

//バフ
class PlayerBuffManager;

//アクセサリー
class PlayerAccessory;

//UI
class UIManager;
class UIMap_Player;
class SkillGauge;
class LVGauge;

//武器
class WeaponBase;

//エフェクト
class EffectManager;
class DamageOverlay;

//LV
class PlayerLV;

//操作ごとに割り当てるキー
struct ActionKeyConfig
{
	// Z+に移動
	int m_moveForward = 'W';

	// Z-に移動
	int m_moveBackward = 'S';

	// X+に移動
	int m_moveRight = 'D';

	// X-に移動
	int m_moveLeft = 'A';

	//ジャンプ
	int m_jump = VK_SPACE;

	//ダッシュ
	int m_dash = VK_SHIFT;

	//回避
	int m_evasion = VK_RBUTTON;

	//攻撃
	int m_attack = VK_LBUTTON;

	//インタラクト
	int m_interact = 'F';

	//ロックオン(する・外す)
	int m_lockOn = VK_TAB;

	//ロックオンの切り替え(左)
	int m_lockOnLeft = 'Q';

	//ロックオンの切り替え(右)
	int m_lockOnRight = 'E';
};

struct Inventory;

//プレイヤー
class PlayerBase :public CharacterBase
{
public:

	//---- コンストラクタ・デストラクタ ----

	//コンストラクタ
	PlayerBase() {};

	//デストラクタ(ループしている音を止める)
	~PlayerBase();

	//---- 基本の処理 ----

	//初期化
	void Init()override;

	//更新前の処理
	void PreUpdate()override;

	//更新
	void Update()override;

	//更新後の処理
	void PostUpdate()override;

	//影の描画
	void GenerateDepthMapFromLight()override;

	//描画(被弾後の無敵中は点滅させる)
	void DrawLit()override;

	//---- 取得 ----

	//消費アイテムのインベントリリストを取得
	const std::vector<Inventory>& GetConsumableInventoryList();

	//武器強化素材のインベントリリストを取得
	const std::vector<Inventory>& GetWeaponsStrengtheningInventoryList();

	// 今使っているコンボファイルのパス
	const std::string& GetComboFilePath() const { return m_comboFilePath; }

	// プレイヤーかどうか（ダメージ数字の色分けに使う）
	bool IsPlayer() const override { return true; }

	//キー設定を返す
	//戻り値 ... キー設定
	const ActionKeyConfig GetActionKeyConfig() { return m_keyConfig; }

	//インベントリ
	std::shared_ptr<PlayerInventory> GetPlayerInventory() { return m_spPlayerInventory; }

	//バフ
	std::shared_ptr<PlayerBuffManager> GetPlayerBuffManager() { return m_spPlayerBuffManager; }

	//今のレベルを返す
	//戻り値 ... 今のレベル
	int GetLV() { return m_status.m_LV; }

	//経験値とレベルアップの管理を返す(ステータス画面で経験値を出すのに使う)
	//戻り値 ... PlayerLV
	std::shared_ptr<PlayerLV> GetPlayerLV() const { return m_spPlayerLV; }

	//ステータスに入っている経験値を返す(セーブデータから読んだ値。リザルトで使う)
	//戻り値 ... 経験値
	int GetStatusExp() const { return m_status.m_exp; }

	//ボーンの位置(ワールド)を返す
	// _boneName ... ボーンの名前
	Math::Vector3 GetBonePosition(std::string _boneName);

	//回転を返す
	float GetAngle() { return m_angle; }

	//持っている武器を返す
	//戻り値 ... 持っている武器
	std::weak_ptr<WeaponBase> GetWeapon() { return m_wpWeapon; }

	//ボーンのワールド行列を返す
	// _boneName ... ボーンの名前
	//戻り値 ... ボーンのワールド行列
	Math::Matrix GetBoneWorldMatrix(const std::string& _boneName);

	//ゲームシーンを取得(地図の巻物でミニマップを開くときなどに使う)
	//戻り値 ... ゲームシーン(無ければnullptr)
	std::shared_ptr<GameScene> GetGameScene() const { return m_wpGameScene.lock(); }

	LockOnController& WorkLockOn() { return m_lockOn; }

	//---- 設定 ----

	//無敵にするかをセット(デバッグ用。trueの間はダメージを受けない)
	// _flg ... 無敵にするならtrue
	void SetGodModeFlg(bool _flg) { m_godModeFlg = _flg; }

	//消費アイテムのインベントリリストを設定
	// _consumable ... 設定する消費アイテムのリスト
	void SetConsumableInventoryList(const std::vector<Inventory>& _consumable);

	//武器強化素材のインベントリリストを設定
	// _weapons ... 設定する武器強化素材のリスト
	void SetWeaponsStrengtheningInventoryList(const std::vector<Inventory>& _weapons);

	//ゲームシーンをセット
	// _spGameScene ... ゲームシーン
	void SetGameScene(const std::shared_ptr<GameScene>& _spGameScene);

	//次の階に行ける場所にいるかをセット
	// _flg ... 次の階に行ける場所にいるか
	void SetNextFloorActionFlg(bool _flg) { m_nextFloorActionFlg = _flg; }

	//次の階に行く長押しゲージのUIをセット
	// _spNextFloorGaugeUI ... 長押しゲージのUI
	void SetNextFloorGaugeUI(const std::shared_ptr<NextFloorGaugeUI>& _spNextFloorGaugeUI);

	//武器を持たせる(コンボも読み込む)
	// _spWeapon ... 持たせる武器
	void SetWeapon(const std::shared_ptr<WeaponBase>& _spWeapon);

	//座標をセット
	// _pos ... 座標
	void SetPos(const Math::Vector3& _pos)override;

	//UIの管理にプレイヤーのUIを登録する
	// _spUIManager ... UIの管理
	void AddUIList(std::shared_ptr<UIManager>_spUIManager);

	//敵に見つかっているかをセット
	// _flg ... 見つかっているか
	void SetIsDetectedByEnemy(bool _flg);

	//エフェクトマネージャー
	// _spEffectManager ... エフェクトマネージャー
	void SetEffectManager(std::shared_ptr<EffectManager>_spEffectManager);

	//HPMax増加
	// _flg ... 増加分体力を回復するか
	// _boost ... 増やす量
	void AddMaxHP(int _boost, bool _flg = false);

	//死んだときの処理
	void SetDead()override;

	//レベルをセット
	// _LV ... レベル
	void SetLV(int _LV)override;

	// _gainedExp ... 経験値量
	void AddExp(int _gainedExp);

	//アクセサリーの管理をセット
	// _spAccessoryManager ... アクセサリーの管理
	void SetAccessoryManager(std::shared_ptr<AccessoryManager>_spAccessoryManager)override;

	//武器の種類に合わせて攻撃アニメーションを切り替える
	// _info ... 武器の種類(PlayerWeaponInfo)
	void SetPlayerWeaponInfo(int _info);

	//---- その他の処理 ----

	//かかっているバフを全部消す
	void ClearAllBuffs();

	// コンボファイルを読み直す（エディターで保存した直後に呼ぶ）
	void ReloadCombo();

	//攻撃をくらった処理
	// _damage ... ダメージ量
	// _knockbackDistance ... ふっとばし距離
	// _knockbackDir ... ふっとばし方向
	// _hitStunTime ... のけぞり時間
	// _isCritical ... クリティカルかどうか
	// _ignoreRate ... 防御無視
	// _hitPos ... 当たった位置(無ければnullptr)
	// _isCounter ... ジャスト回避の反撃コンボの攻撃か(ダメージ数字を青くする)
	void OnAttackHit(float _damage, float _knockbackDistance, const Math::Vector3& _knockbackDir, float _hitStunTime, bool _isCritical, float _ignoreRate, const Math::Vector3* _hitPos = nullptr, bool _isCounter = false)override;

	//HPを回復する
	// _heal ... 回復する量
	void HPHeal(int _heal);

	//すぐに倒れる(デバッグ用。HPを0にして死亡処理を呼ぶ)
	void DebugKill();

	// インベントリ表示時などのSE全停止処理
	void StopSound();

	//鳴り続けている音(心音)の音量を今の設定に合わせる(ポーズ中も呼ばれる)
	void ApplySoundVolume();

	//攻撃力アップEffect
	void PlayAttackBoostEffect();

	//攻撃力アップのエフェクトを止める
	void StopAttackBoostEffect();

	//スタミナ回復力アップEffect
	void PlayStaminaRegenBoostEffect();

	//スタミナ回復力アップのエフェクトを止める
	void StopStaminaRegenBoostEffect();

protected:

	//---- 型 ----

	//移動モード
	enum MoveMode
	{
		//止まってる
		MoveStop,

		//歩いてる
		MoveWalk,

		//走ってる
		MoveRun

	};

	//アニメーションモード
	struct PlayerAnimeName
	{
		//待機アニメーション
		std::string m_idleAnime = "Idle";
		//歩きアニメーション
		std::string m_walkAnime = "Walk";
		//走りアニメーション
		std::string m_runAnime = "Run";
		//拾うアニメーション
		std::string m_pickUpAnime = "PickUp";

		//今の武器の攻撃アニメーション
		std::string m_attackAnime = "";

		//ダガーの攻撃アニメーション
		std::string m_daggerAttackAnime = "Dagger_Attack";

		//剣の攻撃アニメーション
		std::string m_swordAttackAnime = "Sword_Swing";


		//素手の攻撃アニメーション
		std::string m_punchAttackAnime = "Punch";
		//回避アニメーション
		std::string m_evasionAnime = "Roll";
		//死亡アニメーション
		std::string m_deathAnime = "Death";

		//被弾アニメーション
		std::string m_hitAnime = "RecieveHit";
		std::string m_hitAttackingAnime = "RecieveHit_Attacking";
	};

	//プレイヤーのアニメーションの種類
	enum PlayerAnimeMode
	{
		IdleAnime,
		WalkAnime,
		RunAnime,
		PickUpAnime,
		SwordAttackAnime,
		PunchAttackAnime,
		RollAnime,
		DeathAnime,
		HitAnime
	};

	//---- メンバ変数 ----

	//レベルの管理
	std::shared_ptr<PlayerLV>m_spPlayerLV;

	//エフェクトマネージャー
	std::weak_ptr<EffectManager> m_wpEffectManager;

	//ダメージを受けたときの画面の演出
	std::shared_ptr<DamageOverlay>m_spDamageOverlay;

	//インベントリ
	std::shared_ptr<PlayerInventory> m_spPlayerInventory;

	//敵に見つかってるか
	bool m_isDetectedByEnemy = false;

	//今フレーム敵身見つかった数
	int m_isDetectedByEnemyNum = 0;

	//ゲームシーン
	std::weak_ptr<GameScene> m_wpGameScene;

	//武器
	std::weak_ptr<WeaponBase> m_wpWeapon;

	//Keyコンフィグ

	//Keyの設定が入ってるファイル名
	std::string m_keyConfigFilePath;

	//キー設定
	ActionKeyConfig m_keyConfig;

	//今の移動の状態
	MoveMode m_moveMode = MoveStop;

	//ジャンプ力(+の値)
	float m_jumpPower = 0.0f;

	//ジャンプフラグ
	//今飛べる状態にいるかどうか
	bool m_jumpFlg = true;

	//アクション

	//次の階に
	std::shared_ptr<NextFloorAction>m_spNextFloorAction;

	//次の階アクションをしていいかどうか
	bool m_nextFloorActionFlg = false;

	//アニメーションの名前
	PlayerAnimeName m_playerAnimeName;

	//今のアニメーションの状態
	PlayerAnimeMode m_nowPlayerAnimeMode = IdleAnime;

	//前のアニメーションの状態
	PlayerAnimeMode m_oldPlayerAnimeMode = IdleAnime;

	//UI
	std::weak_ptr<UIMap_Player>m_wpUIMap_Player;

	//スキルゲージ
	std::weak_ptr<SkillGauge>m_wpSkillGauge;

	//レベル表示
	std::weak_ptr<LVGauge>m_wpLVGauge;

	//回避
	bool m_evasionAnimeFlg = false;

	//回避中か
	bool m_evasionFlg = false;

	//この回避でジャスト回避の演出をもう出したか
	bool m_justEvadeDone = false;

	//回避に使うスタミナ
	float m_evasionCost = 10;

	//回避の最高速度
	float m_evasionSpeed = 10;

	//通常攻撃
	bool m_normalAttack = false;

	//通常攻撃中か
	bool m_nowNormalAttack = false;

	//通常攻撃の待ち時間(最大)
	float m_normalAttackWaitMax = 1;

	//通常攻撃の待ち時間(今)
	float m_normalAttackWaitNow = 0;

	//溜め攻撃の溜めている時間
	float m_chargeAttackCount = 0;

	//溜め攻撃中か
	bool m_chargeAttackFlg = false;

	//バフ
	std::shared_ptr<PlayerBuffManager>m_spPlayerBuffManager;

	//アクセサリー
	std::shared_ptr<PlayerAccessory>m_spPlayerAccessory;

	//死亡アニメーションが終わったかどうか
	bool m_isDeadAnime = false;

	//ゲームシーンに死亡アニメーションが終わったかどうかを送ったかどうか
	bool m_isGameSceneOut = false;

	//無敵か(デバッグ用。trueの間はダメージを受けない)
	bool m_godModeFlg = false;

	//---- 被弾後の無敵 ----

	//被弾後の無敵の残り時間(秒)
	float m_damageInvincibleTimer = 0.0f;

	//被弾後に無敵になる時間(秒)
	float m_damageInvincibleTime = 0.2f;

	//砂のエフェクトのファイル
	std::string m_sunaEffectPath = "Suna/Suna.efkefc";

	//ダメージを受けた音
	std::shared_ptr<KdSoundInstance> m_spDamageSE;

	//回避の音
	std::shared_ptr<KdSoundInstance> m_spRollSE;

	//ジャンプの音
	std::shared_ptr<KdSoundInstance> m_spJumpSE;

	//HPが少ないときの心音(ループ)
	std::shared_ptr<KdSoundInstance> m_spHeartbeatSE;

	//空中にいる秒数(着地の音を鳴らすかの判定)
	float m_airTime = 0.0f;

	//前のフレームのスタミナ(使い切った瞬間を知るため)
	float m_prevStamina = -1.0f;

	//着地・スタミナ切れ・心音の更新
	void UpdateStatusSE();

	//回復のエフェクト
	std::weak_ptr<KdEffekseerObject> m_wpHealEffect;

	//攻撃力アップのエフェクト
	std::weak_ptr<KdEffekseerObject> m_wpAttackBoostEffect;

	//攻撃力アップのエフェクトが出ているか
	bool m_isAttackBoostActive = false;

	//攻撃力アップのエフェクトの再生を頼んだばかりで、まだ始まっていないか(二重に再生しないため)
	bool m_attackBoostRequestedFlg = false;

	//スタミナ回復力アップのエフェクト
	std::weak_ptr<KdEffekseerObject> m_wpStaminaRegenBoostEffect;

	//スタミナ回復力アップのエフェクトが出ているか
	bool m_isStaminaRegenBoostActive = false;

	//スタミナ回復力アップのエフェクトの再生を頼んだばかりで、まだ始まっていないか(二重に再生しないため)
	bool m_staminaRegenBoostRequestedFlg = false;

	//ダッシュのエフェクト
	std::weak_ptr<KdEffekseerObject> m_wpDashEffect;

	//ダッシュのエフェクトが出ているか
	bool m_isDashActive = false;

	//ダッシュできる時はするかどうか
	bool m_isDash = false;

	//今の武器のコンボ
	std::vector<ComboStep> m_attackCombo;

	// コンボファイルのフォルダー（持ち主ごと）
	std::string m_comboFolder = "Asset/Data/ObjeData/Combo/Player/";

	//今使っているコンボファイルのパス
	std::string m_comboFilePath;
	int   m_comboStep = -1;        // -1 = コンボしていない
	bool  m_comboReserved = false;	// 次の段の攻撃入力を受け付け済みか
	float m_stepForwardDone = 0.0f;   // この段で踏み込んだ距離（m）
	float m_animeSpeedRate = 1.0f;	// アニメーションの再生速度の倍率(今の段の速さ)

	//ロックオンの管理
	LockOnController m_lockOn;

	bool m_chargeNeedReleaseFlg = false;

	//---- その他の処理 ----

	//武器の更新
	void WeaponUpdate();

	// _filePath ... ファイルパスを書く
	void LoadKeyConfig(std::string _filePath);

	//キー設定をファイルに保存する
	// _filePath ... 保存するファイルのパス
	void SaveKeyConfig(std::string _filePath);

	//移動
	void Move();

	//m_status.moveSpeed.nowSpeedを求める
	void MoveNowSpeedDecision();

	//ジャンプ&重力処理
	void JumpAndGravity();

	//アニメーションの状態が変わったらアニメーションを切り替える
	void PlayerAnimeModeUpdate();

	//回避の更新
	void EvasionUpdate();

	//コンボの段を始める
	// _step ... 始める段の番号
	void StartComboStep(int _step);

	//コンボの更新
	void ComboUpdate();

	//攻撃する相手の方を向く(ロック中はその敵、そうでなければ一番近い敵)
	// _spWeapon ... 持っている武器
	void AimToAttackTarget(const std::shared_ptr<WeaponBase>& _spWeapon);

	//コンボをやめる
	void CancelCombo();



	//ロックオンの入力
	void LockOnUpdate();

	//攻撃で向く相手の位置(ロック中ならその敵、そうでなければエイムアシスト)
	std::optional<Math::Vector3> GetAttackTargetPos(const std::shared_ptr<WeaponBase>& _spWeapon);

	//被弾のアニメ中で動けないか
	//戻り値 ... 動けないならtrue
	bool IsHitLock() const;



	//---------- ジャスト回避の反撃 ----------

	//ジャスト回避後にまとう青いオーラのエフェクト(1周終わるたびに再生し直す)
	std::weak_ptr<KdEffekseerObject> m_wpJustEvadeAuraEffect;
	//ジャスト回避後の反撃受付の残り時間(0より大きい間にコンボを始めると反撃になる)
	float m_justEvadeCounterTimer = 0.0f;
	//青いオーラを出しているか(true の間は Update で再生し続ける)
	bool m_isJustEvadeAuraActive = false;
	//青いオーラの再生を頼んだばかりで、まだ始まっていないか(二重に再生しないため)
	bool m_justEvadeAuraRequestedFlg = false;
	//今のコンボが反撃か(true の間はコンボ全段のダメージが上がる)
	bool m_isJustEvadeCounter = false;

	//ジャスト回避の青いオーラを止める(フラグを下ろして、出ているエフェクトも止める)
	void StopJustEvadeAuraEffect();

	//まとい続けるエフェクトを、1周終わるたびに再生し直してプレイヤーに付いていかせる
	// _wpEffect ... 再生中のエフェクト(再生し直したら新しいものに入れ替わる)
	// _requestedFlg ... 再生を頼んだばかりで、まだ始まっていないか
	// _path ... エフェクトのファイル
	// _pos ... 出す位置
	void UpdateLoopEffect(std::weak_ptr<KdEffekseerObject>& _wpEffect, bool& _requestedFlg, const std::string& _path, const Math::Vector3& _pos);
};
