#pragma once

//レベルと経験値の表示(レベルの枠・「レベル」の文字・経験値バー・「EXP 今の量 / 次までの量」)
//ステータス画面とリザルト画面で同じ見た目を出すための部品(KdGameObject ではない。持ち主の DrawSprite から Draw を呼ぶ)
class LVExpDisplay
{
public:

	//---- コンストラクタ・デストラクタ ----

	//コンストラクタ
	LVExpDisplay() {};

	//デストラクタ
	~LVExpDisplay() {};

	//---- 基本の処理 ----

	//初期化(画像の読み込み)
	void Init();

	//2Dの描画
	void Draw();

	//---- 設定 ----

	//画面上の位置をセット(レベルの枠の中心。ほかの部品はここからの相対位置で並ぶ)
	// _framePos ... レベルの枠の中心
	void SetPos(const Math::Vector2& _framePos) { m_framePos = _framePos; }

	//表示する値をセット
	// _LV ... レベル
	// _nowExp ... 今持っている経験値
	// _nextExp ... 次のレベルまでに必要な経験値
	void SetValue(int _LV, int _nowExp, int _nextExp);

	//上がったレベルの数をセット(1以上なら「レベル」の横に「+数」を出す。リザルト用)
	// _num ... 上がったレベルの数
	void SetLVUpNum(int _num) { m_LVUpNum = std::max(0, _num); }

private:

	//---- メンバ変数 ----

	//レベルの枠(HUD と同じ画像)
	std::shared_ptr<KdTexture>m_spLVFrameTex;

	//経験値の中身(白一色。水色をかけて使う)
	std::shared_ptr<KdTexture>m_spExpFillTex;

	//バーを描く白い四角
	std::shared_ptr<KdTexture>m_spBarTex;

	//「レベル」の文字
	std::shared_ptr<KdTexture>m_spLVLabelTex;

	//「EXP」の文字
	std::shared_ptr<KdTexture>m_spExpLabelTex;

	//数字の間の「/」
	std::shared_ptr<KdTexture>m_spSlashTex;

	//上がったレベルの前の「+」
	std::shared_ptr<KdTexture>m_spPlusTex;

	//レベルの枠の中心
	Math::Vector2 m_framePos = Math::Vector2::Zero;

	//レベル
	int m_LV = 1;

	//今持っている経験値
	int m_nowExp = 0;

	//次のレベルまでに必要な経験値
	int m_nextExp = 0;

	//経験値の割合(0.0～1.0)
	float m_expPercent = 0.0f;

	//上がったレベルの数(0なら出さない)
	int m_LVUpNum = 0;

	//---- その他の処理 ----

	//レベルの枠と中身と数字を描く
	void DrawLVFrame();

	//経験値バーを描く
	void DrawExpBar();

	//「EXP 今の量 / 次までの量」を描く
	void DrawExpNum();

	//「レベル」の文字と「+上がった数」を描く
	void DrawLVLabel();
};
