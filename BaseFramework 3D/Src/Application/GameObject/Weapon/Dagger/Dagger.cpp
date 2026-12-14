//---- 自分のヘッダー ----
#include "Dagger.h"									//短剣

//---- シーン ----
#include"../../../Scene/SceneManager.h"				//シーンの管理

//---- キャラクター ----
#include"../../Character/CharacterBase.h"			//キャラクターの基底クラス

//---- 武器 ----
#include"ChargeAttack/Dagger_ChargeAttack.h"		//短剣の溜め攻撃(衝撃波)

//---- 標準ライブラリ ----
#include <cmath>									//数学関数
#include"../../../Info/AssetPath/AssetPath.h"		//Assetのファイルのパス
#include"../../../Info/Constant/Constant.h"		//2つ以上のファイルで使う定数

namespace
{
	//軌跡を出し始めるアニメの割合
	constexpr double kPolyStartRate = 0.07;
	//軌跡を出し終わるアニメの割合
	constexpr double kPolyEndRate = 0.35;
	//溜め1段・強化1回で伸びる距離の割合
	constexpr double kChargeDistRate = 0.3;
	//角度の広がり
	constexpr float kSpreadAngle = 30.0f;
	//溜め攻撃でカメラを揺らす時間
	constexpr float kChargeShakeTime = 0.15f;
	//溜め攻撃でカメラを揺らす強さ
	constexpr float kChargeShakePower = 0.1f;
}

//=============================================
// 基本の処理
//=============================================

//初期化
void Dagger::Init()
{
	m_weaponStatusFilePath = kDaggerBaseStatusPath;
	m_comboFileName = "Dagger.json";   // フォルダーは持ち主（PlayerBase）が決める
	WeaponBase::Init();

	if (!m_spWeaponModel)
	{
		m_spWeaponModel = std::make_shared<KdModelWork>();
		m_spWeaponModel->SetModelData("Asset/Models/Weapon/Dagger/Rogue_Dagger.gltf");


		Math::Matrix swordtip = m_spWeaponModel->FindNode("SwordTip")->m_localTransform;
		Math::Matrix guard = m_spWeaponModel->FindNode("guard")->m_localTransform;


		m_weaponLength = (swordtip - guard).Translation().Length();
		m_tipLocalPos = swordtip.Translation();
		m_baseLocalPos = guard.Translation();
	}

	if (!m_pDebugWire)
	{
		m_pDebugWire = std::make_unique<KdDebugWireFrame>();
	}

	//軌跡(刃の先から根元まで。剣と同じ仕組み)
	InitTrail(kWeaponTrailTexPath, 20);

	m_chargeTimeMax = 3;

	if (!m_spDaggerSE)
	{
		m_spDaggerSE = KdAudioManager::Instance().Play("Asset/Sound/SE/Wepon/Dagger/Dagger.wav");
		if (m_spDaggerSE)
		{
			m_spDaggerSE->Stop();
		}
	}
	if (!m_spChargeSE)
	{
		m_spChargeSE = KdAudioManager::Instance().Play("Asset/Sound/SE/Wepon/Dagger/Charge.wav");
		if (m_spChargeSE)
		{
			m_spChargeSE->Stop();
		}
	}
	if (!m_spHitSE)
	{
		m_spHitSE = KdAudioManager::Instance().Play("Asset/Sound/SE/Wepon/Dagger/Hit.wav");
		if (m_spHitSE)
		{
			m_spHitSE->Stop();
		}
	}

	m_animePercentPolyStart = kPolyStartRate;
	m_animePercentPolyEnd = kPolyEndRate;
}

