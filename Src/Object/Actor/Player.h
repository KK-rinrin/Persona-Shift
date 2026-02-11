#pragma once
#include <DxLib.h>
#include "ActorBase.h"

class AnimationController;

class Player : public ActorBase
{
public:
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