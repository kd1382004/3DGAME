//---- 自分のヘッダー ----
#include "Dagger_ChargeAttack.h"					//短剣の溜め攻撃(衝撃波)

//---- カメラ ----
#include"../../../Camera/CameraBase.h"				//カメラの基底クラス

//---- キャラクター ----
#include"../../../Character/CharacterBase.h"		//キャラクターの基底クラス

//---- マップ ----
#include"../../../Terrains/Map/MapBase.h"			//マップ部品の基底クラス
#include"../../../../Info/Constant/Constant.h"		//2つ以上のファイルで使う定数

namespace
{
	//衝撃波のふっとばし距離
	constexpr float kKnockbackDistance = 5.0f;
	//衝撃波ののけぞり時間
	constexpr float kHitStunTime = 0.05f;
	//ヒットストップの時間
	constexpr float kHitStopTime = 0.15f;
	//カメラを揺らす時間
	constexpr float kShakeTime = 0.08f;
	//カメラを揺らす強さ
	constexpr float kShakePower = 0.04f;
	//1体に当たるごとにダメージが減る割合
	constexpr double kDamageDecayRate = 0.9;
	//残像が消えるまでの秒数
	constexpr float kTrailLifeTime = 0.2f;
	//残像の透明度を出すときの倍率(1÷消えるまでの秒数)
	constexpr float kTrailFadeRate = 5.0f;
}

//=============================================
// 基本の処理
//=============================================

//初期化
void Dagger_ChargeAttack::Init()
{
	if (!m_spPoly)
	{
		m_spPoly = std::make_shared<KdSquarePolygon>();
		m_spPoly->SetMaterial("Asset/Textures/Weapon/Daerre/ChargeAttack/jet.png");
		m_spPoly->SetScale(m_polyScale);
		m_spPoly->SetPivot(KdSquarePolygon::PivotType::Center_Bottom);
	}


	if (!m_pDebugWire)
	{
		m_pDebugWire = std::make_unique<KdDebugWireFrame>();
	}
}

