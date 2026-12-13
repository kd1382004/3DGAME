//---- 自分のヘッダー ----
#include "LichKing.h"			//ボス(死霊の王・黄昏の霊廟)
#include"../../../../../Info/AssetPath/AssetPath.h"		//Assetのファイルのパス

//=============================================
// 基本の処理
//=============================================

//初期化
void LichKing::Init()
{
	Titan::Init();

	//この敵専用の攻撃パターン(モーションの長さ・当たるタイミング・戦い方は元の敵と別)
	m_patternFilePath = kLichKingAttackPatternPath;
	LoadAttackPatterns();

	//骨の体なので、石のヒットエフェクトと音にする
	m_material = EnemyMaterial::Stone;

	//浮いていて足がほとんど動かないので、移動アニメは移動の速さに合わせない
	m_walkAnimeStrideSpeed = 0.0f;
	m_runAnimeStrideSpeed = 0.0f;
}