//更新
void Dagger::Update()
{
	WeaponBase::Update();
	Math::Vector3 currTipPos = Math::Vector3::Transform(m_tipLocalPos, m_weaponParentMat);
	Math::Vector3 currBasePos = Math::Vector3::Transform(m_baseLocalPos, m_weaponParentMat);
	if (!m_attackFlg)
	{
		m_isFirstFrame = true;
		AddTrailPoint(currTipPos, currBasePos);
		return;
	}

	// コンボの段の当たり判定の範囲（hitStart〜hitEnd）の外なら、判定しない
	if (!IsInComboHitWindow())
	{
		m_isFirstFrame = true;   // 範囲に入ったフレームから掃引をやり直す
		if (m_tPolyFlg) { AddTrailPoint(currTipPos, currBasePos); }
		return;
	}
	if (m_isFirstFrame)
	{
		m_prevTipPos = currTipPos;
		m_prevBasePos = currBasePos;
		m_prevWeaponParentMat = m_weaponParentMat; // 初回フレームの行列保持
		m_isFirstFrame = false;
	}
	// ----------------------------------------------------
	// m_hitBoxExtents に連動したローカル OBB の自動計算
	// ----------------------------------------------------
	// 前フレームの判定箱と今の判定箱を両方覆う OBB を、今の剣のローカル空間で作る
	Math::Vector3 minPos = m_hitBoxLocalOffset - m_hitBoxExtents;
	Math::Vector3 maxPos = m_hitBoxLocalOffset + m_hitBoxExtents;

	const Math::Matrix prevWorld = m_localMat * m_prevWeaponParentMat;
	const Math::Matrix prevToCurr = prevWorld * m_mWorld.Invert();

	for (int i = 0; i < 8; ++i)
	{
		const Math::Vector3 corner(
			m_hitBoxLocalOffset.x + ((i & 1) ? m_hitBoxExtents.x : -m_hitBoxExtents.x),
			m_hitBoxLocalOffset.y + ((i & 2) ? m_hitBoxExtents.y : -m_hitBoxExtents.y),
			m_hitBoxLocalOffset.z + ((i & 4) ? m_hitBoxExtents.z : -m_hitBoxExtents.z));

		const Math::Vector3 p = Math::Vector3::Transform(corner, prevToCurr);
		minPos = Math::Vector3::Min(minPos, p);
		maxPos = Math::Vector3::Max(maxPos, p);
	}

	DirectX::BoundingOrientedBox localOBB(
		(minPos + maxPos) * 0.5f,
		(maxPos - minPos) * 0.5f,
		DirectX::XMFLOAT4(0.0f, 0.0f, 0.0f, 1.0f));

	// ★ワールド行列をかけて進行方向に傾いた OBB に変換！
	DirectX::BoundingOrientedBox sweptOBB;
	localOBB.Transform(sweptOBB, m_mWorld);
	// OBB (isOriented = true) として BoxInfo を作成
	KdCollider::BoxInfo box(KdCollider::TypeDamage, sweptOBB);

	// ----------------------------------------------------
	// 当たり判定処理
	// ----------------------------------------------------
	for (auto& wpGameObj : m_attackHitCharacterList)
	{
		auto spGameObj = wpGameObj.lock();
		if (!spGameObj) { continue; }
		if (IsAlreadyHit(spGameObj)) { continue; }

		std::list<KdCollider::CollisionResult> results;
		if (spGameObj->Intersects(box, &results))
		{
			m_defenseIgnore = 1.0f - std::pow(kDefenseIgnoreBase, m_weaponsStrengtheningInfo[WeaponsStrengthening_DefenseIgnore].m_lv - 1);


			m_hitCharactersList.push_back(spGameObj);
			//攻撃の強化：1段階ごとに +20%(強化なしで1.0倍、Lv5で2.0倍)
			const float strengthenRate = 1.0f + m_weaponsStrengtheningInfo[WeaponsStrengthening_Attack].m_lv * kAttackUpPerLV;
			float damage = m_characterAttackPower * (m_baseWeaponStatus.m_attackPower + (m_chargeLV * kChargeAttackUp)) * strengthenRate;
			damage *= GetComboDamageRate();   // コンボの段のダメージ倍率
			Math::Vector3 dir = currTipPos - m_prevTipPos;
			if (dir.LengthSquared() < kMinLengthSq) dir = Math::Vector3::Forward;
			// 当てる前に生きていたか（とどめの判定用）
			const bool wasAlive = !spGameObj->GetIsDead();

	

			if (m_spHitSE)
			{
				m_spHitSE->SetVolume(VOLInfo::Instance().GetMSSEVol());
				m_spHitSE->Play();
			}

			// ---- エフェクト・ダメージ表示の位置を求める ----
			// 刃の根元→先端へレイを飛ばして、敵の表面に当たった点を使う
			Math::Vector3 effectPos = currTipPos;	// 当たらなかったときは刃の先端
			{
				Math::Vector3 bladeDir = currTipPos - currBasePos;
				const float bladeLen = bladeDir.Length();
				if (bladeLen > kMinLengthSq)
				{
					bladeDir /= bladeLen;

					KdCollider::RayInfo ray;
					ray.m_pos = currBasePos;
					ray.m_dir = bladeDir;
					ray.m_range = bladeLen;
					ray.m_type = KdCollider::TypeDamage;

					std::list<KdCollider::CollisionResult> rayResults;
					if (spGameObj->Intersects(ray, &rayResults) && !rayResults.empty())
					{
						effectPos = rayResults.front().m_hitPos;
					}
				}
			}

			KdEffekseerManager::GetInstance().Play("Hit/Weapon/Dagger/Hit_Dagger.efkefc", effectPos, kHitEffectSize, 1.0f, false);

			spGameObj->OnAttackHit(
				damage,
				m_baseWeaponStatus.m_knockback * GetComboKnockbackRate(),   // コンボの段のノックバック倍率
				dir,
				m_baseWeaponStatus.m_startup,
				false,
				m_defenseIgnore,
				&effectPos,	// 当たった位置
				IsComboCounter()	// ジャスト回避の反撃か(ダメージ数字を青くする)
			);

			// ヒットストップ（段・チャージ・最後の段・とどめで強弱をつける）
			const bool isKill = wasAlive && spGameObj->GetIsDead();
			float hitStopTime = CalcHitStopTime(m_chargeLV, isKill);
			DeltaTime::Instance().HitStop(hitStopTime);

			// 画面を揺らす（ヒットストップが長い段・チャージ攻撃ほど強く）
			if (std::shared_ptr<CharacterBase> spParent = m_wpParentChara.lock())
			{
				const float shakeTime = kShakeTimeBase + hitStopTime * kShakeTimePerHitStop;
				const float shakePower = hitStopTime * kShakePowerRate + m_chargeLV * kShakePowerPerCharge;
				spParent->CameraShake(shakeTime, shakePower);
			}
		}
	}

	// ----------------------------------------------------
	// デバッグワイヤー描画（ポリゴンの赤枠を表示）
	// ----------------------------------------------------
	if (m_pDebugWire)
	{
		// OBB の回転(Quaternion)と位置(Center)から行列を作成して描画
		Math::Matrix obbMat = Math::Matrix::CreateFromQuaternion(sweptOBB.Orientation) * Math::Matrix::CreateTranslation(sweptOBB.Center);
		m_pDebugWire->AddDebugBox(obbMat, sweptOBB.Extents, Math::Vector3::Zero, true, kRedColor);
	}

	// 座標および行列の更新
	m_prevTipPos = currTipPos;
	m_prevBasePos = currBasePos;
	m_prevWeaponParentMat = m_weaponParentMat;
	// トレイルポイント追加
	if (m_tPolyFlg) { AddTrailPoint(currTipPos, currBasePos); }
}

