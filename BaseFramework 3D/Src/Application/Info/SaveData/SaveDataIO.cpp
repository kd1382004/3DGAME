//---- 自分のヘッダー ----
#include "SaveDataIO.h"		//セーブデータの読み込みと書き込み

//---- 消費アイテム ----
#include"../../GameObject/Consumable/ConsumableType.h"	//消費アイテムの種類

//---- 便利機能 ----
#include"../AssetPath/AssetPath.h"		//Assetのファイルのパス
#include"../JsonUtil/JsonUtil.h"		//JSONの読み書き
#include"../Constant/Constant.h"		//2つ以上のファイルで使う定数

//---- 標準ライブラリ ----
#include<cmath>		//数学関数(ceil / pow)

// 今回の結果を記録に反映して保存(最新を上書き・ベスト3を更新)
// _result ... 今回のプレイの結果
void SaveDataIO::SaveGameRecord(const GameResult& _result)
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

	JsonUtil::SaveJson(kGameRecordDataPath, data, 4);
}

// 記録を読み込む
GameRecord SaveDataIO::LoadGameRecord()
{
	GameRecord record;
	nlohmann::json data;

	if (!JsonUtil::LoadJson(kGameRecordDataPath, data))
	{
		KdDebugGUI::Instance().AddLog(U8("[Error] GameRecordファイルが見つからないか、読み込みに失敗しました : %s\n"), kGameRecordDataPath);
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

//所持金(PlayerInventoryData.json の "money")
//ダンジョンの中では PlayerInventory が持つ。これはプレイヤーがいないシーン(準備画面など)と、
//ゲーム開始時の読み込みで使う
//力尽きたとき(SaveInventoryData で _isSave が false)は 0 になる
long SaveDataIO::LoadMoney()
{
	nlohmann::json data;

	if (!JsonUtil::LoadJson(kPlayerInventoryDataPath, data))
	{
		return 0;
	}

	return data.value("money", 0L);
}


//所持金を保存する
// _money ... 所持金
void SaveDataIO::SaveMoney(long _money)
{
	// 消費アイテムなど他の項目は消さずに、"money" だけを書き換える
	nlohmann::json data = nlohmann::json::object();
	{
		if (!JsonUtil::LoadJson(kPlayerInventoryDataPath, data)) { data = nlohmann::json::object(); }
	}

	data["money"] = std::max(0L, _money);	// マイナスにはしない

	JsonUtil::SaveJson(kPlayerInventoryDataPath, data, 4);
}


//武器の所持情報(PlayerInventoryData.json の "weapons")
//戻り値・引数の[PlayerWeaponInfo] = その武器を持っているか
std::vector<bool> SaveDataIO::LoadOwnedWeapons()
{
	// ファイルや項目が無いときは、ダガー(最初の武器)だけ持っている状態にする
	std::vector<bool> owned(PlayerWeaponInfoSize, false);
	owned[PlayerWeaponInfo_Dagger] = true;

	nlohmann::json data;
	if (!JsonUtil::LoadJson(kPlayerInventoryDataPath, data))
	{
		return owned;
	}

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
void SaveDataIO::SaveOwnedWeapons(const std::vector<bool>& _owned)
{
	// 消費アイテムなど他の項目は消さずに、"weapons" だけを書き換える
	nlohmann::json data = nlohmann::json::object();
	{
		if (!JsonUtil::LoadJson(kPlayerInventoryDataPath, data)) { data = nlohmann::json::object(); }
	}

	const std::string weaponNames[PlayerWeaponInfoSize] = { "Dagger", "Sword" };	// PlayerWeaponInfoの順

	data["weapons"] = nlohmann::json::array();
	for (int id = 0; id < PlayerWeaponInfoSize; id++)
	{
		bool owned = (id < static_cast<int>(_owned.size())) ? static_cast<bool>(_owned[id]) : false;
		data["weapons"].push_back({
			{ "id", id },
			{ "name", weaponNames[id] },
			{ "owned", owned }
			});
	}

	JsonUtil::SaveJson(kPlayerInventoryDataPath, data, 4);
}


//Inventoryの情報
// _isSave ... セーブするか(true)・リセットするか(false)
// _money ... 所持金(PlayerInventoryの値)。-1のときは元のファイルの値を引き継ぐ
// _inventoryConsumableList ... 持っている消費アイテムのリスト
// _inventoryWeaponsList ... 持っている強化素材のリスト
// _filePath ... 保存するファイルのパス
void SaveDataIO::SaveInventoryData(bool _isSave, const std::vector<Inventory>& _inventoryConsumableList, const std::vector<Inventory>& _inventoryWeaponsList, std::string _filePath, long _money)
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
			{ "id", consumable.m_ID },
			{ "num", num },
			{ "name", consumable.m_name },
			{ "ItemBarFlg", consumable.m_itemBarFlg }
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
			{ "id", weapon.m_ID },
			{ "num", num },
			{ "name", weapon.m_name }
			});
	}

	// 所持金:力尽きたら(リセット)全部失う
	// 持ち帰れたら PlayerInventory の値。-1 のときは下で元のファイルから引き継ぐ
	data["money"] = (_isSave && _money >= 0) ? _money : 0;

	// 武器の所持情報はゲーム中に変わらないので、元のファイルから引き継ぐ
	// (ここで書き直すと、買った武器の情報が消えてしまうため)
	// 力尽きたら(リセット)、最初から持っているダガーだけを残して、買った武器は失う
	nlohmann::json oldData;
	if (JsonUtil::LoadJson(_filePath, oldData))
	{
		if (oldData.contains("weapons"))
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
		if (_isSave && _money < 0 && oldData.contains("money"))
		{
			data["money"] = oldData["money"];
		}
	}

	JsonUtil::SaveJson(_filePath, data, 4);
}

