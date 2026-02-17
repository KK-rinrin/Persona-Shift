#include "UI.h"

UI::UI()
{
}

UI::~UI()
{
}

void UI::Init(Player* player)
{
	player_ = player;
}

void UI::Load()
{
	charHandle_ = LoadGraph("Resources/Image/Game/UI/HP_char.png");
	HPHandle_[0] = LoadGraph("Resources/Image/Game/UI/heart.png");
	HPHandle_[1] = LoadGraph("Resources/Image/Game/UI/heart_break.png");
}

void UI::Update()
{
}

void UI::Draw()
{
	int hp = max(0, min(player_->GetHP(), Player::MAX_HP));
	for (int i = 0; i < Player::MAX_HP; i++)
	{
		DrawGraph(
			HPX + HP_SPACING * i,
			HPY,
			HPHandle_[hp > i],
			true
		);
	}

}

void UI::Delete()
{
	DeleteGraph(charHandle_);

	for (int i = 0; i < 2; i++)
	{
		DeleteGraph(HPHandle_[i]);
	}
}