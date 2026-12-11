//---- 自分のヘッダー ----
#include "TitleScene.h"												//タイトルシーン

//---- シーン ----
#include"../SceneManager.h"										//シーンの管理

//---- カメラ ----
#include"../../GameObject/Camera/TPSCamera/TPSCamera.h"				//三人称カメラ

//---- キャラクター ----
#include"../../GameObject/TitleMove/TitleMove.h"					//タイトル画面で歩き回るキャラ

//---- 敵 ----
#include"../../GameObject/Character/Enemy/EnemyManager.h"			//敵の管理
#include"../../GameObject/Character/Enemy/EnemyBase.h"				//敵の基底クラス

//---- マップ ----
#include"../../GameObject/Terrains/Map/MapManager.h"				//マップの管理・経路探索

//---- マップオブジェクト ----
#include"../../GameObject/Terrains/MapObj/MapObjManager.h"			//マップオブジェクトの管理

//---- UI ----
#include"../../GameObject/UI/VOLUI/VOLUI.h"							//音量設定画面
#include"../../GameObject/UI/UIManager.h"							//UIの管理
#include"../../GameObject/UI/DrawTex/DrawTex.h"						//画像を1枚描くUI

//---- ボタン ----
#include"../../GameObject/Button/GameButton/GameButton.h"			//ゲームシーンへ進むボタン
#include"../../GameObject/Button/PrepareButton/PrepareButton.h"		//準備シーンへ進むボタン

//---- エディター ----
#include"../../Editor/TitleSceneEditor/TitleSceneEditor.h"			//タイトルシーンの配置編集エディター

//---- 便利機能 ----
#include"../../Info/DebugInfo/DebugInfo.h"							//デバッグ用の状態
#include"../../Info/MouseInfo/MouseInfo.h"							//マウス入力
#include"../../Info/JsonUtil/JsonUtil.h"		//JSONの読み書き

//---- データのリセット ----
#include"../../GameObject/Character/Player/PlayerInventory/PlayerInventory.h"	//プレイヤーの所持品
#include"../../GameObject/Weapon/WeaponBase.h"								//武器の強化情報
#include"../../Info/AssetPath/AssetPath.h"		//Assetのファイルのパス
#include"../../Info/SaveData/SaveDataIO.h"

//タイトルの BGM の音量の倍率(作ったときと毎フレームで同じ値を使う)
namespace { constexpr float kTitleBGMVolRate = 0.5f; }

//=============================================
// コンストラクタ・デストラクタ
//=============================================

//デストラクタ
TitleScene::~TitleScene()
{
	if (m_spTitleBGM)
	{
		m_spTitleBGM->Stop();
	}
}

//=============================================
// 基本の処理
//=============================================

//ショップの在庫を最初の数に戻す(ShopMasterData の startStock)
void TitleScene::ResetShopStock()
{
	//マスターを読む
	nlohmann::json master = nlohmann::json::object();
	if (!JsonUtil::LoadJson(m_shopMasterFilePath, master))
	{
		KdDebugGUI::Instance().AddLog(U8("[Error] ショップのマスターが見つからないか、壊れています : %s\n"), m_shopMasterFilePath.c_str());
		return;
	}

	//マスターの "startStock" を在庫にして作り直す
	nlohmann::json stock = nlohmann::json::object();
	for (const char* key : { "potions", "materials", "weapons" })
	{
		stock[key] = nlohmann::json::array();
		if (!master.contains(key) || !master[key].is_array()) { continue; }

		for (const auto& item : master[key])
		{
			stock[key].push_back({
				{"id", item.value("id", -1)},
				{"name", item.value("name", std::string{})},
				{"stock", item.value("startStock", 0)}
				});
		}
	}

	if (!JsonUtil::SaveJson(m_shopStockFilePath, stock, 4)) { return; }

	KdDebugGUI::Instance().AddLog(U8("ショップの在庫をリセットしました\n"));
}

