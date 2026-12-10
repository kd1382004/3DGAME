//---- 自分のヘッダー ----
#include "ButtonBase.h"							//ボタンの基底クラス

//---- 便利機能 ----
#include"../../Info/MouseInfo/MouseInfo.h"		//マウス入力
#include"../../Info/DebugInfo/DebugInfo.h"		//デバッグ用の状態
#include"../../Info/JsonUtil/JsonUtil.h"		//JSONの読み書き

//=============================================
// 基本の処理
//=============================================

//初期化
void ButtonBase::Init()
{
	m_gameObjectClass = KdGameObject::GameObjectClass::GameObjectClass_Button;
	m_choseFlg = false;
}

//更新
void ButtonBase::Update()
{

	/////////////////////////////////////////////////////////
	//マウスで座標変換(エディター用)
	if (DebugInfo::Instance().GetSceneManagerImGUIFlg())
	{
		float left = m_pos.x - (m_diameter.x / 2.0f) * m_scale;
		float right = m_pos.x + (m_diameter.x / 2.0f) * m_scale;
		float top = m_pos.y - (m_diameter.y / 2.0f) * m_scale;
		float bottom = m_pos.y + (m_diameter.y / 2.0f) * m_scale;

		float mx = MouseInfo::Instance().m_windowPos.x;
		float my = MouseInfo::Instance().m_windowPos.y;

		if (left <= mx && mx <= right &&
			top <= my && my <= bottom)
		{
			MouseInfo::Instance().SetMouseType(MouseInfo::MouseType::MouseType_HIT);
			m_editorChoseFlg = true;
		}

		if (m_editorChoseFlg)
		{
			if (GetAsyncKeyState(VK_LBUTTON) & 0x8000)
			{
				m_pos = { mx,my };
			}
			else
			{
				m_editorChoseFlg = false;
			}
		}
	}
	/////////////////////////////////////////////////////////
}

//ボタンを描く
void ButtonBase::DrawSprite()
{
	// 表示しないときは描かない
	if (!m_activeFlg) { return; }

	Math::Color color = { 1,1,1,m_alpha };
	KdShaderManager::Instance().m_spriteShader.DrawTex(m_spTex, m_pos.x, m_pos.y, m_diameter.x * m_scale, m_diameter.y * m_scale, nullptr, &color);
}

//=============================================
// 設定
//=============================================

//座標をセット
// _pos ... 座標(x,yだけ使う)
void ButtonBase::SetPos(const Math::Vector3& _pos)
{
	m_pos.x = _pos.x;
	m_pos.y = _pos.y;
}

//=============================================
// その他の処理
//=============================================

//キー操作で選ばれているかをセット(選ばれていると大きくなる)
// _choseFlg ... 選ばれているならtrue
void ButtonBase::KeyChosen(bool _choseFlg)
{
	if (_choseFlg)
	{
		m_scale = m_defScale * m_hitScale;
	}
	else
	{
		m_scale = m_defScale;
	}

	m_choseFlg = _choseFlg;
}

//=============================================
// 基本の処理
//=============================================

//=============================================
// その他の処理
//=============================================

//不透明度を変えて点滅させる
void ButtonBase::AlphaFlashing()
{
	m_alpha += m_alphaAdd;
	if (m_alpha < m_alphaMin)
	{
		m_alpha = m_alphaMin;
		m_alphaAdd *= -1;
	}

	if (m_alpha > m_alphaMax)
	{
		m_alpha = m_alphaMax;
		m_alphaAdd *= -1;
	}

}

//Mouseと当たっているかどうか
void ButtonBase::MouseChosen()
{

	float left = m_pos.x - (m_diameter.x / 2.0f) * m_scale;
	float right = m_pos.x + (m_diameter.x / 2.0f) * m_scale;
	float top = m_pos.y - (m_diameter.y / 2.0f) * m_scale;
	float bottom = m_pos.y + (m_diameter.y / 2.0f) * m_scale;

	float mx = MouseInfo::Instance().m_windowPos.x;
	float my = MouseInfo::Instance().m_windowPos.y;

	if (left <= mx && mx <= right &&
		top <= my && my <= bottom)
	{
		MouseInfo::Instance().SetMouseType(MouseInfo::MouseType::MouseType_HIT);
		m_choseFlg = true;
	}
	else
	{
		m_choseFlg = false;
	}

}

//ファイルから位置・大きさを読み込む
void ButtonBase::DataLoad()
{

	nlohmann::json data;
	if (!JsonUtil::LoadJson(m_filePath, data))
	{
		return;
	}

	m_pos.x = data["pos"]["x"];
	m_pos.y = data["pos"]["y"];

	m_defScale = data["size"]["m_defScale"];
	m_hitScale = data["size"]["m_hitScale"];
}
