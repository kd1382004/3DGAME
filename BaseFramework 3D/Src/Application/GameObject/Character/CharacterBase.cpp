//---- 自分のヘッダー ----
#include "CharacterBase.h"						//キャラクターの基底クラス

//---- カメラ ----
#include"../Camera/CameraBase.h"				//カメラの基底クラス

//---- UI ----
#include"../UI/HPBar/HPBar.h"					//HPバー
#include"../UI/UIManager.h"						//UIの管理
#include"../UI/HitDamage/HitDamage.h"			//ダメージ数字の表示
#include"../UI/StaminaGauge/StaminaGauge.h"		//スタミナゲージ

//---- 便利機能 ----
#include"../../Info/DeltaTime/DeltaTime.h"		//デルタタイム
#include"../../Info/Constant/Constant.h"		//2つ以上のファイルで使う定数

namespace
{
	//ステータスの入力で1回に増える量
	constexpr float kStatusInputStep = 0.1f;
	//速度の入力で1回に増える量
	constexpr float kSpeedInputStep = 0.01f;
	//ダメージの数字を出す高さ
	constexpr float kDamageNumHeight = 2.5f;
	//防御の計算の基準の値
	constexpr float kDefenseBase = 100.0f;
	//向きを変える速さ
	constexpr float kTurnSpeed = 10.0f;
	//動いたとみなす最小の距離
	constexpr float kMinMoveDist = 0.00001f;
	//胴体の横のレイを出す位置の割合(半径に対して)
	constexpr float kSideRayRate = 0.8f;
	//1回で動いたとみなす横の距離の最大(ワープで上の階まで行かないように)
	constexpr float kMaxMoveXZ = 2.0f;
}

//=============================================
// 基本の処理
//=============================================

//初期化
void CharacterBase::Init()
{

}

//更新
void CharacterBase::Update()
{
	UpdateKnockback();
}

//更新後の処理
void CharacterBase::PostUpdate()
{
	UpdateHitFlash();
	CollisionUpdate();
}

//影の描画
void CharacterBase::GenerateDepthMapFromLight()
{

	if (!m_isInView) { return; }
	if (m_spCharaModel)
	{
		KdShaderManager::Instance().m_StandardShader.DrawModel(*m_spCharaModel, m_mWorld);
	}
}

//ライトありの描画
void CharacterBase::DrawLit()
{
	if (!m_isInView) { return; }
	if (m_spCharaModel)
	{
		EffectShaderManager::Instance().WriteCBCircleEffectEnable(false);
		EffectShaderManager::Instance().WriteCBBoxEffectEnable(false);
		KdShaderManager::Instance().m_StandardShader.DrawModel(*m_spCharaModel, m_mWorld, GetHitFlashColor(kWhiteColor), m_drawEmissive);
		EffectShaderManager::Instance().WriteCBCircleEffectEnable(true);
		EffectShaderManager::Instance().WriteCBBoxEffectEnable(true);
	}
}

//ヒットフラッシュの残り時間を減らす
void CharacterBase::UpdateHitFlash()
{
	if (m_hitFlashTimer <= 0.0f) { return; }

	//ゲーム内の時間で減らす(ヒットストップ中は止まって、光ったままになる)
	m_hitFlashTimer -= DeltaTime::Instance().GetGameDeltaTime();
	if (m_hitFlashTimer < 0.0f)
	{
		m_hitFlashTimer = 0.0f;
	}
}

//ヒットフラッシュを掛けた描画の色を返す
// _baseColor ... 普段の描画の色
//戻り値 ... 描画に使う色
Math::Color CharacterBase::GetHitFlashColor(const Math::Color& _baseColor) const
{
	if (m_hitFlashTimer <= 0.0f || m_hitFlashTime <= 0.0f) { return _baseColor; }

	//1(当たった瞬間) → 0(光り終わり)
	const float t = m_hitFlashTimer / m_hitFlashTime;

	//最初は強く、すっと消える
	const float rate = 1.0f + m_hitFlashPower * t * t;

	return Math::Color(_baseColor.x * rate, _baseColor.y * rate, _baseColor.z * rate, _baseColor.w);
}


