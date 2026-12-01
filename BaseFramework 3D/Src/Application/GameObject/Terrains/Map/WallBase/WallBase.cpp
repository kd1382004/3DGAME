//---- 自分のヘッダー ----
#include "WallBase.h"		//壁

//初期化
void WallBase::Init()
{
	if (!m_spModel)
	{
		m_spModel = std::make_shared<KdModelWork>();
		//モデルがセットされていないときの予備(普段は MapGenerate がマップの種類に合わせてセットする)
		m_spModel->SetModelData("Asset/Models/Terrains/Map/Dungeon/Wall/Base.gltf");
	}



	if (!m_pCollider)
	{
		m_pCollider = std::make_unique<KdCollider>();
		m_pCollider->RegisterCollisionShape("Wall", m_spModel, KdCollider::TypeBump | KdCollider::TypeCameraOcclusion);
	}

	MapBase::Init();
}

//更新
void WallBase::Update()
{

}
