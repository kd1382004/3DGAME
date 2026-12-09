//---- 自分のヘッダー ----
#include "GameScene.h"																								//ゲームシーン

//---- カメラ ----
#include"../../GameObject/Camera/TPSCamera/TPSCamera.h"																//三人称カメラ

//---- プレイヤー ----
#include"../../GameObject/Character/Player/PlayerBase.h"															//プレイヤー
#include"../../GameObject/Character/Player/PlayerBuffManager/PlayerBuffManager.h"									//プレイヤーのバフ管理
#include"../../GameObject/Character/Player/PlayerInventory/PlayerInventory.h"										//プレイヤーの所持品

//---- 敵 ----
#include"../../GameObject/Character/Enemy/EnemyManager.h"															//敵の管理
#include"../../GameObject/Character/Enemy/EnemyBase.h"																//敵の基底クラス

//---- 武器 ----
#include"../../GameObject/Weapon/Dagger/Dagger.h"																	//短剣
#include"../../GameObject/Weapon/Sword/Sword.h"																		//剣
#include"../../Editor/WeaponStrengtheningEditor/WeaponStrengtheningEditor.h"								//武器強化データ編集エディター
#include"../../GameObject/Weapon/ComboStep/ComboStepEditor.h"														//コンボ編集エディター

//---- アクセサリー ----
#include"../../GameObject/Accessory/AccessoryManager.h"																//アクセサリーの管理

//---- 消費アイテム ----
#include"../../GameObject/Consumable/ConsumableType.h"																//消費アイテムの種類
#include"../../GameObject/Consumable/ConsumableUseController.h"															//消費アイテムの使用処理

//---- マップ ----
#include"../../GameObject/Terrains/Map/MapBase.h"																	//マップ部品の基底クラス
#include"../../GameObject/Terrains/Map/MapManager.h"																//マップの管理・経路探索

//---- マップオブジェクト ----
#include"../../GameObject/Terrains/MapObj/MapObjBase.h"																//マップオブジェクトの基底クラス
#include"../../GameObject/Terrains/MapObj/MapObjManager.h"															//マップオブジェクトの管理
#include"../../Editor/TreasureChestTableEditor/TreasureChestTableEditor.h"		//宝箱のドロップテーブル編集エディター

//---- ワープゲート ----
#include"../../GameObject/WarpGate/WarpGateManager.h"																//ワープゲートの管理

//---- エフェクト ----
#include"../../GameObject/Effect/EffectManager.h"																	//エフェクトの管理

//---- UI ----
#include"../../GameObject/UI/UIManager.h"																			//UIの管理
#include"../../GameObject/UI/BuffUI/BuffUI.h"																		//バフの表示
#include"../../GameObject/UI/HitDamage/HitDamage.h"																	//ダメージ数字の表示
#include"../../GameObject/UI/KeyGuideUI/KeyGuideUI.h"																			//キー表示付きUIの基底クラス
#include"../../GameObject/UI/ItemBar/ItemBar.h"																		//アイテムバー
#include"../../GameObject/UI/LockOnUI/LockOnUI.h"																		//ロックオンの照準
#include"../../GameObject/UI/FloorTitleUI/FloorTitleUI.h"
#include"../../GameObject/UI/FloorNumUI/FloorNumUI.h"

//---- エディター ----
#include"../../Editor/CharaStatusEditor/CharaStatusEditor.h"														//キャラステータス編集エディター
#include"../../Editor/EnemyAttackPatternEditor/EnemyAttackPatternEditor.h"											//敵の攻撃パターン編集エディター

//---- 便利機能 ----
#include"../../Info/MouseInfo/MouseInfo.h"																			//マウス入力
#include"../../Info/FadeDraw/FadeDraw.h"																			//画面フェードの描画
#include"../../main.h"		//アプリケーション本体(FPSの上限)
#include"../../Info/FrameProfiler/FrameProfiler.h"		//処理時間の計測(チャンク比較用)
#include"../../../Application/Info/DebugInfo/DebugInfo.h"															//デバッグ用の状態
#include"../../Info/SE/SEPlayer.h"																			//効果音
#include"../../Info/AssetPath/AssetPath.h"		//Assetのファイルのパス
#include"../../Info/Constant/Constant.h"		//2つ以上のファイルで使う定数

namespace
{
	//BGM の音量の倍率(設定の音量 × この値)
	constexpr float kGameBGMVolRate = 0.4f;	//通常の階
	constexpr float kBossBGMVolRate = 0.1f;	//ボスの階(わざと小さめ)
	//工場マップの環境音の音量の倍率
	constexpr float kFactoryAmbientVolRate = 0.3f;
	//火山帯マップの環境音の音量の倍率
	constexpr float kVolcanoAmbientVolRate = 0.3f;
	//霊廟マップの環境音の音量の倍率
	constexpr float kMausoleumAmbientVolRate = 0.3f;
	//暗転・明転にかける時間(秒)
	constexpr float kFloorFadeTime = 0.5f;

	//マップが広がる量のランダムの最小の割合
	constexpr float kMapGrowthRandMin = 0.8f;
	//マップが広がる量のランダムの最大の割合
	constexpr float kMapGrowthRandMax = 1.2f;
	//1階ごとにマップが大きくなる倍率
	constexpr float kMapGrowthRate = 1.01f;
	//ボスが出てくる音の大きさ
	constexpr float kBossAppearSEVol = 0.9f;
	//デバッグで倒すときのダメージの倍率(最大HPに対して)
	constexpr float kKillDamageRate = 10.0f;
	//計測する秒数の最大
	constexpr float kProfileSecMax = 30.0f;
	//ボスの階の環境光
	const Math::Vector4 kBossAmbient = { 0.8,0.8,0.8,0.8 };
}

//=============================================
// コンストラクタ・デストラクタ
//=============================================

//デストラクタ
GameScene::~GameScene()
{
	if (m_spBossBGM)
	{
		m_spBossBGM->Stop();
	}

	if (m_spGameBGM)
	{
		m_spGameBGM->Stop();
	}

	if (m_spFactoryAmbientSE)
	{
		m_spFactoryAmbientSE->Stop();
	}

	if (m_spVolcanoAmbientSE)
	{
		m_spVolcanoAmbientSE->Stop();
	}

	if (m_spMausoleumAmbientSE)
	{
		m_spMausoleumAmbientSE->Stop();
	}
}

//=============================================
// 基本の処理
//=============================================

