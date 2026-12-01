//---- 自分のヘッダー ----
#include "MagmaBrute.h"			//敵(溶岩の剛鬼・火山帯)

//=============================================
// 基本の処理
//=============================================

//初期化
void MagmaBrute::Init()
{
	PressBot::Init();

	//この敵専用の攻撃パターン(モーションの長さ・当たるタイミング・戦い方は元の敵と別)
	m_patternFilePath = "Asset/Data/ObjeData/EnemyAttackPattern/MagmaBrute.json";
	LoadAttackPatterns();

	//岩の体なので、石のヒットエフェクトと音にする
	m_material = EnemyMaterial::Stone;
}
