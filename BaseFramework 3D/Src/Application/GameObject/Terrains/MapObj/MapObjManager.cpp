//---- 自分のヘッダー ----
#include "MapObjManager.h"			//マップオブジェクトの管理

//---- マップ ----
#include"../Map/MapManager.h"		//マップの管理・経路探索

//---- マップオブジェクト ----
#include"MapObjBase.h"				//マップオブジェクトの基底クラス

//=============================================
// 基本の処理
//=============================================

// 生成される全てに共通するパラメータに対する初期化のみ
void MapObjManager::Init()
{}

//更新前の処理
void MapObjManager::PreUpdate()
{
	{
		// オブジェクトリストの整理 ・・・ 無効なオブジェクトを削除
		auto it = m_mapObjList.begin();

		while (it != m_mapObjList.end())
		{
			if ((*it)->IsExpired())	// IsExpired() ・・・ 無効ならtrue
			{
				// 無効なオブジェクトをリストから削除
				it = m_mapObjList.erase(it);
			}
			else
			{
				++it;	// 次の要素へイテレータを進める
			}
		}
	}

	{
		// オブジェクトリストの整理 ・・・ 無効なオブジェクトを削除
		auto it = m_mapObjUpdateList.begin();

		while (it != m_mapObjUpdateList.end())
		{
			if ((*it)->IsExpired())	// IsExpired() ・・・ 無効ならtrue
			{
				// 無効なオブジェクトをリストから削除
				it = m_mapObjUpdateList.erase(it);
			}
			else
			{
				++it;	// 次の要素へイテレータを進める
			}
		}
	}

	{
		// オブジェクトリストの整理 ・・・ 無効なオブジェクトを削除
		auto it = m_mapObjDrawList.begin();

		while (it != m_mapObjDrawList.end())
		{
			// 無効なもの・消え終わったものを外す
			if ((*it)->IsExpired() || (*it)->GetFader().IsHidden())
			{
				// 無効なオブジェクトをリストから削除
				it = m_mapObjDrawList.erase(it);
			}
			else
			{
				++it;	// 次の要素へイテレータを進める
			}
		}
	}
}

//更新
void MapObjManager::Update()
{
	for (auto& obj : m_mapObjUpdateList)
	{
		obj->Update();
	}
}

//更新後の処理
void MapObjManager::PostUpdate()
{
	for (auto& obj : m_mapObjUpdateList)
	{
		obj->PostUpdate();
	}
}

//更新範囲内のマップオブジェクトの音量を今の設定に合わせる(ポーズ中も呼ばれる)
void MapObjManager::ApplySoundVolume()
{
	for (auto& obj : m_mapObjUpdateList)
	{
		obj->ApplySoundVolume();
	}
}

// それぞれの状況で描画する関数
void MapObjManager::GenerateDepthMapFromLight()
{
	for (auto& obj : m_mapObjDrawList)
	{
		if (!obj) continue;

		obj->GenerateDepthMapFromLight();
	}
}

//描画前の処理(視錐台カリングなど)
void MapObjManager::PreDraw()
{
	float deltaTime = DeltaTime::Instance().GetRealDeltaTime();

	for (auto& obj : m_mapObjDrawList)
	{
		if (!obj) continue;

		//出現・消失のフェードを進める
		obj->GetFader().Update(deltaTime);

		obj->PreDraw();
	}
}

//ライトありの描画
void MapObjManager::DrawLit()
{
	for (auto& obj : m_mapObjDrawList)
	{
		if (!obj) continue;

		obj->DrawLit();
	}
}

//エフェクトの描画
void MapObjManager::DrawEffect()
{
	for (auto& obj : m_mapObjUpdateList)
	{
		obj->DrawEffect();
	}
}

//デバッグ描画
void MapObjManager::DrawDebug()
{
	for (auto& obj : m_mapObjUpdateList)
	{
		obj->DrawDebug();
	}
}

