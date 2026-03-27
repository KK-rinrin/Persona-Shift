#pragma once
#include <DxLib.h>
#include "ActorBase.h"

// プレイヤークラス
// 人格とHPを管理

class Player : public ActorBase
{
public:
	// 人格タグ
	enum class Personality
	{
		Mercy,	// 献身（ユウ）
		Logic,	// 理性（カシコ）
		Slayer,	// 戦闘（クルイ）
		Haze,	// 空虚（ソラ）
		MAX		// 人格タグ総数
	};

	static constexpr int MAX_HP = 7;	// 最大HP
	static constexpr int DEF_HP = 4;	// 初期HP
	static constexpr Personality DEF_PERSON = Personality::Mercy;	// 初期人格
	static constexpr int COOL_TIME = 350;	// 人格切り替えのクールタイム（フレーム）

	static constexpr int CHARA_X = 0;	// キャラのX座標
	static constexpr int CHARA_Y = 200;	// キャラのY座標
	static constexpr int ANIM_INTERVAL = 20;	// アニメーションのフレーム切り替え間隔（フレーム数）
	static constexpr float DAMAGE_ANIM_SLOW = 2.0f;	// ダメージを受けたときのアニメーションのスロー倍率

public:
	Player();
	~Player();

	void Init() override;	// 初期化
	void Load() override;	// 読み込み
	void Update() override;	// 更新
	void Draw() override;	// 描画
	void Delete() override;	// 解放

	Personality GetPersonality() { return personality_; }	// 人格タグの取得
	void SetPersonality(Personality p);

	int GetHP() { return HP; }	// HPの取得
	void DifHP(int dif) { HP = min(max(HP + dif,0),7); }	// HPの増減

	bool isCoolDown(Personality per) { return coolTime_[static_cast<int>(per)] > 0; }	// クールダウン中かどうか
	float GetCoolRate(Personality per) { return static_cast<float>(coolTime_[static_cast<int>(per)]) / static_cast<float>(COOL_TIME); }	// クールタイムの経過率（0.0～1.0）
	
	void SetDamaged(bool dam) { isDamaged_ = dam; }	// ダメージを受けたかどうかの設定
private:
	void ChangePersonality();	// 人格の切り替え
	int coolTime_[static_cast<int>(Personality::MAX)];	// 人格切り替えのクールタイム

	Personality personality_;	// 人格タグ
	int HP;	// HP（0～7）

	// プレイヤーの画像ハンドル（人格ごとに異なる）
	int imageHandle_[static_cast<int>(Personality::MAX)][4]; // [人格タグ][アニメーションフレーム]の2次元配列

	int animCounter_;	// アニメーション用のカウンター
	int animFrame_;	// アニメーションのフレーム
	bool isDamaged_;	// ダメージを受けたかどうかのフラグ

};