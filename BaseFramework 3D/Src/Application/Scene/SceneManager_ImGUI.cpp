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

namespace
{
	//ImGuiの色の入力で1回に増える量
	constexpr float kColorInputStep = 0.01f;
}

//=============================================
// ImGui(デバッグ用の画面)
//=============================================

//デバッグ用のImGuiの表示(フォグ・環境光と、今のシーンのImGui)
void SceneManager::ImGUI()
{
	//---- どのシーンでも使うデバッグ設定 ----
	if (ImGui::TreeNode(U8("デバッグ表示")))
	{
		//当たり判定(m_pDebugWire)を描画するか
		ImGui::Checkbox(U8("当たり判定を表示"), DebugInfo::Instance().WorkDrawDebugWireFlg());
		ImGui::TreePop();
	}

	//FOGImGUI
	if (ImGui::TreeNode(U8("FOG")))
	{
		ImGui::InputFloat(U8("R"), &m_fogColor.x, kColorInputStep, 1.0f, "%.2f");
		ImGui::InputFloat(U8("G"), &m_fogColor.y, kColorInputStep, 1.0f, "%.2f");
		ImGui::InputFloat(U8("B"), &m_fogColor.z, kColorInputStep, 1.0f, "%.2f");
		ImGui::InputFloat(U8("m_FOGdensity"), &m_fogDensity, kColorInputStep, 1.0f, "%.2f");
		ImGui::Checkbox(U8("Fog"), &m_fogFlg);

		if (ImGui::Button(U8("変更")))
		{
			KdShaderManager::Instance().WorkAmbientController().SetFogEnable(m_fogFlg, false);
			KdShaderManager::Instance().WorkAmbientController().SetDistanceFog(m_fogColor, m_fogDensity);
		}


		if (ImGui::Button(U8("保存")))
		{
			SaveDataIO::Instance().SaveFogAmbient({ m_fogColor, m_fogDensity, m_defaultAmbient });
		}

		ImGui::TreePop();
	}


	//FOGImGUI
	if (ImGui::TreeNode(U8("ambient")))
	{
		ImGui::InputFloat(U8("X"), &m_ambient.x, kColorInputStep, 1.0f, "%.3f");
		ImGui::InputFloat(U8("Y"), &m_ambient.y, kColorInputStep, 1.0f, "%.3f");
		ImGui::InputFloat(U8("Z"), &m_ambient.z, kColorInputStep, 1.0f, "%.3f");
		ImGui::InputFloat(U8("W"), &m_ambient.w, kColorInputStep, 1.0f, "%.3f");
		ImGui::TreePop();

		if (ImGui::Button(U8("変更")))
		{
			KdShaderManager::Instance().WorkAmbientController().SetAmbientLight(m_ambient);

			m_defaultAmbient = m_ambient;
		}

		if (ImGui::Button(U8("保存")))
		{
			SaveDataIO::Instance().SaveFogAmbient({ m_fogColor, m_fogDensity, m_defaultAmbient });
		}

	}

	if (m_spCurrentScene)
	{
		m_spCurrentScene->ImGUI();
	}


	if (ImGui::Button(U8("ImGuiを閉じる")))
	{
		DebugInfo::Instance().SetSceneManagerImGUIFlg(false);
		MouseInfo::Instance().SetMouseFreeFlg(false);
	}
}
