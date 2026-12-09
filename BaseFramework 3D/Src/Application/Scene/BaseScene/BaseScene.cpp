//---- 自分のヘッダー ----
#include "BaseScene.h"																//シーンの基底クラス

//---- シーン ----
#include"../SceneManager.h"															//シーンの管理

//---- 消費アイテム ----
#include"../../GameObject/Consumable/ConsumableType.h"										//消費アイテムの種類

//---- プレイヤー ----
#include"../../GameObject/Character/Player/PlayerInventory/PlayerInventory.h"		//プレイヤーの所持品

//---- 武器 ----
#include"../../GameObject/Weapon/WeaponBase.h"										//武器の基底クラス

//---- 便利機能 ----
#include"../../Info/FadeDraw/FadeDraw.h"											//画面フェードの描画
#include"../../GameObject/UI/PauseUI/PauseUI.h"		//ポーズメニュー
//=============================================
// 基本の処理
//=============================================

//全オブジェクトの更新前の処理
void BaseScene::PreUpdate()
{
	// Updateの前の更新処理
	// オブジェクトリストの整理 ・・・ 無効なオブジェクトを削除
	auto it = m_objList.begin();

	while (it != m_objList.end())
	{
		if ((*it)->IsExpired())	// IsExpired() ・・・ 無効ならtrue
		{
			// 無効なオブジェクトをリストから削除
			it = m_objList.erase(it);
		}
		else
		{
			++it;	// 次の要素へイテレータを進める
		}
	}

	// ↑の後には有効なオブジェクトだけのリストになっている

	//ポーズメニュー中は止める
	if (PauseUI::Instance().GetPauseMenuFlg()) { return; }

	for (auto& spObj : m_objList)
	{
		if (m_poseFlg && spObj->GetPauseStop()) { continue; }
		spObj->PreUpdate();
	}
}

//全オブジェクトの更新
void BaseScene::Update()
{
	// シーン毎のイベント処理
	if (!m_poseFlg)
	{
		Event();
	}

	if (!PauseUI::Instance().GetPauseMenuFlg())
	{
		// KdGameObjectを継承した全てのオブジェクトの更新 (ポリモーフィズム)
		for (auto& spObj : m_objList)
		{
			if (m_poseFlg)
			{
				if (!spObj->GetPauseStop())
				{
					spObj->Update();
				}
			}
			else
			{
				spObj->Update();
			}
		}
	}




	FadeDraw::Instance().Update();

	// 毎フレームの更新(ポーズ中は止める)
	if (!PauseUI::Instance().GetPauseMenuFlg() && !m_poseFlg)
	{
		KdEffekseerManager::GetInstance().Update();
	}
}


//全オブジェクトの更新後の処理
void BaseScene::PostUpdate()
{
	//ポーズメニュー中は止める
	if (PauseUI::Instance().GetPauseMenuFlg()) { return; }

	for (auto& spObj : m_objList)
	{
		//インベントリなどで止まっている間は、止まる設定のオブジェクトは飛ばす(Update と同じ)
		if (m_poseFlg && spObj->GetPauseStop()) { continue; }

		spObj->PostUpdate();
	}

}

//全オブジェクトの描画前の処理
void BaseScene::PreDraw()
{
	for (auto& spObj : m_objList)
	{
		spObj->PreDraw();
	}
}