//更新
void Dagger_ChargeAttack::Update()
{
	// ----------------------------------------------------
	// 1. 移動処理
	// ----------------------------------------------------
	bool isReachMaxDistance = false;
	if (m_shockwaveStatus.m_maxHitNum > 0 && m_shockwaveStatus.m_distanceM < m_shockwaveStatus.m_maxDistanceM)
	{
		float yawRad = DirectX::XMConvertToRadians(m_angle);
		Math::Vector3 dir(sinf(yawRad), 0.0f, cosf(yawRad));
		dir.Normalize();
		Math::Vector3 distance = dir * m_shockwaveStatus.m_speed * DeltaTime::Instance().GetGameDeltaTime();
		// 最大距離を超える場合は距離ぴったりにクランプ
		if (m_shockwaveStatus.m_distanceM + distance.Length() >= m_shockwaveStatus.m_maxDistanceM)
		{
			float remainDist = m_shockwaveStatus.m_maxDistanceM - m_shockwaveStatus.m_distanceM;
			distance = dir * remainDist;
			isReachMaxDistance = true;
		}
		m_pos += distance;
		m_shockwaveStatus.m_distanceM += distance.Length();
	}
	else
	{
		m_isExpired = true;
		return;
	}
	// ----------------------------------------------------
	// 2. ワールド行列の計算
	// ----------------------------------------------------
	Math::Matrix tMat = Math::Matrix::CreateTranslation(m_pos);
	Math::Matrix rMat = Math::Matrix::CreateRotationY(DirectX::XMConvertToRadians(m_angle));
	m_mWorld = rMat * tMat;
	Math::Vector3 currPos = m_pos;

	// ----------------------------------------------------
	// 3. m_spPoly のスケール変数 (m_polyScale) に連動したローカル AABB の自動計算
	// ----------------------------------------------------

	float moveDist = (currPos - m_prevTipPos).Length(); // 1フレームでの移動量
	float extentX = m_polyScale.x * 0.5f;   // 横幅の半分
	float extentY = m_polyThickness * 0.5f; // 高さの半分
	float extentZ = m_polyScale.y * 0.5f;   // ポリゴン本来の長さの半分

	// 移動量(moveDist)の半分を進行方向に伸ばしてすり抜けを防止
	float extendedExtentZ = extentZ + moveDist * 0.5f;
	float extendedCenterZ = extentZ - moveDist * 0.5f;
	DirectX::BoundingOrientedBox localOBB(
		Math::Vector3(0.0f, 0.0f, extendedCenterZ),
		Math::Vector3(extentX, extentY, extendedExtentZ),
		DirectX::XMFLOAT4(0.0f, 0.0f, 0.0f, 1.0f)
	);
	// ★ワールド行列(回転 m_angle)をかけて進行方向に傾いた OBB に変換！
	DirectX::BoundingOrientedBox sweptOBB;
	localOBB.Transform(sweptOBB, m_mWorld);
	// OBB (isOriented = true) として BoxInfo を作成
	KdCollider::BoxInfo box(KdCollider::TypeGround | KdCollider::TypeDamage | KdCollider::TypeBump, sweptOBB);

	// ----------------------------------------------------
	// 4. 当たり判定処理
	// ----------------------------------------------------
	for (auto& wpGameObj : m_attackHitCharacterList)
	{
		auto spGameObj = wpGameObj.lock();
		if (!spGameObj) { continue; }
		if (IsAlreadyHit(spGameObj)) { continue; }

		std::list<KdCollider::CollisionResult> results;
		if (spGameObj->Intersects(box, &results))
		{
			m_hitCharactersList.push_back(spGameObj);

			float yawRad = DirectX::XMConvertToRadians(m_angle);
			Math::Vector3 dir(sinf(yawRad), 0.0f, cosf(yawRad));

			spGameObj->OnAttackHit(
				m_shockwaveStatus.m_maxDamage,
				kKnockbackDistance,
				dir,
				kHitStunTime,
				false,
				1.0f,
				results.empty() ? nullptr : &results.front().m_hitPos	// 当たった位置
			);

			// 溜め攻撃(大技)なので大きく止める(何体に当たっても長い方が残る)
			DeltaTime::Instance().HitStop(kHitStopTime);

			// 当たったら弱く揺らす（何体に当たっても、強い揺れは上書きしない）
			if (std::shared_ptr<CameraBase> spCamera = m_wpCamera.lock())
			{
				spCamera->Shake(kShakeTime, kShakePower);
			}

			m_shockwaveStatus.m_maxHitNum--;
			if (m_shockwaveStatus.m_maxHitNum <= 0)
			{
				m_isExpired = true;
				break;
			}


			m_shockwaveStatus.m_maxDamage *= kDamageDecayRate;
		}
	}

	if (!m_isFirstFrame)
	{
		Math::Vector3 moveVec = m_pos - m_prevTipPos;
		// 移動量が 0 より大きい時（レイの方向ベクトルが存在する時）のみ判定
		if (moveVec.LengthSquared() > kMinLengthSq)
		{
			KdCollider::RayInfo mapRay(
				KdCollider::TypeGround | KdCollider::TypeBump,
				m_prevTipPos,
				m_pos
			);

			for (auto& wpMapObj : m_mapObjList)
			{
				auto spMapObj = wpMapObj.lock();
				if (!spMapObj) { continue; }
				if (spMapObj->Intersects(mapRay, nullptr))
				{
					m_isExpired = true;
					break;
				}
			}
		}
	}

	// ----------------------------------------------------
	// 5. デバッグワイヤー描画（ポリゴンの赤枠を表示）
	// ----------------------------------------------------
	if (m_pDebugWire)
	{
		// OBB の回転(Quaternion)と位置(Center)から行列を作成して描画
		Math::Matrix obbMat = Math::Matrix::CreateFromQuaternion(sweptOBB.Orientation) * Math::Matrix::CreateTranslation(sweptOBB.Center);
		m_pDebugWire->AddDebugBox(obbMat, sweptOBB.Extents, Math::Vector3::Zero, true, kRedColor);
	}

	// ----------------------------------------------------
	// 6.寿命チェック
	// ----------------------------------------------------
	if (isReachMaxDistance)
	{
		m_isExpired = true;
	}



	//残像生成
	GhostTrailUpdate();

	// ----------------------------------------------------
	tMat = Math::Matrix::CreateTranslation(m_pos);
	Math::Matrix r1Mat = Math::Matrix::CreateRotationX(DirectX::XMConvertToRadians(90));
	Math::Matrix r2Mat = Math::Matrix::CreateRotationY(DirectX::XMConvertToRadians(m_angle));
	m_mWorld = r1Mat * r2Mat * tMat;

	if (m_isFirstFrame)
	{
		m_isFirstFrame = false;
	}


	m_prevWorldMat = m_mWorld;
	m_prevTipPos = m_pos;


}

