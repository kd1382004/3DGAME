//---- 自分のヘッダー ----
#include "LockOnUI.h"								//ロックオンの照準

//---- 使うもの ----
#include"../../Character/Player/PlayerBase.h"		//プレイヤー
#include"../../Character/Enemy/EnemyBase.h"			//敵の基底クラス
#include"../../Camera/CameraBase.h"					//カメラの基底クラス
#include"../../../Info/Constant/Constant.h"		//2つ以上のファイルで使う定数

namespace
{
	//1秒に何度回すか
	constexpr float kRotSpeed = 90.0f;
}

//=============================================
// 基本の処理
//=============================================

//初期化
void LockOnUI::Init()
{
	if (!m_spReticleTex)
	{
		m_spReticleTex = std::make_shared<KdTexture>();
		m_spReticleTex->Load("Asset/Textures/GameUI/LockOn/Reticle.png");
	}

	//ミニマップ(2)より下に描く(数字が大きいほど先に描かれ、下になる)
	m_layerPriority = 3;
}

//更新(照準を回す)
void LockOnUI::Update()
{
	m_rot += kRotSpeed * DeltaTime::Instance().GetGameDeltaTime();
	if (m_rot >= kDegreePerTurn) { m_rot -= kDegreePerTurn; }
}

//2Dの描画
void LockOnUI::DrawSprite()
{
	std::shared_ptr<PlayerBase> spPlayer = m_wpPlayer.lock();
	std::shared_ptr<CameraBase> spCamera = m_wpCamera.lock();
	if (!spPlayer || !spCamera || !m_spReticleTex) { return; }

	std::shared_ptr<EnemyBase> spTarget = spPlayer->WorkLockOn().GetTarget();
	if (!spTarget) { return; }

	//敵の頭の上(ワールド)
	Math::Vector3 worldPos = spTarget->GetPos() + Math::Vector3(0, spTarget->GetLockOnHeight(), 0);

	//ワールド → 画面(中心が 0・上がプラス。z はカメラからの奥行き)
	Math::Vector3 screenPos;
	spCamera->GetCamera()->ConvertWorldToScreenDetail(worldPos, screenPos);

	//カメラの後ろにあるときは描かない
	if (screenPos.z <= 0.0f) { return; }

	//回して、その位置に描く
	auto& sprite = KdShaderManager::Instance().m_spriteShader;
	Math::Matrix mat = Math::Matrix::CreateRotationZ(DirectX::XMConvertToRadians(m_rot))
		* Math::Matrix::CreateTranslation(screenPos.x, screenPos.y, 0);
	sprite.SetMatrix(mat);
	sprite.DrawTex(m_spReticleTex, 0, 0);
	sprite.SetMatrix(Math::Matrix::Identity);
}
