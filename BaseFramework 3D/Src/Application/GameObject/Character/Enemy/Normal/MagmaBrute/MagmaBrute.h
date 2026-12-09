#pragma once

#include"../PressBot/PressBot.h"		//敵(プレスボット・工場)

//敵(溶岩の剛鬼・火山帯)
//背中に小さな火口を背負った岩の巨体。動き・攻撃はプレスボットと同じ。ステータスは専用のファイル(最初はプレスボットと同じ値)
class MagmaBrute :public PressBot
{
public:

	//---- コンストラクタ・デストラクタ ----

	//コンストラクタ
	MagmaBrute() {};

	//デストラクタ
	~MagmaBrute()override {};

	//---- 基本の処理 ----

	//初期化
	void Init()override;

protected:

	//---- 取得 ----

	//使うモデルのパス
	std::string GetModelPath() const override { return "Asset/Models/Character/Enemy/Volcano/MagmaBrute/MagmaBrute.gltf"; }

	//ステータスのファイルのパス
	std::string GetStatusPath() const override { return kMagmaBruteStatusPath; }

	//専用の効果音
	std::string GetWalkSEPath() const override { return "Asset/Sound/SE/Enemy/Volcano/MagmaBrute/Walk.wav"; }
	std::string GetCrySEPath() const override { return "Asset/Sound/SE/Enemy/Volcano/MagmaBrute/Cry.wav"; }
};
