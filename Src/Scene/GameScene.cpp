#include <cmath>
#include <DxLib.h>
#include "../Manager/InputManager.h"
#include "../Manager/SceneManager.h"
#include "../Object/Actor/Player.h"
#include "../Object/Actor/Gimmicks.h"
#include "../Object/UI/UI.h"
#include "GameScene.h"
#include "../Application.h"
#include "../Utility/AsoUtility.h"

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
	Gimmicks* gimmick1 = new Gimmicks();
	Gimmicks* gimmick2 = new Gimmicks();
	Gimmicks* gimmick3 = new Gimmicks();

	gimmicks_.push_back(gimmick1);
	gimmicks_.push_back(gimmick2);
	gimmicks_.push_back(gimmick3);

	player_->Init();
	for (auto gimmick : gimmicks_)
		{
		gimmick->Init();
	}
	//gimmicks_は空のまま
	gimmicks_.clear();

	bg_.Init();

	ui_ = new UI(player_);
	ui_->Init();

	Load();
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
	// 進行度を増やす
	progress_++;
	if (progress_ > PROGRESS_MAX)
	{
		// ステージクリア処理
		SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::GAMEOVER);
	}
	if (CheckHitKey(KEY_INPUT_C))//デバック用
	{
		SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::GAMEOVER);
	}

	//ギミックの種類を進行度に応じて設定
	if (progress_ % GIMMICK_INTERVAL == 0)
	{
		SpawnGimmick();
	}

	bg_.Update();
	player_->Update();
	for (auto gimmick : gimmicks_)
	{
		gimmick->Update();

		// if (gimmickがプレイヤーと当たったとき)
		CollisionCheck(gimmick);
	}
	gimmicks_.erase(
		std::remove_if(gimmicks_.begin(), gimmicks_.end(),
			[](auto& g) {return g->IsBreak(); })//画面外に出たギミックを後ろへ
		, gimmicks_.end());   //画面外に出たギミックを削除


	ui_->Update();

	if (player_->GetHP() == 0)
	{
		SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::GAMEOVER);

	}
}

void GameScene::Draw(void)
{
	bg_.Draw();

	for (auto&g:gimmicks_)
	{
		g->Draw();//全ギミックを更新
	}
	player_->Draw();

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

void GameScene::CheckGimmicks(Gimmicks* gimmick)
{
	// 通過後なら判定しない
	if (gimmick->GetIsPassed())
	{
		return;
	}

	// ギミックとプレイヤーが当たった時の判定
	if (player_->GetPersonality() == Player::Personality::Mercy)
	{
		if (gimmick->GetType() == Gimmicks::Type::Child)
		{
			// ギミックを突破する処理
			gimmick->Toppa();
		}
		else
		{
			// ギミックを突破失敗処理
			player_->DifHP(-1);
			SceneManager::GetInstance().StartSlowMotion(.03f, 0.2f);
		}
	}
	else if (player_->GetPersonality() == Player::Personality::Logic)
	{
		if (gimmick->GetType() == Gimmicks::Type::Box)
		{
			// ギミックを突破する処理
			gimmick->Toppa();
		}
		else
		{
			// ギミックを突破失敗処理
			player_->DifHP(-1);
			SceneManager::GetInstance().StartSlowMotion(.03f, 0.2f);

		}
	}
	else if (player_->GetPersonality() == Player::Personality::Slayer)
	{
		if (gimmick->GetType() == Gimmicks::Type::Wall)
		{
			// ギミックを突破する処理
			gimmick->Toppa();
		}
		else
		{
			// ギミックを突破失敗処理
			player_->DifHP(-1);
			SceneManager::GetInstance().StartSlowMotion(.03f, 0.2f);

		}
	}
	else if (player_->GetPersonality() == Player::Personality::Haze)
	{
		if (gimmick->GetType() == Gimmicks::Type::Hallucination)
		{
			// ギミックを突破する処理
			gimmick->Toppa();
		}
		else
		{
			// ギミックを突破失敗処理
			player_->DifHP(-1);
			SceneManager::GetInstance().StartSlowMotion(.03f, 0.2f);

		}
	}

	// ギミックを通過後、また判定されないようにする処理
	gimmick->Passed();

}

void GameScene::SetGimmick(Gimmicks* gimmick)
{
	// 進行度に応じてギミックを設置する処理
	if (progress_ % GIMMICK_INTERVAL == 0)
	{
		int typeIndex = rand() % static_cast<int>(Gimmicks::Type::MAX) + 1;	// None以外のランダムなタイプ
		gimmick->SetGimmick(static_cast<Gimmicks::Type>(typeIndex));
	}
}

void GameScene::CollisionCheck(Gimmicks*gimmick)
{
	if (gimmick->GetIsPassed())return;

	//当たり判定を追加
	if (!CollisionCheckRectCenter(gimmick))return;

	//当たった際の処理
	CheckGimmicks(gimmick);
}

bool GameScene::CollisionCheckRectCenter(Gimmicks*gimmick)
{

	//プレイヤーの矩形
	int px = player_->CHARA_X;
	int py = player_->CHARA_Y;
	int pw = 191;
	int ph = 247;

	//ギミックの矩形
	int gx = gimmick->GetPosX();
	int gy = gimmick->GetPosY();
	int gw = gimmick->hitSize_.x;
	int gh = gimmick->hitSize_.y;

	//矩形同士の当たり判定
	return (px<gx + gw &&
		    px + pw>gx &&
		    py<gy + gh &&
		    py + ph>gy);
}

void GameScene::SpawnGimmick(void)
{
	//新しいギミックを生成
	Gimmicks* g = new Gimmicks();
	g->Init();
	g->Load();

	//ランダムな種類を設定(Noneをのぞく1～MAX-1)
	int typeIndex = rand() % static_cast<int>(Gimmicks::Type::MAX) + 1;
	g->SetGimmick(static_cast<Gimmicks::Type>(typeIndex));

	gimmicks_.push_back(g);
}

