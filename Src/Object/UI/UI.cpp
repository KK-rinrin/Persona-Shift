#include "UI.h"
#include "../../Scene/GameScene.h"
#include <string>

UI::UI(Player* player)
{
	player_ = player;
}

UI::~UI()
{
}

void UI::Init()
{
}

void UI::Load()
{
	// UI 固有画像
	charHandle_ = LoadGraph("Data/Image/Game/UI/HP_char.png");
	HPHandle_[0] = LoadGraph("Data/Image/Game/UI/heart.png");
	HPHandle_[1] = LoadGraph("Data/Image/Game/UI/heart_break.png");

	perHandle_[static_cast<int>(Player::Personality::Mercy)] =
		LoadGraph("Data/Image/Game/UI/1_mercy.png");
	perHandle_[static_cast<int>(Player::Personality::Logic)] =
		LoadGraph("Data/Image/Game/UI/2_logic.png");
	perHandle_[static_cast<int>(Player::Personality::Slayer)] =
		LoadGraph("Data/Image/Game/UI/3_slayer.png");
	perHandle_[static_cast<int>(Player::Personality::Haze)] =
		LoadGraph("Data/Image/Game/UI/4_haze.png");

	perSelectedHandle_[static_cast<int>(Player::Personality::Mercy)] =
		LoadGraph("Data/Image/Game/UI/1_mercy_select.png");
	perSelectedHandle_[static_cast<int>(Player::Personality::Logic)] =
		LoadGraph("Data/Image/Game/UI/2_logic_select.png");
	perSelectedHandle_[static_cast<int>(Player::Personality::Slayer)] =
		LoadGraph("Data/Image/Game/UI/3_slayer_select.png");
	perSelectedHandle_[static_cast<int>(Player::Personality::Haze)] =
		LoadGraph("Data/Image/Game/UI/4_haze_select.png");

	perSinchokuHandle_[static_cast<int>(Player::Personality::Mercy)] =
		LoadGraph("Data/Image/Game/UI/1_mercy_icon.png");
	perSinchokuHandle_[static_cast<int>(Player::Personality::Logic)] =
		LoadGraph("Data/Image/Game/UI/2_logic_icon.png");
	perSinchokuHandle_[static_cast<int>(Player::Personality::Slayer)] =
		LoadGraph("Data/Image/Game/UI/3_slayer_icon.png");
	perSinchokuHandle_[static_cast<int>(Player::Personality::Haze)] =
		LoadGraph("Data/Image/Game/UI/4_haze_icon.png");

	selectedHandle_ = LoadGraph("Data/Image/Game/UI/selected.png");
	futoHandle_ = LoadGraph("Data/Image/Game/UI/futowaku.png");
	sinchokuHandle_ = LoadGraph("Data/Image/Game/UI/sinchoku_bar.png");

	comboText_ = LoadGraph("Data/Image/Game/UI/combo.png");

	// 数字画像は ScoreRenderer に委譲して読み込む
	ScoreRenderer::GetInstance().Load();
}

void UI::Update()
{
	int mx, my;
	GetMousePoint(&mx, &my);

	// マウスでの人格切替
	if ((GetMouseInput() & MOUSE_INPUT_LEFT) != 0)
	{
		for (int i = 0; i < static_cast<int>(Player::Personality::MAX); i++)
		{
			int x = PERX + PER_SPACING * i;
			int y = PERY;

			if (mx >= x && mx <= x + PER_WIDTH &&
				my >= y && my <= y + PER_HEIGHT)
			{
				player_->SetPersonality(static_cast<Player::Personality>(i));
			}
		}
	}

	// コンボの視覚アニメ更新は UI が行う。ScoreManager がコンボアクティブか確認する
	if (!ScoreManager::GetInstance().IsComboActive()) return;

	comboScale_ += comboScalevel_;
	if (comboScale_ < 1.0f) {
		comboScale_ = 1.0f;
		comboScalevel_ = 0.0f;
	}
}

void UI::Draw()
{
	//進捗バー
	DrawGraph(5, 0, sinchokuHandle_, true);

	// HPUI
	DrawGraph(CHARX, CHARY, charHandle_, true);

	int hp = player_->GetHP();

	for (int i = 0; i < Player::MAX_HP; ++i)
	{
		bool filled = (i >= hp);
		int x = HPX + HP_SPACING * i;

		DrawGraph(
			x,
			HPY,
			HPHandle_[filled],
			true
		);
	}

	// 人格UI
	DrawPersonalityUI();

	// スコア表示
	DrawScore();

	// コンボ表示：ScoreManager から数値を取得
	if (!ScoreManager::GetInstance().IsComboActive()) return;

	int baseX = 700;
	int baseY = 150;

	// COMBO 画像描画（既存のアニメーションを維持）
	int w = 1;
	int h = 1;
	DrawGraph(baseX, baseY, comboText_, true);

	DrawExtendGraph(
		baseX,
		baseY,
		baseX + int(w * comboScale_),
		baseY + int(h * comboScale_),
		comboText_,
		true
	);

	// コンボ数値
	ScoreRenderer::GetInstance().DrawNumberFixed3(
		baseX - int(60 * comboScale_),
		baseY,
		ScoreManager::GetInstance().GetCombo(),
		2,
		0.7f
	);

	// +スコア
	ScoreRenderer::GetInstance().DrawNumberFixed3(
		baseX + 70,
		baseY + 60,
		ScoreManager::GetInstance().GetAddScore(),
		4,
		0.7f
	);
}

