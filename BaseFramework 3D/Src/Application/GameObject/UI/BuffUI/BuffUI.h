#pragma once
#include"../UIBase.h"		//UIの基底クラス

class ItemTexInfo;
class PlayerBase;

//バフの表示
class BuffUI :public UIBase
{
public:

	//---- コンストラクタ・デストラクタ ----

	//コンストラクタ
	BuffUI() {};

	//デストラクタ
	~BuffUI() override{};

	//---- 基本の処理 ----

	//初期化
	void Init()override;

	//描画前の処理
	void PreDraw()override;

	//2Dの描画
	void DrawSprite()override;

	//---- 設定 ----

	//消費アイテムの画像一覧をセット
	// _spConsumableTexInfo ... 消費アイテムの画像一覧
	void SetConsumableTexInfo(std::shared_ptr<ItemTexInfo> _spConsumableTexInfo) { m_wpConsumableTexInfo = _spConsumableTexInfo; }

	//プレイヤーをセット
	// _spPlayer ... プレイヤー
	void SetPlayer(std::shared_ptr<PlayerBase>_spPlayer) { m_wpPlayer = _spPlayer; }

private:

	//---- 型 ----

	//表示中のバフのアイコン1つ分の情報
	struct BuffUIInfo {

		//バフ(消費アイテム)の番号
		int m_ID = 0;
		//残り時間の針の角度
		float m_angle = 0;
		//表示位置
		Math::Vector2 m_pos;

	};

	//---- メンバ変数 ----

	//消費アイテムの画像一覧
	std::weak_ptr<ItemTexInfo>m_wpConsumableTexInfo;

	//プレイヤー
	std::weak_ptr<PlayerBase>m_wpPlayer;

	//アイコンの大きさ
	Math::Vector2 m_iconSize;

	//表示するバフの一覧
	std::list<BuffUIInfo> m_consumableBuffUIInfoList;

	//残り時間の針の画像
	std::shared_ptr<KdTexture>m_spBuffTex;
};