//全オブジェクトの描画
void BaseScene::Draw()
{
	// ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== =====
	// 光を遮るオブジェクト(影を生み出す要因となるオブジェクト)をBeginとEndの間にまとめてDrawする


	/*KdShaderManager::Instance().m_StandardShader.BeginGenerateDepthMapFromLight();
	{
		for (auto& obj : m_objList)
		{
			obj->GenerateDepthMapFromLight();
		}
	}
	KdShaderManager::Instance().m_StandardShader.EndGenerateDepthMapFromLight();*/

	// ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== =====
	// スポットライト用のシャドウマップ生成
	if (KdShaderManager::Instance().WorkAmbientController().IsSpotLightShadowEnable())
	{
		KdShaderManager::Instance().m_StandardShader.BeginGenerateDepthMapFromSpotLight(KdShaderManager::Instance().WorkAmbientController().GetSpotLightVP());
		{
			for (auto& spObj : m_objList)
			{
				spObj->GenerateDepthMapFromLight();
			}
		}
		KdShaderManager::Instance().m_StandardShader.EndGenerateDepthMapFromSpotLight();
	}

	// ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== =====
	// 陰影のないオブジェクト(背景など)はBeginとEndの間にまとめてDrawする
	KdShaderManager::Instance().m_StandardShader.BeginUnLit();
	{
		for (auto& spObj : m_objList)
		{
			spObj->DrawUnLit();
		}
	}
	KdShaderManager::Instance().m_StandardShader.EndUnLit();

	// ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== =====
	// 陰影のあるオブジェクト(光源の影響を受けるオブジェクト)はBeginとEndの間にまとめてDrawする
	KdShaderManager::Instance().m_StandardShader.BeginLit();
	{
		for (auto& spObj : m_objList)
		{
			spObj->DrawLit();
		}
	}
	KdShaderManager::Instance().m_StandardShader.EndLit();

	// ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== =====
	// 陰影のないオブジェクト(エフェクトなど)はBeginとEndの間にまとめてDrawする
	KdShaderManager::Instance().m_StandardShader.BeginUnLit();
	{
		for (auto& spObj : m_objList)
		{
			spObj->DrawEffect();
		}


		// 描画処理
		KdEffekseerManager::GetInstance().Draw();
	}
	KdShaderManager::Instance().m_StandardShader.EndUnLit();

	// ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== =====
	// 光源オブジェクト(自ら光るオブジェクトやエフェクト)はBeginとEndの間にまとめてDrawする
	KdShaderManager::Instance().m_postProcessShader.BeginBright();
	{
		for (auto& spObj : m_objList)
		{
			spObj->DrawBright();
		}
	}
	KdShaderManager::Instance().m_postProcessShader.EndBright();
}

//全オブジェクトの2D描画
void BaseScene::DrawSprite()
{
	// ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== =====
	// 2Dの描画はこの間で行う
	KdShaderManager::Instance().m_spriteShader.Begin();
	{
		for (auto& spObj : m_objList)
		{
			spObj->DrawSprite();
		}
	}
	KdShaderManager::Instance().m_spriteShader.End();


	FadeDraw::Instance().DrawSprite();
}

//全オブジェクトのデバッグ描画
void BaseScene::DrawDebug()
{
	// ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== =====
	// デバッグ情報の描画はこの間で行う
	KdShaderManager::Instance().m_StandardShader.BeginUnLit();
	{
		for (auto& spObj : m_objList)
		{
			spObj->DrawDebug();
		}
	}
	KdShaderManager::Instance().m_StandardShader.EndUnLit();
}

//追加
//ImGUIをいじるならこの中で
void BaseScene::ImGUI()
{

}

//シーンの初期化
void BaseScene::Init()
{
	// 各シーンで必要な内容を実装(オーバーライド)する
}

//今ポーズメニューを開いていいか
//戻り値 ... 開いていいならtrue
bool BaseScene::CanOpenPause()
{
	//インベントリなどで止まっている間は開かない
	if (m_poseFlg) { return false; }

	//暗転・明転中は開かない
	if (FadeDraw::Instance().GetFadeFlg()) { return false; }

	return true;
}

//=============================================
// 取得
//=============================================

//武器の種類から、JSONのキーを返す
// _weaponType ... 武器の種類(PlayerWeaponInfo)
//戻り値 ... JSONのキー("dagger"など)
std::string BaseScene::GetWeaponKey(int _weaponType)
{
	switch (_weaponType)
	{
	case PlayerWeaponInfo_Dagger: return "dagger";
	case PlayerWeaponInfo_Sword:  return "sword";
	default:                      return "";
	}
}

//=============================================
// その他の処理
//=============================================

// 継承先シーンで必要ならオーバーライドする
void BaseScene::Event()
{
	// 各シーンで必要な内容を実装(オーバーライド)する
}

