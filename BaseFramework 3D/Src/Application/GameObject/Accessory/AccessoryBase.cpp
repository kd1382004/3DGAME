//---- 自分のヘッダー ----
#include "AccessoryBase.h"		//アクセサリーの基底クラス

//初期化
void AccessoryBase::Init()
{}

//更新
void AccessoryBase::Update()
{}

//更新後の処理(親の行列に合わせて位置を決める)
void AccessoryBase::PostUpdate()
{}

//影の描画
void AccessoryBase::GenerateDepthMapFromLight()
{}

//ライトありの描画
void AccessoryBase::DrawLit()
{}

//光る部分の描画
void AccessoryBase::DrawBright()
{}
