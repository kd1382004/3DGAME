//---- 自分のヘッダー ----
#include "SaveDataIO.h"		//セーブデータの読み込みと書き込み

//---- 便利機能 ----
#include"../AssetPath/AssetPath.h"		//Assetのファイルのパス
#include"../JsonUtil/JsonUtil.h"		//JSONの読み書き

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

	if(!JsonUtil::LoadJson(kPlayerInventoryDataPath, data))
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