//ステータスを編集するImGui
void CharacterBase::ImGUI()
{
	std::string windowName = m_statusEditorName + " : Status";
	if (ImGui::Begin(windowName.c_str(), nullptr, ImGuiWindowFlags_MenuBar))
	{
		if (ImGui::BeginMenuBar()) {
			if (ImGui::BeginMenu(U8("メニュー")))
			{
				ImGui::EndMenu();
			}
			ImGui::EndMenuBar();
		}



		if (ImGui::TreeNode(U8("HP")))
		{
			ImGui::InputFloat(U8("基礎HP"), &m_status.m_HP.m_baseHP, kStatusInputStep, 1.0f, "%.2f");
			ImGui::TreePop();
		}

		if (ImGui::TreeNode(U8("Attck")))
		{
			ImGui::InputFloat(U8("基礎Attck"), &m_status.m_attack.m_baseAttackPower, kStatusInputStep, 1.0f, "%.2f");
			ImGui::TreePop();
		}

		if (ImGui::TreeNode(U8("Defense")))
		{
			ImGui::InputFloat(U8("基礎Defense"), &m_status.m_defense.m_baseDefensePower, kStatusInputStep, 1.0f, "%.2f");
			ImGui::TreePop();
		}

		if (ImGui::TreeNode(U8("MoveSpeed")))
		{
			ImGui::InputFloat(U8("基礎MoveSpeed"), &m_status.m_moveSpeed.m_baseSpeed, kSpeedInputStep, 1.0f, "%.2f");
			ImGui::InputFloat(U8("歩くときに足す値"), &m_status.m_moveSpeed.m_walkMovePower, kSpeedInputStep, 1.0f, "%.2f");
			ImGui::Text(U8("歩く速度 : %f\n"), m_status.m_moveSpeed.m_baseSpeed + m_status.m_moveSpeed.m_walkMovePower);



			ImGui::InputFloat(U8("走るときに足す値"), &m_status.m_moveSpeed.m_runMovePower, kSpeedInputStep, 1.0f, "%.2f");
			ImGui::Text(U8("走る速度 : %f\n"), m_status.m_moveSpeed.m_baseSpeed + m_status.m_moveSpeed.m_runMovePower);
			ImGui::TreePop();
		}



		if (ImGui::Button(U8("保存")))
		{
			SaveCharaStatus(m_charaDefaultStatusFilePath);
		}
	}

	ImGui::End();
}

//=============================================
// 設定
//=============================================

//UIの管理にHPバーなどを登録する
// _spUIManager ... UIの管理
void CharacterBase::AddUIList(std::shared_ptr<UIManager> _spUIManager)
{

}

//死んだときの処理
void CharacterBase::SetDead()
{

}

// スタミナ量増加（最大スタミナ永続増加）
// _boost ... 増やす量
void CharacterBase::AddMaxStamina(float _boost)
{
	m_status.m_stamina.m_staminaMax += _boost;

	std::shared_ptr<StaminaGauge>spStaminaGauge = m_wpStaminaGauge.lock();
	if (spStaminaGauge)
	{
		spStaminaGauge->SetStaminaBarTexPercent(m_status.m_stamina.m_staminaNow / m_status.m_stamina.m_staminaMax);
		spStaminaGauge->SetMaxStamina(m_status.m_stamina.m_staminaMax);
	}
}



//=============================================
// その他の処理
//=============================================

