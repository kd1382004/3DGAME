#pragma once

class PlayerBase;

//プレイヤーのレベル
class PlayerLV
{
public:

	//---- コンストラクタ・デストラクタ ----

	//コンストラクタ
	PlayerLV() {};

	//デストラクタ
	~PlayerLV() {};

	//---- 設定 ----

	//経験値を増やして、たまったらレベルを上げる
	// _gainedExp ... 手に入れた経験値量
	// _player ... プレイヤーのポインター
	//戻り値 ... 今回で何レベル上がったか
	int AddExp(int _gainedExp, PlayerBase* _player);

	//---- その他の処理 ----

	//次のレベルまでの経験値を計算する
	// _LV ... 今のレベル
	void CalcNextLevelExp(int _LV);


	//今の経験値の割合(次のレベルまでのうち、どれだけたまったか)
	//戻り値 ... 割合(0.0～1.0)
	float GetExpPercent() const { return (m_nextLVExperiencePoints > 0) ? (float)m_nowExperiencePoints / (float)m_nextLVExperiencePoints : 0.0f; }

private:

	//---- メンバ変数 ----

	//次のレベルまでの経験値
	int m_nextLVExperiencePoints = 10;

	//現在経験値
	int m_nowExperiencePoints =0;
};
