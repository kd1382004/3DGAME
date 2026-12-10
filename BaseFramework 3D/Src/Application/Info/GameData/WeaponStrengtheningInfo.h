#pragma once

//武器強化の項目の番号
enum WeaponStrengtheningID
{
	//攻撃力
	WeaponsStrengthening_Attack,

	//スタミナ
	WeaponsStrengthening_Stamina,

	//Chargeタイム
	WeaponsStrengthening_ChargeTime,

	//防御無視
	WeaponsStrengthening_DefenseIgnore,

	//武器特有(Lv1になったら他の特有の強化を許す)
	WeaponsStrengthening_Characteristic,

	//武器特有1
	WeaponsStrengthening_Characteristic1,

	//武器特有2
	WeaponsStrengthening_Characteristic2,

	//武器特有3
	WeaponsStrengthening_Characteristic3,

	//武器本体
	WeaponsStrengthening_Body,

	WeaponsStrengtheningSize
};

// WeaponStrengtheningIDと同じ順番にする
const char* const kStrengtheningKeys[WeaponsStrengtheningSize] =
{
	"attack",               // WeaponsStrengthening_Attack
	"stamina",              // WeaponsStrengthening_Stamina
	"chargeTime",           // WeaponsStrengthening_ChargeTime
	"defenseIgnore",        // WeaponsStrengthening_DefenseIgnore
	"characteristic",       // WeaponsStrengthening_Characteristic
	"characteristic1",      // WeaponsStrengthening_Characteristic1
	"characteristic2",      // WeaponsStrengthening_Characteristic2
	"characteristic3",      // WeaponsStrengthening_Characteristic3
	"body"					// WeaponsStrengthening_Body
};

//武器強化の項目1つ分のレベルと、次の強化に必要なアイテムの数
struct WeaponsStrengtheningInfo
{
	//現在のレベル
	int m_lv = 0;

	//最高レベル
	int m_lvMax = 1;

	//強化用アイテムID
	int m_strengtheningItemID = 0;

	// Lv0→1 に必要な個数
	int   m_initialNextLvNum = 3;

	// 1レベルごとの増加率
	float m_growthRate = 1.25f;


	//次の強化に必要なアイテム数
	int m_nextLvNum = m_initialNextLvNum;

	//現在持っている強化用アイテム数
	int m_strengtheningItemNum = 0;

	//強化が可能か
	bool m_strengtheningFlg = false;

	//自分のノードID（前提ノードからの参照用。自由に決めてよい）
	int m_myNodeID = 0;

	//前提ノードのMyNodeID（-1 = 前提なし）
	int m_preconditionNodeID = -1;
};
