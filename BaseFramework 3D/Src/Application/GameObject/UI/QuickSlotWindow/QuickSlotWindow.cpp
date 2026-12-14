//---- 自分のヘッダー ----
#include "QuickSlotWindow.h"												//クイックスロットの編集ウィンドウ

//---- プレイヤー ----
#include"../../Character/Player/PlayerBase.h"								//プレイヤー
#include"../../Character/Player/PlayerInventory/PlayerInventory.h"			//プレイヤーの所持品

//---- インベントリ ----
#include"../PlayerInventoryUI/InventoryUIContext.h"						//インベントリの各タブで共有する情報

//---- 便利機能 ----
#include"../../../Info/AssetPath/AssetPath.h"								//Assetのファイルのパス
#include"../../../Info/MouseInfo/MouseInfo.h"								//マウス入力
#include"../../../Info/KeyInfo/KeyInfo.h"									//キー入力
#include"../../../Info/NumDraw/NumDraw.h"									//数字の画像描画
#include"../../../Info/ItemTexInfo/ItemTexInfo.h"							//アイテムの名前・画像情報
#include"../../../Info/Constant/Constant.h"								//2つ以上のファイルで使う定数

namespace
{
	//---- 並び ----

	//1段に並べるマスの数(これを超えたら次の段へ)
	constexpr int kColumnNum = 5;

	//マスの大きさ(元の画像は 40×40)
	constexpr float kCellSize = 40.0f;

	//マスとマスのすき間
	constexpr float kCellGap = 12.0f;

	//赤い枠と×の大きさ(元の画像は 44×44。マスより一回り大きい)
	constexpr float kRemoveSize = 44.0f;

	//---- ウィンドウの大きさ ----

	//背景の大きさ(元の画像は 340×176。1段のとき)
	const Math::Vector2 kBackSize = { 340.0f, 176.0f };

	//1段増えるごとに足す高さ
	constexpr float kRowAddHeight = kCellSize + kCellGap;

	//---- 位置(1段のときのウィンドウの中心からの相対位置) ----

	//タイトルの左端(上下は真ん中)
	const Math::Vector2 kTitleOffset = { -160.0f, 71.0f };

	//「n / max」の右端(上下は真ん中)
	const Math::Vector2 kCountOffset = { 110.0f, 71.0f };

	//閉じるボタンの中心
	const Math::Vector2 kCloseOffset = { 148.0f, 71.0f };

	//1段目のマスの中心の高さ
	constexpr float kFirstRowY = 8.0f;

	//マスの番号(1～5)をマスの中心からどれだけ上に出すか
	constexpr float kSlotNumOffsetY = 32.0f;

	//案内文を一番下の段のマスの中心からどれだけ下に出すか
	constexpr float kGuideOffsetY = 48.0f;

	//案内文をウィンドウの左右の端からどれだけ内側に出すか
	constexpr float kGuideMarginX = 26.0f;

	//---- 数字 ----

	//「n / max」の数字の大きさの倍率(元の画像は1文字 9×14)
	constexpr float kCountNumSize = 1.5f;

	//「/」と数字のあいだの空き
	constexpr float kCountGap = 3.0f;

	//マスの番号の大きさの倍率
	constexpr float kSlotNumSize = 1.0f;

	//所持数0の「0」をマスの右下からどれだけ内側に出すか
	const Math::Vector2 kEmptyNumOffset = { 3.0f, 9.0f };

	//---- 閉じるボタン ----

	//閉じるボタンの大きさ(元の画像は 24×24)
	constexpr float kCloseSize = 24.0f;

	//---- 色 ----

	//画面全体を暗くする強さ(アルファ値)
	constexpr float kDimAlpha = 0.55f;

	//所持数が0のアイコンの明るさ
	constexpr float kEmptyIconBrightness = 0.35f;

	//所持数が0のアイコンの色
	const Math::Color kEmptyIconColor = { kEmptyIconBrightness, kEmptyIconBrightness, kEmptyIconBrightness, 1.0f };

	//所持数が0のときの「0」の色
	const Math::Color kEmptyNumColor = { 0.8f, 0.8f, 0.8f, 1.0f };

	//マスの番号の色
	const Math::Color kSlotNumColor = { 190.0f / 255.0f, 160.0f / 255.0f, 110.0f / 255.0f, 1.0f };

	//「n / max」の色
	const Math::Color kCountColor = { 1.0f, 1.0f, 1.0f, 1.0f };
}

