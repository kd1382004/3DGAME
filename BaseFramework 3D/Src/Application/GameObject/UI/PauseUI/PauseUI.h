#pragma once

//=============================================
// ポーズメニュー(シングルトン)
//   ESCで開く一時停止画面。メインメニュー・音量設定・確認ダイアログの3画面を持つ
//=============================================
class PauseUI
{
public:

	//---- シングルトン ----

	//インスタンスを返す
	// 常に存在する && 必ず1つしか存在しない(1つしか存在出来ない)
	// どこからでもアクセスが可能で便利だが
	// 何でもかんでもシングルトンという思考はNG
	static PauseUI& Instance()
	{
		static PauseUI instance;
		return instance;
	}

	//---- コンストラクタ・デストラクタ ----

	//デストラクタ
	~PauseUI() {};

	//---- 基本の処理 ----

	//更新(今の画面に合わせて処理を分ける)
	void Update();

	//2Dの描画(開いていないときは何も描かない)
	void DrawSprite();

	//---- 取得 ----

	//ポーズメニューを開いているかを返す
	//戻り値 ... 開いているならtrue
	bool GetPauseMenuFlg() { return m_pauseMenuFlg; }

private:

	//---- コンストラクタ(シングルトンなので外からは作れない) ----

	//コンストラクタ(画像を読み込んで位置を決める)
	PauseUI() { Init(); };

	//---- 型 ----

	//今どの画面を出しているか
	enum class PausePage
	{
		Main,			//メインメニュー
		Volume,			//音量設定
		ConfirmTitle,	//「タイトルへ戻りますか？」
		ConfirmExit,	//「ゲームを終了しますか？」
	};

	//ドラッグしているバー
	enum DragSlider
	{
		DragSlider_Master = 0,	//全体
		DragSlider_BGM,			//BGM
		DragSlider_SE,			//効果音
		DragSlider_Siz,			//バーの数

		DragSlider_None,		//ドラッグしていない
	};

	//---- 初期化 ----

	//初期化(画像の読み込みと位置の設定)
	void Init();

	//画像を読み込む
	void TexLoad();

	//画像の位置を決める
	void SetTexPos();

	//---- メインメニュー ----

	//メインメニューの更新(ボタンのホバー・クリック)
	void MainMenuUpdate();

	//メインメニューの描画
	void MainMenuDraw();

	//---- 音量設定 ----

	//音量設定の更新
	void VolumePageUpdate();

	//音量設定の描画
	void VolumePageDraw();

	//「戻る」ボタンの更新
	void BackButtonUpdate();

	//つまみのドラッグの更新
	void SliderDragUpdate();

	//バーの上にマウスが乗っているか
	// _sliderPos ... バーの位置(中心)
	//戻り値 ... 乗っているならtrue
	bool IsMouseOnSlider(const Math::Vector2& _sliderPos);

	//つまみの上にマウスが乗っているか
	// _sliderPos ... バーの位置(中心)
	// _vol ... 今の音量(0〜1)
	//戻り値 ... 乗っているならtrue
	bool IsMouseOnThumb(const Math::Vector2& _sliderPos, float _vol);

	//マウスのxから音量を計算
	// _sliderPos ... バーの位置(中心)
	//戻り値 ... 音量(0〜1)
	float MouseXToVol(const Math::Vector2& _sliderPos);

	//音量をセット(VOLInfoへ)
	// _index ... 0:全体 1:BGM 2:効果音
	// _vol ... 音量(0〜1)
	void SetVolume(int _index, float _vol);

	//音量を取得(VOLInfoから)
	// _index ... 0:全体 1:BGM 2:効果音
	//戻り値 ... 音量(0〜1)
	float GetVolume(int _index);

	//バーの位置を取得
	// _slider ... どのバーか
	//戻り値 ... バーの位置(中心)
	Math::Vector2 GetSliderPos(DragSlider _slider);

	//---- 確認ダイアログ ----

	//確認ダイアログの更新(「はい」「いいえ」)
	void ConfirmUpdate();

	//確認ダイアログの描画
	void ConfirmDraw();

	//---- その他の処理 ----

	//画像の上にマウスが乗っているか
	// _spTex ... 画像
	// _pos ... 画像の位置(中心)
	//戻り値 ... 乗っているならtrue
	bool IsMouseOnTex(const std::shared_ptr<KdTexture>& _spTex, const Math::Vector2& _pos);

	//メニューを開く・閉じるを切り替える(ESC・「ゲームに戻る」の両方で使う)
	void PauseClose();

	//---- メンバ変数(状態) ----

	//ポーズメニューを開いているか
	bool m_pauseMenuFlg = false;

	//ESCキーを押しっぱなしか(押した瞬間だけ反応させる)
	bool m_escFlg = false;

	//今の画面
	PausePage m_pausePage = PausePage::Main;

	//ドラッグしているバーの番号
	DragSlider m_dragIndex = DragSlider_None;

	//---- メンバ変数(マウスが乗っているか) ----

	//メインメニューの各ボタン
	bool m_resumeButtonHoverFlg = false;	//「ゲームに戻る」
	bool m_volumeButtonHoverFlg = false;	//「音量設定」
	bool m_titleButtonHoverFlg = false;		//「タイトルへ」
	bool m_exitButtonHoverFlg = false;		//「ゲーム終了」

	//つまみ(0:全体 1:BGM 2:効果音)
	bool m_thumbHoverFlg[DragSlider_Siz] = {};

	//「戻る」
	bool m_backButtonHoverFlg = false;

	//確認ダイアログの「はい」「いいえ」
	bool m_yesButtonHoverFlg = false;
	bool m_noButtonHoverFlg = false;

