#pragma once

#include"../ScrapBot/ScrapBot.h"		//敵(スクラップボット・工場)

//敵(燼鬼・火山帯)
//冷えた溶岩の体に黒曜石の角と爪を持つ小鬼。動き・攻撃はスクラップボットと同じ。ステータスは専用のファイル(最初はスクラップボットと同じ値)
class CinderImp :public ScrapBot
{
public:

	//---- コンストラクタ・デストラクタ ----

	//コンストラクタ
	CinderImp() {};

	//デストラクタ
	~CinderImp()override {};

	//---- 基本の処理 ----

	//初期化
	void Init()override;

protected:

	//---- 取得 ----

	//使うモデルのパス
	std::string GetModelPath() const override { return "Asset/Models/Character/Enemy/Volcano/CinderImp/CinderImp.gltf"; }

	//ステータスのファイルのパス
	std::string GetStatusPath() const override { return kCinderImpStatusPath; }

	//専用の効果音
	std::string GetWalkSEPath() const override { return "Asset/Sound/SE/Enemy/Volcano/CinderImp/Walk.wav"; }
	std::string GetRunSEPath() const override { return "Asset/Sound/SE/Enemy/Volcano/CinderImp/Run.wav"; }
	std::string GetCrySEPath() const override { return "Asset/Sound/SE/Enemy/Volcano/CinderImp/Cry.wav"; }
	float GetRunSEPitch() const override { return 1.0f; }
};