// _filePath ... ファイルパスを書く
void CharacterBase::LoadCharaStatus(std::string _filePath)
{
	Status status;

	std::ifstream ifs(_filePath);
	if (!ifs.is_open())
	{
		KdDebugGUI::Instance().AddLog(U8("[Error] ステータスファイルが見つかりません : %s\n"), _filePath.c_str());
		return;
	}

	nlohmann::json data = nlohmann::json::parse(ifs, nullptr, false);

	if (data.is_discarded())
	{
		KdDebugGUI::Instance().AddLog(U8("[Error] ステータスファイルの読み込みに失敗しました : %s\n"), _filePath.c_str());
		return;
	}

	auto getFloat = [&](const nlohmann::json& _j, const char* _key, float _def = 0.0f)
		{
			if (_j.contains(_key) && _j[_key].is_number())
				return _j[_key].get<float>();
			return _def;
		};

	/////////////////////
	
	// HP
	//基礎
	status.m_HP.m_baseHP = getFloat(data["HP"], "baseHP");
	//最大
	status.m_HP.m_maxHP = getFloat(data["HP"], "maxHP", status.m_HP.m_baseHP);
	//現体力
	status.m_HP.m_nowHP = getFloat(data["HP"], "nowHP", status.m_HP.m_maxHP);

	/////////////////////


	/////////////////////
	// 攻撃力
	//基礎
	status.m_attack.m_baseAttackPower = getFloat(data["attck"], "baseAttckPowe");

	//増加攻撃力
	status.m_attack.m_addAttack = getFloat(data["attck"], "addAttack");
	/////////////////////

	/////////////////////
	// 防御力
	status.m_defense.m_baseDefensePower = getFloat(data["defense"], "baseDefensePowe");

	//増加防御力
	status.m_defense.m_addDefense = getFloat(data["defense"], "addDefense");
	/////////////////////


	// 移動速度
	status.m_moveSpeed.m_baseSpeed = getFloat(data["moveSpeed"], "baseSpeed");
	status.m_moveSpeed.m_walkMovePower = getFloat(data["moveSpeed"], "walkMovePowe");
	status.m_moveSpeed.m_runMovePower = getFloat(data["moveSpeed"], "runMovePowe");

	// スタミナ
	//最大
	status.m_stamina.m_staminaMax = getFloat(data["stamina"], "staminaMax");
	//現スタミナ（無ければ最大値）
	status.m_stamina.m_staminaNow = getFloat(data["stamina"], "staminaNow", status.m_stamina.m_staminaMax);
	//ダッシュ時の消費量(毎秒)
	status.m_stamina.m_dashStaminaDrainPerSec = getFloat(data["stamina"], "dashStaminaDrainPerSec");
	//回復量(毎秒)
	status.m_stamina.m_staminaRegenPerSec = getFloat(data["stamina"], "staminaRegenPerSec");
	//回復バフ
	status.m_stamina.m_staminaRegenBuff = getFloat(data["stamina"], "staminaRegenBuff");


	//LV
	status.m_LV = getFloat(data["LV"], "LV");

	m_status = status;

	// 攻撃力
	m_status.m_attack.m_nowAttack = m_status.m_attack.m_baseAttackPower;

	// 防御力
	m_status.m_defense.m_nowDefense = m_status.m_defense.m_baseDefensePower;

	// 移動速度
	m_status.m_moveSpeed.m_nowSpeed = m_status.m_moveSpeed.m_baseSpeed;

	m_status.m_LV = std::max(1, m_status.m_LV);
}

//キャラのステータスをファイルに保存する
// _filePath ... 保存するファイルのパス
void CharacterBase::SaveCharaStatus(std::string _filePath)
{
	nlohmann::json data;

	// HP
	data["HP"]["baseHP"] = m_status.m_HP.m_baseHP;
	data["HP"]["maxHP"] = m_status.m_HP.m_maxHP;
	data["HP"]["nowHP"] = m_status.m_HP.m_nowHP;

	// 攻撃力
	data["attck"]["baseAttckPowe"] = m_status.m_attack.m_baseAttackPower;
	data["attck"]["addAttack"] = m_status.m_attack.m_addAttack;

	// 防御力
	data["defense"]["baseDefensePowe"] = m_status.m_defense.m_baseDefensePower;
	data["defense"]["addDefense"] = m_status.m_defense.m_addDefense;

	// 移動速度
	data["moveSpeed"]["baseSpeed"] = m_status.m_moveSpeed.m_baseSpeed;
	data["moveSpeed"]["walkMovePowe"] = m_status.m_moveSpeed.m_walkMovePower;
	data["moveSpeed"]["runMovePowe"] = m_status.m_moveSpeed.m_runMovePower;


	// スタミナ
	data["stamina"]["staminaMax"] = m_status.m_stamina.m_staminaMax;
	data["stamina"]["staminaNow"] = m_status.m_stamina.m_staminaMax;
	data["stamina"]["dashStaminaDrainPerSec"] = m_status.m_stamina.m_dashStaminaDrainPerSec;
	data["stamina"]["staminaRegenPerSec"] = m_status.m_stamina.m_staminaRegenPerSec;
	data["stamina"]["staminaRegenBuff"] = m_status.m_stamina.m_staminaRegenBuff;

	//LV
	data["LV"]["LV"] = m_status.m_LV;

	std::ofstream ofs(_filePath);
	if (!ofs.is_open())
	{
		KdDebugGUI::Instance().AddLog(U8("[Error] ステータスファイルの保存に失敗しました : %s\n"), _filePath.c_str());
		return;
	}

	ofs << data.dump(4);
}

