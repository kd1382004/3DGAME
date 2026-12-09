//---- 自分のヘッダー ----
#include "EnemyManager.h"								//敵の管理

//---- シーン ----
#include"../../../Scene/GameScene/GameScene.h"			//ゲームシーン

//---- 敵 ----
#include"EnemyBase.h"									//敵の基底クラス
#include"Normal/Goblin/Goblin.h"							//敵(ゴブリン)
#include"Normal/Golem/Golem.h"									//敵(ゴーレム)
#include"Boss/Giant/Giant.h"							//ボス(巨人)
#include"Normal/ScrapBot/ScrapBot.h"						//敵(スクラップボット・工場)
#include"Normal/PressBot/PressBot.h"						//敵(プレスボット・工場)
#include"Boss/Titan/Titan.h"							//ボス(タイタン・工場)
#include"Normal/CinderImp/CinderImp.h"						//敵(燼鬼・火山帯)
#include"Normal/MagmaBrute/MagmaBrute.h"						//敵(溶岩の剛鬼・火山帯)
#include"Boss/VolcanoColossus/VolcanoColossus.h"		//ボス(火山の巨神・火山帯)
#include"Normal/SkeletonWarrior/SkeletonWarrior.h"			//敵(骸骨兵・黄昏の霊廟)
#include"Normal/BoneBehemoth/BoneBehemoth.h"				//敵(骨の巨躯・黄昏の霊廟)
#include"Boss/LichKing/LichKing.h"					//ボス(死霊の王・黄昏の霊廟)

//---- マップ ----
#include"../../Terrains/Map/MapManager.h"				//マップの管理・経路探索

//---- UI ----
#include"../../UI/UIManager.h"							//UIの管理
#include"../../UI/UIMap/UIMapManager.h"					//ミニマップの管理
#include"../../UI/UIMap/UIMap_Enemy/UIMap_Enemy.h"		//ミニマップの敵アイコン

//=============================================
// 基本の処理
//=============================================

//初期化
void EnemyManager::Init()
{
	SetEnemyListPlayer();
	RegisterSpawnTable();
}

//更新前の処理
void EnemyManager::PreUpdate()
{
	{
		auto it = m_enemyList.begin();

		while (it != m_enemyList.end())
		{
			if ((*it)->IsExpired())	// IsExpired() ・・・ 無効ならtrue
			{
				// 無効なオブジェクトをリストから削除
				it = m_enemyList.erase(it);
			}
			else
			{
				++it;	// 次の要素へイテレータを進める
			}
		}
	}
	{
		auto it = m_enemyUpdateList.begin();

		while (it != m_enemyUpdateList.end())
		{
			if ((*it)->IsExpired())	// IsExpired() ・・・ 無効ならtrue
			{
				// 無効なオブジェクトをリストから削除
				it = m_enemyUpdateList.erase(it);
			}
			else
			{
				++it;	// 次の要素へイテレータを進める
			}
		}
	}


	if (m_spEnemyBoss)
	{
		if (m_spEnemyBoss->IsExpired())
		{
			m_spEnemyBoss = nullptr;
		}
	}

	for (const auto& spEnemy : m_enemyUpdateList)
	{
		spEnemy->PreUpdate();
	}
}

//更新
void EnemyManager::Update()
{

	//階層移動中(暗転・階層表示・明るくなる間)は敵を動かさない
	if (auto spGameScene = m_wpGameScene.lock())
	{
		if (spGameScene->IsFloorChanging()) { return; }
	}

	for (const auto& spEnemy : m_enemyUpdateList)
	{
		spEnemy->Update();
	}
}

//更新後の処理
void EnemyManager::PostUpdate()
{
	for (const auto& spEnemy : m_enemyUpdateList)
	{
		spEnemy->PostUpdate();
	}
}

