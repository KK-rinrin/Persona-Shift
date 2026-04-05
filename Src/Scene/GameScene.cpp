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
#include "../Lv/StageDesign.h"
#include "../Music/MusicManager.h"
#include "../Manager/ScoreManager.h"

// ポーズメニューの状態（このファイル内で共有）
static int g_pauseMenuIndex = 0;
static bool g_prevUp = false;
static bool g_prevDown = false;
static bool g_prevConfirm = false;
static bool g_prevEsc = false;
static int g_pauseToggleLock = 0;

GameScene::GameScene(int stageNo) : SceneBase()
{
	//	gimmicks_.clear();
	if (stageNo == 0) currentData_ = data0;
	if (stageNo == 1) currentData_ = data1;
	if (stageNo == 2) currentData_ = data2;
	if (stageNo == 3) currentData_ = data3;

}

GameScene::~GameScene(void)
{
}

void GameScene::Init()
{

	progress_ = 0;

	stageIndex_ = 0;

	player_ = new Player();

	player_->Init();
	
	gimmicks_.clear();

	bg_.Init();

	ui_ = new UI(player_);
	ui_->Init();

	Load();

	slowCounter = 0;
	blinkCounter = 0;

	// BGM 読み込み（PATH_MUSIC は Application に定義）
	MusicManager::GetInstance().Init(220); // マスターボリューム
	MusicManager::GetInstance().LoadBGM("mercy", (Application::PATH_MUSIC + "Game_Mercy.wav"));
	MusicManager::GetInstance().LoadBGM("logic", (Application::PATH_MUSIC + "Game_Logic.wav"));
	MusicManager::GetInstance().LoadBGM("slayer", (Application::PATH_MUSIC + "Game_Slayer.wav"));
	MusicManager::GetInstance().LoadBGM("haze", (Application::PATH_MUSIC + "Game_Haze.wav"));

	// シーン開始時に全トラックを同時開始（最初は "mercy" を再生）
	MusicManager::GetInstance().StartSynchronized({ "mercy", "logic", "slayer", "haze" }, "mercy");

	// 現在の人格を保存（以降の更新で変化を検出）
	currentPersonality_ = player_->GetPersonality();

	//一時的な描画領域の作成
	tempScreen = MakeScreen(Application::SCREEN_SIZE_X, Application::SCREEN_SIZE_Y, true);

	// ポーズ状態初期化
	isPause_ = false;
	g_pauseMenuIndex = 0;
	g_prevUp = g_prevDown = g_prevConfirm = g_prevEsc = false;

}

void GameScene::Load(void)
{
	player_->Load();
	for (auto& gimmick : gimmicks_)
	{
		gimmick->Load();
	}
	bg_.Load();
	ui_->Load();
}

