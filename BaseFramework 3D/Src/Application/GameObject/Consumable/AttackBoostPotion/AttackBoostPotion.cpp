//---- 自分のヘッダー ----
#include "AttackBoostPotion.h"												//攻撃力一時アップポーション

//---- プレイヤー ----
#include"../../Character/Player/PlayerBase.h"								//プレイヤー
#include"../../Character/Player/PlayerBuffManager/PlayerBuffManager.h"		//プレイヤーのバフ管理

namespace
{
	//攻撃力アップの割合(基礎攻撃力に対して)
	constexpr double kAttackBoostRate = 0.1;
}


//攻撃力増加(永久的)
// _ID ... 消費アイテムID
void AttackBoostPotion::UseAttackBoostPotion(int _ID)
{
	std::shared_ptr<PlayerBase>spPlayer = m_wpPlayerBase.lock();
	if (spPlayer)
	{
		int boost = spPlayer->GetAttackBase() * kAttackBoostRate;

		std::shared_ptr<PlayerBuffManager>spPlayerBuffManager = spPlayer->GetPlayerBuffManager();
		if (spPlayerBuffManager)
		{
			StatusBuff buff;
			buff.m_buffAttack += boost;
			buff.m_maxSeconds = 100;
			buff.m_nowSeconds = buff.m_maxSeconds;
			buff.m_ID = _ID;
			spPlayerBuffManager->AddStatusBuff(buff);
		}
	}
}
