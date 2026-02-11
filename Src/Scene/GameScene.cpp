#include <cmath>
#include <DxLib.h>
#include "../Manager/InputManager.h"
#include "../Manager/SceneManager.h"
#include "../Object/Actor/Player.h"
#include "GameScene.h"
#include "../Object/Actor/Gimmicks.h"

GameScene::GameScene(void) : SceneBase()
{
	allActor_.clear();
}

GameScene::~GameScene(void)
{
}

void GameScene::Init(void)
{
	Player* player = new Player();
	Gimmicks* enemy = new Gimmicks(player);

	allActor_.push_back(player);
	allActor_.push_back(enemy);

	for (auto actor : allActor_)
	{
		actor->Init();
	}

}

void GameScene::Load(void)
{
}

void GameScene::Update(void)
{
	for (auto actor : allActor_)
	{
		actor->Update();
	}
}

void GameScene::Draw(void)
{

	for (auto actor : allActor_)
	{
		actor->Draw();
	}
}

void GameScene::Delete(void)
{
	for (auto actor : allActor_)
	{
		actor->Delete();
		delete actor;
	}
}
