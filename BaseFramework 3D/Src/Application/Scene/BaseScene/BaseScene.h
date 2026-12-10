#pragma once
#include"../../Info/GameData/GameResult.h"		//ゲーム結果・プレイ記録の構造体
#include"../../Info/AssetPath/AssetPath.h"		//Assetのファイルのパス

//シーンの基底クラス
class BaseScene
{
public:

	//---- コンストラクタ・デストラクタ ----

	//コンストラクタ
	BaseScene()			 {}

	//デストラクタ
	virtual ~BaseScene() {}

	//---- 基本の処理 ----

	//全オブジェクトの更新前の処理
	void PreUpdate();

	//全オブジェクトの更新
	void Update();

	//全オブジェクトの更新後の処理
	void PostUpdate();

	//全オブジェクトの描画前の処理
	void PreDraw();

	//全オブジェクトの描画
	void Draw();

	//全オブジェクトの2D描画
	void DrawSprite();

	//全オブジェクトのデバッグ描画
	void DrawDebug();

	//追加
	//ImGUIをいじるならこの中で
	virtual void ImGUI();

	//シーンの初期化
	virtual void Init();

	//---- 取得 ----

	// オブジェクトリストを取得
	const std::list<std::shared_ptr<KdGameObject>>& GetObjList()
	{
		return m_objList;
	}

	//今ポーズメニューを開いていいか
	//戻り値 ... 開いていいならtrue
	virtual bool CanOpenPause();

	//---- 設定 ----

	// オブジェクトリストに追加
	// _spObj ... 追加するオブジェクト
	void AddObject(const std::shared_ptr<KdGameObject>& _spObj)
	{
		m_objList.push_back(_spObj);
	}

	//ポーズ中にするかをセット
	// _flg ... ポーズ中ならtrue
	void SetPoseFlg(bool _flg) { m_poseFlg = _flg; }

	//ゲーム結果を保存
	virtual void SetGameResult() {};

	//BGMの音量を今の設定に合わせる(ポーズ中も呼ばれる)
	virtual void ApplyBGMVolume() {}

	//ポーズメニューを開いたときに呼ばれる
	virtual void OnPauseOpen() {}

protected:

	//---- メンバ変数 ----

	// 全オブジェクトのアドレスをリストで管理
	std::list<std::shared_ptr<KdGameObject>> m_objList;

	//ポーズ中か
	bool m_poseFlg=false;

	//パス
	const std::string m_inventoryFilePath = kPlayerInventoryDataPath;

	//リザルト画面用の持ち物のファイルのパス
	const std::string m_inventoryGameResultFilePath = kGameResultInventoryDataPath;

	//パス
	const std::string m_weaponStrengtheningFilePath = kPlayerWeaponStrengtheningDataPath;

	//リザルト画面用の武器の強化情報のファイルのパス
	const std::string m_weaponStrengtheningGameResultFilePath = kGameResultWeaponStrengtheningDataPath;

	//武器の強化のマスターデータのファイルのパス
	const std::string m_weaponStrengtheningMSDateFilePath = kWeaponsStrengtheningMasterPath;

	//プレイヤーのステータスの保存
	//パス
	const std::string m_playerStatusFilePath = kPlayerStatusDataPath;

	//リザルト画面用のプレイヤーのステータスのファイルのパス
	const std::string m_playerStatusGameResultFilePath = kGameResultPlayerStatusDataPath;

	//パス
	const std::string m_gameRecordFilePath = kGameRecordDataPath;

	//ショップの値段・最初の在庫数のファイルのパス
	const std::string m_shopMasterFilePath = kShopMasterDataPath;

	//ショップの今の在庫のファイルのパス
	const std::string m_shopStockFilePath = kShopStockDataPath;

	//---- その他の処理 ----

	// 継承先シーンで必要ならオーバーライドする
	virtual void Event();

private:
};
