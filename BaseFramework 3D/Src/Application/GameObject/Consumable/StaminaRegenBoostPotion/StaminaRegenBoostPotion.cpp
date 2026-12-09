//---- 自分のヘッダー ----
#include "StaminaRegenBoostPotion.h"										//スタミナ回復量一時アップポーション

//---- プレイヤー ----
#include"../../Character/Player/PlayerBase.h"								//プレイヤー
#include"../../Character/Player/PlayerBuffManager/PlayerBuffManager.h"		//プレイヤーのバフ管理

namespace
{
	//スタミナ回復力アップの量
	constexpr float kStaminaRegenBoost = 3.0f;
	//バフが続く秒数
	constexpr float kBuffSeconds = 60.0f;
}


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
			buff.m_buffStaminaRegen = kStaminaRegenBoost;
			buff.m_maxSeconds = kBuffSeconds;
			buff.m_nowSeconds = buff.m_maxSeconds;
			buff.m_ID = _ID;
			spPlayerBuffManager->AddStatusBuff(buff);
		}
	}
}
