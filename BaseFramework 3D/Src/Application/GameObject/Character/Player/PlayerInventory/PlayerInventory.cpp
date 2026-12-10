//---- 自分のヘッダー ----
#include "PlayerInventory.h"										//プレイヤーの所持品

//---- 消費アイテム ----
#include"../../../Consumable/ConsumableType.h"							//消費アイテムの種類

//---- UI ----
#include"../../../UI/ItemGetUIController/ItemGetUIController.h"		//アイテム入手の表示
#include"../../../../Info/AssetPath/AssetPath.h"		//Assetのファイルのパス
#include"../../../../Info/JsonUtil/JsonUtil.h"		//JSONの読み書き

//=============================================
// 基本の処理
//=============================================

//jsonからアイテムの一覧を読み込んで、所持数0で初期化
void PlayerInventory::Init()
{
	{
		// 消費アイテムの一覧は表(kConsumableDefs)から作る
		std::vector<Inventory> consumableInventoryList;
		for (int id = 0; id < ConsumableTypeMax; id++)
		{
			Inventory inv;
			inv.m_ID = id;
			inv.m_name = GetConsumableName(id);
			inv.m_num = 0;
			consumableInventoryList.push_back(inv);
		}

		m_consumableInventory = consumableInventoryList;

	}

	{
		std::vector<Inventory> weaponsStrengtheningInventoryList;

		nlohmann::json jsonData;
		if (!JsonUtil::LoadJson(kWeaponsStrengtheningItemNamePath, jsonData))
		{
			KdDebugGUI::Instance().AddLog(U8("[Error] 武器強化素材一覧が開けません : %s\n"), kWeaponsStrengtheningItemNamePath);
			return;
		}

		for (auto& item : jsonData["inventory"])
		{
			Inventory inv;
			inv.m_ID = item["id"].get<int>();
			inv.m_name = item["name"].get<std::string>();
			inv.m_num = 0;
			weaponsStrengtheningInventoryList.push_back(inv);
		}

		// ID順にソート
		std::sort(weaponsStrengtheningInventoryList.begin(), weaponsStrengtheningInventoryList.end(),
			[](const Inventory& _a, const Inventory& _b)
			{
				return _a.m_ID < _b.m_ID;
			});

		m_weaponsStrengtheningInventory = weaponsStrengtheningInventoryList;
	}
}

//=============================================
// 取得
//=============================================

//消費アイテムの数を取得
// _consumableType ... 数を知りたい消費アイテムの番号
int PlayerInventory::GetConsumableInventoryNum(int _consumableType)
{
	if (_consumableType<0 || _consumableType>m_consumableInventory.size() - 1) { return 0; }
	return m_consumableInventory[_consumableType].m_num;
}

//武器強化素材の数を取得
// _weaponsStrengtheningType ... 数を知りたい武器強化素材の番号
int PlayerInventory::GetWeaponsStrengtheningInventoryNum(int _weaponsStrengtheningType)
{
	if (_weaponsStrengtheningType < 0 || _weaponsStrengtheningType >= m_weaponsStrengtheningInventory.size()) { return 0; }
	return m_weaponsStrengtheningInventory[_weaponsStrengtheningType].m_num;
}

//=============================================
// 設定
//=============================================

//クイックスロットに設定されてるか
// _consumableType ... 消費アイテムの番号
bool PlayerInventory::GetQuickSlotFlg(int _consumableType)
{
	if (_consumableType<0 || _consumableType>m_consumableInventory.size() - 1) { return false; }
	return m_consumableInventory[_consumableType].m_itemBarFlg;
}

//クイックスロットがいっぱいかを返す
//戻り値 ... いっぱいならtrue
bool PlayerInventory::IsQuickSlotFull() const
{
	return (m_consumableItemBarInventory.size() >= kQuickSlotMax);
}

//消費アイテムがインベントリで増えたとき
// _consumableType ... 増やす消費アイテムの番号
void PlayerInventory::AddConsumableInventory(int _consumableType)
{
	if (_consumableType<0 || _consumableType>m_consumableInventory.size() - 1) { return; }
	m_consumableInventory[_consumableType].m_num++;

	//入手アクションを起こす
	std::shared_ptr<ItemGetUIController>spItemGetUIController = m_wpItemGetUIController.lock();
	if (!spItemGetUIController) { return; }

	GetItem item;
	item.m_getNum = 1;
	item.m_ID = _consumableType;
	spItemGetUIController->AddGetItemList(item, ItemType::Consumable);


	RefreshQuickSlot();
}

