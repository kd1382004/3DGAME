#==============================================================
# 3DGAME 整理スクリプト
#   ・名前を変えた/使わなくなったソースの古いファイル
#   ・使っていないモデル・テクスチャ
#   ・バックアップ類(.blend1 / Backup フォルダ / Claude outputs など)
# をまとめて「ごみ箱」へ送ります(完全削除ではないので、ごみ箱から戻せます)。
#
# 使い方: このファイルを右クリック →「PowerShell で実行」
#   (または PowerShell で  powershell -ExecutionPolicy Bypass -File .\整理スクリプト.ps1 )
# 最初に一覧と合計サイズを出して、y を入力したときだけ実行します。
#==============================================================

$ErrorActionPreference = 'Stop'
$Root = $PSScriptRoot
Add-Type -AssemblyName Microsoft.VisualBasic

# ---- 古いソース(新しい名前・場所のファイルはもう置いてあります) ----
$SourceFiles = @(
    'BaseFramework 3D\Src\Application\GameObject\Button\ButtonManager.cpp'
    'BaseFramework 3D\Src\Application\GameObject\Button\ButtonManager.h'
    'BaseFramework 3D\Src\Application\GameObject\Camera\FPSCamera\FPSCamera.cpp'
    'BaseFramework 3D\Src\Application\GameObject\Camera\FPSCamera\FPSCamera.h'
    'BaseFramework 3D\Src\Application\GameObject\Character\Enemy\Boss\Giant\Attack\AttackJumpSlam\AttackJumpSlam.cpp'
    'BaseFramework 3D\Src\Application\GameObject\Character\Enemy\Boss\Giant\Attack\AttackJumpSlam\AttackJumpSlam.h'
    'BaseFramework 3D\Src\Application\GameObject\Character\Enemy\Boss\Giant\Attack\AttackLeftPunch\AttackLeftPunch.cpp'
    'BaseFramework 3D\Src\Application\GameObject\Character\Enemy\Boss\Giant\Attack\AttackLeftPunch\AttackLeftPunch.h'
    'BaseFramework 3D\Src\Application\GameObject\Character\Enemy\Goblin\Attack\AttackBase.cpp'
    'BaseFramework 3D\Src\Application\GameObject\Character\Enemy\Goblin\Attack\AttackBase.h'
    'BaseFramework 3D\Src\Application\GameObject\Character\Enemy\Goblin\Attack\Attack_Slamming\Attack_Slamming.cpp'
    'BaseFramework 3D\Src\Application\GameObject\Character\Enemy\Goblin\Attack\Attack_Slamming\Attack_Slamming.h'
    'BaseFramework 3D\Src\Application\GameObject\Character\Enemy\Goblin\Enemy_Goblin.cpp'
    'BaseFramework 3D\Src\Application\GameObject\Character\Enemy\Goblin\Enemy_Goblin.h'
    'BaseFramework 3D\Src\Application\GameObject\Character\Enemy\Golem\Attack\AttackBase.cpp'
    'BaseFramework 3D\Src\Application\GameObject\Character\Enemy\Golem\Attack\AttackBase.h'
    'BaseFramework 3D\Src\Application\GameObject\Character\Enemy\Golem\Attack\SmashAttack\SmashAttack.cpp'
    'BaseFramework 3D\Src\Application\GameObject\Character\Enemy\Golem\Attack\SmashAttack\SmashAttack.h'
    'BaseFramework 3D\Src\Application\GameObject\Character\Player\PlayerState\PlayerState.cpp'
    'BaseFramework 3D\Src\Application\GameObject\Character\Player\PlayerState\PlayerState.h'
    'BaseFramework 3D\Src\Application\GameObject\Character\Player\PlayreLV\PlayreLV.cpp'
    'BaseFramework 3D\Src\Application\GameObject\Character\Player\PlayreLV\PlayreLV.h'
    'BaseFramework 3D\Src\Application\GameObject\Particle\Particle.cpp'
    'BaseFramework 3D\Src\Application\GameObject\Particle\Particle.h'
    'BaseFramework 3D\Src\Application\GameObject\Potions\AttackBaseUPPotion\AttackBaseUPPotion.cpp'
    'BaseFramework 3D\Src\Application\GameObject\Potions\AttackBaseUPPotion\AttackBaseUPPotion.h'
    'BaseFramework 3D\Src\Application\GameObject\Potions\AttackBoostPotion\AttackBoostPotion.cpp'
    'BaseFramework 3D\Src\Application\GameObject\Potions\AttackBoostPotion\AttackBoostPotion.h'
    'BaseFramework 3D\Src\Application\GameObject\Potions\InstantHealPotion\InstantHealPotion.cpp'
    'BaseFramework 3D\Src\Application\GameObject\Potions\InstantHealPotion\InstantHealPotion.h'
    'BaseFramework 3D\Src\Application\GameObject\Potions\InstantStaminaHealPotion\InstantStaminaHealPotion.cpp'
    'BaseFramework 3D\Src\Application\GameObject\Potions\InstantStaminaHealPotion\InstantStaminaHealPotion.h'
    'BaseFramework 3D\Src\Application\GameObject\Potions\PotionTexInfo\PotionTexInfo.cpp'
    'BaseFramework 3D\Src\Application\GameObject\Potions\PotionTexInfo\PotionTexInfo.h'
    'BaseFramework 3D\Src\Application\GameObject\Potions\PotionUseController.cpp'
    'BaseFramework 3D\Src\Application\GameObject\Potions\PotionUseController.h'
    'BaseFramework 3D\Src\Application\GameObject\Potions\PotionsType.h'
    'BaseFramework 3D\Src\Application\GameObject\Potions\StaminaMaxUPPotion\StaminaMaxUPPotion.cpp'
    'BaseFramework 3D\Src\Application\GameObject\Potions\StaminaMaxUPPotion\StaminaMaxUPPotion.h'
    'BaseFramework 3D\Src\Application\GameObject\Potions\StaminaRegenBaseUPPotion\StaminaRegenBaseUPPotion.cpp'
    'BaseFramework 3D\Src\Application\GameObject\Potions\StaminaRegenBaseUPPotion\StaminaRegenBaseUPPotion.h'
    'BaseFramework 3D\Src\Application\GameObject\Potions\StaminaRegenBoostPotion\StaminaRegenBoostPotion.cpp'
    'BaseFramework 3D\Src\Application\GameObject\Potions\StaminaRegenBoostPotion\StaminaRegenBoostPotion.h'
    'BaseFramework 3D\Src\Application\GameObject\Terrains\Camp\CampLight\CampLight.cpp'
    'BaseFramework 3D\Src\Application\GameObject\Terrains\Map\FloorBase\WallBase.cpp'
    'BaseFramework 3D\Src\Application\GameObject\Terrains\Map\FloorBase\WallBase.h'
    'BaseFramework 3D\Src\Application\GameObject\Terrains\MapObj\TreasureChest\TreasureChestManager.cpp'
    'BaseFramework 3D\Src\Application\GameObject\Terrains\MapObj\TreasureChest\TreasureChestManager.h'
    'BaseFramework 3D\Src\Application\GameObject\Terrains\MapObj\TreasureChest\TreasureChestTableEditor\TreasureChestTableEditor.cpp'
    'BaseFramework 3D\Src\Application\GameObject\Terrains\MapObj\TreasureChest\TreasureChestTableEditor\TreasureChestTableEditor.h'
    'BaseFramework 3D\Src\Application\GameObject\TitelMove\TitelMove.cpp'
    'BaseFramework 3D\Src\Application\GameObject\TitelMove\TitelMove.h'
    'BaseFramework 3D\Src\Application\GameObject\UI\AttackGage\AttackGage.cpp'
    'BaseFramework 3D\Src\Application\GameObject\UI\AttackGage\AttackGage.h'
    'BaseFramework 3D\Src\Application\GameObject\UI\PlayerInventoryUI\PotionInventory\PotionInventoryUI.cpp'
    'BaseFramework 3D\Src\Application\GameObject\UI\PlayerInventoryUI\PotionInventory\PotionInventoryUI.h'
    'BaseFramework 3D\Src\Application\GameObject\UI\PlayerInventoryUI\WeponInventory\WeponInventoryUI.cpp'
    'BaseFramework 3D\Src\Application\GameObject\UI\PlayerInventoryUI\WeponInventory\WeponInventoryUI.h'
    'BaseFramework 3D\Src\Application\GameObject\UI\ResultUI\ResultDisplay\ResultDisplayBase.cpp'
    'BaseFramework 3D\Src\Application\GameObject\UI\ResultUI\ResultDisplay\ResultDisplay_PotionInventory\ResultDisplay_PotionInventory.cpp'
    'BaseFramework 3D\Src\Application\GameObject\UI\ResultUI\ResultDisplay\ResultDisplay_PotionInventory\ResultDisplay_PotionInventory.h'
    'BaseFramework 3D\Src\Application\GameObject\UI\ResultUI\ResultDisplay\ResultDisplay_WeponInventory\ResultDisplay_WeponInventory.cpp'
    'BaseFramework 3D\Src\Application\GameObject\UI\ResultUI\ResultDisplay\ResultDisplay_WeponInventory\ResultDisplay_WeponInventory.h'
    'BaseFramework 3D\Src\Application\GameObject\UI\SkillGage\SkillGage.cpp'
    'BaseFramework 3D\Src\Application\GameObject\UI\SkillGage\SkillGage.h'
    'BaseFramework 3D\Src\Application\GameObject\UI\StaminaGage\StaminaGage.cpp'
    'BaseFramework 3D\Src\Application\GameObject\UI\StaminaGage\StaminaGage.h'
    'BaseFramework 3D\Src\Application\GameObject\UI\UI2\UIBase2.cpp'
    'BaseFramework 3D\Src\Application\GameObject\UI\UI2\UIBase2.h'
    'BaseFramework 3D\Src\Application\GameObject\Weapon\WeaponStrengtheningEditor\WeaponStrengtheningEditor.cpp'
    'BaseFramework 3D\Src\Application\GameObject\Weapon\WeaponStrengtheningEditor\WeaponStrengtheningEditor.h'
    'BaseFramework 3D\Src\Application\Info\DebugInfo\DebugInfo.cpp'
    'BaseFramework 3D\Src\Application\Info\PauseUI\PauseUI.cpp'
    'BaseFramework 3D\Src\Application\Info\PauseUI\PauseUI.h'
)

