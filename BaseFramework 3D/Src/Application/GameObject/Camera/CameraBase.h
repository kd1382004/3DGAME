#pragma once

//カメラの基底クラス
class CameraBase : public KdGameObject
{
public:

	//---- コンストラクタ・デストラクタ ----

	//コンストラクタ
	CameraBase() {}
	//デストラクタ
	virtual ~CameraBase()	override {}

	//---- 基本の処理 ----

	//初期化
	void Init()				override;
	//更新
	void Update()				override;
	//更新後の処理
	void PostUpdate()			override;
	//描画前の処理(カメラをセット)
	void PreDraw()			override;

	//---- 取得 ----

	// 「絶対変更しません！見るだけ！」な書き方
	const std::shared_ptr<KdCamera>& GetCamera() const
	{
		return m_spCamera;
	}

	// 「中身弄るかもね」な書き方
	std::shared_ptr<KdCamera> WorkCamera() const
	{
		return m_spCamera;
	}

	//カメラの回転行列を取得
	//戻り値 ... 回転行列
	const Math::Matrix GetRotationMatrix()const
	{
		return Math::Matrix::CreateFromYawPitchRoll(
			DirectX::XMConvertToRadians(m_degAng.y),
			DirectX::XMConvertToRadians(m_degAng.x),
			DirectX::XMConvertToRadians(m_degAng.z));
	}

	//カメラのY軸回転だけの行列を取得
	//戻り値 ... Y軸の回転行列
	const Math::Matrix GetRotationYMatrix() const
	{
		return Math::Matrix::CreateRotationY(
			DirectX::XMConvertToRadians(m_degAng.y));
	}

	//カメラに映る範囲(視錐台)をワールド座標で取得
	//戻り値 ... 視錐台
	DirectX::BoundingFrustum GetBoundingFrustum()
	{
		// プロジェクション行列からフラスタムを作成
		DirectX::BoundingFrustum localFrustum;
		DirectX::BoundingFrustum::CreateFromMatrix(localFrustum, m_spCamera->GetProjMatrix());

		// View の逆行列でワールド空間へ
		DirectX::XMMATRIX invView = DirectX::XMMatrixInverse(nullptr, m_spCamera->GetCameraViewMatrix());
		localFrustum.Transform(m_worldFrustum, invView);

		return m_worldFrustum;
	}

	// 追いかけている相手（プレイヤー）の位置。いなければカメラの位置
	Math::Vector3 GetTargetPos() const
	{
		if (auto spTarget = m_wpTarget.lock()) { return spTarget->GetPos(); }
		return GetPos();
	}

	//---- 設定 ----

	//追いかける相手をセット
	// _spTarget ... 追いかける相手(プレイヤーなど)
	void SetTarget(const std::shared_ptr<KdGameObject>& _spTarget);

	//カメラの当たり判定をするオブジェクトを追加
	// _spObject ... 当たり判定をするオブジェクト
	void RegisterHitObject(const std::shared_ptr<KdGameObject>& _spObject)
	{
		m_wpHitObjectList.push_back(_spObject);
	}

	//ターゲットとカメラの間にあるかどうか確認したいものを入れる
	// _spObject ... 確認したいオブジェクト
	void ResolveCameraOcclusionObject(const std::shared_ptr<KdGameObject>& _spObject)
	{
		m_cameraOcclusionObjects.push_back(_spObject);
	}

	//回避成功したら呼ぶ
	// _time ... 　近づけてから戻るまでの時間
	void SetEvasionCamera(float _time);

	//カメラとターゲットの間を調べるオブジェクトのリストを空にする
	void ClearCameraOcclusionObject() { m_cameraOcclusionObjects.clear(); }

	//ロックオンの相手をセット(外すときは nullptr)
	// _spTarget ... 狙っている敵
	void SetLockOnTarget(const std::shared_ptr<KdGameObject>& _spTarget) { m_wpLockOnTarget = _spTarget; }

	//---- その他の処理 ----

	//自分追加
	//ターゲットとカメラの間にオブジェクトがあるかどうか
	void ResolveCameraOcclusion();

	// 目標のYaw角度(度数法)に向けて制限付きで回転させる
	// _maxSpeedDegPerSec ... 1秒あたりの最大回転角度
	//向き切ったかどうかを返す
	// _targetYawDeg ... 目標のYaw角度(度)
	bool RotateTowardsY(float _targetYawDeg, float _maxSpeedDegPerSec);

	// カメラを揺らす
	// _time ... 揺らす秒数（この時間でだんだん弱まって止まる）
	// _power ... 揺らす強さ（揺れ幅。目安は 0.05〜0.3 くらい）
	void Shake(float _time, float _power);

	//画面を一瞬ズームする(視野角を狭めてから戻す)
	// _amount ... 狭める角度(度)
	// _time   ... 戻るまでの時間(秒)
	void FovPunch(float _amount, float _time);

protected:

