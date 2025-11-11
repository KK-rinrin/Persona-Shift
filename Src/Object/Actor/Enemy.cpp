#include "Enemy.h"
#include "Player.h"
#include "../../Application.h"
#include "../../Utility/AsoUtility.h"
#include "../../Utility/MatrixUtility.h"
#include "../Common/AnimationController.h"

Enemy::Enemy(Player* player)
{
	player_ = player;
	isLookPlayer_ = false;
}

Enemy::~Enemy()
{
}

void Enemy::Update()
{
	ActorBase::Update();

	// 索敵
	Search();

	Move();
}

void Enemy::Draw()
{
	ActorBase::Draw();
	if (isLookPlayer_)
	{
		// 視野判定内：赤色にする
		MV1SetMaterialDifColor(modelId_, 0, GetColorF(1.0, 0.0f, 0.0f, 1.0f));

	}
	else if (isHearPlayer_)
	{
		// 聴覚判定内：黄色にする
		MV1SetMaterialDifColor(modelId_, 0, GetColorF(1.0, 1.0f, 0.0f, 1.0f));

	}
	else
	{
		// 視野判定外：灰色にする
		MV1SetMaterialDifColor(modelId_, 0, GetColorF(0.5f, 0.5f, 0.5f, 1.0f));
	}
	DrawViewRange();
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

	// 角度から方向に変換する
	moveDir_ = { sinf(angle_.y),0.0f,cosf(angle_.y) };

	// 行列の合成
	MATRIX mat = MatrixUtility::Multiplication(localAngle_, angle_);

	// 回転行列をモデルに反映
	MV1SetRotationMatrix(modelId_, mat);

	// 座標
	pos_ = { 200.0f,0.0f,150.0f };
	MV1SetPosition(modelId_, pos_);

	isColl_ = true;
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

void Enemy::DrawViewRange()
{
	float viewRad = AsoUtility::Deg2RadF(VIEW_ANGLE);

	// 向き角度から方向を取得する
	MATRIX mat = MGetIdent();
	mat = MatrixUtility::GetMatrixRotateXYZ(angle_);

	// 前方方向
	VECTOR forward = VTransform(AsoUtility::DIR_F, mat);

	// 右側
	MATRIX rightMat = MMult(mat, MGetRotY(AsoUtility::Deg2RadF(VIEW_ANGLE)));
	VECTOR right = VTransform(AsoUtility::DIR_F, rightMat);

	// 左側
	MATRIX leftMat = MMult(mat, MGetRotY(AsoUtility::Deg2RadF(-VIEW_ANGLE)));
	VECTOR left = VTransform(AsoUtility::DIR_F, leftMat);

	// 自身の位置
	VECTOR pos0 = pos_;
	VECTOR pos1 = VAdd(pos0, VScale(forward, VIEW_RANGE));
	VECTOR pos2 = VAdd(pos0, VScale(left, VIEW_RANGE));
	VECTOR pos3 = VAdd(pos0, VScale(right, VIEW_RANGE));

	// 視野
	pos0.y = pos1.y = pos2.y = pos3.y = 10.0f;

	// 視野角の描画
	DrawTriangle3D(pos0, pos2, pos1, 0xdd77dd, true);
	DrawTriangle3D(pos0, pos1, pos3, 0xdd77dd, true);

	DrawLine3D(pos0, pos1, 0x000000);
	DrawLine3D(pos0, pos2, 0x000000);
	DrawLine3D(pos0, pos3, 0x000000);

	// 聴覚
	DrawCone3D(
		VAdd(pos_, { 0.0f,0.0f,0.0f }),
		VAdd(pos_, { 0.0f,1.0f,0.0f }),
		HEARING_RANGE, 10, 0xffff7f, 0xffff7f, true);

}

void Enemy::Search()
{
	// 検知フラグリセット
	isLookPlayer_ = false;
	isHearPlayer_ = false;
	

	// プレイヤーの座標を取得
	VECTOR pPos = player_->GetPos();

	// エネミーからプレイヤーまでのベクトル
	VECTOR diff = VSub(pPos, pos_);

	// 視野範囲に入ってるか（ピタゴラスの定理）
	float distance = std::pow(diff.x, 2.0f) + std::pow(diff.z, 2.0f);

	if (distance <= (std::pow(VIEW_RANGE, 2.0f)))
	{
		float dot = VDot(moveDir_, VNorm(diff));
		float angle = acosf(dot);

		// 視野角をラジアンに変換
		const float viewRad = AsoUtility::Deg2RadF(VIEW_ANGLE);

		// 視野角内に入ってるか判断
		if (angle <= viewRad)
		{
			isLookPlayer_ = true;
		}
	}

	// 聴覚
	if (distance <= (std::pow(HEARING_RANGE, 2.0f)))
	{
		isHearPlayer_ = true;
	}
}

void Enemy::Move()
{
	
}
