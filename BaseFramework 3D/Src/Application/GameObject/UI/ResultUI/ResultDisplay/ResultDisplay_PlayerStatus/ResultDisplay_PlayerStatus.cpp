//---- 自分のヘッダー ----
#include "ResultDisplay_PlayerStatus.h"					//リザルト画面(ステータス)

//---- シーン ----
#include"../../../../../Scene/SceneManager.h"			//シーンの管理

//---- プレイヤー ----
#include"../../../../Character/Player/PlayerBase.h"		//プレイヤー
#include"../../../../Character/Player/PlayerLV/PlayerLV.h"	//プレイヤーのレベル

//---- UI ----
#include"../../../LVExpDisplay/LVExpDisplay.h"			//レベルと経験値の表示

//---- 武器 ----
#include"../../../../Weapon/WeaponBase.h"				//武器の基底クラス

//---- 便利機能 ----
#include"../../../../../Info/NumDraw/NumDraw.h"			//数字の画像描画
#include"../../../../../Info/AssetPath/AssetPath.h"		//Assetのファイルのパス
#include"../../../../../Info/Constant/Constant.h"		//2つ以上のファイルで使う定数


//=============================================
// 基本の処理
//=============================================

//初期化
void ResultDisplay_PlayerStatus::Init()
{
	Math::Vector2 iconBasePos = { -170, 80 };
	Math::Vector2 nameBasePos = { iconBasePos.x + 70,iconBasePos.y };
	Math::Vector2 numBasePos = { nameBasePos.x + 370, iconBasePos.y };

	for (int i = 0; i < PlayerStatusInfoSize; i++)
	{
		m_playerStatusInfo[i].m_num = 0;
		m_playerStatusInfo[i].m_numPos = numBasePos;

		m_playerStatusInfo[i].m_numPos.y -= i * 70;

		m_playerStatusInfo[i].m_namePos = nameBasePos;
		m_playerStatusInfo[i].m_namePos.y = m_playerStatusInfo[i].m_numPos.y;


		m_playerStatusInfo[i].m_iconPos = iconBasePos;
		m_playerStatusInfo[i].m_iconPos.y = m_playerStatusInfo[i].m_numPos.y;

		if (!m_playerStatusInfo[i].m_spNameTex)
		{
			m_playerStatusInfo[i].m_spNameTex = std::make_shared<KdTexture>();

			std::string filePath = kPlayerStatusNameFolderPath;
			filePath += std::to_string(i) + ".png";
			m_playerStatusInfo[i].m_spNameTex->Load(filePath);
		}

		if (!m_playerStatusInfo[i].m_spIconTex)
		{
			m_playerStatusInfo[i].m_spIconTex = std::make_shared<KdTexture>();

			std::string filePath = kPlayerStatusIconFolderPath;
			filePath += std::to_string(i) + ".png";
			m_playerStatusInfo[i].m_spIconTex->Load(filePath);
		}

	}

	if (!m_spPlayerStatusInfoBackTex)
	{
		m_spPlayerStatusInfoBackTex = std::make_shared<KdTexture>();
		m_spPlayerStatusInfoBackTex->Load(kPlayerStatusBackTexPath);
	}

	if (!m_spRtTargetPack)
	{
		m_spRtTargetPack = std::make_shared<KdRenderTargetPack>();
		m_spRtTargetPack->CreateRenderTarget(1280, 720, true);
	}

	if (!m_spStatusCamera)
	{
		m_spStatusCamera = std::make_shared<KdCamera>();
		m_spStatusCamera->SetProjectionMatrix(kStatusCamFov, kStatusCamFar, kStatusCamNear, kScreenWidth / kScreenHeight);
	}


	if (!m_spPlayerModel)
	{
		m_spPlayerModel = std::make_shared<KdModelWork>();
		m_spPlayerModel->SetModelData(kPlayerModelPath);

		//アニメータの準備
		m_spAnimator = std::make_shared<KdAnimator>();
		m_spAnimator->SetAnimation(m_spPlayerModel->GetAnimation("Idle"), true);
	}


	//レベルと経験値の表示(モデルの左下)
	if (!m_spLVExpDisplay)
	{
		m_spLVExpDisplay = std::make_shared<LVExpDisplay>();
		m_spLVExpDisplay->Init();
		m_spLVExpDisplay->SetPos({ -470.0f, -150.0f });
	}

	if (!m_spStatusTitleTex)
	{
		m_spStatusTitleTex = std::make_shared<KdTexture>();
		m_spStatusTitleTex->Load("Asset/Textures/GameUI/Result/ResultDisplay_PlayerStatus/StatusTex.png");
		m_statusTitleTexPos = { 0,250 };

	}
}