//プレイヤーのデータを最初の状態に戻す
//(ステータス・持ち物・所持金・持っている武器・武器の強化・装備中の武器)
void TitleScene::ResetPlayerData()
{
	//---- ステータス:最初のステータス(Status.json)をそのまま写す ----
	{
		nlohmann::json status;
		if (JsonUtil::LoadJson(m_playerDefaultStatusFilePath, status))
		{
			JsonUtil::SaveJson(m_playerStatusFilePath, status, 4);
		}
	}

	//---- 持ち物:個数を0・所持金を0にする(倒れたときと同じ) ----
	{
		std::vector<std::vector<Inventory>> lists = SaveDataIO::Instance().LoadInventoryData(m_inventoryFilePath);
		SaveDataIO::Instance().SaveInventoryData(false, lists[0], lists[1], m_inventoryFilePath, 0);
	}

	//---- 持っている武器:ダガーだけにする ----
	{
		std::vector<bool> owned(PlayerWeaponInfoSize, false);
		owned[PlayerWeaponInfo_Dagger] = true;
		SaveDataIO::Instance().SaveOwnedWeapons(owned);
	}

	//---- 武器の強化:全部の武器を最初の状態にする ----
	SaveDataIO::Instance().SaveWeaponStrengtheningData(false, m_weaponStrengtheningFilePath, {}, SceneManager::Instance().GetPlayerWeaponInfo());

	//---- 装備中の武器:ダガーにする ----
	SceneManager::Instance().SetPlayerWeaponInfo(PlayerWeaponInfo_Dagger);
	{
		JsonUtil::SaveJson(m_playerEquipFilePath, nlohmann::json{ {"equippedWeapon", static_cast<int>(PlayerWeaponInfo_Dagger)} }, 4);
	}

	KdDebugGUI::Instance().AddLog(U8("プレイヤーのデータをリセットしました\n"));
}

//歴代の記録(最新・ベスト3)を消す
void TitleScene::ResetGameRecord()
{
	//最新もベストも無い状態にする
	nlohmann::json data = nlohmann::json::object();
	data["Best"] = nlohmann::json::array();

	if (!JsonUtil::SaveJson(m_gameRecordFilePath, data, 4)) { return; }

	KdDebugGUI::Instance().AddLog(U8("歴代の記録を削除しました\n"));
}

//フォルダ _fromDir のプレイヤーデータを _toDir に写す(m_playerDataFileNames のファイルだけ)
// _fromDir ... 写す元のフォルダ
// _toDir ... 写す先のフォルダ(無ければ作る)
//戻り値 ... 全部写せたらtrue
bool TitleScene::CopyPlayerDataFiles(const std::string& _fromDir, const std::string& _toDir)
{
	std::error_code ec;
	std::filesystem::create_directories(_toDir, ec);

	bool allOk = true;
	for (const std::string& name : m_playerDataFileNames)
	{
		const std::string from = _fromDir + name;
		const std::string to = _toDir + name;

		//元に無いファイルは飛ばす(写す先の今のファイルはそのまま)
		if (!std::filesystem::exists(from))
		{
			KdDebugGUI::Instance().AddLog(U8("[Warning] 見つからないので飛ばしました : %s\n"), from.c_str());
			allOk = false;
			continue;
		}

		std::filesystem::copy_file(from, to, std::filesystem::copy_options::overwrite_existing, ec);
		if (ec)
		{
			KdDebugGUI::Instance().AddLog(U8("[Error] 写せませんでした : %s → %s\n"), from.c_str(), to.c_str());
			allOk = false;
			ec.clear();
		}
	}
	return allOk;
}

//今のプレイ用データ(PlayerData フォルダ)を、発表用データ(PresentationData フォルダ)に丸ごと写す
//戻り値 ... 全部写せたらtrue
bool TitleScene::SavePresentationData()
{
	const bool ok = CopyPlayerDataFiles(m_playerDataDir, m_presentationDataDir);
	KdDebugGUI::Instance().AddLog(ok ? U8("発表用データを保存しました\n") : U8("発表用データの保存で、写せなかったファイルがあります\n"));
	return ok;
}

