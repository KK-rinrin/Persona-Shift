#include "GameClearScene.h"
#include <DxLib.h>
#include "../Application.h"
#include "../Object/UI/ScoreRenderer.h"
#include "../Manager/ScoreManager.h"


GameClearScene::GameClearScene()
{
	bg_ = - 1;
	logo_ = -1;
	startimg_ = -1;
	moveY_ = 0;
	isMovingUp_ = true;
	nowAllKey = prevAllKey = 0;
	jingleHandle_ = -1;
	jinglePlayed_ = false;
}

GameClearScene::~GameClearScene()
{
}

void GameClearScene::Init(void)
{
	prevAllKey = nowAllKey = 0;
	Load();
}

void GameClearScene::Load(void)
{
	bg_ = LoadGraph((Application::PATH_IMAGE + "bg.png").c_str());
	logo_ = LoadGraph((Application::PATH_GAME + "GameClear.png").c_str());
	startimg_ = LoadGraph((Application::PATH_GAME + "push_to_title.png").c_str());
	scoreChar_ = LoadGraph((Application::PATH_GAME + "/UI/score_char.png").c_str());
	jingleHandle_ = LoadSoundMem((Application::PATH_MUSIC + "Game_Clear.wav").c_str());
	ScoreRenderer::GetInstance().Load();
}

void GameClearScene::Update(void)
{
	if (!jinglePlayed_)
	{
		PlaySoundMem(jingleHandle_, DX_PLAYTYPE_BACK);
		jinglePlayed_ = true;
	}

	prevAllKey = nowAllKey;
	nowAllKey = CheckHitKeyAll(DX_CHECKINPUT_KEY);

	if (prevAllKey > 0 && nowAllKey == 0)
	{
		SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::TITLE);
	}

	if (isMovingUp_)
	{
		moveY_ -= 1;
		if (moveY_ <= -Y_MOVE_MAX)
		{
			moveY_ = -Y_MOVE_MAX;
			isMovingUp_ = false;
		}
	}
	else
	{
		moveY_ += 1;
		if (moveY_ >= Y_MOVE_MAX)
		{
			moveY_ = Y_MOVE_MAX;
			isMovingUp_ = true;
		}
	}
}

void GameClearScene::Draw(void)
{

	DrawGraph(0, 0, bg_, false);
	int x = Application::SCREEN_SIZE_X / 2;
	DrawRotaGraph(x, 150, 1.0, 0.0, logo_, true);

	DrawGraph(100,320, scoreChar_, true);
	DrawScore();
	int y = INIT_Y + moveY_;
	DrawRotaGraph(x, y, 1.0, 0.0, startimg_, true);
}

void GameClearScene::Delete(void)
{
	DeleteGraph(bg_);
	DeleteGraph(logo_);
	DeleteGraph(startimg_);
	DeleteGraph(scoreChar_);
	DeleteSoundMem(jingleHandle_);
	ScoreRenderer::GetInstance().Delete();
	ScoreManager::GetInstance().Reset();
}

void GameClearScene::DrawScore()
{
	ScoreRenderer& scoreRenderer = ScoreRenderer::GetInstance();
	int score = ScoreManager::GetInstance().GetScore();

	scoreRenderer.DrawNumberFixed(300, 320, score, 9, 1.0f);
}