//---- 自分のヘッダー ----
#include "FloorNumUI.h"								//階数の表示

//---- シーン ----
#include"../../../Scene/GameScene/GameScene.h"		//ゲームシーン

//---- 便利機能 ----
#include"../../../Info/NumDraw/NumDraw.h"			//数字の描画

//初期化
void FloorNumUI::Init()
{
	//「階層」の文字
	if (!m_spFloorTex)
	{
		m_spFloorTex = std::make_shared<KdTexture>();
		m_spFloorTex->Load("Asset/Textures/GameUI/Map/FloorTex_Trim.png");
	}

	//下線
	if (!m_spUnderlineTex)
	{
		m_spUnderlineTex = std::make_shared<KdTexture>();
		m_spUnderlineTex->Load("Asset/Textures/GameUI/Map/FloorUnderline.png");
	}

	//ミニマップ(2)より上、階の切り替えの黒い画面(-1)より下
	m_layerPriority = 1;
}

//2Dの描画
void FloorNumUI::DrawSprite()
{
	std::shared_ptr<GameScene> spGameScene = m_wpGameScene.lock();
	if (!spGameScene) { return; }

	int floor = spGameScene->GetDisplayFloor();

	//数字1文字の大きさ(画面上)
	float charW = NumDraw::GetInstance().GetCharWidth() * UANumSize;
	float charH = NumDraw::GetInstance().GetCharHeight() * UANumSize;

	//数字(左端を UAPos にそろえる)
	NumDraw::GetInstance().Draw(floor, LAligned, UAPos, { 1,1,1,1 }, UANumSize);

	int digit = static_cast<int>(std::to_string(floor).size());

	//「階層」の文字(数字の右に、数字と同じ高さで)
	int texW = 0;
	if (m_spFloorTex)
	{
		float scale = charH / m_spFloorTex->GetHeight();
		texW = static_cast<int>(m_spFloorTex->GetWidth() * scale);
		int h = static_cast<int>(m_spFloorTex->GetHeight() * scale);
		KdShaderManager::Instance().m_spriteShader.DrawTex(m_spFloorTex, static_cast<int>(UAPos.x + digit * charW + UATextGap), static_cast<int>(UAPos.y), texW, h, nullptr, &kWhiteColor, { 0, 0.5f });
	}

	//---- 下線 ----
	if (m_spUnderlineTex)
	{
		//左端 = 数字の左端(UAPos.x)から少し左。桁数に関係なく固定
		float left = UAPos.x - UALineExtend;

		//右端 = 「階」の文字の右端から少し右
		float right = UAPos.x + digit * charW + UATextGap + texW + UALineExtend;

		//高さ = 文字の下端から少し下(画面は上がプラス)
		float lineY = UAPos.y - charH * 0.5f - UALineGap;

		//文字の端から端までの長さに引き伸ばして、左端をそろえて描く
		KdShaderManager::Instance().m_spriteShader.DrawTex(m_spUnderlineTex,
			static_cast<int>(left), static_cast<int>(lineY),
			static_cast<int>(right - left), m_spUnderlineTex->GetHeight(),
			nullptr, &kWhiteColor, { 0, 0.5f });
	}
}
