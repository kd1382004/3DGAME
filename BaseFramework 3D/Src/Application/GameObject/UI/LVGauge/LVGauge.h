#pragma once
#include"../UIBase.h"		//UIの基底クラス

//プレイヤーのレベル表示(レベルの枠と数字。経験値ゲージもここに足していく)
class LVGauge :public UIBase
{
public:

	//---- コンストラクタ・デストラクタ ----

	//コンストラクタ
	LVGauge() {};

	//デストラクタ
	~LVGauge()override {};

	//---- 基本の処理 ----

	//初期化
	void Init()override;

	//更新(経験値ゲージのせり上がり・レベルアップの光)
	void Update()override;

	//2Dの描画
	void DrawSprite()override;

	//---- 設定 ----

	//表示するかをセット
	// _flg ... 表示するか
	void SetDrawFlg(bool _flg) { m_drawFlg = _flg; }

	//大きさの倍率をセット
	// _size ... 倍率
	void SetSize(float _size) { m_size = _size; }

	//右端の位置を合わせて置く(枠が横長なので、HPバーの元のレベル枠の右端にそろえて左へのばす)
	//Init と SetSize の後に呼ぶ
	// _iconCenter ... HPバーの元のレベル枠の中心
	// _iconWidth ... HPバーの元のレベル枠の幅(画面上)
	void Set2DPosByRight(const Math::Vector2& _iconCenter, float _iconWidth);

	//表示するレベルをセット
	// _LV ... レベル
	void SetLV(int _LV) { m_LV = _LV; }

	//上がったレベルの数を足す(演出の途中で次のレベルアップが来ても消えないように足していく)
	// _LVUpNum ... 今回上がったレベルの数
	void AddLVUpNum(int _LVUpNum) { m_LVUpNum += _LVUpNum; }

	//経験値の割合(行き先)をセット
	// _expPercent ... 経験値の割合(0.0～1.0)
	void SetExpPercent(float _expPercent) { m_expPercent = std::clamp(_expPercent, 0.0f, 1.0f); }

	//演出なしで、レベルと経験値の割合をすぐ合わせる(開始時・階の移動など)
	// _LV ... レベル
	// _expPercent ... 経験値の割合(0.0～1.0)
	void SetExpImmediate(int _LV, float _expPercent);

	//レベルアップの表示を出す基準の位置(HPバーの中心)をセット
	// _pos ... HPバーの中心
	void SetPopupBasePos(const Math::Vector2& _pos) { m_popupBasePos = _pos; }

	//---- その他の処理 ----

	//消すときの処理
	void Delete() { m_isExpired = true; }

private:

	//---- メンバ変数 ----

	//表示するか
	bool m_drawFlg = false;

	//サイズ
	float m_size = 1.0f;

	//レベル用フレーム
	std::shared_ptr<KdTexture>m_spLVFrameTex = nullptr;

	//枠の左に出す「LV」の文字
	std::shared_ptr<KdTexture>m_spLVTextTex = nullptr;

	//画像の立て横の長さ
	Math::Vector2 m_LVFrameTexLength = Math::Vector2::Zero;

	//画像の切り取り範囲
	Math::Rectangle m_LVFrameTexRect;

	//表示するレベル
	int m_LV = 1;

	//上がったレベル
	int m_LVUpNum = 0;
	float m_expPercent = 0.0f;	//経験値の割合(0.0～1.0)

	//---- 経験値ゲージ ----

	//水色の中身
	std::shared_ptr<KdTexture>m_spExpFillTex = nullptr;

	//中身の画像の立て横の長さ
	Math::Vector2 m_expFillTexLength = Math::Vector2::Zero;

	//中身の画像の切り取り範囲(縦を割合分だけにする)
	Math::Rectangle m_expFillTexRect;

	//中身の色(画像は白なので、この色で水色にする)
	Math::Color m_expFillColor = { 153.0f / 255.0f, 217.0f / 255.0f, 234.0f / 255.0f, 1.0f };

	//今表示している割合(0.0～1.0)
	float m_dispExpPercent = 0.0f;

	//今回のせり上がりを始めたときの割合
	float m_fillStartPercent = 0.0f;

	//今回のせり上がりの行き先の割合(レベルアップが残っているときは1.0)
	float m_fillEndPercent = 0.0f;

	//せり上がりを始めるまでの待ち時間(秒)
	float m_fillDelayTimer = 0.0f;

	//せり上がりの進行度(0.0～1.0。1.0で止まっている)
	float m_fillProgress = 1.0f;

	//レベルアップで光っている残り時間(秒)
	float m_flashTimer = 0.0f;

	//---- 定数 ----

	//せり上がる時間(秒)
	const float kExpFillTime = 0.4f;

	//上がり始めるまでの待ち(秒)
	const float kExpFillDelay = 0.12f;

	//レベルアップで光る時間(秒)
	const float kExpLevelUpFlashTime = 0.15f;

	//---- その他の処理 ----

	//次のせり上がりを始める(レベルアップが残っていれば満タンまで、なければ m_expPercent まで)
	void StartFill();

	//せり上がりの更新
	void UpdateFill();

	//レベルアップの光の更新(光り終わったらレベル+1・中身を0に戻して次へ)
	void UpdateFlash();

	//---- レベルアップの表示(HPバーの上に「LEVEL UP!」と上がった数値) ----

	//「LEVEL UP!」の文字
	std::shared_ptr<KdTexture>m_spLevelUpTex = nullptr;

	//数値の前の「+」
	std::shared_ptr<KdTexture>m_spPlusTex = nullptr;

	//上がる数値の数(HP・攻撃力・防御力)
	static constexpr int kLVUpStatusNum = 3;

	//上がる数値のアイコン(HP・攻撃力・防御力。ステータス画面と同じ画像)
	std::shared_ptr<KdTexture>m_spLVUpIconTex[kLVUpStatusNum];

	//表示の基準の位置(HPバーの中心)
	Math::Vector2 m_popupBasePos = { 0.0f, -260.0f };

	//表示している残り時間(秒。0なら出していない)
	float m_popupTimer = 0.0f;

	//表示する時間(秒)
	const float kLevelUpPopupTime = 1.6f;

	//レベルアップの表示を始める(音も鳴らす)
	void StartLevelUpPopup();

	//レベルアップの表示を描く
	void DrawLevelUpPopup();

	//イーズアウト(最初は速く、最後はゆっくり)
	// _t ... 進行度(0.0～1.0)
	//戻り値 ... 補間の割合(0.0～1.0)
	float EaseOutCubic(float _t) const;
};
