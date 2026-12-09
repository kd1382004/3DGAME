//---- 自分のヘッダー ----
#include "ResultDisplay_ConsumableInventory.h"										//リザルト画面(消費アイテム)

//---- プレイヤー ----
#include"../../../../Character/Player/PlayerInventory/PlayerInventory.h"		//プレイヤーの所持品

//---- 消費アイテム ----
#include"../../../../../Info/ItemTexInfo/ItemTexInfo.h"						//アイテムの名前・画像情報

//---- 便利機能 ----
#include"../../../../../Info/MouseInfo/MouseInfo.h"								//マウス入力
#include"../../../../../Info/KeyInfo/KeyInfo.h"									//キー入力
#include"../../../../../Info/NumDraw/NumDraw.h"									//数字の画像描画
#include"../../../../../Info/AssetPath/AssetPath.h"		//Assetのファイルのパス
#include"../../../../../Info/Constant/Constant.h"		//2つ以上のファイルで使う定数

namespace
{
	//背景の画像がないときの幅
	constexpr float kBack2DefaultW = 360.0f;
	//個数の数字の大きさ
	constexpr float kItemNumSize = 2.5f;
	//背景の画像がないときの高さ
	constexpr float kBack2DefaultH = 368.0f;
}

//=============================================
// 
//=============================================

//初期化
void ResultDisplay_ConsumableInventory::Init()
{
	m_iconDimensions = { 40,40 };

	auto loadTex = [](std::shared_ptr<KdTexture>& _spTex, const std::string& _path)
		{
			if (_spTex) { return; }	// 読み込み済みなら何もしない
			_spTex = std::make_shared<KdTexture>();
			_spTex->Load(_path);
		};

	//---------- 背景・タイトル ----------
	loadTex(m_spConsumableSelectTex, kConsumableSelectTexPath);
	loadTex(m_spConsumableTitleTex, "Asset/Textures/GameUI/Result/ResultDisplay_PotionInventory/PotionTiyel.png");
	loadTex(m_spConsumableBackTex, kResultBagBackTexPath);
	loadTex(m_spConsumableBack2Tex, kResultBagBack2TexPath);

	m_consumableTitleTexPos = { 0,250 };
	m_consumableBackTexPos = { 200,-70 };
	m_consumableBack2TexPos = { -150,m_consumableBackTexPos.y };

	//---------- スクロールバーの画像（インベントリと同じもの） ----------
	const std::string scrollPath = kInventoryScrollFolderPath;

	loadTex(m_spScrollTrackTex, scrollPath + "ScrollTrack.png");

	loadTex(m_spScrollThumbTopTex, scrollPath + "ScrollThumbTop.png");
	loadTex(m_spScrollThumbMidTex, scrollPath + "ScrollThumbMid.png");
	loadTex(m_spScrollThumbBottomTex, scrollPath + "ScrollThumbBottom.png");
	loadTex(m_spScrollThumbGripTex, scrollPath + "ScrollThumbGrip.png");

	loadTex(m_spScrollThumbTopHoverTex, scrollPath + "ScrollThumbTop_Hover.png");
	loadTex(m_spScrollThumbMidHoverTex, scrollPath + "ScrollThumbMid_Hover.png");
	loadTex(m_spScrollThumbBottomHoverTex, scrollPath + "ScrollThumbBottom_Hover.png");
	loadTex(m_spScrollThumbGripHoverTex, scrollPath + "ScrollThumbGrip_Hover.png");

	//---------- 溝（レール） ----------
	// 横幅は画像から、縦はマスの段数ぶん
	const float step = m_iconDimensions.m_h + m_slotSpacing;
	const float gridTop = m_slotBasePos.y + m_iconDimensions.m_h / 2;
	const float gridBottom = gridTop - (m_slotRows * step - m_slotSpacing);
	const float gridRight = m_slotBasePos.x - m_iconDimensions.m_w / 2 + m_slotCols * (m_iconDimensions.m_w + m_slotSpacing) - m_slotSpacing;

	const float back2Width = m_spConsumableBack2Tex ? (float)m_spConsumableBack2Tex->GetWidth() : kBack2DefaultW;
	const float panelInnerRight = m_consumableBack2TexPos.x + back2Width / 2 - kRivetMargin;	// 鋲の内側の右端

	m_scrollTrackSize.x = m_spScrollTrackTex ? (float)m_spScrollTrackTex->GetWidth() : kScrollTrackDefaultW;
	m_scrollTrackSize.y = gridTop - gridBottom;

	// マスの右端と、鋲の内側の右端の真ん中に置く
	m_scrollTrackPos.x = (gridRight + panelInnerRight) / 2;
	m_scrollTrackPos.y = (gridTop + gridBottom) / 2;

	//---------- つまみ ----------
	m_scrollThumbSize.x = m_spScrollThumbTopTex ? (float)m_spScrollThumbTopTex->GetWidth() : m_scrollTrackSize.x;
	m_scrollThumbCapH = m_spScrollThumbTopTex ? (float)m_spScrollThumbTopTex->GetHeight() : kScrollThumbCapDefaultH;

	// 一番短くても「上の端＋3本線＋下の端」が入る長さ
	const float gripH = m_spScrollThumbGripTex ? (float)m_spScrollThumbGripTex->GetHeight() : kScrollGripDefaultH;
	m_scrollThumbMinH = m_scrollThumbCapH * 2 + gripH + kThumbMinMargin;

	// 最初は溝の内側いっぱい（ScrollBarCalcThumb で毎フレーム決め直す）
	m_scrollThumbPos = m_scrollTrackPos;
	m_scrollThumbSize.y = m_scrollTrackSize.y - m_scrollTrackInset * 2;
}

