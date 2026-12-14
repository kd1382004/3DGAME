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

//プレイヤーのステータス(レベルなど)のファイルのパス
constexpr const char* kPlayerStatusDataPath = "Asset/Data/PlayerData/PlayerStatusData.json";

//武器強化の状態のファイルのパス
constexpr const char* kPlayerWeaponStrengtheningDataPath = "Asset/Data/PlayerData/PlayerWeaponStrengtheningData.json";

//ゲームの記録(一番いい結果など)のファイルのパス
constexpr const char* kGameRecordDataPath = "Asset/Data/PlayerData/GameRecordData.json";

//---------- ゲーム結果(リザルトで見せる、ゲーム終了時の状態) ----------

//ゲーム終了時の持ち物のファイルのパス
constexpr const char* kGameResultInventoryDataPath = "Asset/Data/GameResult/PlayerInventoryData.json";

//ゲーム終了時のステータスのファイルのパス
constexpr const char* kGameResultPlayerStatusDataPath = "Asset/Data/GameResult/PlayerStatusData.json";

//ゲーム終了時の武器強化の状態のファイルのパス
constexpr const char* kGameResultWeaponStrengtheningDataPath = "Asset/Data/GameResult/PlayerWeaponStrengtheningData.json";

//---------- 設定 ----------

//キー設定のファイルのパス
constexpr const char* kKeyConfigPath = "Asset/Data/KeyConfig/KeyConfig.json";

//音量の設定のファイルのパス
constexpr const char* kVolumePath = "Asset/Data/Vol/Volume.json";

//フォグとアンビエントの設定のファイルのパス
constexpr const char* kFogAmbientPath = "Asset/Data/ObjeData/FogAmbient/FogAmbientJsonSave.json";

//---------- マスターデータ ----------

//ショップの商品の一覧のファイルのパス
constexpr const char* kShopMasterDataPath = "Asset/Data/Shop/ShopMasterData.json";

//武器強化素材の名前の一覧のファイルのパス
constexpr const char* kWeaponsStrengtheningItemNamePath = "Asset/Data/ObjeData/Item/WeaponsStrengtheningItem/WeaponsStrengtheningItemName.json";

//宝箱のドロップテーブルのファイルのパス
constexpr const char* kTreasureChestTablePath = "Asset/Data/ObjeData/Item/TreasureChestTable/slot.json";

//消費アイテムの名前の一覧のファイルのパス
constexpr const char* kConsumableNamePath = "Asset/Data/ObjeData/Item/Potions/PotionsName.json";

//武器強化の名前の一覧のファイルのパス
constexpr const char* kWeaponsStrengtheningNamePath = "Asset/Data/ObjeData/Item/WeaponsStrengthening/WeaponsStrengtheningName.json";

//武器強化の内容(マスター)のファイルのパス
constexpr const char* kWeaponsStrengtheningMasterPath = "Asset/Data/ObjeData/Weapon/MsWeaponsStrengtheningInfo.json";

//ダガーの基本ステータスのファイルのパス
constexpr const char* kDaggerBaseStatusPath = "Asset/Data/ObjeData/Weapon/Dagger/BaseWeaponStatus.json";

//ソードの基本ステータスのファイルのパス
constexpr const char* kSwordBaseStatusPath = "Asset/Data/ObjeData/Weapon/Sword/BaseWeaponStatus.json";

//ソードのコンボのファイルのパス
constexpr const char* kSwordComboPath = "Asset/Data/ObjeData/Combo/Player/Sword.json";

//マップの部屋の大きさのファイルのパス
constexpr const char* kMapRoomSizePath = "Asset/Data/ObjeData/Terrains/Map/MapSiz.json";

//キャンプの配置のファイルのパス
constexpr const char* kCampLayoutPath = "Asset/Data/ObjeData/PrepareObjeData/CampLayout.json";

//キャンプの配置の調整値のファイルのパス
constexpr const char* kCampLayoutTunePath = "Asset/Data/ObjeData/PrepareObjeData/CampLayoutTune.json";

//タイトル画面に置くオブジェクトの一覧のファイルのパス
constexpr const char* kTitleObjectListPath = "Asset/Data/ObjeData/TitelObjeData/TitelObjeListData/TitelObjeListData.json";

