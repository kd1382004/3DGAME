#pragma once

struct InventoryUIContext;
class PlayerInventory;

//////////////////////////////////////////////////////////////
// クイックスロットの編集ウィンドウ
// インベントリの上に重ねて開き、登録中のスロットを1つずつ外す
// 所持数が0のアイテムも、ここからなら外せる
// KdGameObject ではない。持ち主(ConsumableInventoryUI)の Update / DrawSprite から呼ぶ
//////////////////////////////////////////////////////////////
class QuickSlotWindow
{
public:

	//---- コンストラクタ・デストラクタ ----

	//コンストラクタ
	QuickSlotWindow() {}

	//デストラクタ
	~QuickSlotWindow() {}

	//---- 基本の処理 ----

	//初期化(画像の読み込み)
	void Init();

	//更新(開いている間だけ、マウスの当たり判定・解除・閉じる操作をする)
	void Update();

	//2Dの描画(開いている間だけ。一番手前に出すので最後に呼ぶ)
	void Draw();

	//---- 設定 ----

	//各タブで共有する情報をセット
	// _spContext ... 共有する情報
	void SetContext(const std::shared_ptr<InventoryUIContext>& _spContext) { m_spContext = _spContext; }

	//ウィンドウの位置をセット(1段のときのウィンドウの中心。段が増えたら下に伸びる)
	// _pos ... ウィンドウの中心(画面中央が原点、y は上向き)
	void SetPos(const Math::Vector2& _pos) { m_pos = _pos; }

	//---- 開閉 ----

	//ウィンドウを開く
	void Open();

	//ウィンドウを閉じる
	void Close();

	//ウィンドウが開いているか
	bool IsOpen() const;

private:

	//---- メンバ変数 ----

	//画面全体を暗くする黒(引き伸ばして、アルファ値で暗さを決める)
	std::shared_ptr<KdTexture> m_spDimTex;

	//ウィンドウの背景(上の帯と本体)
	std::shared_ptr<KdTexture> m_spBackTex;

	//「クイックスロット」の文字
	std::shared_ptr<KdTexture> m_spTitleTex;

	//空のマス
	std::shared_ptr<KdTexture> m_spCellTex;

	//マウスを乗せたマスに重ねる赤い枠と×
	std::shared_ptr<KdTexture> m_spRemoveTex;

	//閉じるボタン(通常)
	std::shared_ptr<KdTexture> m_spCloseTex;

	//閉じるボタン(マウスを乗せたとき)
	std::shared_ptr<KdTexture> m_spCloseHoverTex;

	//案内文「クリックで外す」
	std::shared_ptr<KdTexture> m_spGuideRemoveTex;

	//案内文「右クリック：閉じる」
	std::shared_ptr<KdTexture> m_spGuideCloseTex;

	//「n / max」の「/」
	std::shared_ptr<KdTexture> m_spNumSlashTex;

	//各タブで共有する情報(プレイヤーと開閉フラグを持つ)
	std::shared_ptr<InventoryUIContext> m_spContext = nullptr;

	//1段のときのウィンドウの中心(画面中央が原点、y は上向き)
	Math::Vector2 m_pos = Math::Vector2::Zero;

	//マウスを乗せているマスの番号(乗せていなければ -1)
	int m_hoverSlotIndex = -1;

	//閉じるボタンにマウスが乗っているか
	bool m_closeHoverFlg = false;

	//開いた直後か(開いたときのクリックで、すぐマスを外さないため)
	bool m_openedThisFrameFlg = false;

	//---- 取得 ----

	//プレイヤーの所持品を返す(取れなければ nullptr)
	std::shared_ptr<PlayerInventory> GetPlayerInventory() const;

	//クイックスロットの枠の数を返す(取れなければ 0)
	int GetSlotMax() const;

	//---- その他の処理 ----

	//段の数を返す(枠の数を1段の数で割って切り上げ。最低1段)
	int CalcRowNum() const;

	//ウィンドウの大きさを返す(段の数から計算)
	Math::Vector2 CalcWindowSize() const;

	//ウィンドウの今の中心を返す(上の端は動かさず、段が増えた分だけ下に伸ばす)
	Math::Vector2 CalcWindowCenter() const;

	//i 番目のマスの中心の位置を返す(段ごとに中央寄せ)
	// _index ... マスの番号
	Math::Vector2 CalcSlotPos(int _index) const;

	//位置がどのマスに当たっているかを返す(当たっていなければ -1)
	// _pos ... 調べる位置(画面中央が原点、y は上向き)
	int HitSlot(const Math::Vector2& _pos) const;

	//位置が閉じるボタンに当たっているか
	// _pos ... 調べる位置(画面中央が原点、y は上向き)
	bool HitCloseButton(const Math::Vector2& _pos) const;

	//位置がウィンドウの中か
	// _pos ... 調べる位置(画面中央が原点、y は上向き)
	bool HitWindow(const Math::Vector2& _pos) const;

	//マスの当たり判定と、クリックで外す処理
	// _mousePos ... マウスの位置
	// _clickFlg ... このフレームに左クリックしたか
	void UpdateSlot(const Math::Vector2& _mousePos, bool _clickFlg);

	//閉じる操作(×ボタン・右クリック・ウィンドウの外のクリック)の処理
	// _mousePos ... マウスの位置
	// _clickFlg ... このフレームに左クリックしたか
	//戻り値 ... 閉じたら true
	bool UpdateClose(const Math::Vector2& _mousePos, bool _clickFlg);

	//画面全体を暗くする
	void DrawDim();

	//背景・タイトル・「n / max」・閉じるボタンを描く
	void DrawFrame();

	//マス・マスの番号・アイコン・所持数0の「0」・赤い枠と×を描く
	void DrawSlot();

	//案内文を描く
	void DrawGuide();
};