//更新
void ResultDisplay_ConsumableInventory::Update()
{
	// ① マウスホイール・ドラッグで「何段目から表示するか」を決める
	ScrollBarUpdate();

	// ② その段数を使って、アイコンの位置を決める（スクロール分ずらす）
	UpdateIconPos();

	// ③ つまみの長さと位置を計算
	ScrollBarCalcThumb();

	// ④ スクロール後の位置で当たり判定
	IconHit();
}

//描画前の処理
void ResultDisplay_ConsumableInventory::PreDraw()
{}

//2Dの描画
void ResultDisplay_ConsumableInventory::DrawSprite()
{
	if (m_spConsumableTitleTex)
	{
		KdShaderManager::Instance().m_spriteShader.DrawTex(m_spConsumableTitleTex, m_consumableTitleTexPos.x, m_consumableTitleTexPos.y);
	}

	if (m_spConsumableBackTex)
	{
		KdShaderManager::Instance().m_spriteShader.DrawTex(m_spConsumableBackTex, m_consumableBackTexPos.x, m_consumableBackTexPos.y);
	}
	if (m_spConsumableBack2Tex)
	{
		KdShaderManager::Instance().m_spriteShader.DrawTex(m_spConsumableBack2Tex, m_consumableBack2TexPos.x, m_consumableBack2TexPos.y);
	}

	//---------- 空きマス ----------
	if (m_spConsumableSelectTex)
	{
		const float step = m_iconDimensions.m_w + m_slotSpacing;	// アイコン ＋ すき間
		Math::Color slotCol = kSlotColor;				// うっすら暗いマス

		for (int y = 0; y < m_slotRows; y++)
		{
			for (int x = 0; x < m_slotCols; x++)
			{
				KdShaderManager::Instance().m_spriteShader.DrawTex(
					m_spConsumableSelectTex,
					m_slotBasePos.x + x * step, m_slotBasePos.y - y * step,
					m_iconDimensions.m_w, m_iconDimensions.m_h, nullptr, &slotCol);
			}
		}
	}

	//---------- アイコン ----------
	for (const auto& tex : m_itemIconInfo)
	{
		// スクロールで見えない段のアイコンは描かない
		if (!IsInSlotView(tex.m_2DPos.y)) { continue; }

		KdShaderManager::Instance().m_spriteShader.DrawTex(tex.m_spIconTex, tex.m_2DPos.x, tex.m_2DPos.y, m_iconDimensions.m_w, m_iconDimensions.m_h);

		if (tex.m_itemID == m_selectConsumableID && m_spConsumableSelectTex)
		{
			KdShaderManager::Instance().m_spriteShader.DrawTex(m_spConsumableSelectTex, tex.m_2DPos.x, tex.m_2DPos.y, m_iconDimensions.m_w, m_iconDimensions.m_h);
		}
	}

	//---------- 右の枠（選択中の名前・説明・個数） ----------
	// スクロールで選択中のアイコンが見えなくても表示は残す
	for (const auto& tex : m_itemIconInfo)
	{
		if (tex.m_itemID != m_selectConsumableID) { continue; }

		if (tex.m_spExplanationTex)
		{
			KdShaderManager::Instance().m_spriteShader.DrawTex(tex.m_spExplanationTex, 200, -95);
		}
		if (tex.m_spNameTex)
		{
			KdShaderManager::Instance().m_spriteShader.DrawTex(tex.m_spNameTex, 200, 85);
		}
		// 所持数（右の枠の上の暗い帯に収まる大きさ・位置）
		NumDraw::GetInstance().Draw(tex.m_num, RAligned, { 285,11 }, kWhiteColor, kItemNumSize, false, -1, { kNumFitWidth, 0.0f });	// 右の枠の幅に収める
		break;
	}

	//スクロールバーの描画
	ScrollBarDraw();
}

