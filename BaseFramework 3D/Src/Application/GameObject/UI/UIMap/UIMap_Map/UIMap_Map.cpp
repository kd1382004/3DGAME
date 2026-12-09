//---- 自分のヘッダー ----
#include "UIMap_Map.h"											//ミニマップの地形

//---- マップ ----
#include"../../../Terrains/Map/MapGenerate/MapGenerate.h"		//ダンジョンのマップ生成

namespace
{
	//ミニマップのマスの透明度
	constexpr double kMapTileAlpha = 0.6;
}

//=============================================
// 基本の処理
//=============================================

//初期化
void UIMap_Map::Init()
{
	if (!m_spMapTex)
	{
		m_spMapTex = std::make_shared<KdTexture>();
		m_spMapTex->Load("Asset/Textures/GameUI/Map/Map.png");

		m_mapTexSize.x = m_spMapTex->GetWidth();
		m_mapTexSize.y = m_spMapTex->GetHeight();

		m_basePos = {};
	}


	if (!m_spMapStairsTex)
	{
		m_spMapStairsTex = std::make_shared<KdTexture>();
		m_spMapStairsTex->Load("Asset/Textures/GameUI/Map/Stairs.png");
	}


	m_rtPack.CreateRenderTarget(1280, 720); // 画面サイズに合わせる
}

//2Dの描画
void UIMap_Map::DrawSprite()
{

	if (!m_spMapTex) { return; }

	Math::Color col = { 1,1,1,kMapTileAlpha };
	KdShaderManager::Instance().m_spriteShader.DrawTex(m_rtPack.m_RTTexture, 0, 0, 1280, 720,nullptr, &col);

	if (!m_spMapStairsTex) { return; }
	if (!m_stairsMiniMapInfo.m_drawFlg) { return; }
	if (!m_isStairsMine) { return; }

	float drawX = m_basePos.x + m_stairsMiniMapInfo.m_pos.x * m_size;
	float drawY = m_basePos.y + m_stairsMiniMapInfo.m_pos.y * m_size;

	// 階段は目立つように画像そのままの大きさで描く（マスより大きい 11×11）
	KdShaderManager::Instance().m_spriteShader.DrawTex(m_spMapStairsTex, drawX, drawY, m_spMapStairsTex->GetWidth(), m_spMapStairsTex->GetHeight());
}

//描画前の処理
void UIMap_Map::PreDraw()
{
	DiscoverTile();
	if (m_isDirty) { BakeTiles(); m_isDirty = false; }
}

//=============================================
// 設定
//=============================================

//床のタイルを追加
// _3DPos ... 床の座標(ワールド)
// _worldTileSize ... 1タイルの大きさ
// _roomNum ... 部屋番号
void UIMap_Map::AddPosList(Math::Vector3 _3DPos, float _worldTileSize, int _roomNum)
{
	float tileX = _3DPos.x / _worldTileSize;
	float tileY = _3DPos.z / _worldTileSize;

	float px = tileX * m_mapTexSize.x + m_mapTexSize.x * 0.5f;
	float py = tileY * m_mapTexSize.y + m_mapTexSize.y * 0.5f;

	MiniMapInfo info;
	info.m_pos = { px, py };
	info.m_tileIndex = { tileX, tileY };
	info.m_drawFlg = false;
	info.m_roomNum = _roomNum;

	m_posList.push_back(info);

	m_tileMap[MakeKey((int)tileX, (int)tileY)] = &m_posList.back();

}

//階段のタイルを追加
// _3DPos ... 階段の座標(ワールド)
// _worldTileSize ... 1タイルの大きさ
// _roomNum ... 部屋番号
void UIMap_Map::AddStairsPos(Math::Vector3 _3DPos, float _worldTileSize, int _roomNum)
{
	float tileX = _3DPos.x / _worldTileSize;
	float tileY = _3DPos.z / _worldTileSize;

	float px = tileX * m_mapTexSize.x + m_mapTexSize.x * 0.5f;
	float py = tileY * m_mapTexSize.y + m_mapTexSize.y * 0.5f;

	MiniMapInfo info;
	info.m_pos = { px, py };
	info.m_tileIndex = { tileX, tileY };
	info.m_drawFlg = false;
	info.m_roomNum = _roomNum;

	m_stairsMiniMapInfo = info;
	m_isStairsMine = true;
}

