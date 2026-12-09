//---- 自分のヘッダー ----
#include "CameraBase.h"							//カメラの基底クラス

//---- 便利機能 ----
#include"../../Info/MouseInfo/MouseInfo.h"		//マウス入力
#include"../../Info/Constant/Constant.h"		//2つ以上のファイルで使う定数

namespace
{
	// 全部の揺れにかける全体倍率
	constexpr float kShakeGain = 2.0f;

	// 位置の揺れの倍率
	constexpr float kShakePosScale = 1.0f;

	// 強さ 1.0 のときの最大角度（度）。ヨー：左右、ピッチ：上下、ロール：傾き
	constexpr float kShakeYawDeg = 2.0f;
	constexpr float kShakePitchDeg = 1.5f;
	constexpr float kShakeRollDeg = 1.0f;

	// 減衰の指
	constexpr float kShakeDecayExp = 1.5f;

	// 1秒間に揺れの向きを引き直す回数（Hz）
	constexpr float kShakeFrequency = 20.0f;
	//ズームで一番寄るまでにかける時間の割合(0〜1)
	constexpr float kFovPunchAttackRate = 0.2f;
	//ズームで狭める角度の最大(度)
	constexpr float kFovPunchMaxAmount = 12.0f;

	//向き終わったとみなす角度の差
	constexpr float kToleranceDeg = 0.1f;
	//回避カメラが寄り終わる割合
	constexpr float kEvasionInRate = 0.7f;
	//回避カメラが戻る時間の割合
	constexpr float kEvasionOutRate = 0.3f;
	//マウスの感度
	constexpr float kMouseSensitivity = 0.15f;
	//上下に向ける角度の限界
	constexpr float kPitchLimit = 45.f;
	//縦揺れの強さの割合(少し弱く)
	constexpr float kShakeYRate = 0.7f;
}

//初期化
void CameraBase::Init()
{
	if (!m_spCamera)
	{
		m_spCamera = std::make_shared<KdCamera>();
	}

	m_gameObjectClass = KdGameObject::GameObjectClass::GameObjectClass_Camera;
}

//更新
void CameraBase::Update()
{
	if (m_isEvasionCam)
	{
		EvasionCamera();
	}

	FovPunchUpdate();
}

//更新後の処理
void CameraBase::PostUpdate()
{
	ShakeUpdate();
}

//描画前の処理(カメラをセット)
void CameraBase::PreDraw()
{
	if (!m_spCamera) { return; }

	// 画面に渡す用のコピー（m_mWorld 自体は変えない）
	Math::Matrix mWorld = m_mWorld;

	//---------- 向きの揺れ(ピッチ・ヨー・ロール) ----------
	// ShakeUpdate で決めた角度の分だけ、カメラ自身の軸で回す
	if (m_shakeAngle != Math::Vector3::Zero)
	{
		// 度 → ラジアン(行列を作る関数はラジアンで受け取る)
		Math::Vector3 radians;
		radians.x = DirectX::XMConvertToRadians(m_shakeAngle.x);	// ピッチ(上下の首振り)
		radians.y = DirectX::XMConvertToRadians(m_shakeAngle.y);	// ヨー(左右の首振り)
		radians.z = DirectX::XMConvertToRadians(m_shakeAngle.z);	// ロール(画面の傾き)

		// 回転行列。引数の順番は ヨー → ピッチ → ロール(m_shakeAngle の x・y・z の並びとは違うので注意)
		Math::Matrix shakeMatrix = Math::Matrix::CreateFromYawPitchRoll(radians.y, radians.x, radians.z);

		// 左から掛ける = カメラのローカル空間(自分の位置・自分の軸)で回る
		// 右から掛けると、ワールドの原点を中心に振り回されてしまう
		mWorld = shakeMatrix * mWorld;
	}

	//---------- 位置の揺れ ----------
	// 揺れの分だけ、カメラの右方向・上方向にずらす
	// 先に回しているので、右と上は「回った後の向き」になり、傾いた画面に沿ってずれる
	if (m_shakeOffset != Math::Vector3::Zero)
	{
		Math::Vector3 right = mWorld.Right();
		Math::Vector3 up = mWorld.Up();
		right.Normalize();
		up.Normalize();

		mWorld.Translation(mWorld.Translation() + right * m_shakeOffset.x + up * m_shakeOffset.y);
	}

	// 揺らした行列をカメラにセットして、シェーダーに渡す
	m_spCamera->SetCameraMatrix(mWorld);
	m_spCamera->SetToShader();
}

