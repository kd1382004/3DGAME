//---- 自分のヘッダー ----
#include "LVExpDisplay.h"							//レベルと経験値の表示

//---- 便利機能 ----
#include"../../../Info/NumDraw/NumDraw.h"			//数字の画像描画
#include"../../../Info/AssetPath/AssetPath.h"		//Assetのファイルのパス
#include"../../../Info/Constant/Constant.h"		//2つ以上のファイルで使う定数

namespace
{
	//---- 位置(レベルの枠の中心からの相対位置) ----

	//「レベル」の文字の左端
	const Math::Vector2 kLVLabelOffset = { 46.0f, 22.0f };
	//経験値バーの左端(上下は真ん中)
	const Math::Vector2 kExpBarOffset = { 46.0f, -10.0f };
	//「EXP」の文字の左端
	const Math::Vector2 kExpLabelOffset = { 46.0f, -42.0f };

	//---- 大きさ ----

	//レベルの枠の拡大率(元の画像は 21×20)
	constexpr float kLVFrameScale = 3.0f;
	//レベルの数字を枠の内側に収める割合
	constexpr float kLVNumWidthRate = 0.8f;
	//経験値バーの大きさ(金色の縁を含む)
	const Math::Vector2 kExpBarSize = { 212.0f, 22.0f };
	//縁の太さ
	constexpr float kExpBarEdge = 2.0f;
	//目盛りの数(10%ごと)
	constexpr int kExpBarScaleNum = 10;
	//経験値の数字の大きさの倍率(元の画像は1文字 9×14)
	constexpr float kExpNumSize = 2.0f;
	//文字と数字のあいだの空き
	constexpr float kTextGap = 8.0f;

	//---- 色 ----

	const Math::Color kExpBarGold = { 232.0f / 255.0f, 180.0f / 255.0f, 90.0f / 255.0f, 1.0f };		//縁(右のアイコン枠と同じ金色)
	const Math::Color kExpBarDark = { 37.0f / 255.0f, 27.0f / 255.0f, 20.0f / 255.0f, 1.0f };		//空の部分
	const Math::Color kExpFillColor = { 153.0f / 255.0f, 217.0f / 255.0f, 234.0f / 255.0f, 1.0f };	//中身(HUD と同じ水色)
	const Math::Color kExpBarScaleColor = { 37.0f / 255.0f, 27.0f / 255.0f, 20.0f / 255.0f, 0.5f };	//目盛り
	const Math::Color kLVUpNumColor = { 0.6f, 1.0f, 0.6f, 1.0f };									//上がったレベルの数(緑)
}

//=============================================
// 基本の処理
//=============================================

//初期化(画像の読み込み)
void LVExpDisplay::Init()
{
	auto loadTex = [](std::shared_ptr<KdTexture>& _spTex, const char* _path)
		{
			if (_spTex) { return; }
			_spTex = std::make_shared<KdTexture>();
			_spTex->Load(_path);
		};
	loadTex(m_spLVFrameTex, kLVFrameTexPath);
	loadTex(m_spExpFillTex, kExpFillTexPath);
	loadTex(m_spBarTex, kPlayerStatusBackTexPath);
	loadTex(m_spLVLabelTex, kPlayerStatusLVLabelTexPath);
	loadTex(m_spExpLabelTex, kPlayerStatusExpLabelTexPath);
	loadTex(m_spSlashTex, kPlayerStatusSlashTexPath);
	loadTex(m_spPlusTex, kPlusTexPath);
}

//2Dの描画
void LVExpDisplay::Draw()
{
	DrawLVFrame();
	DrawLVLabel();
	DrawExpBar();
	DrawExpNum();
}

//=============================================
// 設定
//=============================================

//表示する値をセット
// _LV ... レベル
// _nowExp ... 今持っている経験値
// _nextExp ... 次のレベルまでに必要な経験値
void LVExpDisplay::SetValue(int _LV, int _nowExp, int _nextExp)
{
	m_LV = _LV;
	m_nowExp = std::max(0, _nowExp);
	m_nextExp = std::max(0, _nextExp);
	m_expPercent = (m_nextExp > 0) ? std::clamp(static_cast<float>(m_nowExp) / m_nextExp, 0.0f, 1.0f) : 0.0f;
}

//=============================================
// その他の処理
//=============================================

//レベルの枠と中身と数字を描く
void LVExpDisplay::DrawLVFrame()
{
	if (!m_spLVFrameTex) { return; }

	auto& sprite = KdShaderManager::Instance().m_spriteShader;

	const float frameW = m_spLVFrameTex->GetWidth() * kLVFrameScale;
	const float frameH = m_spLVFrameTex->GetHeight() * kLVFrameScale;
	sprite.DrawTex(m_spLVFrameTex, m_framePos.x, m_framePos.y, frameW, frameH, nullptr, &kWhiteColor);

	//中身(枠の内側と同じ大きさの画像の、下から割合分だけ)
	if (m_spExpFillTex && m_expPercent > 0.0f)
	{
		const float texW = static_cast<float>(m_spExpFillTex->GetWidth());
		const float texH = static_cast<float>(m_spExpFillTex->GetHeight());
		const long fillH = static_cast<long>(std::round(texH * m_expPercent));
		if (fillH > 0)
		{
			Math::Rectangle rect = { 0, static_cast<long>(texH) - fillH, static_cast<long>(texW), fillH };
			const float bottomY = m_framePos.y - texH * kLVFrameScale * 0.5f;
			sprite.DrawTex(m_spExpFillTex, m_framePos.x, bottomY, texW * kLVFrameScale, fillH * kLVFrameScale, &rect, &kExpFillColor, { 0.5f, 0.0f });
		}
	}

	//レベルの数字
	NumDraw::GetInstance().Draw(m_LV, CAligned, m_framePos, kWhiteColor, kLVFrameScale, false, -1, { frameW * kLVNumWidthRate, frameH * kLVNumWidthRate });
}