# ---- コードからもデータからも使われていないモデル(.gltf/.bin と、そのモデルだけが使う画像) ----
$ModelFiles = @(
    'BaseFramework 3D\Asset\Models\Character\NPC\Merchant\Merchant.bin'
    'BaseFramework 3D\Asset\Models\Character\NPC\Merchant\Merchant.gltf'
    'BaseFramework 3D\Asset\Models\Character\NPC\Merchant\Merchant_Props_c.png'
    'BaseFramework 3D\Asset\Models\Character\NPC\Merchant\Merchant_Props_mr.png'
    'BaseFramework 3D\Asset\Models\Character\NPC\Merchant\Merchant_Props_n.png'
    'BaseFramework 3D\Asset\Models\Character\NPC\Merchant\Merchant_Texture.png'
    'BaseFramework 3D\Asset\Models\Character\NPC\Merchant\NormalMap.png'
    'BaseFramework 3D\Asset\Models\Terrains\Map\Crystal\Wall\Base.bin'
    'BaseFramework 3D\Asset\Models\Terrains\Map\Crystal\Wall\Base.gltf'
    'BaseFramework 3D\Asset\Models\Terrains\Map\Crystal\Wall\Crystal_wall_c.png'
    'BaseFramework 3D\Asset\Models\Terrains\Map\Crystal\Wall\Crystal_wall_e.png'
    'BaseFramework 3D\Asset\Models\Terrains\Map\Crystal\Wall\Crystal_wall_mr.png'
    'BaseFramework 3D\Asset\Models\Terrains\Map\Crystal\Wall\Crystal_wall_n.png'
    'BaseFramework 3D\Asset\Models\Terrains\Map\Dungeon\Base.bin'
    'BaseFramework 3D\Asset\Models\Terrains\Map\Dungeon\Base.gltf'
    'BaseFramework 3D\Asset\Models\Terrains\Map\Dungeon\Stairs\Image.png'
    'BaseFramework 3D\Asset\Models\Terrains\Map\Dungeon\stone_c.png'
    'BaseFramework 3D\Asset\Models\Terrains\Map\Factory\Stairs\Image.png'
    'BaseFramework 3D\Asset\Models\Terrains\Map\Magma\Wall\Base.bin'
    'BaseFramework 3D\Asset\Models\Terrains\Map\Magma\Wall\Base.gltf'
    'BaseFramework 3D\Asset\Models\Terrains\Map\Magma\Wall\Magma_wall_c.png'
    'BaseFramework 3D\Asset\Models\Terrains\Map\Magma\Wall\Magma_wall_e.png'
    'BaseFramework 3D\Asset\Models\Terrains\Map\Magma\Wall\Magma_wall_mr.png'
    'BaseFramework 3D\Asset\Models\Terrains\Map\Magma\Wall\Magma_wall_n.png'
    'BaseFramework 3D\Asset\Models\WarpGate\Fine\Stone.jpg'
    'BaseFramework 3D\Asset\Models\WarpGate\Fine\WarpGateblend_backup.bin'
    'BaseFramework 3D\Asset\Models\WarpGate\Fine\WarpGateblend_backup.gltf'
    'BaseFramework 3D\Asset\Models\WarpGate\Next\Stone.jpg'
    'BaseFramework 3D\Asset\Models\WarpGate\Next\WarpGateblend_backup.bin'
    'BaseFramework 3D\Asset\Models\WarpGate\Next\WarpGateblend_backup.gltf'
)

