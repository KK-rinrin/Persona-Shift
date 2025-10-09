#include "Player.h"
#include "../Application.h"
#include "../Utility/AsoUtility.h"
#include "../Utility/MatrixUtility.h"
#include "../Object/Common/AnimationController.h"
#include "../Manager/InputManager.h"
#include "../Manager/SceneManager.h"
#include "../Manager/Camera.h"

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

	// 角度から方向を変換する
	moveDir_ = { sinf(angle_.y),0.0f,cosf(angle_.y) };
	prevInputDir_ = moveDir_;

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

	// さいころの初期化
	InitDice();
}

void Player::Update()
{

	////	モデルの総回転
	//angle_.y += 0.01f;
	//if (AsoUtility::Rad2DegF(angle_.y) >= 360.0f) { angle_.y = 0.0f; }

	// プレイヤーの遅延回転処理
	DelayRotate();

	// 行列の合成（子、親と指定すると親⇒子の順に適用される）
	MATRIX mat = MatrixUtility::Multiplication(localAngle_, angle_);

	// 回転行列をモデルに反映
	MV1SetRotationMatrix(modelId_, mat);

	// プレイヤーの移動処理
	Move();
	MV1SetPosition(modelId_, pos_);

	// アニメの更新
	animControll_->Update();

	// さいころのZ軸回転
	diceAngle_.z += 0.01f;
	if (AsoUtility::Rad2DegF(diceAngle_.z) >= 360.0f) { diceAngle_.z = 0.0f; }
	SyncDice();
}

void Player::Draw()
{
	MV1DrawModel(modelId_);
	MV1DrawModel(diceModelId_);

	DrawFormatString(0, 50, 0xffffff,
		"キャラ角度：（%.1f,%.1f,%.1f）",
		AsoUtility::Rad2DegF(angle_.x),
		AsoUtility::Rad2DegF(angle_.y),
		AsoUtility::Rad2DegF(angle_.z));

}

void Player::Delete()
{
	MV1DeleteModel(modelId_);
	MV1DeleteModel(diceModelId_);
	delete animControll_;
}

void Player::Move()
{
	auto& ins = InputManager::GetInstance();

	// カメラの角度を取得
	VECTOR cameraAngle = SceneManager::GetInstance().GetCamera()->GetAngle();
	
	// 移動量
	const float MOVE_POW = 5.0f;
	VECTOR dir = { 0.0f,0.0f,0.0f };

	// WASD移動
	if (ins.IsNew(KEY_INPUT_W)) { dir = { 0.0f,0.0f,1.0f }; }
	if (ins.IsNew(KEY_INPUT_A)) { dir = { -1.0f,0.0f,0.0f }; }
	if (ins.IsNew(KEY_INPUT_S)) { dir = { 0.0f,0.0f,-1.0f }; }
	if (ins.IsNew(KEY_INPUT_D)) { dir = { 1.0f,0.0f,0.0f }; }

	if (GetJoypadNum() != 0){
		// 接続されているゲームパッド１の情報を取得
		InputManager::JOYPAD_IN_STATE padState =
			ins.GetJPadInputState(InputManager::JOYPAD_NO::PAD1);

		// アナログキーの入力値から方向を取得
		dir = ins.GetDirectionXZAKey(padState.AKeyLX, padState.AKeyLY);
	}

	// 移動しているか
	if (!AsoUtility::EqualsVZero(dir))
	{
		// 入力値の補間
		const float SMOOTH = 0.10f;
		dir.x = prevInputDir_.x + (dir.x - prevInputDir_.x) * SMOOTH;
		dir.y = prevInputDir_.y + (dir.y - prevInputDir_.y) * SMOOTH;
		dir.z = prevInputDir_.z + (dir.z - prevInputDir_.z) * SMOOTH;
		prevInputDir_ = dir;

		dir = VNorm(dir);
		
		// XYZの回転行列
		MATRIX mat = MGetIdent();
		mat = MMult(mat, MGetRotY(cameraAngle.y));
		
		// 回転行列を使用してベクトルを回転させる
		moveDir_ = VTransform(dir, mat);

		// 移動方向から角度に変換する
		// angle_.y = atan2f(moveDir.x, moveDir.z);

		// 方向＊スピードで移動量を作成して座標に足す
		pos_ = VAdd(pos_, VScale(moveDir_, MOVE_POW));

		// 歩くアニメ
		animControll_->Play(static_cast<int>(ANIM_TYPE::WALK));
	}
	else
	{
		animControll_->Play(static_cast<int>(ANIM_TYPE::IDLE));

	}

}

void Player::DelayRotate()
{
	// 移動方向から角度に変換する
	float goal = atan2f(moveDir_.x, moveDir_.z);

	// 最短経路で補間
	angle_.y = AsoUtility::LerpAngle(angle_.y, goal, 0.2f);

}

void Player::InitDice()
{
	diceModelId_ = MV1LoadModel((Application::PATH_MODEL + "Dice.mv1").c_str());

	diceScale_ = { 0.1f,0.1f,0.1f };
	MV1SetScale(diceModelId_, diceScale_);

	diceAngle_ = { 0.0f,0.0f,0.0f };
	diceLocalAngle_ = { 0.0f,0.0f,0.0f };

	// プレイヤーからの相対座標
	diceLocalPos_ = { 200.0f,100.0f,0.0f };
}

void Player::SyncDice()
{
	// 行列の合成
	MATRIX mat = MatrixUtility::Multiplication(diceLocalAngle_, diceAngle_);

	// 親の回転行列
	MATRIX pMat = MatrixUtility::GetMatrixRotateXYZ(angle_);

	// 行列の合成
	MATRIX sMat = MatrixUtility::Multiplication(mat, pMat);

	// 行列を使用してモデルの角度を設定
	MV1SetRotationMatrix(diceModelId_, sMat);

	// さいころの相対座標を親の回転で回転させる
	VECTOR localRotPos = VTransform(diceLocalPos_, pMat);

	// さいころのワールド座標
	dicePos_ = VAdd(localRotPos, pos_);

	// さいころの位置を設定
	MV1SetPosition(diceModelId_, dicePos_);
}