//=============================================
// 基本の処理
//=============================================

//初期化(画像の読み込み)
void QuickSlotWindow::Init()
{
	auto loadTex = [](std::shared_ptr<KdTexture>& _spTex, const char* _path)
		{
			if (_spTex) { return; }	// 読み込み済みなら何もしない
			_spTex = std::make_shared<KdTexture>();
			_spTex->Load(_path);
		};

	loadTex(m_spDimTex, kQuickSlotDimTexPath);
	loadTex(m_spBackTex, kQuickSlotWindowBackTexPath);
	loadTex(m_spTitleTex, kQuickSlotTitleTexPath);
	loadTex(m_spCellTex, kQuickSlotCellTexPath);
	loadTex(m_spRemoveTex, kQuickSlotRemoveTexPath);
	loadTex(m_spCloseTex, kQuickSlotCloseTexPath);
	loadTex(m_spCloseHoverTex, kQuickSlotCloseHoverTexPath);
	loadTex(m_spGuideRemoveTex, kQuickSlotGuideRemoveTexPath);
	loadTex(m_spGuideCloseTex, kQuickSlotGuideCloseTexPath);
	loadTex(m_spNumSlashTex, kNumSlashTexPath);
}

//更新(開いている間だけ、マウスの当たり判定・解除・閉じる操作をする)
void QuickSlotWindow::Update()
{
	if (!IsOpen()) { return; }

	// 開いたフレームのクリックで、すぐマスを外したり閉じたりしない
	if (m_openedThisFrameFlg)
	{
		m_openedThisFrameFlg = false;
		return;
	}

	// マウスの位置(画面中央が原点、y は上向き)
	const POINT& windowPos = MouseInfo::Instance().m_windowPos;
	const Math::Vector2 mousePos = { (float)windowPos.x, (float)windowPos.y };

	// 左クリックは1回だけ読む(2回読むと、2回目は「使用済み」で false になる)
	const bool clickFlg = KeyInfo::Instance().GetValidKeyPush(VK_LBUTTON, true);

	// 閉じたら、このフレームはマスを触らない
	if (UpdateClose(mousePos, clickFlg)) { return; }

	UpdateSlot(mousePos, clickFlg);
}

//2Dの描画(開いている間だけ。一番手前に出すので最後に呼ぶ)
void QuickSlotWindow::Draw()
{
	if (!IsOpen()) { return; }

	DrawDim();
	DrawFrame();
	DrawSlot();
	DrawGuide();
}

//=============================================
// 開閉
//=============================================

//ウィンドウを開く
void QuickSlotWindow::Open()
{
	if (!m_spContext) { return; }

	m_spContext->m_quickSlotWindowOpenFlg = true;
	m_hoverSlotIndex = -1;
	m_closeHoverFlg = false;
	m_openedThisFrameFlg = true;
}

//ウィンドウを閉じる
void QuickSlotWindow::Close()
{
	if (!m_spContext) { return; }

	m_spContext->m_quickSlotWindowOpenFlg = false;
	m_hoverSlotIndex = -1;
	m_closeHoverFlg = false;
}

//ウィンドウが開いているか
bool QuickSlotWindow::IsOpen() const
{
	if (!m_spContext) { return false; }
	return m_spContext->m_quickSlotWindowOpenFlg;
}

//=============================================
// 取得
//=============================================

//プレイヤーの所持品を返す(取れなければ nullptr)
std::shared_ptr<PlayerInventory> QuickSlotWindow::GetPlayerInventory() const
{
	if (!m_spContext) { return nullptr; }

	std::shared_ptr<PlayerBase> spPlayer = m_spContext->m_wpPlayer.lock();
	if (!spPlayer) { return nullptr; }

	return spPlayer->GetPlayerInventory();
}

//クイックスロットの枠の数を返す(取れなければ 0)
int QuickSlotWindow::GetSlotMax() const
{
	std::shared_ptr<PlayerInventory> spInventory = GetPlayerInventory();
	if (!spInventory) { return 0; }
	return spInventory->GetQuickSlotMax();
}

//=============================================
// 計算
//=============================================

//段の数を返す(枠の数を1段の数で割って切り上げ。最低1段)
int QuickSlotWindow::CalcRowNum() const
{
	const int rowNum = (GetSlotMax() + kColumnNum - 1) / kColumnNum;
	return std::max(1, rowNum);
}

