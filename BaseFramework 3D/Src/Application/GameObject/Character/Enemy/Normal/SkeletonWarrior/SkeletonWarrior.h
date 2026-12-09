#pragma once

#include"../ScrapBot/ScrapBot.h"		//敵(スクラップボット・工場)

//敵(骸骨兵・黄昏の霊廟)
//錆びた剣と盾、鉄兜を身に着けた骸骨の兵士。動き・攻撃はスクラップボットと同じ。ステータスは専用のファイル(最初はスクラップボットと同じ値)
class SkeletonWarrior :public ScrapBot
{
public:

	//---- コンストラクタ・デストラクタ ----

	//コンストラクタ
	SkeletonWarrior() {};

	//デストラクタ
	~SkeletonWarrior()override {};

	//---- 基本の処理 ----

	//初期化
	void Init()override;

protected:

	//---- 取得 ----

	//使うモデルのパス
	std::string GetModelPath() const override { return "Asset/Models/Character/Enemy/Mausoleum/SkeletonWarrior/SkeletonWarrior.gltf"; }

	//ステータスのファイルのパス
	std::string GetStatusPath() const override { return kSkeletonWarriorStatusPath; }

	//専用の効果音
	std::string GetWalkSEPath() const override { return "Asset/Sound/SE/Enemy/Mausoleum/SkeletonWarrior/Walk.wav"; }
	std::string GetRunSEPath() const override { return "Asset/Sound/SE/Enemy/Mausoleum/SkeletonWarrior/Run.wav"; }
	std::string GetCrySEPath() const override { return "Asset/Sound/SE/Enemy/Mausoleum/SkeletonWarrior/Cry.wav"; }
	float GetRunSEPitch() const override { return 1.0f; }
};