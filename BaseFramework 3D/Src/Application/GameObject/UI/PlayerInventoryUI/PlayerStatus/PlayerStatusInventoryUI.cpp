//---- 自分のヘッダー ----
#include "PlayerStatusInventoryUI.h"										//インベントリ画面(ステータスタブ)

//---- シーン ----
#include"../../../../Scene/SceneManager.h"									//シーンの管理
#include"../../../../Scene/GameScene/GameScene.h"							//ゲームシーン

//---- プレイヤー ----
#include"../../../Character/Player/PlayerBase.h"							//プレイヤー
#include"../../../Character/Player/PlayerLV/PlayerLV.h"					//プレイヤーのレベル

//---- UI ----
#include"../../LVExpDisplay/LVExpDisplay.h"							//レベルと経験値の表示
#include"../../../../Info/GameData/Inventory.h"		//持っているアイテム1種類分の情報

//---- 武器 ----
#include"../../../Weapon/WeaponBase.h"										//武器の基底クラス

//---- 消費アイテム ----
#include"../../../Consumable/ConsumableType.h"									//消費アイテムの種類
#include"../../../Consumable/ConsumableUseController.h"							//消費アイテムの使用処理
#include"../../../../Info/ItemTexInfo/ItemTexInfo.h"					//アイテムの名前・画像情報

//---- 便利機能 ----
#include"../../../../Info/KeyInfo/KeyInfo.h"								//キー入力
#include"../../../../Info/MouseInfo/MouseInfo.h"							//マウス入力
#include"../../../../Info/NumDraw/NumDraw.h"								//数字の画像描画
#include"../../../../Info/AssetPath/AssetPath.h"		//Assetのファイルのパス
#include"../../../../Info/Constant/Constant.h"		//2つ以上のファイルで使う定数



