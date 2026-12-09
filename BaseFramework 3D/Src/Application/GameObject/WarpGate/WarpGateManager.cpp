//---- 自分のヘッダー ----
#include "WarpGateManager.h"				//ワープゲートの管理

//---- シーン ----
#include"../../Scene/SceneManager.h"		//シーンの管理

//---- ワープゲート ----
#include"WarpGateBase.h"					//ワープゲートの基底クラス
#include"EscapeGate/EscapeGate.h"			//脱出ゲート
#include"NextStageGate/NextStageGate.h"		//次のステージへのゲート

//=============================================
// 基本の処理
//=============================================

//初期化
void WarpGateManager::Init()
{

}

//更新前の処理
void WarpGateManager::PreUpdate()
{
	// Updateの前の更新処理
	// オブジェクトリストの整理 ・・・ 無効なオブジェクトを削除
	auto it = m_warpGateList.begin();

	while (it != m_warpGateList.end())
	{
		if ((*it)->IsExpired())	// IsExpired() ・・・ 無効ならtrue
		{
			// 無効なオブジェクトをリストから削除
			it = m_warpGateList.erase(it);
		}
		else
		{
			++it;	// 次の要素へイテレータを進める
		}
	}
}

//更新
void WarpGateManager::Update()
{
	for (auto spWarp : m_warpGateList)
	{
		spWarp->Update();
	}
}

//全ワープゲートの音量を今の設定に合わせる(ポーズ中も呼ばれる)
void WarpGateManager::ApplySoundVolume()
{
	for (auto spWarp : m_warpGateList)
	{
		spWarp->ApplySoundVolume();
	}
}

//描画前の処理
void WarpGateManager::PreDraw()
{
	for (auto spWarp : m_warpGateList)
	{
		spWarp->PreDraw();
	}
}

//ライトありの描画
void WarpGateManager::DrawLit()
{
	for (auto spWarp : m_warpGateList)
	{
		spWarp->DrawLit();
	}
}

//=============================================
// その他の処理
//=============================================

//ワープゲート(次の階・脱出)を置く
// _setNextGatePos ... 次の階へのゲートの位置
// _setEscapeGatePos ... 脱出のゲートの位置
void WarpGateManager::WarpGateInit(Math::Vector3 _setNextGatePos, Math::Vector3 _setEscapeGatePos)
{
	auto spSelf = std::static_pointer_cast<WarpGateManager>(shared_from_this());

	std::shared_ptr<EscapeGate>spEscapeGate = std::make_shared<EscapeGate>();
	spEscapeGate->Init();
	spEscapeGate->SetPos(_setEscapeGatePos);
	spEscapeGate->SetPlayer(m_wpPlayer.lock());
	spEscapeGate->SetGameScene(m_wpGameScene.lock());
	spEscapeGate->SetWarpGateManager(spSelf);

	m_warpGateList.push_back(spEscapeGate);

	std::shared_ptr<NextStageGate>spNextStageGate = std::make_shared<NextStageGate>();
	spNextStageGate->Init();
	spNextStageGate->SetPos(_setNextGatePos);
	spNextStageGate->SetPlayer(m_wpPlayer.lock());
	spNextStageGate->SetGameScene(m_wpGameScene.lock());
	spNextStageGate->SetWarpGateManager(spSelf);

	m_warpGateList.push_back(spNextStageGate);
}

//ワープゲートを全部消す
void WarpGateManager::WarpGateReset()
{
	for (auto spObj : m_warpGateList)
	{
		spObj->SetIsExpired(true);
	}
}
