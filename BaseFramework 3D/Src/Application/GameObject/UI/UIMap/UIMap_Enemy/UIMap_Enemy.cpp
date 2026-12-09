//---- 自分のヘッダー ----
#include "UIMap_Enemy.h"				//ミニマップの敵アイコン

//---- UI ----
#include"../UIMap_Map/UIMap_Map.h"		//ミニマップの地形
#include"../../../../Info/Constant/Constant.h"		//2つ以上のファイルで使う定数


//=============================================
// 基本の処理
//=============================================

//初期化
void UIMap_EnemyManage::Init()
{
	if (!m_spEnemyTex)
	{
		m_spEnemyTex = std::make_shared<KdTexture>();
		m_spEnemyTex->Load("Asset/Textures/GameUI/Map/Enemy.png");

		m_angle = 0;
	}
}

//2Dの描画
void UIMap_EnemyManage::DrawSprite()
{
	if (!m_spEnemyTex) { return; }
	for (auto& posL : m_posList)
	{
		
		DiscoverEnemy(&posL);

		if (!posL.m_drawFlg) { continue; }
		Math::Vector2 pos = Change2DPos(posL.m_pos);
		Math::Color col = { 1,1,1,kMapIconAlpha };
		KdShaderManager::Instance().m_spriteShader.DrawTex(m_spEnemyTex, m_basePos.x + pos.x * m_size, m_basePos.y + pos.y * m_size, nullptr, &col, { 0.5,0.5 }, posL.m_angle);
	}
}

//=============================================
// 設定
//=============================================

//敵の位置と向きを一覧に追加
// _pos ... 敵の座標(ワールド)
// _angle ... 角度(度)
void UIMap_EnemyManage::SetEnemyPosAngleList(Math::Vector3 _pos, float _angle)
{
 	m_posList.push_back({ _pos,_angle });
}

//=============================================
// その他の処理
//=============================================

//敵の位置の一覧を空にする
void UIMap_EnemyManage::PosListReset()
{
	m_posList.clear();
}

//ワールド座標をミニマップの画面座標にする
// _pos ... ワールド座標
//戻り値 ... 画面座標
Math::Vector2 UIMap_EnemyManage::Change2DPos(Math::Vector3 _pos)
{

	float tileX = (_pos.x - m_base3DPos.x) / m_tileSize;
	float tileY = (_pos.z - m_base3DPos.z) / m_tileSize;

	//タイル中心
	float px = tileX * m_mapTexSize.x + m_mapTexSize.x * 0.5f;
	float py = tileY * m_mapTexSize.y + m_mapTexSize.y * 0.5f;

	m_enemy2DPos = { px, py };

	return m_enemy2DPos;
}

//プレイヤーの近くなら表示するようにする
// _info ... 調べる敵
void UIMap_EnemyManage::DiscoverEnemy(List* _info)
{
	auto spUIMap_Map = m_wpUIMap_Map.lock();
	if (!spUIMap_Map) { _info->m_drawFlg = false; return; }

	int enemyTileX = (int)((_info->m_pos.x - m_base3DPos.x) / m_tileSize);
	int enemyTileY = (int)((_info->m_pos.z - m_base3DPos.z) / m_tileSize);

	//プレイヤーと同じ部屋にいるときだけ表示
	_info->m_drawFlg = spUIMap_Map->IsSamePlayerRoom(enemyTileX, enemyTileY);

	//もし自分が部屋にいなかったら
	if (!spUIMap_Map->IsPlayerInRoom())
	{
		//プレイヤーとの差(タイル)
		int diffX = std::abs(enemyTileX - spUIMap_Map->GetPlayerTileX());
		int diffY = std::abs(enemyTileY - spUIMap_Map->GetPlayerTileY());

		//縦横斜め1マス以内なら表示
		_info->m_drawFlg = (diffX <= 1 && diffY <= 1);
	}
}
