//---- 自分のヘッダー ----
#include "VolcanoColossus.h"			//ボス(火山の巨神・火山帯)

//=============================================
// 基本の処理
//=============================================

//初期化
void VolcanoColossus::Init()
{
	Titan::Init();

	//この敵専用の攻撃パターン(モーションの長さ・当たるタイミング・戦い方は元の敵と別)
	m_patternFilePath = "Asset/Data/ObjeData/EnemyAttackPattern/VolcanoColossus.json";
	LoadAttackPatterns();

	//岩の体なので、石のヒットエフェクトと音にする
	m_material = EnemyMaterial::Stone;
}