//クイックスロットに登録・解除
// _consumableType ... 登録・解除する番号
// _flg ... true(登録)・false(解除)
void PlayerInventory::AddQuickSlot(int _consumableType, bool _flg)
{
	if (_consumableType<0 || _consumableType>m_consumableInventory.size() - 1) { return; }

	//もしも登録なら上限チェック
	if (_flg == true && m_consumableItemBarInventory.size() >= kQuickSlotMax)
	{
		return;
	}

	m_consumableInventory[_consumableType].m_itemBarFlg = _flg;

	RefreshQuickSlot();
}

//クイックスロット登録を反転させる
// _consumableType ... 登録・解除する番号
void PlayerInventory::AddQuickSlot(int _consumableType)
{
	AddQuickSlot(_consumableType, !m_consumableInventory[_consumableType].m_itemBarFlg);
}

//武器強化素材がインベントリで増えたとき
// _weaponsStrengtheningType ... 増やす武器強化素材の番号
void PlayerInventory::AddWeaponsStrengtheningInventory(int _weaponsStrengtheningType)
{
	if (_weaponsStrengtheningType < 0 || _weaponsStrengtheningType >= m_weaponsStrengtheningInventory.size()) { return; }
	m_weaponsStrengtheningInventory[_weaponsStrengtheningType].m_num++;


	//入手アクションを起こす
	std::shared_ptr<ItemGetUIController>spItemGetUIController = m_wpItemGetUIController.lock();
	if (!spItemGetUIController) { return; }

	GetItem item;
	item.m_getNum = 1;
	item.m_ID = _weaponsStrengtheningType;
	spItemGetUIController->AddGetItemList(item, ItemType::WeaponsStrengthening);
}

//消費アイテムのインベントリリストを設定
// _consumable ... 設定する消費アイテムのリスト
void PlayerInventory::SetConsumableInventoryList(const std::vector<Inventory>& _consumable)
{
	for (auto consumable : _consumable)
	{
		if (consumable.m_ID < 0 || consumable.m_ID >= m_consumableInventory.size()) { continue; }
		m_consumableInventory[consumable.m_ID].m_num = consumable.m_num;
		m_consumableInventory[consumable.m_ID].m_itemBarFlg = consumable.m_itemBarFlg;
	}


	RefreshQuickSlot();
}

//武器強化素材のインベントリリストを設定
// _weapons ... 設定する武器強化素材のリスト
void PlayerInventory::SetWeaponsStrengtheningInventoryList(const std::vector<Inventory>& _weapons)
{
	for (auto weapons : _weapons)
	{
		if (weapons.m_ID < 0 || weapons.m_ID >= m_weaponsStrengtheningInventory.size()) { continue; }
		m_weaponsStrengtheningInventory[weapons.m_ID].m_num = weapons.m_num;
	}
}

//=============================================
// その他の処理
//=============================================

//消費アイテムが使われたとき
// _consumableType ... 使う消費アイテムの番号
void PlayerInventory::UseConsumableInventory(int _consumableType)
{
	if (_consumableType<0 || _consumableType>m_consumableInventory.size() - 1) { return; }
	m_consumableInventory[_consumableType].m_num--;

	RefreshQuickSlot();
}

//武器強化素材が使われたとき
// _weaponsStrengtheningType ... 使う武器強化素材の番号
// _num ... 使う数
void PlayerInventory::UseWeaponsStrengtheningInventory(int _weaponsStrengtheningType, int _num)
{
	if (_weaponsStrengtheningType < 0 || _weaponsStrengtheningType >= m_weaponsStrengtheningInventory.size()) { return; }
	m_weaponsStrengtheningInventory[_weaponsStrengtheningType].m_num -= _num;
}

//消費アイテムの数に変化があった時
void PlayerInventory::RefreshQuickSlot()
{
	m_consumableItemBarInventory.clear();

	for (const auto& list : m_consumableInventory)
	{
		if (list.m_itemBarFlg)
		{
			m_consumableItemBarInventory.push_back(list);
		}
	}
}
