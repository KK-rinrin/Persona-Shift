#include<DxLib.h>
#include "SelectScene.h"
#include"../Application.h"

SelectScene::SelectScene(void)
{
	bgHandle_= - 1;
	Stage1 =- 1;
	Stage2=- 1;
	Stage3 =- 1;
	Stage4 =- 1;
	Select =- 1;
	back =- 1;

}

SelectScene::~SelectScene(void)
{
}

void SelectScene::Init(void)
{
	Load();
}

void SelectScene::Load(void)
{
	bgHandle_ = LoadGraph((Application::PATH_IMAGE + "Image/Select/bg.png").c_str());
	Stage1 = LoadGraph((Application::PATH_IMAGE + "stage0.png").c_str());
	Stage2 = LoadGraph((Application::PATH_IMAGE + "stage1.png").c_str());
	Stage3 = LoadGraph((Application::PATH_IMAGE + "stage2.png").c_str());
	Stage4 = LoadGraph((Application::PATH_IMAGE + "stage3.png").c_str());
	back = LoadGraph((Application::PATH_IMAGE + "back.png").c_str());
	Select = LoadGraph((Application::PATH_IMAGE + "selecting.png").c_str());

}

void SelectScene::Update(void)
{
	if (CheckHitKey(KEY_INPUT_SPACE))
	{
		SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::GAME);
	}
}

void SelectScene::Draw(void)
{
	DrawGraph(0, 0, bgHandle_, false);
	DrawGraph(0, 10, Stage1, true);
	DrawGraph(0, 20, Stage2, true);
	DrawGraph(0, 30, Stage3, true);
	DrawGraph(0, 40, Stage4, true);
}

void SelectScene::Delete(void)
{
	DeleteGraph(bgHandle_);
	DeleteGraph(Stage1);
	DeleteGraph(Stage2);
	DeleteGraph(Stage3);
	DeleteGraph(Stage4);
	DeleteGraph(back);
	DeleteGraph(Select);
}