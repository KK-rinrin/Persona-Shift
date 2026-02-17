#include <cmath>
#include <DxLib.h>
#include "../Manager/InputManager.h"
#include "../Manager/SceneManager.h"
#include "../Object/Actor/Player.h"
#include "../Object/Actor/Gimmicks.h"
#include "../Object/UI/UI.h"
#include "GameScene.h"
#include "../Application.h"

GameScene::GameScene(void) : SceneBase()
{
	gimmicks_.clear();
}

GameScene::~GameScene(void)
{
}

void GameScene::Init(void)
{
	player_ = new Player();
	Gimmicks* gimmick1 = new Gimmicks(player_);
	Gimmicks* gimmick2 = new Gimmicks(player_);
	Gimmicks* gimmick3 = new Gimmicks(player_);

	gimmicks_.push_back(gimmick1);
	gimmicks_.push_back(gimmick2);
	gimmicks_.push_back(gimmick3);

	player_->Init();
	for (auto gimmick : gimmicks_)
		{
		gimmick->Init();
	}
	bg_.Init();

	ui_ = new UI();
	ui_->Init(player_);
}

void GameScene::Load(void)
{
	player_->Load();
	for (auto gimmick : gimmicks_)
	{
		gimmick->Load();
	}
	bg_.Load();
	ui_->Load();
}

void GameScene::Update(void)
{
	bg_.Update();
	player_->Update();
	for (auto gimmick : gimmicks_)
	{
		gimmick->Update();
	}

	ui_->Update();
}

void GameScene::Draw(void)
{
	bg_.Draw();
	player_->Draw();
	for (auto gimmick : gimmicks_)
	{
		gimmick->Draw();
	}

	ui_->Draw();
}

void GameScene::Delete(void)
{
	bg_.Delete();
	player_->Delete();
	delete player_;

	for (auto gimmick : gimmicks_)
	{
		gimmick->Delete();
		delete gimmick;
	}

	ui_->Delete();
	delete ui_;
}
