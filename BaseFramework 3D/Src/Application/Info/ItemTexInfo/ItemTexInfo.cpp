//---- 自分のヘッダー ----
#include "ItemTexInfo.h"					//アイテムの名前・画像情報

//---- シーン ----
#include"../../Scene/SceneManager.h"		//シーンの管理

//---- 消費アイテム ----
#include"../../GameObject/Consumable/ConsumableType.h"						//消費アイテムの種類
#include"../../Info/AssetPath/AssetPath.h"		//Assetのファイルのパス

//---- 便利機能 ----
#include"../JsonUtil/JsonUtil.h"		//JSONの読み書き

//=============================================
// 取得
//=============================================

//消費アイテムのアイコンを返す
// _ID ... 消費アイテムの番号
//戻り値 ... アイコンの画像(無ければnullptr)
std::shared_ptr<KdTexture> ItemTexInfo::GetConsumableIcon(int _ID)
{
	for (auto& tex : m_consumableTexs)
	{
		if (tex.m_ID == _ID)
		{
			return tex.m_spIcon;
		}
	}

	return nullptr;
}

//消費アイテムの説明の画像を返す
// _ID ... 消費アイテムの番号
//戻り値 ... 説明の画像(無ければnullptr)
std::shared_ptr<KdTexture> ItemTexInfo::GetConsumableExplanation(int _ID)
{
	for (auto& tex : m_consumableTexs)
	{
		if (tex.m_ID == _ID)
		{
			return tex.m_spExplanation;
		}
	}

	return nullptr;
}

//消費アイテムの名前の画像を返す
// _ID ... 消費アイテムの番号
//戻り値 ... 名前の画像(無ければnullptr)
std::shared_ptr<KdTexture> ItemTexInfo::GetConsumableNameTex(int _ID)
{
	for (auto& tex : m_consumableTexs)
	{
		if (tex.m_ID == _ID)
		{
			return tex.m_spName;
		}
	}
	return nullptr;
}

//武器強化のアイコンを返す
// _ID ... 武器強化の番号
//戻り値 ... アイコンの画像(無ければnullptr)
std::shared_ptr<KdTexture> ItemTexInfo::GetWeaponsStrengtheningIcon(int _ID)
{
	for (auto& tex : m_weaponsStrengtheningTexs)
	{
		if (tex.m_ID == _ID)
		{
			return tex.m_spIcon;
		}
	}

	return nullptr;
}

//武器強化の説明の画像を返す
// _ID ... 武器強化の番号
//戻り値 ... 説明の画像(無ければnullptr)
std::shared_ptr<KdTexture> ItemTexInfo::GetWeaponsStrengtheningExplanation(int _ID)
{
	for (auto& tex : m_weaponsStrengtheningTexs)
	{
		if (tex.m_ID == _ID)
		{
			return tex.m_spExplanation;
		}
	}

	return nullptr;
}

//武器強化の名前の画像を返す
// _ID ... 武器強化の番号
//戻り値 ... 名前の画像(無ければnullptr)
std::shared_ptr<KdTexture> ItemTexInfo::GetWeaponsStrengtheningName(int _ID)
{
	for (auto& tex : m_weaponsStrengtheningTexs)
	{
		if (tex.m_ID == _ID)
		{
			return tex.m_spName;
		}
	}
	return nullptr;
}

//武器強化用アイテムのアイコンを返す
// _ID ... 武器強化用アイテムの番号
//戻り値 ... アイコンの画像(無ければnullptr)
std::shared_ptr<KdTexture> ItemTexInfo::GetWeaponsStrengtheningItemIcon(int _ID)
{
	for (auto& tex : m_weaponsStrengtheningItemTexs)
	{
		if (tex.m_ID == _ID)
		{
			return tex.m_spIcon;
		}
	}

	return nullptr;
}

// _ID ... 武器強化用アイテムの番号
std::shared_ptr<KdTexture> ItemTexInfo::GetWeaponsStrengtheningItemName(int _ID)
{
	for (auto& tex : m_weaponsStrengtheningItemTexs)
	{
		if (tex.m_ID == _ID)
		{
			return tex.m_spName;
		}
	}

	return nullptr;
}

// _ID ... 武器強化用アイテムの番号
std::shared_ptr<KdTexture> ItemTexInfo::GetWeaponsStrengtheningItemExplanation(int _ID)
{
	for (auto& tex : m_weaponsStrengtheningItemTexs)
	{
		if (tex.m_ID == _ID)
		{
			return tex.m_spExplanation;
		}
	}

	return nullptr;
}

//=============================================
// その他の処理
//=============================================