void GameScene::Update(void)
{
	if (isPause_)
	{
		UpdatePauseMenu();
		return;
	}
	else
	{
		// ポーズ開閉の入力（ロック中は無視）
		bool nowOpen = (CheckHitKey(KEY_INPUT_ESCAPE) != 0) || (CheckHitKey(KEY_INPUT_X) != 0);
		if (g_pauseToggleLock > 0)
		{
			g_pauseToggleLock--; // ロックを経過フレームでカウントダウン
		}
		else if (nowOpen)
		{
			// メニュー初期選択
			g_pauseMenuIndex = 0;
			isPause_ = true;

			// ポーズを開いた時点で前フレームのキー状態を現在の状態で埋めておく
			// これによりキーを押しっぱなしにしたまま次フレームで即閉じるのを防ぐ
			g_prevUp = (CheckHitKey(KEY_INPUT_UP) != 0) || (CheckHitKey(KEY_INPUT_W) != 0);
			g_prevDown = (CheckHitKey(KEY_INPUT_DOWN) != 0) || (CheckHitKey(KEY_INPUT_S) != 0);
			g_prevConfirm = (CheckHitKey(KEY_INPUT_RETURN) != 0) || (CheckHitKey(KEY_INPUT_SPACE) != 0);
			g_prevEsc = (CheckHitKey(KEY_INPUT_ESCAPE) != 0) || (CheckHitKey(KEY_INPUT_X) != 0);
		}
	}
	

	//ヒットスロー
	if (slowCounter > 0)
	{
		slowCounter--;
		//5フレームに一度だけ動かす
		if (slowCounter % 5 != 0)
		{
			return;
		}
	}
	//----------------------------------
	if (slowCounter == 0) {
		if (blinkCounter > 0)
		{
			blinkCounter--;

		}
	}
	if (toppaCounter > 0){
		toppaCounter--;
	}



	// 進行度を増やす
	progress_++;

	// 固定出現処理
	if (stageIndex_ < currentData_.size())
	{
		if (progress_ == currentData_[stageIndex_].spawnFrame)
		{
			Gimmicks* g = new Gimmicks();
			g->Init();
			g->Load();
			g->SetGimmick(currentData_[stageIndex_].gimmickType);

			gimmicks_.push_back(g);

			stageIndex_++;
		}
	}

	if (CheckHitKey(KEY_INPUT_C))//デバック用
	{
		SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::CLEAR);
	}

	bg_.Update();

	MusicManager::GetInstance().Update();

	// プレイヤー更新
	player_->Update();

	// プレイヤーの人格が変わったら BGM を切り替える（変化時のみ実行）
	Player::Personality p = player_->GetPersonality();
	if (p != currentPersonality_)
	{
		currentPersonality_ = p;
		switch (p)
		{
		case Player::Personality::Mercy:
			MusicManager::GetInstance().SwitchTo("mercy", 60);
			break;
		case Player::Personality::Logic:
			MusicManager::GetInstance().SwitchTo("logic", 60);
			break;
		case Player::Personality::Slayer:
			MusicManager::GetInstance().SwitchTo("slayer", 60);
			break;
		case Player::Personality::Haze:
			MusicManager::GetInstance().SwitchTo("haze", 60);
			break;
		default:
			// デフォルトはミュート
			MusicManager::GetInstance().SwitchTo("", 200);
			break;
		}
	}

	for (auto gimmick : gimmicks_)
	{
		gimmick->Update();
		CollisionCheck(gimmick);
	}

	gimmicks_.erase(
		std::remove_if(gimmicks_.begin(), gimmicks_.end(),
			[](auto& g) { return g->IsBreak(); }),
		gimmicks_.end()
	);


	ui_->Update();

	if (player_->GetHP() == 0)
	{
		SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::GAMEOVER);
	}

	int ProgressMax = currentData_.back().spawnFrame + 200;
	ui_->SetProgress(progress_, ProgressMax);
}

void GameScene::Draw(void)
{	

	//振動
	if (slowCounter > 0)
	{
		player_->SetDamaged(true);
		//描画先のスクリーンを設定
		SetDrawScreen(tempScreen);
	}

	bg_.Draw();

	
	if (toppaCounter > 0)
	{
		int alpha = 200 * toppaCounter / TOPPA_DISP_TIME;
		if (alpha > 200)alpha = 255;
		if (alpha < 0)alpha = 0;

		SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);
		DrawBox(0, 0, Application::SCREEN_SIZE_X, Application::SCREEN_SIZE_Y,
			GetColor(200, 200, 200), true);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	}

	for (auto& g : gimmicks_)
	{
		g->Draw();//全ギミックを更新
	}

	ui_->Draw();


	//振動
	if (slowCounter > 0)
	{
		//描画先スクリーンを再設定
		SetDrawScreen(DX_SCREEN_BACK);
		//0or1
		int shake = (slowCounter / 5) % 2;
		//0or2
		shake *= 2;
		//-1or1
		shake -= 1;
		//-5or5
		shake *= 5;

		DrawGraph(shake, shake, tempScreen, true);

		//slowCounterが減るほど薄くなる
		int alpha = 200 * slowCounter / SLOW_DISP_TIME;
		if (alpha > 200)alpha = 255;
		if (alpha < 0)alpha = 0;

		SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);
		DrawBox(0, 0, Application::SCREEN_SIZE_X, Application::SCREEN_SIZE_Y,
			GetColor(200, 0, 0), true);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}


	//プレイヤー点滅処理
	if (blinkCounter > 0) {
	//BLINK_INTERVAL間隔でON/OFFを切り替える
	if ((blinkCounter / BLINK_INTERVAL) % 2 == 0)
	{
		player_->Draw();
	}
	else
	{
		//描画しない
	}
	if (blinkCounter <= BLINK_DISP_TIME - 60)
		player_->SetDamaged(false);
	}
	else
	{
		//通常時は普通に描画
		player_->Draw();
	}

	if (isPause_)
		DrawPauseMenu();
}

void GameScene::Delete(void)
{
	MusicManager::GetInstance().StopAll();

	bg_.Delete();
	player_->Delete();
	delete player_;

	for (auto& gimmick : gimmicks_)
	{
		gimmick->Delete();
		delete gimmick;
	}

	ui_->Delete();
	delete ui_;

	DeleteGraph(tempScreen);
}

