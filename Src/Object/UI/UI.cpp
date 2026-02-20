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

}

void UI::Update()
{
}

void UI::Draw()
{

	// HPUI
	DrawGraph(CHARX, CHARY, charHandle_, true);

	int hp = player_->GetHP();

	for (int i = 0; i < Player::MAX_HP; ++i)
	{
		bool filled = (i < hp);
		int x = HPX + HP_SPACING * (Player::MAX_HP - 1 - i);

		DrawGraph(
			x,
			HPY,
			HPHandle_[filled],
			true
		);
	}

	// 人格UI
	for (int i = 0; i < static_cast<int>(Player::Personality::MAX); ++i)
	{
		int x = PERX + PER_SPACING * i + 6;
		int y = PERY + 6;

		auto p = static_cast<Player::Personality>(i);		// 人格タグ
		bool selected = (player_->GetPersonality() == p);	// 選択中の人格かどうか

		DrawGraph(
			PERX + PER_SPACING * i,
			PERY,
			selected ? perSelectedHandle_[i] : perHandle_[i],
			true
		);

		// クールダウン中ならオーバーレイ
		if (player_->isCoolDown())
		{
			float rate = player_->GetCoolRate();  // 1.0 → 0.0
			int overlayHeight = static_cast<int>(PER_HEIGHT * rate);

			int overlayTop = y + (PER_HEIGHT - overlayHeight);

			SetDrawBlendMode(DX_BLENDMODE_ALPHA, 180);

			DrawBox(
				x,
				overlayTop,               // ← ここが重要
				x + PER_WIDTH,
				y + PER_HEIGHT,
				GetColor(0, 0, 0),
				TRUE
			);

			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
		}
	}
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
	}
}