//---- 自分のヘッダー ----
#include "Flashlight.h"		//懐中電灯

namespace
{
	//上向きとほぼ同じ向きとみなす内積
	constexpr float kUpParallelDot = 0.99f;
	//ライトの角度から影の視野角を出すときの余裕の倍率
	constexpr float kFovMarginRate = 1.3f;
	//影の視野角の最小
	constexpr float kFovMin = 0.01f;
	//影の視野角の最大(πからひく量)
	constexpr float kFovMaxMargin = 0.05f;
	//影の近クリップ
	constexpr float kShadowNear = 0.1f;
	//ImGuiの半径の最小
	constexpr float kRadiusMin = 10.0f;
	//ImGuiの半径の最大
	constexpr float kRadiusMax = 500.0f;
	//ImGuiの角度の最小
	constexpr float kAngleMin = 5.0f;
	//ImGuiの角度の最大
	constexpr float kAngleMax = 90.0f;
}

//初期化
void Flashlight::Init()
{
	if (!m_spFlashlightModel)
	{
		m_spFlashlightModel = std::make_shared<KdModelWork>();
		m_spFlashlightModel->SetModelData("Asset/Models/Accessory/Flashlight/torch.gltf");
	}
}

//更新
void Flashlight::Update()
{

}

//更新後の処理(ライトの位置・向きを決める)
void Flashlight::PostUpdate()
{
	m_localMat =
		Math::Matrix::CreateFromYawPitchRoll(
			DirectX::XMConvertToRadians(m_flashlightconfig.m_localRot.y),
			DirectX::XMConvertToRadians(m_flashlightconfig.m_localRot.x),
			DirectX::XMConvertToRadians(m_flashlightconfig.m_localRot.z)) *
		Math::Matrix::CreateTranslation(m_flashlightconfig.m_localPos);

	// モデルは腰に完全に追従させる
	m_mWorld = m_localMat * m_accessoryParentMat;


	Math::Vector3 pos = m_mWorld.Translation();

	// ライトの向き：腰に追従させると歩くたびに大きく揺れるので、
	Math::Vector3 dir = m_flashlightconfig.m_stableLightDir ? m_ownerMat.Backward() : m_mWorld.Backward();
	dir.Normalize();

	// スポットライトの位置
	Math::Vector3 lightPos = pos;

	// スポットライトの View 行列を作成 (左手系LHを明示的に使用)
	Math::Vector3 up = Math::Vector3::Up;
	if (fabsf(dir.Dot(up)) > kUpParallelDot) { up = Math::Vector3::Forward; }
	Math::Matrix mView = DirectX::XMMatrixLookAtLH(lightPos, lightPos + dir, up);

	// 視野角（円錐全体が四角錐のシャドウマップにすっぽり収まるよう、少し広めの 1.3 倍にする）
	float fov = DirectX::XMConvertToRadians(m_flashlightconfig.m_angle * 2.0f * kFovMarginRate);
	fov = std::clamp(fov, kFovMin, DirectX::XM_PI - kFovMaxMargin);

	// Perspective 射影行列を作成 (近クリップを0.1fにして深度分解能を向上)
	Math::Matrix mProj = DirectX::XMMatrixPerspectiveFovLH(
		fov,
		1.0f,                                     // アスペクト比 1.0 (正方形テクスチャ)
		kShadowNear,                                     // 近クリップ
		m_flashlightconfig.m_radius                 // 遠クリップ (照射距離)
	);

	Math::Matrix mSpotLightVP = mView * mProj;

	// シャドウマップ用に行列を登録
	KdShaderManager::Instance().WorkAmbientController().SetSpotLightShadow(mSpotLightVP, true);

	// スポットライトを追加 (色, 照射距離, 位置, 方向, 照射角度, 明度加算)
	KdShaderManager::Instance().WorkAmbientController().AddSpotLight(
		m_flashlightconfig.m_color,			// 光の色・強度
		m_flashlightconfig.m_radius,			// 照射距離
		lightPos,                           // スポットライトの位置
		dir,                                // 前方方向
		m_flashlightconfig.m_angle,           // 照射角 
		true
	);
}

//描画の前処理
void Flashlight::PreDraw()
{

}

//影の描画
void Flashlight::GenerateDepthMapFromLight()
{
	// 懐中電灯自身のメッシュはシャドウマップに落とさない（前方を自身の影で遮るのを防ぐ）
}

//ライトありの描画
void Flashlight::DrawLit()
{
	if (!m_spFlashlightModel) { return; }
	//レンズ・文字の帯・握りの溝を光らせる(発光の倍率 1)
	KdShaderManager::Instance().m_StandardShader.DrawModel(*m_spFlashlightModel, m_mWorld, kWhiteColor, { 1.0f, 1.0f, 1.0f });
}

//光る部分の描画
void Flashlight::DrawBright()
{
	if (!m_spFlashlightModel) { return; }
	//KdShaderManager::Instance().m_StandardShader.DrawModel(*m_spFlashlightModel, m_mWorld);
}

//ライトの設定を変えるImGui
void Flashlight::DrawImGui()
{
	if (ImGui::CollapsingHeader("Flashlight"))
	{
		ImGui::ColorEdit3("Color", &m_flashlightconfig.m_color.x);

		ImGui::SliderFloat("Radius", &m_flashlightconfig.m_radius, kRadiusMin, kRadiusMax);

		ImGui::SliderFloat("Angle", &m_flashlightconfig.m_angle, kAngleMin, kAngleMax);
	}
}
