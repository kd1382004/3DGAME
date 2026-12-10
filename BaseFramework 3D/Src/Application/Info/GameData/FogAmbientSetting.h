#pragma once

//フォグ(霧)とアンビエント(環境光)の設定(FogAmbientJsonSave.json の中身)
struct FogAmbientSetting
{
	//フォグの色
	Math::Vector3 m_fogColor = { 0.35f, 0.35f, 0.38f };

	//フォグの濃さ
	float m_fogDensity = 0.02f;

	//このゲームのデフォルトのアンビエント
	Math::Vector4 m_ambient = { 1.0f, 1.0f, 1.0f, 1.0f };
};
