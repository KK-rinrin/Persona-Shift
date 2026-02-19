#include "Player.h"

Player::Player()
{
	HP = 0;
	personality_ = Personality::Mercy;
	for (int i = 0; i < static_cast<int>(Personality::MAX); i++)
	{
		imageHandle_[i] = -1;
	}
}

Player::~Player()
{
}

void Player::Init()
{
	ActorBase::Init();
	HP = DEF_HP;
	personality_ = DEF_PERSON;
	for (int i = 0; i < static_cast<int>(Personality::MAX); i++)
	{
		imageHandle_[i] = -1;
	}
}

void Player::Load()
{
	imageHandle_[static_cast<int>(Personality::Mercy)] = 
		LoadGraph("Data/Image/Game/mercy_chara.png");
	imageHandle_[static_cast<int>(Personality::Logic)] =
		LoadGraph("Data/Image/Game/logic_chara.png");
	imageHandle_[static_cast<int>(Personality::Slayer)] =
		LoadGraph("Data/Image/Game/slayer_chara.png");
	imageHandle_[static_cast<int>(Personality::Haze)] =
		LoadGraph("Data/Image/Game/haze_chara.png");
}

void Player::Update()
{
	ChangePersonality();
}

void Player::Draw()
{
	ActorBase::Draw();
	DrawGraph(CHARA_X, CHARA_Y, imageHandle_[static_cast<int>(personality_)], true);
}

void Player::Delete()
{
	for (int i = 0; i < static_cast<int>(Personality::MAX); i++)
	{
		DeleteGraph(imageHandle_[i]);
	}
}

void Player::ChangePersonality()
{
	if (coolTime_ > 0)
	{
		coolTime_--;
		return;
	}

	if (CheckHitKey(KEY_INPUT_H))
	{
		if (personality_ == Personality::Mercy)
		{
			return;
		}
		personality_ = Personality::Mercy;
		coolTime_ = COOL_TIME;

	}
	else if (CheckHitKey(KEY_INPUT_J))
	{
		if (personality_ == Personality::Logic)
		{
			return;
		}
		personality_ = Personality::Logic;
		coolTime_ = COOL_TIME;

	}
	else if (CheckHitKey(KEY_INPUT_K))
	{
		if (personality_ == Personality::Slayer)
		{
			return;
		}
		personality_ = Personality::Slayer;
		coolTime_ = COOL_TIME;

	}
	else if (CheckHitKey(KEY_INPUT_L))
	{
		if (personality_ == Personality::Haze)
		{
			return;
		}
		personality_ = Personality::Haze;
		coolTime_ = COOL_TIME;

	}
}