//経験値バーを描く
void LVExpDisplay::DrawExpBar()
{
	if (!m_spBarTex) { return; }

	auto& sprite = KdShaderManager::Instance().m_spriteShader;
	const Math::Vector2 leftCenter = { 0.0f, 0.5f };
	const Math::Vector2 barPos = m_framePos + kExpBarOffset;
	const float innerX = barPos.x + kExpBarEdge;
	const float innerW = kExpBarSize.x - kExpBarEdge * 2.0f;
	const float innerH = kExpBarSize.y - kExpBarEdge * 2.0f;

	sprite.DrawTex(m_spBarTex, barPos.x, barPos.y, kExpBarSize.x, kExpBarSize.y, nullptr, &kExpBarGold, leftCenter);
	sprite.DrawTex(m_spBarTex, innerX, barPos.y, innerW, innerH, nullptr, &kExpBarDark, leftCenter);

	const float fillW = std::round(innerW * m_expPercent);
	if (fillW > 0.0f)
	{
		sprite.DrawTex(m_spBarTex, innerX, barPos.y, fillW, innerH, nullptr, &kExpFillColor, leftCenter);
	}

	//目盛り(10%ごと)
	for (int i = 1; i < kExpBarScaleNum; i++)
	{
		const float x = std::round(innerX + innerW * i / kExpBarScaleNum);
		sprite.DrawTex(m_spBarTex, x, barPos.y, kExpBarEdge, innerH - kExpBarEdge * 2.0f, nullptr, &kExpBarScaleColor);
	}
}

//「EXP 今の量 / 次までの量」を描く
void LVExpDisplay::DrawExpNum()
{
	auto& sprite = KdShaderManager::Instance().m_spriteShader;
	const Math::Vector2 labelPos = m_framePos + kExpLabelOffset;

	//「EXP」
	float labelW = 0.0f;
	if (m_spExpLabelTex)
	{
		sprite.DrawTex(m_spExpLabelTex, labelPos.x, labelPos.y, nullptr, nullptr, { 0.0f, 0.5f });
		labelW = static_cast<float>(m_spExpLabelTex->GetWidth());
	}

	//「EXP」の右からバーの右端までに収まるよう、桁が多いときは数字を小さくする
	const float rightX = m_framePos.x + kExpBarOffset.x + kExpBarSize.x;
	const float availW = rightX - (labelPos.x + labelW + kTextGap);
	const int charNum = static_cast<int>(std::to_string(m_nowExp).size() + std::to_string(m_nextExp).size()) + 1;	//+1 は「/」
	const float baseCharW = static_cast<float>(NumDraw::GetInstance().GetCharWidth());
	float numSize = kExpNumSize;
	if (baseCharW > 0.0f && baseCharW * numSize * charNum > availW)
	{
		numSize = availW / (baseCharW * charNum);
	}
	const float charW = baseCharW * numSize;
	const float charH = NumDraw::GetInstance().GetCharHeight() * numSize;

	//次までの量(右端)
	NumDraw::GetInstance().Draw(m_nextExp, RAligned, { rightX, labelPos.y }, kWhiteColor, numSize);
	const float nextW = charW * std::to_string(m_nextExp).size();

	//「/」
	const float slashX = rightX - nextW - charW * 0.5f;
	if (m_spSlashTex)
	{
		sprite.DrawTex(m_spSlashTex, slashX, labelPos.y, charW, charH, nullptr, &kWhiteColor);
	}

	//今の量(「/」の左)
	NumDraw::GetInstance().Draw(m_nowExp, RAligned, { slashX - charW * 0.5f, labelPos.y }, kWhiteColor, numSize);
}

//「レベル」の文字と「+上がった数」を描く
void LVExpDisplay::DrawLVLabel()
{
	if (!m_spLVLabelTex) { return; }

	auto& sprite = KdShaderManager::Instance().m_spriteShader;
	const Math::Vector2 labelPos = m_framePos + kLVLabelOffset;
	sprite.DrawTex(m_spLVLabelTex, labelPos.x, labelPos.y, nullptr, nullptr, { 0.0f, 0.5f });

	//上がったレベルの数(緑で「+3」のように)
	if (m_LVUpNum <= 0) { return; }

	const float charW = NumDraw::GetInstance().GetCharWidth() * kExpNumSize;
	const float charH = NumDraw::GetInstance().GetCharHeight() * kExpNumSize;
	const float plusX = labelPos.x + m_spLVLabelTex->GetWidth() + kTextGap + charW * 0.5f;
	if (m_spPlusTex)
	{
		sprite.DrawTex(m_spPlusTex, plusX, labelPos.y, charW, charH, nullptr, &kLVUpNumColor);
	}
	NumDraw::GetInstance().Draw(m_LVUpNum, LAligned, { plusX + charW * 0.5f, labelPos.y }, kLVUpNumColor, kExpNumSize);
}