//Inventoryの情報
// _isSave ... セーブするか(true)・リセットするか(false)
// _money ... 所持金(PlayerInventoryの値)。-1のときは元のファイルの値を引き継ぐ
// _inventoryConsumableList ... 持っている消費アイテムのリスト
// _inventoryWeaponsList ... 持っている強化素材のリスト
// _filePath ... 保存するファイルのパス
void BaseScene::SaveInventoryData(bool _isSave, const std::vector<Inventory>& _inventoryConsumableList, const std::vector<Inventory>& _inventoryWeaponsList, std::string _filePath, long _money)
{
	nlohmann::json data;

	// アイテムが0個のときも、nullではなく [] として保存する
	data["potions"] = nlohmann::json::array();
	data["weaponStrengtheningMaterials"] = nlohmann::json::array();

	for (const Inventory& consumable : _inventoryConsumableList)
	{
		int num = 0;
		if (_isSave)
		{
			num = consumable.m_num;
		}

		data["potions"].push_back({
			{"id", consumable.m_ID},
			{"num", num},
			{"name", consumable.m_name},
			{"ItemBarFlg", consumable.m_itemBarFlg}
			});
	}

	for (const Inventory& weapon : _inventoryWeaponsList)
	{
		int num = 0;
		if (_isSave)
		{
			num = weapon.m_num;
		}

		data["weaponStrengtheningMaterials"].push_back({
			{"id", weapon.m_ID},
			{"num", num},
			{"name", weapon.m_name}
			});
	}

	// 所持金:力尽きたら(リセット)全部失う
	// 持ち帰れたら PlayerInventory の値。-1 のときは下で元のファイルから引き継ぐ
	data["money"] = (_isSave && _money >= 0) ? _money : 0;

	// 武器の所持情報はゲーム中に変わらないので、元のファイルから引き継ぐ
	// (ここで書き直すと、買った武器の情報が消えてしまうため)
	// 力尽きたら(リセット)、最初から持っているダガーだけを残して、買った武器は失う
	{
		std::ifstream oldFile(_filePath);
		if (oldFile)
		{
			nlohmann::json oldData = nlohmann::json::parse(oldFile, nullptr, false);
			if (!oldData.is_discarded() && oldData.contains("weapons"))
			{
				data["weapons"] = oldData["weapons"];

				if (!_isSave && data["weapons"].is_array())
				{
					for (auto& weapon : data["weapons"])
					{
						weapon["owned"] = (weapon.value("id", -1) == PlayerWeaponInfo_Dagger);
					}
				}
			}

			// 所持金:値が渡されなかった(-1)ときだけ、元のファイルから引き継ぐ
			if (_isSave && _money < 0 && !oldData.is_discarded() && oldData.contains("money"))
			{
				data["money"] = oldData["money"];
			}
		}
	}

	std::ofstream file(_filePath);
	if (!file) return; // 必要に応じてエラー処理を追加

	file << data.dump(4);

}

//ロード
// _filePath ... 読み込むファイルのパス
std::vector<std::vector<Inventory>> BaseScene::LoadInventoryData(std::string _filePath)
{
	std::ifstream file(_filePath);
	if (!file) return { {}, {} }; // 初回起動などでファイルがない場合は空のリストを返す


	nlohmann::json data = nlohmann::json::parse(file);

	std::vector<Inventory> consumable = ReadInventoryList(data, "potions");
	std::vector<Inventory> materials = ReadInventoryList(data, "weaponStrengtheningMaterials");

	return { consumable, materials };
}

//JSONから持ち物のリストを読み込む
// _data ... 読み込んだJSON
// _key ... 読むリストのキー("potions"など)
//戻り値 ... 持ち物のリスト
std::vector<Inventory> BaseScene::ReadInventoryList(const nlohmann::json& _data, const std::string& _key)
{
	std::vector<Inventory> list;

	if (!_data.contains(_key) || !_data[_key].is_array())
	{
		return list;
	}

	for (const nlohmann::json& itemData : _data[_key])
	{
		Inventory item;
		item.m_ID = GetJsonItemID(itemData, _key);	// 消費アイテムは名前で探す
		item.m_num = itemData.value("num", 0);
		item.m_name = itemData.value("name", std::string{});
		item.m_itemBarFlg = itemData.value("ItemBarFlg", true);

		// 消した消費アイテムなど、今の表に無いものは読み飛ばす
		if (item.m_ID < 0) { continue; }

		list.push_back(item);
	}

	return list;
}

