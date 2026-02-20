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
	count_ = 0;
	isGround1_ = true;
}

void BG::Load()
{
	BGHandle_ = LoadGraph("Data/Image/bg.png");
	skyHandle_ = LoadGraph("Data/Image/Game/BG/sky.png");
	groundHandle_ = LoadGraph("Data/Image/Game/BG/ground.png");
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
}

void BG::Draw()
{
	DrawGraph(0, 0, BGHandle_, false);
	DrawGraph(0, 0, skyHandle_, true);

	// d‚È‚è‡‚ðl—¶‚µ‚Ä’n–Ê‚ð•`‰æ
	if (ground1X_ < ground2X_)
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
}