// カメラを揺らす（カメラが無ければ何もしない）
// _time ... 揺らす秒数
// _power ... 揺らす強さ
void CharacterBase::CameraShake(float _time, float _power)
{
	std::shared_ptr<CameraBase> spCamera = m_wpCamera.lock();
	if (!spCamera) { return; }

	spCamera->Shake(_time, _power);
}

// _pos で起きた揺れ。カメラから遠いほど弱くなり、_range より遠いと揺らさない
// _time ... 揺らす秒数
// _power ... 揺らす強さ
void CharacterBase::CameraShakeAt(const Math::Vector3& _pos, float _time, float _power, float _range)
{
	std::shared_ptr<CameraBase> spCamera = m_wpCamera.lock();
	if (!spCamera) { return; }
	if (_range <= 0.0f) { return; }

	// プレイヤー（カメラが追いかけている相手）までの距離で弱める（近い = 1 → _range で 0）
	const float dist = (spCamera->GetTargetPos() - _pos).Length();
	const float rate = std::clamp(1.0f - dist / _range, 0.0f, 1.0f);
	if (rate <= 0.0f) { return; }

	spCamera->Shake(_time, _power * rate);
}

//攻撃をくらった処理
// _damage ... ダメージ量
// _knockbackDistance ... ふっとばし距離
// _knockbackDir ... ふっとばし方向
// _hitStunTime ... のけぞり時間
// _isCritical ... クリティカルかどうか
// _ignoreRate ... 防御無視
// _hitPos ... 当たった位置（ダメージ数字を出す場所。nullptr ならキャラの頭の上）
void CharacterBase::OnAttackHit(float _damage, float _knockbackDistance, const Math::Vector3& _knockbackDir, float _hitStunTime, bool _isCritical, float _ignoreRate, const Math::Vector3* _hitPos)
{
	if (m_isDead) { return; }

	// 敵は当たった瞬間に白く光る(とどめの一撃でも光る)
	if (!IsPlayer())
	{
		StartHitFlash();
	}

	// ダメージ処理
	float damage= DamageCalculationFormula(_damage, _ignoreRate);
	m_status.m_HP.m_nowHP -= damage;


	if (m_status.m_HP.m_nowHP <= 0)
	{
		m_isDead = true;
		SetDead();
	}

	// ダメージ数字（死んだかどうかで色を変えるので、死亡判定の後に出す）
	std::shared_ptr<HitDamage>spHitDamage = m_wpHitDamage.lock();
	if (spHitDamage)
	{
		// 種類を決める（上から順に、当てはまったもの）
		HitDamageType type = HitDamageType::Normal;
		if (IsPlayer())			{ type = HitDamageType::Player; }	// プレイヤーが受けた
		else if (m_isDead)		{ type = HitDamageType::Kill; }		// とどめ
		else if (_isCritical)	{ type = HitDamageType::Critical; }	// 会心

		// 出す位置：当たった位置。分からないときはキャラの頭の上
		Math::Vector3 damagePos = _hitPos ? *_hitPos : m_pos + Math::Vector3(0.0f, kDamageNumHeight, 0.0f);

		spHitDamage->SetDamage(damage, damagePos, type);
	}


	std::shared_ptr<HPBar>spHPBar = m_wpHPBar.lock();
	if (spHPBar)
	{
		float percent = m_status.m_HP.m_nowHP / m_status.m_HP.m_maxHP;
		spHPBar->SetMaxHP(m_status.m_HP.m_maxHP);
		spHPBar->SetHPBarTexPercent(percent);
	}

	// のけぞり
	if (_hitStunTime > 0)
	{
		m_hitStunTimer = _hitStunTime;
		m_hitStunFlg = true;
	}

	// ふっとばし
	if (_knockbackDistance > 0)
	{
		m_knockbackEndPos = m_pos + _knockbackDir * _knockbackDistance;
		m_knockbackStartPos = m_pos;
		m_knockbackSpeed = 1;
		m_isKnockbackFlg = true;
		m_knockbackProgress = 0;
	}
}