//発表用データ(PresentationData フォルダ)を、プレイ用データ(PlayerData フォルダ)に丸ごと写す
//装備中の武器は SceneManager も覚えているので、それも読み直す
//戻り値 ... 全部写せたらtrue
bool TitleScene::LoadPresentationData()
{
	if (!std::filesystem::exists(m_presentationDataDir))
	{
		KdDebugGUI::Instance().AddLog(U8("[Error] 発表用データがありません : %s\n"), m_presentationDataDir.c_str());
		return false;
	}

	const bool ok = CopyPlayerDataFiles(m_presentationDataDir, m_playerDataDir);

	//装備中の武器は SceneManager が覚えているので、写したファイルから読み直して入れる
	{
		nlohmann::json data;
		if (JsonUtil::LoadJson(m_playerEquipFilePath, data) && data.is_object())
		{
			int weapon = data.value("equippedWeapon", static_cast<int>(PlayerWeaponInfo_Dagger));
			if (weapon < 0 || weapon >= PlayerWeaponInfoSize) { weapon = PlayerWeaponInfo_Dagger; }
			SceneManager::Instance().SetPlayerWeaponInfo(static_cast<PlayerWeaponInfo>(weapon));
		}
	}

	KdDebugGUI::Instance().AddLog(ok ? U8("発表用データを読み込みました\n") : U8("発表用データの読み込みで、写せなかったファイルがあります\n"));
	return ok;
}

//シーンの初期化
void TitleScene::Init()
{
	DebugInfo::Instance().SetSceneManagerImGUIFlg(false);
	
	m_spTitleSceneEditor = std::make_shared<TitleSceneEditor>();


	m_factory.RegisterCreateFunction("GameButton", []() {
		std::shared_ptr<GameButton>spObj = std::make_shared<GameButton>();
		spObj->Init();
		return spObj;
		});

	m_factory.RegisterCreateFunction("PrepareButton", []() {
		std::shared_ptr<PrepareButton>spObj = std::make_shared<PrepareButton>();
		spObj->Init();
		return spObj;
		});


	SetObjectList();

	/////////////////////////////////////////
	//カメラ
	/////////////////////////////////////////
	m_spCamera = std::make_shared<TPSCamera>();
	m_spCamera->Init();
	m_objList.push_back(m_spCamera);


	/////////////////////////////////////////
	//マップ
	/////////////////////////////////////////
	m_spMapManager = std::make_shared<MapManager>();
	m_spMapManager->Init();
	m_objList.push_back(m_spMapManager);


	/////////////////////////////////////////
	//敵
	/////////////////////////////////////////
	m_spEnemyManager = std::make_shared<EnemyManager>();
	m_spEnemyManager->Init();
	m_objList.push_back(m_spEnemyManager);

	/////////////////////////////////////////
	//マップオブジェクト
	/////////////////////////////////////////
	m_spMapObjManager = std::make_shared<MapObjManager>();
	m_spMapObjManager->Init();
	m_objList.push_back(m_spMapObjManager);

	/////////////////////////////////////////
	// TitleMove
	/////////////////////////////////////////
	m_spTitleMove = std::make_shared<TitleMove>();
	m_objList.push_back(m_spTitleMove);


	/////////////////////////////////////////
	// UI
	/////////////////////////////////////////
	std::shared_ptr<UIManager>spUIManager = std::make_shared<UIManager>();
	spUIManager->Init();
	m_objList.push_back(spUIManager);


	std::shared_ptr<DrawTex>spDrawTex = std::make_shared<DrawTex>();
	spDrawTex->Init();
	spDrawTex->Set2DPos({ 0,200 });

	spDrawTex->LoadTex("Asset/Textures/Tite/TitelName.png");
	spUIManager->AddUIObj(spDrawTex);

	/////////////////////////////////////////
	m_spTitleMove->SetMapManager(m_spMapManager);
	m_spTitleMove->SetCamera(m_spCamera);


	m_spCamera->SetTarget(m_spTitleMove);
	m_spMapManager->SetCamera(m_spCamera);
	m_spMapManager->SetMapObjManager(m_spMapObjManager);
	m_spMapManager->SetEnemyManager(m_spEnemyManager);
	m_spMapObjManager->ObjSetCamera(m_spCamera);

	m_spEnemyManager->SetMapManager(m_spMapManager);
	m_spEnemyManager->SetCamera(m_spCamera);
	if (m_spCamera)
	{
		KdEffekseerManager::GetInstance().SetCamera(m_spCamera->GetCamera());
	}



	//
	Math::Vector2 size = { 50,50 };
	m_spMapManager->GenerateMap(size, 20, MapType_Dungeon);

	m_spCamera->SetPos(m_spMapManager->GetPlayerSpawnPos());
	m_spTitleMove->SetPos(m_spMapManager->GetPlayerSpawnPos());

	m_spTitleMove->SetNextPos(m_spMapManager->GetRandomPos());
	m_spTitleMove->SetMoveFlg(true);

	m_spMapManager->SetPlayerChunk(m_spMapManager->GetPlayerSpawnPos());

	//音
	if (!m_spTitleBGM)
	{
		m_spTitleBGM = KdAudioManager::Instance().Play("Asset/Sound/BGM/Titel/TitelBGM.wav", true);
		if (m_spTitleBGM)
		{
			m_spTitleBGM->SetVolume(VOLInfo::Instance().GetMSBGMVol() * kTitleBGMVolRate);
		}
	}
}

