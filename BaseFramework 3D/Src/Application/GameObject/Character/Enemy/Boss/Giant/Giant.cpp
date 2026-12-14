//---- 自分のヘッダー ----
#include "Giant.h"											//ボス(巨人)

//---- シーン ----
#include"../../../../../Scene/SceneManager.h"				//シーンの管理
#include"../../../../../Scene/GameScene/GameScene.h"		//ゲームシーン

//---- マップ ----
#include"../../../../Terrains/Map/MapManager.h"				//マップの管理・経路探索

//---- UI ----
#include"../../../../UI/HPBar/HPBar.h"						//HPバー
#include"../../../../UI/AttackGauge/AttackGauge.h"			//攻撃(溜め)ゲージ
#include"../../../../../Info/AssetPath/AssetPath.h"		//Assetのファイルのパス
#include"../../../../../Info/Constant/Constant.h"		//2つ以上のファイルで使う定数

namespace
{
	//プレイヤーを追いかけ直す距離
	constexpr float kChaseResumeDist = 4.5f;
	//効果音が聞こえる距離
	constexpr float kSEDistance = 30.0f;
}

//=============================================
// 基本の処理
//=============================================

//初期化
void Giant::Init()
{
	m_charaDefaultStatusFilePath = kGiantStatusPath;
	m_patternFilePath = kGiantAttackPatternPath;
	m_exp = 150;	//倒したときの経験値の基本の額(ボス)
	//移動アニメで足が進む速さ(歩き・走り。モデルのアニメから測った値。歩きも走りのアニメを使う)
	m_walkAnimeStrideSpeed = 8.34f;
	m_runAnimeStrideSpeed = 8.34f;
	m_rootMotionNodeName = "mixamorigHips";
	m_flinchRate = kFlinchRate;
	m_attackWaitMax = 3;
	if (!m_spCharaModel)
	{
		m_spCharaModel = std::make_shared<KdModelWork>();
		m_spCharaModel->SetModelData("Asset/Models/Character/Enemy/Boss/Giant/Giantblend.gltf");

		m_spAnimator = std::make_shared<KdAnimator>();
		m_spAnimator->SetAnimation(m_spCharaModel->GetAnimation(m_giantAnimeName.m_runAnime), true);

		m_angle = 0;

		m_loseSightDistance = 1000;

		if (!m_pCollider)
		{
			m_pCollider = std::make_unique<KdCollider>();
			m_pCollider->RegisterCollisionShape("Giant", m_spCharaModel, KdCollider::TypeBump | KdCollider::TypeCameraOcclusion | KdCollider::TypeDamage);
		}

		EnemyBase::Init();
		m_playerChaseFlg = true;
		m_attackFlg = false;
		m_playerChaseDir = 4;
		m_playerChaseResumeDir = kChaseResumeDist;

		if (!m_spRun3DSE)
		{
			m_spRun3DSE = KdAudioManager::Instance().Play3D("Asset/Sound/SE/Enemy/Giant/Walk.wav", m_pos, false);
			if (m_spRun3DSE)
			{
				m_spRun3DSE->Stop();
				m_spRun3DSE->SetCurveDistanceScaler(kSEDistance);
			}
		}
		if (!m_spCrying3DSE)
		{
			m_spCrying3DSE = KdAudioManager::Instance().Play3D("Asset/Sound/SE/Enemy/Giant/CryingSound.wav", m_pos, false);
			if (m_spCrying3DSE)
			{
				m_spCrying3DSE->Stop();
				m_spCrying3DSE->SetCurveDistanceScaler(kSEDistance);
			}
		}
	}

	//最初の攻撃までの待ち(秒)。攻撃はパターン(EnemyBase)に切り替え中
	m_attackWait = 5;
	m_attackWaitNowMax = 5;
	m_material = EnemyMaterial::Flesh;
	LoadAttackPatterns();
}

//更新前の処理
void Giant::PreUpdate()
{
	EnemyBase::PreUpdate();


}

