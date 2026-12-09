//---- 自分のヘッダー ----
#include "UIMapManager.h"								//ミニマップの管理

//---- UI ----
#include"UIMap_Map/UIMap_Map.h"							//ミニマップの地形
#include"UIMap_Player/UIMap_Player.h"					//ミニマップのプレイヤーアイコン
#include"UIMap_Enemy/UIMap_Enemy.h"						//ミニマップの敵アイコン
#include"UIMap_TreasureChest/UIMap_TreasureChest.h"		//ミニマップの宝箱アイコン

//=============================================
// 基本の処理
//=============================================

//初期化
void UIMapManager::Init()
{
	m_basePos = { -600,260 };


	if (!m_spUIMap_Map)
	{
		m_spUIMap_Map = std::make_shared<UIMap_Map>();
		m_spUIMap_Map->Init();
		m_spUIMap_Map->SetBasePos(m_basePos);


		if (!m_spUIMap_Player)
		{
			m_spUIMap_Player = std::make_shared<UIMap_Player>();
			m_spUIMap_Player->Init();
			m_spUIMap_Player->SetBasePos(m_basePos);
			m_spUIMap_Player->SetMapTexSize(m_spUIMap_Map->GetMapTexSize());
		}

		if (!m_spUIMap_Enemy)
		{
			m_spUIMap_Enemy = std::make_shared<UIMap_EnemyManage>();
			m_spUIMap_Enemy->Init();
			m_spUIMap_Enemy->SetBasePos(m_basePos);
			m_spUIMap_Enemy->SetUIMap_Map(m_spUIMap_Map);
			m_spUIMap_Enemy->SetMapTexSize(m_spUIMap_Map->GetMapTexSize());
		}

	}

	m_layerPriority = 2;

}

//更新前の処理
void UIMapManager::PreUpdate()
{
	auto it = m_UIMap_TreasureChest.begin();

	while (it != m_UIMap_TreasureChest.end())
	{
		if ((*it)->IsExpired())	// IsExpired() ・・・ 無効ならtrue
		{
			// 無効なオブジェクトをリストから削除
			it = m_UIMap_TreasureChest.erase(it);
		}
		else
		{
			++it;	// 次の要素へイテレータを進める
		}
	}
}

//描画前の処理
void UIMapManager::PreDraw()
{
	if (m_spUIMap_Player)
	{
		m_spUIMap_Player->PreDraw();
	}

	if (m_spUIMap_Map)
	{
		m_spUIMap_Map->SetMiniMapPlayerPos(m_spUIMap_Player->GetPos());
		m_spUIMap_Map->PreDraw();
	}
}

//2Dの描画
void UIMapManager::DrawSprite()
{
	if (m_spUIMap_Map)
	{
		m_spUIMap_Map->DrawSprite();
	}

	for (auto spMapTreasureChest : m_UIMap_TreasureChest)
	{
		if (spMapTreasureChest)
		{
			spMapTreasureChest->DrawSprite();
		}
	}


	if (m_spUIMap_Enemy)
	{
		m_spUIMap_Enemy->DrawSprite();
	}

	if (m_spUIMap_Player)
	{
		m_spUIMap_Player->DrawSprite();
	}
}

//=============================================
// 設定
//=============================================

//マップの基準位置(ワールド)をセット(子のUIにも渡す)
// _base3DPos ... 基準位置(ワールド)
void UIMapManager::SetBase3DPos(Math::Vector3 _base3DPos)
{
	m_base3DPos = _base3DPos;

	if (m_spUIMap_Player)
	{
		m_spUIMap_Player->SetBase3DPos(m_base3DPos);
	}

	if (m_spUIMap_Map)
	{
		m_spUIMap_Map->SetBase3DPos(m_base3DPos);
	}

	if (m_spUIMap_Enemy)
	{
		m_spUIMap_Enemy->SetBase3DPos(m_base3DPos);
	}
}

//1タイルの大きさをセット(子のUIにも渡す)
// _size ... 1タイルの大きさ
void UIMapManager::SetTileSize(float _size)
{
	{ m_tileSize = _size; }

	if (m_spUIMap_Player)
	{
		m_spUIMap_Player->SetTileSize(m_tileSize);
	}

	if (m_spUIMap_Enemy)
	{
		m_spUIMap_Enemy->SetTileSize(m_tileSize);
	}
}

//宝箱のアイコンを追加
// _spTreasureChest ... 宝箱のアイコン
// _3DPos ... 宝箱の座標(ワールド)
void UIMapManager::AddUIMap_TreasureChest(std::shared_ptr<UIMap_TreasureChest> _spTreasureChest,Math::Vector3 _3DPos)
{
	_spTreasureChest->Init();
	_spTreasureChest->SetMapTexSize(m_spUIMap_Map->GetMapTexSize());
	_spTreasureChest->SetUIMap_Map(m_spUIMap_Map);
	_spTreasureChest->SetBase3DPos(m_base3DPos);
	_spTreasureChest->SetBasePos(m_basePos);
	_spTreasureChest->SetTileSize(m_tileSize);
	_spTreasureChest->SetPos(_3DPos, m_tileSize);
	m_UIMap_TreasureChest.push_back(_spTreasureChest);
}

//ミニマップを全部見えるようにするか
// _enable ... 全部見えるようにするか
void UIMapManager::SetMinimapRevealAll(bool _enable)
{
	if (m_spUIMap_Map)
	{
		m_spUIMap_Map->SetMinimapRevealAll(_enable);
	}
}
