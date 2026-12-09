//---- 自分のヘッダー ----
#include "TitleSceneEditor.h"									//タイトルシーンの配置編集エディター

//---- シーン ----
#include"../../Scene/SceneManager.h"							//シーンの管理

//---- ボタン ----
#include"../../GameObject/Button/GameButton/GameButton.h"		//ゲームシーンへ進むボタン

//---- 便利機能 ----
#include"../../Info/DebugInfo/DebugInfo.h"						//デバッグ用の状態

//=============================================
// コンストラクタ・デストラクタ
//=============================================

//コンストラクタ
TitleSceneEditor::TitleSceneEditor()
{
	m_factory.RegisterCreateFunction("GameButton", []() {
		std::shared_ptr<GameButton>spObj = std::make_shared<GameButton>();
		spObj->Init();
		return spObj;
		});
}

//デストラクタ
TitleSceneEditor::~TitleSceneEditor()
{

}

//=============================================
// 基本の処理
//=============================================

//タイトルシーンのオブジェクトを編集するImGuiを表示する
void TitleSceneEditor::ImGui()
{
	std::list< std::shared_ptr<KdGameObject>>objeClassCamera;
	std::list< std::shared_ptr<KdGameObject>>objeClassButton;
	std::list< std::shared_ptr<KdGameObject>>objeClassTerrains;


	for (auto spObj : SceneManager::Instance().GetObjList())
	{
		switch (spObj->GetGameObjectClass())
		{
		case KdGameObject::GameObjectClass::GameObjectClass_Camera:
			objeClassCamera.push_back(spObj);
			break;

		case  KdGameObject::GameObjectClass::GameObjectClass_Button:
			objeClassButton.push_back(spObj);
			break;

		case KdGameObject::GameObjectClass::GameObjectClass_Terrains:
			objeClassTerrains.push_back(spObj);
			break;
		default:
			break;
		}
	}

	if (ImGui::Begin(U8("TitleSceneEditor"), nullptr, ImGuiWindowFlags_MenuBar))
	{
		if (ImGui::BeginMenuBar()) {
			if (ImGui::BeginMenu(U8("メニュー")))
			{
				if (ImGui::MenuItem(U8("全オブジェクトの情報を保存")))
				{

				}

				if (ImGui::MenuItem(U8("TitleSceneEditorを閉じる")))
				{
					DebugInfo::Instance().SetSceneManagerImGUIFlg(false);
				}

				ImGui::EndMenu();
			}
			ImGui::EndMenuBar();
		}

		ImGui::Text(U8("ObjListのサイズ : %d"), SceneManager::Instance().GetObjList().size());

		ImGui::Separator();

		CameraImGUI(objeClassCamera);

		ImGui::Separator();

		ButtonImGUI(objeClassButton);

		ImGui::Separator();

		TerrainsImGUI(objeClassTerrains);
	}

	ImGui::End();
}

//=============================================
// その他の処理
//=============================================

//カメラを編集するImGui
// _obj ... カメラのオブジェクトのリスト
void TitleSceneEditor::CameraImGUI(std::list<std::shared_ptr<KdGameObject>>_obj)
{
	if (ImGui::TreeNode(U8("カメラクラス")))
	{
		ImGui::Separator();
		ImGui::Text(U8("カメラクラスの量 : %d"), _obj.size());

		int i = 0;
		for (auto spObj : _obj)
		{

			std::string titleBar = spObj->GetImGUIName() + std::to_string(i);
			if (ImGui::TreeNode((void*)(intptr_t)i, U8("%s"), titleBar.c_str()))
			{
				spObj->ImGUI();

				ImGui::TreePop();
			}
			i++;
		}

		ImGui::TreePop();
	}
}

//ボタンを編集するImGui
// _obj ... ボタンのオブジェクトのリスト
void TitleSceneEditor::ButtonImGUI(std::list<std::shared_ptr<KdGameObject>> _obj)
{
	if (ImGui::TreeNode(U8("ボタンクラス")))
	{
		ImGui::Separator();
		ImGui::Text(U8("ボタンクラスの量 : %d"), _obj.size());
		
		if (ImGui::TreeNode(U8("ボタンクラス追加")))
		{
			if (ImGui::Button("GameButton"))
			{
				auto gameButton = m_factory.CreateGameObject("GameButton");
				SceneManager::Instance().AddObject(gameButton);
			}

			ImGui::TreePop();
		}


		int i = 0;
		for (auto spObj : _obj)
		{
			std::string titleBar = spObj->GetImGUIName() + std::to_string(i);
			if (ImGui::TreeNode((void*)(intptr_t)i, U8("%s"), titleBar.c_str()))
			{
				spObj->ImGUI();

				ImGui::TreePop();
			}
			i++;
		}

		ImGui::TreePop();
	}
}

//地形を編集するImGui
// _obj ... 地形のオブジェクトのリスト
void TitleSceneEditor::TerrainsImGUI(std::list<std::shared_ptr<KdGameObject>> _obj)
{
	if (ImGui::TreeNode(U8("地形クラス")))
	{
		ImGui::Separator();
		ImGui::Text(U8("地形クラスの量 : %d"), _obj.size());

		if (ImGui::TreeNode(U8("地形クラス追加")))
		{
			if (ImGui::Button("Ground"))
			{
				auto ground = m_factory.CreateGameObject("Ground");;
				SceneManager::Instance().AddObject(ground);
			}

			ImGui::TreePop();
		}


		int i = 0;
		for (auto spObj : _obj)
		{
			std::string titleBar = spObj->GetImGUIName() + std::to_string(i);
			if (ImGui::TreeNode((void*)(intptr_t)i, U8("%s"), titleBar.c_str()))
			{
				spObj->ImGUI();

				ImGui::TreePop();
			}
			i++;
		}

		ImGui::TreePop();
	}
}
