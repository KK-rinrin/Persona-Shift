#pragma once
#include <string>
#include <DxLib.h>
class AnimationController;

class ActorBase
{
public:
	ActorBase();
	~ActorBase();

	void Init();
	virtual void Update();
	virtual void Draw();
	virtual void Delete();

	// 座標を取得
	const VECTOR& GetPos() const { return pos_; }

	// ステージと衝突
	void CollisionStage(const VECTOR& pos);

	bool GetColl() { return isColl_; }

protected:

	// アニメーション制御
	AnimationController* animCont_;

	// アニメ種別
	int animType_;

	// モデル情報
	int modelId_;
	VECTOR pos_;
	VECTOR angle_;
	VECTOR scale_;

	VECTOR localAngle_;

	// 移動方向
	VECTOR moveDir_;

	// ジャンプ力
	float jumpPow_;

	// 入力値の補間
	VECTOR prevInputDir_;

	bool isColl_;
	
	// ロード
	virtual void Load() = 0;

	// 大きさ、回転、座標の初期化
	virtual void InitTransform() = 0;

	// 大きさ、回転、座標のモデル設定
	void InitTransformPost();

	// アニメーションの初期化
	virtual void InitAnimation() = 0;

	// 初期化後の個別処理
	virtual void InitPost() = 0;

	// 移動処理
	virtual void Move();

	// 遅延回転処理
	void DelayRotate();
};