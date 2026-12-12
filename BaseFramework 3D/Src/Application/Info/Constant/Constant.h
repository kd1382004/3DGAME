#pragma once

//////////////////////////////////////////////////////////////
// 2つ以上のファイルで使う定数
// 1つのファイルでしか使わない定数は、その .cpp の先頭の namespace { } に書く
//////////////////////////////////////////////////////////////

//---------- 数学・角度 ----------

//向きを出せる最小の長さ(2乗)
constexpr float kMinLengthSq = 0.0001f;

//1回転の角度
constexpr float kDegreePerTurn = 360.0f;

//半回転の角度
constexpr float kHalfTurnDeg = 180.0f;

//直角の角度
constexpr float kRightAngleDeg = 90.0f;

//斜めの角度
constexpr float kDiagonalDeg = 45.0f;

//円周率
constexpr float kPi = 3.14159265f;

//スムーズステップの式の係数(3 - 2t)
constexpr float kSmoothStepA = 3.0f;

//割合を%にする倍率
constexpr float kPercentRate = 100.0f;

//---------- 画面 ----------

//画面の幅
constexpr float kScreenWidth = 1280.0f;

//画面の高さ
constexpr float kScreenHeight = 720.0f;

//---------- キャラクター ----------

//アニメを切り替えるときに混ぜる時間
constexpr float kAnimeBlendTime = 0.2f;

//攻撃のアニメに切り替えるときに混ぜる時間
constexpr float kAttackBlendTime = 0.1f;

//踏み込みが終わる割合の最小
constexpr float kStepEndRateMin = 0.05f;

//目的地に着いたとみなす距離
constexpr float kArriveDist = 0.5f;

//最大距離の初期値
constexpr float kDefaultMaxDistance = 5.0f;

//当たったときのエフェクトの大きさ
constexpr float kHitEffectSize = 3.0f;

//ひるみやすさ
constexpr float kFlinchRate = 0.5f;

//移動の音の大きさの割合
constexpr double kMoveSEVolRate = 0.3;

//歩く音の大きさの割合
constexpr float kWalkSEVolRate = 0.5f;

//---------- 武器 ----------

//強化1回で上がる攻撃力の割合
constexpr float kAttackUpPerLV = 0.2f;

//溜め1段で上がる攻撃力
constexpr float kChargeAttackUp = 0.2f;

//溜めで上がる音の高さ
constexpr float kChargePitchUp = 0.4f;

//溜めの段の数
constexpr float kChargeStepNum = 3.0f;

//防御無視の計算の元の値(強化1回ごとにかける)
constexpr float kDefenseIgnoreBase = 0.85f;

//溜め1段で強くなる揺れ
constexpr float kShakePowerPerCharge = 0.03f;

//ヒットストップの時間から揺れの強さを出す倍率
constexpr float kShakePowerRate = 1.6f;

//カメラを揺らす時間の基準
constexpr float kShakeTimeBase = 0.08f;

//ヒットストップの時間から揺らす時間を出す倍率
constexpr float kShakeTimePerHitStop = 2.0f;

//---------- マップ・落ちる物 ----------

//輪郭線の太さ
constexpr float kEdgeRange = 0.04f;

//横に飛ぶ速さのランダムの最小の割合
constexpr float kPopSideRandMin = 0.3f;

//---------- エディター(ImGui) ----------

//エラーの文字の色
const ImVec4 kErrorColor = ImVec4(1.0f, 0.3f, 0.3f, 1.0f);

//OKの文字の色
const ImVec4 kOkColor = ImVec4(0.4f, 1.0f, 0.4f, 1.0f);

//未保存の文字の色
const ImVec4 kUnsavedColor = ImVec4(1.0f, 0.6f, 0.2f, 1.0f);

//進行度をドラッグで変える速さ
constexpr float kProgressDragSpeed = 0.005f;

//小数第2位で丸めるための倍率
constexpr double kRoundScale = 100.0;

//---------- UI ----------

//アイコンのいつもの大きさ
constexpr double kDefaultScale = 0.8;

//白く光るときの透明度の割合
constexpr float kFlashAlphaRate = 0.8f;

//数字1文字の幅
constexpr float kGlyphWidth = 9.0f;

//前の強化がまだのときの線の透明度
constexpr double kLockedAlpha = 0.5;

//まだ強化していないアイコンの灰色
constexpr double kLockedGray = 0.5;

//前の強化がまだのときのアイコンの大きさ
constexpr double kLockedScale = 0.5;

//ミニマップのアイコンの透明度
constexpr double kMapIconAlpha = 0.6;

//目盛りの透明度
constexpr double kMemoryAlpha = 0.4;

//点滅で一番薄くなるときの透明度
constexpr double kMinAlpha = 0.3;

//モデルの大きさ
constexpr double kModelScale = 0.25;

//記録がないときの透明度
constexpr float kNoDataAlpha = 0.3f;

//記録がないときの灰色
constexpr double kNoDataGray = 0.5;

//数字を収める幅
constexpr float kNumFitWidth = 170.0f;

//点滅で大きくなる割合
constexpr float kPulseScale = 0.25f;

//枠の鋲の内側までの幅
constexpr float kRivetMargin = 26.0f;

//スクロールのつまみの持ち手の画像がないときの高さ
constexpr float kScrollGripDefaultH = 7.0f;

//スクロールのつまみの端の画像がないときの高さ
constexpr float kScrollThumbCapDefaultH = 6.0f;

//スクロールの溝の画像がないときの幅
constexpr float kScrollTrackDefaultW = 16.0f;

//揺れの大きさ
constexpr float kShakeAmp = 6.0f;

//揺れる回数
constexpr float kShakeCount = 6.0f;

//うっすら暗いマスの色
const Math::Color kSlotColor = { 0, 0, 0, 0.25f };

//ステータス画面のカメラの遠クリップ
constexpr float kStatusCamFar = 2000.0f;

//ステータス画面のカメラの視野角
constexpr float kStatusCamFov = 45.0f;

//ステータス画面のカメラの近クリップ
constexpr float kStatusCamNear = 0.01f;

//強化の項目のずれ
constexpr float kStrengtheningOffset = 150.0f;

//スクロールのつまみの高さの最小に足す量
constexpr float kThumbMinMargin = 2.0f;

//項目を並べる距離
constexpr float kVecLength = 150.0f;

//フォグの濃さの初期値
constexpr float kDefaultFogDensity = 0.02f;

//---------- レベルアップ ----------

//レベルが1上がるごとに増える最大HP
constexpr int kLVUpAddHP = 10;

//レベルが1上がるごとに増える攻撃力
constexpr int kLVUpAddAttack = 5;

//レベルが1上がるごとに増える防御力
constexpr int kLVUpAddDefense = 5;