//武器の所持情報(PlayerInventoryData.json の "weapons")
//戻り値・引数の[PlayerWeaponInfo] = その武器を持っているか
std::vector<bool> BaseScene::LoadOwnedWeapons()
{
	// ファイルや項目が無いときは、ダガー(最初の武器)だけ持っている状態にする
	std::vector<bool> owned(PlayerWeaponInfoSize, false);
	owned[PlayerWeaponInfo_Dagger] = true;

	std::ifstream file(m_inventoryFilePath);
	if (!file) { return owned; }

	nlohmann::json data = nlohmann::json::parse(file, nullptr, false);
	if (data.is_discarded() || !data.contains("weapons") || !data["weapons"].is_array()) { return owned; }

	for (const auto& weapon : data["weapons"])
	{
		int id = weapon.value("id", -1);
		if (id < 0 || id >= PlayerWeaponInfoSize) { continue; }

		owned[id] = weapon.value("owned", false);
	}

	return owned;
}

//武器の所持情報を保存する
// _owned ... [PlayerWeaponInfo] = その武器を持っているか
void BaseScene::SaveOwnedWeapons(const std::vector<bool>& _owned)
{
	// 消費アイテムなど他の項目は消さずに、"weapons" だけを書き換える
	nlohmann::json data = nlohmann::json::object();
	{
		std::ifstream file(m_inventoryFilePath);
		if (file)
		{
			data = nlohmann::json::parse(file, nullptr, false);
			if (data.is_discarded()) { data = nlohmann::json::object(); }
		}
	}

	const std::string weaponNames[PlayerWeaponInfoSize] = { "Dagger", "Sword" };	// PlayerWeaponInfoの順

	data["weapons"] = nlohmann::json::array();
	for (int id = 0; id < PlayerWeaponInfoSize; id++)
	{
		bool owned = (id < static_cast<int>(_owned.size())) ? static_cast<bool>(_owned[id]) : false;
		data["weapons"].push_back({
			{"id", id},
			{"name", weaponNames[id]},
			{"owned", owned}
			});
	}

	std::ofstream file(m_inventoryFilePath);
	if (!file) { return; }
	file << data.dump(4);
}

//所持金(PlayerInventoryData.json の "money")
//ダンジョンの中では PlayerInventory が持つ。これはプレイヤーがいないシーン(準備画面など)と、
//ゲーム開始時の読み込みで使う
//力尽きたとき(SaveInventoryData で _isSave が false)は 0 になる
long BaseScene::LoadMoney()
{
	std::ifstream file(m_inventoryFilePath);
	if (!file) { return 0; }

	nlohmann::json data = nlohmann::json::parse(file, nullptr, false);
	if (data.is_discarded()) { return 0; }

	return data.value("money", 0L);
}

//所持金を保存する
// _money ... 所持金
void BaseScene::SaveMoney(long _money)
{
	// 消費アイテムなど他の項目は消さずに、"money" だけを書き換える
	nlohmann::json data = nlohmann::json::object();
	{
		std::ifstream file(m_inventoryFilePath);
		if (file)
		{
			data = nlohmann::json::parse(file, nullptr, false);
			if (data.is_discarded()) { data = nlohmann::json::object(); }
		}
	}

	data["money"] = std::max(0L, _money);	// マイナスにはしない

	std::ofstream file(m_inventoryFilePath);
	if (!file) { return; }
	file << data.dump(4);
}

//武器の強化情報の保存
// _isSave ... セーブするか(true)・リセットするか(false)
// _filePath ... 保存するファイルのパス
// _weaponStrengtheningList ... 武器の強化情報のリスト
void BaseScene::SaveWeaponStrengtheningData(bool _isSave, std::string _filePath, std::vector<WeaponsStrengtheningInfo> _weaponStrengtheningList)
{
	// 他の武器のデータを残すために1度開く（ファイルがなくても続行する）
	nlohmann::json oldData = nlohmann::json::object();
	{
		std::ifstream oldFile(_filePath);
		if (oldFile)
		{
			oldData = nlohmann::json::parse(oldFile, nullptr, false);
			if (!oldData.is_object())
			{
				oldData = nlohmann::json::object();
			}
		}
	}

	nlohmann::json data = nlohmann::json::object();
	const int currentWeapon = SceneManager::Instance().GetPlayerWeaponInfo();

	// 武器ごとのループ
	for (int weapon = 0; weapon < PlayerWeaponInfo::PlayerWeaponInfoSize; ++weapon)
	{
		const std::string key = GetWeaponKey(static_cast<PlayerWeaponInfo>(weapon));

		std::vector<WeaponsStrengtheningInfo> infoList;

		if (_isSave)
		{
			if (weapon == currentWeapon)
			{
				infoList = _weaponStrengtheningList;
			}
			else
			{
				infoList = ReadWeaponStrengtheningList(oldData, key);
			}
		}

		// falseのときや保存データがないときは、初期値で全項目を作る
		infoList.resize(WeaponsStrengtheningSize);

		// 強化項目ごとのループ
		nlohmann::json weaponData = nlohmann::json::object();
		for (int i = 0; i < WeaponsStrengtheningSize; ++i)
		{
			WeaponsStrengtheningInfo item = infoList[i];

			if (i == WeaponsStrengthening_Body)
			{
				item.m_lv = 1;
			}

			weaponData[kStrengtheningKeys[i]] = {
				{"Lv", item.m_lv},
				{"nextLvNum", item.m_nextLvNum},
				{"strengtheningItemNum", item.m_strengtheningItemNum},
				{"strengtheningFlg", item.m_strengtheningFlg}
			};
		}

		data[key] = weaponData;
	}

	// ファイルに書き込む
	std::ofstream file(_filePath);
	if (!file) return; // 必要に応じてエラー処理を追加

	file << data.dump(4);
}