//ウィンドウの大きさを返す(段の数から計算)
Math::Vector2 QuickSlotWindow::CalcWindowSize() const
{
	return kBackSize + Math::Vector2(0.0f, kRowAddHeight * (CalcRowNum() - 1));
}

//ウィンドウの今の中心を返す(上の端は動かさず、段が増えた分だけ下に伸ばす)
Math::Vector2 QuickSlotWindow::CalcWindowCenter() const
{
	const float addHeight = CalcWindowSize().y - kBackSize.y;
	return m_pos - Math::Vector2(0.0f, addHeight * 0.5f);
}

//i 番目のマスの中心の位置を返す(段ごとに中央寄せ)
// _index ... マスの番号
Math::Vector2 QuickSlotWindow::CalcSlotPos(int _index) const
{
	const int row = _index / kColumnNum;	// 何段目か
	const int col = _index % kColumnNum;	// 段の中で何番目か

	// その段に並ぶマスの数(最後の段だけ少ないことがある)
	const int slotMax = GetSlotMax();
	const int colNum = std::min(kColumnNum, slotMax - row * kColumnNum);

	// 段の横幅(マスの数 × 大きさ + すき間)
	const float rowWidth = colNum * kCellSize + (colNum - 1) * kCellGap;

	Math::Vector2 pos;
	pos.x = m_pos.x - rowWidth * 0.5f + kCellSize * 0.5f + col * (kCellSize + kCellGap);
	pos.y = m_pos.y + kFirstRowY - row * kRowAddHeight;
	return pos;
}

//=============================================
// 当たり判定
//=============================================

//位置がどのマスに当たっているかを返す(当たっていなければ -1)
// _pos ... 調べる位置(画面中央が原点、y は上向き)
int QuickSlotWindow::HitSlot(const Math::Vector2& _pos) const
{
	const float half = kCellSize * 0.5f;
	const int slotMax = GetSlotMax();

	for (int i = 0; i < slotMax; ++i)
	{
		const Math::Vector2 slotPos = CalcSlotPos(i);

		if (_pos.x >= slotPos.x - half && _pos.x <= slotPos.x + half &&
			_pos.y >= slotPos.y - half && _pos.y <= slotPos.y + half)
		{
			return i;
		}
	}
	return -1;
}

//位置が閉じるボタンに当たっているか
// _pos ... 調べる位置(画面中央が原点、y は上向き)
bool QuickSlotWindow::HitCloseButton(const Math::Vector2& _pos) const
{
	const Math::Vector2 closePos = m_pos + kCloseOffset;
	const float half = kCloseSize * 0.5f;

	return _pos.x >= closePos.x - half && _pos.x <= closePos.x + half &&
		_pos.y >= closePos.y - half && _pos.y <= closePos.y + half;
}

//位置がウィンドウの中か
// _pos ... 調べる位置(画面中央が原点、y は上向き)
bool QuickSlotWindow::HitWindow(const Math::Vector2& _pos) const
{
	const Math::Vector2 center = CalcWindowCenter();
	const Math::Vector2 half = CalcWindowSize() * 0.5f;

	return _pos.x >= center.x - half.x && _pos.x <= center.x + half.x &&
		_pos.y >= center.y - half.y && _pos.y <= center.y + half.y;
}

//=============================================
// 更新の中身
//=============================================

//マスの当たり判定と、クリックで外す処理
// _mousePos ... マウスの位置
// _clickFlg ... このフレームに左クリックしたか
void QuickSlotWindow::UpdateSlot(const Math::Vector2& _mousePos, bool _clickFlg)
{
	m_hoverSlotIndex = -1;

	std::shared_ptr<PlayerInventory> spInventory = GetPlayerInventory();
	if (!spInventory) { return; }

	// 登録中のアイテム(アイテムバーと同じ順)
	const std::vector<Inventory>& list = spInventory->GetConsumableItemBarInventoryList();

	// 空のマスは選べない
	const int hitIndex = HitSlot(_mousePos);
	if (hitIndex < 0 || hitIndex >= (int)list.size()) { return; }

	m_hoverSlotIndex = hitIndex;
	MouseInfo::Instance().SetMouseType(MouseInfo::MouseType::MouseType_HIT);

	if (!_clickFlg) { return; }

	// マスの番号ではなく、そのマスのアイテムの番号で外す
	spInventory->AddQuickSlot(list[hitIndex].m_ID, false);
	MouseInfo::Instance().SEMouseClickPlay();

	// 外すと並びが詰まるので、乗せている番号は次のフレームで決め直す
	m_hoverSlotIndex = -1;
}

