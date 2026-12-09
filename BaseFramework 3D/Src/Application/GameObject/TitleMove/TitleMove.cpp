//---- 自分のヘッダー ----
#include "TitleMove.h"										//タイトル画面で歩き回るキャラ

//---- カメラ ----
#include"../Camera/CameraBase.h"							//カメラの基底クラス

//---- マップ ----
#include "../Terrains/Map/MapManager.h"		//マップの管理・経路探索
#include"../../Info/Constant/Constant.h"		//2つ以上のファイルで使う定数

namespace
{
	//逆向きとみなす内積
	constexpr float kTurnBackDot = 0.2f;
	//カメラが向きを変える速さ(1秒あたりの角度)
	constexpr float kCameraTurnSpeed = 60.0f;
}

//=============================================
// コンストラクタ・デストラクタ
//=============================================

//コンストラクタ
TitleMove::TitleMove()
{

}

//=============================================
// 基本の処理
//=============================================

//更新(経路に沿って動く)
void TitleMove::Update()
{
	auto spMap = m_wpMapManager.lock();
	if (!spMap) return;

	const float dt = DeltaTime::Instance().GetGameDeltaTime();

	//========================
	// 重力
	//========================
	m_pos.y -= m_gravity * dt;
	m_gravity += m_gravityPower * dt;

	if (m_moveFlg)
	{
		//--------------------------------------
		// 経路未生成ならA*
		//--------------------------------------
		if (m_path.empty())
		{
			Node* startNode = spMap->WorldToNode(m_pos);
			Node* goalNode = spMap->WorldToNode(m_nextPos);

			if (startNode &&
				goalNode &&
				startNode != goalNode)
			{
				m_path = spMap->FindPath(startNode, goalNode);
				m_pathIndex = 0;

				// 現在ノードを飛ばす
				if (m_path.size() > 1)
				{
					Math::Vector3 p0 =
						spMap->NodeToWorld(m_path[0]);

					Math::Vector3 toP0 = p0 - m_pos;
					toP0.y = 0;

					if (toP0.Length() < m_nodeNearDistance)
					{
						m_pathIndex = 1;
					}
				}
			}

			if (m_path.empty())
			{
				m_moveFlg = false;
				m_nowWait = m_waitMax;
				m_moveVec = Math::Vector3::Zero;
				return;
			}
		}

		//--------------------------------------
		// 経路追従
		//--------------------------------------
		while (m_pathIndex < (int)m_path.size())
		{
			Node* targetNode = m_path[m_pathIndex];

			Math::Vector3 targetPos =
				spMap->NodeToWorld(targetNode);

			Math::Vector3 toNode =
				targetPos - m_pos;

			toNode.y = 0;

			float dist = toNode.Length();

			float dot = 1.0f;

			if (
				m_moveVec.LengthSquared() > kMinLengthSq &&
				toNode.LengthSquared() > kMinLengthSq)
			{
				Math::Vector3 dirToNode = toNode;
				dirToNode.Normalize();

				Math::Vector3 moveDir = m_moveVec;
				moveDir.Normalize();

				dot = dirToNode.Dot(moveDir);
			}

			bool isNear =
				(dist < m_nodeNearDistance);

			bool isPassed =
				(m_pathIndex > 0 && dot < -kTurnBackDot);

			if (isNear || isPassed)
			{
				m_pathIndex++;
			}
			else
			{
				break;
			}
		}

		//--------------------------------------
		// 次ノードへ移動
		//--------------------------------------
		if (m_pathIndex < (int)m_path.size())
		{
			Node* targetNode =
				m_path[m_pathIndex];

			Math::Vector3 targetPos =
				spMap->NodeToWorld(targetNode);

			Math::Vector3 moveDir =
				targetPos - m_pos;

			moveDir.y = 0;

			if (moveDir.LengthSquared() > kMinLengthSq)
			{
				moveDir.Normalize();
				m_moveVec = moveDir;
			}
		}
		else
		{
			//--------------------------------------
			// 到着
			//--------------------------------------
			m_moveFlg = false;
			m_nowWait = m_waitMax;

			m_moveVec = Math::Vector3::Zero;

			m_path.clear();
			m_pathIndex = 0;
		}
	}
	else
	{
		m_moveVec = Math::Vector3::Zero;

		m_nowWait -= dt;

		if (m_nowWait <= 0.0f)
		{
			m_moveFlg = true;

			SetNextPos(
				spMap->GetRandomPos());

			m_path.clear();
			m_pathIndex = 0;
		}
	}

	auto spCamera = m_wpCamera.lock();
	bool isFacing = false;
	if (spCamera)
	{
		const Math::Vector3& moveVec = m_moveVec;
		// 移動ベクトルがある時のみ回転（停止時は直前の向きをキープ）
		if (moveVec.LengthSquared() > kMinLengthSq)
		{
			// XZ平面の進行方向からYaw角度(度数法)を算出
			float targetYaw = DirectX::XMConvertToDegrees(std::atan2(moveVec.x, moveVec.z));
			// 第2引数で最大回転速度（度/秒）を指定して回転
			isFacing = spCamera->RotateTowardsY(targetYaw, kCameraTurnSpeed);
		}
	}


	//--------------------------------------
	// 移動
	//--------------------------------------
	if (isFacing)
	{
		m_pos += m_moveVec * m_speed * dt;

	}
	SetPos(m_pos);
}

//更新後の処理
void TitleMove::PostUpdate()
{
	CharacterBase::PostUpdate();
}