# ---- コードからもデータからも使われていないテクスチャ ----
$TextureFiles = @(
    'BaseFramework 3D\Asset\Textures\Button\PrepareButton\RetryButton.png'
    'BaseFramework 3D\Asset\Textures\Camp\Bark.png'
    'BaseFramework 3D\Asset\Textures\Camp\Bark_Normal.png'
    'BaseFramework 3D\Asset\Textures\Camp\BookPage.png'
    'BaseFramework 3D\Asset\Textures\Camp\BookPage_Normal.png'
    'BaseFramework 3D\Asset\Textures\Camp\Burlap.png'
    'BaseFramework 3D\Asset\Textures\Camp\Burlap_Normal.png'
    'BaseFramework 3D\Asset\Textures\Camp\Canvas.png'
    'BaseFramework 3D\Asset\Textures\Camp\Canvas_Normal.png'
    'BaseFramework 3D\Asset\Textures\Camp\Charcoal.png'
    'BaseFramework 3D\Asset\Textures\Camp\Charcoal_Normal.png'
    'BaseFramework 3D\Asset\Textures\Camp\CliffRock.png'
    'BaseFramework 3D\Asset\Textures\Camp\CliffRock_Normal.png'
    'BaseFramework 3D\Asset\Textures\Camp\Dirt.png'
    'BaseFramework 3D\Asset\Textures\Camp\Dirt_Normal.png'
    'BaseFramework 3D\Asset\Textures\Camp\GateStone.png'
    'BaseFramework 3D\Asset\Textures\Camp\GateStone_Normal.png'
    'BaseFramework 3D\Asset\Textures\Camp\Iron.png'
    'BaseFramework 3D\Asset\Textures\Camp\Iron_Normal.png'
    'BaseFramework 3D\Asset\Textures\Camp\Leather.png'
    'BaseFramework 3D\Asset\Textures\Camp\Leather_Normal.png'
    'BaseFramework 3D\Asset\Textures\Camp\LogEnd.png'
    'BaseFramework 3D\Asset\Textures\Camp\LogEnd_Normal.png'
    'BaseFramework 3D\Asset\Textures\Camp\Parchment.png'
    'BaseFramework 3D\Asset\Textures\Camp\Parchment_Normal.png'
    'BaseFramework 3D\Asset\Textures\Camp\PineNeedle.png'
    'BaseFramework 3D\Asset\Textures\Camp\PineNeedle_Normal.png'
    'BaseFramework 3D\Asset\Textures\Camp\Rock.png'
    'BaseFramework 3D\Asset\Textures\Camp\Rock_Normal.png'
    'BaseFramework 3D\Asset\Textures\Camp\StripeCloth.png'
    'BaseFramework 3D\Asset\Textures\Camp\StripeCloth_Normal.png'
    'BaseFramework 3D\Asset\Textures\Camp\WoodPlank.png'
    'BaseFramework 3D\Asset\Textures\Camp\WoodPlank_Normal.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Item\PlayerInventory\1SelectExplanationBase.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Item\PlayerInventory\1SelectNameBase.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Item\PlayerInventory\IconBase.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Item\PlayerInventory\SelectNameBase - コピー.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Item\PlayerInventory\WeponStrengtheningIcon\select.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Item\Potion\AttackBaseUPPotion\Explanation.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Item\Potion\AttackBaseUPPotion\Icon.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Item\Potion\AttackBaseUPPotion\SelectExplanationBase.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Item\Potion\AttackBaseUPPotion\SelectNameBase.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Item\Potion\AttackBoostPotion\Explanation.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Item\Potion\InstantHealPotion\Explanation.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Item\Potion\InstantStaminaHealPotion\Explanation.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Item\Potion\StaminaMaxUPPotion\Explanation.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Item\Potion\StaminaRegenBaseUPPotion\Explanation.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Item\Potion\StaminaRegenBaseUPPotion\Icon.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Item\Potion\StaminaRegenBaseUPPotion\SelectExplanationBase.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Item\Potion\StaminaRegenBaseUPPotion\SelectNameBase.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Item\Potion\StaminaRegenBoostPotion\Explanation.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Item\WeaponsStrengthening\Dagger\WeaponsStrengthening_Characteristic\Explanation.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Item\WeaponsStrengthening\Dagger\WeaponsStrengthening_Characteristic1\Explanation.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Item\WeaponsStrengthening\Dagger\WeaponsStrengthening_Characteristic2\Explanation.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Item\WeaponsStrengthening\Dagger\WeaponsStrengthening_Characteristic3\Explanation.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Item\WeaponsStrengthening\Sword\WeaponsStrengthening_Characteristic\Explanation.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Item\WeaponsStrengthening\Sword\WeaponsStrengthening_Characteristic1\Explanation.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Item\WeaponsStrengthening\Sword\WeaponsStrengthening_Characteristic2\Explanation.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Item\WeaponsStrengthening\Sword\WeaponsStrengthening_Characteristic3\Explanation.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Item\WeaponsStrengthening\WeaponStrengthening_Attack\Explanation.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Item\WeaponsStrengthening\WeaponStrengthening_ChargeTime\Explanation.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Item\WeaponsStrengthening\WeaponStrengthening_Stamina\Explanation.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Item\WeaponsStrengthening\WeaponsStrengthening_DefenseIgnore\Explanation.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Map\Frame\MapFrame_Back.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Map\Frame\MapFrame_Corner.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Map\Frame\MapFrame_EdgeH.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Map\Frame\MapFrame_EdgeV.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Map\Frame\MapFrame_Line.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Prepare\Menu\Text\Accessory.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Prepare\Menu\Text\Light.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Prepare\Shop\Button\StrengthenButton.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Prepare\Shop\Button\StrengthenButton_Disable.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Prepare\Shop\Button\StrengthenButton_Hover.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Prepare\Shop\Tab\TabPotion.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Prepare\Shop\Tab\TabPotion_Select.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Prepare\Shop\Tab\TabStrengthen.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Prepare\Shop\Tab\TabStrengthen_Select.png'
    'BaseFramework 3D\Asset\Textures\GameUI\Prepare\Shop\Text\CostLabel.png'
)

