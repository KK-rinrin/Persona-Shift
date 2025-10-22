#include "Stage.h"
#include "../Application.h"

Stage::Stage()
{
	modelId_ = -1;
	pos_ = { 0.0f,0.0f,0.0f };
}

Stage::~Stage()
{
}

void Stage::Init()
{
	// ステージモデルの読み込み
	modelId_ = MV1LoadModel((Application::PATH_MODEL + "Stage.mv1").c_str());

	// モデルの位置
	pos_ = { 0.0f,80.0f,0.0f };

	// モデルの位置を設定
	MV1SetPosition(modelId_, pos_);

	// 衝突判定情報の構築
	MV1SetupCollInfo(modelId_, -1);
}

void Stage::Update()
{

}

void Stage::Draw()
{
	// ステージモデルの描画
	MV1DrawModel(modelId_);
}

void Stage::Delete()
{
	MV1DeleteModel(modelId_);
}