//ライトありの描画
void Dagger::DrawLit()
{
	if (!m_spWeaponModel) { return; }
	KdShaderManager::Instance().m_StandardShader.DrawModel(*m_spWeaponModel, m_mWorld);

	//軌跡は WeaponBase::DrawBright で描く(剣と同じ。ここでも描くと二重になる)

}

//=============================================
// 設定
//=============================================

//溜めている時間をセット(溜め段階のエフェクトも切り替える)
// _time ... 溜めている時間
void Dagger::SetNowChargeTime(float _time)
{
	m_chargeTime = _time;
	m_chargeTimeMaxFlg = false;

	if (m_chargeTime < m_chargeTimeMax / kChargeStepNum)
	{
		//chargeレベル0
		auto spEffect = m_wpChargeLV0Effect.lock();
		if (!spEffect || !spEffect->IsPlaying())
		{
			// 処理範囲内に戻ったら再再生
			m_wpChargeLV0Effect = KdEffekseerManager::GetInstance().Play(
				"ChargeAttack/chargeLV0.efkefc", m_mWorld.Translation(), 1.0f, 1.0f, true
			);
		}

		if (spEffect && spEffect->IsPlaying())
		{
			spEffect->SetPos(m_mWorld.Translation());
		}

		m_chargeLV = 0;
	}
	else if (m_chargeTime < m_chargeTimeMax / kChargeStepNum * 2)
	{
		//レベル0を止める
		auto spEffect0 = m_wpChargeLV0Effect.lock();
		if (spEffect0 && spEffect0->IsPlaying())
		{
			spEffect0->StopEffect();
		}


		//chargeレベル1
		auto spEffect = m_wpChargeLV1Effect.lock();
		if (!spEffect || !spEffect->IsPlaying())
		{
			// 処理範囲内に戻ったら再再生
			m_wpChargeLV1Effect = KdEffekseerManager::GetInstance().Play(
				"ChargeAttack/chargeLV1.efkefc", m_mWorld.Translation(), 1.0f, 1.0f, true
			);
		}

		if (spEffect && spEffect->IsPlaying())
		{
			spEffect->SetPos(m_mWorld.Translation());
		}

		m_chargeLV = 1;
	}
	else if (m_chargeTime < m_chargeTimeMax)
	{
		//レベル1を止める
		auto spEffect1 = m_wpChargeLV1Effect.lock();
		if (spEffect1 && spEffect1->IsPlaying())
		{
			spEffect1->StopEffect();
		}

		//chargeレベル2
		auto spEffect = m_wpChargeLV2Effect.lock();
		if (!spEffect || !spEffect->IsPlaying())
		{
			// 処理範囲内に戻ったら再再生
			m_wpChargeLV2Effect = KdEffekseerManager::GetInstance().Play(
				"ChargeAttack/chargeLV2.efkefc", m_mWorld.Translation(), 1.0f, 1.0f, true
			);
		}

		if (spEffect && spEffect->IsPlaying())
		{
			spEffect->SetPos(m_mWorld.Translation());
		}

		m_chargeLV = 2;
	}
	else
	{
		//chargeレベル2
		auto spEffect = m_wpChargeLV2Effect.lock();
		if (!spEffect || !spEffect->IsPlaying())
		{
			// 処理範囲内に戻ったら再再生
			m_wpChargeLV2Effect = KdEffekseerManager::GetInstance().Play(
				"ChargeAttack/chargeLV2.efkefc", m_mWorld.Translation(), 1.0f, 1.0f, true
			);
		}

		if (spEffect && spEffect->IsPlaying())
		{
			spEffect->SetPos(m_mWorld.Translation());
		}


		//chargeレベルMAX
		m_chargeTime = m_chargeTimeMax;

		m_chargeLV = 2;
		m_chargeTimeMaxFlg = true;
	}


	if (m_spChargeSE)
	{
		// 1. チャージ速度強化(Lv)による速度倍率に応じた基本ピッチ (log2)
		float speedRate = (m_addChargeTime > 0.0f) ? (GetAddChargeTime() / m_addChargeTime) : 1.0f;
		float basePitch = (speedRate > 0.0f) ? std::log2(speedRate) : 0.0f;

		// 2. チャージ進行度 (0.0 ～ 1.0) に応じたピッチ上昇量 (最大 +0.4f)
		float progress = (m_chargeTimeMax > 0.0f) ? (m_chargeTime / m_chargeTimeMax) : 0.0f;
		progress = std::clamp(progress, 0.0f, 1.0f);
		float progressPitch = progress * kChargePitchUp;

		// 総合ピッチ (-1.0f ～ 1.0f の範囲に制限)
		float finalPitch = std::clamp(basePitch + progressPitch, -1.0f, 1.0f);
		m_spChargeSE->SetPitch(finalPitch);

		if (!m_spChargeSE->IsPlaying())
		{
			m_spChargeSE->SetVolume(VOLInfo::Instance().GetMSSEVol());
			m_spChargeSE->Play();
		}
	}
}