# ---- Blender の自動バックアップ(.blend1) ----
$Blend1Files = @(
    'BaseFramework 3D\Asset\Blender\Dagger\Rogue_Dagger.blend1'
    'BaseFramework 3D\Asset\Blender\DropCoin\Coin.blend1'
    'BaseFramework 3D\Asset\Blender\Enemy\Boss\Giant\Giantblend.blend1'
    'BaseFramework 3D\Asset\Blender\Enemy\Goblin\goblin-FINAL.blend1'
    'BaseFramework 3D\Asset\Blender\Enemy\Golem\golem_clean.blend1'
    'BaseFramework 3D\Asset\Blender\Map\Base\Base.blend1'
    'BaseFramework 3D\Asset\Blender\Map\Box\Base.blend1'
    'BaseFramework 3D\Asset\Blender\Map\Castle\Floor\Base.blend1'
    'BaseFramework 3D\Asset\Blender\Map\Castle\Stairs - コピー\Slope.blend1'
    'BaseFramework 3D\Asset\Blender\Map\Castle\Stairs\Stairs.blend1'
    'BaseFramework 3D\Asset\Blender\Map\Castle\Wall - コピー\Base.blend1'
    'BaseFramework 3D\Asset\Blender\Map\Stairs - コピー\Slope.blend1'
    'BaseFramework 3D\Asset\Blender\Map\Stairs\Stairs.blend1'
    'BaseFramework 3D\Asset\Blender\Map\Wall\Base.blend1'
    'BaseFramework 3D\Asset\Blender\Player\Rogue.blend1'
    'BaseFramework 3D\Asset\Blender\Torch\Torch.blend1'
    'BaseFramework 3D\Asset\Blender\TreasureChest\TreasureBox.blend1'
    'BaseFramework 3D\Asset\Blender\TreasureChest\TreasureDropItem\TreasureDropItem.blend1'
    'BaseFramework 3D\Asset\Blender\Weapon\Dagger\Rogue_Dagger.blend1'
    'BaseFramework 3D\Asset\Blender\Weapon\Sword\Warrior_Sword.blend1'
    'BaseFramework 3D\Asset\Blender\warpGate\WarpGateblend.blend1'
)

