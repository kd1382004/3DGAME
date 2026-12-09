//---- 自分のヘッダー ----
#include"WeaponStrengtheningEditor.h"		//武器強化データ編集エディター

//---- 武器 ----
#include"../../GameObject/Weapon/WeaponBase.h"					//武器の基底クラス kStrengtheningKeys / WeaponsStrengtheningSiz

//---- 標準ライブラリ ----
#include<map>								//連想配列(std::map)
#include"../../Info/Constant/Constant.h"		//2つ以上のファイルで使う定数

namespace
{
	//伸び率の入力の最大
	constexpr float kGrowthRateMax = 3.0f;
	//広い入力欄の幅
	constexpr float kWideItemWidth = 100.0f;
	//入力欄の幅
	constexpr float kItemWidth = 80.0f;
	//ドラッグで変わる速さ
	constexpr float kDragSpeed = 0.01f;
}

//=============================================
// コンストラクタ・デストラクタ
//=============================================

//コンストラクタ(ファイルを読み込む)
// _filePath ... 編集するjsonのパス
WeaponStrengtheningEditor::WeaponStrengtheningEditor(const std::string& _filePath)
	: m_filePath(_filePath)
{
	Load();
}

//=============================================
// 基本の処理
//=============================================

// 毎フレーム ImGui のフレーム内で呼ぶ
// _open ... ウィンドウを開いているか(×で閉じるとfalseになる)
void WeaponStrengtheningEditor::Draw(bool* _open)
{
	if (!ImGui::Begin("Weapon Strengthening Editor", _open))
	{
		ImGui::End();
		return;
	}

	// ---- 上部ボタン ----
	if (ImGui::Button("Load")) Load();
	ImGui::SameLine();
	if (ImGui::Button("Save")) Save();

	if (m_dirty)
	{
		ImGui::SameLine();
		ImGui::TextColored(kUnsavedColor, U8("* 未保存"));
	}
	if (!m_message.empty())
	{
		ImGui::SameLine();
		ImGui::TextUnformatted(m_message.c_str());
	}

	ImGui::Separator();

	if (!m_data.is_object() || m_data.empty())
	{
		ImGui::TextUnformatted(U8("データがありません"));
		ImGui::End();
		return;
	}

	// ---- 武器ごとのタブ ----
	if (ImGui::BeginTabBar("Weapons"))
	{
		for (auto& [weaponKey, weapon] : m_data.items())
		{
			if (!weapon.is_object()) continue;

			if (ImGui::BeginTabItem(weaponKey.c_str()))
			{
				DrawWeapon(weapon);
				ImGui::EndTabItem();
			}
		}
		ImGui::EndTabBar();
	}

	ImGui::End();
}

//=============================================
// その他の処理
//=============================================

//ファイルを読み込む
//戻り値 ... 読めたらtrue
bool WeaponStrengtheningEditor::Load()
{
	std::ifstream file(m_filePath);
	if (!file)
	{
		m_message = U8("読み込み失敗: ファイルが開けません");
		return false;
	}

	nlohmann::json data = nlohmann::json::parse(file, nullptr, false);
	if (data.is_discarded())
	{
		m_message = U8("読み込み失敗: JSONが壊れています");
		return false;
	}

	m_data = std::move(data);
	m_dirty = false;
	m_message = U8("読み込みました");
	return true;
}

//ファイルに保存する
//戻り値 ... 保存できたらtrue
bool WeaponStrengtheningEditor::Save()
{
	// エラーが1件でもあれば保存しない
	for (auto& [weaponKey, weapon] : m_data.items())
	{
		if (!weapon.is_object()) { continue; }
		if (!Validate(weapon).empty())
		{
			m_message = U8("保存失敗: ") + weaponKey + U8(" にエラーがあります");
			return false;
		}
	}

	std::ofstream file(m_filePath);
	if (!file)
	{
		m_message = U8("保存失敗: ファイルが開けません");
		return false;
	}

	file << m_data.dump(1, '\t'); // タブインデントで保存
	m_dirty = false;
	m_message = U8("保存しました");
	return true;
}

//=============================================
// 基本の処理
//=============================================

// 1つの武器の全項目を表で表示
// _weapon ... 武器のjson
void WeaponStrengtheningEditor::DrawWeapon(nlohmann::json& _weapon)
{
	constexpr ImGuiTableFlags kFlags =
		ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingFixedFit;

	if (!ImGui::BeginTable("Items", 8, kFlags)) return;

	ImGui::TableSetupColumn(U8("項目"));
	ImGui::TableSetupColumn(U8("ノードID"));
	ImGui::TableSetupColumn("LvMax");
	ImGui::TableSetupColumn(U8("アイテムID"));
	ImGui::TableSetupColumn(U8("初期必要数"));
	ImGui::TableSetupColumn(U8("増加率"));
	ImGui::TableSetupColumn(U8("前提ノード"));
	ImGui::TableSetupColumn(U8("合計必要数"));
	ImGui::TableHeadersRow();

	// nlohmann::json はキーをアルファベット順に並べるので、ゲームと同じ kStrengtheningKeys の順で回す
	for (int i = 0; i < WeaponsStrengtheningSize; ++i)
	{
		const char* itemKey = kStrengtheningKeys[i];
		if (!_weapon.contains(itemKey) || !_weapon[itemKey].is_object()) { continue; }
		nlohmann::json& item = _weapon[itemKey];

		ImGui::PushID(itemKey);
		ImGui::TableNextRow();

		ImGui::TableNextColumn(); ImGui::TextUnformatted(itemKey);
		// MyNodeID がまだないデータには種類の番号を入れておく
		if (!item.contains("MyNodeID"))
		{
			item["MyNodeID"] = i;
			m_dirty = true;
		}
		ImGui::TableNextColumn(); EditInt(item, "MyNodeID", 0, 999);
		ImGui::TableNextColumn(); EditInt(item, "LvMax", 0, 99);
		ImGui::TableNextColumn(); EditInt(item, "strengtheningItem_ID", 0, 999);
		ImGui::TableNextColumn(); EditInt(item, "InitialNextLvNum", 1, 9999);
		ImGui::TableNextColumn(); EditFloat(item, "GrowthRate", 1.0f, kGrowthRateMax);
		ImGui::TableNextColumn(); EditInt(item, "PreconditionNodeID", -1, 999);
		ImGui::TableNextColumn(); DrawPreview(item);

		ImGui::PopID();
	}

	ImGui::EndTable();

	// 検証結果
	const std::vector<std::string> errors = Validate(_weapon);
	if (errors.empty())
	{
		ImGui::TextColored(kOkColor, U8("前提ノード: OK（-1 = 前提なし）"));
	}
	for (const std::string& e : errors)
	{
		ImGui::TextColored(kErrorColor, "%s", e.c_str());
	}
}