//jsonの一覧から画像を全部読み込む
void ItemTexInfo::Load()
{
	{
		// 消費アイテムの一覧は表(kConsumableDefs)から作る
		std::vector<Texs> inventoryList;
		for (int id = 0; id < ConsumableTypeMax; id++)
		{
			Texs inv;
			inv.m_ID = id;
			inv.m_name = GetConsumableName(id);
			inventoryList.push_back(inv);
		}

		m_consumableTexs = inventoryList;

		for (auto& tex : m_consumableTexs)
		{
			std::shared_ptr<KdTexture>spIcon = std::make_shared<KdTexture>();
			std::shared_ptr<KdTexture>spExplanation = std::make_shared<KdTexture>();
			std::shared_ptr<KdTexture>spName = std::make_shared<KdTexture>();

			std::string iconPath = m_consumablePath + tex.m_name + m_icon;
			std::string explanationPath = m_consumablePath + tex.m_name + m_explanation;
			std::string namePath = m_consumablePath + tex.m_name + m_name;

			spIcon->Load(iconPath);
			spExplanation->Load(explanationPath);
			spName->Load(namePath);

			tex.m_spIcon = spIcon;
			tex.m_spExplanation = spExplanation;
			tex.m_spName = spName;
		}
	}

	{
		std::vector<Texs> inventoryList;

		nlohmann::json jsonData;
		if (!JsonUtil::LoadJson(kWeaponsStrengtheningNamePath, jsonData))
		{
			KdDebugGUI::Instance().AddLog(U8("[Error] 武器強化の名前一覧が見つからないか、壊れています : %s\n"), kWeaponsStrengtheningNamePath);
		}

		for (auto& item : jsonData["inventory"])
		{
			Texs inv;
			inv.m_ID = item["id"].get<int>();
			inv.m_name = item["name"].get<std::string>();
			inventoryList.push_back(inv);
		}

		// ID順にソート
		std::sort(inventoryList.begin(), inventoryList.end(),
			[](const Texs& _a, const Texs& _b)
			{
				return _a.m_ID < _b.m_ID;
			});

		m_weaponsStrengtheningTexs = inventoryList;

		for (auto& tex : m_weaponsStrengtheningTexs)
		{
			std::shared_ptr<KdTexture>spIcon = std::make_shared<KdTexture>();
			std::shared_ptr<KdTexture>spExplanation = std::make_shared<KdTexture>();
			std::shared_ptr<KdTexture>spName = std::make_shared<KdTexture>();

			std::string iconPath;
			std::string explanationPath;
			std::string namePath;
			std::string playerWeapon;
			if (tex.m_ID >= 4)
			{
				switch (SceneManager::Instance().GetPlayerWeaponInfo())
				{
				case PlayerWeaponInfo::PlayerWeaponInfo_Dagger:
					playerWeapon = "/Dagger/";
					break;
				case PlayerWeaponInfo::PlayerWeaponInfo_Sword:
					playerWeapon = "/Sword/";
					break;

				default:
					break;
				}


				iconPath = m_weaponsStrengtheningPath + playerWeapon + tex.m_name + m_icon;
				explanationPath = m_weaponsStrengtheningPath + playerWeapon + tex.m_name + m_explanation;
				namePath = m_weaponsStrengtheningPath + playerWeapon + tex.m_name + m_name;
			}
			else
			{
				iconPath = m_weaponsStrengtheningPath + tex.m_name + m_icon;
				explanationPath = m_weaponsStrengtheningPath + tex.m_name + m_explanation;
				namePath = m_weaponsStrengtheningPath + tex.m_name + m_name;
			}




			spIcon->Load(iconPath);
			spExplanation->Load(explanationPath);
			spName->Load(namePath);

			tex.m_spIcon = spIcon;
			tex.m_spExplanation = spExplanation;
			tex.m_spName = spName;
		}
	}


	{
		std::vector<Texs> inventoryList;

		nlohmann::json jsonData;
		if (!JsonUtil::LoadJson(kWeaponsStrengtheningItemNamePath, jsonData))
		{
			KdDebugGUI::Instance().AddLog(U8("[Error] 武器強化素材の名前一覧が見つからないか、壊れています : %s\n"), kWeaponsStrengtheningItemNamePath);
		}

		for (auto& item : jsonData["inventory"])
		{
			Texs inv;
			inv.m_ID = item["id"].get<int>();
			inv.m_name = item["name"].get<std::string>();
			inventoryList.push_back(inv);
		}

		// ID順にソート
		std::sort(inventoryList.begin(), inventoryList.end(),
			[](const Texs& _a, const Texs& _b)
			{
				return _a.m_ID < _b.m_ID;
			});

		m_weaponsStrengtheningItemTexs = inventoryList;

		for (auto& tex : m_weaponsStrengtheningItemTexs)
		{
			std::shared_ptr<KdTexture>spIcon = std::make_shared<KdTexture>();
			std::shared_ptr<KdTexture>spExplanation = std::make_shared<KdTexture>();
			std::shared_ptr<KdTexture>spName = std::make_shared<KdTexture>();

			// アイコンの画像（Icon.png）
			std::string iconPath = m_weaponsStrengtheningItemPath + tex.m_name + m_icon;
			spIcon->Load(iconPath);

			// 説明の画像（SelectExplanationBase.png）
			std::string explanationPath = m_weaponsStrengtheningItemPath + tex.m_name + m_explanation;
			spExplanation->Load(explanationPath);

			// 名前の画像（SelectNameBase.png）
			std::string namePath = m_weaponsStrengtheningItemPath + tex.m_name + m_name;
			spName->Load(namePath);

			tex.m_spIcon = spIcon;
			tex.m_spExplanation = spExplanation;
			tex.m_spName = spName;
		}
	}
}
