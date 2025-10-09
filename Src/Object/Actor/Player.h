#pragma once
#include <DxLib.h>
#include "ActorBase.h"

class AnimationController;

class Player : public ActorBase
{
public:
	// 定数
	// アニメーションの再生速度
	static constexpr float ANIM_SPEED = 20.0f;

	// アニメーション種別
	enum class ANIM_TYPE
	{
		IDLE,
		WALK,
		MAX
	};

	Player();
	~Player();

	void Update() override;	// 更新
	void Draw() override;	// 描画
	void Delete() override;	// 解放

private:
	// ロード
	void Load() override;

	// 大きさ、回転、座標の初期化
	void InitTransform() override;

	// アニメーションの初期化
	void InitAnimation() override;

	// 初期化後の個別処理
	void InitPost() override;

	// プレイヤー移動
	void Move() override;

	// プレイヤーの遅延回転処理
	void DelayRotate();

	// さいころモデル
	int diceModelId_;

	VECTOR dicePos_;
	VECTOR diceAngle_;
	VECTOR diceScale_;

	VECTOR diceLocalPos_;
	VECTOR diceLocalAngle_;

	void InitDice();
	void SyncDice();
};