//ImGuiの表示
void GameScene::ImGUI()
{
	for (auto spCamera : m_spCharacterStatus)
	{
		spCamera->ImGUI();
	}

	//デバッグ
	DebugImGUI();

	//チャンク比較(FPS・処理時間の計測)
	ChunkProfileImGUI();

	//ImGUI
	if (ImGui::TreeNode(U8("階数")))
	{
		if (ImGui::Button(U8("次の階")))
		{
			RequestNextFloor();
		}

		if (ImGui::Button(U8("マップの種類を強制変更変更")))
		{
			// 次のエリア開始階へ移動
			int area = (m_displayFloor - 1) / m_bossInterval;
			area++;
			m_displayFloor = m_bossInterval * area;
			RequestNextFloor();
		}

		ImGui::TreePop();
	}

	// ImGui の更新処理の中で毎フレーム呼ぶ
	if (ImGui::TreeNode(U8("エディター")))
	{
		for (EditorEntry& editor : m_editors)
		{
			ImGui::Checkbox(editor.m_name, &editor.m_open);
		}
		ImGui::TreePop();
	}

	//開いているエディターだけ描画（×で閉じると open が false になる）
	for (EditorEntry& editor : m_editors)
	{
		if (editor.m_open && editor.m_draw)
		{
			ImGui::SetNextWindowBgAlpha(1.0f);
			editor.m_draw(&editor.m_open);
		}
	}

	//敵の攻撃パターンを保存したら、敵がすぐ読み直す
	if (m_spEnemyAttackPatternEditor && m_spEnemyAttackPatternEditor->PopSaved())
	{
		ReloadEnemyAttackPatterns();
	}
}