//攻撃判定を出すかをセット
// _flg ... 出すか
void Dagger::SetAttackFlg(bool _flg)
{
	WeaponBase::SetAttackFlg(_flg);

	//レベル0を止める
	auto spEffect0 = m_wpChargeLV0Effect.lock();
	if (spEffect0 && spEffect0->IsPlaying())
	{
		spEffect0->StopEffect();
	}

	//レベル1を止める
	auto spEffect1 = m_wpChargeLV1Effect.lock();
	if (spEffect1 && spEffect1->IsPlaying())
	{
		spEffect1->StopEffect();
	}

	//レベル2を止める
	auto spEffect2 = m_wpChargeLV2Effect.lock();
	if (spEffect2 && spEffect2->IsPlaying())
	{
		spEffect2->StopEffect();
	}


	if (m_spDaggerSE && _flg)
	{
		m_spDaggerSE->SetVolume(VOLInfo::Instance().GetMSSEVol());
		m_spDaggerSE->Play();
	}


	if (m_spChargeSE)
	{
		m_spChargeSE->Stop();
	}
}

//=============================================
// その他の処理
//=============================================

//溜め攻撃を出す
void Dagger::ChargeAttackPlay()
{
	if (m_chargeLV > 0 && m_weaponsStrengtheningInfo[WeaponsStrengthening_Characteristic].m_lv > 0)
	{
		//チャージ攻撃：(武器倍率 + チャージ段階×0.2) × 強化倍率(1段階ごとに +20%)
		m_chargeAttackMaxDamage = m_characterAttackPower * (m_baseWeaponStatus.m_attackPower + m_chargeLV * kChargeAttackUp) * (1.0f + m_weaponsStrengtheningInfo[WeaponsStrengthening_Attack].m_lv * kAttackUpPerLV);

		std::shared_ptr<Dagger_ChargeAttack>spDagger_ChargeAttack;

		for (int i = 0; i < m_weaponsStrengtheningInfo[WeaponsStrengthening_Characteristic].m_lv; i++)
		{
			spDagger_ChargeAttack = std::make_shared<Dagger_ChargeAttack>();
			spDagger_ChargeAttack->Init();

			float maxDistanceM = m_maxDistanceM * (m_chargeLV * kChargeDistRate) + (m_weaponsStrengtheningInfo[WeaponsStrengthening_Characteristic1].m_lv * kChargeDistRate) * 10;
			float chargeAttackSpeed = m_chargeAttackSpeed * (m_chargeLV * kChargeDistRate) + (m_weaponsStrengtheningInfo[WeaponsStrengthening_Characteristic2].m_lv * kChargeDistRate);

			int hitNum = m_hitNum + (m_weaponsStrengtheningInfo[WeaponsStrengthening_Characteristic3].m_lv * 1);



			float spread = kSpreadAngle; // 角度の広がり
			float t;
			if (m_weaponsStrengtheningInfo[WeaponsStrengthening_Characteristic].m_lv - 1 == 0)
			{
				t = 0;
				spread = 0;
			}
			else
			{
				t = (float)i / (m_weaponsStrengtheningInfo[WeaponsStrengthening_Characteristic].m_lv - 1); // 0～1
			}

			float ang = m_attackAngle - spread * 0.5f + spread * t;

			spDagger_ChargeAttack->SetShockwaveStatus(hitNum, maxDistanceM, chargeAttackSpeed, m_chargeAttackMaxDamage, m_mWorld.Translation(), ang);
			spDagger_ChargeAttack->SetAttackHitCharacterList(m_attackHitCharacterList);
			spDagger_ChargeAttack->SetMapObjList(m_objList);

			if (std::shared_ptr<CharacterBase> spParent = m_wpParentChara.lock())
			{
				// 当たったときに揺らすカメラを渡す
				spDagger_ChargeAttack->SetCamera(spParent->GetCamera());

				// 撃った瞬間に画面を揺らす
				spParent->CameraShake(kChargeShakeTime, kChargeShakePower);
			}

			SceneManager::Instance().AddObject(spDagger_ChargeAttack);
		}


	}


	//レベル2を止める
	auto spEffect2 = m_wpChargeLV2Effect.lock();
	if (spEffect2 && spEffect2->IsPlaying())
	{
		spEffect2->StopEffect();
	}

}

