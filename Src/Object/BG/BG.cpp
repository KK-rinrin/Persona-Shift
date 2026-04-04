#include "BG.h"
#include "../../Scene/GameScene.h"

BG::BG()
{
}

BG::~BG()
{
}

void BG::Init()
{
	ground1X_ = 0;
	ground2X_ = GROUND_WIDTH;
	house1X_ = 0;
	house2X_ = GROUND_WIDTH;
	count_ = 0;
	isGround1_ = true;
}

void BG::Load()
{
	BGHandle_ = LoadGraph("Data/Image/bg.png");
	skyHandle_ = LoadGraph("Data/Image/Game/BG/sky.png");
	groundHandle_ = LoadGraph("Data/Image/Game/BG/ground.png");
	houseHandle_ = LoadGraph("Data/Image/Game/BG/houses.png");
}

void BG::Update()
{
	ground1X_ -= GameScene::MOVE_SPEED;
	ground2X_ -= GameScene::MOVE_SPEED;
	if (ground1X_ <= -GROUND_WIDTH)
	{
		ground1X_ = ground2X_ + GROUND_WIDTH;
	}
	if (ground2X_ <= -GROUND_WIDTH)
	{
		ground2X_ = ground1X_ + GROUND_WIDTH;
	}

	house1X_ -= GameScene::MOVE_SPEED / 2;	// 家は地面の半分の速度で動かす
	house2X_ -= GameScene::MOVE_SPEED / 2;
	if (house1X_ <= -GROUND_WIDTH)
	{
		house1X_ = house2X_ + GROUND_WIDTH;
	}
	if (house2X_ <= -GROUND_WIDTH)
	{
		house2X_ = house1X_ + GROUND_WIDTH;
	}

}

void BG::Draw()
{
	DrawGraph(0, 0, BGHandle_, false);
	DrawGraph(0, 0, skyHandle_, true);

	DrawGraph(house1X_, GROUND_Y, houseHandle_, true);
	DrawGraph(house2X_, GROUND_Y, houseHandle_, true);

	// 重なり順を考慮して地面を描画
	if (ground1X_ > ground2X_)
	{
		DrawGraph(ground1X_, GROUND_Y, groundHandle_, true);
		DrawGraph(ground2X_, GROUND_Y, groundHandle_, true);
	}
	else
	{
		DrawGraph(ground2X_, GROUND_Y, groundHandle_, true);
		DrawGraph(ground1X_, GROUND_Y, groundHandle_, true);
	}

}

void BG::Delete()
{
	DeleteGraph(BGHandle_);
	DeleteGraph(skyHandle_);
	DeleteGraph(groundHandle_);
	DeleteGraph(houseHandle_);
}