// スタミナ即座に回復
// _amount ... 回復する量
void CharacterBase::StaminaHeal(float _amount)
{
	m_status.m_stamina.m_staminaNow = std::min(m_status.m_stamina.m_staminaMax, m_status.m_stamina.m_staminaNow + _amount);
	std::shared_ptr<StaminaGauge>spStaminaGauge = m_wpStaminaGauge.lock();
	if (spStaminaGauge)
	{
		spStaminaGauge->SetStaminaBarTexPercent(m_status.m_stamina.m_staminaNow / m_status.m_stamina.m_staminaMax);
		spStaminaGauge->SetMaxStamina(m_status.m_stamina.m_staminaMax);
	}


}

//重力をかける
void CharacterBase::ApplyGravity()
{
	float deltaTime = DeltaTime::Instance().GetGameDeltaTime();

	m_pos.y -= m_gravity * deltaTime;
	m_gravity += m_gravityPower * deltaTime;
}

//ダメージ計算式
//ダメージ量を返す
// _damage ... 元のダメージ量
// _ignoreRate ... 防御無視の割合
float CharacterBase::DamageCalculationFormula(float _damage, float _ignoreRate)
{
	//100超えないようにクランプ
	_ignoreRate = std::clamp(_ignoreRate, 0.0f, 1.0f);

	float effectiveDefense = m_status.m_defense.m_nowDefense * (1.0f - _ignoreRate);
	float defense = kDefenseBase / (kDefenseBase + effectiveDefense);
	float returnDamage = _damage * defense;

	return returnDamage;
}

//スタミナ減少
// _amount ... 実際に減らす量
//戻り値 ... _amount分減少できたかどうか
bool CharacterBase::ConsumeStamina(float _amount)
{

	m_status.m_stamina.m_staminaRegenFlg = false;

	//今のスタミナが減少量未満なら減らせない
	if (m_status.m_stamina.m_staminaNow < _amount) { return false; }


	m_status.m_stamina.m_staminaNow = std::max(0.0f, m_status.m_stamina.m_staminaNow - _amount);
	return true;
}

//スタミナの減少・回復を管理する
void CharacterBase::StaminaManager()
{

	auto& st = m_status.m_stamina;
	const float dt = DeltaTime::Instance().GetGameDeltaTime();

	if (st.m_staminaRegenFlg)
	{
		float baseRegen = st.m_staminaRegenPerSec + st.m_staminaRegenBuff;

		// 倍率 = growth^t（上限あり）
		float rateStart = std::min(std::pow(st.m_staminaRegenGrowth, st.m_staminaRegenElapsed), st.m_staminaRegenMaxRate);
		st.m_staminaRegenElapsed += dt;
		float rateEnd = std::min(std::pow(st.m_staminaRegenGrowth, st.m_staminaRegenElapsed), st.m_staminaRegenMaxRate);

		float rate = (rateStart + rateEnd) * 0.5f;
		st.m_staminaNow += baseRegen * rate * dt;

		st.m_staminaNow = std::clamp(st.m_staminaNow, 0.0f, st.m_staminaMax);
	}
	else
	{
		st.m_staminalockTime += dt;

		if (st.m_staminalockTime >= 1)
		{
			m_status.m_stamina.m_staminaRegenFlg = true;
			st.m_staminaRegenElapsed = 0;
			st.m_staminalockTime = 0;
		}
	
	}



	std::shared_ptr<StaminaGauge>spStaminaGauge = m_wpStaminaGauge.lock();
	if (spStaminaGauge)
	{
		spStaminaGauge->SetMaxStamina(m_status.m_stamina.m_staminaMax);
		spStaminaGauge->SetStaminaBarTexPercent(m_status.m_stamina.m_staminaNow / m_status.m_stamina.m_staminaMax);
	}
}

