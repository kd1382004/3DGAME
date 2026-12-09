//---- 自分のヘッダー ----
#include "InstantStaminaHealPotion.h"				//スタミナ回復ポーション

//---- プレイヤー ----
#include"../../Character/Player/PlayerBase.h"		//プレイヤー

namespace
{
	//回復する割合(最大スタミナに対して)
	constexpr float kStaminaHealRate = 0.1f;
}


//スタミナ即回復
void InstantStaminaHealPotion::UseInstantStaminaHeal()
{
	std::shared_ptr<PlayerBase>spPlayer = m_wpPlayerBase.lock();
	if (spPlayer)
	{
		float maxStamina = spPlayer->GetStaminaMax();
		float heal = maxStamina * kStaminaHealRate;
		spPlayer->StaminaHeal(heal);
	}
}
