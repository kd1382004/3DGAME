//---- 自分のヘッダー ----
#include "InstantHealPotion.h"						//体力回復ポーション

//---- プレイヤー ----
#include"../../Character/Player/PlayerBase.h"		//プレイヤー

namespace
{
	//回復する割合(最大HPに対して)
	constexpr double kHealRate = 0.1;
}


//HP即回復
void InstantHealPotion::UseInstantHeal()
{
	std::shared_ptr<PlayerBase>spPlayer = m_wpPlayerBase.lock();
	if (spPlayer)
	{
		int maxHP = spPlayer->GetMaxHP();
		int heal = maxHP * kHealRate;
		spPlayer->HPHeal(heal);
	}
}
