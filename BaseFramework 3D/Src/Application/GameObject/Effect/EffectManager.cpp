//---- 自分のヘッダー ----
#include "EffectManager.h"		//エフェクトの管理

//初期化
void EffectManager::Init()
{
}

//更新前の処理
void EffectManager::PreUpdate()
{
	auto it = m_effectBaseList.begin();

	while (it != m_effectBaseList.end())
	{
		if ((*it)->IsExpired())	// IsExpired() ・・・ 無効ならtrue
		{
			// 無効なオブジェクトをリストから削除
			it = m_effectBaseList.erase(it);
		}
		else
		{
			++it;	// 次の要素へイテレータを進める
		}
	}
}

//更新
void EffectManager::Update()
{
	for (auto effect : m_effectBaseList)
	{
		effect->Update();
	}
}

//エフェクトの描画
void EffectManager::DrawEffect()
{
	for (auto effect : m_effectBaseList)
	{
		effect->DrawEffect();
	}
}

//2D描画
void EffectManager::DrawSprite()
{
	for (auto effect : m_effectBaseList)
	{
		effect->DrawSprite();
	}
}
