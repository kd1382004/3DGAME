//---- 自分のヘッダー ----
#include "BoneBehemoth.h"			//敵(骨の巨躯・黄昏の霊廟)
#include"../../../../../Info/AssetPath/AssetPath.h"		//Assetのファイルのパス

//=============================================
// 基本の処理
//=============================================

//初期化
void BoneBehemoth::Init()
{
	PressBot::Init();

	//この敵専用の攻撃パターン(モーションの長さ・当たるタイミング・戦い方は元の敵と別)
	m_patternFilePath = kBoneBehemothAttackPatternPath;
	LoadAttackPatterns();

	//骨の体なので、石のヒットエフェクトと音にする
	m_material = EnemyMaterial::Stone;

	//移動アニメで足が進む速さ(親とアニメが違うので上書き。モデルのアニメから測った値)
	m_walkAnimeStrideSpeed = 1.05f;
	m_runAnimeStrideSpeed = 3.65f;
}