//---------- キャラのステータス ----------

//プレイヤーのステータスのファイルのパス
constexpr const char* kPlayerStatusPath = "Asset/Data/ObjeData/Character/Praeyr/Status/Status.json";

//ゴブリンのステータスのファイルのパス
constexpr const char* kGoblinStatusPath = "Asset/Data/ObjeData/Character/Enemy/Normal/Goblin/Status/Status.json";

//ゴーレムのステータスのファイルのパス
constexpr const char* kGolemStatusPath = "Asset/Data/ObjeData/Character/Enemy/Normal/Golem/Status/Status.json";

//スクラップボットのステータスのファイルのパス
constexpr const char* kScrapBotStatusPath = "Asset/Data/ObjeData/Character/Enemy/Normal/ScrapBot/Status/Status.json";

//燼鬼のステータスのファイルのパス
constexpr const char* kCinderImpStatusPath = "Asset/Data/ObjeData/Character/Enemy/Normal/CinderImp/Status/Status.json";

//骸骨兵のステータスのファイルのパス
constexpr const char* kSkeletonWarriorStatusPath = "Asset/Data/ObjeData/Character/Enemy/Normal/SkeletonWarrior/Status/Status.json";

//プレスボットのステータスのファイルのパス
constexpr const char* kPressBotStatusPath = "Asset/Data/ObjeData/Character/Enemy/Normal/PressBot/Status/Status.json";

//溶岩の剛鬼のステータスのファイルのパス
constexpr const char* kMagmaBruteStatusPath = "Asset/Data/ObjeData/Character/Enemy/Normal/MagmaBrute/Status/Status.json";

//骨の巨躯のステータスのファイルのパス
constexpr const char* kBoneBehemothStatusPath = "Asset/Data/ObjeData/Character/Enemy/Normal/BoneBehemoth/Status/Status.json";

//巨人(ボス)のステータスのファイルのパス
constexpr const char* kGiantStatusPath = "Asset/Data/ObjeData/Character/Enemy/Boss/Giant/Status/Status.json";

//タイタン(ボス)のステータスのファイルのパス
constexpr const char* kTitanStatusPath = "Asset/Data/ObjeData/Character/Enemy/Boss/Titan/Status/Status.json";

//---------- 敵の攻撃パターン ----------

//ゴブリンの攻撃パターンのファイルのパス
constexpr const char* kGoblinAttackPatternPath = "Asset/Data/ObjeData/EnemyAttackPattern/Goblin.json";

//ゴーレムの攻撃パターンのファイルのパス
constexpr const char* kGolemAttackPatternPath = "Asset/Data/ObjeData/EnemyAttackPattern/Golem.json";

//スクラップボットの攻撃パターンのファイルのパス
constexpr const char* kScrapBotAttackPatternPath = "Asset/Data/ObjeData/EnemyAttackPattern/ScrapBot.json";

//燼鬼の攻撃パターンのファイルのパス
constexpr const char* kCinderImpAttackPatternPath = "Asset/Data/ObjeData/EnemyAttackPattern/CinderImp.json";

//骸骨兵の攻撃パターンのファイルのパス
constexpr const char* kSkeletonWarriorAttackPatternPath = "Asset/Data/ObjeData/EnemyAttackPattern/SkeletonWarrior.json";

//プレスボットの攻撃パターンのファイルのパス
constexpr const char* kPressBotAttackPatternPath = "Asset/Data/ObjeData/EnemyAttackPattern/PressBot.json";

//溶岩の剛鬼の攻撃パターンのファイルのパス
constexpr const char* kMagmaBruteAttackPatternPath = "Asset/Data/ObjeData/EnemyAttackPattern/MagmaBrute.json";

//骨の巨躯の攻撃パターンのファイルのパス
constexpr const char* kBoneBehemothAttackPatternPath = "Asset/Data/ObjeData/EnemyAttackPattern/BoneBehemoth.json";

//巨人(ボス)の攻撃パターンのファイルのパス
constexpr const char* kGiantAttackPatternPath = "Asset/Data/ObjeData/EnemyAttackPattern/Giant.json";

//タイタン(ボス)の攻撃パターンのファイルのパス
constexpr const char* kTitanAttackPatternPath = "Asset/Data/ObjeData/EnemyAttackPattern/Titan.json";

