//---- 自分のヘッダー ----
#include "TPSCamera.h"		//三人称カメラ

void TPSCamera::Init()
{
	// 親クラスの初期化呼び出し
	CameraBase::Init();

	// 注視点
	m_cameraDefaultPos = { 0, 3.5f, -10.0f };
	m_cameraPos = m_cameraDefaultPos;
	m_mLocalPos = Math::Matrix::CreateTranslation(m_cameraPos);


	m_cameraEvasionPos = { 0,2.5,-4 };

	m_ImGUIName = "TPSCamera";
}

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

	// ===== スクショ用・斜め俯瞰ビュー（'9'キーでON/OFF） =====
	// プレイヤーの斜め上から見下ろす固定カメラ。マップ俯瞰図の撮影用
	static bool s_topView = false;
	static bool s_prevKey = false;
	bool keyNow = (GetAsyncKeyState('9') & 0x8000) != 0;
	if (keyNow && !s_prevKey) { s_topView = !s_topView; }
	s_prevKey = keyNow;

	if (s_topView)
	{
		const float kPitchDeg = 65.0f;	// 見下ろし角度（90=真下、45=斜め45°）
		const float kDistance = 70.0f;	// プレイヤーからの距離（大きいほど広く写る）
		float pitchRad = DirectX::XMConvertToRadians(kPitchDeg);
		Math::Vector3 targetPos = spTarget ? spTarget->GetPos() : Math::Vector3::Zero;
		// カメラ位置＝プレイヤーから「後ろ・上」方向に距離分だけ離す
		Math::Vector3 offset(0, sinf(pitchRad) * kDistance, -cosf(pitchRad) * kDistance);
		m_mWorld = Math::Matrix::CreateFromYawPitchRoll(0, pitchRad, 0);
		m_mWorld.Translation(targetPos + offset);
		return;	// 通常のマウス回転・めり込み補正はスキップ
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
