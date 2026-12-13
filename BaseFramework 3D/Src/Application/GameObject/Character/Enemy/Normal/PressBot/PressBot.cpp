//---- 自分のヘッダー ----
#include "PressBot.h"							//敵(プレスボット)

//---- シーン ----
#include"../../../../../Scene/SceneManager.h"		//シーンの管理

//---- カメラ ----
#include"../../../../Camera/CameraBase.h"			//カメラの基底クラス
#include"../../../../../Info/AssetPath/AssetPath.h"		//Assetのファイルのパス
#include"../../../../../Info/Constant/Constant.h"		//2つ以上のファイルで使う定数

namespace
{
	//効果音が聞こえる距離
	constexpr float kSEDistance = 25.0f;
	//プレイヤーを追いかけ直す距離
	constexpr float kChaseResumeDist = 3.5f;
}

//=============================================
// 基本の処理
//=============================================

//初期化
void PressBot::Init()
{
	EnemyAmbush::Init();

	//体の光る溝・目などを光らせる
	m_drawEmissive = { 1.0f, 1.0f, 1.0f };
	m_wanderRadius = 50;
	m_charaDefaultStatusFilePath = GetStatusPath();
	m_patternFilePath = kPressBotAttackPatternPath;
	m_exp = 25;	//倒したときの経験値の基本の額(大型。MagmaBrute・BoneBehemoth もこの値を引き継ぐ)
	//移動アニメで足が進む速さ(歩き・走り。モデルのアニメから測った値)
	m_walkAnimeStrideSpeed = 0.71f;
	m_runAnimeStrideSpeed = 1.93f;
	if (!m_spCharaModel)
	{
		m_spCharaModel = std::make_shared<KdModelWork>();
		m_spCharaModel->SetModelData(GetModelPath());
		//アニメータの準備
		m_spAnimator = std::make_shared<KdAnimator>();
		m_spAnimator->SetAnimation(m_spCharaModel->GetAnimation(m_pressBotAnimeName.m_idleAnime), true);



		if (!m_pCollider)
		{
			//モデルの形そのままで当たり判定を取る(ゴーレムのような Col_〜 のエンプティは入っていない)
			m_pCollider = std::make_unique<KdCollider>();
			m_pCollider->RegisterCollisionShape("PressBot", m_spCharaModel, KdCollider::TypeBump | KdCollider::TypeCameraOcclusion | KdCollider::TypeDamage);
		}

		EnemyBase::Init();

		m_viewAngle = 100;

		//---------- 3D効果音(専用の音がまだないので、ゴーレムのものを仮で使う) ----------
		auto loadSE = [&](std::shared_ptr<KdSoundInstance3D>& _spSE, const std::string& _path)
			{
				if (_spSE) { return; }
				_spSE = KdAudioManager::Instance().Play3D(_path, m_pos, false);
				if (_spSE)
				{
					_spSE->Stop();
					_spSE->SetCurveDistanceScaler(kSEDistance);
				}
			};
		loadSE(m_spWalk3DSE, GetWalkSEPath());
		loadSE(m_spCrying3DSE, GetCrySEPath());
	}

	m_playerChaseDir = 3;
	m_playerChaseResumeDir = kChaseResumeDist;
	m_material = EnemyMaterial::Metal;	//ロボットなので金属のヒットエフェクトと音

	//攻撃パターン
	m_attackWaitNowMax = m_attackWaitMax;
	LoadAttackPatterns();
}