//死霊の王(ボス)の攻撃パターンのファイルのパス
constexpr const char* kLichKingAttackPatternPath = "Asset/Data/ObjeData/EnemyAttackPattern/LichKing.json";

//火山の巨神(ボス)の攻撃パターンのファイルのパス
constexpr const char* kVolcanoColossusAttackPatternPath = "Asset/Data/ObjeData/EnemyAttackPattern/VolcanoColossus.json";


//---------- 共通の画像 ----------

//画面を暗くする黒い画像
constexpr const char* kFadeTexPath = "Asset/Textures/FadeDraw/FadeDraw.png";

//数字の「/」の画像
constexpr const char* kNumSlashTexPath = "Asset/Textures/Num/NumSlash.png";

//武器の軌跡の画像
constexpr const char* kWeaponTrailTexPath = "Asset/Textures/Weapon/Daerre/jet.png";

//階層の画像(HierarchyTex)
constexpr const char* kFloorHierarchyTexPath = "Asset/Textures/GameUI/Result/ResultDisplay_Score/HierarchyTex.png";

//---------- 準備画面・記録の文字の画像 ----------

//準備画面のメニューの文字の画像(Gold)
constexpr const char* kMenuGoldTextTexPath = "Asset/Textures/GameUI/Prepare/Menu/Text/Gold.png";

//準備画面のメニューの文字の画像(Weapon)
constexpr const char* kMenuWeaponTextTexPath = "Asset/Textures/GameUI/Prepare/Menu/Text/Weapon.png";

//準備画面のメニューの文字の画像(Potion)
constexpr const char* kMenuConsumableTextTexPath = "Asset/Textures/GameUI/Prepare/Menu/Text/Potion.png";

//準備画面のメニューの文字の画像(Sword)
constexpr const char* kMenuSwordTextTexPath = "Asset/Textures/GameUI/Prepare/Menu/Text/Sword.png";

//準備画面のメニューの文字の画像(Dagger)
constexpr const char* kMenuDaggerTextTexPath = "Asset/Textures/GameUI/Prepare/Menu/Text/Dagger.png";

//準備画面のメニューの文字の画像(Escape)
constexpr const char* kMenuEscapeTextTexPath = "Asset/Textures/GameUI/Prepare/Menu/Text/Escape.png";

//準備画面のメニューの文字の画像(Lost)
constexpr const char* kMenuLostTextTexPath = "Asset/Textures/GameUI/Prepare/Menu/Text/Lost.png";

//準備画面のメニューの文字の画像(Floor)
constexpr const char* kMenuFloorTextTexPath = "Asset/Textures/GameUI/Prepare/Menu/Text/Floor.png";

//準備画面のメニューの文字の画像(Count)
constexpr const char* kMenuCountTextTexPath = "Asset/Textures/GameUI/Prepare/Menu/Text/Count.png";

//---------- 持ち物・消費アイテムの画像 ----------

//アイテムの画像のフォルダ(後ろにファイル名を足して使う)
constexpr const char* kItemTexFolderPath = "Asset/Textures/GameUI/Item/";

//消費アイテムを選んでいる枠
constexpr const char* kConsumableSelectTexPath = "Asset/Textures/GameUI/Item/Potion/PotionSelect.png";

//持ち物の種類「消費アイテム」のアイコン
constexpr const char* kInventoryTypeConsumableTexPath = "Asset/Textures/GameUI/Item/PlayerInventory/inventoryType/Potion.png";

//スクロールバーの画像のフォルダ(後ろにファイル名を足して使う)
constexpr const char* kInventoryScrollFolderPath = "Asset/Textures/GameUI/Item/PlayerInventory/Scroll/";

//リザルトの持ち物の右の枠
constexpr const char* kResultBagBackTexPath = "Asset/Textures/GameUI/Result/ResultDisplay_PotionInventory/BagBackTex2.png";

//リザルトの持ち物の左の枠
constexpr const char* kResultBagBack2TexPath = "Asset/Textures/GameUI/Result/ResultDisplay_PotionInventory/back.png";

//---------- 武器強化の画像 ----------

