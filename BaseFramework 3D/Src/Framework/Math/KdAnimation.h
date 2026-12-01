#pragma once

// アニメーションキー(クォータニオン
struct KdAnimKeyQuaternion
{
	float				m_time = 0;		// 時間
	Math::Quaternion	m_quat;			// クォータニオンデータ
};

// アニメーションキー(ベクトル
struct KdAnimKeyVector3
{
	float				m_time = 0;		// 時間
	Math::Vector3		m_vec;			// 3Dベクトルデータ
};

//============================
// アニメーションデータ
//============================
struct KdAnimationData
{
	// アニメーション名
	std::string		m_name;
	// アニメの長さ
	float			m_maxLength = 0;

	// １ノードのアニメーションデータ
	struct Node
	{
		int			m_nodeOffset = -1;	// 対象モデルノードのOffset値

		// 各チャンネル
		std::vector<KdAnimKeyVector3>		m_translations;	// 位置キーリスト
		std::vector<KdAnimKeyQuaternion>	m_rotations;	// 回転キーリスト
		std::vector<KdAnimKeyVector3>		m_scales;		// 拡縮キーリスト

		void Interpolate(Math::Matrix& rDst, float time);
		bool InterpolateTranslations(Math::Vector3& result, float time);
		bool InterpolateRotations(Math::Quaternion& result, float time);
		bool InterpolateScales(Math::Vector3& result, float time);
	};

	// 全ノード用アニメーションデータ
	std::vector<Node>	m_nodes;
};

class KdAnimator
{
public:

	inline void SetAnimation(const std::shared_ptr<KdAnimationData>& rData, bool isLoop = true)
	{
		m_spAnimation = rData;
		m_isLoop = isLoop;

		m_time = 0.0f;
	}

	// アニメーションが終了してる？
	bool IsAnimationEnd() const
	{
		if (m_spAnimation == nullptr) { return true; }
		if (m_time >= m_spAnimation->m_maxLength) { return true; }

		return false;
	}

	// アニメーションの更新
	//speed...１秒で何フレーム進むか
	void AdvanceTime(std::vector<KdModelWork::Node>& rNodes, float speed = 1.0f);

	float GetTime() const
	{
		return m_time;
	}

	float GetMaxLength() const
	{
		if (!m_spAnimation) return 0.0f;
		return m_spAnimation->m_maxLength;
	}


	//自分追加
	//アニメーション進み具合(0.0～1.0)
	float GetAnimeProgress()
	{
		if (!m_spAnimation) { return 0.0f; }

		return m_time / m_spAnimation->m_maxLength;
	}


	// _forceRestart : 同じモーションでも最初からやり直す(敵の連続攻撃で同じアニメを続けて出すとき用)
	void CrossFade(const std::shared_ptr<KdAnimationData>& next, float fadeSec, bool isLoop = true, bool _forceRestart = false)
	{
		if (m_spAnimation == next && !_forceRestart) { return; } // 同じモーションなら何もしない
		m_spPrevAnimation = m_spAnimation;
		m_prevTime = m_time;
		m_prevIsLoop = m_isLoop;
		m_fadeTime = 0.0f;
		m_fadeLength = fadeSec;
		SetAnimation(next, isLoop);
	}

private:

	std::shared_ptr<KdAnimationData>	m_spAnimation = nullptr;	// 再生するアニメーションデータ

	float m_time = 0.0f;

	bool m_isLoop = false;


	//自分追加
	std::shared_ptr<KdAnimationData> m_spPrevAnimation = nullptr; // 前のモーション
	float m_prevTime = 0.0f;   // 前のモーションの再生位置
	bool  m_prevIsLoop = false;
	float m_fadeTime = 0.0f;   // フェード開始からの経過秒
	float m_fadeLength = 0.0f;   // フェードにかける秒数


	struct SRT { Math::Vector3 s; Math::Quaternion r; Math::Vector3 t; };
	void SamplePose(KdAnimationData& anim, float time, std::vector<SRT>& out);
};