//更新
void Giant::Update()
{

	if (m_isDead)
	{
		if (m_spRun3DSE) { m_spRun3DSE->Stop(); }
		if (m_spCrying3DSE) { m_spCrying3DSE->Stop(); }
		if (!m_spAnimator) { return; }
		CancelPattern();
		EnemyAnimeModeUpdate();
		if (m_spAnimator->IsAnimationEnd())
		{
			std::shared_ptr<GameScene>spGameScene = m_wpGameScene.lock();
			std::shared_ptr<MapManager>spMapManager = m_wpMapManager.lock();
			if (spGameScene && spMapManager)
			{
				Math::Vector3 nextPos = spMapManager->GetNextWarpGatePos();
				Math::Vector3 escapePos = spMapManager->GetEscapeWarpGatePos();


				spGameScene->WarpGateInit(nextPos, escapePos);
				m_isExpired = true;
			}
		
		}
		return;
	}
	else
	{
		if (m_playerChaseFlg && !m_attackFlg)
		{
			m_moveVec = m_playerPos - m_pos;
			m_moveVec.y = 0;
			m_moveVec.Normalize();
		}
	}

	//プレイヤー追跡(攻撃中は止まる)
	if (m_playerChaseFlg && !m_attackFlg)
	{
		PlayerChase();
	}

	//角度更新
	AngleUpdate();

	//アニメーション更新
	EnemyAnimeModeUpdate();


	//重力更新
	ApplyGravity();

	//パターン攻撃(待ち時間・選ぶ・段を進める・攻撃ゲージ。EnemyBase)
	UpdatePatternAttack();

	//3D足音
	UpdateFootstepSE();

	//座標行列を作る
	Math::Matrix tMat = Math::Matrix::CreateTranslation(m_pos);
	//回転行列
	Math::Matrix rMat = Math::Matrix::CreateRotationY(DirectX::XMConvertToRadians(m_angle));
	//行列の合成(S * R * T)
	m_mWorld = rMat * tMat;
}

//更新後の処理
void Giant::PostUpdate()
{
	CharacterBase::PostUpdate();
	ChangeAnime();
}

//描画前の処理
void Giant::PreDraw()
{
	EnemyBase::PreDraw();
	std::shared_ptr<HPBar>spHPBar = m_wpHPBar.lock();
	if (spHPBar)
	{
		Math::Vector2 pos = { 0,300 };
		spHPBar->Set2DPos(pos);
		spHPBar->SetSize(3);
		spHPBar->SetDrawFlg(true);
	}


	std::shared_ptr<AttackGauge>spAttackGauge = m_wpAttackGauge.lock();
	if (spAttackGauge)
	{
		Math::Vector2 pos = { 0,250 };
		spAttackGauge->Set2DPos(pos);
		spAttackGauge->SetSize(3);
		spAttackGauge->SetDrawFlg(true);
	}
}

//影の描画
void Giant::GenerateDepthMapFromLight()
{
	if (m_spCharaModel)
	{
		KdShaderManager::Instance().m_StandardShader.DrawModel(*m_spCharaModel, m_mWorld);
	}
}

//ライトありの描画
void Giant::DrawLit()
{
	if (m_spCharaModel)
	{

		EffectShaderManager::Instance().WriteCBCircleEffectEnable(false);
		EffectShaderManager::Instance().WriteCBBoxEffectEnable(false);

		//モデルが暗すぎるため無理やり明るく
		Math::Color color = { 5,5,5,1 };
		KdShaderManager::Instance().m_StandardShader.DrawModel(*m_spCharaModel, m_mWorld, GetHitFlashColor(color));


		EffectShaderManager::Instance().WriteCBCircleEffectEnable(true);
		EffectShaderManager::Instance().WriteCBBoxEffectEnable(true);


	}
}

//=============================================
// その他の処理
//=============================================

