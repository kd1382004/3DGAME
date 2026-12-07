#pragma once
#include"../UIBase.h"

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

	//表示位置(数字の右端)
	const Math::Vector2 UAPos = { -590.0f, 300.0f };

	//数字の大きさ(元の画像は1文字 9×14)
	const float UANumSize = 2.0f;

	//数字と「階」の文字のすき間
	const float UATextGap = 4.0f;

	//下線と文字のすき間
	const float UALineGap = 4.0f;

	//下線を数字の左端よりどれだけ左から始めるか
	const float UALineExtend = 6.0f;
};
