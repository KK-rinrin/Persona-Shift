#include <DxLib.h>
#include "TitleScene.h"


TitleScene::TitleScene()
{
	img - 1;

}

TitleScene::~TitleScene()
{
}

void TitleScene::Init(void)
{
	img = LoadGraph("image/Title.bmp");

}

void TitleScene::Load(void)
{
}

void TitleScene::Update(void)
{
	if (InputManager::GetInstance().IsTrgUp(KEY_INPUT_SPACE))
	{
		SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::GAME);
	}
}

void TitleScene::Draw(void)
{
	DrawGraph(0, 0, img, true);
}

void TitleScene::Delete(void)
{
	DeleteGraph(img);
}