//移動方向に向きを合わせる
void CharacterBase::AngleUpdate()
{
	if (m_moveVec.Length() == 0) { return; }
	Math::Vector3 nowDir = m_mWorld.Backward();
	Math::Vector3 toDir = m_moveVec;
	toDir.Normalize();
	float dot = nowDir.Dot(toDir);
	dot = std::clamp(dot, -1.0f, 1.0f);
	float angle = DirectX::XMConvertToDegrees(acosf(dot));
	// 角度差が微小の場合は回転を終了しチャタリングを防止する
	if (angle >= 0.5)
	{
		// 1フレームあたりの最大回転角度（目標との差が小さければその分だけ回す）
		float turnSpeed = kTurnSpeed;
		float stepAngle = std::min(angle, turnSpeed);
		Math::Vector3 cross = nowDir.Cross(toDir);
		if (cross.y >= 0)
		{
			m_angle += stepAngle;
			if (m_angle >= kDegreePerTurn) { m_angle -= kDegreePerTurn; }
		}
		else
		{
			m_angle -= stepAngle;
			if (m_angle < 0.0f) { m_angle += kDegreePerTurn; }
		}
	}
}

//ステータスエディターに表示する
void CharacterBase::StatusEditor()
{

}

//ふっとばしの更新
void CharacterBase::UpdateKnockback()
{
	if (!m_isKnockbackFlg) { return; }

	// 1. 進捗度の更新
	m_knockbackProgress += DeltaTime::Instance().GetGameDeltaTime() / m_knockbackSpeed;
	float progress = std::clamp(m_knockbackProgress, 0.0f, 1.0f);

	// 2. 移動方向ベクトル
	Math::Vector3 towardEndVec = m_knockbackEndPos - m_knockbackStartPos;

	// 3. Ease を使って位置を補間（仮の位置）
	Math::Vector3 nextPos = m_knockbackStartPos + towardEndVec * EaseInOutSine(progress);
	nextPos.y = m_pos.y;
	// 3.5 壁衝突判定
	if (RaycastFromTo(nextPos))
	{
		// 壁にぶつかったらノックバック終了
		m_isKnockbackFlg = false;
		m_knockbackProgress = 0.0f;
	}
	else
	{
		// 4. 実際の位置に反映
		m_pos = nextPos;
	}


	// 4. 終了判定（進捗度が1以上）
	if (progress >= 1.0f)
	{
		m_isKnockbackFlg = false;
	}

}