//ロード
// _filePath ... 読み込むファイルのパス
std::vector<std::vector<Inventory>> SaveDataIO::LoadInventoryData(std::string _filePath)
{
	std::ifstream file(_filePath);
	if (!file) return { {},{} }; // 初回起動などでファイルがない場合は空のリストを返す


	nlohmann::json data = nlohmann::json::parse(file);

	std::vector<Inventory> consumable = ReadInventoryList(data, "potions");
	std::vector<Inventory> materials = ReadInventoryList(data, "weaponStrengtheningMaterials");

	return { consumable, materials };
}

// _aが_bより上の順位か(到達階 → 脱出 → 時間の短さ)
bool SaveDataIO::IsBetterResult(const GameResult& _a, const GameResult& _b)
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

//ゲーム結果をJSONにする
// _result ... ゲーム結果
//戻り値 ... JSON
nlohmann::json SaveDataIO::GameResultToJson(const GameResult& _result)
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
GameResult SaveDataIO::JsonToGameResult(const nlohmann::json& _data)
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



//JSONから持ち物のリストを読み込む
// _data ... 読み込んだJSON
// _key ... 読むリストのキー("potions"など)
//戻り値 ... 持ち物のリスト
std::vector<Inventory> SaveDataIO::ReadInventoryList(const nlohmann::json& _data, const std::string& _key)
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

//武器の種類から、JSONのキーを返す
// _weaponType ... 武器の種類(PlayerWeaponInfo)
//戻り値 ... JSONのキー("dagger"など)
std::string SaveDataIO::GetWeaponKey(int _weaponType)
{
	switch (_weaponType)
	{
	case PlayerWeaponInfo_Dagger: return "dagger";
	case PlayerWeaponInfo_Sword:  return "sword";
	default:                      return "";
	}
}

//武器の強化情報の保存
// _isSave ... セーブするか(true)・リセットするか(false)
// _filePath ... 保存するファイルのパス
// _weaponStrengtheningList ... 武器の強化情報のリスト
// _currentWeapon ... 今の武器(この武器の分だけ _weaponStrengtheningList で書き換える)
void SaveDataIO::SaveWeaponStrengtheningData(bool _isSave, std::string _filePath, std::vector<WeaponsStrengtheningInfo> _weaponStrengtheningList, PlayerWeaponInfo _currentWeapon)
{
	// 他の武器のデータを残すために1度開く（ファイルがなくても続行する）
	nlohmann::json oldData;
	if (!JsonUtil::LoadJson(_filePath, oldData) || !oldData.is_object())
	{
		oldData = nlohmann::json::object();
	}

	nlohmann::json data = nlohmann::json::object();
	const int currentWeapon = _currentWeapon;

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
				{ "Lv", item.m_lv },
				{ "nextLvNum", item.m_nextLvNum },
				{ "strengtheningItemNum", item.m_strengtheningItemNum },
				{ "strengtheningFlg", item.m_strengtheningFlg }
			};
		}

		data[key] = weaponData;
	}

	// ファイルに書き込む
	JsonUtil::SaveJson(_filePath, data, 4);
}

//ロード
// _filePath ... 読み込むファイルのパス
// _weapon ... 読み込む武器
std::vector<WeaponsStrengtheningInfo> SaveDataIO::LoadWeaponStrengtheningData(std::string _filePath, PlayerWeaponInfo _weapon)
{
	std::ifstream file(_filePath);
	if (!file) return {}; // 初回起動などでファイルがない場合は何もしない
	nlohmann::json data = nlohmann::json::parse(file);

	std::string key = GetWeaponKey(_weapon);

	return ReadWeaponStrengtheningList(data, key);

}

