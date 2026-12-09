//---- 自分のヘッダー ----
#include "GameScene.h"																								//ゲームシーン

//---- カメラ ----
#include"../../GameObject/Camera/TPSCamera/TPSCamera.h"																//三人称カメラ

//---- プレイヤー ----
#include"../../GameObject/Character/Player/PlayerBase.h"															//プレイヤー
#include"../../GameObject/Character/Player/PlayerBuffManager/PlayerBuffManager.h"									//プレイヤーのバフ管理
#include"../../GameObject/Character/Player/PlayerInventory/PlayerInventory.h"										//プレイヤーの所持品

//---- 敵 ----
#include"../../GameObject/Character/Enemy/EnemyManager.h"															//敵の管理
#include"../../GameObject/Character/Enemy/EnemyBase.h"																//敵の基底クラス

//---- 武器 ----
#include"../../GameObject/Weapon/Dagger/Dagger.h"																	//短剣
#include"../../GameObject/Weapon/Sword/Sword.h"																		//剣
#include"../../Editor/WeaponStrengtheningEditor/WeaponStrengtheningEditor.h"								//武器強化データ編集エディター
#include"../../GameObject/Weapon/ComboStep/ComboStepEditor.h"														//コンボ編集エディター

//---- アクセサリー ----
#include"../../GameObject/Accessory/AccessoryManager.h"																//アクセサリーの管理

//---- 消費アイテム ----
#include"../../GameObject/Consumable/ConsumableType.h"																//消費アイテムの種類
#include"../../GameObject/Consumable/ConsumableUseController.h"															//消費アイテムの使用処理

//---- マップ ----
#include"../../GameObject/Terrains/Map/MapBase.h"																	//マップ部品の基底クラス
#include"../../GameObject/Terrains/Map/MapManager.h"																//マップの管理・経路探索

//---- マップオブジェクト ----
#include"../../GameObject/Terrains/MapObj/MapObjBase.h"																//マップオブジェクトの基底クラス
#include"../../GameObject/Terrains/MapObj/MapObjManager.h"															//マップオブジェクトの管理
#include"../../Editor/TreasureChestTableEditor/TreasureChestTableEditor.h"		//宝箱のドロップテーブル編集エディター

//---- ワープゲート ----
#include"../../GameObject/WarpGate/WarpGateManager.h"																//ワープゲートの管理

//---- エフェクト ----
#include"../../GameObject/Effect/EffectManager.h"																	//エフェクトの管理

//---- UI ----
#include"../../GameObject/UI/UIManager.h"																			//UIの管理
#include"../../GameObject/UI/BuffUI/BuffUI.h"																		//バフの表示
#include"../../GameObject/UI/HitDamage/HitDamage.h"																	//ダメージ数字の表示
#include"../../GameObject/UI/KeyGuideUI/KeyGuideUI.h"																			//キー表示付きUIの基底クラス
#include"../../GameObject/UI/ItemBar/ItemBar.h"																		//アイテムバー
#include"../../GameObject/UI/LockOnUI/LockOnUI.h"																		//ロックオンの照準
#include"../../GameObject/UI/FloorTitleUI/FloorTitleUI.h"		//階層タイトルのUI
#include"../../GameObject/UI/FloorNumUI/FloorNumUI.h"		//階層数のUI

//---- エディター ----
#include"../../Editor/CharaStatusEditor/CharaStatusEditor.h"														//キャラステータス編集エディター
#include"../../Editor/EnemyAttackPatternEditor/EnemyAttackPatternEditor.h"											//敵の攻撃パターン編集エディター

//---- 便利機能 ----
#include"../../Info/MouseInfo/MouseInfo.h"																			//マウス入力
#include"../../Info/FadeDraw/FadeDraw.h"																			//画面フェードの描画
#include"../../main.h"		//アプリケーション本体(FPSの上限)
#include"../../Info/FrameProfiler/FrameProfiler.h"		//処理時間の計測(チャンク比較用)
#include"../../../Application/Info/DebugInfo/DebugInfo.h"															//デバッグ用の状態
#include"../../Info/SE/SEPlayer.h"																			//効果音
#include"../../Info/AssetPath/AssetPath.h"		//Assetのファイルのパス
#include"../../Info/Constant/Constant.h"		//2つ以上のファイルで使う定数

namespace
{
	//デバッグで倒すときのダメージの倍率(最大HPに対して)
	constexpr float kKillDamageRate = 10.0f;
	//計測する秒数の最大
	constexpr float kProfileSecMax = 30.0f;
}

