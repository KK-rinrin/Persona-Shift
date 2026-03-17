#include "UI.h"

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


}

void UI::Update()
{
	int mx, my;
	GetMousePoint(&mx, &my);

	//左クリックされた瞬間だけ判定
	if ((GetMouseInput() & MOUSE_INPUT_LEFT) != 0)
	{
		for (int i = 0;i < static_cast<int>(Player::Personality::MAX);i++)
		{
			int x = PERX + PER_SPACING * i;
			int y = PERY;

			//UIの当たり判定
			if (mx >= x && mx <= x + PER_WIDTH &&
				my >= y && my <= y + PER_HEIGHT)
			{
				//クリックされた人格をプレイヤーに設定
				player_->SetPersonality(static_cast<Player::Personality>(i));
			}
		}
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

		// selected ? perSelectedHandle_[i] : perHandle_[i],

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
