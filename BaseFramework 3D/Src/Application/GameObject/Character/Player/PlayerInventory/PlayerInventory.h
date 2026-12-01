#pragma once

class ItemGetUIController;

//持っているアイテム1種類分の情報
struct Inventory
{
	//アイテムの番号
	int m_ID = 0;
	//持っている数
	int m_num = 0;
	//アイテムの名前
	std::string m_name;

	//クイックスロットに入れる?
	bool ItemBarFlg = true;
};

//プレイヤーが持ってるアイテムの数を管理するクラス
class PlayerInventory
{
public:

	//---- コンストラクタ・デストラクタ ----

	//コンストラクタ
	PlayerInventory() {};

	//デストラクタ
	~PlayerInventory() {};

	//---- 基本の処理 ----

	//jsonからアイテムの一覧を読み込んで、所持数0で初期化
	void Init();

	//---- 取得 ----

	//消費アイテムのインベントリを返す
	//戻り値 ... 消費アイテムのインベントリ(コピー)
	std::vector<Inventory> GetConsumableInventory() { return m_consumableInventory; }

	//武器強化素材のインベントリを返す
	//戻り値 ... 武器強化素材のインベントリ(コピー)
	std::vector<Inventory> GetWeaponsStrengtheningInventory() { return m_weaponsStrengtheningInventory; }
	
	//クイックインベントリー
	std::vector<Inventory> GetPconsumableItemBarInventory() { return m_consumableItemBarInventory; }


	//消費アイテムの数を取得
	// _consumableType ... 数を知りたい消費アイテムの番号
	int GetConsumableInventoryNum(int _consumableType);

	//武器強化素材の数を取得
	// _weaponsStrengtheningType ... 数を知りたい武器強化素材の番号
	int GetWeaponsStrengtheningInventoryNum(int _weaponsStrengtheningType);

	//消費アイテムのインベントリリストを取得
	const std::vector<Inventory>& GetConsumableInventoryList() { return m_consumableInventory; }

	//クイックインベントリーリストを取得
	const std::vector<Inventory>& GetConsumableItemBarInventoryList() { return m_consumableItemBarInventory; }

	//武器強化素材のインベントリリストを取得
	const std::vector<Inventory>& GetWeaponsStrengtheningInventoryList() { return m_weaponsStrengtheningInventory; }

	//所持金を取得
	long GetMoney() const { return m_money; }

	//クイックスロットに設定されてるか
	// _consumableType ... 消費アイテムの番号
	bool GetQuickSlotFlg(int _consumableType);

	//クイックスロットに入れられる最大数を返す
	const int GetQUICK_SLOT_MAX() { return QUICK_SLOT_MAX; }

	//クイックスロットに入っている消費アイテムの数を返す
	const int GetConsumableItemBarInventoryListSize() { return m_consumableItemBarInventory.size(); }

	//クイックスロットがいっぱいかを返す
	//戻り値 ... いっぱいならtrue
	bool IsQuickSlotFull() const;

	//---- 設定 ----

	//消費アイテムがインベントリで増えたとき
	// _consumableType ... 増やす消費アイテムの番号
	void AddConsumableInventory(int _consumableType);

	//クイックスロットに登録・解除
	// _consumableType ... 登録・解除する番号
	// _flg ... true(登録)・false(解除)
	void AddQuickSlot(int _consumableType,bool _flg);

	//クイックスロット登録を反転させる
	// _consumableType ... 登録・解除する番号
	void AddQuickSlot(int _consumableType);

	//武器強化素材がインベントリで増えたとき
	// _weaponsStrengtheningType ... 増やす武器強化素材の番号
	void AddWeaponsStrengtheningInventory(int _weaponsStrengtheningType);

	//アイテムを手に入れたときのUIをセット
	// _spItemGetUIController ... アイテム取得UIの管理
	void SetItemGetUIController(std::shared_ptr<ItemGetUIController>_spItemGetUIController) { m_wpItemGetUIController = _spItemGetUIController; }

	//消費アイテムのインベントリリストを設定
	// _consumable ... 設定する消費アイテムのリスト
	void SetConsumableInventoryList(const std::vector<Inventory>& _consumable);

	//武器強化素材のインベントリリストを設定
	// _weapons ... 設定する武器強化素材のリスト
	void SetWeaponsStrengtheningInventoryList(const std::vector<Inventory>& _weapons);

	//所持金を設定(セーブデータを読み込んだとき)
	// _money ... 設定する所持金(0未満は0にする)
	void SetMoney(long _money) { m_money = std::max(0L, _money); }

	//お金が増えたとき(拾った・もらった)
	// _money ... 増やす金額(0以下なら何もしない)
	void AddMoney(long _money) { if (_money > 0) { m_money += _money; } }

	//---- その他の処理 ----

	//消費アイテムが使われたとき
	// _consumableType ... 使う消費アイテムの番号
	void UseConsumableInventory(int _consumableType);

	//武器強化素材が使われたとき
	// _weaponsStrengtheningType ... 使う武器強化素材の番号
	// _num ... 使う数
	void UseWeaponsStrengtheningInventory(int _weaponsStrengtheningType, int _num);


	//お金を使うとき。足りなければ使わずにfalseを返す
	// _money ... 使う金額
	bool UseMoney(long _money)
	{
		if (_money < 0 || m_money < _money) { return false; }
		m_money -= _money;
		return true;
	}

private:

	//消費アイテムの数に変化があった時
	void RefreshQuickSlot();

	//---- メンバ変数 ----

	//各番号の消費アイテムがどれだけあるか
	std::vector<Inventory>m_consumableInventory;

	//クイックスロット(画面下のアイテムバー)に入っている消費アイテム
	std::vector<Inventory>m_consumableItemBarInventory;

	//武器強化素材がどれだけあるか
	std::vector<Inventory>m_weaponsStrengtheningInventory;

	//アイテムを手に入れたときのUI
	std::weak_ptr<ItemGetUIController>m_wpItemGetUIController;

	//お金
	long m_money = 0;

	//クイックスロットに設定できる数
	static const int QUICK_SLOT_MAX = 3;
};
