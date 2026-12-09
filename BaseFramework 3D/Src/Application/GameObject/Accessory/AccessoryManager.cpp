//---- 自分のヘッダー ----
#include "AccessoryManager.h"		//アクセサリーの管理

//---- アクセサリー ----
#include"AccessoryBase.h"			//アクセサリーの基底クラス

//初期化
void AccessoryManager::Init()
{}

//更新前の処理
void AccessoryManager::PreUpdate()
{
	auto it = m_accessoryList.begin();

	while (it != m_accessoryList.end())
	{
		if ((*it)->IsExpired())	// IsExpired() ・・・ 無効ならtrue
		{
			// 無効なオブジェクトをリストから削除
			it = m_accessoryList.erase(it);
		}
		else
		{
			++it;	// 次の要素へイテレータを進める
		}
	}
}

//更新
void AccessoryManager::Update()
{
	for (auto spAccessory : m_accessoryList)
	{
		spAccessory->Update();
	}
}

//更新後の処理
void AccessoryManager::PostUpdate()
{
	for (auto spAccessory : m_accessoryList)
	{
		spAccessory->PostUpdate();
	}
}

//影の描画
void AccessoryManager::GenerateDepthMapFromLight()
{
	for (auto spAccessory : m_accessoryList)
	{
		spAccessory->GenerateDepthMapFromLight();
	}
}

//ライトありの描画
void AccessoryManager::DrawLit()
{
	for (auto spAccessory : m_accessoryList)
	{
		spAccessory->DrawLit();
	}
}

//光る部分の描画
void AccessoryManager::DrawBright()
{
	for (auto spAccessory : m_accessoryList)
	{
		spAccessory->DrawBright();
	}
}
