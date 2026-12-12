//---- 自分のヘッダー ----
#include "DropExp.h"												//敵が落とす経験値の結晶

//---- プレイヤー ----
#include"../Character/Player/PlayerBase.h"							//プレイヤー

//---- 便利機能 ----
#include"../../Info/Constant/Constant.h"		//2つ以上のファイルで使う定数


//初期化
void DropExp::Init()
{
	if (!m_spExpModel)
	{
		m_spExpModel = std::make_shared<KdModelData>();
		m_spExpModel->Load("Asset/Models/DropExp/Exp.gltf");
	}

	m_dropExpState = DropExpState::Pop;
}

//更新前の処理
void DropExp::PreUpdate()
{

}

//更新
void DropExp::Update()
{
	const float dt = DeltaTime::Instance().GetGameDeltaTime();

	// くるくる回す
	m_rotY += m_rotSpeed * dt;
	if (m_rotY >= kDegreePerTurn) { m_rotY -= kDegreePerTurn; }

	switch (m_dropExpState)
	{
	case DropExpState::Pop:
		PopUpdate();
		break;
	case DropExpState::Wait:
		WaitUpdate();
		break;
	case DropExpState::Attract:
		AttractUpdate();
		break;
	case DropExpState::Get:
		GetExp();
		break;
	default:
		break;
	}

	Math::Matrix sMat = Math::Matrix::CreateScale(m_scale);
	Math::Matrix rMat = Math::Matrix::CreateRotationY(DirectX::XMConvertToRadians(m_rotY));
	Math::Matrix tMat = Math::Matrix::CreateTranslation(m_pos);
	m_mWorld = sMat * rMat * tMat;
}

//モデルの描画
void DropExp::DrawLit()
{
	//光る部分の描画(DrawBright)だけで描く(コインと同じ)
}

//エフェクトの描画
void DropExp::DrawEffect()
{

}

//光る部分の描画
void DropExp::DrawBright()
{
	if (m_spExpModel)
	{
		KdShaderManager::Instance().m_StandardShader.DrawModel(*m_spExpModel, m_mWorld);
	}
}

//飛び散る
void DropExp::PopUpdate()
{
	float dt = DeltaTime::Instance().GetGameDeltaTime();

	if (!m_popInit)
	{
		m_popInit = true;
		m_groundY = m_pos.y;

		float deg = KdRandom::GetFloat(0, 360);
		float rad = DirectX::XMConvertToRadians(deg);
		float side = m_popSideSpeed * KdRandom::GetFloat(kPopSideRandMin, 1.0f);

		m_vel.x = cos(rad) * side;
		m_vel.y = KdRandom::GetFloat(1, m_popUpSpeed);
		m_vel.z = sin(rad) * side;
	}

	m_vel.y -= m_gravity * dt;
	m_pos += m_vel * dt;



	if (m_pos.y <= m_groundY)
	{
		m_pos.y = m_groundY;
		m_dropExpState = DropExpState::Wait;
	}
}

//地面で待つ
void DropExp::WaitUpdate()
{
	float dt = DeltaTime::Instance().GetGameDeltaTime();

	m_waitTimer += dt;


	if (m_waitTimer >= m_waitTime)
	{
		m_dropExpState = DropExpState::Attract;
		m_attractStartPos = m_pos;
	}
}

//プレイヤーに吸い寄せられる
void DropExp::AttractUpdate()
{
	std::shared_ptr<PlayerBase> spPlayer = m_wpPlayer.lock();
	if (!spPlayer)
	{
		// プレイヤーがいなければ消すだけ
		m_isExpired = true;
		return;
	}

	float dt = DeltaTime::Instance().GetGameDeltaTime();
	m_attractTimer += dt;

	// 足元ではなく胸あたりを狙う
	m_playerPos = spPlayer->GetPos();
	m_playerPos.y += m_targetHeight;

	// 経過時間の割合（0～1）。距離に関係なく m_attractTime 秒で届く
	float t = std::min(m_attractTimer / m_attractTime, 1.0f);
	// 2乗して、最初はゆっくり・だんだん速く
	t = t * t;

	// スタート位置とプレイヤーの間のどこにいるかを割合で決める
	m_pos = Math::Vector3::Lerp(m_attractStartPos, m_playerPos, t);

	// 届いたら取得
	if (t >= 1.0f || (m_playerPos - m_pos).Length() < m_getRadius)
	{
		m_pos = m_playerPos;
		m_dropExpState = DropExpState::Get;
	}
}

//取得（プレイヤーの経験値に加算して消える）
void DropExp::GetExp()
{
	std::shared_ptr<PlayerBase> spPlayer = m_wpPlayer.lock();
	if (spPlayer)
	{
		// 経験値に加算(ゲージの演出・レベルアップは PlayerBase::AddExp の先で行う)
		spPlayer->AddExp(m_value);

		// 拾った音(いくつも同時に拾うので小さめ)
		std::shared_ptr<KdSoundInstance> spSE = KdAudioManager::Instance().Play("Asset/Sound/SE/Item/Exp.wav", false);
		if (spSE) { spSE->SetVolume(VOLInfo::Instance().GetMSSEVol() * 0.6f); }
	}

	m_isExpired = true;
}
