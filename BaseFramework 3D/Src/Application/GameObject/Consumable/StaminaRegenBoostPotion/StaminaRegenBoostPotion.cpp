//---- 自分のヘッダー ----
#include "StaminaRegenBoostPotion.h"										//スタミナ回復量一時アップポーション

//---- プレイヤー ----
#include"../../Character/Player/PlayerBase.h"								//プレイヤー
#include"../../Character/Player/PlayerBuffManager/PlayerBuffManager.h"		//プレイヤーのバフ管理


//スタミナ回復速度一時増加(時間制限バフ)
// _ID ... 消費アイテムID
void StaminaRegenBoostPotion::UseStaminaRegenBoostPotion(int _ID)
{
	std::shared_ptr<PlayerBase>spPlayer = m_wpPlayerBase.lock();
	if (spPlayer)
	{
		std::shared_ptr<PlayerBuffManager>spPlayerBuffManager = spPlayer->GetPlayerBuffManager();
		if (spPlayerBuffManager)
		{
			StatusBuff buff;
			buff.m_buffStaminaRegen = 3.0f;
			buff.m_maxSeconds = 60.0f;
			buff.m_nowSeconds = buff.m_maxSeconds;
			buff.m_ID = _ID;
			spPlayerBuffManager->AddStatusBuff(buff);
		}
	}
}