//ロード
// _filePath ... 読み込むファイルのパス
std::vector<WeaponsStrengtheningInfo> BaseScene::LoadWeaponStrengtheningData(std::string _filePath)
{
	std::ifstream file(_filePath);
	if (!file) return {}; // 初回起動などでファイルがない場合は何もしない
	nlohmann::json data = nlohmann::json::parse(file);

	std::string key = GetWeaponKey(SceneManager::Instance().GetPlayerWeaponInfo());

	return ReadWeaponStrengtheningList(data, key);

}

//JSONから武器の強化情報のリストを読み込む
// _data ... 読み込んだJSON
// _key ... 読む武器のキー("dagger"など)
//戻り値 ... 武器の強化情報のリスト
std::vector<WeaponsStrengtheningInfo> BaseScene::ReadWeaponStrengtheningList(const nlohmann::json& _data, const std::string& _key)
{
	std::vector<WeaponsStrengtheningInfo> list;

	if (!_data.contains(_key) || !_data[_key].is_object())
	{
		return list;
	}

	const nlohmann::json& weaponData = _data[_key];

	for (int i = 0; i < WeaponsStrengtheningSize; ++i)
	{
		WeaponsStrengtheningInfo item;
		item.m_myNodeID = i; // MyNodeID がないデータは種類の番号にしておく

		// 保存データがない項目は初期値のまま追加し、番号がずれないようにする
		if (weaponData.contains(kStrengtheningKeys[i]) && weaponData[kStrengtheningKeys[i]].is_object())
		{
			const nlohmann::json& itemData = weaponData[kStrengtheningKeys[i]];

			item.m_myNodeID = itemData.value("MyNodeID", item.m_myNodeID);
			item.m_lv = itemData.value("Lv", item.m_lv);
			item.m_nextLvNum = itemData.value("nextLvNum", item.m_nextLvNum);
			item.m_strengtheningItemNum = itemData.value("strengtheningItemNum", item.m_strengtheningItemNum);
			item.m_strengtheningFlg = itemData.value("strengtheningFlg", item.m_strengtheningFlg);
			item.m_lvMax = itemData.value("LvMax", item.m_lvMax);
			item.m_strengtheningItemID = itemData.value("strengtheningItem_ID", item.m_strengtheningItemID);
			item.m_initialNextLvNum = itemData.value("InitialNextLvNum", item.m_initialNextLvNum);
			item.m_growthRate = itemData.value("GrowthRate", item.m_growthRate);
			item.m_preconditionNodeID = itemData.value("PreconditionNodeID", item.m_preconditionNodeID);
		}

		list.push_back(item);
	}

	return list;
}

