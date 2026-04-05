#include <DxLib.h>
#include "TitleScene.h"
#include "../Application.h"
#include "../Music/MusicManager.h"


TitleScene::TitleScene()
{
	bg_ - 1;
	logo_ = -1;
	startimg_ = -1;
	isStartVisible_ = true;
	blinkCount_ = 0;
}

TitleScene::~TitleScene()
{
}

void TitleScene::Init(void)
{
	prevAllKey = nowAllKey = 0;
	Load();
}

void TitleScene::Load(void)
{
	bg_ = LoadGraph((Application::PATH_IMAGE + "bg.png").c_str());
	logo_ = LoadGraph((Application::PATH_TITLE + "logo.png").c_str());
	startimg_ = LoadGraph((Application::PATH_TITLE + "push_to_start.png").c_str());
	bgm_ = LoadSoundMem((Application::PATH_MUSIC + "Title.wav").c_str());
}

void TitleScene::Update(void)
{
	prevAllKey = nowAllKey;
	nowAllKey = CheckHitKeyAll(DX_CHECKINPUT_KEY);

	if (prevAllKey>0&&nowAllKey==0)
	{
		SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::SELECT);
	}

	blinkCount_++;
	if (blinkCount_ > BLINK_INTERVAL)
	{
		isStartVisible_ = !isStartVisible_;
		blinkCount_ = 0;
	}
}

void TitleScene::Draw(void)
{
	if (!CheckSoundMem(bgm_))
		PlaySoundMem(bgm_, DX_PLAYTYPE_LOOP);

	DrawGraph(0, 0, bg_, false);
	int x = Application::SCREEN_SIZE_X / 2;
	DrawRotaGraph(x, 150, 1.0, 0.0, logo_, true);

	if (isStartVisible_)
		DrawRotaGraph(x, 400, 1.0, 0.0, startimg_, true);
}

void TitleScene::Delete(void)
{
	DeleteGraph(bg_);
	DeleteGraph(logo_);
	DeleteGraph(startimg_);
	StopSoundMem(bgm_);
	DeleteSoundMem(bgm_);
}