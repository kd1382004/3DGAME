//---- 自分のヘッダー ----
#include "PlayerLV.h"							//プレイヤーのレベル

//---- プレイヤー ----
#include"../PlayerBase.h"						//プレイヤー

//---- UI ----
#include"../../../UI/HPBar/HPBar.h"				//HPバー

//=============================================
// 設定
//=============================================

//経験値を増やして、たまったらレベルを上げる
// _gainedExp ... 手に入れた経験値量
// _player ... プレイヤーのポインター
int PlayerLV::AddExp(int _gainedExp, PlayerBase* _player)
{

	if (!_player) { return 0; }

	m_nowExperiencePoints += _gainedExp;

	bool lvUpFlg = false;	// このとき1回でもレベルが上がったか
	
	
	// 今回で何レベル上がったか
	int lvUpNum = 0;	


	while (m_nowExperiencePoints >= m_nextLVExperiencePoints)
	{
		int nowLV = _player->GetLV();
		nowLV += 1;
		lvUpNum += 1;
		m_nowExperiencePoints -= m_nextLVExperiencePoints;
		_player->SetLV(nowLV);
		CalcNextLevelExp(nowLV);
		lvUpFlg = true;
	}

	// レベルアップの光（足元）。一度に何レベル上がっても1回だけ
	if (lvUpFlg)
	{
		KdEffekseerManager::GetInstance().Play("LevelUp/LevelUp.efkefc", _player->GetPos(), 1.0f, 1.0f, false);

		// レベルアップの音
		{
			std::shared_ptr<KdSoundInstance> spSE = KdAudioManager::Instance().Play("Asset/Sound/SE/Player/LevelUp.wav", false);
			if (spSE) { spSE->SetVolume(VOLInfo::Instance().GetMSSEVol() * 1.0f); }
		}
	}


	return lvUpNum;
}

//=============================================
// その他の処理
//=============================================

//次のレベルまでの経験値を計算する
// _LV ... 今のレベル
void PlayerLV::CalcNextLevelExp(int _LV)
{
	m_nextLVExperiencePoints = 20 + _LV * 5 + _LV * _LV;
}