# ---- バックアップ・作業用のフォルダ ----
$Folders = @(
    'BaseFramework 3D\Asset\Blender\Backup'
    'BaseFramework 3D\Claude outputs'
    'BaseFramework 3D\Tools\backup_code'
    'BaseFramework 3D\Tools\backup_model'
    'BaseFramework 3D\Tools\backup_ui'
    'BaseFramework 3D\Asset\Data\Effect\AttackBoost\backup_original'
    'BaseFramework 3D\Asset\Data\Effect\ChargeAttack\backup_original'
)

# ---- その他のバックアップファイル ----
$MiscFiles = @(
    'BaseFramework 3D\Asset\Data\ObjeData\Item\TreasureChestTable\slot_backup.json'
    'BaseFramework 3D\Asset\Data\Effect\Stairs\Stairs_backup.efkefc'
)

# ---- Models の中にあった Blender の元データ → Asset\Blender へ移動(消さない) ----
$MoveFiles = @(
    @('BaseFramework 3D\Asset\Models\Terrains\Map\Factory\Floor\Base.blend', 'BaseFramework 3D\Asset\Blender\Map\Factory\Floor\Base.blend'),
    @('BaseFramework 3D\Asset\Models\Terrains\Map\Factory\Slope\Slope.blend', 'BaseFramework 3D\Asset\Blender\Map\Factory\Slope\Slope.blend'),
    @('BaseFramework 3D\Asset\Models\Terrains\Map\Factory\Stairs\Stairs.blend', 'BaseFramework 3D\Asset\Blender\Map\Factory\Stairs\Stairs.blend'),
    @('BaseFramework 3D\Asset\Models\Terrains\Map\Factory\Wall\Base.blend', 'BaseFramework 3D\Asset\Blender\Map\Factory\Wall\Base.blend')
)

