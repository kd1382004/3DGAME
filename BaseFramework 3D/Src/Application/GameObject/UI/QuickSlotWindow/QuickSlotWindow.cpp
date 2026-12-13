//---- 自分のヘッダー ----
#include "QuickSlotWindow.h"										//クイックスロットの編集ウィンドウ

//---- インベントリ ----
#include"../PlayerInventoryUI/InventoryUIContext.h"				//インベントリの各タブで共有する情報

//---- 便利機能 ----
#include"../../../Info/AssetPath/AssetPath.h"						//Assetのファイルのパス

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

	//上の帯の高さ
	constexpr float kHeaderHeight = 34.0f;

	//1段増えるごとに足す高さ
	constexpr float kRowAddHeight = kCellSize + kCellGap;

	//---- 位置(ウィンドウの中心からの相対位置) ----

	//タイトルの左端(上下は真ん中)
	const Math::Vector2 kTitleOffset = { -160.0f, 71.0f };

	//「n / max」の右端(上下は真ん中)
	const Math::Vector2 kCountOffset = { 110.0f, 71.0f };

	//閉じるボタンの中心
	const Math::Vector2 kCloseOffset = { 148.0f, 71.0f };

	//1段目のマスの中心の高さ
	constexpr float kFirstRowY = 24.0f;

	//マスの番号(1～5)をマスの中心からどれだけ上に出すか
	constexpr float kSlotNumOffsetY = 30.0f;

	//案内文を一番下の段のマスの中心からどれだけ下に出すか
	constexpr float kGuideOffsetY = 48.0f;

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
