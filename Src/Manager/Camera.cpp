#include "Camera.h"
#include "InputManager.h"
#include "../Utility/AsoUtility.h"
#include "../Object/Actor/Player.h"

Camera::Camera(void)
{
	// DxLibの初期設定では、
	// カメラの位置が x = 320.0f, y = 240.0f, z = (画面のサイズによって変化)、
	// 注視点の位置は x = 320.0f, y = 240.0f, z = 1.0f
	// カメラの上方向は x = 0.0f, y = 1.0f, z = 0.0f
	// 右上位置からZ軸のプラス方向を見るようなカメラ
}

Camera::~Camera(void)
{
}

void Camera::Init(void)
{
	// カメラの初期位置
	pos_ = DEFAULT_POS;
	
	// カメラの所為角度
	angle_ = DEFAULT_ANGLE;

}

void Camera::Update(void)
{
}

void Camera::SetBeforeDraw(void)
{
	// クリップ距離を設定する
	SetCameraNearFar(VIEW_NEAR, VIEW_FAR);

	switch (mode_)
	{
	case Camera::MODE::FIXED_POINT:
		SetBeforeDrawFixedPoint();
		break;
	case Camera::MODE::FREE:
		SetBeforeDrawFree();
		break;
	case Camera::MODE::FOLLOW:
		SetBeforeDrawFollow();
		break;
	}
}

void Camera::SetBeforeDrawFixedPoint()
{
	// 何もしない
	SetCameraPositionAndAngle(
		pos_, angle_.x, angle_.y, angle_.z);
}

void Camera::SetBeforeDrawFree()
{
	// ①XYZの固定移動
	//MoveXZFixed();

	// ②角度によるXZ平面の移動
	//MoveXZAngle();

	// ゲームパッドの接続数で処理を分ける
	if (GetJoypadNum() == 0)
	{
		// ③方向回転によるXYZの移動
		MoveXYZDirection();
	}
	else
	{
		// ③方向回転によるXYZの移動（げーむぱっど）
		MoveXYZDirectionPad();
	}

	SetCameraPositionAndAngle(
		pos_, angle_.x, angle_.y, angle_.z);
}

void Camera::SetBeforeDrawFollow()
{
	// ゲームパッドの数を確認
	if (GetJoypadNum() == 0)
	{
		MoveXYZDirection();
	}
	else
	{
		MoveXYZDirectionPad();
	}

	// カメラの移動
	// カメラの回転行列
	MATRIX mat = MGetIdent();
	mat = MMult(mat, MGetRotX(angle_.x));
	mat = MMult(mat, MGetRotY(angle_.y));
	
	// 注視点の移動
	VECTOR followPos = follow_->GetPos();
	VECTOR targetLocalRotPos = VTransform(FOLLOW_TARGET_LOCAL_POS, mat);
	targetPos_ = VAdd(followPos,targetLocalRotPos);

	// 相対座標を回転させて、回転後の相対座標を取得する
	VECTOR localRotPos = VTransform(FOLLOW_CAMERA_LOCAL_POS, mat);

	// 相対座標からワールド座標に直してカメラ座標とする
	pos_ = VAdd(followPos, localRotPos);

	// カメラの上方向を計算
	VECTOR up = VTransform(AsoUtility::DIR_U, mat);

	SetCameraPositionAndTargetAndUpVec(pos_, targetPos_, up);
}

void Camera::DrawDebug(void)
{
	DrawFormatString(0, 10, 0xffffff,
		"カメラ座標(%.1f,%.1f,%.1f)",
		pos_.x, pos_.y, pos_.z);
	DrawFormatString(0, 30, 0xffffff,
		"カメラ角度(%.1f,%.1f,%.1f)",
		AsoUtility::Rad2DegF(angle_.x),
		AsoUtility::Rad2DegF(angle_.y),
		AsoUtility::Rad2DegF(angle_.z));
}

void Camera::Release(void)
{
}

const VECTOR& Camera::GetPos(void) const
{
	return pos_;
}

const VECTOR& Camera::GetAngle(void) const
{
	return angle_;
}

void Camera::ChangeMode(MODE mode)
{
	mode_ = mode;

	// 変更時の初期化
	switch (mode_)
	{
	case Camera::MODE::FIXED_POINT:
		break;
	case Camera::MODE::FREE:
		break;
	case Camera::MODE::FOLLOW:
		break;
	}
}

void Camera::MoveXZFixed()
{
	auto& ins = InputManager::GetInstance();

	// 矢印キーでカメラの角度を変える
	float rotPow = 1.0f * DX_PI_F / 180.0f;
	if (ins.IsNew(KEY_INPUT_DOWN)) { angle_.x += rotPow; }
	if (ins.IsNew(KEY_INPUT_UP)) { angle_.x -= rotPow; }
	if (ins.IsNew(KEY_INPUT_RIGHT)) { angle_.y += rotPow; }
	if (ins.IsNew(KEY_INPUT_LEFT)) { angle_.y -= rotPow; }

	// WASDでカメラの移動
	float movePow = 3.0f;
	if (ins.IsNew(KEY_INPUT_W)) { pos_.z += movePow; }
	if (ins.IsNew(KEY_INPUT_A)) { pos_.x -= movePow; }
	if (ins.IsNew(KEY_INPUT_S)) { pos_.z -= movePow; }
	if (ins.IsNew(KEY_INPUT_D)) { pos_.x += movePow; }
	if (ins.IsNew(KEY_INPUT_Q)) { pos_.y += movePow; }
	if (ins.IsNew(KEY_INPUT_E)) { pos_.y -= movePow; }
}

