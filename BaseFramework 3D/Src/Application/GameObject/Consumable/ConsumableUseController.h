#pragma once
#include"ConsumableType.h"

class PlayerBase;

//消費アイテムを使う指示を出すクラス
class ConsumableUseController
{
public:

	//---- コンストラクタ・デストラクタ ----

	//コンストラクタ
	ConsumableUseController() {};

	//デストラクタ
	~ConsumableUseController() {};

	//---- 設定 ----

	//消費アイテムを使うプレイヤーをセット
	// _spPlayerBase ... プレイヤー
	void SetPlayer(std::shared_ptr<PlayerBase>_spPlayerBase) { m_wpPlayerBase = _spPlayerBase; }

	//---- その他の処理 ----

	//消費アイテムを使う(番号で効果を分ける。中の表で呼ぶ関数を決める)
	// _consumableID ... 使う消費アイテムの番号
	void ConsumableUse(int _consumableID);

private:

	//---- メンバ変数 ----

	//消費アイテムを使うプレイヤー
	std::weak_ptr<PlayerBase>m_wpPlayerBase;

	//---- その他の処理 ----

	//体力を回復する消費アイテム(体力回復ポーション)を使う
	void UseInstantHeal();

	//攻撃力を一時的に上げる消費アイテムを使う
	void UseAttackBoostPotion();

	//スタミナを回復する消費アイテム(スタミナ回復ポーション)を使う
	void UseInstantStaminaHeal();

	//スタミナ回復速度を一時的に上げる消費アイテムを使う
	void UseStaminaRegenBoostPotion();

	//最大スタミナを上げる消費アイテムを使う
	void UseStaminaMaxUPPotion();

	//地図の巻物を使う(今いる階のミニマップを全部表示する)
	void UseMapScroll();

	//スタミナ系消費アイテムを使ったときのエフェクト
	void PlayStaminaEffect();

	//消費アイテムを飲んだときの音（_path：鳴らす音のファイル）
	void PlayUseSE(const std::string& _path);
};
