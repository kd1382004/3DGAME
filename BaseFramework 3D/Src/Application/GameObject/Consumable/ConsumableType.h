#pragma once

//=============================================
// 消費アイテムの定義
//
// 消費アイテムを増やす・消すときに触るのは、このファイルの
//   ① enum ConsumableType
//   ② UAConsumableDefs(表)
// の2か所だけ。あとは
//   ・画像を Asset/Textures/GameUI/Item/Potion/<名前>/ に置く
//   ・使ったときの処理を ConsumableUseController の表に足す(効果があるものだけ)
//   ・値段をショップのエディタで入れる
// JSONは「名前」で読むので、番号を振り直す必要はない
//=============================================

//消費アイテムの種類(この順番がゲーム内の番号になる)
enum ConsumableType
{
	//即座に回復
	ConsumableType_InstantHeal = 0,

	//攻撃力が一時的にアップ
	ConsumableType_AttackBoostPotion,

	// スタミナ即座に回復
	ConsumableType_InstantStaminaHeal,

	// スタミナ量増加（最大スタミナ増加）
	ConsumableType_StaminaMaxUP,

	// スタミナ回復量アップ（時間制限）
	ConsumableType_StaminaRegenBoost,

	// 地図の巻物（その階のミニマップを全部表示）
	ConsumableType_MapScroll,


	//消費アイテム種類数
	ConsumableTypeMax
};

//消費アイテム1種類分の情報
struct ConsumableDef
{
	ConsumableType m_type;		// 種類
	const char* m_name;		// 名前(画像フォルダ名・JSONの"name")
};

//消費アイテムの一覧(enum と同じ順番で書く)
inline constexpr ConsumableDef UAConsumableDefs[] =
{
	{ ConsumableType_InstantHeal,        "InstantHealPotion"        },
	{ ConsumableType_AttackBoostPotion,  "AttackBoostPotion"        },
	{ ConsumableType_InstantStaminaHeal, "InstantStaminaHealPotion" },
	{ ConsumableType_StaminaMaxUP,       "StaminaMaxUPPotion"       },
	{ ConsumableType_StaminaRegenBoost,  "StaminaRegenBoostPotion"  },
	{ ConsumableType_MapScroll,          "MapScroll"                },
};

//enum と表の数がずれていたらコンパイルエラーにする(追加し忘れ防止)
static_assert(sizeof(UAConsumableDefs) / sizeof(UAConsumableDefs[0]) == ConsumableTypeMax,
	"ConsumableType と UAConsumableDefs の数が合っていません");

//番号から消費アイテムの名前を返す
// _id ... 消費アイテムの番号
//戻り値 ... 名前(範囲外なら空文字)
inline const char* GetConsumableName(int _id)
{
	if (_id < 0 || _id >= ConsumableTypeMax) { return ""; }
	return UAConsumableDefs[_id].m_name;
}

//名前から消費アイテムの番号を返す
// _name ... 消費アイテムの名前
//戻り値 ... 番号(見つからなければ -1)
inline int FindConsumableID(const std::string& _name)
{
	for (int i = 0; i < ConsumableTypeMax; i++)
	{
		if (_name == UAConsumableDefs[i].m_name) { return i; }
	}
	return -1;
}

//JSONの消費アイテム1件から番号を返す
//"name" があれば名前で探す(消した消費アイテムは -1)。無ければ古い形式として "id" を使う
// _item ... JSONの1件
//戻り値 ... 番号(使えなければ -1)
inline int GetJsonConsumableID(const nlohmann::json& _item)
{
	if (_item.contains("name") && _item["name"].is_string())
	{
		return FindConsumableID(_item["name"].get<std::string>());
	}
	return _item.value("id", -1);
}

//JSONのアイテム1件から番号を返す
//"consumable" の配列だけ名前で探し、それ以外(素材・武器)は今まで通り "id" を使う
// _item ... JSONの1件
// _key ... その1件が入っていた配列の名前("consumable" / "materials" など)
//戻り値 ... 番号(使えなければ -1)
inline int GetJsonItemID(const nlohmann::json& _item, const std::string& _key)
{
	if (_key == "potions") { return GetJsonConsumableID(_item); }
	return _item.value("id", -1);
}