//シーンの初期化
void GameScene::Init()
{
	DebugInfo::Instance().SetSceneManagerImGUIFlg(false);
	MouseInfo::Instance().SetMouseFreeFlg(false);

	m_displayFloorInfo = DisplayFloorInfo{};



	/////////////////////////////////////////
	//ゲームシーン
	/////////////////////////////////////////
	auto spSelf = shared_from_this();
	m_displayFloor = 0;

	/////////////////////////////////////////
	//カメラ
	/////////////////////////////////////////
	m_spCamera = std::make_shared<TPSCamera>();
	m_spCamera->Init();
	m_objList.push_back(m_spCamera);


	/////////////////////////////////////////
	//プレイヤー
	/////////////////////////////////////////
	m_spPlayer = std::make_shared<PlayerBase>();
	m_spPlayer->Init();
	m_spPlayer->SetPlayerWeaponInfo(SceneManager::Instance().GetPlayerWeaponInfo());
	m_spPlayer->LoadCharaStatus(m_playerStatusFilePath);
	m_objList.push_back(m_spPlayer);


	std::vector<std::vector<Inventory>> inventoryData = LoadInventoryData(m_inventoryFilePath);;
	m_spPlayer->SetConsumableInventoryList(inventoryData[0]);
	m_spPlayer->SetWeaponsStrengtheningInventoryList(inventoryData[1]);
	m_spPlayer->GetPlayerInventory()->SetMoney(LoadMoney());	// 所持金

	//出発したときの持ち込みを覚えておく(冒険の記録で使う)
	m_carryIn.m_weapon = SceneManager::Instance().GetPlayerWeaponInfo();
	m_carryIn.m_consumableNum = 0;
	for (const auto& consumable : inventoryData[0])
	{
		m_carryIn.m_consumableNum += consumable.m_num;
	}
	m_carryIn.m_money = m_spPlayer->GetPlayerInventory()->GetMoney();
	m_playDate = static_cast<long long>(std::time(nullptr));

	m_spCharacterStatus.push_back(m_spPlayer);

	/////////////////////////////////////////
	//武器
	/////////////////////////////////////////

	switch (SceneManager::Instance().GetPlayerWeaponInfo())
	{
	case PlayerWeaponInfo_Dagger:
		m_spWeapon = std::make_shared<Dagger>();
		break;
	case PlayerWeaponInfo_Sword:
		m_spWeapon = std::make_shared<Sword>();
		break;
	case PlayerWeaponInfoSize:
		break;
	default:
		break;
	}


	m_spWeapon->Init();
	// マスタを土台にセーブの進行状況を重ねる
	m_spWeapon->SetWeaponsStrengtheningInfo(LoadMergedWeaponStrengtheningData(m_weaponStrengtheningFilePath));


	m_objList.push_back(m_spWeapon);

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
	//ワープゲートマネージャー
	/////////////////////////////////////////	
	m_spWarpGateManager = std::make_shared<WarpGateManager>();
	m_spWarpGateManager->Init();
	m_objList.push_back(m_spWarpGateManager);


	/////////////////////////////////////////
	//エフェクトマネージャー
	/////////////////////////////////////////	
	std::shared_ptr<EffectManager>spEffect = std::make_shared<EffectManager>();
	spEffect->Init();
	m_objList.push_back(spEffect);


	/////////////////////////////////////////
	//消費アイテム使用コントローラー
	/////////////////////////////////////////	
	m_spConsumableUseController = std::make_shared<ConsumableUseController>();


	/////////////////////////////////////////
	//UI
	/////////////////////////////////////////	
	m_spUIManager = std::make_shared<UIManager>();
	m_spUIManager->Init();
	m_spUIManager->SetConsumableTexInfo();
	m_spUIManager->AddPlayerInventoryUI();
	m_spUIManager->AddUIMapManager();
	m_objList.push_back(m_spUIManager);



	/////////////////////////////////////////
	//アクセサリー
	/////////////////////////////////////////	
	std::shared_ptr<AccessoryManager> spAccessoryManager = std::make_shared<AccessoryManager>();
	spAccessoryManager->Init();
	m_objList.push_back(spAccessoryManager);

	/////////////////////////////////////////
	//UIにセット
	/////////////////////////////////////////
	m_spUIManager->SetPlayer(m_spPlayer);
	m_spUIManager->SetGameScene(spSelf);
	m_spUIManager->SetConsumableUseController(m_spConsumableUseController);

	std::shared_ptr<BuffUI>spBuffUI = std::make_shared<BuffUI>();
	spBuffUI->Init();
	spBuffUI->Set2DPos({ -180,-320 });
	spBuffUI->SetConsumableTexInfo(m_spUIManager->GetConsumableTexInfo());
	spBuffUI->SetPlayer(m_spPlayer);
	m_spUIManager->AddUIObj(spBuffUI);

	//アイテムバー(ホイールで選んでFで使う)
	std::shared_ptr<ItemBar> spItemBar = std::make_shared<ItemBar>();
	spItemBar->Init();
	spItemBar->SetPlayer(m_spPlayer);
	spItemBar->SetConsumableUseController(m_spConsumableUseController);
	spItemBar->SetConsumableTexInfo(m_spUIManager->GetConsumableTexInfo());
	spItemBar->SetPlayerInventoryUI(m_spUIManager->GetPlayerInventoryUI());
	m_spUIManager->AddUIObj(spItemBar);

	std::shared_ptr<HitDamage>spHitDamage = std::make_shared<HitDamage>();
	spHitDamage->Init();
	spHitDamage->SetCamera(m_spCamera);
	m_spUIManager->AddUIObj(spHitDamage);

	std::shared_ptr<KeyGuideUI>spUIBase2 = std::make_shared<KeyGuideUI>();
	std::shared_ptr<KdTexture>spTex = std::make_shared<KdTexture>();
	spTex->Load(kInventoryTypeConsumableTexPath);
	spUIBase2->SetTex(spTex);
	spUIBase2->Set2DPos({ 580, 300 });
	spUIBase2->SetDrawKey('B');
	spUIBase2->SetDrawKeyPos(DrawKeyPos_Bot);
	spUIBase2->SetDrawFlg(true);
	m_spUIManager->AddUIObj(spUIBase2);

	//階層移動のときの「◯階層」表示
	m_spFloorTitleUI = std::make_shared<FloorTitleUI>();
	m_spFloorTitleUI->Init();
	m_spUIManager->AddUIObj(m_spFloorTitleUI);

	std::shared_ptr<FloorNumUI> spFloorNumUI = std::make_shared<FloorNumUI>();
	spFloorNumUI->Init();
	spFloorNumUI->SetGameScene(spSelf);
	m_spUIManager->AddUIObj(spFloorNumUI);

	//ロックオン中の敵の頭の上に出す照準
	std::shared_ptr<LockOnUI> spLockOnUI = std::make_shared<LockOnUI>();
	spLockOnUI->Init();
	spLockOnUI->SetPlayer(m_spPlayer);
	spLockOnUI->SetCamera(m_spCamera);
	m_spUIManager->AddUIObj(spLockOnUI);

	/////////////////////////////////////////
	//プレイヤーにセット
	/////////////////////////////////////////
	m_spPlayer->SetCamera(m_spCamera);
	m_spPlayer->SetGameScene(spSelf);
	m_spPlayer->SetWeapon(m_spWeapon);
	m_spPlayer->AddUIList(m_spUIManager);
	m_spPlayer->SetEffectManager(spEffect);
	m_spPlayer->SetHitDamage(spHitDamage);
	m_spPlayer->SetAccessoryManager(spAccessoryManager);
	m_spPlayer->GetPlayerBuffManager()->SetPlayer(m_spPlayer);

	/////////////////////////////////////////
	//敵にセット
	/////////////////////////////////////////
	m_spEnemyManager->SetPlayer(m_spPlayer);
	m_spEnemyManager->SetMapManager(m_spMapManager);
	m_spEnemyManager->SetCamera(m_spCamera);
	m_spEnemyManager->AddUIList(m_spUIManager);
	m_spEnemyManager->SetGameScene(spSelf);
	m_spEnemyManager->SetHitDamage(spHitDamage);
	m_spEnemyManager->SetEnemyManager(m_spEnemyManager);

	//ロックオンに敵リストとカメラを渡す(これがないと敵を探せない)
	m_spPlayer->WorkLockOn().SetEnemyManager(m_spEnemyManager);
	m_spPlayer->WorkLockOn().SetCamera(m_spCamera);

	/////////////////////////////////////////
	//カメラにセット
	/////////////////////////////////////////
	m_spCamera->SetTarget(m_spPlayer);

	/////////////////////////////////////////
	//マップにセット
	/////////////////////////////////////////
	m_spMapManager->SetCamera(m_spCamera);
	m_spMapManager->SetPlayer(m_spPlayer);
	m_spMapManager->SetEnemyManager(m_spEnemyManager);
	m_spMapManager->SetUIManager(m_spUIManager);
	m_spMapManager->SetMapObjManager(m_spMapObjManager);
	m_mapType = MapType::MapType_Dungeon;


	/////////////////////////////////////////
	//消費アイテム使用コントローラーにセット
	/////////////////////////////////////////	
	m_spConsumableUseController->SetPlayer(m_spPlayer);

	/////////////////////////////////////////
	//ワープゲートマネージャーにセット
	/////////////////////////////////////////	
	m_spWarpGateManager->SetPlayer(m_spPlayer);
	m_spWarpGateManager->SetGameScene(spSelf);

	/////////////////////////////////////////
	//マップオブジェクトにセット
	/////////////////////////////////////////
	m_spMapObjManager->SetGameScene(spSelf);


	/////////////////////////////////////////
	//武器にセット
	/////////////////////////////////////////	
	m_spWeapon->SetParentChara(m_spPlayer);


	if (m_spCamera)
	{
		KdEffekseerManager::GetInstance().SetCamera(m_spCamera->GetCamera());
	}


	//マップの成長率を設定
	m_mapLinearGrowthPerFloor = 5;
	m_mapLinearGrowthPerFloorX = 5 * KdRandom::GetFloat(kMapGrowthRandMin, kMapGrowthRandMax);
	m_mapLinearGrowthPerFloorY = 5 * KdRandom::GetFloat(kMapGrowthRandMin, kMapGrowthRandMax);


	//音

	if (!m_spGameBGM)
	{
		m_spGameBGM = KdAudioManager::Instance().Play("Asset/Sound/BGM/Game/GameBGM.wav", true);
		if (m_spGameBGM)
		{
			m_spGameBGM->SetVolume(VOLInfo::Instance().GetMSBGMVol());
			m_spGameBGM->Stop();
		}
	}

	if (!m_spBossBGM)
	{
		m_spBossBGM = KdAudioManager::Instance().Play("Asset/Sound/BGM/Game/BossBGM.wav", true);
		if (m_spBossBGM)
		{
			m_spBossBGM->SetVolume(VOLInfo::Instance().GetMSBGMVol());
			m_spBossBGM->Stop();
		}
	}


	//最初の階を作って、いきなり「1階層」の表示から始める
	//(準備画面の出発で暗転しているので、もう一度暗くする必要はない)
	GenerateMap();
	if (m_spFloorTitleUI)
	{
		m_spFloorTitleUI->Show(m_displayFloor, static_cast<int>(m_mapType));
	}
	m_floorChangeState = FloorChangeState::ShowFloor;




	//ImGUI用
	m_spWSEditor = std::make_shared<WeaponStrengtheningEditor>(m_weaponStrengtheningMSDateFilePath);
	m_spTCTableEditor = std::make_shared<TreasureChestTableEditor>();
	m_spComboStepEditor = std::make_shared<ComboStepEditor>();
	m_spCharaStatusEditor = std::make_shared<CharaStatusEditor>(m_playerStatusFilePath);
	m_spEnemyAttackPatternEditor = std::make_shared<EnemyAttackPatternEditor>();

	// コンボのプレビュー用モデルをシーンに置く（専用ウィンドウに描く。描いた後はゲームのカメラに戻す）
	m_spComboStepEditor->SetPreviewMainCamera(m_spCamera);
	m_objList.push_back(m_spComboStepEditor->GetPreviewObject());

	// エディターで保存したら、プレイヤーが使っているファイルならすぐ読み直す
	m_spComboStepEditor->SetOnSaved([this](const std::string& _path)
		{
			//敵のコンボファイルかもしれないので、敵の攻撃パターンも読み直す
			ReloadEnemyAttackPatterns();

			if (!m_spPlayer) { return; }

			const std::string saved = std::filesystem::path(_path).lexically_normal().generic_string();
			const std::string using_ = std::filesystem::path(m_spPlayer->GetComboFilePath()).lexically_normal().generic_string();
			if (saved == using_)
			{
				m_spPlayer->ReloadCombo();
			}
		});

	// エディターを一覧に登録する
	m_editors.clear();
	m_editors.push_back({ U8("武器強化"), false, [this](bool* _open) { m_spWSEditor->Draw(_open); } });
	m_editors.push_back({ U8("宝箱のドロップテーブル"), false, [this](bool* _open) { m_spTCTableEditor->Draw(_open); } });
	m_editors.push_back({ U8("キャラのコンボ"), false, [this](bool* _open) { m_spComboStepEditor->Draw(_open); } });
	m_editors.push_back({ U8("キャラの初期ステータス"), false, [this](bool* _open) { m_spCharaStatusEditor->Draw(_open); } });
	m_editors.push_back({ U8("敵の攻撃パターン"), false, [this](bool* _open) { m_spEnemyAttackPatternEditor->Draw(_open); } });
}