#--------------------------------------------------------------
function Get-Size([string]$rel) {
    $p = Join-Path $Root $rel
    if (Test-Path -LiteralPath $p -PathType Leaf) { return (Get-Item -LiteralPath $p).Length }
    if (Test-Path -LiteralPath $p -PathType Container) {
        $s = (Get-ChildItem -LiteralPath $p -Recurse -File -Force | Measure-Object Length -Sum).Sum
        if ($s) { return $s } else { return 0 }
    }
    return -1
}

function Measure-Group([string[]]$list) {
    $exist = 0; $size = 0
    foreach ($r in $list) { $s = Get-Size $r; if ($s -ge 0) { $exist++; $size += $s } }
    return @{ Count = $exist; Size = $size }
}

$groups = [ordered]@{
    '古いソース'                 = $SourceFiles
    '使っていないモデル'         = $ModelFiles
    '使っていないテクスチャ'     = $TextureFiles
    'Blender の .blend1'         = $Blend1Files
    'バックアップ・作業フォルダ' = $Folders
    'その他のバックアップ'       = $MiscFiles
}

Write-Host ''
Write-Host 'ごみ箱へ送るもの' -ForegroundColor Cyan
$total = 0
foreach ($k in $groups.Keys) {
    $g = Measure-Group $groups[$k]
    Write-Host ('  {0,-26} {1,4} 件  {2,8:N1} MB' -f $k, $g.Count, ($g.Size / 1MB))
    $total += $g.Size
}
Write-Host ('合計 {0:N1} MB' -f ($total / 1MB))
Write-Host ''
Write-Host ('移動するもの: Models の中の .blend {0} 件 → Asset\Blender\Map\Factory' -f $MoveFiles.Count)
Write-Host ''
Write-Host '一覧を見たいときは n を押して、このファイルをメモ帳で開いてください。'
$ans = Read-Host '実行しますか？ (y/n)'
if ($ans -ne 'y') { Write-Host 'やめました。何も変更していません。'; exit }