void GameScene::CheckGimmicks(Gimmicks* gimmick)
{
	// ゴールに当たったときの処理
	if (gimmick->GetType() == Gimmicks::Type::Goal)
	{
		// ゴール処理
		SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::CLEAR);
		return;
	}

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
			GimmickToppa(gimmick);
		}
		else if (gimmick->GetType() == Gimmicks::Type::Grandma)
		{
			GimmickToppa(gimmick);
		}
		else if (gimmick->GetType() == Gimmicks::Type::Bully)
		{
			GimmickToppa(gimmick);
		}
		else
		{
			GimmickFail(1);

		}
	}
	else if (player_->GetPersonality() == Player::Personality::Logic)
	{
		if (gimmick->GetType() == Gimmicks::Type::Box)
		{
			GimmickToppa(gimmick);
		}
		else if (gimmick->GetType() == Gimmicks::Type::Box2)
		{
			GimmickToppa(gimmick);
		}
		else
		{
			GimmickFail(1);

		}
	}
	else if (player_->GetPersonality() == Player::Personality::Slayer)
	{
		if (gimmick->GetType() == Gimmicks::Type::Wall)
		{
			GimmickToppa(gimmick);
		}
		else if (gimmick->GetType() == Gimmicks::Type::Bully)
		{
			GimmickToppa(gimmick);
		}
		else
		{
			GimmickFail(1);

		}
	}
	else if (player_->GetPersonality() == Player::Personality::Haze)
	{
		if (gimmick->GetType() == Gimmicks::Type::Hallucination)
		{
			GimmickToppa(gimmick);
		}
		else if (gimmick->GetType() == Gimmicks::Type::Women)
		{
			GimmickToppa(gimmick);
		}
		else
		{
			GimmickFail(1);
		}
	}

	// ギミックを通過後、また判定されないようにする処理
	gimmick->Passed();

}

void GameScene::GimmickToppa(Gimmicks* gimmick)
{
	gimmick->Toppa();
	toppaCounter = TOPPA_DISP_TIME;

	// 既存の順序を保持：回復判定を（増加前のコンボで）行ってからコンボ増加
	ComboHPGainCheck();

	// コンボを ScoreManager に任せて増加・スコア加算させる
	ScoreManager::GetInstance().IncrementCombo();

	// UI は視覚表示のみ。最新の数値を ScoreManager から取得して通知
	int addScore = ScoreManager::GetInstance().GetAddScore();
	ui_->StartCombo(ScoreManager::GetInstance().GetCombo(), addScore);
}

void GameScene::GimmickFail(int subHP)
{
	// コンボをクリア（スコアはそのまま）
	ScoreManager::GetInstance().ClearCombo();

	player_->DifHP(-subHP);
	//カウンターの値の設定
	slowCounter = SLOW_DISP_TIME;
	blinkCounter = BLINK_DISP_TIME;   //点滅時間(フレーム)
	//UIに通知（視覚的にコンボ非表示にするため0,0を送る）
	ui_->StartCombo(0, 0);
}

void GameScene::ComboHPGainCheck()
{
	// UI にあった combo_ を参照していた箇所を ScoreManager 経由に変更
	if (ScoreManager::GetInstance().GetCombo() == COMBO_PER_RECOVERY)
	{
		player_->DifHP(1);
	}
}

#if 0

void GameScene::SetGimmick(Gimmicks* gimmick)
{
	// 進行度に応じてギミックを設置する処理
	if (progress_ % GIMMICK_INTERVAL == 0)
	{
		int typeIndex = rand() % static_cast<int>(Gimmicks::Type::MAX) + 1;	// None以外のランダムなタイプ
		gimmick->SetGimmick(static_cast<Gimmicks::Type>(typeIndex));
	}
}
#endif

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

#if 0
void GameScene::SetEffect(void)
{
	if (childtoppaCounter > 0) {
		childtoppaCounter--;
	}
	else if (bombtoppaCounter > 0) {
		bombtoppaCounter--;
	}
	else if (walltoppaCounter > 0) {
		walltoppaCounter--;
	}
	else if (hallucinationtoppaCounter > 0) {
		hallucinationtoppaCounter--;
	}


	if (childtoppaCounter > 0)
	{
		//slowCounterが減るほど薄くなる
		int alpha = 200 * childtoppaCounter / TOPPA_DISP_TIME;
		if (alpha > 200)alpha = 255;
		if (alpha < 0)alpha = 0;

		SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);
		DrawBox(0, 0, Application::SCREEN_SIZE_X, Application::SCREEN_SIZE_Y,
			GetColor(0, 200, 0), true);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	}
	else if (bombtoppaCounter > 0)
	{
		//slowCounterが減るほど薄くなる
		int alpha = 200 * bombtoppaCounter / TOPPA_DISP_TIME;
		if (alpha > 200)alpha = 255;
		if (alpha < 0)alpha = 0;

		SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);
		DrawBox(0, 0, Application::SCREEN_SIZE_X, Application::SCREEN_SIZE_Y,
			GetColor(0, 0, 200), true);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	}
	else if (walltoppaCounter > 0)
	{
		int alpha = 200 * walltoppaCounter / TOPPA_DISP_TIME;
		if (alpha > 200)alpha = 255;
		if (alpha < 0)alpha = 0;

		SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);
		DrawBox(0, 0, Application::SCREEN_SIZE_X, Application::SCREEN_SIZE_Y,
		GetColor(200, 200, 0), true);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	}
	else if (hallucinationtoppaCounter > 0)
	{
		int alpha = 200 * hallucinationtoppaCounter / TOPPA_DISP_TIME;
		if (alpha > 200)alpha = 255;
		if (alpha < 0)alpha = 0;

		SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);
		DrawBox(0, 0, Application::SCREEN_SIZE_X, Application::SCREEN_SIZE_Y,
			GetColor(200, 200, 200), true);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	}

}