//閉じる操作(×ボタン・右クリック・ウィンドウの外のクリック)の処理
// _mousePos ... マウスの位置
// _clickFlg ... このフレームに左クリックしたか
//戻り値 ... 閉じたら true
bool QuickSlotWindow::UpdateClose(const Math::Vector2& _mousePos, bool _clickFlg)
{
	m_closeHoverFlg = HitCloseButton(_mousePos);
	if (m_closeHoverFlg)
	{
		MouseInfo::Instance().SetMouseType(MouseInfo::MouseType::MouseType_HIT);
	}

	const bool closeButtonFlg = m_closeHoverFlg && _clickFlg;						// ×ボタン
	const bool rightClickFlg = KeyInfo::Instance().GetValidKeyPush(VK_RBUTTON, true);	// 右クリック
	const bool outsideFlg = _clickFlg && !HitWindow(_mousePos);						// ウィンドウの外

	if (!closeButtonFlg && !rightClickFlg && !outsideFlg) { return false; }

	MouseInfo::Instance().SEMouseClickPlay();
	Close();
	return true;
}

//=============================================
// 描画の中身
//=============================================

//画面全体を暗くする
void QuickSlotWindow::DrawDim()
{
	if (!m_spDimTex) { return; }

	const Math::Color color = { 0.0f, 0.0f, 0.0f, kDimAlpha };
	KdShaderManager::Instance().m_spriteShader.DrawTex(m_spDimTex, 0, 0, (int)kScreenWidth, (int)kScreenHeight, nullptr, &color);
}

//背景・タイトル・「n / max」・閉じるボタンを描く
void QuickSlotWindow::DrawFrame()
{
	// 背景(段が増えたら縦に伸ばす)
	if (m_spBackTex)
	{
		const Math::Vector2 center = CalcWindowCenter();
		const Math::Vector2 size = CalcWindowSize();
		KdShaderManager::Instance().m_spriteShader.DrawTex(m_spBackTex, (int)center.x, (int)center.y, (int)size.x, (int)size.y);
	}

	// タイトル(左端合わせ)
	if (m_spTitleTex)
	{
		const Math::Vector2 pos = m_pos + kTitleOffset;
		KdShaderManager::Instance().m_spriteShader.DrawTex(m_spTitleTex, (int)pos.x, (int)pos.y,
			m_spTitleTex->GetWidth(), m_spTitleTex->GetHeight(), nullptr, &kWhiteColor, { 0.0f, 0.5f });
	}

	// 「n / max」(右端合わせ。右から max → 「/」→ n の順に置く)
	std::shared_ptr<PlayerInventory> spInventory = GetPlayerInventory();
	if (spInventory)
	{
		const int nowNum = spInventory->GetConsumableItemBarInventoryListSize();
		const int maxNum = spInventory->GetQuickSlotMax();

		NumDraw& numDraw = NumDraw::GetInstance();
		const float charW = numDraw.GetCharWidth() * kCountNumSize;
		const float charH = numDraw.GetCharHeight() * kCountNumSize;
		const float maxW = charW * std::to_string(maxNum).size();

		const Math::Vector2 rightPos = m_pos + kCountOffset;
		numDraw.Draw(maxNum, RAligned, rightPos, kCountColor, kCountNumSize);

		const float slashX = rightPos.x - maxW - kCountGap - charW * 0.5f;
		if (m_spNumSlashTex)
		{
			const Math::Rectangle rec = { 0, 0, numDraw.GetCharWidth(), numDraw.GetCharHeight() };
			KdShaderManager::Instance().m_spriteShader.DrawTex(m_spNumSlashTex, (int)slashX, (int)rightPos.y, (int)charW, (int)charH, &rec, &kCountColor);
		}

		numDraw.Draw(nowNum, RAligned, { slashX - charW * 0.5f - kCountGap, rightPos.y }, kCountColor, kCountNumSize);
	}

	// 閉じるボタン(マウスが乗っていたら赤い方)
	std::shared_ptr<KdTexture> spCloseTex = m_closeHoverFlg ? m_spCloseHoverTex : m_spCloseTex;
	if (spCloseTex)
	{
		const Math::Vector2 pos = m_pos + kCloseOffset;
		KdShaderManager::Instance().m_spriteShader.DrawTex(spCloseTex, (int)pos.x, (int)pos.y, (int)kCloseSize, (int)kCloseSize);
	}
}

