//---- 自分のヘッダー ----
#include "ComboPreviewObject.h"		//コンボエディターのプレビュー用モデル
#include"../../../Info/AssetPath/AssetPath.h"		//Assetのファイルのパス

namespace
{
	//プレビューのカメラの視野角
	constexpr float kCameraFov = 45.0f;
	//プレビューのカメラの遠クリップ
	constexpr float kCameraFar = 100.0f;
	//プレビューのカメラの近クリップ
	constexpr float kCameraNear = 0.01f;
	//当たり判定中に武器を赤くするときの緑・青の割合
	constexpr float kHitColorGB = 0.45f;
	//刃の先の位置の初期値(持ち手からの長さ)
	constexpr float kDefaultTipLength = 0.6f;
}

//=============================================
// 基本の処理
//=============================================

// 本番の描画（Draw）より前に、プレビュー用テクスチャへ描いておく
void ComboPreviewObject::PreDraw()
{
	if (!m_spModel || m_aliveFrames <= 0) { return; }

	// 大きさが変わったらテクスチャを作り直す
	if (!m_rtPack.m_RTTexture || m_rtW != m_reqW || m_rtH != m_reqH)
	{
		m_rtW = m_reqW;
		m_rtH = m_reqH;
		m_rtPack = KdRenderTargetPack();
		m_rtPack.CreateRenderTarget(m_rtW, m_rtH, true);
	}

	// プレビュー用のカメラ（注視点のまわりを回る）
	const Math::Vector3 target = { 0.0f, m_camHeight, 0.0f };
	const Math::Matrix mCam =
		Math::Matrix::CreateTranslation(0.0f, 0.0f, -m_camDistance)
		* Math::Matrix::CreateRotationX(DirectX::XMConvertToRadians(m_camPitch))
		* Math::Matrix::CreateRotationY(DirectX::XMConvertToRadians(m_camYaw))
		* Math::Matrix::CreateTranslation(target);
	m_camera.SetProjectionMatrix(kCameraFov, kCameraFar, kCameraNear, static_cast<float>(m_rtW) / static_cast<float>(m_rtH));
	m_camera.SetCameraMatrix(mCam);

	// 描き先をプレビュー用テクスチャに変える（デストラクタ・Undo で元に戻る）
	KdRenderTargetChanger changer;
	changer.ChangeRenderTarget(m_rtPack);
	m_rtPack.ClearTexture(m_bgColor);

	m_camera.SetToShader();

	const float b = m_brightness;
	const Math::Color col = m_hitActive ? Math::Color(b, b * kHitColorGB, b * kHitColorGB, 1.0f) : Math::Color(b, b, b, 1.0f);
	const Math::Vector3 emissive = { m_emissive, m_emissive, m_emissive };

	KdShaderManager::Instance().m_StandardShader.BeginLit();
	KdShaderManager::Instance().m_StandardShader.DrawModel(*m_spModel, Math::Matrix::Identity, col, emissive);

	// 武器：手のノードの行列に、ゲームと同じ回転を掛けた位置に描く
	//  （PlayerBase の m_weaponParentMatrix = rMat * handNode->m_worldTransform * modelWorld と同じ。
	//    プレビューではモデルを原点に置いているので modelWorld は単位行列）
	if (const KdModelWork::Node* pHand = m_spModel->FindNode(m_weaponNodeName))
	{
		const Math::Matrix rMat = Math::Matrix::CreateFromYawPitchRoll(
			DirectX::XMConvertToRadians(m_weaponRot.y),
			DirectX::XMConvertToRadians(m_weaponRot.x),
			DirectX::XMConvertToRadians(m_weaponRot.z));
		const Math::Matrix weaponMat = rMat * pHand->m_worldTransform;

		if (m_spWeapon)
		{
			KdShaderManager::Instance().m_StandardShader.DrawModel(*m_spWeapon, weaponMat, col, emissive);
		}

		// 軌跡：ゲーム（Sword::Update）と同じく、切っ先の位置を毎フレーム足していく
		//  ビルボードの向きは「点を足したときのカメラ」で決まるので、プレビューのカメラを設定した後で足す
		UpdateTrail(Math::Vector3::Transform(m_tipLocal, weaponMat));
	}

	// 軌跡を描く（Sword::DrawLit と同じく Lit の中で描く）
	if (m_showTrail && m_trailActive && m_spTrail && m_spTrail->GetNumPoints() >= 2)
	{
		KdShaderManager::Instance().m_StandardShader.DrawPolygon(*m_spTrail);
	}
	KdShaderManager::Instance().m_StandardShader.EndLit();

	changer.UndoRenderTarget();

	// シェーダーのカメラをゲームのカメラに戻す
	if (auto spMainCamera = m_wpMainCamera.lock())
	{
		spMainCamera->PreDraw();
	}
}

