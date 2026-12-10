//---- 自分のヘッダー ----
#include "SceneManager.h"					//シーンの管理

//---- シーン ----
#include"BaseScene/BaseScene.h"			//シーンの基底クラス
#include"TitleScene/TitleScene.h"			//タイトルシーン
#include"PrepareScene/PrepareScene.h"		//準備シーン
#include"GameScene/GameScene.h"			//ゲームシーン
#include"ResultScene/ResultScene.h"		//リザルトシーン

//---- 便利機能 ----
#include"../Info/MouseInfo/MouseInfo.h"		//マウス入力
#include"../Info/KeyInfo/KeyInfo.h"			//キー入力
#include"../Info/DebugInfo/DebugInfo.h"		//デバッグ用の状態
#include"../GameObject/UI/PauseUI/PauseUI.h"		//ポーズメニュー
#include"../Info/SaveData/SaveDataIO.h"		//セーブデータの読み込みと書き込み


//=============================================
// 基本の処理
//=============================================

//今のシーンの更新前の処理
void SceneManager::PreUpdate()
{
	// シーン切替
	if (m_currentSceneType != m_nextSceneType)
	{
		ChangeScene(m_nextSceneType);
	}


	//ImGUIを開く
	if (GetAsyncKeyState(VK_RETURN) & 0x8000)
	{
		DebugInfo::Instance().SetSceneManagerImGUIFlg(true);
	}

	if (DebugInfo::Instance().GetSceneManagerImGUIFlg())
	{
		return;
	}

	if (!m_spCurrentScene) { return; }
	m_spCurrentScene->PreUpdate();

}

//今のシーンの更新
void SceneManager::Update()
{
	MouseInfo::Instance().Update();
	KeyInfo::Instance().UpdateKey();
	PauseUI::Instance().Update();


	if (DebugInfo::Instance().GetSceneManagerImGUIFlg())
	{
		MouseInfo::Instance().SetMouseFreeFlg(true);
		while (ShowCursor(true) < 0) {}    // カウンターが0以上になるまで上げる＝必ず表示
		return;
	}
	else
	{
		while (ShowCursor(false) >= 0) {}  // カウンターが負になるまで下げる＝必ず非表示
	}

	if (PauseUI::Instance().GetPauseMenuFlg())
	{
		//止まっている間も音量設定をすぐ反映する
		if (m_spCurrentScene)
		{
			m_spCurrentScene->ApplyBGMVolume();
		}
		return;
	}

	if (!m_spCurrentScene) { return; }
	m_spCurrentScene->Update();
}

//今のシーンの更新後の処理
void SceneManager::PostUpdate()
{
	if (DebugInfo::Instance().GetSceneManagerImGUIFlg())
	{
		return;
	}

	if (!m_spCurrentScene) { return; }
	m_spCurrentScene->PostUpdate();
}

//今のシーンの描画前の処理
void SceneManager::PreDraw()
{
	if (!m_spCurrentScene) { return; }
	m_spCurrentScene->PreDraw();
}

//今のシーンの描画
void SceneManager::Draw()
{
	if (!m_spCurrentScene) { return; }
	m_spCurrentScene->Draw();
}

//今のシーンの2D描画
void SceneManager::DrawSprite()
{

	if (m_spCurrentScene)
	{
		m_spCurrentScene->DrawSprite();
	}

	PauseUI::Instance().DrawSprite();
	MouseInfo::Instance().DrawSprite();
}

//今のシーンのデバッグ描画
void SceneManager::DrawDebug()
{
	if (!m_spCurrentScene) { return; }
	m_spCurrentScene->DrawDebug();
}

//=============================================
// 取得
//=============================================

// 現在のシーンのオブジェクトリストを取得
const std::list<std::shared_ptr<KdGameObject>>& SceneManager::GetObjList()
{
	// シーンが無いときは空のリストを返す
	static const std::list<std::shared_ptr<KdGameObject>> kEmptyList;
	if (!m_spCurrentScene) { return kEmptyList; }
	return m_spCurrentScene->GetObjList();
}

//=============================================
// 設定
//=============================================

//今ポーズメニューを開いていいか
//戻り値 ... 開いていいならtrue
bool SceneManager::CanOpenPause()
{
	//シーンの切り替えを予約している間は開かない
	if (m_currentSceneType != m_nextSceneType) { return false; }

	//デバッグのImGui画面中は開かない
	if (DebugInfo::Instance().GetSceneManagerImGUIFlg()) { return false; }

	//今のシーンに聞く
	if (!m_spCurrentScene) { return false; }
	return m_spCurrentScene->CanOpenPause();
}

//ポーズメニューを開いたことを今のシーンに知らせる
void SceneManager::OnPauseOpen()
{
	if (m_spCurrentScene)
	{
		m_spCurrentScene->OnPauseOpen();
	}
}