//エフェクトの描画
void Dagger_ChargeAttack::DrawEffect()
{
	// 残像を描画
	for (auto& t : m_trails)
	{
		Math::Matrix mat = m_mWorld;
		mat.Translation(t.m_pos);

		Math::Color color = { 1,1,1,t.m_alpha };
		KdShaderManager::Instance().m_StandardShader.DrawPolygon(*m_spPoly, mat, color);
	}

	// 本体の斬撃を描画
	KdShaderManager::Instance().m_StandardShader.DrawPolygon(*m_spPoly, m_mWorld);
}

//=============================================
// 取得
//=============================================

//このフレームですでに当たったキャラか
// _spChara ... 調べるキャラ
//戻り値 ... 当たっていたらtrue
bool Dagger_ChargeAttack::IsAlreadyHit(const std::shared_ptr<CharacterBase>& _spChara)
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

//=============================================
// その他の処理
//=============================================

//残像の更新
void Dagger_ChargeAttack::GhostTrailUpdate()
{

	float deltaTime = DeltaTime::Instance().GetGameDeltaTime();;

	// 残像生成タイミング
	m_trailTimer += deltaTime;
	if (m_trailTimer >= m_trailSpawnInterval)
	{
		m_trailTimer = 0.0f;

		GhostTrail trail;
		trail.m_pos = m_pos;
		trail.m_alpha = 1.0f;      // 最初は不透明
		trail.m_lifeTime = kTrailLifeTime;   // 0.2秒で消える

		m_trails.push_back(trail);
	}

	// 残像の寿命処理
	for (auto& t : m_trails)
	{
		t.m_lifeTime -= deltaTime;
		t.m_alpha = t.m_lifeTime * kTrailFadeRate; // 徐々に透明に
	}

	// 寿命が尽きた残像を削除
	m_trails.erase(
		std::remove_if(m_trails.begin(), m_trails.end(),
			[](const GhostTrail& _t) { return _t.m_lifeTime <= 0.0f; }),
		m_trails.end()
	);
}

//=============================================
// 設定
//=============================================

//Statusセット
// _hitNum ... 何体まで当たっていいか
// _maxDistanceM ... 　どれだけの距離(メートル)飛んでいいか
// _speed ... 速度
// _maxDamage ..最大ダメージ
// _pos ... 出す座標
// _angle ... 進む角度(度)
void Dagger_ChargeAttack::SetShockwaveStatus(int _hitNum, float _maxDistanceM, float _speed, float _maxDamage, Math::Vector3 _pos, float _angle)
{
	m_shockwaveStatus.m_maxHitNum = _hitNum;
	m_shockwaveStatus.m_maxDistanceM = _maxDistanceM;
	m_shockwaveStatus.m_speed = _speed;
	m_shockwaveStatus.m_maxDamage = _maxDamage;
	m_pos = _pos;
	m_angle = _angle;

	m_startPos = m_pos;
	m_prevTipPos = m_pos;

	Math::Matrix tMat = Math::Matrix::CreateTranslation(m_pos);
	Math::Matrix r1Mat = Math::Matrix::CreateRotationX(DirectX::XMConvertToRadians(90));
	Math::Matrix r2Mat = Math::Matrix::CreateRotationY(DirectX::XMConvertToRadians(m_angle));
	m_mWorld = r1Mat * r2Mat * tMat;
	m_prevWorldMat = m_mWorld;

	m_isFirstFrame = true;
}

// ポリゴンスケール（サイズ）の設定 (X: 横幅, Y: 進行方向の長さ)
// _scale ... 大きさ
void Dagger_ChargeAttack::SetPolyScale(const Math::Vector2& _scale)
{
	m_polyScale = _scale;
	if (m_spPoly)
	{
		m_spPoly->SetScale(m_polyScale);
	}
}
