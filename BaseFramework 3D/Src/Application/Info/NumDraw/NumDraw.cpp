//---- 自分のヘッダー ----
#include "NumDraw.h"		//数字の画像描画

//---- 標準ライブラリ ----
#include <string>			//文字列
#include <vector>			//可変長配列(std::vector)
#include <cmath>			//数学関数

//数字を画像で描く
// _num ... 表示したい数字(整数)
// _aligned ... どちらに揃えるか(LAligned:左揃え / RAligned:右揃え / CAligned:中央揃え)
// _pos ... _alignedで揃えた側の端の座標(上下は真ん中)
// _color ... 色
// _size ... 大きさの倍率(元の画像は1文字9×14)
// _separator ... 3桁ごとにカンマを入れるか
// _digit ... 表示する桁数(足りない分は0で埋める。-1ならそのままの桁)
// _maxSize ... 超えてはいけない大きさ(横・縦。0なら制限なし。超えるときは倍率を下げて収める)
void NumDraw::Draw(long _num, Aligned _aligned, Math::Vector2 _pos, Math::Color _color, float _size, bool _separator, int _digit, Math::Vector2 _maxSize)
{
	if (!m_spTex) return;

	// ドット絵フォントのにじみ・隣の文字の映り込み(縦線)を防ぐため、ポイントフィルタリング(Point_Clamp)で描画
	KdShaderManager::Instance().m_spriteShader.Begin(false);

	// 1. 数値を文字列化（桁数指定のパディング処理も含む）
	long num = std::abs(_num);
	std::string numStr = std::to_string(num);

	// _digitが指定されていれば、その桁数になるように先頭を'0'で埋める
	if (_digit > (int)numStr.size())
	{
		numStr = std::string(_digit - numStr.size(), '0') + numStr;
	}

	// 2. 描画するスプライトインデックス（0〜9: 数字, 10: カンマ）の配列を作成
	std::vector<int> glyphs;
	int numLen = static_cast<int>(numStr.size());

	for (int i = 0; i < numLen; i++)
	{
		int digit = numStr[i] - '0';
		glyphs.push_back(digit);

		// 3桁区切りのカンマ判定 (右からの桁数位置)
		int distFromRight = numLen - 1 - i;
		if (_separator && distFromRight > 0 && distFromRight % 3 == 0)
		{
			glyphs.push_back(10); // 10番目のスプライトがカンマ ','
		}
	}

	// 3. 各文字の描画サイズと位置を計算して描画
	float charW = m_recX * _size;
	float charH = m_recY * _size;
	int totalGlyphs = static_cast<int>(glyphs.size());

	// 超えてはいけない大きさがあれば、横・縦それぞれの倍率を下げて収める
	// 横 … 全部の文字を並べた幅が _maxSize.x を超えたら、1文字の幅を縮める
	if (_maxSize.x > 0.0f && totalGlyphs > 0 && charW * totalGlyphs > _maxSize.x)
	{
		charW = _maxSize.x / totalGlyphs;
	}
	// 縦 … 1文字の高さが _maxSize.y を超えたら、高さを縮める
	if (_maxSize.y > 0.0f && charH > _maxSize.y)
	{
		charH = _maxSize.y;
	}

	for (int k = 0; k < totalGlyphs; k++)
	{
		Math::Rectangle srcRect = { m_recX * glyphs[k], 0, m_recX, m_recY };
		Math::Vector2 drawPos = _pos;

		switch (_aligned)
		{
		case LAligned:
			// 左揃え：_pos から右方向へ順番に配置（_pos.x が左端）
			drawPos.x = _pos.x + (k + 0.5f) * charW;
			break;

		case RAligned:
			// 右揃え：_pos を右端として、左方向へ戻って配置（_pos.x が右端）
			drawPos.x = _pos.x - (totalGlyphs - k - 0.5f) * charW;
			break;

		case CAligned:
			// 中央揃え：_pos を全体の中央とする
			drawPos.x = _pos.x + (k - totalGlyphs / 2.0f + 0.5f) * charW;
			break;

		default:
			break;
		}


		KdShaderManager::Instance().m_spriteShader.DrawTex(
			m_spTex,
			(int)drawPos.x,
			(int)drawPos.y,
			(int)charW,
			(int)charH,
			&srcRect,
			&_color
		);
	}

	// 描画終了
	KdShaderManager::Instance().m_spriteShader.End();
}

//初期化(数字の画像の読み込み)
void NumDraw::Init()
{
	m_spTex = std::make_shared<KdTexture>();
	m_spTex->Load("Asset/Textures/Num/pixel-letters-7-8x14_transparent.png");
	if (m_spTex)
	{
		// 横99px / 11スプライト (0~9 + カンマ,) = 横幅9px
		m_recX = m_spTex->GetInfo().Width / 11;
		m_recY = m_spTex->GetInfo().Height;
	}
}

//解放
void NumDraw::Release()
{

}
