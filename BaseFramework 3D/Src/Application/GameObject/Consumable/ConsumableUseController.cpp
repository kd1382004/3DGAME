//---- 自分のヘッダー ----
#include "ConsumableUseController.h"									//消費アイテムの使用処理

//---- プレイヤー ----
#include"../Character/Player/PlayerBase.h"							//プレイヤー

//---- シーン ----
#include"../../Scene/GameScene/GameScene.h"							//ゲームシーン

//---- UI ----
#include"../UI/UIManager.h"											//UIの管理

//---- 消費アイテム ----
#include"InstantHealPotion/InstantHealPotion.h"						//体力回復ポーション
#include"AttackBoostPotion/AttackBoostPotion.h"						//攻撃力一時アップポーション
#include"InstantStaminaHealPotion/InstantStaminaHealPotion.h"		//スタミナ回復ポーション
#include"StaminaRegenBoostPotion/StaminaRegenBoostPotion.h"			//スタミナ回復量一時アップポーション
#include"StaminaMaxUPPotion/StaminaMaxUPPotion.h"					//最大スタミナアップポーション

//---- 便利機能 ----
#include"../../Info/VOL/VOLInfo.h"									//音量設定
#include"../../Info/AssetPath/AssetPath.h"		//Assetのファイルのパス
#include"ConsumableType.h"		//消費アイテムの種類

//消費アイテムを使う(番号で効果を分ける。中の表で呼ぶ関数を決める)
// _consumableID ... 使う消費アイテムの番号
void ConsumableUseController::ConsumableUse(int _consumableID)
{
	//消費アイテムの種類 → 使ったときの処理 の表
	//効果のある消費アイテムを増やしたら、ここに1行足す(載っていない種類は何も起きない)
	struct UseFunc
	{
		ConsumableType m_type;							// 種類
		void (ConsumableUseController::* m_func)();		// 使ったときに呼ぶ関数
	};

	static const UseFunc kUseFuncs[] =
	{
		{ ConsumableType_InstantHeal,        &ConsumableUseController::UseInstantHeal             },
		{ ConsumableType_AttackBoostPotion,  &ConsumableUseController::UseAttackBoostPotion       },
		{ ConsumableType_InstantStaminaHeal, &ConsumableUseController::UseInstantStaminaHeal      },
		{ ConsumableType_StaminaRegenBoost,  &ConsumableUseController::UseStaminaRegenBoostPotion },
		{ ConsumableType_StaminaMaxUP,       &ConsumableUseController::UseStaminaMaxUPPotion      },
		{ ConsumableType_MapScroll,          &ConsumableUseController::UseMapScroll               },
	};

	for (const UseFunc& use : kUseFuncs)
	{
		if (use.m_type == _consumableID)
		{
			(this->*use.m_func)();
			return;
		}
	}
}

//体力を回復する消費アイテム(体力回復ポーション)を使う
void ConsumableUseController::UseInstantHeal()
{
	std::shared_ptr<InstantHealPotion>spInstantHealPotion = std::make_shared<InstantHealPotion>();
	spInstantHealPotion->SetPlayer(m_wpPlayerBase.lock());
	spInstantHealPotion->UseInstantHeal();

	PlayUseSE("Asset/Sound/SE/Potion/Heal.wav");
}

//攻撃力を一時的に上げる消費アイテムを使う
void ConsumableUseController::UseAttackBoostPotion()
{
	std::shared_ptr<AttackBoostPotion>spAttackBoostPotion = std::make_shared<AttackBoostPotion>();
	spAttackBoostPotion->SetPlayer(m_wpPlayerBase.lock());
	spAttackBoostPotion->UseAttackBoostPotion(ConsumableType_AttackBoostPotion);

	PlayUseSE("Asset/Sound/SE/Potion/Power.wav");
}

//スタミナを回復する消費アイテム(スタミナ回復ポーション)を使う
void ConsumableUseController::UseInstantStaminaHeal()
{
	std::shared_ptr<InstantStaminaHealPotion>spConsumable = std::make_shared<InstantStaminaHealPotion>();
	spConsumable->SetPlayer(m_wpPlayerBase.lock());
	spConsumable->UseInstantStaminaHeal();

	PlayStaminaEffect();
}

//スタミナ回復速度を一時的に上げる消費アイテムを使う
void ConsumableUseController::UseStaminaRegenBoostPotion()
{
	std::shared_ptr<StaminaRegenBoostPotion>spConsumable = std::make_shared<StaminaRegenBoostPotion>();
	spConsumable->SetPlayer(m_wpPlayerBase.lock());
	spConsumable->UseStaminaRegenBoostPotion(ConsumableType_StaminaRegenBoost);

	PlayStaminaEffect();
}

//最大スタミナを上げる消費アイテムを使う
void ConsumableUseController::UseStaminaMaxUPPotion()
{
	std::shared_ptr<StaminaMaxUPPotion>spConsumable = std::make_shared<StaminaMaxUPPotion>();
	spConsumable->SetPlayer(m_wpPlayerBase.lock());
	spConsumable->UseStaminaMaxUPPotion();

	PlayStaminaEffect();
}

//地図の巻物を使う(今いる階のミニマップを全部表示する)
void ConsumableUseController::UseMapScroll()
{
	std::shared_ptr<PlayerBase> spPlayer = m_wpPlayerBase.lock();
	if (!spPlayer) { return; }

	std::shared_ptr<GameScene> spGameScene = spPlayer->GetGameScene();
	if (!spGameScene) { return; }

	std::shared_ptr<UIManager> spUIManager = spGameScene->GetUIManager();
	if (!spUIManager) { return; }

	// 今いる階のミニマップを全部表示する(次の階ではまた最初から)
	spUIManager->SetMinimapRevealAll(true);

	PlayUseSE(kPageTurnSEPath);
}

//スタミナ系消費アイテムを使ったときのエフェクト
void ConsumableUseController::PlayStaminaEffect()
{
	std::shared_ptr<PlayerBase> spPlayer = m_wpPlayerBase.lock();
	if (!spPlayer) { return; }

	KdEffekseerManager::GetInstance().Play("Potion/Stamina/StaminaHeal.efkefc", spPlayer->GetPos(), 1.0f, 1.0f, false);

	// スタミナ系はここで音も鳴らす（4種類共通）
	PlayUseSE("Asset/Sound/SE/Potion/Stamina.wav");
}

//消費アイテムを飲んだときの音（_path：鳴らす音のファイル）
void ConsumableUseController::PlayUseSE(const std::string& _path)
{
	std::shared_ptr<KdSoundInstance> spSE = KdAudioManager::Instance().Play(_path, false);
	if (spSE)
	{
		spSE->SetVolume(VOLInfo::Instance().GetMSSEVol());
	}
}
