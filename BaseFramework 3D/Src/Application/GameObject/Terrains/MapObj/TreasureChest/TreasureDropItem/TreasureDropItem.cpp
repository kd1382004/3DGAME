//---- 自分のヘッダー ----
#include "TreasureDropItem.h"													//宝箱から出るアイテム

//---- プレイヤー ----
#include"../../../../Character/Player/PlayerBase.h"								//プレイヤー
#include"../../../../Character/Player/PlayerInventory/PlayerInventory.h"		//プレイヤーの所持品

//---- マップオブジェクト ----
#include"../LootTableManager/LootTableManager.h"								//宝箱のドロップテーブル管理

//---- 便利機能 ----
#include"../../../../../Info/VOL/VOLInfo.h"										//音量設定
#include"../../../../../Info/DeltaTime/DeltaTime.h"								//デルタタイム
#include"../../../../../Info/Constant/Constant.h"		//2つ以上のファイルで使う定数

namespace
{
	//光の明るさが変わる速さ
	constexpr float kPulseSpeed = 6.0f;
}

//初期化
void TreasureDropItem::Init()
{
	if (!m_spDropItemModel)
	{
		m_spDropItemModel = std::make_shared<KdModelData>();
		m_spDropItemModel->Load("Asset/Models/TreasureChest/TreasureDropItem/TreasureDropItem.gltf");
	}

	m_dropStateMode = DropState::Pop;
}

//更新前の処理
void TreasureDropItem::PreUpdate()
{

}

//更新
void TreasureDropItem::Update()
{
	const float dt = DeltaTime::Instance().GetGameDeltaTime();
	m_time += dt;
	m_rotY += m_rotSpeed * dt;
	if (m_rotY >= kDegreePerTurn) { m_rotY -= kDegreePerTurn; }

	switch (m_dropStateMode)
	{
	case DropState::Pop:
		PopUpdate();
		break;
	case DropState::Float:
		FloatUpdate();
		break;
	case DropState::Attract:
		AttractUpdate();
		break;
	case DropState::Get:
		GetItem();
		break;
	default:
		break;
	}


	Math::Matrix rMat = Math::Matrix::CreateRotationY(DirectX::XMConvertToRadians(m_rotY));
	Math::Matrix tMat = Math::Matrix::CreateTranslation(m_pos);
	m_mWorld = rMat * tMat;
}

//エフェクトの描画
void TreasureDropItem::DrawEffect()
{
	if (m_spDropItemModel)
	{
		// ふわっと明滅させて光らせる
		float pulse = (sinf(m_time * kPulseSpeed) + 1.0f) * 0.5f;
		Math::Color emi = { 1.0f + pulse, 1.0f + pulse, 1.0f + pulse, 1.0f };
		KdShaderManager::Instance().m_StandardShader.DrawModel(*m_spDropItemModel, m_mWorld, emi);
	}
}

//宝箱から飛び出す
void TreasureDropItem::PopUpdate()
{
	const float dt = DeltaTime::Instance().GetGameDeltaTime();

	// 最初の1回だけ：上向きの速度 ＋ ランダムな横向きの速度
	if (!m_popInit)
	{
		m_popInit = true;
		m_startY = m_pos.y;

		static std::mt19937 mt{ std::random_device{}() };
		std::uniform_real_distribution<float> angle(0.0f, DirectX::XM_2PI);
		std::uniform_real_distribution<float> side(kPopSideRandMin, 1.0f);

		float a = angle(mt);
		float s = m_popSideSpeed * side(mt);
		m_vel = { cosf(a) * s, m_popUpSpeed, sinf(a) * s };
	}

	// 重力をかけて放物線で飛ばす
	m_vel.y -= m_gravity * dt;
	m_pos += m_vel * dt;

	// 頂点を過ぎて、止まる高さまで落ちてきたら浮遊へ
	const float stopY = m_startY + m_floatHeight;
	if (m_vel.y < 0.0f && m_pos.y <= stopY)
	{
		m_pos.y = stopY;
		m_floatBaseY = stopY;
		m_vel = Math::Vector3::Zero;
		m_floatTimer = 0.0f;
		m_dropStateMode = DropState::Float;
	}
}

//浮いて止まる
void TreasureDropItem::FloatUpdate()
{
	const float dt = DeltaTime::Instance().GetGameDeltaTime();
	m_floatTimer += dt;

	// その場でふわふわ上下
	m_pos.y = m_floatBaseY + sinf(m_floatTimer * m_bobSpeed) * m_bobHeight;

	// 少し浮いたらプレイヤーへ
	if (m_floatTimer >= m_floatTime)
	{
		m_accel = 0.0f;
		m_dropStateMode = DropState::Attract;
		m_attractStartPos = m_pos;
	}
}

//プレイヤーを追いかける処理
void TreasureDropItem::AttractUpdate()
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
		m_dropStateMode = DropState::Get;
	}


	//std::shared_ptr<PlayerBase> spPlayer = m_wpPlayer.lock();
	//if (!spPlayer) { return; }

	//const float dt = DeltaTime::Instance().GetGameDeltaTime();

	//// 足元ではなく胸あたりを狙う
	//m_playerPos = spPlayer->GetPos();
	//m_playerPos.y += m_targetHeight;

	//Math::Vector3 toPlayer = m_playerPos - m_pos;
	//float dist = toPlayer.Length();


	//// このフレームで進む距離（だんだん速く、上限あり）
	//float speed = std::min(m_speed + m_accel, m_maxSpeed) * dt;

	//// 届く距離なら入手（行き過ぎ防止）
	//if (dist <= speed || dist < m_getRadius)
	//{
	//	m_pos = m_playerPos;
	//	
	//	return;
	//}

	//toPlayer.Normalize();
	//m_pos += toPlayer * speed;

	//m_accel += m_addAccel * dt;
}

//取得
void TreasureDropItem::GetItem()
{
	std::shared_ptr<PlayerBase>spPlayer = m_wpPlayer.lock();
	if (!spPlayer) { return; }

	// 拾ったキラッ（アイテムがあった位置）
	KdEffekseerManager::GetInstance().Play("ItemGet/ItemGet.efkefc", m_pos, 1.0f, 1.0f, false);

	// 拾った音
	{
		std::shared_ptr<KdSoundInstance> spSE = KdAudioManager::Instance().Play("Asset/Sound/SE/Item/Get.wav", false);
		if (spSE) { spSE->SetVolume(VOLInfo::Instance().GetMSSEVol() * 1.0f); }
	}


	std::shared_ptr<LootTableManager>spLootTableManager = m_wpLootTableManager.lock();
	if (spLootTableManager)
	{
		// 出る個数はテーブルの dropMin〜dropMax
		int itemNum = spLootTableManager->GetRandomDropNum(m_path);
		for (int i = 0; i < itemNum; i++)
		{
			LootItem item = spLootTableManager->GetRandomLoot(m_path);

			switch (item.m_type)
			{
			case Consumable:
				spPlayer->GetPlayerInventory()->AddConsumableInventory(item.m_id);
				break;
			case Weapon:
				spPlayer->GetPlayerInventory()->AddWeaponsStrengtheningInventory(item.m_id);
				break;
			default:
				break;
			}


		}
	}

	m_isExpired = true;
}
