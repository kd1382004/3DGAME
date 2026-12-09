#pragma once

//////////////////////////////////////////////////////////////
// Assetのファイルのパス
// 何か所でも使うパスはここにまとめる
// 中の文字列(Titel / Wepon / ObjeData / Praeyr など)は、セーブデータやexe側のAssetと合わせるため変えない
//////////////////////////////////////////////////////////////

//---------- プレイヤーのセーブデータ ----------

//持ち物・お金のファイルのパス
constexpr const char* kPlayerInventoryDataPath = "Asset/Data/PlayerData/PlayerInventoryData.json";

//装備中の武器のファイルのパス
constexpr const char* kPlayerEquipDataPath = "Asset/Data/PlayerData/PlayerEquipData.json";

//ショップの在庫のファイルのパス
constexpr const char* kShopStockDataPath = "Asset/Data/PlayerData/ShopStockData.json";

//---------- マスターデータ ----------

//ショップの商品の一覧のファイルのパス
constexpr const char* kShopMasterDataPath = "Asset/Data/Shop/ShopMasterData.json";

//武器強化素材の名前の一覧のファイルのパス
constexpr const char* kWeaponsStrengtheningItemNamePath = "Asset/Data/ObjeData/Item/WeaponsStrengtheningItem/WeaponsStrengtheningItemName.json";

//宝箱のドロップテーブルのファイルのパス
constexpr const char* kTreasureChestTablePath = "Asset/Data/ObjeData/Item/TreasureChestTable/slot.json";

//---------- キャラのステータス ----------

//プレイヤーのステータスのファイルのパス
constexpr const char* kPlayerStatusPath = "Asset/Data/ObjeData/Character/Praeyr/Status/Status.json";

//ゴブリンのステータスのファイルのパス
constexpr const char* kGoblinStatusPath = "Asset/Data/ObjeData/Character/Enemy/Goblin/Status/Status.json";

//ゴーレムのステータスのファイルのパス
constexpr const char* kGolemStatusPath = "Asset/Data/ObjeData/Character/Enemy/Golem/Status/Status.json";

//スクラップボットのステータスのファイルのパス
constexpr const char* kScrapBotStatusPath = "Asset/Data/ObjeData/Character/Enemy/ScrapBot/Status/Status.json";

//燼鬼のステータスのファイルのパス
constexpr const char* kCinderImpStatusPath = "Asset/Data/ObjeData/Character/Enemy/CinderImp/Status/Status.json";

//骸骨兵のステータスのファイルのパス
constexpr const char* kSkeletonWarriorStatusPath = "Asset/Data/ObjeData/Character/Enemy/SkeletonWarrior/Status/Status.json";

//プレスボットのステータスのファイルのパス
constexpr const char* kPressBotStatusPath = "Asset/Data/ObjeData/Character/Enemy/PressBot/Status/Status.json";

//溶岩の剛鬼のステータスのファイルのパス
constexpr const char* kMagmaBruteStatusPath = "Asset/Data/ObjeData/Character/Enemy/MagmaBrute/Status/Status.json";

//骨の巨躯のステータスのファイルのパス
constexpr const char* kBoneBehemothStatusPath = "Asset/Data/ObjeData/Character/Enemy/BoneBehemoth/Status/Status.json";

//巨人(ボス)のステータスのファイルのパス
constexpr const char* kGiantStatusPath = "Asset/Data/ObjeData/Character/Enemy/Boss/Giant/Status/Status.json";

//タイタン(ボス)のステータスのファイルのパス
constexpr const char* kTitanStatusPath = "Asset/Data/ObjeData/Character/Enemy/Boss/Titan/Status/Status.json";