//描画前の処理
void EnemyManager::PreDraw()
{
	std::shared_ptr<UIManager>spUIManager = m_wpUIManager.lock();
	if (spUIManager)
	{
		std::shared_ptr<UIMapManager>spUIMapManager = spUIManager->GetUIMapManager();
		if (spUIMapManager && spUIMapManager->GetUIMap_Enemy())
		{

			spUIMapManager->GetUIMap_Enemy()->PosListReset();
			for (const auto& spEnemy : m_enemyList)
			{
				spEnemy->PreDraw();
				spUIMapManager->GetUIMap_Enemy()->SetEnemyPosAngleList(spEnemy->GetPos(), spEnemy->GetAngle());
			}
		}
	}


	if (m_spEnemyBoss && spUIManager)
	{
		std::shared_ptr<UIMapManager>spUIMapManager = spUIManager->GetUIMapManager();
		if (spUIMapManager && spUIMapManager->GetUIMap_Enemy())
		{
			m_spEnemyBoss->PreDraw();
			spUIMapManager->GetUIMap_Enemy()->SetEnemyPosAngleList(m_spEnemyBoss->GetPos(), m_spEnemyBoss->GetAngle());
		}
	}


}

//ライトありの描画
void EnemyManager::DrawLit()
{
	for (const auto& spEnemy : m_enemyUpdateList)
	{
		spEnemy->DrawLit();
	}
}

//影の描画
void EnemyManager::GenerateDepthMapFromLight()
{
	for (const auto& spEnemy : m_enemyUpdateList)
	{
		spEnemy->GenerateDepthMapFromLight();
	}
}

//デバッグ描画
void EnemyManager::DrawDebug()
{
	for (const auto& spEnemy : m_enemyUpdateList)
	{
		spEnemy->DrawDebug();
	}
}

//=============================================
// 設定
//=============================================

//プレイヤーをセット
// _spPlayer ... プレイヤー
void EnemyManager::SetPlayer(std::shared_ptr<PlayerBase> _spPlayer)
{
	m_wpPlayer = _spPlayer;
	for (const auto& spEnemy : m_enemyList)
	{
		spEnemy->SetPlayer(m_wpPlayer.lock());
	}
}

//プレイヤーの近くの敵だけを更新するリストに入れる
// _spMapManager ... マップの管理
void EnemyManager::SetEnemyUpdateList(std::shared_ptr<MapManager> _spMapManager)
{
	if (!_spMapManager) { return; }

	m_enemyUpdateList.clear();
	for (auto& spObj : m_enemyList)
	{
		Math::Vector3 pso = spObj->GetPos();
		if (_spMapManager->GetChunksUpdate(pso))
		{
			m_enemyUpdateList.push_back(spObj);
		}
	}


	if (m_spEnemyBoss)
	{
		m_enemyUpdateList.push_back(m_spEnemyBoss);
	}
}

//全部の敵の視界を表示するかをセット
// _flg ... 表示するならtrue
void EnemyManager::SetVisionFlg(bool _flg)
{
	for (const auto& spEnemy : m_enemyList)
	{
		spEnemy->SetVisionFlg(_flg);
	}
}

//=============================================
// その他の処理
//=============================================

//敵を出す
// _maptype   ..マップのタイプ
// _enemyType ... 敵の種類
// _spawnPos ... 出す位置
void EnemyManager::SpawnEnemy(MapType _maptype, EnemyType _enemyType, Math::Vector3 _spawnPos)
{
	//このマップの登録を探す
	auto mapIt = m_spawnTable.find(_maptype);
	if (mapIt == m_spawnTable.end()) { return; }	//このマップには敵がいない

	//この出方の敵を探す
	auto enemyIt = mapIt->second.find(_enemyType);
	if (enemyIt == mapIt->second.end()) { return; }	//この出方の敵は登録されていない

	//敵を作る
	std::shared_ptr<EnemyBase> spEnemyAmbush = enemyIt->second();

	spEnemyAmbush->SetPlayer(m_wpPlayer.lock());
	spEnemyAmbush->SetMapManager(m_wpMapManager.lock());
	spEnemyAmbush->Init();
	spEnemyAmbush->SetSpawnPos(_spawnPos);
	spEnemyAmbush->SetCamera(m_wpCamera.lock());
	spEnemyAmbush->SetGameScene(m_wpGameScene.lock());
	spEnemyAmbush->AddUIList(m_wpUIManager.lock());
	spEnemyAmbush->SetHitDamage(m_wpHitDamage.lock());
	spEnemyAmbush->SetEnemyManager(m_wpEnemyManager.lock());

	int floor = 1;
	auto spGameScene = m_wpGameScene.lock();
	if (spGameScene)
	{
		floor = spGameScene->GetDisplayFloor();
	}
	spEnemyAmbush->SetLV(floor);

	std::shared_ptr<MapManager> spMapManager = m_wpMapManager.lock();
	if (spMapManager)
	{
		spMapManager->MapHitEnemy(spEnemyAmbush);
	}
	m_enemyList.push_back(spEnemyAmbush);

}

