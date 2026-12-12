#pragma once
#include"PlayerWeaponInfo.h"		//プレイヤーの武器の種類

//情報
struct DisplayFloorInfo
{
	//階層
	int m_displayFloor = 0;

	//敵を倒した数
	int m_enemyKillCount = 0;

	//開けた宝箱の数
	int m_treasureChestsNum = 0;

	//その階層にいた時間(秒)
	float m_playTimeSc = 0;
};


//出発したときの持ち込み(EXPLOREの装備・所持金と同じ項目)
struct CarryInInfo
{
	//武器
	PlayerWeaponInfo m_weapon = PlayerWeaponInfo_Dagger;

	//持っていた消費アイテムの合計
	int m_consumableNum = 0;

	//所持金
	long m_money = 0;

	//出発したときのレベル(リザルトで上がった数を出すのに使う。記録には保存しない)
	int m_LV = 1;
};

//ゲームリザルト
struct GameResult
{
	//最初の配列は、全体の情報
	DisplayFloorInfo m_displayFloorInfo;

	//プレイヤー死亡
	bool m_playerDead = false;

	//出発したときの持ち込み
	CarryInInfo m_carryIn;

	//ダンジョンで手に入れたお金
	long m_getMoney = 0;

	//プレイした日時
	long long m_playDate = 0;
};

//プレイ記録(最新1件 + 最高階層ベスト3)
//Asset/Data/PlayerData/GameRecordData.json に保存される
struct GameRecord
{
	bool m_hasLatest = false;			// 最新の記録があるか(1回もプレイしていなければfalse)
	GameResult m_latest;				// 最新のプレイ
	std::vector<GameResult> m_best;	// 最高階層の上位3件(1位から順)
};