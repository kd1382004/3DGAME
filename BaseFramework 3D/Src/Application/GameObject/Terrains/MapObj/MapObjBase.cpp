//---- 自分のヘッダー ----
#include "MapObjBase.h"						//マップオブジェクトの基底クラス

//---- シーン ----
#include"../../../Scene/SceneManager.h"		//シーンの管理
#include"../../../Info/Constant/Constant.h"		//2つ以上のファイルで使う定数



//フェード(ディゾルブ)をかけてモデルを描く
//消え終わっていたら何も描かない
// _model ... 描くモデル
// _isEdge ... ディゾルブの縁を光らせるか(影の描画では false)
void MapObjBase::DrawModelWithFade(KdModelWork& _model, bool _isEdge)
{

	if (m_fader.IsHidden()) { return; }

	auto& shader = KdShaderManager::Instance().m_StandardShader;

	if (_isEdge)
	{
		float         edgeRange = kEdgeRange;
		Math::Vector3 edgeColor = { SceneManager::Instance().GetFogColor()};
		shader.SetDissolve(m_fader.GetDissolve(), &edgeRange, &edgeColor);
	}
	else
	{
		shader.SetDissolve(m_fader.GetDissolve());
	}

	shader.DrawModel(_model, m_mWorld);

	// 後片付け
	shader.SetDissolve(0.0f);
}