//ボスを出す
// _maptype   ..マップのタイプ
// _spawnPos ... 出す位置
void EnemyManager::SpawnBoss(MapType _maptype, Math::Vector3 _spawnPos)
{
	//このマップの登録を探す
	auto mapIt = m_spawnTable.find(_maptype);
	if (mapIt == m_spawnTable.end()) { return; }	//このマップには敵がいない

	//この出方の敵を探す
	auto enemyIt = mapIt->second.find(EnemyType::BossEnemy);
	if (enemyIt == mapIt->second.end()) { return; }	//この出方の敵は登録されていない

	std::shared_ptr<EnemyBase>spBoss = enemyIt->second();
	spBoss->Init();
	spBoss->SetPlayer(m_wpPlayer.lock());
	spBoss->SetMapManager(m_wpMapManager.lock());
	spBoss->SetSpawnPos(_spawnPos);
	spBoss->SetCamera(m_wpCamera.lock());
	spBoss->AddUIList(m_wpUIManager.lock());
	spBoss->SetGameScene(m_wpGameScene.lock());
	spBoss->SetEnemyManager(m_wpEnemyManager.lock());
	spBoss->SetHitDamage(m_wpHitDamage.lock());


	int floor = 1;
	auto spGameScene = m_wpGameScene.lock();
	if (spGameScene)
	{
		floor = spGameScene->GetDisplayFloor();
	}
	spBoss->SetLV(floor);

	std::shared_ptr<MapManager> spMapManager = m_wpMapManager.lock();
	if (spMapManager)
	{
		spMapManager->MapHitEnemy(spBoss);
	}

	m_spEnemyBoss = spBoss;
	m_enemyUpdateList.push_back(m_spEnemyBoss);
}

//=============================================
// 設定
//=============================================

//全部の敵にプレイヤーをセットする
void EnemyManager::SetEnemyListPlayer()
{
	for (const auto& spEnemy : m_enemyList)
	{
		spEnemy->SetPlayer(m_wpPlayer.lock());
	}
}

//マップの種類ごとに出す敵を登録する(初期化で1回呼ぶ)
void EnemyManager::RegisterSpawnTable()
{
	//---- 地下迷宮 ----
	RegisterEnemy<Goblin>(MapType_Dungeon, RoomEnemy);
	RegisterEnemy<Golem>(MapType_Dungeon, RoomStarsEnemy);
	RegisterEnemy<Giant>(MapType_Dungeon, BossEnemy);

	//---- 工場 ----
	RegisterEnemy<ScrapBot>(MapType_Factory, RoomEnemy);
	RegisterEnemy<PressBot>(MapType_Factory, RoomStarsEnemy);
	RegisterEnemy<Titan>(MapType_Factory, BossEnemy);

	//---- 火山帯 ----
	RegisterEnemy<CinderImp>(MapType_Volcano, RoomEnemy);
	RegisterEnemy<MagmaBrute>(MapType_Volcano, RoomStarsEnemy);
	RegisterEnemy<VolcanoColossus>(MapType_Volcano, BossEnemy);

	//---- 黄昏の霊廟 ----
	RegisterEnemy<SkeletonWarrior>(MapType_Mausoleum, RoomEnemy);
	RegisterEnemy<BoneBehemoth>(MapType_Mausoleum, RoomStarsEnemy);
	RegisterEnemy<LichKing>(MapType_Mausoleum, BossEnemy);
}