//=============================================
// 設定
//=============================================

//マップオブジェクトを追加
// _spObj ... 追加するオブジェクト
void MapObjManager::AddMapObj(std::shared_ptr<MapObjBase> _spObj)
{
	
		_spObj->SetGameScene(m_wpGameScene.lock());
		m_mapObjList.push_back(_spObj);
	
}

//更新するチャンクにあるオブジェクトを更新リストに入れる
// _spMapManager ... マップの管理
void MapObjManager::SetMapObjUpdateList(std::shared_ptr<MapManager> _spMapManager)
{
	if (!_spMapManager) { return; }

	m_mapObjUpdateList.clear();

	// 今回の描画範囲内のもの
	std::unordered_set<std::shared_ptr<MapObjBase>> inDrawRangeSet;

	for (auto& obj : m_mapObjList)
	{
		Math::Vector2 chunkNum = obj->GetChunkNum();

		// 自分のチャンクか、追加のチャンク(部屋がまたがるチャンク)のどれかが範囲内か
		bool inUpdate = _spMapManager->GetChunksUpdate(chunkNum);
		bool inDraw   = _spMapManager->GetChunksDraw(chunkNum);
		for (const auto& chunk : obj->GetChunkNumList())
		{
			if (inUpdate && inDraw) { break; }
			if (!inUpdate && _spMapManager->GetChunksUpdate(chunk)) { inUpdate = true; }
			if (!inDraw   && _spMapManager->GetChunksDraw(chunk))   { inDraw   = true; }
		}

		if (inUpdate)
		{
			m_mapObjUpdateList.push_back(obj);
			obj->SetInChunk(true);
		}
		else
		{
			obj->SetInChunk(false);
		}

		if (inDraw)
		{
			inDrawRangeSet.insert(obj);
		}
	}

	// 描画範囲内 → 出現させる
	std::list<std::shared_ptr<MapObjBase>> newDrawList;
	for (auto& obj : m_mapObjList)
	{
		if (!inDrawRangeSet.count(obj)) { continue; }

		if (m_isFirstDraw)
		{
			// 生成直後はフェードなしでいきなり表示
			obj->GetFader().SetVisibleImmediate();
		}
		else
		{
			// 表示中・出現中なら何もしない
			obj->GetFader().FadeIn();
		}
		newDrawList.push_back(obj);
	}
	m_isFirstDraw = false;

	// 前回描画していて範囲外になったもの → 消失させて、消え終わるまで描画リストに残す
	for (auto& obj : m_mapObjDrawList)
	{
		if (inDrawRangeSet.count(obj)) { continue; }
		if (obj->GetFader().IsHidden()) { continue; }

		obj->GetFader().FadeOut();
		newDrawList.push_back(obj);
	}

	m_mapObjDrawList = std::move(newDrawList);
}

//=============================================
// その他の処理
//=============================================

//全部のマップオブジェクトにカメラをセット
// _spCameraBase ... カメラ
void MapObjManager::ObjSetCamera(std::shared_ptr<CameraBase> _spCameraBase)
{
	for (auto& obj : m_mapObjList)
	{
		obj->SetCamera(_spCameraBase);
	}
}

// マップオブジェクトと当たり判定させたい対象を登録
// _spObj ... 当たり判定させる対象
void MapObjManager::MapObjHit(const std::shared_ptr<KdGameObject>& _spObj)
{
	if (!_spObj) { return; }

	const Math::Vector3 objPos = _spObj->GetPos();
	constexpr float UAHitCheckDistSq = 15.0f * 15.0f;

	for (const auto& mapObj : m_mapObjUpdateList)
	{
		if (!mapObj) continue;
		float distSq = Math::Vector3::DistanceSquared(mapObj->GetPos(), objPos);
		if (distSq <= UAHitCheckDistSq)
		{
			_spObj->RegisterHitObject(mapObj);
		}
	}
}
