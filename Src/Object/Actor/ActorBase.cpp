#include "ActorBase.h"

#include "../../Application.h"
#include "../../Utility/AsoUtility.h"
#include "../../Utility/MatrixUtility.h"
#include "../Common/AnimationController.h"

ActorBase::ActorBase()
{
	angle_ = { 0.0f,0.0f,0.0f };
	animType_ = 0;
	jumpPow_ = 0.0f;
	isColl_ = true;
}

ActorBase::~ActorBase()
{
}

void ActorBase::Init()
{
	// ロード
	Load();

	// transform初期化
	InitTransform();

	//// 大きさ、回転、ざひょうのモデル設定
	//InitTransformPost();

	// アニメーションの初期化
	InitAnimation();

	// 初期化後の個別処理
	InitPost();

}

void ActorBase::Update()
{
	// 遅延回転処理
	DelayRotate();

	// 行列の合成
	MATRIX mat = MatrixUtility::Multiplication(localAngle_, angle_);

	// 回転行列をモデルに反映
	MV1SetRotationMatrix(modelId_, mat);

	// 移動処理
	Move();

	// 重力処理（加速度を速度に加算させる）
	jumpPow_ -= 0.8f;

	// プレイヤーの座標に移動量を加算する
	pos_.y += jumpPow_;

	// モデルに座標を反映
	MV1SetPosition(modelId_, pos_);

	// アニメーションの更新
	animCont_->Update();
}

void ActorBase::Draw()
{
	MV1DrawModel(modelId_);
}

void ActorBase::Delete()
{
	MV1DeleteModel(modelId_);

	animCont_->Delete();
	delete animCont_;
}

void ActorBase::CollisionStage(const VECTOR& pos)
{
	// 衝突判定に指定座標を押し戻す
	pos_ = pos;
	jumpPow_ = 0.0f;
}

void ActorBase::InitTransformPost()
{
	// 大きさをモデルに反映
	MV1SetScale(modelId_, scale_);

	// 角度から方向に変換する
	moveDir_ = { sinf(angle_.y),0.0f,cosf(angle_.y) };
	prevInputDir_ = moveDir_;

	// 行列の合成
	MATRIX mat = MatrixUtility::Multiplication(localAngle_, angle_);

	// 回転行列をモデルに反映
	MV1SetRotationMatrix(modelId_, mat);

	// 座標をモデルに反映
	MV1SetPosition(modelId_, pos_);


}

void ActorBase::Move()
{
}

void ActorBase::DelayRotate()
{
	// 移動方向から角度に変換する
	float goal = atan2f(moveDir_.x, moveDir_.z);

	// 常に最短経路で補間
	angle_.y = AsoUtility::LerpAngle(angle_.y, goal, 0.2f);


}