// 各レベルで必要な個数と合計を表示
// _item ... 強化項目のjson
void WeaponStrengtheningEditor::DrawPreview(const nlohmann::json& _item)
{
	const int   lvMax = _item.value("LvMax", 0);
	const int   initial = _item.value("InitialNextLvNum", 1);
	const float rate = _item.value("GrowthRate", 1.0f);

	std::string text;
	int total = 0;
	for (int lv = 0; lv < lvMax; ++lv)
	{
		const int num = static_cast<int>(std::ceil(initial * std::pow(rate, lv)));
		total += num;
		if (!text.empty()) text += ", ";
	}
	text += U8("  (計 ") + std::to_string(total) + ")";

	ImGui::TextUnformatted(text.c_str());
}

//=============================================
// その他の処理
//=============================================

//整数の項目を編集する
// _obj ... 編集するjson
// _key ... 項目の名前
// _min ... 最小値
// _max ... 最大値
void WeaponStrengtheningEditor::EditInt(nlohmann::json& _obj, const char* _key, int _min, int _max)
{
	int v = _obj.value(_key, 0);
	ImGui::SetNextItemWidth(kWideItemWidth);
	if (ImGui::InputInt((std::string("##") + _key).c_str(), &v))
	{
		_obj[_key] = std::clamp(v, _min, _max);
		m_dirty = true;
	}
}

//小数の項目を編集する
// _obj ... 編集するjson
// _key ... 項目の名前
// _min ... 最小値
// _max ... 最大値
void WeaponStrengtheningEditor::EditFloat(nlohmann::json& _obj, const char* _key, float _min, float _max)
{
	float v = _obj.value(_key, 1.0f);
	ImGui::SetNextItemWidth(kItemWidth);
	if (ImGui::DragFloat((std::string("##") + _key).c_str(), &v, kDragSpeed, _min, _max, "%.2f",
		ImGuiSliderFlags_AlwaysClamp))
	{
		// 1.2000000476... のような値で保存されないよう小数2桁に丸める
		_obj[_key] = std::round(static_cast<double>(v) * kRoundScale) / kRoundScale;
		m_dirty = true;
	}
}

// MyNodeID / PreconditionNodeID の検証。問題があればメッセージを返す（空なら OK）
// _weapon ... 武器のjson
std::vector<std::string> WeaponStrengtheningEditor::Validate(const nlohmann::json& _weapon) const
{
	std::vector<std::string> errors;
	std::map<int, std::string> idToKey; // MyNodeID → キー名
	std::map<int, int>         idToPre; // MyNodeID → PreconditionNodeID

	for (int i = 0; i < WeaponsStrengtheningSize; ++i)
	{
		const char* key = kStrengtheningKeys[i];
		if (!_weapon.contains(key) || !_weapon[key].is_object())
		{
			errors.push_back(std::string(key) + U8(": 項目がありません"));
			continue;
		}

		const int id = _weapon[key].value("MyNodeID", -1);
		const int pre = _weapon[key].value("PreconditionNodeID", -1);

		auto [it, ok] = idToKey.emplace(id, key);
		if (!ok)
		{
			errors.push_back(U8("MyNodeIDが重複: ") + std::to_string(id) + " (" + it->second + " / " + key + ")");
			continue;
		}
		if (pre == id)
		{
			errors.push_back(std::string(key) + U8(": 自分自身を前提にしています（根元は -1）"));
		}
		idToPre[id] = pre;
	}

	for (const auto& [id, pre] : idToPre)
	{
		if (pre < 0 || pre == id) { continue; }

		if (!idToKey.count(pre))
		{
			errors.push_back(idToKey[id] + U8(": 前提ID ") + std::to_string(pre) + U8(" が存在しません"));
			continue;
		}

		// 前提をたどって、ノード数を超えても根元(-1)に着かなければ循環
		int cur = id;
		int step = 0;
		while (cur >= 0 && step <= WeaponsStrengtheningSize)
		{
			auto p = idToPre.find(cur);
			if (p == idToPre.end() || p->second == cur) { cur = -1; break; }
			cur = p->second;
			++step;
		}
		if (cur >= 0)
		{
			errors.push_back(idToKey[id] + U8(": 前提ノードが循環しています"));
		}
	}

	return errors;
}