//武器強化のアイコンのフォルダ(後ろに続きを足して使う)
constexpr const char* kStrengtheningIconFolderPath = "Asset/Textures/GameUI/Item/PlayerInventory/WeponStrengtheningIcon";

//ダガーのアイコン
constexpr const char* kDaggerStrengtheningIconTexPath = "Asset/Textures/GameUI/Item/PlayerInventory/WeponStrengtheningIcon/Dagger/WeponStrengtheningIcon8.png";

//ソードのアイコン
constexpr const char* kSwordStrengtheningIconTexPath = "Asset/Textures/GameUI/Item/PlayerInventory/WeponStrengtheningIcon/Sword/WeponStrengtheningIcon8.png";

//まだ強化できないマス
constexpr const char* kStrengtheningNotTexPath = "Asset/Textures/GameUI/Item/PlayerInventory/WeponStrengtheningIcon/Not.png";

//まだ強化できないマスのアイコン
constexpr const char* kStrengtheningNotIconTexPath = "Asset/Textures/GameUI/Item/PlayerInventory/WeponStrengtheningIcon/NotIcon.png";

//まだ強化できないマスの説明の下地
constexpr const char* kStrengtheningNotSelectExplanationTexPath = "Asset/Textures/GameUI/Item/PlayerInventory/WeponStrengtheningIcon/NotSelectExplanationBase.png";

//まだ強化できないマスの名前の下地
constexpr const char* kStrengtheningNotSelectNameTexPath = "Asset/Textures/GameUI/Item/PlayerInventory/WeponStrengtheningIcon/NotSelectNameBase.png";

//「LV」の文字
constexpr const char* kStrengtheningLVTexPath = "Asset/Textures/GameUI/Item/PlayerInventory/WeponStrengtheningIcon/LV.png";

//マスとマスをつなぐ線
constexpr const char* kStrengtheningLineTexPath = "Asset/Textures/GameUI/Item/PlayerInventory/WeponStrengtheningIcon/Line.png";

//---------- プレイヤーのステータスの画像 ----------

//ステータスの枠
constexpr const char* kPlayerStatusBackTexPath = "Asset/Textures/GameUI/Item/PlayerInventory/PlayerStatusInfo/back.png";

//ステータスの名前の画像(後ろに続きを足して使う)
constexpr const char* kPlayerStatusNameFolderPath = "Asset/Textures/GameUI/Item/PlayerInventory/PlayerStatusInfo/PlayerStatusName";

//ステータスのアイコンの画像(後ろに続きを足して使う)
constexpr const char* kPlayerStatusIconFolderPath = "Asset/Textures/GameUI/Item/PlayerInventory/PlayerStatusInfo/PlayerStatusIcon";

//「レベル」の文字
constexpr const char* kPlayerStatusLVLabelTexPath = "Asset/Textures/GameUI/Item/PlayerInventory/PlayerStatusInfo/PlayerStatusLVLabel.png";

//「EXP」の文字
constexpr const char* kPlayerStatusExpLabelTexPath = "Asset/Textures/GameUI/Item/PlayerInventory/PlayerStatusInfo/PlayerStatusExpLabel.png";

//経験値の数字の間の「/」(数字の画像と同じ 9×14)
constexpr const char* kPlayerStatusSlashTexPath = "Asset/Textures/GameUI/Item/PlayerInventory/PlayerStatusInfo/PlayerStatusSlash.png";

//レベルの枠(HUD のレベル枠と同じ画像)
constexpr const char* kLVFrameTexPath = "Asset/Textures/GameUI/HPBar/HPBarIconFrameTex.png";

//経験値ゲージの中身(白一色。色をかけて使う)
constexpr const char* kExpFillTexPath = "Asset/Textures/GameUI/HPBar/ExpFill.png";

//レベルアップしたときの「LEVEL UP!」の文字
constexpr const char* kLevelUpTexPath = "Asset/Textures/GameUI/HPBar/LevelUp.png";

//HUD のレベル枠(横長。左に「LV」、右に数字)
constexpr const char* kLVGaugeFrameTexPath = "Asset/Textures/GameUI/HPBar/LVGaugeFrame.png";

//HUD のレベル枠の中身(白一色。横長の枠の内側と同じ大きさ)
constexpr const char* kLVGaugeFillTexPath = "Asset/Textures/GameUI/HPBar/LVGaugeFill.png";

