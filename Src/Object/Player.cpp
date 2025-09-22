#include "Player.h"
#include "../Application.h"
#include "../Utility/AsoUtility.h"
#include "../Object/Common/AnimationController.h"

Player::Player()
{
}

Player::~Player()
{
}

void Player::Init()
{
	// モデルの読み込み
	modelId_ = MV1LoadModel((Application::PATH_MODEL + "Player/Player.mv1").c_str());

	// モデルの位置設定
	pos_ = AsoUtility::VECTOR_ZERO;
	MV1SetPosition(modelId_, pos_);

	// モデルアニメーション制御の初期化
	animControll_ = new AnimationController(modelId_);

	// アニメーションの追加
	animControll_->Add(
		static_cast<int>(ANIM_TYPE::IDLE), 30.0f,
		Application::PATH_MODEL + "Player/Idle.mv1"
	);
	animControll_->Add(
		static_cast<int>(ANIM_TYPE::WALK), 30.0f,
		Application::PATH_MODEL + "Player/Walk.mv1"
	);

	// 初期アニメーションの再生
	animControll_->Play(static_cast<int>(ANIM_TYPE::IDLE));
}

void Player::Update()
{
	animControll_->Update();
}

void Player::Draw()
{
	MV1DrawModel(modelId_);
}

void Player::Delete()
{
	MV1DeleteModel(modelId_);
}