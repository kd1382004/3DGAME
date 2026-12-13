//---- 自分のヘッダー ----
#include "CinderImp.h"			//敵(燼鬼・火山帯)
#include"../../../../../Info/AssetPath/AssetPath.h"		//Assetのファイルのパス

//=============================================
// 基本の処理
//=============================================

//初期化
void CinderImp::Init()
{
	ScrapBot::Init();

	//この敵専用の攻撃パターン(モーションの長さ・当たるタイミング・戦い方は元の敵と別)
	m_patternFilePath = kCinderImpAttackPatternPath;
	LoadAttackPatterns();

	//岩の体なので、石のヒットエフェクトと音にする
	m_material = EnemyMaterial::Stone;

	//移動アニメで足が進む速さ(親とアニメが違うので上書き。モデルのアニメから測った値)
	m_walkAnimeStrideSpeed = 1.58f;
	m_runAnimeStrideSpeed = 6.92f;
}