	//---- メンバ変数 ----

	//ワールド座標での視錐台
	DirectX::BoundingFrustum m_worldFrustum;

	//回避成功
	float m_evasionCamTime = 0.0f;
	//回避成功のカメラの残り時間
	float m_evasionCamTimer = 0.0f;
	//回避成功のカメラ中か
	bool  m_isEvasionCam = false;
	//回避成功のときにカメラを動かす位置
	Math::Vector3 m_cameraEvasionPos = { 0,0,0 };

	// カメラ回転用角度
	Math::Vector3								m_degAng = Math::Vector3::Zero;

	//カメラ本体
	std::shared_ptr<KdCamera>					m_spCamera = nullptr;
	//追いかける相手
	std::weak_ptr<KdGameObject>					m_wpTarget;
	//カメラの当たり判定をするオブジェクトのリスト
	std::vector<std::weak_ptr<KdGameObject>>	m_wpHitObjectList{};

	//ターゲットからのカメラの位置
	Math::Matrix								m_mLocalPos = Math::Matrix::Identity;
	//カメラの回転
	Math::Matrix								m_mRotation = Math::Matrix::Identity;

	//カメラの基準点・注視点
	Math::Vector3 m_cameraPos = { 0,0,0 };
	//カメラのデフォルトの位置
	Math::Vector3 m_cameraDefaultPos = { 0,0,0 };

	//自分追加
	//ターゲットとカメラの間にあるかどうか確認したいものを入れる
	std::list<std::weak_ptr<KdGameObject>>	m_cameraOcclusionObjects;

	//当たり判定をする半径(この円ないならあたり判定)
	float m_detectRange = 0.0f;

	//ターゲットの1フレーム前の座標
	Math::Vector3 m_targetOldPos;


	//今の視野角(度)
	float m_fov = 60;
	//通常の視野角(度)
	float m_defaultFov = 60;
	//回避成功したときの視野角(度)
	float m_evasionFov = 80;

	//---------- カメラの揺れ ----------
	// 揺れの残り時間（秒）。0 になったら揺れていない
	float m_shakeTimer = 0.0f;

	// 揺らし始めたときの全体の時間（秒）。残り時間との割合で、だんだん弱めるのに使う
	float m_shakeTime = 0.0f;

	// 揺らす強さ（揺れ幅）
	float m_shakePower = 0.0f;

	// 揺れで今ずらしている量（x：右方向、y：上方向）
	Math::Vector3 m_shakeOffset = Math::Vector3::Zero;

	// 揺れで今回している角度（x：ピッチ、y：ヨー、z：ロール。度）
	Math::Vector3 m_shakeAngle = Math::Vector3::Zero;

	// 揺れのノイズの補間の始点・終点（-1〜1 の乱数3つ。x：左右、y：上下、z：傾き）
	Math::Vector3 m_shakeNoiseFrom = Math::Vector3::Zero;
	Math::Vector3 m_shakeNoiseTo = Math::Vector3::Zero;

	// 始点から終点へ向かってからの時間（秒）
	float m_shakeNoiseTimer = 0.0f;

	// 全部の揺れにかける全体倍率
	const float kShakeGain = 2.0f;

	// 位置の揺れの倍率
	const float kShakePosScale = 1.0f;

	// 強さ 1.0 のときの最大角度（度）。ヨー：左右、ピッチ：上下、ロール：傾き
	const float kShakeYawDeg = 2.0f;
	const float kShakePitchDeg = 1.5f;
	const float kShakeRollDeg = 1.0f;

	// 減衰の指
	const float kShakeDecayExp = 1.5f;

	// 1秒間に揺れの向きを引き直す回数（Hz）
	const float kShakeFrequency = 20.0f;

	//---------- ロックオン ----------

	//ロックオンの相手
	std::weak_ptr<KdGameObject> m_wpLockOnTarget;

	//ロック中にカメラが敵へ向く速さ(1秒あたりの最大角度)
	float m_lockOnTurnSpeed = 360.0f;

	bool m_isFovPunch = false;
	float m_fovPunchTimer = 0.0f;
	float m_fovPunchTime = 0.0f;
	float m_fovPunchAmount = 0.0f;

	const float kFovPunchAttackRate = 0.2f;
	const float kFovPunchMaxAmount = 12.0f;

	//---- その他の処理 ----

	//回避成功のカメラの更新
	void EvasionCamera();

	//マウスでカメラを回転させる
	void UpdateRotateByMouse();

	//カメラの揺れの更新
	void ShakeUpdate();

	//ズームの演出の更新
	void FovPunchUpdate();

	//ロック中なら、左右の角度を敵の方へ回す
	void UpdateRotateByLockOn();
};