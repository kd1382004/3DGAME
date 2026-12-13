//---- 自分のヘッダー ----
#include "MagmaBrute.h"			//敵(溶岩の剛鬼・火山帯)
#include"../../../../../Info/AssetPath/AssetPath.h"		//Assetのファイルのパス

//=============================================
// 基本の処理
//=============================================

//初期化
void MagmaBrute::Init()
{
	PressBot::Init();

	//この敵専用の攻撃パターン(モーションの長さ・当たるタイミング・戦い方は元の敵と別)
	m_patternFilePath = kMagmaBruteAttackPatternPath;
	LoadAttackPatterns();

	//岩の体なので、石のヒットエフェクトと音にする
	m_material = EnemyMaterial::Stone;

	//移動アニメで足が進む速さ(親とアニメが違うので上書き。モデルのアニメから測った値)
	m_walkAnimeStrideSpeed = 0.63f;
	m_runAnimeStrideSpeed = 1.94f;
}
