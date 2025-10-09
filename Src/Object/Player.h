#pragma once
#include <DxLib.h>

class AnimationController;

class Player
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

	void Init();	// 初期化
	void Update();	// 更新
	void Draw();	// 描画
	void Delete();	// 解放

	VECTOR GetPos(void) { return pos_; }

private:
	// アニメーション制御
	AnimationController* animControll_;

	// モデル情報
	int modelId_;	// モデルID
	VECTOR pos_;	// 座標
	VECTOR angle_;	// 角度
	VECTOR scale_;	// 拡大値

	// ローカル角度
	VECTOR localAngle_;

	//移動方向
	VECTOR moveDir_;

	// 入力値の補間
	VECTOR prevInputDir_;
	
	// プレイヤー移動
	void Move();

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