//HUD のレベル枠の「LV」の文字
constexpr const char* kLVGaugeTextTexPath = "Asset/Textures/GameUI/HPBar/LVGaugeText.png";

//数字の前の「+」(数字の画像と同じ 9×14)
constexpr const char* kPlusTexPath = "Asset/Textures/Num/Plus.png";

//---------- クイックスロットの編集ウィンドウの画像 ----------

//画面全体を暗くする黒(引き伸ばして使う)
constexpr const char* kQuickSlotDimTexPath = "Asset/Textures/GameUI/Item/PlayerInventory/QuickSlot/QuickSlotDim.png";

//ウィンドウの背景(上の帯と本体)
constexpr const char* kQuickSlotWindowBackTexPath = "Asset/Textures/GameUI/Item/PlayerInventory/QuickSlot/QuickSlotWindowBack.png";

//「クイックスロット」の文字
constexpr const char* kQuickSlotTitleTexPath = "Asset/Textures/GameUI/Item/PlayerInventory/QuickSlot/QuickSlotTitle.png";

//空のマス
constexpr const char* kQuickSlotCellTexPath = "Asset/Textures/GameUI/Item/PlayerInventory/QuickSlot/QuickSlotCell.png";

//マウスを乗せたマスに重ねる赤い枠と×
constexpr const char* kQuickSlotRemoveTexPath = "Asset/Textures/GameUI/Item/PlayerInventory/QuickSlot/QuickSlotRemove.png";

//閉じるボタン(通常)
constexpr const char* kQuickSlotCloseTexPath = "Asset/Textures/GameUI/Item/PlayerInventory/QuickSlot/QuickSlotClose.png";

//閉じるボタン(マウスを乗せたとき)
constexpr const char* kQuickSlotCloseHoverTexPath = "Asset/Textures/GameUI/Item/PlayerInventory/QuickSlot/QuickSlotClose_Hover.png";

//案内文「クリックで外す」
constexpr const char* kQuickSlotGuideRemoveTexPath = "Asset/Textures/GameUI/Item/PlayerInventory/QuickSlot/QuickSlotGuideRemove.png";

//案内文「右クリック：閉じる」
constexpr const char* kQuickSlotGuideCloseTexPath = "Asset/Textures/GameUI/Item/PlayerInventory/QuickSlot/QuickSlotGuideClose.png";

//ウィンドウを開くきっかけの「スロット編集」
constexpr const char* kQuickSlotEditTexPath = "Asset/Textures/GameUI/Item/PlayerInventory/QuickSlot/QuickSlotEditTex.png";

//「n / max」を囲むボタンの枠(押すと編集ウィンドウが開く)
constexpr const char* kQuickSlotCountFrameTexPath = "Asset/Textures/GameUI/Item/PlayerInventory/QuickSlot/QuickSlotCountFrame.png";

//「n / max」を囲むボタンの枠(マウスを乗せたとき)
constexpr const char* kQuickSlotCountFrameHoverTexPath = "Asset/Textures/GameUI/Item/PlayerInventory/QuickSlot/QuickSlotCountFrame_Hover.png";

//---------- 効果音 ----------

//ページをめくる音
constexpr const char* kPageTurnSEPath = "Asset/Sound/SE/UI/PageTurn.wav";

//武器強化に失敗した音
constexpr const char* kStrengthenFailSEPath = "Asset/Sound/SE/UI/Strengthen_Fail.wav";

//ワープする音
constexpr const char* kWarpSEPath = "Asset/Sound/SE/WarpGate/Warp.wav";

//ゴブリンの足音
constexpr const char* kGoblinWalkSEPath = "Asset/Sound/SE/Enemy/Goblin/Walk.wav";

//攻撃が当たった音のフォルダ(中に Flesh.wav / Stone.wav がある)
constexpr const char* kHitSEFolderPath = "Asset/Sound/SE/Hit/";

//---------- モデル ----------

//プレイヤーのモデル
constexpr const char* kPlayerModelPath = "Asset/Models/Character/Player/Rogue.gltf";

//マップのモデルのフォルダ(後ろにマップの種類のフォルダ名を足して使う)
constexpr const char* kMapModelFolderPath = "Asset/Models/Terrains/Map/";
