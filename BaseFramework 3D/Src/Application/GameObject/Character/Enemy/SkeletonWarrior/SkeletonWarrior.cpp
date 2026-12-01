//---- 自分のヘッダー ----
#include "SkeletonWarrior.h"			//敵(骸骨兵・黄昏の霊廟)

//=============================================
// 基本の処理
//=============================================

//初期化
void SkeletonWarrior::Init()
{
	ScrapBot::Init();

	//この敵専用の攻撃パターン(モーションの長さ・当たるタイミング・戦い方は元の敵と別)
	m_patternFilePath = "Asset/Data/ObjeData/EnemyAttackPattern/SkeletonWarrior.json";
	LoadAttackPatterns();

	//骨の体なので、石のヒットエフェクトと音にする
	m_material = EnemyMaterial::Stone;
}