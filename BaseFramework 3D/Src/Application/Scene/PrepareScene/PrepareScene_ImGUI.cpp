//---- 自分のヘッダー ----
#include "PrepareScene.h"																	//準備シーン

//---- シーン ----
#include"../SceneManager.h"																//シーンの管理

//---- キャンプ ----
#include"../../GameObject/Terrains/Camp/CampManager.h"										//キャンプの管理

//---- UI ----
#include"../../GameObject/UI/UIManager.h"													//UIの管理
#include"../../GameObject/UI/PrepareSceneUI/PrepareSceneDisplay/PrepareSceneDisplay.h"		//準備シーンの画面管理
#include"../../GameObject/UI/PrepareSceneUI/EquipDisplay/EquipDisplay.h"					//準備シーンの装備画面
#include"../../GameObject/UI/PrepareSceneUI/ShopDisplay/ShopDisplay.h"						//準備シーンのショップ画面
#include"../../GameObject/UI/PrepareSceneUI/RecordsDisplay/RecordsDisplay.h"				//準備シーンの記録画面

//---- ボタン ----
#include"../../GameObject/Button/GameButton/GameButton.h"									//ゲームシーンへ進むボタン
#include"../../GameObject/Button/TitleButton/TitleButton.h"									//タイトルシーンへ戻るボタン

//---- エディター ----
#include"../../Editor/ShopEditor/ShopEditor.h"												//ショップの品ぞろえ編集エディター
#include"../../Editor/CharaStatusEditor/CharaStatusEditor.h"								//キャラステータス編集エディター
#include"../../Editor/PrepareLayoutEditor/PrepareLayoutEditor.h"							//準備シーンの配置編集エディター

//---- 便利機能 ----
#include"../../Info/DebugInfo/DebugInfo.h"													//デバッグ用の状態
#include"../../Info/MouseInfo/MouseInfo.h"													//マウス入力
#include"../../Info/KeyInfo/KeyInfo.h"														//キー入力
#include"../../Info/AssetPath/AssetPath.h"		//Assetのファイルのパス

//=============================================
// ImGui(デバッグ用の画面)
//=============================================

//ImGuiの表示
void PrepareScene::ImGUI()
{
	if (ImGui::Begin(U8("PrepareScene")))
	{
		// ショップの値段を決めるEditor
		ImGui::Checkbox(U8("ショップの値段"), &m_shopEditorOpenFlg);

		// キャラの初期ステータスを決めるEditor
		ImGui::Checkbox(U8("キャラの初期ステータス"), &m_charaStatusEditorOpenFlg);

		// 背景のカメラ・ライトを調整するEditor
		ImGui::Checkbox(U8("背景(置物・ライト・カメラ)"), &m_layoutEditorOpenFlg);
	}
	ImGui::End();

	if (m_shopEditorOpenFlg && m_spShopEditor)
	{
		m_spShopEditor->Draw(&m_shopEditorOpenFlg);

		// 保存したら、ショップ画面の値段を読み直す
		if (m_spShopEditor->PopSaved() && m_spShopDisplay)
		{
			m_spShopDisplay->LoadShopData();
		}
	}

	if (m_charaStatusEditorOpenFlg && m_spCharaStatusEditor)
	{
		m_spCharaStatusEditor->Draw(&m_charaStatusEditorOpenFlg);
	}

	if (m_layoutEditorOpenFlg && m_spLayoutEditor)
	{
		m_spLayoutEditor->Draw(&m_layoutEditorOpenFlg);
	}
}
