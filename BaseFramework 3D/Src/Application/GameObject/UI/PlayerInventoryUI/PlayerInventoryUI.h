#pragma once
#include"../UIBase.h"		//UIの基底クラス
#include"InventoryUIContext.h"		//アイテム画面の種類と共通部品

class GameScene;
class ConsumableUseController;
class PlayerBase;
class ItemTexInfo;

class ConsumableInventoryUI;
class WeaponInventoryUI;
class PlayerStatusInventoryUI;

//インベントリ画面
class PlayerInventoryUI :public UIBase
{
public:

	//---- コンストラクタ・デストラクタ ----

	//コンストラクタ
	PlayerInventoryUI() {};

	//デストラクタ
	~PlayerInventoryUI()override {};

	//---- 基本の処理 ----

	//初期化
	void Init()override;

	//更新前の処理
	void PreUpdate()override;

	//更新
	void Update()override;

	//描画前の処理
	void PreDraw()override;

	//2Dの描画
	void DrawSprite()override;

	//---- 取得 ----

	//インベントリが開いているか
	//戻り値 ... 開いていればtrue
	bool GetPlayerInventoryUIFlg() const { return m_playerInventoryUIFlg; }

	//---- 設定 ----

	//ゲームシーンをセット
	// _spGameScene ... ゲームシーン
	void SetGameScene(std::shared_ptr<GameScene> _spGameScene) { m_wpGameScene = _spGameScene; }

	//消費アイテムを使う指示を出すクラスをセット
	// _spConsumableUseController ... 消費アイテムを使う指示を出すクラス
	void SetConsumableUseController(std::shared_ptr<ConsumableUseController> _spConsumableUseController) { m_spContext->m_wpConsumableUseController = _spConsumableUseController; }

	//プレイヤーをセット
	// _spPlayerBase ... プレイヤー
	void SetPlayerBase(std::shared_ptr<PlayerBase> _spPlayerBase) { m_spContext->m_wpPlayer = _spPlayerBase; }

	//消費アイテムの画像一覧をセット
	// _spConsumableTexInfo ... 消費アイテムの画像一覧
	void SetConsumableTexInfo(std::shared_ptr<ItemTexInfo> _spConsumableTexInfo) { m_spContext->m_wpConsumableTexInfo = _spConsumableTexInfo; }

private:

	//---- 型 ----

	//どのインベントリを開いてるか
	enum InventoryType
	{
		ConsumableInventory,
		WeaponInventory,
		PlayerStatus,
		InventoryTypeSize,
	};

	//タブを切り替えるボタン1つ分の情報
	struct InventoryTypeChange
	{
		//タブの種類
		InventoryType m_ID = ConsumableInventory;
		//ボタンの位置
		Math::Vector2 m_2DPos;
		//マウスが乗っているか
		bool m_hit = false;
		//アイコンの画像
		std::shared_ptr<KdTexture>m_spIconTex;
		//アイコンの大きさ
		Math::Vector2 m_iconTexSize;
	};

	//---- メンバ変数 ----

	// 各タブで共有する情報（選択中の名前・説明、数字、演出、プレイヤーなど）
	std::shared_ptr<InventoryUIContext> m_spContext = std::make_shared<InventoryUIContext>();

	//選んだものの名前の位置
	Math::Vector2 m_selectNameTexPos;

	//選んだものの説明の位置
	Math::Vector2 m_selectExplanationTexPos;

	//ゲームシーン
	std::weak_ptr<GameScene> m_wpGameScene;

	//インベントリが開いてるかどうか
	bool m_playerInventoryUIFlg = false;

	//左の大きい枠の画像
	std::shared_ptr<KdTexture>m_spBack1Tex;

	//左の大きい枠の位置
	Math::Vector2 m_back1Tex2DPos;

	//右の枠の画像(今出しているもの)
	std::shared_ptr<KdTexture>m_spBack2Tex;

	//右の枠の画像(選んでいるとき)
	std::shared_ptr<KdTexture>m_spChangeBack2Tex;

	//右の枠の画像(何も選んでいないとき)
	std::shared_ptr<KdTexture>m_spNotSelect;

	//右の枠の位置
	Math::Vector2 m_back2Tex2DPos;

	//右の枠の大きさ
	Math::Vector2 m_back2Tex2DSize;

	//タブの帯の画像
	std::shared_ptr<KdTexture>m_spInventoryTypeTex;

	//タブの帯の位置
	Math::Vector2 m_inventoryType2DPos;

	//タブの帯の大きさ
	Math::Vector2 m_inventoryTypeSize;

	//今開いているタブ
	InventoryType m_nowInventoryType = ConsumableInventory;

	//タブの切り替えボタン
	InventoryTypeChange m_inventoryTypeChange[InventoryTypeSize];

	//各タブ
	std::shared_ptr<ConsumableInventoryUI>			m_spConsumableInventoryUI;

	//武器強化のタブ
	std::shared_ptr<WeaponInventoryUI>			m_spWeaponInventoryUI;

	//ステータスのタブ
	std::shared_ptr<PlayerStatusInventoryUI>	m_spPlayerStatusInventoryUI;

	//所持金(上の木の帯の右端に出す。どのタブでも見える)
	//値はプレイヤーのインベントリ(PlayerInventory)が持っている。ここでは描くだけ
	std::shared_ptr<KdTexture> m_spCoinTex;	// 金貨のアイコン
	std::shared_ptr<KdTexture> m_spGoldTex;	// 「G」

	//---- 基本の処理 ----

	// 所持金を描く
	void DrawMoney();

	//---- 取得 ----

	// InventoryType に対応するタブ
	// _type ... タブの種類
	InventoryTabBase* GetTab(InventoryType _type);

	//---- その他の処理 ----

	//インベントリの開閉を管理
	void PlayerInventoryOpen();

	//どのInventoryにするか
	void InventoryTypeChangeUpdate();

	//---- 定数 ----

	//インベントリを開閉するキー
	int m_openKey = 'B';
};
