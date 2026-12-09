//---- 自分のヘッダー ----
#include "ButtonBase.h"							//ボタンの基底クラス

//---- 便利機能 ----
#include"../../Info/MouseInfo/MouseInfo.h"		//マウス入力
#include"../../Info/DebugInfo/DebugInfo.h"		//デバッグ用の状態
#include"../../Info/JsonUtil/JsonUtil.h"		//JSONの読み書き

namespace
{
	//ImGuiの入力で1回に増える量
	constexpr float kInputStep = 0.1f;
}

//=============================================
// ImGui(デバッグ用の画面)
//=============================================

//位置・大きさを変えるImGui
void ButtonBase::ImGUI()
{

	if (ImGui::TreeNode(U8("座標")))
	{
		ImGui::InputFloat(U8("X座標"), &m_pos.x, kInputStep, 1.0f, "%.2f");
		ImGui::InputFloat(U8("Y座標"), &m_pos.y, kInputStep, 1.0f, "%.2f");
		ImGui::TreePop();
	}

	if (ImGui::TreeNode(U8("サイズ")))
	{
		ImGui::InputFloat(U8("デフォルト状態"), &m_defScale, kInputStep, 1.0f, "%.2f");
		ImGui::InputFloat(U8("選択"), &m_hitScale, kInputStep, 1.0f, "%.2f");


		ImGui::Checkbox(U8("選択状態"), &m_choseFlg);

		if (m_choseFlg)
		{
			m_scale = m_defScale * m_hitScale;
		}
		else
		{
			m_scale = m_defScale;
		}


		ImGui::TreePop();
	}

	if (ImGui::Button(U8("読み込み")))
	{



		nlohmann::json data;
		if (JsonUtil::LoadJson(m_filePath, data))
		{
			m_pos.x = data["pos"]["x"];
			m_pos.y = data["pos"]["y"];

			m_defScale = data["size"]["m_defScale"];
			m_hitScale = data["size"]["m_hitScale"];
		}
	}


	if (ImGui::Button(U8("保存")))
	{
		nlohmann::json data;

		data["pos"]["x"] = m_pos.x;
		data["pos"]["y"] = m_pos.y;
		data["size"]["m_defScale"] = m_defScale;
		data["size"]["m_hitScale"] = m_hitScale;

		JsonUtil::SaveJson(m_filePath, data, 4);   // 4 = インデント幅（整形）
	}
}