//初期化
void PlayerStatusInventoryUI::Init()
{
	//////////////////////////////////////////////
	//プレイヤーステータス用
	if (!m_spRtTargetPack)
	{
		m_spRtTargetPack = std::make_shared<KdRenderTargetPack>();
		m_spRtTargetPack->CreateRenderTarget(1280, 720, true);
	}


	Math::Vector2 iconBasePos = { -170, 65 };
	Math::Vector2 nameBasePos = { iconBasePos.x + 70,iconBasePos.y };
	Math::Vector2 numBasePos = { nameBasePos.x + 370, iconBasePos.y };

	for (int i = 0; i < PlayerStatusInfoSize; i++)
	{
		m_playerStatusInfo[i].m_num = 0;
		m_playerStatusInfo[i].m_numPos = numBasePos;

		m_playerStatusInfo[i].m_numPos.y -= i * 65;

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

	//レベル・経験値の表示(左下)
	if (!m_spLVExpDisplay)
	{
		m_spLVExpDisplay = std::make_shared<LVExpDisplay>();
		m_spLVExpDisplay->Init();
		m_spLVExpDisplay->SetPos({ -442.0f, -150.0f });
	}

	if (!m_spStatusCamera)
	{
		m_spStatusCamera = std::make_shared<KdCamera>();
		m_spStatusCamera->SetProjectionMatrix(kStatusCamFov, kStatusCamFar, kStatusCamNear, kScreenWidth / kScreenHeight);
	}
}

//= 旧 PlayerStatusUpdate
void PlayerStatusInventoryUI::Update()
{
	m_statusCamAngleY += m_statusCamRotateSpeed * DeltaTime::Instance().GetRealDeltaTime();
	if (m_statusCamAngleY >= kDegreePerTurn)
	{
		m_statusCamAngleY -= kDegreePerTurn;
	}
}

//= 旧 PlayerStatusPreDraw
void PlayerStatusInventoryUI::PreDraw()
{
	if (!m_spRtTargetPack) { return; }
	if (!m_spStatusCamera) { return; }
	std::shared_ptr<PlayerBase> spPlayer = m_spContext->m_wpPlayer.lock();
	if (spPlayer)
	{


		// レンダーターゲットを切り替え
		SceneManager::Instance().ChangeRendertarget(m_spRtTargetPack);
		// 背景を完全透明(アルファ0)にクリアしたい場合 (UIの上にキャラだけ重ねる場合におすすめ)
		m_spRtTargetPack->ClearTexture(Math::Color(0.0f, 0.0f, 0.0f, 0.0f));
		// 1. メインシーン用のカメラ設定を退避
		const auto prevCameraCB = KdShaderManager::Instance().GetCameraCB();

		// 3. プレイヤーの中心(注視点)とカメラ行列を計算
		Math::Vector3 targetPos = spPlayer->GetPos() + Math::Vector3(0.0f, m_statusCamHeightOffset, 0.0f);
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
		spPlayer->DrawLit();
		if (std::shared_ptr<WeaponBase> spWeapon = spPlayer->GetWeapon().lock())
		{
			spWeapon->DrawLit();
		}

		KdShaderManager::Instance().m_StandardShader.EndLit();
		// レンダーターゲットを戻す
		SceneManager::Instance().UndoRenderTarget();
		// 6. メインカメラの定数バッファを復元 (メイン画面描画への影響を防止)
		KdShaderManager::Instance().WriteCBCamera(prevCameraCB.mView.Invert(), prevCameraCB.mProj);

		SceneManager::Instance().UnFogAmbient();
	}


	if (spPlayer)
	{
		//レベルと経験値(武器がなくても出す)
		std::shared_ptr<PlayerLV> spPlayerLV = spPlayer->GetPlayerLV();
		if (spPlayerLV && m_spLVExpDisplay)
		{
			m_spLVExpDisplay->SetValue(spPlayer->GetLV(), spPlayerLV->GetNowExp(), spPlayerLV->GetNextExp());
		}

		std::shared_ptr<WeaponBase>spWeapon = spPlayer->GetWeapon().lock();
		if (!spWeapon) { return; }
		for (int i = 0; i < PlayerStatusInfoSize; i++)
		{
			int num = 0;

			switch (i)
			{

			case PlayerStatusInfo_HP:
				num = spPlayer->GetNowHP();
				break;
			case PlayerStatusInfo_MP:
				num = spPlayer->GetMaxMP();
				break;
			case PlayerStatusInfo_AttackPower:
				num = spPlayer->NowAttack() + spWeapon->GetAttack();
				break;
			case PlayerStatusInfo_DefensePower:
				num = spPlayer->NowDefense();
				break;
			case PlayerStatusInfo_Speed:
				num = spPlayer->GetBaseSpeed();
				break;
			default:
				break;
			}

			m_playerStatusInfo[i].m_num = num;
		}

	}


}

//= 旧 PlayerStatusDraw
void PlayerStatusInventoryUI::DrawSprite()
{
	if (!m_spRtTargetPack) { return; }

	float scale = kModelScale;
	Math::Vector2 size = { 1280 * scale ,720 * scale };


	Math::Vector2 pos = { m_spContext->m_back1Tex2DPos.x - m_spContext->m_back1TexWidth / 2 + size.x / 2,m_spContext->m_back1Tex2DPos.y };


	KdShaderManager::Instance().m_spriteShader.DrawTex(m_spRtTargetPack->m_RTTexture, pos.x, pos.y, size.x, size.y);


	//ステータス描画
	Math::Vector2 pivot = { 0,0.5 };
	for (int i = 0; i < PlayerStatusInfoSize; i++)
	{
		Math::Color color;
		Math::Vector2 backPos = m_playerStatusInfo[i].m_namePos;
		Math::Vector2 backSize = { 380,55 };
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
		NumDraw::GetInstance().Draw(m_playerStatusInfo[i].m_num, RAligned, m_playerStatusInfo[i].m_numPos, kWhiteColor, 3, true);

		if (m_playerStatusInfo[i].m_spIconTex)
		{
			KdShaderManager::Instance().m_spriteShader.DrawTex(m_playerStatusInfo[i].m_spIconTex, m_playerStatusInfo[i].m_iconPos.x, m_playerStatusInfo[i].m_iconPos.y, nullptr, nullptr, pivot);
		}
	}

	//レベルと経験値(左下)
	if (m_spLVExpDisplay)
	{
		m_spLVExpDisplay->Draw();
	}
}