// ミニマップの表示モードを設定する
// true  : 全タイルを常時表示
// false : プレイヤーが踏破したタイルだけ表示
// _enable ... 全タイルを常時表示するか
void UIMap_Map::SetMinimapRevealAll(bool _enable)
{
	if (_enable)
	{
		for (auto& info : m_posList)
		{
			info.m_drawFlg = true;
			m_stairsMiniMapInfo.m_drawFlg = true;
		}

		m_isDirty = true;
	}
}

//=============================================
// その他の処理
//=============================================

//タイルの一覧を空にする
void UIMap_Map::PosListReset()
{
	m_posList.clear();
	m_tileMap.clear();
	m_stairsMiniMapInfo.m_drawFlg = false;
	m_isStairsMine = false;
	m_isDirty = true;
	m_playerRoomNum = kNOTRoom;
}

//プレイヤーの近くのタイルを踏破したことにする
void UIMap_Map::DiscoverTile()
{
	// プレイヤーがミニマップ上のどのタイルにいるか
	int px = (int)((m_miniMapPlayerPos.x - m_basePos.x - m_mapTexSize.x * 0.5f) / (m_mapTexSize.x * m_size));
	int py = (int)((m_miniMapPlayerPos.y - m_basePos.y - m_mapTexSize.y * 0.5f) / (m_mapTexSize.y * m_size));
	// プレイヤーがいるタイルと部屋の番号を覚える
	m_playerTileX = px;
	m_playerTileY = py;
	const MiniMapInfo* playerTile = FindTile(px, py);
	m_playerRoomNum = playerTile ? playerTile->m_roomNum : kNOTRoom;

	float discoverRadius = m_discoverTileNum * m_mapTexSize.x;
	int r = m_discoverTileNum + 1;
	std::unordered_set<int> revealedRooms;

	// 周囲のタイルだけ調べる
	for (int y = py - r; y <= py + r; y++)
	{
		for (int x = px - r; x <= px + r; x++)
		{
			auto it = m_tileMap.find(MakeKey(x, y));
			if (it == m_tileMap.end()) { continue; }

			MiniMapInfo* info = it->second;
			if (info->m_drawFlg) { continue; }

			Math::Vector2 pos = { m_basePos.x + info->m_pos.x * m_size, m_basePos.y + info->m_pos.y * m_size };
			if ((pos - m_miniMapPlayerPos).Length() < discoverRadius)
			{
				info->m_drawFlg = true;
				m_isDirty = true; // ②（テクスチャに焼く方法）を入れない場合はこの行は不要
				if (info->m_roomNum != kNOTRoom) { revealedRooms.insert(info->m_roomNum); }
			}
		}
	}

	// 新しく部屋を見つけたときだけ、その部屋のタイルをまとめて表示（今の処理のまま）
	if (!revealedRooms.empty())
	{
		for (auto& info : m_posList)
		{
			if (revealedRooms.count(info.m_roomNum)) { info.m_drawFlg = true; }
		}
		if (revealedRooms.count(m_stairsMiniMapInfo.m_roomNum))
		{
			m_stairsMiniMapInfo.m_drawFlg = true;
			m_isStairsMine = true;
		}
		m_isDirty = true; // 同上
	}
}

//タイルをテクスチャに焼き付ける
void UIMap_Map::BakeTiles()
{
	KdRenderTargetChanger changer;
	changer.ChangeRenderTarget(m_rtPack);
	m_rtPack.ClearTexture({ 0, 0, 0, 0 });

	auto& sprite = KdShaderManager::Instance().m_spriteShader;
	sprite.Begin();
	for (const auto& info : m_posList)
	{
		if (!info.m_drawFlg) { continue; }
		sprite.DrawTex(m_spMapTex, m_basePos.x + info.m_pos.x * m_size, m_basePos.y + info.m_pos.y * m_size,
			m_mapTexSize.x, m_mapTexSize.y);
	}
	sprite.End();

	changer.UndoRenderTarget();
}
