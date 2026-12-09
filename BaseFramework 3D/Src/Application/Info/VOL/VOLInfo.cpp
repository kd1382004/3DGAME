//---- 自分のヘッダー ----
#include "VOLInfo.h"		//音量設定

//---- 便利機能 ----
#include"../JsonUtil/JsonUtil.h"		//JSONの読み書き

//=============================================
// 基本の処理
//=============================================

//初期化(音量をファイルから読み込む)
void VOLInfo::Init()
{
	nlohmann::json jsonData;
	if (!JsonUtil::LoadJson(m_path, jsonData) || !jsonData.is_object()) { return; }

	m_MSVol = jsonData.value("MSVol", 1.0f);
	m_SEVol = jsonData.value("SEVol", 1.0f);
	m_BGMVol = jsonData.value("BGMVol", 1.0f);
}

//=============================================
// その他の処理
//=============================================

//音量をファイルに保存する
void VOLInfo::Save()
{
	nlohmann::json jsonData;

	jsonData["MSVol"] = m_MSVol;
	jsonData["SEVol"] = m_SEVol;
	jsonData["BGMVol"] = m_BGMVol;

	JsonUtil::SaveJson(m_path, jsonData, 4);
}
