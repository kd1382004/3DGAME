//---- 自分のヘッダー ----
#include "TitleScene.h"												//タイトルシーン

//---- シーン ----
#include"../SceneManager.h"										//シーンの管理

//---- カメラ ----
#include"../../GameObject/Camera/TPSCamera/TPSCamera.h"				//三人称カメラ

//---- キャラクター ----
#include"../../GameObject/TitleMove/TitleMove.h"					//タイトル画面で歩き回るキャラ

//---- 敵 ----
#include"../../GameObject/Character/Enemy/EnemyManager.h"			//敵の管理
#include"../../GameObject/Character/Enemy/EnemyBase.h"				//敵の基底クラス

//---- マップ ----
#include"../../GameObject/Terrains/Map/MapManager.h"				//マップの管理・経路探索

//---- マップオブジェクト ----
#include"../../GameObject/Terrains/MapObj/MapObjManager.h"			//マップオブジェクトの管理

//---- UI ----
#include"../../GameObject/UI/VOLUI/VOLUI.h"							//音量設定画面
#include"../../GameObject/UI/UIManager.h"							//UIの管理
#include"../../GameObject/UI/DrawTex/DrawTex.h"						//画像を1枚描くUI

//---- ボタン ----
#include"../../GameObject/Button/GameButton/GameButton.h"			//ゲームシーンへ進むボタン
#include"../../GameObject/Button/PrepareButton/PrepareButton.h"		//準備シーンへ進むボタン

//---- エディター ----
#include"../../Editor/TitleSceneEditor/TitleSceneEditor.h"			//タイトルシーンの配置編集エディター

//---- 便利機能 ----
#include"../../Info/DebugInfo/DebugInfo.h"							//デバッグ用の状態
#include"../../Info/MouseInfo/MouseInfo.h"							//マウス入力

//---- データのリセット ----
#include"../../GameObject/Character/Player/PlayerInventory/PlayerInventory.h"	//プレイヤーの所持品
#include"../../GameObject/Weapon/WeaponBase.h"								//武器の強化情報
#include"../../Info/AssetPath/AssetPath.h"		//Assetのファイルのパス

namespace
{
	//注意の文字の色(緑)
	constexpr float kWarnTextG = 0.8f;
	//注意の文字の色(青)
	constexpr float kWarnTextB = 0.3f;
}

//=============================================
// ImGui(デバッグ用の画面)
//=============================================

//ImGuiの表示
void TitleScene::ImGUI()
{
	if (ImGui::Begin(U8("TitleSceneEditor"), nullptr, ImGuiWindowFlags_MenuBar))
	{
		if (ImGui::BeginMenuBar()) {
			if (ImGui::BeginMenu(U8("メニュー")))
			{
				if (ImGui::MenuItem(U8("TitleSceneEditorを閉じる")))
				{
					DebugInfo::Instance().SetSceneManagerImGUIFlg(false);
				}

				ImGui::EndMenu();
			}
			ImGui::EndMenuBar();
		}
	}

	//---------- データのリセット ----------
	ImGui::Separator();
	ImGui::Text(U8("データのリセット(元に戻せません)"));

	if (ResetButton(U8("ショップの在庫をリセット"), "ResetShopStock"))
	{
		ResetShopStock();
	}

	if (ResetButton(U8("プレイヤーのデータをリセット"), "ResetPlayerData"))
	{
		ResetPlayerData();
	}

	if (ResetButton(U8("歴代の記録を削除"), "ResetGameRecord"))
	{
		ResetGameRecord();
	}

	if (ResetButton(U8("全部リセット"), "ResetAll"))
	{
		ResetShopStock();
		ResetPlayerData();
		ResetGameRecord();
	}

	//---------- 発表用データ ----------
	ImGui::Separator();
	ImGui::Text(U8("発表用データ"));
	ImGui::TextDisabled(U8("ステータス・持ち物とお金・武器の強化・装備・記録・ショップの在庫"));

	if (!std::filesystem::exists(m_presentationDataDir))
	{
		ImGui::TextColored({ 1.0f, kWarnTextG, kWarnTextB, 1.0f }, U8("発表用データがまだありません"));
	}

	if (ResetButton(U8("発表用データをプレイ用に読み込む"), "LoadPresentationData",
		U8("今のプレイ用データを、発表用データで上書きしますか？(今のデータは消えます)")))
	{
		LoadPresentationData();
	}

	if (ResetButton(U8("今のプレイ用データを発表用に保存"), "SavePresentationData",
		U8("今のプレイ用データで、発表用データを上書きしますか？")))
	{
		SavePresentationData();
	}




	ImGui::End();

}
//確認つきのリセットボタン
// _label ... ボタンの文字
// _popupId ... 確認ウィンドウの名前(ボタンごとに別にする)
// _message ... 確認ウィンドウに出す文(nullptr なら「本当にリセットしますか？」)
//戻り値 ... 「はい」が押されたらtrue
bool TitleScene::ResetButton(const char* _label, const char* _popupId, const char* _message)
{
	if (ImGui::Button(_label))
	{
		ImGui::OpenPopup(_popupId);
	}

	bool yesFlg = false;
	if (ImGui::BeginPopupModal(_popupId, nullptr, ImGuiWindowFlags_AlwaysAutoResize))
	{
		ImGui::Text("%s", _message ? _message : U8("本当にリセットしますか？(元に戻せません)"));

		if (ImGui::Button(U8("はい")))
		{
			yesFlg = true;
			ImGui::CloseCurrentPopup();
		}
		ImGui::SameLine();
		if (ImGui::Button(U8("いいえ")))
		{
			ImGui::CloseCurrentPopup();
		}
		ImGui::EndPopup();
	}
	return yesFlg;
}