//あるものを入れてく関数
// _consumable ... 持っている消費アイテムの一覧
void ResultDisplay_ConsumableInventory::AddConsumableTexInfo(std::vector<Inventory> _consumable)
{
	m_itemIconInfo.clear();

	// 新しく入れ直したら一番上から表示
	m_scrollRow = 0;
	m_scrollDragFlg = false;

	// 画像を取り出すだけなので1つ作って使い回す
	std::shared_ptr<ItemTexInfo>spConsumableTexInfo = std::make_shared<ItemTexInfo>();

	int index = 0;
	for (const Inventory& consumable : _consumable)
	{
		if (consumable.m_num <= 0) { continue; }

		ItemIconInfo itemIconInfo;
		itemIconInfo.m_itemID = consumable.m_ID;
		itemIconInfo.m_num = consumable.m_num;
		itemIconInfo.m_name = consumable.m_name;
		itemIconInfo.m_index = index;

		if (spConsumableTexInfo)
		{
			itemIconInfo.m_spIconTex = spConsumableTexInfo->GetConsumableIcon(itemIconInfo.m_itemID);
			itemIconInfo.m_spExplanationTex = spConsumableTexInfo->GetConsumableExplanation(itemIconInfo.m_itemID);
			itemIconInfo.m_spNameTex = spConsumableTexInfo->GetConsumableNameTex(itemIconInfo.m_itemID);
		}

		m_itemIconInfo.push_back(itemIconInfo);
		index++;
	}

	// 位置を決める
	UpdateIconPos();

	if (m_itemIconInfo.size() > 0)
	{
		m_selectConsumableID = m_itemIconInfo[0].m_itemID;
	}
	else
	{
		m_selectConsumableID = -999;
	}
}

//アイコンとマウスが当たってるか
void ResultDisplay_ConsumableInventory::IconHit()
{
	POINT mousePos = MouseInfo::Instance().m_windowPos;

	for (auto& consumable : m_itemIconInfo)
	{
		// スクロールで見えない段のアイコンは選べない
		if (!IsInSlotView(consumable.m_2DPos.y))
		{
			consumable.m_hit = false;
			continue;
		}

		float left = consumable.m_2DPos.x - m_iconDimensions.m_w / 2;
		float right = consumable.m_2DPos.x + m_iconDimensions.m_w / 2;
		float top = consumable.m_2DPos.y + m_iconDimensions.m_h / 2;
		float bot = consumable.m_2DPos.y - m_iconDimensions.m_h / 2;


		if (mousePos.x >= left && mousePos.x <= right &&
			mousePos.y >= bot && mousePos.y <= top)
		{
			MouseInfo::Instance().SetMouseType(MouseInfo::MouseType::MouseType_HIT);
			consumable.m_hit = true;
			if (KeyInfo::Instance().GetValidKeyPush(VK_LBUTTON, true))
			{
				m_selectConsumableID = consumable.m_itemID;
			}
		}
		else
		{
			consumable.m_hit = false;
		}
	}
}

