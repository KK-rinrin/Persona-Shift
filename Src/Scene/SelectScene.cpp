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

	selectIndex = 0;

	//前のフレームのキー状態を初期化
	for (int i = 0;i < 256;i++) {
		prevAllKey[i] = 0;
	}

}

SelectScene::~SelectScene(void)
{
}

void SelectScene::Init(void)
{
	//念のため再初期化
	for (int i = 0;i < 256;i++) {
		prevAllKey[i] = 0;
	}

	Load();
}

void SelectScene::Load(void)
{
	bgHandle_ = LoadGraph((Application::PATH_DATA + "Image/Select/bg.png").c_str());
	Stage1 = LoadGraph((Application::PATH_IMAGE + "Select/stage0.png").c_str());
	Stage2 = LoadGraph((Application::PATH_IMAGE + "Select/stage1.png").c_str());
	Stage3 = LoadGraph((Application::PATH_IMAGE + "Select/stage2.png").c_str());
	Stage4 = LoadGraph((Application::PATH_IMAGE + "Select/stage3.png").c_str());
	back = LoadGraph((Application::PATH_IMAGE + "Select/back.png").c_str());
	Select = LoadGraph((Application::PATH_IMAGE + "Select/selecting.png").c_str());

}

void SelectScene::Update(void)
{
	int nowKey[256];
	for (int i = 0;i < 256;i++) {
		nowKey[i] = CheckHitKey(i);
	}

	//上下キーで選択
	if (IsTrigger(KEY_INPUT_UP) || IsTrigger(KEY_INPUT_W)) {
		selectIndex--;
		if (selectIndex < 0)selectIndex = 4;
	}
	if (IsTrigger(KEY_INPUT_DOWN) || IsTrigger(KEY_INPUT_S)) {
		selectIndex++;
		if (selectIndex > 4)selectIndex = 0;
	}

	//決定
	if (IsTrigger(KEY_INPUT_SPACE) || IsTrigger(KEY_INPUT_RETURN)) {
		if (selectIndex == 4) {

			//back
			SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::TITLE);
		}
		else {
			//ステージ番号をゲームへ渡す
			Application::stageNumber = selectIndex;
			SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::GAME);
		}
	}
	// --- Update の最後で前フレーム状態を更新 ---
	for (int i = 0; i < 256; i++) {
		prevAllKey[i] = nowKey[i];
	}

}


void SelectScene::Draw(void)
{
	DrawGraph(0, 0, bgHandle_, false);

	int x = 50;
	int y = 150;
	int pitch = 80;

	//カーソル
	DrawGraph(x - 50, y + selectIndex * pitch, Select, true);

	DrawGraph(x, y+0*pitch, Stage1, true);
	DrawGraph(x, y+1*pitch, Stage2, true);
	DrawGraph(x, y+2*pitch, Stage3, true);
	DrawGraph(x, y+3*pitch, Stage4, true);

	//Back
	DrawGraph(x, y + 4 * pitch, back, true);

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
bool SelectScene::IsTrigger(int key)
{
	return (CheckHitKey (key) == 1) && (prevAllKey[key] == 0);
}