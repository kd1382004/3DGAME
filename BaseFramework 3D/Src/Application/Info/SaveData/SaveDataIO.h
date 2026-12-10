#pragma once
#include"../GameData/GameResult.h"		//ゲーム結果・プレイ記録の構造体
#include"../GameData/Inventory.h"		//持っているアイテム1種類分の情報
#include"../GameData/WeaponStrengtheningInfo.h"		//武器強化の項目の番号と情報

//セーブデータの読み込みと書き込み
class SaveDataIO
{
public:

	// 今回の結果を記録に反映して保存(最新を上書き・ベスト3を更新)
	// _result ... 今回のプレイの結果
	void SaveGameRecord(const GameResult& _result);

	// 記録を読み込む
	GameRecord LoadGameRecord();

	//---- シングルトン ----

	// シングルトンパターン
	static SaveDataIO& Instance()
	{
		static SaveDataIO instance;
		return instance;
	}

private:

	//---- 取得 ----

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


	//---- コンストラクタ・デストラクタ ----

	//コンストラクタ(シングルトンなので外からは作れない)
	SaveDataIO() {}
};