$log = Join-Path $Root ('整理ログ_' + (Get-Date -Format 'yyyyMMdd_HHmmss') + '.txt')
function Write-Log([string]$s) { Add-Content -LiteralPath $log -Value $s -Encoding UTF8 }

# ---- 移動 ----
foreach ($m in $MoveFiles) {
    $src = Join-Path $Root $m[0]; $dst = Join-Path $Root $m[1]
    if (Test-Path -LiteralPath $src) {
        if (Test-Path -LiteralPath $dst) { Write-Log "移動しない(移動先にもう有る): $($m[1])"; continue }
        New-Item -ItemType Directory -Force -Path (Split-Path $dst -Parent) | Out-Null
        Move-Item -LiteralPath $src -Destination $dst
        Write-Log "移動: $($m[0]) -> $($m[1])"
    }
}

# ---- ごみ箱へ ----
$done = 0; $skip = 0
foreach ($k in $groups.Keys) {
    foreach ($r in $groups[$k]) {
        $p = Join-Path $Root $r
        try {
            if (Test-Path -LiteralPath $p -PathType Leaf) {
                [Microsoft.VisualBasic.FileIO.FileSystem]::DeleteFile($p, 'OnlyErrorDialogs', 'SendToRecycleBin')
                Write-Log "ごみ箱: $r"; $done++
            } elseif (Test-Path -LiteralPath $p -PathType Container) {
                [Microsoft.VisualBasic.FileIO.FileSystem]::DeleteDirectory($p, 'OnlyErrorDialogs', 'SendToRecycleBin')
                Write-Log "ごみ箱(フォルダ): $r"; $done++
            } else { $skip++ }
        } catch { Write-Log "失敗: $r  ($($_.Exception.Message))" }
    }
}

# ---- 空になったフォルダを消す ----
$emptyRoots = @('BaseFramework 3D\Src\Application', 'BaseFramework 3D\Asset\Models', 'BaseFramework 3D\Asset\Textures', 'BaseFramework 3D\Asset\Blender')
foreach ($er in $emptyRoots) {
    $base = Join-Path $Root $er
    if (-not (Test-Path -LiteralPath $base)) { continue }
    do {
        $removed = 0
        Get-ChildItem -LiteralPath $base -Recurse -Directory -Force | Sort-Object { $_.FullName.Length } -Descending | ForEach-Object {
            if (-not (Get-ChildItem -LiteralPath $_.FullName -Force)) {
                Remove-Item -LiteralPath $_.FullName -Force
                Write-Log "空フォルダを削除: $($_.FullName.Substring($Root.Length + 1))"; $removed++
            }
        }
    } while ($removed -gt 0)
}

Write-Host ''
Write-Host ("完了: {0} 件をごみ箱へ送りました(見つからなかったもの {1} 件)。" -f $done, $skip) -ForegroundColor Green
Write-Host "ログ: $log"
Write-Host 'Visual Studio で BaseFramework.sln を開き直して、ビルドできるか確認してください。'
Read-Host 'Enter で閉じます'