// 現在のシーンにオブジェクトを追加
// _spObj ... 追加するオブジェクト
void SceneManager::AddObject(const std::shared_ptr<KdGameObject>& _spObj)
{
	if (!m_spCurrentScene) { return; }
	m_spCurrentScene->AddObject(_spObj);
}


//プレイヤーの武器をセット
// _playerWeaponInfo ... プレイヤーの武器
//変わったときはファイルに保存して、次に起動したときも同じ武器にする
void SceneManager::SetPlayerWeaponInfo(PlayerWeaponInfo _playerWeaponInfo)
{
	if (m_playerWeaponInfo == _playerWeaponInfo) { return; }
	m_playerWeaponInfo = _playerWeaponInfo;
	SaveDataIO::Instance().SavePlayerWeapon(m_playerWeaponInfo);
}

//=============================================
// その他の処理
//=============================================

//描画先を変更
// _spRtPack ... 描画先
void SceneManager::ChangeRendertarget(std::shared_ptr<KdRenderTargetPack> _spRtPack)
{
	if (!_spRtPack) { return; }
	_spRtPack->ClearTexture();
	m_rtChanger.ChangeRenderTarget(*_spRtPack);
}

//描画先を元に戻す
void SceneManager::UndoRenderTarget()
{
	m_rtChanger.UndoRenderTarget();
}

//初期に戻す
void SceneManager::UnFogAmbient()
{
	KdShaderManager::Instance().WorkAmbientController().SetFogEnable(m_fogFlg, false);
	KdShaderManager::Instance().WorkAmbientController().SetDistanceFog(m_fogColor, m_fogDensity);
	KdShaderManager::Instance().WorkAmbientController().SetAmbientLight(m_ambient);
}

//=============================================
// 基本の処理
//=============================================

// マネージャーの初期化
// インスタンス生成(アプリ起動)時にコンストラクタで自動実行
void SceneManager::Init()
{
	{
		// 前回の装備を読み込む(シーンより先に読んでおく)
		m_playerWeaponInfo = SaveDataIO::Instance().LoadPlayerWeapon();

		// 開始シーンに切り替え
		ChangeScene(m_currentSceneType);
		m_fogFlg = true;

		//Fog(霧)
		//distance...距離
		//height ...高さ
		KdShaderManager::Instance().WorkAmbientController().SetFogEnable(m_fogFlg, false);

		//フォグとアンビエントの設定を読み込む(読めなかったときは今の値のまま)
		FogAmbientSetting setting;
		if (SaveDataIO::Instance().LoadFogAmbient(setting))
		{
			m_fogColor = setting.m_fogColor;
			m_fogDensity = setting.m_fogDensity;
			m_defaultAmbient = setting.m_ambient;
			m_ambient = m_defaultAmbient;
		}

		//距離フォグの設定
		//col...色
		//density...密度
		KdShaderManager::Instance().WorkAmbientController().SetDistanceFog(m_fogColor, m_fogDensity);

		//アンビエント
		KdShaderManager::Instance().WorkAmbientController().SetAmbientLight(m_ambient);
	}
}

//=============================================
// その他の処理
//=============================================

// シーン切り替え関数
// _sceneType ... 切り替えるシーン
void SceneManager::ChangeScene(SceneType _sceneType)
{
	if (m_spCurrentScene)
	{
		//ゲーム結果の保存
		m_spCurrentScene->SetGameResult();
	}


	// 次のシーンを作成し、現在のシーンにする
	switch (_sceneType)
	{
	case SceneType::Title:
		m_spCurrentScene = std::make_shared<TitleScene>();
		break;
	case SceneType::Prepare:
		m_spCurrentScene = std::make_shared<PrepareScene>();
		break;
	case SceneType::Game:
		m_spCurrentScene = std::make_shared<GameScene>();
		break;
	case SceneType::Result:
		m_spCurrentScene = std::make_shared<ResultScene>();
		break;
	}



	//Fog(霧)
	//distance...距離
	//height ...高さ
	KdShaderManager::Instance().WorkAmbientController().SetFogEnable(m_fogFlg, false);

	//距離フォグの設定
	//col...色
	//density...密度
	KdShaderManager::Instance().WorkAmbientController().SetDistanceFog(m_fogColor, m_fogDensity);

	//アンビエント
	KdShaderManager::Instance().WorkAmbientController().SetAmbientLight(m_ambient);


	SetFogEnable(true);
	SetDefaultAmbient();

	//エフェクシアリセット
	KdEffekseerManager::GetInstance().StopAllEffect();

	if (m_spCurrentScene)
	{
		m_spCurrentScene->Init();
	}

	// 現在のシーン情報を更新
	m_currentSceneType = _sceneType;
}