void Camera::MoveXZAngle()
{
	auto& ins = InputManager::GetInstance();
	float rotPow = 1.0f * DX_PI_F / 180.0f; 
	if (ins.IsNew(KEY_INPUT_DOWN)) { angle_.x += rotPow; }
	if (ins.IsNew(KEY_INPUT_UP)) { angle_.x -= rotPow; }
	if (ins.IsNew(KEY_INPUT_RIGHT)) { angle_.y += rotPow; }
	if (ins.IsNew(KEY_INPUT_LEFT)) { angle_.y -= rotPow; }

	// WASDでカメラを移動する
	float rad = 0.0f;
	float movePow = 3.0f;
	if (ins.IsNew(KEY_INPUT_W))
	{ 
		// カメラの前方方向
		rad = AsoUtility::Deg2RadF(0.0f);
		pos_.x += sinf(angle_.y + rad) * movePow;
		pos_.z += cosf(angle_.y + rad) * movePow;
	}
	if (ins.IsNew(KEY_INPUT_A))
	{
		// カメラの左方向
		rad = AsoUtility::Deg2RadF(-90.0f);
		pos_.x += sinf(angle_.y + rad) * movePow;
		pos_.z += cosf(angle_.y + rad) * movePow;
	}
	if (ins.IsNew(KEY_INPUT_S))
	{
		// カメラの後方方向
		rad = AsoUtility::Deg2RadF(180.0f);
		pos_.x += sinf(angle_.y + rad) * movePow;
		pos_.z += cosf(angle_.y + rad) * movePow;
	}
	if (ins.IsNew(KEY_INPUT_D))
	{
		// カメラの右方向
		rad = AsoUtility::Deg2RadF(90.0f);
		pos_.x += sinf(angle_.y + rad) * movePow;
		pos_.z += cosf(angle_.y + rad) * movePow;
	}
}

void Camera::MoveXYZDirection()
{
	auto& ins = InputManager::GetInstance();

	// 矢印キーでカメラの角度を変える
	float rotPow = 1.0f * DX_PI_F / 180.0f;
	if (ins.IsNew(KEY_INPUT_DOWN)) { angle_.x += rotPow; }
	if (ins.IsNew(KEY_INPUT_UP)) { angle_.x -= rotPow; }
	if (ins.IsNew(KEY_INPUT_RIGHT)) { angle_.y += rotPow; }
	if (ins.IsNew(KEY_INPUT_LEFT)) { angle_.y -= rotPow; }

	//// WASDでカメラを移動する
	//const float movePow = 3.0f;
	//VECTOR dir = AsoUtility::VECTOR_ZERO;

	//if (ins.IsNew(KEY_INPUT_W)) { dir = { 0.0f,0.0f,1.0f }; }
	//if (ins.IsNew(KEY_INPUT_A)) { dir = { -1.0f,0.0f,0.0f }; }
	//if (ins.IsNew(KEY_INPUT_S)) { dir = { 0.0f,0.0f,-1.0f }; }
	//if (ins.IsNew(KEY_INPUT_D)) { dir = { 1.0f,0.0f,0.0f }; }

	//// 動いていたら
	//if (!AsoUtility::EqualsVZero(dir))
	//{
	//	// XYZの回転行列
	//	// XZ平面移動にする場合はXZの回転を考慮しないようにする
	//	MATRIX mat = MGetIdent();

	//	mat = MMult(mat, MGetRotX(angle_.x));
	//	mat = MMult(mat, MGetRotY(angle_.y));
	//	mat = MMult(mat, MGetRotZ(angle_.z));

	//	// 回転行列を使用して、ベクトルを回転させる
	//	VECTOR moveDir = VTransform(dir, mat);

	//	// 方向＊スピードで移動量を作成して座標に足す
	//	pos_ = VAdd(pos_, VScale(moveDir, movePow));
	//}
}

void Camera::MoveXYZDirectionPad()
{
	auto& ins = InputManager::GetInstance();

	// 接続されているゲームパッドの情報を取得
	InputManager::JOYPAD_IN_STATE padState =
		ins.GetJPadInputState(InputManager::JOYPAD_NO::PAD1);

	VECTOR dir = { 0.0f,0.0f,0.0f };

	const float ROT_POW_DEG = 2.0f;
	const float ROT_POW = ROT_POW_DEG * DX_PI_F / 180.0f;

	// 右スティックの傾き
	dir = ins.GetDirectionXZAKey(padState.AKeyRX, padState.AKeyRY);

	// 右スティック左右の傾き
	angle_.y += dir.x * ROT_POW;

	// 右スティック上下の傾き
	angle_.x += dir.z * -ROT_POW;


}
