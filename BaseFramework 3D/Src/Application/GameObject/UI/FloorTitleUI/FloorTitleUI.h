#pragma once
#include"../UIBase.h"

//階が変わったときに画面を暗くして「マップ名」と「○階層」を出すUI
class FloorTitleUI :public UIBase
{
public:

	//---- コンストラクタ・デストラクタ ----

	//コンストラクタ
	FloorTitleUI() {};

	//デストラクタ
	~FloorTitleUI() {};

	//---- 基本の処理 ----

	//初期化(画像の読み込み)
	void Init()override;

	//更新(表示時間を進めて、文字の透明度を決める)
	void Update()override;

	//2Dの描画(黒い板・マップ名・階層)
	void DrawSprite()override;

	//---- 取得 ----

	//表示し終わったかを返す
	//戻り値 ... 表示時間(UAShowTime)を過ぎたならtrue
	bool IsFinished() const { return (m_timer >= UAShowTime); }

	//---- その他の処理 ----

	//表示を始める
	// _floor ... 階層
	// _mapType ... マップの種類(MapType を int にしたもの。マップ名の画像を選ぶ)
	void Show(int _floor, int _mapType)
	{
		m_active = true;
		m_floor = _floor;
		m_mapType = _mapType;
		m_timer = 0;
	}

	//表示をやめる
	void Hide()
	{
		m_active = false;
	}

private:

	//---- メンバ変数 ----

	//表示中か
	bool m_active = false;

	//表示する階層
	int m_floor = 0;

	//今表示しているマップの種類
	int m_mapType = 0;

	//表示を始めてからの時間(秒)
	float m_timer = 0;

	//文字の透明度(ふわっと出て、ふわっと消える)
	float m_alpha = 0;

	//画面全体を覆う黒い板
	std::shared_ptr<KdTexture> m_spBlackTex;

	//「階層」の文字
	std::shared_ptr<KdTexture> m_spFloorTex;

	//マップ名の画像(MapType の順番に並べる)
	std::vector<std::shared_ptr<KdTexture>> m_spMapNameTexList;

	//---- 定数 ----

	//マップ名を出す高さ(画面の中心から上へ)
	const float UAMapNamePosY = 150.0f;

	//表示する時間(秒)
	const float UAShowTime = 1.6f;

	//文字が出る・消えるのにかける時間(秒)
	const float UATextFade = 0.5f;
};
