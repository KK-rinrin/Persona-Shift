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
	img = LoadGraph("image/title.bmp");
	prevAllKey = nowAllKey = 0;
}

void TitleScene::Load(void)
{
}

void TitleScene::Update(void)
{
	prevAllKey = nowAllKey;
	nowAllKey = CheckHitKeyAll(KEY_ALL_ACCESS);

	if (prevAllKey>0&&nowAllKey==0)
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