//スクロールした段数に合わせてアイコンの位置を決める
void ResultDisplay_ConsumableInventory::UpdateIconPos()
{
	const float step = m_iconDimensions.m_w + m_slotSpacing;

	for (auto& icon : m_itemIconInfo)
	{
		const int i = icon.m_index % m_slotCols;	// 横（何列目）
		const int j = icon.m_index / m_slotCols;	// 縦（何段目）

		float x = m_slotBasePos.x + i * step;
		// スクロールした段数(m_scrollRow)だけ上にずらす
		float y = m_slotBasePos.y - (j - m_scrollRow) * step;
		icon.m_2DPos = { x,y };
	}
}

//=============================================
// スクロールバー
//=============================================

//スクロールバーの描画（溝 → つまみ）
void ResultDisplay_ConsumableInventory::ScrollBarDraw()
{
	// ドット絵がにじまないよう、ポイントフィルタで描く（NumDraw と同じ）
	KdShaderManager::Instance().m_spriteShader.Begin(false);

	//溝
	if (m_spScrollTrackTex)
	{
		KdShaderManager::Instance().m_spriteShader.DrawTex(m_spScrollTrackTex, m_scrollTrackPos.x, m_scrollTrackPos.y, m_scrollTrackSize.x, m_scrollTrackSize.y);
	}

	// マウスが乗っているときは明るい画像を使う
	const std::shared_ptr<KdTexture>& spTopTex = m_scrollThumbHoverFlg ? m_spScrollThumbTopHoverTex : m_spScrollThumbTopTex;
	const std::shared_ptr<KdTexture>& spMidTex = m_scrollThumbHoverFlg ? m_spScrollThumbMidHoverTex : m_spScrollThumbMidTex;
	const std::shared_ptr<KdTexture>& spBottomTex = m_scrollThumbHoverFlg ? m_spScrollThumbBottomHoverTex : m_spScrollThumbBottomTex;
	const std::shared_ptr<KdTexture>& spGripTex = m_scrollThumbHoverFlg ? m_spScrollThumbGripHoverTex : m_spScrollThumbGripTex;

	// つまみの上端・下端の y（y は上がプラス）
	const float thumbTop = m_scrollThumbPos.y + m_scrollThumbSize.y / 2;
	const float thumbBottom = m_scrollThumbPos.y - m_scrollThumbSize.y / 2;

	//つまみ(上の端)
	if (spTopTex)
	{
		KdShaderManager::Instance().m_spriteShader.DrawTex(spTopTex, m_scrollThumbPos.x, thumbTop - m_scrollThumbCapH / 2, m_scrollThumbSize.x, m_scrollThumbCapH);
	}

	//つまみ(真ん中) … 上の端と下端を除いた長さに伸ばす
	const float midH = m_scrollThumbSize.y - m_scrollThumbCapH * 2;
	if (spMidTex && midH > 0.0f)
	{
		KdShaderManager::Instance().m_spriteShader.DrawTex(spMidTex, m_scrollThumbPos.x, m_scrollThumbPos.y, m_scrollThumbSize.x, midH);
	}

	//つまみ(下の端)
	if (spBottomTex)
	{
		KdShaderManager::Instance().m_spriteShader.DrawTex(spBottomTex, m_scrollThumbPos.x, thumbBottom + m_scrollThumbCapH / 2, m_scrollThumbSize.x, m_scrollThumbCapH);
	}

	//つまみ(中央の3本線) … 画像そのままの大きさで真ん中に
	if (spGripTex)
	{
		KdShaderManager::Instance().m_spriteShader.DrawTex(spGripTex, m_scrollThumbPos.x, m_scrollThumbPos.y, spGripTex->GetWidth(), spGripTex->GetHeight());
	}

	KdShaderManager::Instance().m_spriteShader.End();
}

