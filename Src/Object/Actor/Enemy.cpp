#include "Enemy.h"
#include "../../Application.h"
#include "../../Utility/AsoUtility.h"
#include "../../Utility/MatrixUtility.h"
#include "../Common/AnimationController.h"

Enemy::Enemy()
{
}

Enemy::~Enemy()
{
}

void Enemy::Load()
{
	// モデルの読み込み
	modelId_ = MV1LoadModel((Application::PATH_MODEL + "Player/Player.mv1").c_str());

}

void Enemy::InitTransform()
{
	// 大きさ
	scale_ = { 1.0f,1.0f,1.0f };

	// 角度
	angle_ = { 0.0f,AsoUtility::Deg2RadF(45.0f),0.0f };
	localAngle_ = { 0.0f,AsoUtility::Deg2RadF(180.0f),0.0f };

	// 座標
	pos_ = { 200.0f,0.0f,150.0f };
}

void Enemy::InitAnimation()
{
	// モデルアニメーション制御の初期化
	animCont_ = new AnimationController(modelId_);

	// アニメーションの追加
	animCont_->Add(
		static_cast<int>(ANIM_TYPE::IDLE), 30.0f,
		Application::PATH_MODEL + "Player/Idle.mv1"
	);

	animCont_->Add(
		static_cast<int>(ANIM_TYPE::WALK), 30.0f,
		Application::PATH_MODEL + "Player/Walk.mv1"
	);

	// 初期アニメーションの再生
	animCont_->Play(static_cast<int>(ANIM_TYPE::WALK));
}

void Enemy::InitPost()
{
}
