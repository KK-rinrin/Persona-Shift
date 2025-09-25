#include "Player.h"
#include "../Application.h"
#include "../Utility/AsoUtility.h"
#include "../Utility/MatrixUtility.h"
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

	// モデルの角度
	angle_ = AsoUtility::VECTOR_ZERO;
	localAngle_ = { 0.0f,AsoUtility::Deg2RadF(180.0f),0.0f };

	// 行列の合成（子、親と指定すると親⇒子の順に適用される）
	MATRIX mat = MatrixUtility::Multiplication(localAngle_, angle_);

	// 回転行列をモデルに反映
	MV1SetRotationMatrix(modelId_, mat);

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

	//	モデルの総回転
	angle_.y += 0.01f;
	if (AsoUtility::Rad2DegF(angle_.y) >= 360.0f) { angle_.y = 0.0f; }

	// 行列の合成（子、親と指定すると親⇒子の順に適用される）
	MATRIX mat = MatrixUtility::Multiplication(localAngle_, angle_);

	// 回転行列をモデルに反映
	MV1SetRotationMatrix(modelId_, mat);

	// アニメの更新
	animControll_->Update();
}

void Player::Draw()
{
	MV1DrawModel(modelId_);
	DrawFormatString(0, 50, 0xffffff,
		"キャラ角度：（%.1f,%.1f,%.1f）",
		AsoUtility::Rad2DegF(angle_.x),
		AsoUtility::Rad2DegF(angle_.y),
		AsoUtility::Rad2DegF(angle_.z));

}

void Player::Delete()
{
	MV1DeleteModel(modelId_);
}