//=============================================
// ImGui(デバッグ用の画面)
//=============================================

//ImGuiの表示
void GameScene::ImGUI()
{
	//デバッグ
	DebugImGUI();

	//チャンク比較(FPS・処理時間の計測)
	ChunkProfileImGUI();

	//ImGUI
	if (ImGui::TreeNode(U8("階数")))
	{
		if (ImGui::Button(U8("次の階")))
		{
			RequestNextFloor();
		}

		if (ImGui::Button(U8("マップの種類を強制変更変更")))
		{
			// 次のエリア開始階へ移動
			int area = (m_displayFloor - 1) / m_bossInterval;
			area++;
			m_displayFloor = m_bossInterval * area;
			RequestNextFloor();
		}

		ImGui::TreePop();
	}

	// ImGui の更新処理の中で毎フレーム呼ぶ
	if (ImGui::TreeNode(U8("エディター")))
	{
		for (EditorEntry& editor : m_editors)
		{
			ImGui::Checkbox(editor.m_name, &editor.m_open);
		}
		ImGui::TreePop();
	}

	//開いているエディターだけ描画（×で閉じると open が false になる）
	for (EditorEntry& editor : m_editors)
	{
		if (editor.m_open && editor.m_draw)
		{
			ImGui::SetNextWindowBgAlpha(1.0f);
			editor.m_draw(&editor.m_open);
		}
	}

	//敵の攻撃パターンを保存したら、敵がすぐ読み直す
	if (m_spEnemyAttackPatternEditor && m_spEnemyAttackPatternEditor->PopSaved())
	{
		ReloadEnemyAttackPatterns();
	}
}
//デバッグ用のImGui(プレイヤー・階層・敵などを直接いじる)
void GameScene::DebugImGUI()
{
	if (!ImGui::TreeNode(U8("デバック"))) { return; }

	//生きているか(倒れたあとは回復などを効かせない)
	const bool playerAlive = m_spPlayer && !m_spPlayer->GetIsDead();

	//階やシーンを動かしていいか(階の切り替え中・倒れたあとは動かさない)
	const bool canMove = playerAlive && !IsFloorChanging() && !m_playerDefeatFlg;

	//---- プレイヤー ----

	if (ImGui::Button(U8("Player死亡")) && playerAlive)
	{
		m_spPlayer->DebugKill();
	}

	if (ImGui::Button(U8("全アイテム1個入手")) && m_spPlayer)
	{
		std::shared_ptr<PlayerInventory> spInventory = m_spPlayer->GetPlayerInventory();
		if (spInventory)
		{
			//消費アイテム
			for (int id = 0; id < ConsumableTypeMax; id++)
			{
				spInventory->AddConsumableInventory(id);
			}

			//武器強化素材(一覧はID順に並んでいるので、番号 = 並び順)
			const int materialNum = static_cast<int>(spInventory->GetWeaponsStrengtheningInventoryList().size());
			for (int id = 0; id < materialNum; id++)
			{
				spInventory->AddWeaponsStrengtheningInventory(id);
			}
		}
	}

	if (ImGui::Button(U8("脱出(生存)")) && canMove)
	{
		//脱出ゲートに乗ったときと同じ(生きているので持ち物はセーブされる)
		ChangeResultScene();
	}

	if (ImGui::Checkbox(U8("無敵"), &m_debugGodModeFlg) && m_spPlayer)
	{
		m_spPlayer->SetGodModeFlg(m_debugGodModeFlg);
	}

	if (ImGui::Button(U8("HP・スタミナ全回復")) && playerAlive)
	{
		m_spPlayer->HPHeal(m_spPlayer->GetMaxHP());
		m_spPlayer->StaminaHeal(m_spPlayer->GetStaminaMax());
	}

	if (ImGui::Button(U8("お金+10000G")) && m_spPlayer && m_spPlayer->GetPlayerInventory())
	{
		m_spPlayer->GetPlayerInventory()->AddMoney(10000);
	}

	//---- 階層・マップ ----

	static int targetFloor = 10;
	ImGui::InputInt(U8("階層"), &targetFloor);
	targetFloor = std::max(1, targetFloor);
	if (ImGui::Button(U8("指定階層へ移動")) && canMove)
	{
		//GenerateMap の中で m_displayFloor が1増えるので、1つ手前にしておく
		m_displayFloor = targetFloor - 1;
		RequestNextFloor();
	}

	if (ImGui::Button(U8("マップ再生成")) && canMove)
	{
		//同じ階をもう一度作る(GenerateMap の中で1増えるので1つ戻しておく)
		m_displayFloor = std::max(0, m_displayFloor - 1);
		RequestNextFloor();
	}

	if (ImGui::Checkbox(U8("ミニマップ全開放"), &m_debugMinimapRevealAllFlg) && m_debugMinimapRevealAllFlg && m_spUIManager)
	{
		//今の階をすぐ全部見せる(次の階からは GenerateMap で見せる)
		m_spUIManager->SetMinimapRevealAll(true);
	}

	//---- 敵 ----

	if (ImGui::Button(U8("敵を全滅")) && m_spEnemyManager)
	{
		//倒したときに一覧が変わってもいいように、コピーしてから回す
		const std::list<std::shared_ptr<EnemyBase>> enemyList = m_spEnemyManager->GetEnemyList();
		for (const std::shared_ptr<EnemyBase>& spEnemy : enemyList)
		{
			if (!spEnemy || spEnemy->GetIsDead()) { continue; }

			//防御無視(1.0)で最大HPより大きいダメージを与える
			//(普通に倒したときと同じ処理を通すので、撃破数・経験値・ボスのゲートもそのまま動く)
			const float damage = static_cast<float>(spEnemy->GetMaxHP()) * kKillDamageRate + 1.0f;
			spEnemy->OnAttackHit(damage, 0.0f, Math::Vector3::Zero, 0.0f, false, 1.0f);
		}
	}

	//---- 表示 ----

	//当たり判定(m_pDebugWire)の表示。「デバッグ表示」のチェックと同じフラグ
	ImGui::Checkbox(U8("当たり判定表示"), DebugInfo::Instance().WorkDrawDebugWireFlg());

	ImGui::TreePop();
}
//チャンクで絞る／全部更新するを切り替えて、FPS・処理時間を比べるImGui
//※ImGuiを開いている間はゲームが止まるので、計測はImGuiを閉じてから行う
void GameScene::ChunkProfileImGUI()
{
	if (!ImGui::TreeNode(U8("チャンク比較(計測)"))) { return; }

	FrameProfiler& profiler = FrameProfiler::Instance();

	//---- 切り替え ----

	bool useChunk = m_spMapManager ? m_spMapManager->GetUseChunkLimit() : true;
	if (ImGui::Checkbox(U8("チャンクで更新範囲を絞る"), &useChunk) && m_spMapManager)
	{
		m_spMapManager->SetUseChunkLimit(useChunk);
		profiler.CancelMeasure();
	}
	ImGui::TextDisabled(U8("OFFにすると、マップ全体を毎フレーム更新・描画・当たり判定する"));

	if (ImGui::Checkbox(U8("FPSの上限を外す(計測用)"), &m_profileUnlockFpsFlg))
	{
		if (m_profileUnlockFpsFlg)
		{
			m_profileDefaultMaxFps = Application::Instance().GetMaxFPS();
			Application::Instance().SetMaxFPS(1000);
		}
		else
		{
			Application::Instance().SetMaxFPS(m_profileDefaultMaxFps);
		}
	}

	//---- いま処理している数 ----

	ImGui::Separator();
	if (m_spMapManager)
	{
		ImGui::Text(U8("更新中のマップ部品 : %d / %d"), m_spMapManager->GetUpdateChunkCount(), m_spMapManager->GetMapObjCount());
		ImGui::Text(U8("描画中のマップ部品 : %d"), m_spMapManager->GetDrawChunkCount());
	}
	if (m_spEnemyManager)
	{
		ImGui::Text(U8("更新中の敵 : %d / %d"),
			static_cast<int>(m_spEnemyManager->GetEnemyUpdateList().size()),
			static_cast<int>(m_spEnemyManager->GetEnemyList().size()));
	}
	ImGui::TextDisabled(U8("※切り替えた直後は、ImGuiを閉じて1フレーム動くと数が変わる"));

	//---- 計測 ----

	ImGui::Separator();
	ImGui::SliderFloat(U8("計測する秒数"), &m_profileSec, 1.0f, kProfileSecMax, "%.0f");

	if (profiler.IsMeasuring())
	{
		ImGui::Text(U8("計測中… 残り %.1f 秒"), profiler.GetRemainSec());
		if (ImGui::Button(U8("計測をやめる"))) { profiler.CancelMeasure(); }
	}
	else if (ImGui::Button(U8("計測開始(ImGuiを閉じて計測する)")))
	{
		//0:チャンクあり 1:チャンクなし の枠に結果を入れる
		profiler.StartMeasure(useChunk ? 0 : 1, m_profileSec);

		//ゲームを動かすためにImGuiを閉じる(終わったらEnterでもう一度開いて結果を見る)
		DebugInfo::Instance().SetSceneManagerImGUIFlg(false);
		MouseInfo::Instance().SetMouseFreeFlg(false);
	}
	ImGui::TextDisabled(U8("計測中はタイトルバーに残り秒数が出る。同じ場所に立って計ると比べやすい"));

	//---- 結果 ----

	ImGui::Separator();
	const FrameProfiler::Result& on = profiler.GetResult(0);
	const FrameProfiler::Result& off = profiler.GetResult(1);

	//結果1つ分の値を文字にする(まだ計っていなければ「-」)
	auto cell = [](const FrameProfiler::Result& _r, float _value, const char* _fmt)
		{
			if (!_r.m_valid) { ImGui::Text("-"); }
			else { ImGui::Text(_fmt, _value); }
			ImGui::NextColumn();
		};

	//1行分を出す
	auto row = [&](const char* _label, float _on, float _off, const char* _fmt)
		{
			ImGui::Text("%s", _label);
			ImGui::NextColumn();
			cell(on, _on, _fmt);
			cell(off, _off, _fmt);
		};

	ImGui::Columns(3, "chunkProfileTable", true);
	ImGui::Text(U8("項目")); ImGui::NextColumn();
	ImGui::Text(U8("チャンクあり")); ImGui::NextColumn();
	ImGui::Text(U8("チャンクなし")); ImGui::NextColumn();
	ImGui::Separator();
	row(U8("平均FPS"), on.m_avgFps, off.m_avgFps, "%.1f");
	row(U8("更新(ms)"), on.m_avgUpdateMs, off.m_avgUpdateMs, "%.3f");
	row(U8("描画(ms)"), on.m_avgDrawMs, off.m_avgDrawMs, "%.3f");
	row(U8("更新+描画(ms)"), on.m_avgTotalMs, off.m_avgTotalMs, "%.3f");
	row(U8("最大 更新+描画(ms)"), on.m_maxTotalMs, off.m_maxTotalMs, "%.3f");
	row(U8("更新中のマップ部品"), static_cast<float>(on.m_updateMapNum), static_cast<float>(off.m_updateMapNum), "%.0f");
	row(U8("描画中のマップ部品"), static_cast<float>(on.m_drawMapNum), static_cast<float>(off.m_drawMapNum), "%.0f");
	row(U8("更新中の敵"), static_cast<float>(on.m_updateEnemyNum), static_cast<float>(off.m_updateEnemyNum), "%.0f");
	row(U8("計測フレーム数"), static_cast<float>(on.m_frames), static_cast<float>(off.m_frames), "%.0f");
	ImGui::Columns(1);

	//両方そろったら、どれだけ軽くなったかを出す
	if (on.m_valid && off.m_valid && off.m_avgTotalMs > 0.0f)
	{
		ImGui::Separator();
		ImGui::Text(U8("更新+描画の時間 : チャンクありは なしの %.0f%%"), on.m_avgTotalMs / off.m_avgTotalMs * kPercentRate);
		if (off.m_avgUpdateMs > 0.0f)
		{
			ImGui::Text(U8("更新の時間 : チャンクありは なしの %.0f%%"), on.m_avgUpdateMs / off.m_avgUpdateMs * kPercentRate);
		}
	}

	//ログウィンドウに出す(数字をコピーしたいとき用)
	if (ImGui::Button(U8("結果をログに出す")))
	{
		for (int i = 0; i < FrameProfiler::kSlotNum; i++)
		{
			const FrameProfiler::Result& r = profiler.GetResult(i);
			if (!r.m_valid) { continue; }
			KdDebugGUI::Instance().AddLog(
				"[%s] FPS %.1f / Update %.3fms / Draw %.3fms / Total %.3fms (max %.3fms) / map %d (draw %d) / enemy %d / %d frames\n",
				i == 0 ? "chunk ON" : "chunk OFF",
				r.m_avgFps, r.m_avgUpdateMs, r.m_avgDrawMs, r.m_avgTotalMs, r.m_maxTotalMs,
				r.m_updateMapNum, r.m_drawMapNum, r.m_updateEnemyNum, r.m_frames);
		}
	}
	ImGui::SameLine();
	if (ImGui::Button(U8("結果を消す"))) { profiler.ClearResults(); }

	ImGui::TreePop();
}