void UI::Delete()
{
	DeleteGraph(charHandle_);

	for (int i = 0; i < 2; i++)
	{
		DeleteGraph(HPHandle_[i]);
	}

	for (int i = 0; i < static_cast<int>(Player::Personality::MAX); i++)
	{
		DeleteGraph(perHandle_[i]);
		DeleteGraph(perSelectedHandle_[i]);
		DeleteGraph(perSinchokuHandle_[i]);
	}
	DeleteGraph(selectedHandle_);
	DeleteGraph(futoHandle_);
	DeleteGraph(sinchokuHandle_);

	// 数字画像は ScoreRenderer に委譲して削除
	ScoreRenderer::GetInstance().Delete();
}

void UI::SetProgress(int progress, int maxProgress)
{
	progress_ = progress;
	maxProgress_ = maxProgress;
}

void UI::DrawPersonalityUI()
{
	for (int i = 0; i < static_cast<int>(Player::Personality::MAX); ++i)
	{
		int x = PERX + PER_SPACING * i;
		int y = PERY;

		auto p = static_cast<Player::Personality>(i);		// 人格タグ
		bool selected = (player_->GetPersonality() == p);	// 選択中の人格かどうか

		if (selected)
		{
			DrawGraph(
				x,
				y,
				futoHandle_,
				true
			);
		}

		DrawGraph(
			x,
			y,
			perHandle_[i],
			true
		);

		// クールダウン中ならオーバーレイ
		if (player_->isCoolDown(p))
		{
			int xx = PERX + PER_SPACING * i + 6;
			int yy = PERY + 6;

			float rate = player_->GetCoolRate(p);  // 1.0 → 0.0
			int overlayHeight = static_cast<int>(PER_HEIGHT * rate);

			int overlayTop = y + (PER_HEIGHT - overlayHeight);

			SetDrawBlendMode(DX_BLENDMODE_ALPHA, 180);

			DrawBox(
				xx,
				overlayTop,
				xx + PER_WIDTH,
				yy + PER_HEIGHT,
				GetColor(0, 0, 0),
				TRUE
			);

			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
		}

		if (selected)
		{
			DrawGraph(
				x,
				y,
				selectedHandle_,
				true
			);
		}
		DrawProgressBar(p);
	}
}

void UI::DrawProgressBar(Player::Personality per)
{
	bool selected = (player_->GetPersonality() == per);
	if (selected) {
		//進捗率(0.0～1.0)
		float rate = (float)progress_ / maxProgress_;
		if (rate > 1.0f)rate = 1.0f;

		//進捗バー画像のサイズを取得
		int barW, barH;
		GetGraphSize(sinchokuHandle_, &barW, &barH);

		//バーの左端
		const int BAR_X = 5;
		const int BAR_Y = 0;

		//アイコンサイズ取得
		int iconW, iconH;
		GetGraphSize(perSinchokuHandle_[static_cast<int>(per)], &iconW, &iconH);

		//アイコンの高さ調整(バーの上に重ねる)
		const int ICON_OFFSET_Y = 0;

		//進捗に応じたX座標
		int iconX = BAR_X + (int)((barW - 100) * rate);
		int iconY = BAR_Y + ICON_OFFSET_Y;

		//人格ごとの進捗アイコンを描画
		DrawGraph(
			iconX,
			iconY,
			perSinchokuHandle_[static_cast<int>(per)],
			true
		);
	}
}

void UI::StartCombo(int combo, int addScore)
{
	// ScoreManager に数値を渡す（視覚用に通知）
	ScoreManager::GetInstance().StartCombo(combo, addScore);

	// 視覚アニメの初期化は UI 側で行う
	if (combo <= 0) {
		comboScale_ = 1.0f;
		comboScalevel_ = 0.0f;
		showCombo_ = false;
		return;
	}
	showCombo_ = true;
	comboScale_ = 1.8f;
	comboScalevel_ = -0.05f;
}

void UI::DrawScore()
{
	int screenW, screenH;
	GetScreenState(&screenW, &screenH, nullptr);

	int x = 200;
	int y = screenH - 120;

	// ScoreManager から取得して ScoreRenderer で描画
	int score = ScoreManager::GetInstance().GetScore();
	ScoreRenderer::GetInstance().DrawNumberFixed2(x, y, score, 8, 1.0f);
}

void UI::DrawNumberFixed(int x, int y, int num, int digits, float scale)
{
	// 単純に ScoreRenderer に委譲
	ScoreRenderer::GetInstance().DrawNumberFixed(x, y, num, digits, scale);
}

void UI::DrawNumberFixed2(int x, int y, int num, int digits, float scale)
{
	ScoreRenderer::GetInstance().DrawNumberFixed2(x, y, num, digits, scale);
}