//マス・マスの番号・アイコン・所持数0の「0」・赤い枠と×を描く
void QuickSlotWindow::DrawSlot()
{
	const int slotMax = GetSlotMax();

	// 空のマスと番号(全部の枠)
	for (int i = 0; i < slotMax; ++i)
	{
		const Math::Vector2 pos = CalcSlotPos(i);

		if (m_spCellTex)
		{
			KdShaderManager::Instance().m_spriteShader.DrawTex(m_spCellTex, (int)pos.x, (int)pos.y, (int)kCellSize, (int)kCellSize);
		}

		NumDraw::GetInstance().Draw(i + 1, CAligned, { pos.x, pos.y + kSlotNumOffsetY }, kSlotNumColor, kSlotNumSize);
	}

	// 登録中のアイテムのアイコン
	std::shared_ptr<PlayerInventory> spInventory = GetPlayerInventory();
	if (!spInventory || !m_spContext) { return; }

	std::shared_ptr<ItemTexInfo> spTexInfo = m_spContext->m_wpConsumableTexInfo.lock();
	if (!spTexInfo) { return; }

	const std::vector<Inventory>& list = spInventory->GetConsumableItemBarInventoryList();
	const int drawNum = std::min((int)list.size(), slotMax);

	for (int i = 0; i < drawNum; ++i)
	{
		const Math::Vector2 pos = CalcSlotPos(i);
		const int itemID = list[i].m_ID;

		std::shared_ptr<KdTexture> spIconTex = spTexInfo->GetConsumableIcon(itemID);
		if (!spIconTex) { continue; }

		// 今の所持数(リストの中の数はコピーなので、所持品から直接読む)
		const bool emptyFlg = spInventory->GetConsumableInventoryNum(itemID) <= 0;
		const Math::Color& iconColor = emptyFlg ? kEmptyIconColor : kWhiteColor;

		KdShaderManager::Instance().m_spriteShader.DrawTex(spIconTex, (int)pos.x, (int)pos.y, (int)kCellSize, (int)kCellSize, nullptr, &iconColor);

		// 持っていないときは右下に「0」
		if (emptyFlg)
		{
			const Math::Vector2 numPos = { pos.x + kCellSize * 0.5f - kEmptyNumOffset.x, pos.y - kCellSize * 0.5f + kEmptyNumOffset.y };
			NumDraw::GetInstance().Draw(0, RAligned, numPos, kEmptyNumColor, 1.0f);
		}
	}

	// マウスを乗せているマスに赤い枠と×
	if (m_hoverSlotIndex >= 0 && m_spRemoveTex)
	{
		const Math::Vector2 pos = CalcSlotPos(m_hoverSlotIndex);
		KdShaderManager::Instance().m_spriteShader.DrawTex(m_spRemoveTex, (int)pos.x, (int)pos.y, (int)kRemoveSize, (int)kRemoveSize);
	}
}

//案内文を描く
void QuickSlotWindow::DrawGuide()
{
	const int slotMax = GetSlotMax();
	if (slotMax <= 0) { return; }

	// 高さは一番下の段の下
	const float y = CalcSlotPos(slotMax - 1).y - kGuideOffsetY;

	// 横はウィンドウの左右の端から少し内側(枠が3つのときも文字が重ならないように)
	const float left = m_pos.x - kBackSize.x * 0.5f + kGuideMarginX;
	const float right = m_pos.x + kBackSize.x * 0.5f - kGuideMarginX;

	// 「クリックで外す」(左端合わせ)
	if (m_spGuideRemoveTex)
	{
		KdShaderManager::Instance().m_spriteShader.DrawTex(m_spGuideRemoveTex, (int)left, (int)y,
			m_spGuideRemoveTex->GetWidth(), m_spGuideRemoveTex->GetHeight(), nullptr, &kWhiteColor, { 0.0f, 0.5f });
	}

	// 「右クリック：閉じる」(右端合わせ)
	if (m_spGuideCloseTex)
	{
		KdShaderManager::Instance().m_spriteShader.DrawTex(m_spGuideCloseTex, (int)right, (int)y,
			m_spGuideCloseTex->GetWidth(), m_spGuideCloseTex->GetHeight(), nullptr, &kWhiteColor, { 1.0f, 0.5f });
	}
}