//スクロールバーの更新（ホイール・ドラッグでスクロール位置を変える）
void ResultDisplay_ConsumableInventory::ScrollBarUpdate()
{
	//---------- スクロールできるか ----------
	// 全部の段数（切り上げ）
	int totalRows = ((int)m_itemIconInfo.size() + m_slotCols - 1) / m_slotCols;

	// 一番下までスクロールしたときの段
	int maxRow = std::max(0, totalRows - m_slotRows);

	// スクロールの必要がなければ何もしない
	if (maxRow == 0)
	{
		m_scrollRow = 0;
		m_scrollDragFlg = false;
		m_scrollThumbHoverFlg = false;
		return;
	}

	//----------マウスと当たり判定の四角 ----------
	POINT mousePos = MouseInfo::Instance().m_windowPos;

	// つまみの四角
	float thumbLeft = m_scrollThumbPos.x - m_scrollThumbSize.x / 2;
	float thumbRight = m_scrollThumbPos.x + m_scrollThumbSize.x / 2;
	float thumbTop = m_scrollThumbPos.y + m_scrollThumbSize.y / 2;
	float thumbBot = m_scrollThumbPos.y - m_scrollThumbSize.y / 2;

	// 溝の四角
	float trackLeft = m_scrollTrackPos.x - m_scrollTrackSize.x / 2;
	float trackRight = m_scrollTrackPos.x + m_scrollTrackSize.x / 2;
	float trackTop = m_scrollTrackPos.y + m_scrollTrackSize.y / 2 - m_scrollTrackInset;
	float trackBot = m_scrollTrackPos.y - m_scrollTrackSize.y / 2 + m_scrollTrackInset;

	// マウスがつまみ・溝の上にあるか
	bool isOnThumb = (mousePos.x >= thumbLeft && mousePos.x <= thumbRight &&
		mousePos.y >= thumbBot && mousePos.y <= thumbTop);

	bool isOnTrack = (mousePos.x >= trackLeft && mousePos.x <= trackRight &&
		mousePos.y >= trackBot && mousePos.y <= trackTop);

	//----------ドラッグ開始（つまみの上で押した瞬間） ----------
	if (isOnThumb && !m_scrollDragFlg)
	{
		MouseInfo::Instance().SetMouseType(MouseInfo::MouseType::MouseType_HIT);

		if (KeyInfo::Instance().GetValidKeyPush(VK_LBUTTON, true))
		{
			m_scrollDragFlg = true;
			// つかんだ位置とつまみの中心のずれ（ドラッグ中は変えない）
			m_scrollDragOffsetY = (float)mousePos.y - m_scrollThumbPos.y;
		}
	}

	//----------ドラッグ中 ----------
	if (m_scrollDragFlg)
	{
		// 左ボタンが押されたままか（離したらドラッグ終了）
		if (!(GetAsyncKeyState(VK_LBUTTON) & 0x8000))
		{
			m_scrollDragFlg = false;
		}
		else
		{
			MouseInfo::Instance().SetMouseType(MouseInfo::MouseType::MouseType_HIT);

			// つまみの中心が動ける範囲（つまみが溝からはみ出さないように、長さの半分だけ内側）
			float thumbMoveTop = trackTop - m_scrollThumbSize.y / 2;
			float thumbMoveBot = trackBot + m_scrollThumbSize.y / 2;

			// つまみの中心が来てほしいy（つかんだ位置のずれを引く）
			float wantY = (float)mousePos.y - m_scrollDragOffsetY;

			// 動ける範囲のどこにいるかを 0〜1 の割合にする（0 = 一番上、1 = 一番下）
			float moveRange = thumbMoveTop - thumbMoveBot;
			float ratio = 0.0f;
			if (moveRange > 0.0f)
			{
				ratio = (thumbMoveTop - wantY) / moveRange;
			}
			ratio = std::clamp(ratio, 0.0f, 1.0f);

			// 割合を段に直す（四捨五入）
			m_scrollRow = (int)std::round(ratio * maxRow);
		}
	}

	//----------溝をクリック（つまみ以外のところ）→ 1画面分動く ----------
	else if (isOnTrack && !isOnThumb)
	{
		MouseInfo::Instance().SetMouseType(MouseInfo::MouseType::MouseType_HIT);

		if (KeyInfo::Instance().GetValidKeyPush(VK_LBUTTON, true))
		{
			if ((float)mousePos.y > m_scrollThumbPos.y)
			{
				m_scrollRow -= m_slotRows;	// つまみより上 → 上へ
			}
			else
			{
				m_scrollRow += m_slotRows;	// つまみより下 → 下へ
			}
		}
	}

	//---------- マウスホイール ----------
	// 左の枠（アイテム一覧）の上にマウスがあるときだけホイールを効かせる
	const float back2Width = m_spConsumableBack2Tex ? (float)m_spConsumableBack2Tex->GetWidth() : kBack2DefaultW;
	const float back2Height = m_spConsumableBack2Tex ? (float)m_spConsumableBack2Tex->GetHeight() : kBack2DefaultH;
	const float panelLeft = m_consumableBack2TexPos.x - back2Width / 2;
	const float panelRight = m_consumableBack2TexPos.x + back2Width / 2;
	const float panelTop = m_consumableBack2TexPos.y + back2Height / 2;
	const float panelBot = m_consumableBack2TexPos.y - back2Height / 2;
	bool isOnPanel = (mousePos.x >= panelLeft && mousePos.x <= panelRight &&
		mousePos.y >= panelBot && mousePos.y <= panelTop);

	if (isOnPanel && !m_scrollDragFlg)
	{
		int mouseWheelValue = MouseInfo::Instance().GetMouseWheelValue();
		if (mouseWheelValue >= 1) { m_scrollRow -= 1; }
		else if (mouseWheelValue <= -1) { m_scrollRow += 1; }
	}

	// つまみの色：マウスが乗っているか、ドラッグ中なら明るく
	m_scrollThumbHoverFlg = isOnThumb || m_scrollDragFlg;

	//----------範囲内に収める ----------
	m_scrollRow = std::clamp(m_scrollRow, 0, maxRow);
}