//スイープ判定
//当たったかどうかを返す(座標の補正もおこなっている)
// _nextPos ... 次に移動する座標
bool CharacterBase::RaycastFromTo(Math::Vector3 _nextPos)
{
	Math::Vector3 moveVec = _nextPos - m_pos;
	float moveDist = moveVec.Length();
	if (moveDist <= kMinMoveDist) { return false; }

	Math::Vector3 moveDir = moveVec / moveDist;

	// キャラクターの判定設定
	const float charRadius = 0.5f;		// キャラクターの半径
	const float margin = 0.05f;			// めり込み防止のマージン
	const float bodyHeight = 1.0f;		// 胴体の高さ
	const float footHeight = 0.2f;		// 足元の高さ

	// 移動方向に対する横方向ベクトル
	Math::Vector3 sideDir = Math::Vector3::Up.Cross(moveDir);
	if (sideDir.LengthSquared() < kMinLengthSq)
	{
		sideDir = Math::Vector3::Right;
	}
	else
	{
		sideDir.Normalize();
	}

	// 複数のレイを設定（胴体中央、胴体左、胴体右、足元）
	struct RayConfig
	{
		Math::Vector3 m_offset;
		bool m_isCenter;
	};

	RayConfig rayConfigs[] = {
		{ Math::Vector3(0.0f, bodyHeight, 0.0f), true },                                 // 胴体中央
		{ Math::Vector3(0.0f, bodyHeight, 0.0f) - sideDir * (charRadius * kSideRayRate), false }, // 胴体左
		{ Math::Vector3(0.0f, bodyHeight, 0.0f) + sideDir * (charRadius * kSideRayRate), false }, // 胴体右
		{ Math::Vector3(0.0f, footHeight, 0.0f), true }                                  // 足元
	};

	bool hit = false;
	float minAllowedMoveDist = moveDist;

	for (const auto& config : rayConfigs)
	{
		KdCollider::RayInfo rayInfo;
		rayInfo.m_pos = m_pos + config.m_offset;
		rayInfo.m_dir = moveDir;
		// 中央レイはキャラ半径分先まで判定
		rayInfo.m_range = config.m_isCenter ? (moveDist + charRadius) : moveDist;
		rayInfo.m_type = KdCollider::TypeBump;

		if (m_pDebugWire)
		{
			m_pDebugWire->AddDebugLine(rayInfo.m_pos, rayInfo.m_dir, rayInfo.m_range);
		}

		for (std::weak_ptr<KdGameObject> wpGameObj : m_wpHitObjectList)
		{
			std::shared_ptr<KdGameObject> spGameObj = wpGameObj.lock();
			if (!spGameObj) continue;

			std::list<KdCollider::CollisionResult> retRayList;
			if (spGameObj->Intersects(rayInfo, &retRayList))
			{
				for (const auto& ret : retRayList)
				{
					float hitDist = rayInfo.m_range - ret.m_overlapDistance;
					float allowedDist = 0.0f;

					if (config.m_isCenter)
					{
						allowedDist = hitDist - charRadius - margin;
					}
					else
					{
						allowedDist = hitDist - margin;
					}

					if (allowedDist < minAllowedMoveDist)
					{
						minAllowedMoveDist = allowedDist;
						hit = true;
					}
				}
			}
		}
	}

	if (hit)
	{
		minAllowedMoveDist = std::max(0.0f, minAllowedMoveDist);
		m_pos = m_pos + moveDir * minAllowedMoveDist;
	}

	// 移動後の座標で球体判定(SphereInfo)を行い、壁に残っている場合は押し戻す
	DirectX::BoundingSphere sphere;
	sphere.Radius = charRadius;
	sphere.Center = m_pos + Math::Vector3(0.0f, bodyHeight, 0.0f);
	KdCollider::SphereInfo sphereInfo(KdCollider::TypeBump, sphere);

	for (int pass = 0; pass < 2; pass++)
	{
		Math::Vector3 maxPush = Math::Vector3::Zero;
		float maxPushLen = 0.0f;
		bool sphereHit = false;

		for (auto& wpGameObj : m_wpHitObjectList)
		{
			auto spGameObj = wpGameObj.lock();
			if (!spGameObj) continue;

			std::list<KdCollider::CollisionResult> retBumpList;
			if (spGameObj->Intersects(sphereInfo, &retBumpList))
			{
				for (auto& ret : retBumpList)
				{
					if (ret.m_overlapDistance > maxPushLen)
					{
						maxPushLen = ret.m_overlapDistance;
						maxPush = ret.m_hitDir * ret.m_overlapDistance;
						sphereHit = true;
					}
				}
			}
		}

		if (sphereHit)
		{
			maxPush.y = 0.0f; // 縦方向の押し戻しは地面の処理に任せる
			m_pos += maxPush;
			sphereInfo.m_sphere.Center = m_pos + Math::Vector3(0.0f, bodyHeight, 0.0f);
			hit = true;
		}
		else
		{
			break;
		}
	}

	return hit;
}

//=============================================
// 基本の処理
//=============================================

// 解放処理
void CharacterBase::Release()
{
	m_spCharaModel = nullptr;
}

//=============================================
// その他の処理
//=============================================

