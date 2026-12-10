//---- 自分のヘッダー ----
#include "BaseScene.h"																//シーンの基底クラス

//---- 便利機能 ----
#include"../../Info/FadeDraw/FadeDraw.h"											//画面フェードの描画
#include"../../GameObject/UI/PauseUI/PauseUI.h"		//ポーズメニュー
//=============================================
// 基本の処理
//=============================================

//全オブジェクトの更新前の処理
void BaseScene::PreUpdate()
{
	// Updateの前の更新処理
	// オブジェクトリストの整理 ・・・ 無効なオブジェクトを削除
	auto it = m_objList.begin();

	while (it != m_objList.end())
	{
		if ((*it)->IsExpired())	// IsExpired() ・・・ 無効ならtrue
		{
			// 無効なオブジェクトをリストから削除
			it = m_objList.erase(it);
		}
		else
		{
			++it;	// 次の要素へイテレータを進める
		}
	}

	// ↑の後には有効なオブジェクトだけのリストになっている

	//ポーズメニュー中は止める
	if (PauseUI::Instance().GetPauseMenuFlg()) { return; }

	for (auto& spObj : m_objList)
	{
		if (m_poseFlg && spObj->GetPauseStop()) { continue; }
		spObj->PreUpdate();
	}
}

//全オブジェクトの更新
void BaseScene::Update()
{
	// シーン毎のイベント処理
	if (!m_poseFlg)
	{
		Event();
	}

	if (!PauseUI::Instance().GetPauseMenuFlg())
	{
		// KdGameObjectを継承した全てのオブジェクトの更新 (ポリモーフィズム)
		for (auto& spObj : m_objList)
		{
			if (m_poseFlg)
			{
				if (!spObj->GetPauseStop())
				{
					spObj->Update();
				}
			}
			else
			{
				spObj->Update();
			}
		}
	}




	FadeDraw::Instance().Update();

	// 毎フレームの更新(ポーズ中は止める)
	if (!PauseUI::Instance().GetPauseMenuFlg() && !m_poseFlg)
	{
		KdEffekseerManager::GetInstance().Update();
	}
}


//全オブジェクトの更新後の処理
void BaseScene::PostUpdate()
{
	//ポーズメニュー中は止める
	if (PauseUI::Instance().GetPauseMenuFlg()) { return; }

	for (auto& spObj : m_objList)
	{
		//インベントリなどで止まっている間は、止まる設定のオブジェクトは飛ばす(Update と同じ)
		if (m_poseFlg && spObj->GetPauseStop()) { continue; }

		spObj->PostUpdate();
	}

}

//全オブジェクトの描画前の処理
void BaseScene::PreDraw()
{
	for (auto& spObj : m_objList)
	{
		spObj->PreDraw();
	}
}

//全オブジェクトの描画
void BaseScene::Draw()
{
	// ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== =====
	// 光を遮るオブジェクト(影を生み出す要因となるオブジェクト)をBeginとEndの間にまとめてDrawする


	/*KdShaderManager::Instance().m_StandardShader.BeginGenerateDepthMapFromLight();
	{
		for (auto& obj : m_objList)
		{
			obj->GenerateDepthMapFromLight();
		}
	}
	KdShaderManager::Instance().m_StandardShader.EndGenerateDepthMapFromLight();*/

	// ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== =====
	// スポットライト用のシャドウマップ生成
	if (KdShaderManager::Instance().WorkAmbientController().IsSpotLightShadowEnable())
	{
		KdShaderManager::Instance().m_StandardShader.BeginGenerateDepthMapFromSpotLight(KdShaderManager::Instance().WorkAmbientController().GetSpotLightVP());
		{
			for (auto& spObj : m_objList)
			{
				spObj->GenerateDepthMapFromLight();
			}
		}
		KdShaderManager::Instance().m_StandardShader.EndGenerateDepthMapFromSpotLight();
	}

	// ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== =====
	// 陰影のないオブジェクト(背景など)はBeginとEndの間にまとめてDrawする
	KdShaderManager::Instance().m_StandardShader.BeginUnLit();
	{
		for (auto& spObj : m_objList)
		{
			spObj->DrawUnLit();
		}
	}
	KdShaderManager::Instance().m_StandardShader.EndUnLit();

	// ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== =====
	// 陰影のあるオブジェクト(光源の影響を受けるオブジェクト)はBeginとEndの間にまとめてDrawする
	KdShaderManager::Instance().m_StandardShader.BeginLit();
	{
		for (auto& spObj : m_objList)
		{
			spObj->DrawLit();
		}
	}
	KdShaderManager::Instance().m_StandardShader.EndLit();

	// ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== =====
	// 陰影のないオブジェクト(エフェクトなど)はBeginとEndの間にまとめてDrawする
	KdShaderManager::Instance().m_StandardShader.BeginUnLit();
	{
		for (auto& spObj : m_objList)
		{
			spObj->DrawEffect();
		}


		// 描画処理
		KdEffekseerManager::GetInstance().Draw();
	}
	KdShaderManager::Instance().m_StandardShader.EndUnLit();

	// ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== =====
	// 光源オブジェクト(自ら光るオブジェクトやエフェクト)はBeginとEndの間にまとめてDrawする
	KdShaderManager::Instance().m_postProcessShader.BeginBright();
	{
		for (auto& spObj : m_objList)
		{
			spObj->DrawBright();
		}
	}
	KdShaderManager::Instance().m_postProcessShader.EndBright();
}

//全オブジェクトの2D描画
void BaseScene::DrawSprite()
{
	// ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== =====
	// 2Dの描画はこの間で行う
	KdShaderManager::Instance().m_spriteShader.Begin();
	{
		for (auto& spObj : m_objList)
		{
			spObj->DrawSprite();
		}
	}
	KdShaderManager::Instance().m_spriteShader.End();


	FadeDraw::Instance().DrawSprite();
}

//全オブジェクトのデバッグ描画
void BaseScene::DrawDebug()
{
	// ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== =====
	// デバッグ情報の描画はこの間で行う
	KdShaderManager::Instance().m_StandardShader.BeginUnLit();
	{
		for (auto& spObj : m_objList)
		{
			spObj->DrawDebug();
		}
	}
	KdShaderManager::Instance().m_StandardShader.EndUnLit();
}

//追加
//ImGUIをいじるならこの中で
void BaseScene::ImGUI()
{

}

//シーンの初期化
void BaseScene::Init()
{
	// 各シーンで必要な内容を実装(オーバーライド)する
}

//今ポーズメニューを開いていいか
//戻り値 ... 開いていいならtrue
bool BaseScene::CanOpenPause()
{
	//インベントリなどで止まっている間は開かない
	if (m_poseFlg) { return false; }

	//暗転・明転中は開かない
	if (FadeDraw::Instance().GetFadeFlg()) { return false; }

	return true;
}

//=============================================
// その他の処理
//=============================================

// 継承先シーンで必要ならオーバーライドする
void BaseScene::Event()
{
	// 各シーンで必要な内容を実装(オーバーライド)する
}