//追いかける相手をセット
// _spTarget ... 追いかける相手(プレイヤーなど)
void CameraBase::SetTarget(const std::shared_ptr<KdGameObject>& _spTarget)
{
	if (!_spTarget) { return; }

	m_wpTarget = _spTarget;
}

//自分追加
//ターゲットとカメラの間にオブジェクトがあるかどうか
void CameraBase::ResolveCameraOcclusion()
{
	// あたり判定オブジェクトから期限切れの要素を削除
	auto it = m_cameraOcclusionObjects.begin();
	while (it != m_cameraOcclusionObjects.end())
	{
		if (it->expired())
		{
			it = m_cameraOcclusionObjects.erase(it);
		}
		else
		{
			it++;
		}
	}


	std::shared_ptr<KdGameObject>spTarget = m_wpTarget.lock();

	if (!spTarget) { return; }

	Math::Vector3 targetPos = spTarget->GetPos() + Math::Vector3(0, 1.0f, 0);
	Math::Vector3 camPos = GetPos();
	// 視線エリアの最小・最大座標
	Math::Vector3 minPos = Math::Vector3::Min(targetPos, camPos);
	Math::Vector3 maxPos = Math::Vector3::Max(targetPos, camPos);
	constexpr float kMargin = 10.0f;

	KdCollider::RayInfo rayInfo;

	rayInfo.m_pos = spTarget->GetPos() + Math::Vector3(0, 1, 0);
	rayInfo.m_dir = camPos - rayInfo.m_pos;
	rayInfo.m_range = rayInfo.m_dir.Length();
	rayInfo.m_dir.Normalize();
	rayInfo.m_type = KdCollider::TypeCameraOcclusion;

	float maxOverLap = 0;
	Math::Vector3 hitPos = {};
	bool hit = false;

	m_detectRange = (camPos - spTarget->GetPos()).Length() + 1.0f;
	if (rayInfo.m_dir.LengthSquared() == 0.0f) { return; }
	for (auto& wpObj : m_cameraOcclusionObjects)
	{
		if (auto spObj = wpObj.lock())
		{
			Math::Vector3 objPos = spObj->GetPos();

			// 視線エリアの外にあるオブジェクトは Raycast 前にスキップ
			if (objPos.x < minPos.x - kMargin || objPos.x > maxPos.x + kMargin ||
				objPos.z < minPos.z - kMargin || objPos.z > maxPos.z + kMargin)
			{
				continue; // 高速スキップ
			}

			std::list<KdCollider::CollisionResult> retRayList;

			spObj->Intersects(rayInfo, &retRayList);

			for (auto& ret : retRayList)
			{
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
		SetPos(hitPos);
	}
}

//回避成功したら呼ぶ
// _time ... 　近づけてから戻るまでの時間
void CameraBase::SetEvasionCamera(float _time)
{
	m_evasionCamTime = _time;
	m_isEvasionCam = true;
	m_evasionCamTimer = 0;
}

// 目標のYaw角度(度数法)に向けて制限付きで回転させる
// _maxSpeedDegPerSec ... 1秒あたりの最大回転角度
//向き切ったかどうかを返す
// _targetYawDeg ... 目標のYaw角度(度)
bool CameraBase::RotateTowardsY(float _targetYawDeg, float _maxSpeedDegPerSec)
{
	bool isRotateFinished = false;


	// 目標角度と現在角度の差分
	float diff = _targetYawDeg - m_degAng.y;

	// 許容誤差（度数法）
	float toleranceDeg = kToleranceDeg;

	// -180度 〜 +180度の範囲に正規化（最短ルートで旋回）
	while (diff > kHalfTurnDeg)  diff -= kDegreePerTurn;
	while (diff < -kHalfTurnDeg) diff += kDegreePerTurn;

	// 1フレームあたりの最大回転量
	float maxStep = _maxSpeedDegPerSec * DeltaTime::Instance().GetGameDeltaTime();

	// 残りが許容範囲内、または今フレームで届く → ぴったり合わせて完了
	if (std::abs(diff) <= std::max(maxStep, toleranceDeg))
	{
		m_degAng.y += diff;   // 目標にスナップ（誤差を残さない）
		isRotateFinished = true;
	}
	else
	{
		m_degAng.y += (diff > 0.0f) ? maxStep : -maxStep;
		isRotateFinished = false;
	}

	// 0 〜 360度に収める
	if (m_degAng.y >= kDegreePerTurn) m_degAng.y -= kDegreePerTurn;
	if (m_degAng.y < 0.0f)    m_degAng.y += kDegreePerTurn;

	return isRotateFinished;
}

// カメラを揺らす
// _time ... 揺らす秒数（この時間でだんだん弱まって止まる）
// _power ... 揺らす強さ（揺れ幅。目安は 0.05〜0.3 くらい）
void CameraBase::Shake(float _time, float _power)
{
	// 今の揺れより弱いなら、上書きしない
	if (m_shakeTimer > 0.0f && _power < m_shakePower) { return; }

	m_shakeTimer = _time;
	m_shakePower = _power;
	m_shakeTime = _time;
}

//画面を一瞬ズームする(視野角を狭めてから戻す)
// _amount ... 狭める角度(度)
// _time   ... 戻るまでの時間(秒)
void CameraBase::FovPunch(float _amount, float _time)
{
	if (m_isEvasionCam || _time <= 0.0f) { return; }

	_amount = std::clamp(_amount, 0.0f, kFovPunchMaxAmount);
	_amount = std::max(_amount, m_fovPunchAmount);

	m_fovPunchTimer = 0.0f;
	m_fovPunchAmount = _amount;
	m_fovPunchTime = _time;
	m_isFovPunch = true;
}

//回避成功のカメラの更新
void CameraBase::EvasionCamera()
{
	m_evasionCamTimer += DeltaTime::Instance().GetRealDeltaTime();
	float t = m_evasionCamTimer / m_evasionCamTime;

	// 0〜1 にクランプ
	t = std::clamp(t, 0.0f, 1.0f);

	// 0.0〜0.5：近づく
	if (t < 0.5f)
	{
		float k = t / 0.5f;
		m_cameraPos = Math::Vector3::Lerp(m_cameraDefaultPos, m_cameraEvasionPos, k);

		m_fov = std::lerp(m_defaultFov, m_evasionFov, k);
		m_spCamera->SetProjectionMatrix(m_fov);
	}
	// 0.5〜0.7：近距離維持
	else if (t < kEvasionInRate)
	{
		m_cameraPos = m_cameraEvasionPos;
		m_fov = m_evasionFov;
		m_spCamera->SetProjectionMatrix(m_fov);
	}
	// 0.7〜1.0：ゆっくり戻る
	else
	{
		float k = (t - kEvasionInRate) / kEvasionOutRate;
		m_cameraPos = Math::Vector3::Lerp(m_cameraEvasionPos, m_cameraDefaultPos, k);

		// FOV補間
		m_fov = std::lerp(m_evasionFov, m_defaultFov, k);
		m_spCamera->SetProjectionMatrix(m_fov);
	}

	// 終了
	if (t >= 1.0f)
	{
		m_isEvasionCam = false;
		m_cameraPos = m_cameraDefaultPos;
		m_fov = m_defaultFov;
		m_spCamera->SetProjectionMatrix(m_fov);
	}

}

//マウスでカメラを回転させる
void CameraBase::UpdateRotateByMouse()
{
	if (MouseInfo::Instance().GetMouseFreeFlg()) { return; }
	if (!MouseInfo::Instance().GetFocusWindowFlg()) { return; }


	// マウスでカメラを回転させる処理
	POINT nowPos;
	GetCursorPos(&nowPos);

	POINT mouseMove{};
	mouseMove.x = nowPos.x - MouseInfo::Instance().GetWindowMousePos().x;
	mouseMove.y = nowPos.y - MouseInfo::Instance().GetWindowMousePos().y;

	MouseInfo::Instance().SetMousePosFixMousePos();

	// 実際にカメラを回転させる処理(0.15はただの補正値)
	m_degAng.x += mouseMove.y * kMouseSensitivity;
	m_degAng.y += mouseMove.x * kMouseSensitivity;

	// 回転制御
	m_degAng.x = std::clamp(m_degAng.x, -kPitchLimit, kPitchLimit);
}

//カメラの揺れの更新
//「ノイズ(どっちへ・どんなリズムで揺れるか)」×「今の強さ(どれくらいの大きさか)」で、位置と向きの揺れを決める
void CameraBase::ShakeUpdate()
{
	// 揺れていないときは、ずらさない・回さない
	if (m_shakeTimer <= 0.0f)
	{
		m_shakeOffset = Math::Vector3::Zero;
		m_shakeAngle = Math::Vector3::Zero;
		return;
	}

	// 残り時間を減らす（ヒットストップ中も揺れるように、実際の時間で減らす）
	m_shakeTimer -= DeltaTime::Instance().GetRealDeltaTime();
	if (m_shakeTimer <= 0.0f)
	{
		// 揺れ終わり。傾いたまま・ずれたまま残らないように戻す
		m_shakeTimer = 0.0f;
		m_shakeOffset = Math::Vector3::Zero;
		m_shakeAngle = Math::Vector3::Zero;
		return;
	}

	//---------- 今の強さ(包絡線) ----------
	// 残りの割合（揺らし始め = 1 → 終わり = 0）
	float rate = 0.0f;
	if (m_shakeTime > 0.0f)
	{
		rate = std::clamp(m_shakeTimer / m_shakeTime, 0.0f, 1.0f);
	}

	// 減衰曲線(累乗のイーズアウト)。指数が 2 なら今までと同じ、小さいほど揺れが長く残る
	// 全体倍率(kShakeGain)もここで掛けて、全部の揺れをまとめて調整できるようにする
	const float nowPower = m_shakePower * kShakeGain * std::pow(rate, kShakeDecayExp);

	//---------- ノイズ(-1〜1 の揺れの波) ----------
	// 毎フレーム乱数を引くと細かい「ブレ」になるので、決まった間隔でだけ目標を引き直して、その間はなめらかにつなぐ(バリューノイズ)
	// 目標を引き直す間隔(秒)。20Hz なら 0.05秒
	const float noiseInterval = 1.0f / kShakeFrequency;

	// 間隔の中でどこまで進んだか(実際の時間で進める。スロー中も同じ速さで揺れる)
	m_shakeNoiseTimer += DeltaTime::Instance().GetRealDeltaTime();

	// 間隔を過ぎたら次の目標へ(処理落ちで何回分も過ぎたときも追いつけるように while)
	while (m_shakeNoiseTimer >= noiseInterval)
	{
		// 0 に戻さず間隔だけ引く(余りを持ち越して、周期がずれないようにする)
		m_shakeNoiseTimer -= noiseInterval;

		// 今の目標を次の出発点にする(値が跳ばずにつながる)
		m_shakeNoiseFrom = m_shakeNoiseTo;

		// 左右(x)・上下(y)は、前と逆の向きにする(必ず行って戻るので、片寄らず「グラグラ」になる)
		const float signX = (m_shakeNoiseFrom.x >= 0.0f) ? -1.0f : 1.0f;
		const float signY = (m_shakeNoiseFrom.y >= 0.0f) ? -1.0f : 1.0f;
		m_shakeNoiseTo.x = std::abs(KdRandom::GetFloat(-1.0f, 1.0f)) * signX;
		m_shakeNoiseTo.y = std::abs(KdRandom::GetFloat(-1.0f, 1.0f)) * signY;

		// 傾き(z)は向きを決めずに乱数のまま(単調にならないように)
		m_shakeNoiseTo.z = KdRandom::GetFloat(-1.0f, 1.0f);
	}

	// 補間係数(出発点 = 0 → 目標 = 1)
	float s = m_shakeNoiseTimer / noiseInterval;

	// スムーズステップ(出発と到着で減速する3次曲線)。折り返しでカクッとならないようにする
	s = s * s * (kSmoothStepA - 2.0f * s);

	// 今のノイズの値(x：左右、y：上下、z：傾き。どれも -1〜1)
	const Math::Vector3 noise = Math::Vector3::Lerp(m_shakeNoiseFrom, m_shakeNoiseTo, s);

	//---------- 位置の揺れ(PreDraw で右方向・上方向にずらす) ----------
	m_shakeOffset.x = noise.x * nowPower * kShakePosScale;			// 横揺れ
	m_shakeOffset.y = noise.y * nowPower * kShakePosScale * kShakeYRate;	// 縦揺れは少し弱く
	m_shakeOffset.z = 0.0f;

	//---------- 向きの揺れ(度。PreDraw でカメラ自身の軸で回す) ----------
	// 位置と同じノイズを使うので、「右にずれながら右を向く」まとまった揺れになる
	m_shakeAngle.x = noise.y * nowPower * kShakePitchDeg;	// ピッチ（上下の首振り）
	m_shakeAngle.y = noise.x * nowPower * kShakeYawDeg;	// ヨー（左右の首振り）
	m_shakeAngle.z = noise.z * nowPower * kShakeRollDeg;	// ロール（画面の傾き）
}

//ズームの演出の更新
void CameraBase::FovPunchUpdate()
{
	if (!m_isFovPunch) { return; }
	if (m_isEvasionCam) 
	{
		m_fovPunchAmount = 0.0f;
		m_isFovPunch = false;
		return;
	}

	m_fovPunchTimer += DeltaTime::Instance().GetRealDeltaTime();

	float t = m_fovPunchTimer / m_fovPunchTime;

	t = std::clamp(t, 0.0f, 1.0f);
	float k = 0;
	if (t <= kFovPunchAttackRate)
	{
		float a = t / kFovPunchAttackRate;

		k = 1 - ((1 - a) * (1 - a));
	}
	else
	{
		float r = (t - kFovPunchAttackRate) / (1 - kFovPunchAttackRate);
		r = r * r * (3 - 2 * r);
		k = 1 - r;

	}

	m_fov = m_defaultFov - m_fovPunchAmount * k;

	if (t >= 1.0f)
	{
		m_fov = m_defaultFov;
		m_isFovPunch = false;
		m_fovPunchAmount = 0.0f;
	}

	m_spCamera->SetProjectionMatrix(m_fov);
}


//ロック中なら、左右の角度を敵の方へ回す
void CameraBase::UpdateRotateByLockOn()
{
	std::shared_ptr<KdGameObject> spLockOn = m_wpLockOnTarget.lock();
	if (!spLockOn) { return; }

	//追いかけている相手(プレイヤー)から敵への向き(水平)
	Math::Vector3 toEnemy = spLockOn->GetPos() - GetTargetPos();
	toEnemy.y = 0.0f;
	if (toEnemy.LengthSquared() < kMinLengthSq) { return; }

	//目標の左右の角度(度)。プレイヤーの m_angle と同じ atan2(x, z)
	float targetYaw = DirectX::XMConvertToDegrees(std::atan2(toEnemy.x, toEnemy.z));
	if (targetYaw < 0.0f) { targetYaw += kDegreePerTurn; }

	//今ある関数で、最短の向きに少しずつ回す
	RotateTowardsY(targetYaw, m_lockOnTurnSpeed);
}

//=============================================
// 取得
//=============================================

//カメラに映る範囲(視錐台)をワールド座標で取得
//戻り値 ... 視錐台
DirectX::BoundingFrustum CameraBase::GetBoundingFrustum()
{
	// プロジェクション行列からフラスタムを作成
	DirectX::BoundingFrustum localFrustum;
	DirectX::BoundingFrustum::CreateFromMatrix(localFrustum, m_spCamera->GetProjMatrix());

	// View の逆行列でワールド空間へ
	DirectX::XMMATRIX invView = DirectX::XMMatrixInverse(nullptr, m_spCamera->GetCameraViewMatrix());
	localFrustum.Transform(m_worldFrustum, invView);

	return m_worldFrustum;
}