//=============================================
// 設定
//=============================================

//ゲーム結果の保存
void GameScene::SetGameResult()
{
	GameResult gameResult;
	gameResult.m_displayFloorInfo = m_displayFloorInfo;
	gameResult.m_carryIn = m_carryIn;
	gameResult.m_playDate = m_playDate;


	if (m_spPlayer)
	{
		gameResult.m_playerDead = m_spPlayer->GetIsDead();

		//今の所持金(所持品が無いときは -1 = 所持金は書き換えない)
		std::shared_ptr<PlayerInventory> spPlayerInventory = m_spPlayer->GetPlayerInventory();
		const long nowMoney = spPlayerInventory ? spPlayerInventory->GetMoney() : -1L;

		//手に入れたお金 = 今の所持金 - 出発したときの所持金
		if (spPlayerInventory)
		{
			gameResult.m_getMoney = std::max(0L, nowMoney - m_carryIn.m_money);
		}


		bool saveFlg = !gameResult.m_playerDead;

		//セーブデータに保存
		SaveInventoryData(saveFlg, m_spPlayer->GetConsumableInventoryList(), m_spPlayer->GetWeaponsStrengtheningInventoryList(), m_inventoryFilePath, nowMoney);
		if (m_spWeapon)
		{
			SaveWeaponStrengtheningData(saveFlg, m_weaponStrengtheningFilePath, m_spWeapon->GetWeaponsStrengtheningInfoList());
		}


		//ゲームResultに保存
		SaveInventoryData(true, m_spPlayer->GetConsumableInventoryList(), m_spPlayer->GetWeaponsStrengtheningInventoryList(), m_inventoryGameResultFilePath, nowMoney);
		if (m_spWeapon)
		{
			SaveWeaponStrengtheningData(true, m_weaponStrengtheningGameResultFilePath, m_spWeapon->GetWeaponsStrengtheningInfoList());
		}
		//プレイヤーのステータス状況を保存
		m_spPlayer->ClearAllBuffs();
		m_spPlayer->SaveCharaStatus(m_playerStatusGameResultFilePath);
		if (saveFlg)
		{
			//セーブデータに保存
			m_spPlayer->SaveCharaStatus(m_playerStatusFilePath);
			m_spPlayer->SaveCharaStatus(m_playerStatusFilePath);
		}
		else
		{
			//セーブデータに保存
			//プレイヤーのステータス状況をリセット
			m_spPlayer->LoadCharaStatus(m_spPlayer->GetCharaDefaultStatusFilePath());
			m_spPlayer->SaveCharaStatus(m_playerStatusFilePath);
		}

	}

	SceneManager::Instance().SetGameResult(gameResult);
}

//倒した敵の数を1増やす
void GameScene::AddEnemyKill()
{
	m_displayFloorInfo.m_enemyKillCount++;
}

//開けた宝箱の数を1増やす
void GameScene::AddTreasureChestsNum()
{
	m_displayFloorInfo.m_treasureChestsNum++;
}

//=============================================
// その他の処理
//=============================================

