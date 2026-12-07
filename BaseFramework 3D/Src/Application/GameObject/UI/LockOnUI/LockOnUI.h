#pragma once
#include"../UIBase.h"

class PlayerBase;
class CameraBase;

//狙っている敵の頭の上に照準を出す
class LockOnUI :public UIBase
{
public:

	//---- コンストラクタ・デストラクタ ----

	//コンストラクタ
	LockOnUI() {};

	//デストラクタ
	~LockOnUI()override {};

	//---- 基本の処理 ----

	//初期化
	void Init()override;

	//更新(照準を回す)
	void Update()override;

	//2Dの描画
	void DrawSprite()override;

	//---- 設定 ----

	//ロックオンを持っているプレイヤーをセット
	// _spPlayer ... プレイヤー
	void SetPlayer(const std::shared_ptr<PlayerBase>& _spPlayer) { m_wpPlayer = _spPlayer; }

	//画面座標に変えるためのカメラをセット
	// _spCamera ... カメラ
	void SetCamera(const std::shared_ptr<CameraBase>& _spCamera) { m_wpCamera = _spCamera; }

private:

	//---- メンバ変数 ----

	//ロックオンを持っているプレイヤー
	std::weak_ptr<PlayerBase> m_wpPlayer;

	//画面座標に変えるためのカメラ
	std::weak_ptr<CameraBase> m_wpCamera;

	//照準の画像
	std::shared_ptr<KdTexture> m_spReticleTex;

	//照準を回す角度(度)
	float m_rot = 0.0f;

	//1秒に何度回すか
	const float UARotSpeed = 90.0f;
};
