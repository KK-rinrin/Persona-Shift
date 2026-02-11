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

	void Init() override;	// 初期化
	void Update() override;	// 更新
	void Draw() override;	// 描画
	void Delete() override;	// 解放

private:
	// ロード
	void Load() override;
};