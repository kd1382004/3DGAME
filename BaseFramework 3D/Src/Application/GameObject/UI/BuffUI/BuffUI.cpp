//---- 自分のヘッダー ----
#include "BuffUI.h"															//バフの表示

//---- プレイヤー ----
#include"../../Character/Player/PlayerBase.h"								//プレイヤー
#include"../../Character/Player/PlayerBuffManager/PlayerBuffManager.h"		//プレイヤーのバフ管理

//---- 消費アイテム ----
#include"../../../Info/ItemTexInfo/ItemTexInfo.h"						//アイテムの名前・画像情報

//初期化
void BuffUI::Init()
{
	if (!m_spBuffTex)
	{
		m_spBuffTex = std::make_shared<KdTexture>();
		m_spBuffTex->Load("Asset/Textures/GameUI/Buff/Buff.png");


		m_iconSize = { (float)m_spBuffTex->GetHeight() * 2,(float)m_spBuffTex->GetHeight() * 2 };
	}
}

//描画前の処理
void BuffUI::PreDraw()
{
	m_consumableBuffUIInfoList.clear();

	std::shared_ptr<PlayerBase>spPlayer = m_wpPlayer.lock();
	if (!spPlayer) { return; }

	std::shared_ptr<PlayerBuffManager>spPlayerBuffManager = spPlayer->GetPlayerBuffManager();


	if (!spPlayerBuffManager) { return; }

	int i = 0;
	for (const auto& buff : spPlayerBuffManager->GetStatusBuff())
	{
		BuffUIInfo buffUI;
		buffUI.m_ID = buff.m_ID;
		buffUI.m_angle = buff.m_nowSeconds / buff.m_maxSeconds * 360;
		buffUI.m_pos = m_2DPos;
		buffUI.m_pos.x += m_iconSize.x * i;

		m_consumableBuffUIInfoList.push_back(buffUI);
		i++;
	}

}

//2Dの描画
void BuffUI::DrawSprite()
{

	std::shared_ptr<ItemTexInfo>spConsumableTexInfo = m_wpConsumableTexInfo.lock();
	if (!spConsumableTexInfo) { return; }

	for (auto buffIcon : m_consumableBuffUIInfoList)
	{
		Math::Vector2 iconPiv = { 0.5f, 0.5f };
		KdShaderManager::Instance().m_spriteShader.DrawTex(spConsumableTexInfo->GetConsumableIcon(buffIcon.m_ID), buffIcon.m_pos.x, buffIcon.m_pos.y, m_iconSize.x, m_iconSize.y, nullptr, nullptr, iconPiv);

		Math::Vector2 needlePiv = { 0.5f, 0.0f };
		KdShaderManager::Instance().m_spriteShader.DrawTex(m_spBuffTex, buffIcon.m_pos.x, buffIcon.m_pos.y, nullptr, nullptr, needlePiv, buffIcon.m_angle);
		KdShaderManager::Instance().m_spriteShader.DrawTex(m_spBuffTex, buffIcon.m_pos.x, buffIcon.m_pos.y, nullptr, nullptr, needlePiv);
	}
}
