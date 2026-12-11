#pragma once
#include"../GameData/GameResult.h"		//ゲーム結果・プレイ記録の構造体
#include"../GameData/Inventory.h"		//持っているアイテム1種類分の情報
#include"../GameData/WeaponStrengtheningInfo.h"		//武器強化の項目の番号と情報
#include"../GameData/FogAmbientSetting.h"		//フォグとアンビエントの設定

//セーブデータの読み込みと書き込み
class SaveDataIO
{
public:

	// 今回の結果を記録に反映して保存(最新を上書き・ベスト3を更新)
	// _result ... 今回のプレイの結果
	void SaveGameRecord(const GameResult& _result);

	// 記録を読み込む
	GameRecord LoadGameRecord();

	//所持金(PlayerInventoryData.json の "money")
	//ダンジョンの中では PlayerInventory が持つ。これはプレイヤーがいないシーン(準備画面など)と、
	//ゲーム開始時の読み込みで使う
	//力尽きたとき(SaveInventoryData で _isSave が false)は 0 になる
	long LoadMoney();

	//所持金を保存する
	// _money ... 所持金
	void SaveMoney(long _money);

	//武器の所持情報(PlayerInventoryData.json の "weapons")
	//戻り値・引数の[PlayerWeaponInfo] = その武器を持っているか
	std::vector<bool> LoadOwnedWeapons();

	//武器の所持情報を保存する
	// _owned ... [PlayerWeaponInfo] = その武器を持っているか
	void SaveOwnedWeapons(const std::vector<bool>& _owned);

	//Inventoryの情報
	// _isSave ... セーブするか(true)・リセットするか(false)
	// _money ... 所持金(PlayerInventoryの値)。-1のときは元のファイルの値を引き継ぐ
	// _inventoryConsumableList ... 持っている消費アイテムのリスト
	// _inventoryWeaponsList ... 持っている強化素材のリスト
	// _filePath ... 保存するファイルのパス
	void SaveInventoryData(bool _isSave, const std::vector<Inventory>& _inventoryConsumableList, const std::vector<Inventory>& _inventoryWeaponsList, std::string _filePath, long _money = -1);

	//ロード
	// _filePath ... 読み込むファイルのパス
	std::vector<std::vector<Inventory>> LoadInventoryData(std::string _filePath);

	//武器の強化情報の保存
	// _isSave ... セーブするか(true)・リセットするか(false)
	// _filePath ... 保存するファイルのパス
	// _weaponStrengtheningList ... 武器の強化情報のリスト
	// _currentWeapon ... 今の武器(この武器の分だけ _weaponStrengtheningList で書き換える)
	void SaveWeaponStrengtheningData(bool _isSave, std::string _filePath, std::vector<WeaponsStrengtheningInfo> _weaponStrengtheningList, PlayerWeaponInfo _currentWeapon);

	//マスタ（MsWeaponsStrengtheningInfo.json）を土台に、セーブの進行状況を重ねて返す
	// _saveFilePath ... セーブデータのファイルのパス
	// _weapon ... 読み込む武器
	std::vector<WeaponsStrengtheningInfo> LoadMergedWeaponStrengtheningData(const std::string& _saveFilePath, PlayerWeaponInfo _weapon);

	//ショップの再入荷
	//在庫が0の商品だけ、ShopMasterData.json の startStock まで戻して保存する
	//ダンジョンから帰ってきたとき(ResultScene::Init)に呼ぶ
	void RestockShop();

	//装備中の武器を保存する
	// _playerWeaponInfo ... 装備中の武器
	void SavePlayerWeapon(PlayerWeaponInfo _playerWeaponInfo);

	//装備中の武器を読み込む(ファイルが無い・範囲外ならダガー)
	PlayerWeaponInfo LoadPlayerWeapon();

	//フォグとアンビエントの設定を保存する
	// _setting ... 保存する設定
	void SaveFogAmbient(const FogAmbientSetting& _setting);

	//フォグとアンビエントの設定を読み込む
	// _outSetting ... 読み込んだ設定を入れる先
	//戻り値 ... 読み込めたらtrue(読めなかったときは _outSetting を変えない)
	bool LoadFogAmbient(FogAmbientSetting& _outSetting);

	//---- シングルトン ----

	// シングルトンパターン
	static SaveDataIO& Instance()
	{
		static SaveDataIO instance;
		return instance;
	}

private:

	//---- 取得 ----

	//武器の種類から、JSONのキーを返す
	// _weaponType ... 武器の種類(PlayerWeaponInfo)
	//戻り値 ... JSONのキー("dagger"など)
	std::string GetWeaponKey(int _weaponType);

	// _aが_bより上の順位か(到達階 → 脱出 → 時間の短さ)
	bool IsBetterResult(const GameResult& _a, const GameResult& _b);

	//---- その他の処理 ----

	//ゲーム結果をJSONにする
	// _result ... ゲーム結果
	//戻り値 ... JSON
	nlohmann::json GameResultToJson(const GameResult& _result);

	//JSONからゲーム結果を作る
	// _data ... 読み込んだJSON
	//戻り値 ... ゲーム結果
	GameResult JsonToGameResult(const nlohmann::json& _data);



	//JSONから持ち物のリストを読み込む
	// _data ... 読み込んだJSON
	// _key ... 読むリストのキー("potions"など)
	//戻り値 ... 持ち物のリスト
	std::vector<Inventory> ReadInventoryList(const nlohmann::json& _data, const std::string& _key);

	//武器の強化情報のロード(今の武器の分)
	// _filePath ... 読み込むファイルのパス
	// _weapon ... 読み込む武器
	std::vector<WeaponsStrengtheningInfo> LoadWeaponStrengtheningData(std::string _filePath, PlayerWeaponInfo _weapon);

	//JSONから武器の強化情報のリストを読み込む
	// _data ... 読み込んだJSON
	// _key ... 読む武器のキー("dagger"など)
	//戻り値 ... 武器の強化情報のリスト
	std::vector<WeaponsStrengtheningInfo> ReadWeaponStrengtheningList(const nlohmann::json& _data, const std::string& _key);

	//---- コンストラクタ・デストラクタ ----

	//コンストラクタ(シングルトンなので外からは作れない)
	SaveDataIO() {}
};