	//==== メンバ変数(画像) ====

	//---- パネル ----

	//メインメニューのパネル
	std::shared_ptr<KdTexture> m_spMainPanelTex;
	//音量設定のパネル
	std::shared_ptr<KdTexture> m_spVolumePanelTex;
	//確認ダイアログのパネル
	std::shared_ptr<KdTexture> m_spConfirmPanelTex;

	//---- ボタン ----

	//「ゲームに戻る」(通常・マウスを乗せたとき)
	std::shared_ptr<KdTexture> m_spResumeButtonTex;
	std::shared_ptr<KdTexture> m_spResumeButtonHoverTex;
	//「音量設定」(通常・マウスを乗せたとき)
	std::shared_ptr<KdTexture> m_spVolumeButtonTex;
	std::shared_ptr<KdTexture> m_spVolumeButtonHoverTex;
	//「タイトルへ」(通常・マウスを乗せたとき)
	std::shared_ptr<KdTexture> m_spTitleButtonTex;
	std::shared_ptr<KdTexture> m_spTitleButtonHoverTex;
	//「ゲーム終了」(通常・マウスを乗せたとき)
	std::shared_ptr<KdTexture> m_spExitButtonTex;
	std::shared_ptr<KdTexture> m_spExitButtonHoverTex;
	//「戻る」(通常・マウスを乗せたとき)
	std::shared_ptr<KdTexture> m_spBackButtonTex;
	std::shared_ptr<KdTexture> m_spBackButtonHoverTex;
	//「はい」(通常・マウスを乗せたとき)
	std::shared_ptr<KdTexture> m_spYesButtonTex;
	std::shared_ptr<KdTexture> m_spYesButtonHoverTex;
	//「いいえ」(通常・マウスを乗せたとき)
	std::shared_ptr<KdTexture> m_spNoButtonTex;
	std::shared_ptr<KdTexture> m_spNoButtonHoverTex;

	//---- 文字 ----

	//「一時停止」
	std::shared_ptr<KdTexture> m_spPauseTitleTex;
	//「音量設定」
	std::shared_ptr<KdTexture> m_spVolumeTitleTex;
	//「ESCで閉じる」
	std::shared_ptr<KdTexture> m_spEscCloseTex;
	//「ESCで戻る」
	std::shared_ptr<KdTexture> m_spEscBackTex;

	//「タイトルへ戻りますか？」
	std::shared_ptr<KdTexture> m_spConfirmTitleTitleTex;
	//「ゲームを終了しますか？」
	std::shared_ptr<KdTexture> m_spConfirmTitleExitTex;
	//「今回の探索の進み具合は失われます」
	std::shared_ptr<KdTexture> m_spConfirmMsgTitleTex;
	//「今回の探索の進み具合は保存されません」
	std::shared_ptr<KdTexture> m_spConfirmMsgExitTex;
	//「全体」
	std::shared_ptr<KdTexture> m_spMasterTex;
	//「BGM」
	std::shared_ptr<KdTexture> m_spBGMTex;
	//「効果音」
	std::shared_ptr<KdTexture> m_spSETex;
	//「%」
	std::shared_ptr<KdTexture> m_spPercentTex;

	//後ろを暗くする黒い画像
	std::shared_ptr<KdTexture> m_spBlackTex;

	//---- スライダー ----

	//バーの枠
	std::shared_ptr<KdTexture> m_spSliderTrackTex;
	//バーの中身(音量の分だけ左から切り取って描く)
	std::shared_ptr<KdTexture> m_spSliderFillTex;
	//つまみ(通常・マウスを乗せたとき)
	std::shared_ptr<KdTexture> m_spSliderThumbTex;
	std::shared_ptr<KdTexture> m_spSliderThumbHoverTex;

	//==== メンバ変数(位置) ====

	//パネル
	Math::Vector2 m_mainPanelPos;
	Math::Vector2 m_volumePanelPos;
	Math::Vector2 m_confirmPanelPos;

	//ボタン(通常・マウスを乗せたときは同じ位置)
	Math::Vector2 m_resumeButtonPos;
	Math::Vector2 m_volumeButtonPos;
	Math::Vector2 m_titleButtonPos;
	Math::Vector2 m_exitButtonPos;
	Math::Vector2 m_backButtonPos;
	Math::Vector2 m_yesButtonPos;
	Math::Vector2 m_noButtonPos;

	//文字
	Math::Vector2 m_pauseTitlePos;
	Math::Vector2 m_volumeTitlePos;
	Math::Vector2 m_escClosePos;			//メインメニューの「ESCで閉じる」
	Math::Vector2 m_volumeEscClosePos;		//音量設定の「ESCで閉じる」
	Math::Vector2 m_confirmTitlePos;		//質問(タイトルへ・ゲーム終了で同じ位置)
	Math::Vector2 m_confirmMsgPos;			//説明(タイトルへ・ゲーム終了で同じ位置)
	Math::Vector2 m_masterPos;				//「全体」(左端)
	Math::Vector2 m_BGMPos;					//「BGM」(左端)
	Math::Vector2 m_SEPos;					//「効果音」(左端)
	Math::Vector2 m_masterPercentPos;		//「全体」の「%」(左端)
	Math::Vector2 m_BGMPercentPos;			//「BGM」の「%」(左端)
	Math::Vector2 m_SEPercentPos;			//「効果音」の「%」(左端)

	//スライダー(バーの中心)
	Math::Vector2 m_masterSliderPos;
	Math::Vector2 m_BGMSliderPos;
	Math::Vector2 m_SESliderPos;
};
