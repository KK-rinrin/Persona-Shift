#pragma once
#include "ActorBase.h"

class Enemy : public ActorBase
{
public:
	// アニメーション種別
	enum class ANIM_TYPE
	{
		IDLE,	// 待機
		WALK,	// 歩く
		MAX
	};

public:
	Enemy();	// コンストラクタ
	~Enemy();	// デストラクタ

private:
	// ロード
	void Load() override;

	// 大きさ、回転、座標
	void InitTransform() override;

	// アニメーションの初期化
	void InitAnimation() override;

	// 初期化後の個別処理
	void InitPost() override;

};