//更新
void ResultDisplay_PlayerStatus::Update()
{
	if (m_spPlayerModel && m_spAnimator)
	{
		m_spAnimator->AdvanceTime(m_spPlayerModel->WorkNodes(), 100);
		m_spPlayerModel->CalcNodeMatrices();

		// 装備していた武器を右手に持たせる（PlayerBase と同じ付け方）
		if (m_spWeapon)
		{
			auto* handNode = m_spPlayerModel->FindNode("Weapon.R");
			if (handNode)
			{
				Math::Vector3 rot = { 0,0,70 };
				Math::Matrix rMat = Math::Matrix::CreateFromYawPitchRoll(
					DirectX::XMConvertToRadians(rot.y),
					DirectX::XMConvertToRadians(rot.x),
					DirectX::XMConvertToRadians(rot.z));

				m_spWeapon->SetParentMatrix(rMat * handNode->m_worldTransform * m_mWorld);

				// Sword/Dagger の Update は攻撃の当たり判定などもするので、
				// 位置の計算だけの WeaponBase::Update を呼ぶ
				m_spWeapon->WeaponBase::Update();
			}
		}
	}



	m_statusCamAngleY += m_statusCamRotateSpeed * DeltaTime::Instance().GetRealDeltaTime();
	if (m_statusCamAngleY >= kDegreePerTurn)
	{
		m_statusCamAngleY -= kDegreePerTurn;
	}
}

//描画前の処理
void ResultDisplay_PlayerStatus::PreDraw()
{
	if (!m_spRtTargetPack) { return; }
	if (!m_spStatusCamera) { return; }
	// レンダーターゲットを切り替え
	SceneManager::Instance().ChangeRendertarget(m_spRtTargetPack);
	// 背景を完全透明(アルファ0)にクリアしたい場合 (UIの上にキャラだけ重ねる場合におすすめ)
	m_spRtTargetPack->ClearTexture(Math::Color(0.0f, 0.0f, 0.0f, 0.0f));
	// 1. メインシーン用のカメラ設定を退避
	const auto prevCameraCB = KdShaderManager::Instance().GetCameraCB();

	// 3. プレイヤーの中心(注視点)とカメラ行列を計算
	Math::Vector3 targetPos = Math::Vector3(0.0f, m_statusCamHeightOffset, 0.0f);
	Math::Matrix localPos = Math::Matrix::CreateTranslation(0.0f, 0.0f, -m_statusCamDistance);
	Math::Matrix rotX = Math::Matrix::CreateRotationX(DirectX::XMConvertToRadians(m_statusCamPitch));
	Math::Matrix rotY = Math::Matrix::CreateRotationY(DirectX::XMConvertToRadians(m_statusCamAngleY));
	Math::Matrix trans = Math::Matrix::CreateTranslation(targetPos);
	// カメラのワールド行列: (距離分後ろへ移動) * (ピッチ回転) * (Y軸回転) * (注視点へ移動)
	Math::Matrix camWorld = localPos * rotX * rotY * trans;
	// 4. ステータス用カメラをシェーダーに適用
	KdShaderManager::Instance().WriteCBCamera(camWorld, m_spStatusCamera->GetProjMatrix());
	// 5. 3Dシェーダーのパスを開始してプレイヤーを描画
	KdShaderManager::Instance().m_StandardShader.BeginLit();

	//描画
	if (m_spPlayerModel)
	{
		KdShaderManager::Instance().m_StandardShader.DrawModel(*m_spPlayerModel, m_mWorld, { 2,2,2,2 });
	}

	if (m_spWeapon)
	{
		m_spWeapon->DrawLit();
	}

	KdShaderManager::Instance().m_StandardShader.EndLit();
	// レンダーターゲットを戻す
	SceneManager::Instance().UndoRenderTarget();
	// 6. メインカメラの定数バッファを復元 (メイン画面描画への影響を防止)
	KdShaderManager::Instance().WriteCBCamera(prevCameraCB.mView.Invert(), prevCameraCB.mProj);

	SceneManager::Instance().UnFogAmbient();

}