//マップ生成
void GameScene::GenerateMap()
{
	if (!m_spMapManager) { return; }
	if (!m_spPlayer) { return; }
	if (!m_spEnemyManager) { return; }
	if (!m_spMapObjManager) { return; }
	if (!m_spCamera) { return; }
	if (!m_spUIManager) { return; }

	//全effect停止
	KdEffekseerManager::GetInstance().StopAllEffect();

	int baseSize = 30;              // 1階のマップサイズ
	float growth = kMapGrowthRate;



	m_mapGenerateDisplayFloor = m_displayFloor;

	if (m_displayFloor > m_mapGenerateDisplayFloorMax)
	{
		m_mapGenerateDisplayFloor = m_mapGenerateDisplayFloorMax;
	}

	m_displayFloor++;
	m_displayFloorInfo.m_displayFloor = m_displayFloor;

	int mapSizeX = static_cast<int>((baseSize + m_mapGenerateDisplayFloor * m_mapLinearGrowthPerFloorX) * std::pow(growth, m_mapGenerateDisplayFloor));
	int mapSizeY = static_cast<int>((baseSize + m_mapGenerateDisplayFloor * m_mapLinearGrowthPerFloorY) * std::pow(growth, m_mapGenerateDisplayFloor));

	int baseRoomCount = 3;
	int roomCount = baseRoomCount + m_mapGenerateDisplayFloor * 2;

	//何番目のエリアか(ボス階までを1エリアとする)
	//m_displayFloor は直前で ++ 済みなので 1 始まり
	const int area = (m_displayFloor - 1) / m_bossInterval;

	if (area < MapType::Maptype_Siz)
	{
		m_mapType = static_cast<MapType>(area);
	}
	else
	{
		if ((m_displayFloor - 1) % m_bossInterval == 0)
		{
			m_mapType = static_cast<MapType>(KdRandom::GetInt(0, static_cast<int>(MapType::Maptype_Siz) - 1));
		}
	}

	m_spEnemyManager->EnemyListReset();
	m_spMapObjManager->ResetMapObj();

	//工場マップだけ環境音を流す
	if (m_mapType == MapType::MapType_Factory)
	{
		if (!m_spFactoryAmbientSE)
		{
			m_spFactoryAmbientSE = KdAudioManager::Instance().Play("Asset/Sound/SE/Ambient/Factory.wav", true);
		}
		else if (!m_spFactoryAmbientSE->IsPlaying())
		{
			m_spFactoryAmbientSE->Play(true);
		}
		if (m_spFactoryAmbientSE)
		{
			m_spFactoryAmbientSE->SetVolume(VOLInfo::Instance().GetMSSEVol() * kFactoryAmbientVolRate);
		}
	}
	else if (m_spFactoryAmbientSE)
	{
		m_spFactoryAmbientSE->Stop();
	}

	//火山帯マップだけ環境音を流す
	if (m_mapType == MapType::MapType_Volcano)
	{
		if (!m_spVolcanoAmbientSE)
		{
			m_spVolcanoAmbientSE = KdAudioManager::Instance().Play("Asset/Sound/SE/Ambient/Volcano.wav", true);
		}
		else if (!m_spVolcanoAmbientSE->IsPlaying())
		{
			m_spVolcanoAmbientSE->Play(true);
		}
		if (m_spVolcanoAmbientSE)
		{
			m_spVolcanoAmbientSE->SetVolume(VOLInfo::Instance().GetMSSEVol() * kVolcanoAmbientVolRate);
		}
	}
	else if (m_spVolcanoAmbientSE)
	{
		m_spVolcanoAmbientSE->Stop();
	}

	//霊廟マップだけ環境音を流す
	if (m_mapType == MapType::MapType_Mausoleum)
	{
		if (!m_spMausoleumAmbientSE)
		{
			m_spMausoleumAmbientSE = KdAudioManager::Instance().Play("Asset/Sound/SE/Ambient/Mausoleum.wav", true);
		}
		else if (!m_spMausoleumAmbientSE->IsPlaying())
		{
			m_spMausoleumAmbientSE->Play(true);
		}
		if (m_spMausoleumAmbientSE)
		{
			m_spMausoleumAmbientSE->SetVolume(VOLInfo::Instance().GetMSSEVol() * kMausoleumAmbientVolRate);
		}
	}
	else if (m_spMausoleumAmbientSE)
	{
		m_spMausoleumAmbientSE->Stop();
	}

	if (m_displayFloor % m_bossInterval != 0)
	{
		if (m_spBossBGM)
		{
			m_spBossBGM->Stop();
		}

		if (m_spGameBGM && !m_spGameBGM->IsPlaying())
		{
			m_spGameBGM->SetVolume(VOLInfo::Instance().GetMSBGMVol() * kGameBGMVolRate);
			m_spGameBGM->Play(true);
		}

		m_spMapManager->GenerateMap({ (float)mapSizeX,(float)mapSizeY }, roomCount, m_mapType, m_mapGenerateDisplayFloor); 

		SceneManager::Instance().SetFogEnable(true);
		SceneManager::Instance().SetDefaultAmbient();
	}
	else
	{
		//ボス戦用マップ生成
		mapSizeX = 7;
		mapSizeY = 7;
		m_spMapManager->GenerateBossMap({ (float)mapSizeX,(float)mapSizeY }, m_mapType);
		m_spUIManager->SetMinimapRevealAll(true);

		if (m_spBossBGM)
		{
			m_spBossBGM->SetVolume(VOLInfo::Instance().GetMSBGMVol() * kBossBGMVolRate);
			m_spBossBGM->Play(true);
		}

		//ボスの登場の音(工場はロボット、それ以外は巨人の雄たけび)
		SEPlayer::Play2D(m_mapType == MapType::MapType_Factory
			? "Asset/Sound/SE/Enemy/Boss/Appear_Metal.wav"
			: "Asset/Sound/SE/Enemy/Boss/Appear_Flesh.wav", kBossAppearSEVol);

		if (m_spGameBGM)
		{
			m_spGameBGM->Stop();
		}

		SceneManager::Instance().SetFogEnable(false);
		SceneManager::Instance().SetAmbient(kBossAmbient);
	}


	//デバッグ：ミニマップ全開放中なら新しい階も最初から全部見せる
	if (m_debugMinimapRevealAllFlg)
	{
		m_spUIManager->SetMinimapRevealAll(true);
	}

	Math::Vector3 playerSpawn = m_spMapManager->GetPlayerSpawnPos();
	m_spPlayer->SetPos(playerSpawn);


	m_spMapObjManager->ObjSetCamera(m_spCamera);


	//更新チャンク決め
	m_spMapManager->SetPlayerChunk(m_spPlayer->GetPos());

	if (m_spMapObjManager)
	{
		m_spMapObjManager->SetMapObjUpdateList(m_spMapManager);
	}


	if (m_spEnemyManager)
	{
		m_spEnemyManager->SetEnemyUpdateList(m_spMapManager);
	}

	m_spEnemyManager->SetVisionFlg(true);
}

//ワープゲート(次の階・脱出)を置く
// _setNextGatePos ... 次の階へのゲートの位置
// _setEscapeGatePos ... 脱出のゲートの位置
void GameScene::WarpGateInit(Math::Vector3 _setNextGatePos, Math::Vector3 _setEscapeGatePos)
{
	if (!m_spWarpGateManager) { return; }

	m_spWarpGateManager->WarpGateInit(_setNextGatePos, _setEscapeGatePos);
}

//リザルトシーンに移行
void GameScene::ChangeResultScene()
{
	SetGameResult();
	FadeDraw::Instance().SetFadeType(FadeIn, 3);	//リザルトは暗いところから明るくなる
	SceneManager::Instance().SetNextScene(SceneManager::SceneType::Result);
}

//プレイヤーが倒されたときの処理
void GameScene::PlayerDefeat()
{
	m_playerDefeatFlg = true;

	FadeDraw::Instance().SetFadeType(FadeOut, 3);	//倒れたら暗転してからリザルトへ
}

//次の階へ進む演出を始める(次の階へのゲートから呼ぶ)
void GameScene::RequestNextFloor()
{
	if (m_floorChangeState != FloorChangeState::None) { return; }
	FadeDraw::Instance().SetFadeType(FadeOut, kFloorFadeTime);	//画面 → 黒
	m_floorChangeState = FloorChangeState::FadeToBlack;
}