//更新
void PressBot::Update()
{

	if (m_isDead)
	{
		if (!m_spAnimator) { return; }

		// 死亡時に出しっぱなしの攻撃判定を必ず消す(再生速度も戻る)
		CancelPattern();

		if (m_spAnimator->IsAnimationEnd())
		{
			m_isExpired = true;
		}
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

	if (!m_attackFlg)
	{
		EnemyAmbush::Update();
	}

	//パターン攻撃(待ち時間・選ぶ・段を進める・攻撃ゲージ。EnemyBase)
	UpdatePatternAttack();

	//攻撃中は EnemyAmbush::Update を呼ばないので、向き直し・踏み込みをここで行列に反映する
	if (m_attackFlg)
	{
		Math::Matrix tMat = Math::Matrix::CreateTranslation(m_pos);
		Math::Matrix rMat = Math::Matrix::CreateRotationY(DirectX::XMConvertToRadians(m_angle));
		m_mWorld = rMat * tMat;

		if (m_spCrying3DSE && m_spCrying3DSE->IsPlaying())
		{
			m_spCrying3DSE->SetPos(m_pos);
		}
	}

	if (m_animeChangeFlg)
	{
		ChangeAnime();
	}

	UpdateFootstepSE();
}

//更新前の処理
void PressBot::PreUpdate()
{
	EnemyBase::PreUpdate();


	HPPosPostUpdate();
}

//解放
void PressBot::Release()
{
	//攻撃の当たり判定が残っていたら消す
	CancelPattern();

	if (m_spWalk3DSE) { m_spWalk3DSE->Stop(); m_spWalk3DSE = nullptr; }
	if (m_spCrying3DSE) { m_spCrying3DSE->Stop(); m_spCrying3DSE = nullptr; }
}

//=============================================
// その他の処理
//=============================================

// 3D足音SE更新
void PressBot::UpdateFootstepSE()
{
	// 死んでいる・攻撃中は足音を止める
	if (m_isDead || m_attackFlg)
	{
		if (m_spWalk3DSE) { m_spWalk3DSE->Stop(); }
		if (m_isDead && m_spCrying3DSE) { m_spCrying3DSE->Stop(); }
		return;
	}

	if (!m_spWalk3DSE) { return; }

	// 歩き・走りのときだけ、鳴り終わるたびに次の1歩を鳴らす
	bool isMove = (m_enemyAnimeMode == EnemyAnimeMode::EnemyAnimeMode_Walk ||
		m_enemyAnimeMode == EnemyAnimeMode::EnemyAnimeMode_Run);

	if (isMove)
	{
		m_spWalk3DSE->SetPos(m_pos);
		m_spWalk3DSE->SetVolume(VOLInfo::Instance().GetMSSEVol() * kWalkSEVolRate);
		if (!m_spWalk3DSE->IsPlaying())
		{
			m_spWalk3DSE->Play();
		}
	}
	else
	{
		m_spWalk3DSE->Stop();
	}
}

//今の状態に合わせてアニメーションを変える
void PressBot::ChangeAnime()
{
	if (!m_spAnimator) { return; }


	if (!m_isDead)
	{
		//攻撃中は変更しない
		if (m_attackFlg) { return; }
	}


	switch (m_enemyAnimeMode)
	{
	case EnemyBase::EnemyAnimeMode_Idle:
		m_spAnimator->CrossFade(m_spCharaModel->GetAnimation(m_pressBotAnimeName.m_idleAnime), kAnimeBlendTime, true);
		break;
	case EnemyBase::EnemyAnimeMode_Walk:
		m_spAnimator->CrossFade(m_spCharaModel->GetAnimation(m_pressBotAnimeName.m_walkAnime), kAnimeBlendTime, true);
		break;
	case EnemyBase::EnemyAnimeMode_Run:
		m_spAnimator->CrossFade(m_spCharaModel->GetAnimation(m_pressBotAnimeName.m_dashAnime), kAnimeBlendTime, true);
		break;
	case EnemyBase::EnemyAnimeMode_Attack:
		//攻撃のアニメは段を始めるとき(EnemyBase::StartStep)に切り替える
		break;
	case EnemyBase::EnemyAnimeMode_Die:
		m_spAnimator->CrossFade(m_spCharaModel->GetAnimation(m_pressBotAnimeName.m_dieAnime), kAnimeBlendTime, false);
		break;
	default:
		break;
	}

	m_animeChangeFlg = false;
}

//パターンを始めたときの処理(うなり音)
void PressBot::OnPatternStart()
{
	// 攻撃を始めるときのうなり声
	if (m_spCrying3DSE)
	{
		m_spCrying3DSE->SetPos(m_pos);
		m_spCrying3DSE->SetVolume(VOLInfo::Instance().GetMSSEVol());
		m_spCrying3DSE->Play(false);
	}
}
