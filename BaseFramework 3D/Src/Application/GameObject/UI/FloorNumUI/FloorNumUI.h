#pragma once
#include"../UIBase.h"		//UIの基底クラス

class GameScene;

//ミニマップの上に今の階数を出す(下に線を引く)
class FloorNumUI :public UIBase
{
public:

	//---- コンストラクタ・デストラクタ ----

	//コンストラクタ
	FloorNumUI() {};

	//デストラクタ
	~FloorNumUI()override {};

	//---- 基本の処理 ----

	//初期化(画像の読み込み)
	void Init()override;

	//2Dの描画(階数・「階層」・下線)
	void DrawSprite()override;

	//---- 設定 ----

	//階数を取るためのゲームシーンをセット
	// _spGameScene ... ゲームシーン
	void SetGameScene(std::shared_ptr<GameScene> _spGameScene) { m_wpGameScene = _spGameScene; }

private:

	//---- メンバ変数 ----

	//階数を取るためのゲームシーン
	std::weak_ptr<GameScene> m_wpGameScene;

	//「階層」の文字
	std::shared_ptr<KdTexture> m_spFloorTex;

	//下線
	std::shared_ptr<KdTexture> m_spUnderlineTex;

	//---- 定数 ----

};
