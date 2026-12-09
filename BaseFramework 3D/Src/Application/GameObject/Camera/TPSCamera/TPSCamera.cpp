//---- 自分のヘッダー ----
#include "TPSCamera.h"		//三人称カメラ

namespace
{
	//いつものカメラの高さ
	constexpr float kCameraDefaultHeight = 3.5f;
	//いつものカメラの後ろへの距離
	constexpr float kCameraDefaultBack = 10.0f;
	//回避中のカメラの高さ
	constexpr double kCameraEvasionHeight = 2.5;
}

//初期化
void TPSCamera::Init()
{
	// 親クラスの初期化呼び出し
	CameraBase::Init();

	// 注視点
	m_cameraDefaultPos = { 0, kCameraDefaultHeight, -kCameraDefaultBack };
	m_cameraPos = m_cameraDefaultPos;
	m_mLocalPos = Math::Matrix::CreateTranslation(m_cameraPos);


	m_cameraEvasionPos = { 0,kCameraEvasionHeight,-4 };

	m_ImGUIName = "TPSCamera";
}

//更新後の処理(三人称視点の位置を決める)
void TPSCamera::PostUpdate()
{
	CameraBase::PostUpdate();

	// ターゲットの行列(有効な場合利用する)
	Math::Matrix								targetMat = Math::Matrix::Identity;
	const std::shared_ptr<const KdGameObject>	spTarget = m_wpTarget.lock();
	if (spTarget)
	{
		targetMat = Math::Matrix::CreateTranslation(spTarget->GetPos());
	}

	// カメラの回転
	float yawBeforeMouse = m_degAng.y;
	UpdateRotateByMouse();

	//ロック中は、マウスの左右を取り消して敵の方へ回す(上下はマウスのまま)
	if (!m_wpLockOnTarget.expired())
	{
		m_degAng.y = yawBeforeMouse;
		UpdateRotateByLockOn();
	}

	m_mRotation = GetRotationMatrix();
	m_mWorld = m_mLocalPos * m_mRotation * targetMat;

	//// ↓めり込み防止の為の座標補正計算↓
	ResolveCameraOcclusion();
}