// 衝突判定とそれに伴う座標の更新
void CharacterBase::CollisionUpdate()
{

	// あたり判定オブジェクトから期限切れの要素を削除
	auto it = m_wpHitObjectList.begin();
	while (it != m_wpHitObjectList.end())
	{
		if (it->expired())
		{
			it = m_wpHitObjectList.erase(it);
		}
		else
		{
			it++;
		}
	}


	// 地面判定するよ
	// ----- ----- ----- ----- -----

	// ①当たり判定(レイ判定)用の情報作成
	KdCollider::RayInfo rayInfo;
	// レイの発射位置を設定
	rayInfo.m_pos = GetPos();
	// 少し高いところから飛ばす(段差の許容範囲)
	static float enableStepHigh = 0.6f;

	// レイの発射方向を設定
	rayInfo.m_dir = Math::Vector3::Down;
	
	// 前のフレームからの横の移動距離(高さは無視)
	Math::Vector3 moveDiff = m_pos - m_prevPos;
	moveDiff.y = 0.0f;
	float moveXZ = moveDiff.Length();

	// ワープなどで大きく飛んだときに、始点が上の階まで行かないようにする
	moveXZ = std::min(moveXZ, kMaxMoveXZ);

	// 段差登りの許容範囲(45度の坂なら、横に動いた分だけ地面が高くなる)
	float startUp = enableStepHigh + moveXZ;

	// 始点を少し高いところにする
	rayInfo.m_pos.y += startUp;

	// まずは始点から足元までの長さ
	rayInfo.m_range = startUp;

	// 階段・坂を下る際の吸着用に、下方向への到達距離を確保（接地中かつ上昇ジャンプ中でない場合）
	if (m_groundHit && m_gravity >= 0.0f)
	{
		static float stepDown = 0.6f;
		rayInfo.m_range += stepDown;
	}

	// 落下中（m_gravity > 0）であれば、その移動分もレイを伸ばす
	if (m_gravity > 0.0f)
	{
		rayInfo.m_range += m_gravity * DeltaTime::Instance().GetGameDeltaTime();
	}

	// 当たり判定をしたいタイプを設定
	rayInfo.m_type = KdCollider::TypeGround;

	float maxOverLap = 0;
	Math::Vector3 hitPos = {};
	bool hit = false;

	// ②HIT判定対象オブジェクトに総当たり
	for (std::weak_ptr<KdGameObject> wpGameObj : m_wpHitObjectList)
	{
		std::shared_ptr<KdGameObject> spGameObj = wpGameObj.lock();
		if (spGameObj)
		{
			float dist = (GetPos() - spGameObj->GetPos()).Length();

			std::list<KdCollider::CollisionResult> retRayList;
			spGameObj->Intersects(rayInfo, &retRayList);

			// ③ 結果を使って座標を補完する
			// レイに当たったリストから一番近いオブジェクトを検出

			for (auto& ret : retRayList)
			{
				// レイを遮断しオーバーした長さが
				// 一番長いものを探す
				if (maxOverLap < ret.m_overlapDistance)
				{
					maxOverLap = ret.m_overlapDistance;
					hitPos = ret.m_hitPos;
					hit = true;
				}
			}
		}
	}

	if (hit)
	{
		// 地面に当たっている
		SetPos(hitPos);
		m_gravity = 0;
		m_groundHit = true;
	}
	else
	{
		m_groundHit = false;
	}

	// その他球による衝突判定 (壁判定)
	// ----- ----- ----- ----- -----
	// 反復押し戻し処理
	for (int pass = 0; pass < 3; pass++)
	{
		DirectX::BoundingSphere sphere;
		sphere.Radius = 1.0f;
		sphere.Center = GetPos() + Math::Vector3(0, sphere.Radius, 0);
	
		KdCollider::SphereInfo sphereInfo(KdCollider::TypeBump, sphere);

		Math::Vector3 maxPush = Math::Vector3::Zero;
		float maxOverlap = 0.0f;
		bool bumpHit = false;

		for (auto& wpGameObj : m_wpHitObjectList)
		{
			auto spGameObj = wpGameObj.lock();
			if (!spGameObj) continue;


			//処理軽減(縦に伸ばした壁の位置は一番下の段にあるので、高さを無視して横の距離だけで測る)
			Math::Vector3 diff = GetPos() - spGameObj->GetPos();
			diff.y = 0.0f;
			float dist = diff.Length();
			if (dist >= m_detectRange) { continue; }

			std::list<KdCollider::CollisionResult> retBumpList;
			if (spGameObj->Intersects(sphereInfo, &retBumpList))
			{
				//Hit後処理
				spGameObj->IsHit();
			}

			for (auto& ret : retBumpList)
			{
				if (ret.m_overlapDistance > maxOverlap)
				{
					maxOverlap = ret.m_overlapDistance;
					maxPush = ret.m_hitDir * ret.m_overlapDistance;
					bumpHit = true;
				}
			}
		}

		if (bumpHit)
		{
			maxPush.y = 0;
			SetPos(GetPos() + maxPush);
			m_wallHit = true;
		}
		else
		{
			m_wallHit = false;
			break; // 衝突が無くなればループ終了
		}
	}



	if (m_pDebugWire)
	{
		m_pDebugWire->AddDebugLine(rayInfo.m_pos, rayInfo.m_dir, rayInfo.m_range);
	}


	m_prevPos = m_pos;
}