//2Dの描画
void ResultDisplay_PlayerStatus::DrawSprite()
{
	if (m_spStatusTitleTex)
	{
		KdShaderManager::Instance().m_spriteShader.DrawTex(m_spStatusTitleTex, m_statusTitleTexPos.x, m_statusTitleTexPos.y);
	}


	if (!m_spRtTargetPack) { return; }

	float scale = kModelScale;
	Math::Vector2 size = { 1280 * scale ,720 * scale };

	Math::Vector2 pos = { -250,0 };

	KdShaderManager::Instance().m_spriteShader.DrawTex(m_spRtTargetPack->m_RTTexture, pos.x, pos.y, size.x, size.y);

	//ステータス描画
	Math::Vector2 pivot = { 0,0.5 };
	for (int i = 0; i < PlayerStatusInfoSize; i++)
	{
		Math::Color color;
		Math::Vector2 backPos = m_playerStatusInfo[i].m_namePos;
		Math::Vector2 backSize = { 400,60 };
		Math::Vector2 pivot = { 0,0.5 };
		if (i % 2 == 0)
		{
			color = { 1,1,1,kNoDataAlpha };
		}
		else
		{
			color = { kNoDataGray,kNoDataGray,kNoDataGray,kNoDataAlpha };
		}

		KdShaderManager::Instance().m_spriteShader.DrawTex(m_spPlayerStatusInfoBackTex, backPos.x, backPos.y, backSize.x, backSize.y, nullptr, &color, pivot);



		if (m_playerStatusInfo[i].m_spNameTex)
		{
			KdShaderManager::Instance().m_spriteShader.DrawTex(m_playerStatusInfo[i].m_spNameTex, m_playerStatusInfo[i].m_namePos.x, m_playerStatusInfo[i].m_namePos.y, nullptr, nullptr, pivot);
		}
		NumDraw::GetInstance().Draw(m_playerStatusInfo[i].m_num, RAligned, m_playerStatusInfo[i].m_numPos, kWhiteColor, 4, true);

		if (m_playerStatusInfo[i].m_spIconTex)
		{
			KdShaderManager::Instance().m_spriteShader.DrawTex(m_playerStatusInfo[i].m_spIconTex, m_playerStatusInfo[i].m_iconPos.x, m_playerStatusInfo[i].m_iconPos.y, nullptr, nullptr, pivot);
		}
	}

	//レベルと経験値
	if (m_spLVExpDisplay)
	{
		m_spLVExpDisplay->Draw();
	}
}

//=============================================
// 設定
//=============================================

//ゲーム終了時のステータスのファイルのパスをセット(プレイヤーを読み込む)
// _path ... ファイルのパス
void ResultDisplay_PlayerStatus::SetPlayerStatusGameResultFilePath(std::string _path)
{
	m_spResultPlayer = std::make_shared<PlayerBase>();
	m_spResultPlayer->Init();
	m_spResultPlayer->LoadCharaStatus(_path);

	//レベルと経験値(このランで上がったレベルの数も)
	if (m_spLVExpDisplay)
	{
		const int LV = m_spResultPlayer->GetLV();
		int nextExp = 0;
		if (std::shared_ptr<PlayerLV> spPlayerLV = m_spResultPlayer->GetPlayerLV())
		{
			spPlayerLV->CalcNextLevelExp(LV);
			nextExp = spPlayerLV->GetNextExp();
		}
		m_spLVExpDisplay->SetValue(LV, m_spResultPlayer->GetStatusExp(), nextExp);

		//出発したときのレベルとの差
		m_spLVExpDisplay->SetLVUpNum(LV - SceneManager::Instance().GetGameResult().m_carryIn.m_LV);
	}

	RefreshStatusNum();
}

//ゲーム終了時の武器（攻撃力の計算に使う）
// _spWeapon ... 武器
void ResultDisplay_PlayerStatus::SetSpWeaponBase(std::shared_ptr<WeaponBase> _spWeapon)
{
	m_spWeapon = _spWeapon;

	RefreshStatusNum();
}

//=============================================
// その他の処理
//=============================================

//インベントリ(PlayerInventoryUI)と同じ計算で数値を更新する
void ResultDisplay_PlayerStatus::RefreshStatusNum()
{
	//PlayerInventoryUI::PlayerStatusPreDraw と同じ計算
	if (!m_spResultPlayer) { return; }
	if (!m_spWeapon) { return; }

	for (int i = 0; i < PlayerStatusInfoSize; i++)
	{
		int num = 0;

		switch (i)
		{
		case PlayerStatusInfo_HP:
			num = m_spResultPlayer->GetNowHP();
			break;
		case PlayerStatusInfo_MP:
			num = m_spResultPlayer->GetMaxMP();
			break;
		case PlayerStatusInfo_AttackPower:
			num = m_spResultPlayer->NowAttack() + m_spWeapon->GetAttack();
			break;
		case PlayerStatusInfo_DefensePower:
			num = m_spResultPlayer->NowDefense();
			break;
		case PlayerStatusInfo_Speed:
			num = m_spResultPlayer->GetBaseSpeed();
			break;
		default:
			break;
		}

		m_playerStatusInfo[i].m_num = num;
	}
}