//武器の音を止める
void Dagger::StopWeaponSE()
{
	if (m_spChargeSE)
	{
		m_spChargeSE->Stop();
	}

	if (m_spDaggerSE)
	{
		m_spDaggerSE->Stop();
	}

	//レベル0を止める
	auto spEffect0 = m_wpChargeLV0Effect.lock();
	if (spEffect0 && spEffect0->IsPlaying())
	{
		spEffect0->StopEffect();
	}

	//レベル1を止める
	auto spEffect1 = m_wpChargeLV1Effect.lock();
	if (spEffect1 && spEffect1->IsPlaying())
	{
		spEffect1->StopEffect();
	}

	//レベル2を止める
	auto spEffect2 = m_wpChargeLV2Effect.lock();
	if (spEffect2 && spEffect2->IsPlaying())
	{
		spEffect2->StopEffect();
	}
}

//=============================================
// 取得
//=============================================

//このフレームですでに当たったキャラか
// _spChara ... 調べるキャラ
//戻り値 ... 当たっていたらtrue
bool Dagger::IsAlreadyHit(const std::shared_ptr<CharacterBase>& _spChara)
{
	for (auto& wpHitChara : m_hitCharactersList)
	{
		if (auto spHitChara = wpHitChara.lock())
		{
			if (spHitChara == _spChara) return true;
		}
	}
	return false;
}