//攻撃をくらった処理
// _damage ... ダメージ量
// _knockbackDistance ... ふっとばし距離
// _knockbackDir ... ふっとばし方向
// _hitStunTime ... のけぞり時間
// _isCritical ... クリティカルかどうか
// _ignoreRate ... 防御無視
// _hitPos ... 当たった位置(ダメージ数字を出す場所。nullptrなら頭の上)
// _isCounter ... ジャスト回避の反撃コンボの攻撃か(ダメージ数字を青くする)
void Giant::OnAttackHit(float _damage, float _knockbackDistance, const Math::Vector3& _knockbackDir, float _hitStunTime, bool _isCritical, float _ignoreRate, const Math::Vector3* _hitPos, bool _isCounter)
{
	//ダメージ・ひるみ・質感ごとのヒットエフェクトと音(EnemyBase)
	EnemyBase::OnAttackHit(_damage, _knockbackDistance, _knockbackDir, _hitStunTime, _isCritical, _ignoreRate, _hitPos, _isCounter);
}

//=============================================
// 基本の処理
//=============================================

//解放
void Giant::Release()
{
	EnemyBase::Release();

	if (m_spRun3DSE)
	{
		m_spRun3DSE->Stop();
		m_spRun3DSE = nullptr;
	}
	if (m_spCrying3DSE)
	{
		m_spCrying3DSE->Stop();
		m_spCrying3DSE = nullptr;
	}

	//倒した数は EnemyBase::SetDead で数えているので、ここでは数えない(2回数えないように)
}

//=============================================
// 取得
//=============================================

//ノード名を入れる
// _nodeName ... ノード名
Math::Matrix Giant::GetBoneWorldMatrix(std::string _nodeName)
{

	if (!m_spCharaModel) { return Math::Matrix::Identity; }

	auto* handNode = m_spCharaModel->FindNode(_nodeName);
	Math::Matrix handWorld;
	if (handNode)
	{
		handWorld = handNode->m_worldTransform * m_mWorld;
	}

	return handWorld;
}

//=============================================
// その他の処理
//=============================================

//今の状態に合わせてアニメーションを変える
void Giant::ChangeAnime()
{
	if (!m_spAnimator) { return; }
	if (!m_animeChangeFlg) { return; }

	//攻撃中は変更しない
	if (m_attackFlg && !m_isDead) { return; }

	switch (m_enemyAnimeMode)
	{
	case EnemyBase::EnemyAnimeMode_Idle:
		m_spAnimator->CrossFade(m_spCharaModel->GetAnimation(m_giantAnimeName.m_idleAnime), kAnimeBlendTime, true);
		break;
	case EnemyBase::EnemyAnimeMode_Walk:
	case EnemyBase::EnemyAnimeMode_Run:
		m_spAnimator->CrossFade(m_spCharaModel->GetAnimation(m_giantAnimeName.m_runAnime), kAnimeBlendTime, true);
		break;
	case EnemyBase::EnemyAnimeMode_Attack:
		//攻撃のアニメは段を始めるとき(EnemyBase::StartStep)に切り替える
		break;
	case EnemyBase::EnemyAnimeMode_Die:
		m_spAnimator->CrossFade(m_spCharaModel->GetAnimation(m_giantAnimeName.m_dieAnime), kAnimeBlendTime, false);
		break;
	default:
		break;
	}

	m_animeChangeFlg = false;
}

// 3D足音SE更新
void Giant::UpdateFootstepSE()
{
	if (m_isDead || m_attackFlg || !m_playerChaseFlg)
	{
		if (m_spRun3DSE) { m_spRun3DSE->Stop(); }
		return;
	}

	float seVol = VOLInfo::Instance().GetMSSEVol();

	if (m_spRun3DSE)
	{
		m_spRun3DSE->SetPos(m_pos);
		m_spRun3DSE->SetVolume(seVol);
		if (!m_spRun3DSE->IsPlaying())
		{
			m_spRun3DSE->Play();
		}
	}
}