//=============================================
// 設定
//=============================================

// 手に持たせる武器のモデル（空のパスで外す）。読み込めなければ false
// _path ... 武器モデルのパス
bool ComboPreviewObject::SetWeaponModel(const std::string& _path)
{
	m_spWeapon = nullptr;
	if (_path.empty()) { return true; }

	// ファイルがないと、モデルの読み込み（テクスチャなど）がアサートで止まるので先に確かめる
	std::error_code ec;
	if (!std::filesystem::is_regular_file(_path, ec)) { return false; }

	auto spWeapon = std::make_shared<KdModelData>();
	if (!spWeapon->Load(_path)) { return false; }

	m_spWeapon = spWeapon;

	// 軌跡を出す切っ先の位置（Sword::Init と同じく "SwordTip" ノード。なければ手から 0.6m 先）
	m_tipLocal = { 0.0f, kDefaultTipLength, 0.0f };
	if (KdModelData::Node* pTip = spWeapon->FindNode("SwordTip"))
	{
		m_tipLocal = pTip->m_localTransform.Translation();
	}
	return true;
}

// アニメーション _animeName の _time（フレーム）の姿勢にする
void ComboPreviewObject::SetPose(const std::string& _animeName, float _time)
{
	if (!m_spModel || !m_spModel->GetData()) { return; }

	// 軌跡用：段（アニメーション）が変わったら軌跡を消す。時間が動いたときだけ点を足す
	if (_animeName != m_lastPoseAnime || _time < m_lastPoseTime)
	{
		m_trailClearRequest = true;
	}
	if (_animeName != m_lastPoseAnime || _time != m_lastPoseTime)
	{
		m_poseChanged = true;
	}
	m_lastPoseAnime = _animeName;
	m_lastPoseTime = _time;

	const std::shared_ptr<KdAnimationData> spAnime = m_spModel->GetData()->GetAnimation(_animeName);
	if (!spAnime) { return; }

	const float time = std::clamp(_time, 0.0f, spAnime->m_maxLength);

	// KdAnimator::AdvanceTime と同じく、ノードごとに補間した行列を入れる
	std::vector<KdModelWork::Node>& nodes = m_spModel->WorkNodes();
	for (KdAnimationData::Node& animeNode : spAnime->m_nodes)
	{
		const int idx = animeNode.m_nodeOffset;
		if (idx < 0 || idx >= static_cast<int>(nodes.size())) { continue; }

		animeNode.Interpolate(nodes[idx].m_localTransform, time);
	}

	m_spModel->CalcNodeMatrices();
}

//=============================================
// その他の処理
//=============================================

// 切っ先の位置を軌跡に足す（時間が動いたときだけ）
// _tipPos ... 切っ先の位置(ワールド)
void ComboPreviewObject::UpdateTrail(const Math::Vector3& _tipPos)
{
	if (!m_spTrail)
	{
		// Sword::Init と同じ設定
		m_spTrail = std::make_shared<KdTrailPolygon>();
		m_spTrail->SetMaterial(kWeaponTrailTexPath);
		m_spTrail->SetPattern(KdTrailPolygon::Trail_Pattern::eBillboard);
	}

	// 軌跡が始まった・途切れたら、それまでの点を全部消す
	//（前の軌跡の最後の点と、次の軌跡の最初の点がつながらないように）
	if (m_trailActive != m_prevTrailActive)
	{
		m_trailClearRequest = true;
		m_prevTrailActive = m_trailActive;
	}

	if (m_trailClearRequest)
	{
		m_spTrail->ClearPoints();
		m_trailClearRequest = false;
	}

	// 点を足すのは、軌跡を出す区間にいて、時間が動いたときだけ
	if (m_poseChanged && m_trailActive)
	{
		m_spTrail->AddPoint(Math::Matrix::CreateTranslation(_tipPos));
	}
	m_poseChanged = false;
}
