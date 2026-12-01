//---- 自分のヘッダー ----
#include "FloorBase.h"		//床

//初期化
void FloorBase::Init()
{
	if (!m_spModel)
	{
		m_spModel = std::make_shared<KdModelWork>();
		//モデルがセットされていないときの予備(普段は MapGenerate がマップの種類に合わせてセットする)
		m_spModel->SetModelData("Asset/Models/Terrains/Map/Dungeon/Floor/Base.gltf");

	}

	if (!m_pCollider)
	{
		m_pCollider = std::make_unique<KdCollider>();
		m_pCollider->RegisterCollisionShape("Floor", m_spModel, KdCollider::TypeGround | KdCollider::TypeCameraOcclusion);
	}

	MapBase::Init();
}

//更新
void FloorBase::Update()
{

}