//マスタ（MsWeaponsStrengtheningInfo.json）を土台に、セーブの進行状況を重ねて返す
// _saveFilePath ... セーブデータのファイルのパス
std::vector<WeaponsStrengtheningInfo> BaseScene::LoadMergedWeaponStrengtheningData(const std::string& _saveFilePath)
{
	const std::vector<WeaponsStrengtheningInfo> save = LoadWeaponStrengtheningData(_saveFilePath);   // セーブデータ
	std::vector<WeaponsStrengtheningInfo> now = LoadWeaponStrengtheningData(m_weaponStrengtheningMSDateFilePath); // マスタを土台にする

	for (size_t i = 0; i < now.size(); ++i)
	{
		WeaponsStrengtheningInfo& n = now[i];

		// セーブにある分だけ進行状況を上書き（マスタで項目が増えてもOK）
		if (i < save.size())
		{
			n.m_lv = save[i].m_lv;
			n.m_strengtheningItemNum = save[i].m_strengtheningItemNum;
			n.m_strengtheningFlg = save[i].m_strengtheningFlg;
		}

		// レベルが最大を超えないようにする
		if (n.m_lv > n.m_lvMax) { n.m_lv = n.m_lvMax; }

		// 次のレベルに必要な数はマスタの式で計算し直す
		n.m_nextLvNum = static_cast<int>(std::ceil(n.m_initialNextLvNum * std::pow(n.m_growthRate, n.m_lv)));
	}

	return now;
}

// 今回の結果を記録に反映して保存(最新を上書き・ベスト3を更新)
// _result ... 今回のプレイの結果
void BaseScene::SaveGameRecord(const GameResult& _result)
{
	// 1階にも入っていない結果(プレイしていない)は保存しない
	if (_result.m_displayFloorInfo.m_displayFloor <= 0) { return; }

	GameRecord record = LoadGameRecord();

	// 最新を上書き
	record.m_latest = _result;
	record.m_hasLatest = true;

	// ベスト3に入れて並べ替え、4位以下を切る
	record.m_best.push_back(_result);
	std::stable_sort(record.m_best.begin(), record.m_best.end(),
		[&](const GameResult& _a, const GameResult& _b) { return IsBetterResult(_a, _b); });
	if (record.m_best.size() > 3) { record.m_best.resize(3); }

	// 書き出し
	nlohmann::json data;
	data["Latest"] = GameResultToJson(record.m_latest);
	data["Best"] = nlohmann::json::array();
	for (const auto& r : record.m_best)
	{
		data["Best"].push_back(GameResultToJson(r));
	}

	std::ofstream ofs(m_gameRecordFilePath);
	ofs << data.dump(4);
}

// 記録を読み込む
GameRecord BaseScene::LoadGameRecord()
{
	GameRecord record;

	std::ifstream ifs(m_gameRecordFilePath);
	if (!ifs.is_open())
	{
		KdDebugGUI::Instance().AddLog(U8("[Error] GameRecordファイルが見つかりません : %s\n"), m_gameRecordFilePath.c_str());
		return record;
	}

	nlohmann::json data = nlohmann::json::parse(ifs, nullptr, false);
	if (data.is_discarded())
	{
		KdDebugGUI::Instance().AddLog(U8("[Error] GameRecordファイルの読み込みに失敗しました : %s\n"), m_gameRecordFilePath.c_str());
		return record;
	}

	if (data.contains("Latest") && data["Latest"].is_object())
	{
		record.m_latest = JsonToGameResult(data["Latest"]);
		record.m_hasLatest = true;
	}

	if (data.contains("Best") && data["Best"].is_array())
	{
		for (const auto& item : data["Best"])
		{
			record.m_best.push_back(JsonToGameResult(item));
		}
	}

	return record;
}

//ショップの再入荷
//在庫が0の商品だけ、ShopMasterData.json の startStock まで戻して保存する
//ダンジョンから帰ってきたとき(ResultScene::Init)に呼ぶ
void BaseScene::RestockShop()
{
	//---------- 2つのJSONを読む ----------
	auto readJson = [](const std::string& _path) -> nlohmann::json
		{
			std::ifstream file(_path);
			if (!file) { return nlohmann::json::object(); }
			nlohmann::json data = nlohmann::json::parse(file, nullptr, false);
			if (data.is_discarded()) { return nlohmann::json::object(); }
			return data;
		};

	const nlohmann::json master = readJson(m_shopMasterFilePath);	// 値段・最初の在庫数
	nlohmann::json       stock = readJson(m_shopStockFilePath);	// 今の在庫

	//---------- 配列1つ分を再入荷する ----------
	// _key ... "potions" / "materials" / "weapons"
	auto restock = [&](const char* _key)
		{
			if (!master.contains(_key) || !stock.contains(_key)) { return; }

			for (auto& item : stock[_key])
			{
				// 在庫が残っている商品はそのまま
				if (item.value("stock", 0) > 0) { continue; }

				// マスターから、同じidの最初の在庫数を探す
				const int id = GetJsonItemID(item, _key);	// 消費アイテムは名前で探す
				if (id < 0) { continue; }
				for (const auto& masterItem : master[_key])
				{
					if (GetJsonItemID(masterItem, _key) == id)
					{
						item["stock"] = masterItem.value("startStock", 0);
						break;
					}
				}
			}
		};

	restock("potions");
	restock("materials");
	restock("weapons");

	//---------- 保存 ----------
	std::ofstream file(m_shopStockFilePath);
	if (!file) { return; }
	file << stock.dump(4);
}