//JSONから武器の強化情報のリストを読み込む
// _data ... 読み込んだJSON
// _key ... 読む武器のキー("dagger"など)
//戻り値 ... 武器の強化情報のリスト
std::vector<WeaponsStrengtheningInfo> SaveDataIO::ReadWeaponStrengtheningList(const nlohmann::json& _data, const std::string& _key)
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
// _weapon ... 読み込む武器
std::vector<WeaponsStrengtheningInfo> SaveDataIO::LoadMergedWeaponStrengtheningData(const std::string& _saveFilePath, PlayerWeaponInfo _weapon)
{
	const std::vector<WeaponsStrengtheningInfo> save = LoadWeaponStrengtheningData(_saveFilePath, _weapon);   // セーブデータ
	std::vector<WeaponsStrengtheningInfo> now = LoadWeaponStrengtheningData(kWeaponsStrengtheningMasterPath, _weapon); // マスタを土台にする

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

//ショップの再入荷
//在庫が0の商品だけ、ShopMasterData.json の startStock まで戻して保存する
//ダンジョンから帰ってきたとき(ResultScene::Init)に呼ぶ
void SaveDataIO::RestockShop()
{
	//---------- 2つのJSONを読む ----------
	auto readJson = [](const std::string& _path) -> nlohmann::json
		{
			nlohmann::json data;
			if (!JsonUtil::LoadJson(_path, data)) { return nlohmann::json::object(); }
			return data;
		};

	const nlohmann::json master = readJson(kShopMasterDataPath);	// 値段・最初の在庫数
	nlohmann::json       stock = readJson(kShopStockDataPath);	// 今の在庫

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
	JsonUtil::SaveJson(kShopStockDataPath, stock, 4);
}


//装備中の武器を保存する
// _playerWeaponInfo ... 装備中の武器
void SaveDataIO::SavePlayerWeapon(PlayerWeaponInfo _playerWeaponInfo)
{
	nlohmann::json data;
	data["equippedWeapon"] = static_cast<int>(_playerWeaponInfo);
	JsonUtil::SaveJson(kPlayerEquipDataPath, data, 4);
}


//装備中の武器を読み込む(ファイルが無い・範囲外ならダガー)
PlayerWeaponInfo SaveDataIO::LoadPlayerWeapon()
{
	nlohmann::json data;
	// 初回起動などでファイルが無いときはダガー
	if (!JsonUtil::LoadJson(kPlayerEquipDataPath, data)) { return PlayerWeaponInfo_Dagger; }

	int weapon = data.value("equippedWeapon", static_cast<int>(PlayerWeaponInfo_Dagger));

	// 範囲外の値ならダガーにする
	if (weapon < 0 || weapon >= PlayerWeaponInfoSize) { weapon = PlayerWeaponInfo_Dagger; }

	return static_cast<PlayerWeaponInfo>(weapon);
}

//フォグとアンビエントの設定を保存する
// _setting ... 保存する設定
void SaveDataIO::SaveFogAmbient(const FogAmbientSetting& _setting)
{
	nlohmann::json data;

	// Fog
	data["Fog"]["Color"] = { _setting.m_fogColor.x, _setting.m_fogColor.y, _setting.m_fogColor.z };
	data["Fog"]["Density"] = _setting.m_fogDensity;

	// Ambient
	data["Ambient"]["Color"] = { _setting.m_ambient.x, _setting.m_ambient.y, _setting.m_ambient.z, _setting.m_ambient.w };

	JsonUtil::SaveJson(kFogAmbientPath, data, 4);
}

//フォグとアンビエントの設定を読み込む
// _outSetting ... 読み込んだ設定を入れる先
//戻り値 ... 読み込めたらtrue(読めなかったときは _outSetting を変えない)
bool SaveDataIO::LoadFogAmbient(FogAmbientSetting& _outSetting)
{
	nlohmann::json data;
	if (!JsonUtil::LoadJson(kFogAmbientPath, data))
	{
		KdDebugGUI::Instance().AddLog(U8("[Error] FogAmbientファイルが見つからないか、読み込みに失敗しました : %s\n"), kFogAmbientPath);
		return false;
	}

	auto getFloat = [&](const nlohmann::json& _j, const char* _key, float _def = 0.0f)
		{
			if (_j.contains(_key) && _j[_key].is_number())
				return _j[_key].get<float>();
			return _def;
		};

	auto getArray = [&](const nlohmann::json& _j, const char* _key, int _count)
		{
			Math::Vector4 v = { 0,0,0,0 };
			if (_j.contains(_key) && _j[_key].is_array())
			{
				for (int i = 0; i < _count; i++)
				{
					if (_j[_key].size() > i && _j[_key][i].is_number())
					{
						switch (i)
						{
						case 0:
							v.x = _j[_key][i].get<float>();
							break;
						case 1:
							v.y = _j[_key][i].get<float>();
							break;
						case 2:
							v.z = _j[_key][i].get<float>();
							break;
						case 3:
							v.w = _j[_key][i].get<float>();
							break;
						default:
							break;
						}
					}

				}
			}
			return v;
		};

	// Fog
	{
		auto fog = data["Fog"];
		Math::Vector4 col = getArray(fog, "Color", 3);
		_outSetting.m_fogColor = { col.x, col.y, col.z };
		_outSetting.m_fogDensity = getFloat(fog, "Density", kDefaultFogDensity);
	}

	// Ambient
	{
		auto amb = data["Ambient"];
		Math::Vector4 col = getArray(amb, "Color", 4);
		_outSetting.m_ambient = col;
	}

	return true;
}