//つまみの長さと位置を計算する
void ResultDisplay_ConsumableInventory::ScrollBarCalcThumb()
{
	// 全部の段数（切り上げ）と、一番下までスクロールしたときの段
	int totalRows = ((int)m_itemIconInfo.size() + m_slotCols - 1) / m_slotCols;
	int maxRow = std::max(0, totalRows - m_slotRows);

	// 横の位置と幅は溝に合わせる
	m_scrollThumbPos.x = m_scrollTrackPos.x;
	m_scrollThumbSize.x = m_scrollTrackSize.x;

	// スクロールの必要がなければ、つまみは溝いっぱい
	if (maxRow == 0)
	{
		m_scrollThumbSize.y = m_scrollTrackSize.y - m_scrollTrackInset * 2;
		m_scrollThumbPos.y = m_scrollTrackPos.y;
		return;
	}

	//---------- つまみの長さ ----------
	// 溝の高さ × 見えている段数 ÷ 全部の段数（短すぎるとつかめないので下限あり）
	float innerH = m_scrollTrackSize.y - m_scrollTrackInset * 2;
	float thumbH = innerH * (float)m_slotRows / (float)totalRows;
	m_scrollThumbSize.y = std::clamp(thumbH, m_scrollThumbMinH, innerH);

	//---------- つまみの位置 ----------
	float trackTop = m_scrollTrackPos.y + m_scrollTrackSize.y / 2 - m_scrollTrackInset;
	float trackBot = m_scrollTrackPos.y - m_scrollTrackSize.y / 2 + m_scrollTrackInset;

	float thumbMoveTop = trackTop - m_scrollThumbSize.y / 2;
	float thumbMoveBot = trackBot + m_scrollThumbSize.y / 2;

	// 今の段が、一番上(0)〜一番下(maxRow)のどこか → 0〜1 の割合
	float ratio = (float)m_scrollRow / (float)maxRow;

	// 割合の位置につまみを置く（0 = 一番上、1 = 一番下）
	m_scrollThumbPos.y = thumbMoveTop - (thumbMoveTop - thumbMoveBot) * ratio;
}

//=============================================
// スクロールの状態
//=============================================

//その高さのマスが今見えている範囲か
// _y ... マスの中心のy
//戻り値 ... 見えているならtrue
bool ResultDisplay_ConsumableInventory::IsInSlotView(float _y) const
{
	// 見えている一番上の段・一番下の段の中心y（少し余裕を持たせて判定）
	const float step = m_iconDimensions.m_h + m_slotSpacing;
	const float topY = m_slotBasePos.y + step * 0.5f;
	const float botY = m_slotBasePos.y - (m_slotRows - 1) * step - step * 0.5f;
	return (_y <= topY && _y >= botY);
}