//=============================================
// 設定
//=============================================

//タイトル画面のオブジェクトを読み込んで並べる
void TitleScene::SetObjectList()
{
	nlohmann::json root;
	if (!JsonUtil::LoadJson(kTitleObjectListPath, root) || !root.is_object())
	{
		KdDebugGUI::Instance().AddLog(U8("[Error] タイトルの配置ファイルが見つからないか、壊れています : %s\n"), kTitleObjectListPath);
		return;
	}

	for (auto& item : root["objects"]) {
		std::string name = item["name"];
		std::string dataPath = item["data_path"];

		auto obj = m_factory.CreateGameObject(name);
		if (obj)
		{
			obj->SetFilePass(dataPath);
			obj->DataLoad();
			m_objList.push_back(obj);
		}

	}
}

//=============================================
// その他の処理
//=============================================

//BGMの音量を今の設定に合わせる(ポーズ中も呼ばれる)
void TitleScene::ApplyBGMVolume()
{
	if (m_spTitleBGM)
	{
		m_spTitleBGM->SetVolume(VOLInfo::Instance().GetMSBGMVol() * kTitleBGMVolRate);
	}
}

//シーンのイベント(毎フレーム)
void TitleScene::Event()
{
	//BGM の音量を毎フレーム設定に合わせる
	ApplyBGMVolume();

	MouseInfo::Instance().SetMouseFreeFlg(true);

	if (!m_spMapManager) { return; }
	if (!m_spTitleMove) { return; }

	m_spMapManager->SetPlayerChunk(m_spTitleMove->GetPos());

	//プレイヤーのあたり判定リストを毎フレーム更新
	m_spMapManager->MapHit(m_spTitleMove);

	if (m_spMapObjManager)
	{
		m_spMapObjManager->SetMapObjUpdateList(m_spMapManager);
	}

	if (m_spEnemyManager)
	{
		m_spEnemyManager->SetEnemyUpdateList(m_spMapManager);
	}

	//敵のあたり判定リストを毎フレーム更新
	if (!m_spEnemyManager) { return; }
	for (auto spEnemy : m_spEnemyManager->GetEnemyUpdateList())
	{
		m_spMapManager->MapHitEnemy(spEnemy);
		if (m_spMapObjManager)
		{
			m_spMapObjManager->MapObjHit(spEnemy);
		}
	}
}