//=============================================
// 取得
//=============================================

// _aが_bより上の順位か(到達階 → 脱出 → 時間の短さ)
bool BaseScene::IsBetterResult(const GameResult& _a, const GameResult& _b)
{
	const DisplayFloorInfo& a = _a.m_displayFloorInfo;
	const DisplayFloorInfo& b = _b.m_displayFloorInfo;

	// ① 到達階が深いほうが上
	if (a.m_displayFloor != b.m_displayFloor) { return a.m_displayFloor > b.m_displayFloor; }
	// ② 同じ階なら、脱出したほうが上
	if (_a.m_playerDead != _b.m_playerDead) { return !_a.m_playerDead; }
	// ③ それも同じなら、時間が短いほうが上
	return a.m_playTimeSc < b.m_playTimeSc;
}

//=============================================
// その他の処理
//=============================================

//ゲーム結果をJSONにする
// _result ... ゲーム結果
//戻り値 ... JSON
nlohmann::json BaseScene::GameResultToJson(const GameResult& _result)
{
	nlohmann::json data;

	// 結果
	data["PlayerDead"] = _result.m_playerDead;
	data["DisplayFloor"] = _result.m_displayFloorInfo.m_displayFloor;
	data["EnemyKillCount"] = _result.m_displayFloorInfo.m_enemyKillCount;
	data["TreasureChestsNum"] = _result.m_displayFloorInfo.m_treasureChestsNum;
	data["PlayTimeSc"] = _result.m_displayFloorInfo.m_playTimeSc;
	data["GetMoney"] = _result.m_getMoney;
	data["PlayDate"] = _result.m_playDate;

	// 出発したときの持ち込み
	nlohmann::json carryIn;
	carryIn["Weapon"] = static_cast<int>(_result.m_carryIn.m_weapon);
	carryIn["PotionNum"] = _result.m_carryIn.m_consumableNum;
	carryIn["Money"] = _result.m_carryIn.m_money;
	data["CarryIn"] = carryIn;

	return data;
}

//JSONからゲーム結果を作る
// _data ... 読み込んだJSON
//戻り値 ... ゲーム結果
GameResult BaseScene::JsonToGameResult(const nlohmann::json& _data)
{
	GameResult result;
	result.m_playerDead = _data.value("PlayerDead", false);

	// 前の形式("Floors"の配列)で保存されていたら、[0]の全体の情報を読む
	const nlohmann::json* src = &_data;
	if (_data.contains("Floors") && _data["Floors"].is_array() && !_data["Floors"].empty())
	{
		src = &_data["Floors"][0];
	}
	result.m_displayFloorInfo.m_displayFloor = src->value("DisplayFloor", 0);
	result.m_displayFloorInfo.m_enemyKillCount = src->value("EnemyKillCount", 0);
	result.m_displayFloorInfo.m_treasureChestsNum = src->value("TreasureChestsNum", 0);
	result.m_displayFloorInfo.m_playTimeSc = src->value("PlayTimeSc", 0.0f);

	// 追加した項目(前の形式には無いので、無ければ初期値のまま)
	result.m_getMoney = _data.value("GetMoney", 0L);
	result.m_playDate = _data.value("PlayDate", 0LL);

	if (_data.contains("CarryIn") && _data["CarryIn"].is_object())
	{
		const nlohmann::json& carryIn = _data["CarryIn"];

		// 範囲外の値ならダガーにする
		int weapon = carryIn.value("Weapon", 0);
		if (weapon < 0 || weapon >= PlayerWeaponInfoSize) { weapon = PlayerWeaponInfo_Dagger; }
		result.m_carryIn.m_weapon = static_cast<PlayerWeaponInfo>(weapon);

		result.m_carryIn.m_consumableNum = carryIn.value("PotionNum", 0);
		result.m_carryIn.m_money = carryIn.value("Money", 0L);
	}

	return result;
}
