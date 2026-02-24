#include "GameOverScene.h"
#include <DxLib.h>
#include "../Application.h"


GameOverScene::GameOverScene()
{
	bg_ = - 1;
	logo_ = -1;
	startimg_ = -1;
	isStartVisible_ = true;
	blinkCount_ = 0;
}

GameOverScene::~GameOverScene()
{
}

void GameOverScene::Init(void)
{
	prevAllKey = nowAllKey = 0;
	Load();
}

void GameOverScene::Load(void)
{
	bg_ = LoadGraph((Application::PATH_IMAGE + "bg.png").c_str());
	logo_ = LoadGraph((Application::PATH_GAMEOVER + "GameOver.png").c_str());
	startimg_ = LoadGraph((Application::PATH_TITLE + "push_to_start.png").c_str());
}

void GameOverScene::Update(void)
{
	prevAllKey = nowAllKey;
	nowAllKey = CheckHitKeyAll(DX_CHECKINPUT_KEY);

	if (prevAllKey > 0 && nowAllKey == 0)
	{
		SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::TITLE);
	}

	blinkCount_++;
	if (blinkCount_ > BLINK_INTERVAL)
	{
		isStartVisible_ = !isStartVisible_;
		blinkCount_ = 0;
	}
}

void GameOverScene::Draw(void)
{
	DrawGraph(0, 0, bg_, false);
	int x = Application::SCREEN_SIZE_X / 2;
	DrawRotaGraph(x, 150, 1.0, 0.0, logo_, true);

	if (isStartVisible_)
		DrawRotaGraph(x, 500, 1.0, 0.0, startimg_, true);
}

void GameOverScene::Delete(void)
{
	DeleteGraph(bg_);
	DeleteGraph(logo_);
	DeleteGraph(startimg_);
}