#endif

void GameScene::UpdatePauseMenu()
{
	// メニュー項目数
	const int menuCount = 3;

	// 現在のキー状態（押しているか）
	bool nowUp = (CheckHitKey(KEY_INPUT_UP) != 0) || (CheckHitKey(KEY_INPUT_W) != 0);
	bool nowDown = (CheckHitKey(KEY_INPUT_DOWN) != 0) || (CheckHitKey(KEY_INPUT_S) != 0);
	bool nowConfirm = (CheckHitKey(KEY_INPUT_RETURN) != 0) || (CheckHitKey(KEY_INPUT_SPACE) != 0);
	bool nowEsc = (CheckHitKey(KEY_INPUT_ESCAPE) != 0 || CheckHitKey(KEY_INPUT_X) != 0);

	// 上キーの立ち上がり
	if (nowUp && !g_prevUp)
	{
		g_pauseMenuIndex--;
		if (g_pauseMenuIndex < 0) g_pauseMenuIndex = 0;
	}

	// 下キーの立ち上がり
	if (nowDown && !g_prevDown)
	{
		g_pauseMenuIndex++;
		if (g_pauseMenuIndex >= menuCount) g_pauseMenuIndex = menuCount - 1;
	}

	// 決定（Enter / Space）
	if (nowConfirm && !g_prevConfirm)
	{
		switch (g_pauseMenuIndex)
		{
		case 0: // 再開 resume
			isPause_ = false;
			g_pauseToggleLock = 10; // 再ポーズ防止の短いロック（フレーム）
			break;
		case 1: // やり直す start over（現在のステージを再読み込み）
			SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::GAME);
			break;
		case 2: // タイトルに戻る back to title
			SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::TITLE);
			break;
		}
	}

	// ESC/X はメニューに関係なく続行
	if ((nowEsc && !g_prevEsc))
	{
		isPause_ = false;
		g_pauseToggleLock = 10; // X押しでも同様にロックを設定
	}

	// 前フレーム状態を更新
	g_prevUp = nowUp;
	g_prevDown = nowDown;
	g_prevConfirm = nowConfirm;
	g_prevEsc = nowEsc;
}

void GameScene::DrawPauseMenu()
{
	// 黒半透明オーバーレイ
	const int overlayAlpha = 160;
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, overlayAlpha);
	DrawBox(0, 0, Application::SCREEN_SIZE_X, Application::SCREEN_SIZE_Y, GetColor(0, 0, 0), true);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	// メニュー基本位置（左揃え）
	const int baseX = 80;
	const int baseY = 120;
	const int lineHeight = 40;

	// 項目テキスト（日本語 + 英語）
	const char* menuItems[3] = {
		"再開 resume",
		"やり直す start over",
		"タイトルに戻る back to title"
	};

	// 描画：選択マークとテキスト
	for (int i = 0; i < 3; ++i)
	{
		int y = baseY + i * lineHeight;
		if (i == g_pauseMenuIndex)
		{
			// 選択マーカー（ASCII の '>'）を左に表示
			DrawString(baseX - 24, y, ">", GetColor(255, 200, 0));
			// 選択中テキストは白
			DrawString(baseX, y, menuItems[i], GetColor(255, 255, 255));
		}
		else
		{
			// 非選択テキストは薄めのグレー
			DrawString(baseX, y, menuItems[i], GetColor(200, 200, 200));
		}
	}

	// ヒント（小さめ）を下部に表示
	const char* hint = "ESC = resume";
	DrawString(16, Application::SCREEN_SIZE_Y - 24, hint, GetColor(180, 180, 180));
}