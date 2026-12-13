#pragma once
#include"../UIBase.h"		//UIの基底クラス

//HPバー
class HPBar :public UIBase
{
public:

	//---- コンストラクタ・デストラクタ ----

	//コンストラクタ
	HPBar() {};

	//デストラクタ
	~HPBar()override {};

	//---- 基本の処理 ----

	//初期化
	void Init()override;

	//更新
	void Update()override;

	//描画前の処理
	void PreDraw()override;

	//2Dの描画
	void DrawSprite()override;

	//---- 設定 ----

	//パーセント(0.0f～1.0f)

	//遅れて減る演出あり
	// _percent ... HPの割合(0〜1)
	void SetHPBarTexPercent(float _percent);

	//遅れて減る演出なし
	// _percent ... HPの割合(0〜1)
	void SetHPBarTexPercentNODelayOffset(float _percent);

	//表示するかをセット
	// _flg ... 表示するか
	void SetDrawFlg(bool _flg) { m_drawFlg = _flg; }

	//大きさの倍率をセット
	// _size ... 倍率
	void SetSize(float _size) { m_size = _size; }

	//表示するレベルをセット
	// _LV ... レベル
	void SetLV(int _LV);

	//最大HPをセット(目盛りの数を決める)
	// _maxHP ... 最大HP
	void SetMaxHP(float _maxHP) { m_maxHP = _maxHP; }

	//目盛りを描くかをセット
	// _flg ... 描くならtrue
	void SetDrawMemoryFlg(bool _flg) { m_drawMemoryFlg = _flg; }

	//レベルの枠を描くかをセット(プレイヤーは LVGauge が描くので false にする)
	// _flg ... 描くならtrue
	void SetDrawLVIconFlg(bool _flg) { m_drawLVIconFlg = _flg; }

	//レベルの数字の色をセット(敵:プレイヤーより高いと赤・低いと灰色)
	// _color ... 色
	void SetLVColor(const Math::Color& _color) { m_LVColor = _color; }

	//---- 取得 ----

	//レベルの枠を描く位置(画面上)を返す
	//戻り値 ... 枠の中心の座標
	const Math::Vector2& GetLVIconPos() const { return m_HPBarIconFrameTex2DPos; }

	//レベルの枠の幅(画面上)を返す
	//戻り値 ... 幅
	float GetLVIconWidth() const { return m_HPBarIconFrameTexLength.x * m_size; }

	//---- その他の処理 ----

	//画面上の座標をセット(バーの左端の位置も計算する)
	// _pos ... 画面上の座標(バーの中心)
	void Set2DPos(const Math::Vector2& _pos);

	//消すときの処理(今は何もしない)
	void Delete();

private:

	//---- メンバ変数 ----

	//表示するか
	bool m_drawFlg = false;

	//サイズ
	float m_size = 1.0f;

	//HPバー背景
	std::shared_ptr<KdTexture>m_spHPBarBackTex = nullptr;

	//背景の描画位置
	Math::Vector2 m_HPBarBackTex2DPos = Math::Vector2::Zero;

	//画像の立て横の長さ
	Math::Vector2 m_HPBarBackTexLength = Math::Vector2::Zero;

	//画像の切り取り範囲
	Math::Rectangle m_HPBarBackTexRect;

	//HPバー本体
	std::shared_ptr<KdTexture>m_spHPBarTex = nullptr;

	//HPバーメモリ
	std::shared_ptr<KdTexture>m_spHPMemoryTex = nullptr;

	//本体の描画位置
	Math::Vector2 m_HPBarTex2DPos = Math::Vector2::Zero;

	//画像の立て横の長さ
	Math::Vector2 m_HPBarTexLength = Math::Vector2::Zero;

	//画像の切り取り範囲
	Math::Rectangle  m_HPBarTexRect;

	//色
	Math::Color  	m_HPBarTexColor = { 0.35f, 0.85f, 0.30f, 0.8f };

	//パーセント
	float m_HPBarTexPercent = 1;

	//進捗度
	float m_HPBarTexProgress = 0;

	//進捗を終わらせる秒数
	float m_HPBarDelayTexPercentDownSpeed = 1;

	//遅れて減るバーの描画位置
	Math::Vector2 m_HPBarDelayTex2DPos = Math::Vector2::Zero;

	//色
	Math::Color  m_HPBarDelayTexColor = { 0.85f, 0.2f, 0.15f, 0.8f };

	//画像の切り取り範囲
	Math::Rectangle  m_HPBarDelayTexRect;

	//パーセント
	float m_HPBarDelayTexPercent = 1;

	//アイコン用フレーム
	std::shared_ptr<KdTexture>m_spHPBarIconFrameTex = nullptr;

	//アイコン用フレームの描画位置
	Math::Vector2 m_HPBarIconFrameTex2DPos = Math::Vector2::Zero;

	//画像の立て横の長さ
	Math::Vector2 m_HPBarIconFrameTexLength = Math::Vector2::Zero;

	//画像の切り取り範囲
	Math::Rectangle m_HPBarIconFrameTexRect;

	//LV
	int m_LV = 1;

	//1目盛りあたりのHP
	const float m_hpPerScale = 100.0f;

	//最大HP(目盛りの数を決める)
	float m_maxHP = 0;

	//目盛りを描くか
	bool m_drawMemoryFlg = false;

	//レベルの枠を描くか
	bool m_drawLVIconFlg = true;

	//レベルの数字の色
	Math::Color m_LVColor = { 1.0f, 1.0f, 1.0f, 1.0f };

	//---- その他の処理 ----

	//遅れて減るバーの描画前の処理
	void HPBarDelayPreDraw();

};