//今ポーズメニューを開いていいか(階の切り替え中などは開かない)
//戻り値 ... 開いていいならtrue
bool GameScene::CanOpenPause()
{
	if (!BaseScene::CanOpenPause()) { return false; }	//共通の判定
	if (IsFloorChanging()) { return false; }			//階層移動中
	if (m_spPlayer && m_spPlayer->GetIsDead()) { return false; }	//倒れたあと
	return true;
}

//ポーズメニューを開いたときに呼ばれる(プレイヤーの音とチャージを止める)
void GameScene::OnPauseOpen()
{
	//足音・心音・武器のチャージ音を止めて、チャージも解除する(インベントリを開いたときと同じ)
	if (m_spPlayer)
	{
		m_spPlayer->StopSound();
	}
}

//BGMの音量を今の設定に合わせる(ポーズ中も呼ばれる)
void GameScene::ApplyBGMVolume()
{
	//倍率は鳴らし始めたときと同じ(通常 0.4・ボス 0.1)
	if (m_spGameBGM && m_spGameBGM->IsPlaying())
	{
		m_spGameBGM->SetVolume(VOLInfo::Instance().GetMSBGMVol() * kGameBGMVolRate);
	}
	if (m_spBossBGM && m_spBossBGM->IsPlaying())
	{
		m_spBossBGM->SetVolume(VOLInfo::Instance().GetMSBGMVol() * kBossBGMVolRate);
	}
	if (m_spFactoryAmbientSE && m_spFactoryAmbientSE->IsPlaying())
	{
		m_spFactoryAmbientSE->SetVolume(VOLInfo::Instance().GetMSSEVol() * kFactoryAmbientVolRate);
	}
	if (m_spVolcanoAmbientSE && m_spVolcanoAmbientSE->IsPlaying())
	{
		m_spVolcanoAmbientSE->SetVolume(VOLInfo::Instance().GetMSSEVol() * kVolcanoAmbientVolRate);
	}
	if (m_spMausoleumAmbientSE && m_spMausoleumAmbientSE->IsPlaying())
	{
		m_spMausoleumAmbientSE->SetVolume(VOLInfo::Instance().GetMSSEVol() * kMausoleumAmbientVolRate);
	}

	//鳴り続けている効果音(たいまつ・宝箱・ワープゲート・心音)
	if (m_spMapObjManager) { m_spMapObjManager->ApplySoundVolume(); }
	if (m_spWarpGateManager) { m_spWarpGateManager->ApplySoundVolume(); }
	if (m_spPlayer) { m_spPlayer->ApplySoundVolume(); }
}

//シーンのイベント(毎フレーム)
void GameScene::Event()
{
	//BGM の音量を毎フレーム設定に合わせる(ゲーム中に音量を変えてもすぐ反映される)
	ApplyBGMVolume();

	if (m_playerDefeatFlg)
	{
		if (!FadeDraw::Instance().GetFadeFlg())
		{
			ChangeResultScene();
		}

		return;
	}

	//階層移動(暗転 → 階層表示 → 明るく)
	UpdateFloorChange();

	////////////////////////////////////////////

	//////////////////////////////////////////

	///////////////////////////////////////////////////
	//更新チャンク更新
	///////////////////////////////////////////////////
	if (!m_spMapManager) { return; }
	if (!m_spPlayer) { return; }
	//更新チャンク決め
	m_spMapManager->SetPlayerChunk(m_spPlayer->GetPos());

	// プレイヤーのチャンクが移動した時だけ、更新リストを再構築する
	if (m_spMapManager->GetIsChunkChanged())
	{
		if (m_spMapObjManager)
		{
			m_spMapObjManager->SetMapObjUpdateList(m_spMapManager);
		}
		if (m_spEnemyManager)
		{
			m_spEnemyManager->SetEnemyUpdateList(m_spMapManager);
		}


		if (m_spCamera)
		{
			m_spCamera->ClearCameraOcclusionObject();
			for (auto& spMap : m_spMapManager->GetUpdateChunks())
			{
				m_spCamera->ResolveCameraOcclusionObject(spMap);
			}

			if (m_spMapObjManager)
			{
				for (auto& spMapObj : m_spMapObjManager->GetMapUpdateObj())
				{
					m_spCamera->ResolveCameraOcclusionObject(spMapObj);
				}
			}
		}
	}

	//チャンク比較の計測中は、いま更新・描画している数を記録しておく(結果の表に出す)
	if (FrameProfiler::Instance().IsMeasuring())
	{
		FrameProfiler::Instance().SetObjectCounts(
			m_spMapManager->GetUpdateChunkCount(),
			m_spMapManager->GetDrawChunkCount(),
			m_spEnemyManager ? static_cast<int>(m_spEnemyManager->GetEnemyUpdateList().size()) : 0);
	}

	//あたり判定セット
	//プレイヤーのあたり判定リストを毎フレーム更新
	m_spMapManager->MapHit(m_spPlayer);

	//プレイヤーとマップオブジェクトのあたり判定
	if (m_spMapObjManager)
	{
		m_spMapObjManager->MapObjHit(m_spPlayer);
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

	///////////////////////////////////////////////////
	if (!m_spWeapon) { return; }
	m_spWeapon->ClearAttackHitCharacterList();
	m_spWeapon->ClearObjList();
	std::vector<std::shared_ptr<MapBase>> mapList = m_spMapManager->GetUpdateChunks();
	for (std::shared_ptr<MapBase> spMap : mapList)
	{
		m_spWeapon->AddObjList(spMap);
	}


	//武器とのあたり判定
	auto& enemies = m_spEnemyManager->GetEnemyUpdateList();
	for (auto& spEnemyA : enemies)
	{
		// 武器とのあたり判定
		if (m_spWeapon)
		{
			m_spWeapon->AddAttackHitCharacterList(spEnemyA);
		}
	}


	//KdDebugGUI::Instance().ClearLog();
	//KdDebugGUI::Instance().AddLog("kaisuu: %d\n", m_displayFloor);



	float dt = DeltaTime::Instance().GetRealDeltaTime();

	m_displayFloorInfo.m_playTimeSc += dt;
}

//敵の攻撃パターンを読み直す(エディターで保存したときに呼ぶ)
void GameScene::ReloadEnemyAttackPatterns()
{
	if (!m_spEnemyManager) { return; }

	//パターンを使っていない敵は何もしない(EnemyBase::ReloadAttackPatterns)
	for (const std::shared_ptr<EnemyBase>& spEnemy : m_spEnemyManager->GetEnemyList())
	{
		if (spEnemy)
		{
			spEnemy->ReloadAttackPatterns();
		}
	}
}

//Event から毎フレーム
void GameScene::UpdateFloorChange()
{
	switch (m_floorChangeState)
	{
	case FloorChangeState::None:
		//移動していない
		break;

	case FloorChangeState::FadeToBlack:
		//真っ黒になりきったら(FadeDraw が止まったら)
		if (!FadeDraw::Instance().GetFadeFlg())
		{
			GenerateMap();
			if (m_spFloorTitleUI)
			{
				m_spFloorTitleUI->Show(m_displayFloor, static_cast<int>(m_mapType));
			}
			m_floorChangeState = FloorChangeState::ShowFloor;
		}
		break;

	case FloorChangeState::ShowFloor:
		//階層表示の時間が終わったら
		if (!m_spFloorTitleUI || m_spFloorTitleUI->IsFinished())
		{
			if (m_spFloorTitleUI) { m_spFloorTitleUI->Hide(); }

			//黒 → 明るく(同じフレームで始めるので隙間ができない)
			FadeDraw::Instance().SetFadeType(FadeIn, kFloorFadeTime);
			m_floorChangeState = FloorChangeState::FadeFromBlack;
		}
		break;

	case FloorChangeState::FadeFromBlack:
		//明るくなりきったら終わり
		if (!FadeDraw::Instance().GetFadeFlg())
		{
			m_floorChangeState = FloorChangeState::None;
		}
		break;
	}
}

//デバッグ用のImGui(プレイヤー・階層・敵などを直接いじる)
void GameScene::DebugImGUI()
{
	if (!ImGui::TreeNode(U8("デバック"))) { return; }

	//生きているか(倒れたあとは回復などを効かせない)
	const bool playerAlive = m_spPlayer && !m_spPlayer->GetIsDead();

	//階やシーンを動かしていいか(階の切り替え中・倒れたあとは動かさない)
	const bool canMove = playerAlive && !IsFloorChanging() && !m_playerDefeatFlg;

	//---- プレイヤー ----

	if (ImGui::Button(U8("Player死亡")) && playerAlive)
	{
		m_spPlayer->DebugKill();
	}

	if (ImGui::Button(U8("全アイテム1個入手")) && m_spPlayer)
	{
		std::shared_ptr<PlayerInventory> spInventory = m_spPlayer->GetPlayerInventory();
		if (spInventory)
		{
			//消費アイテム
			for (int id = 0; id < ConsumableTypeMax; id++)
			{
				spInventory->AddConsumableInventory(id);
			}

			//武器強化素材(一覧はID順に並んでいるので、番号 = 並び順)
			const int materialNum = static_cast<int>(spInventory->GetWeaponsStrengtheningInventoryList().size());
			for (int id = 0; id < materialNum; id++)
			{
				spInventory->AddWeaponsStrengtheningInventory(id);
			}
		}
	}

	if (ImGui::Button(U8("脱出(生存)")) && canMove)
	{
		//脱出ゲートに乗ったときと同じ(生きているので持ち物はセーブされる)
		ChangeResultScene();
	}

	if (ImGui::Checkbox(U8("無敵"), &m_debugGodModeFlg) && m_spPlayer)
	{
		m_spPlayer->SetGodModeFlg(m_debugGodModeFlg);
	}

	if (ImGui::Button(U8("HP・スタミナ全回復")) && playerAlive)
	{
		m_spPlayer->HPHeal(m_spPlayer->GetMaxHP());
		m_spPlayer->StaminaHeal(m_spPlayer->GetStaminaMax());
	}

	if (ImGui::Button(U8("お金+10000G")) && m_spPlayer && m_spPlayer->GetPlayerInventory())
	{
		m_spPlayer->GetPlayerInventory()->AddMoney(10000);
	}

	//---- 階層・マップ ----

	static int targetFloor = 10;
	ImGui::InputInt(U8("階層"), &targetFloor);
	targetFloor = std::max(1, targetFloor);
	if (ImGui::Button(U8("指定階層へ移動")) && canMove)
	{
		//GenerateMap の中で m_displayFloor が1増えるので、1つ手前にしておく
		m_displayFloor = targetFloor - 1;
		RequestNextFloor();
	}

	if (ImGui::Button(U8("マップ再生成")) && canMove)
	{
		//同じ階をもう一度作る(GenerateMap の中で1増えるので1つ戻しておく)
		m_displayFloor = std::max(0, m_displayFloor - 1);
		RequestNextFloor();
	}

	if (ImGui::Checkbox(U8("ミニマップ全開放"), &m_debugMinimapRevealAllFlg) && m_debugMinimapRevealAllFlg && m_spUIManager)
	{
		//今の階をすぐ全部見せる(次の階からは GenerateMap で見せる)
		m_spUIManager->SetMinimapRevealAll(true);
	}

	//---- 敵 ----

	if (ImGui::Button(U8("敵を全滅")) && m_spEnemyManager)
	{
		//倒したときに一覧が変わってもいいように、コピーしてから回す
		const std::list<std::shared_ptr<EnemyBase>> enemyList = m_spEnemyManager->GetEnemyList();
		for (const std::shared_ptr<EnemyBase>& spEnemy : enemyList)
		{
			if (!spEnemy || spEnemy->GetIsDead()) { continue; }

			//防御無視(1.0)で最大HPより大きいダメージを与える
			//(普通に倒したときと同じ処理を通すので、撃破数・経験値・ボスのゲートもそのまま動く)
			const float damage = static_cast<float>(spEnemy->GetMaxHP()) * kKillDamageRate + 1.0f;
			spEnemy->OnAttackHit(damage, 0.0f, Math::Vector3::Zero, 0.0f, false, 1.0f);
		}
	}

	//---- 表示 ----

	//当たり判定(m_pDebugWire)の表示。「デバッグ表示」のチェックと同じフラグ
	ImGui::Checkbox(U8("当たり判定表示"), DebugInfo::Instance().WorkDrawDebugWireFlg());

	ImGui::TreePop();
}

//チャンクで絞る／全部更新するを切り替えて、FPS・処理時間を比べるImGui
//※ImGuiを開いている間はゲームが止まるので、計測はImGuiを閉じてから行う
void GameScene::ChunkProfileImGUI()
{
	if (!ImGui::TreeNode(U8("チャンク比較(計測)"))) { return; }

	FrameProfiler& profiler = FrameProfiler::Instance();

	//---- 切り替え ----

	bool useChunk = m_spMapManager ? m_spMapManager->GetUseChunkLimit() : true;
	if (ImGui::Checkbox(U8("チャンクで更新範囲を絞る"), &useChunk) && m_spMapManager)
	{
		m_spMapManager->SetUseChunkLimit(useChunk);
		profiler.CancelMeasure();
	}
	ImGui::TextDisabled(U8("OFFにすると、マップ全体を毎フレーム更新・描画・当たり判定する"));

	if (ImGui::Checkbox(U8("FPSの上限を外す(計測用)"), &m_profileUnlockFpsFlg))
	{
		if (m_profileUnlockFpsFlg)
		{
			m_profileDefaultMaxFps = Application::Instance().GetMaxFPS();
			Application::Instance().SetMaxFPS(1000);
		}
		else
		{
			Application::Instance().SetMaxFPS(m_profileDefaultMaxFps);
		}
	}

	//---- いま処理している数 ----

	ImGui::Separator();
	if (m_spMapManager)
	{
		ImGui::Text(U8("更新中のマップ部品 : %d / %d"), m_spMapManager->GetUpdateChunkCount(), m_spMapManager->GetMapObjCount());
		ImGui::Text(U8("描画中のマップ部品 : %d"), m_spMapManager->GetDrawChunkCount());
	}
	if (m_spEnemyManager)
	{
		ImGui::Text(U8("更新中の敵 : %d / %d"),
			static_cast<int>(m_spEnemyManager->GetEnemyUpdateList().size()),
			static_cast<int>(m_spEnemyManager->GetEnemyList().size()));
	}
	ImGui::TextDisabled(U8("※切り替えた直後は、ImGuiを閉じて1フレーム動くと数が変わる"));

	//---- 計測 ----

	ImGui::Separator();
	ImGui::SliderFloat(U8("計測する秒数"), &m_profileSec, 1.0f, kProfileSecMax, "%.0f");

	if (profiler.IsMeasuring())
	{
		ImGui::Text(U8("計測中… 残り %.1f 秒"), profiler.GetRemainSec());
		if (ImGui::Button(U8("計測をやめる"))) { profiler.CancelMeasure(); }
	}
	else if (ImGui::Button(U8("計測開始(ImGuiを閉じて計測する)")))
	{
		//0:チャンクあり 1:チャンクなし の枠に結果を入れる
		profiler.StartMeasure(useChunk ? 0 : 1, m_profileSec);

		//ゲームを動かすためにImGuiを閉じる(終わったらEnterでもう一度開いて結果を見る)
		DebugInfo::Instance().SetSceneManagerImGUIFlg(false);
		MouseInfo::Instance().SetMouseFreeFlg(false);
	}
	ImGui::TextDisabled(U8("計測中はタイトルバーに残り秒数が出る。同じ場所に立って計ると比べやすい"));

	//---- 結果 ----

	ImGui::Separator();
	const FrameProfiler::Result& on = profiler.GetResult(0);
	const FrameProfiler::Result& off = profiler.GetResult(1);

	//結果1つ分の値を文字にする(まだ計っていなければ「-」)
	auto cell = [](const FrameProfiler::Result& _r, float _value, const char* _fmt)
		{
			if (!_r.m_valid) { ImGui::Text("-"); }
			else { ImGui::Text(_fmt, _value); }
			ImGui::NextColumn();
		};

	//1行分を出す
	auto row = [&](const char* _label, float _on, float _off, const char* _fmt)
		{
			ImGui::Text("%s", _label);
			ImGui::NextColumn();
			cell(on, _on, _fmt);
			cell(off, _off, _fmt);
		};

	ImGui::Columns(3, "chunkProfileTable", true);
	ImGui::Text(U8("項目")); ImGui::NextColumn();
	ImGui::Text(U8("チャンクあり")); ImGui::NextColumn();
	ImGui::Text(U8("チャンクなし")); ImGui::NextColumn();
	ImGui::Separator();
	row(U8("平均FPS"), on.m_avgFps, off.m_avgFps, "%.1f");
	row(U8("更新(ms)"), on.m_avgUpdateMs, off.m_avgUpdateMs, "%.3f");
	row(U8("描画(ms)"), on.m_avgDrawMs, off.m_avgDrawMs, "%.3f");
	row(U8("更新+描画(ms)"), on.m_avgTotalMs, off.m_avgTotalMs, "%.3f");
	row(U8("最大 更新+描画(ms)"), on.m_maxTotalMs, off.m_maxTotalMs, "%.3f");
	row(U8("更新中のマップ部品"), static_cast<float>(on.m_updateMapNum), static_cast<float>(off.m_updateMapNum), "%.0f");
	row(U8("描画中のマップ部品"), static_cast<float>(on.m_drawMapNum), static_cast<float>(off.m_drawMapNum), "%.0f");
	row(U8("更新中の敵"), static_cast<float>(on.m_updateEnemyNum), static_cast<float>(off.m_updateEnemyNum), "%.0f");
	row(U8("計測フレーム数"), static_cast<float>(on.m_frames), static_cast<float>(off.m_frames), "%.0f");
	ImGui::Columns(1);

	//両方そろったら、どれだけ軽くなったかを出す
	if (on.m_valid && off.m_valid && off.m_avgTotalMs > 0.0f)
	{
		ImGui::Separator();
		ImGui::Text(U8("更新+描画の時間 : チャンクありは なしの %.0f%%"), on.m_avgTotalMs / off.m_avgTotalMs * kPercentRate);
		if (off.m_avgUpdateMs > 0.0f)
		{
			ImGui::Text(U8("更新の時間 : チャンクありは なしの %.0f%%"), on.m_avgUpdateMs / off.m_avgUpdateMs * kPercentRate);
		}
	}

	//ログウィンドウに出す(数字をコピーしたいとき用)
	if (ImGui::Button(U8("結果をログに出す")))
	{
		for (int i = 0; i < FrameProfiler::kSlotNum; i++)
		{
			const FrameProfiler::Result& r = profiler.GetResult(i);
			if (!r.m_valid) { continue; }
			KdDebugGUI::Instance().AddLog(
				"[%s] FPS %.1f / Update %.3fms / Draw %.3fms / Total %.3fms (max %.3fms) / map %d (draw %d) / enemy %d / %d frames\n",
				i == 0 ? "chunk ON" : "chunk OFF",
				r.m_avgFps, r.m_avgUpdateMs, r.m_avgDrawMs, r.m_avgTotalMs, r.m_maxTotalMs,
				r.m_updateMapNum, r.m_drawMapNum, r.m_updateEnemyNum, r.m_frames);
		}
	}
	ImGui::SameLine();
	if (ImGui::Button(U8("結果を消す"))) { profiler.ClearResults(); }

	ImGui::TreePop();
}
