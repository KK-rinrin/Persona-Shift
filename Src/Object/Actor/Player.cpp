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
	for (int p = 0; p < static_cast<int>(Personality::MAX); p++)
	{
		if (coolTime_[p] > 0)
		{
			coolTime_[p]--;
		}
	}

	Personality p = personality_;
	if (CheckHitKey(KEY_INPUT_A))
	{
		p = Personality::Mercy;

	}
	else if (CheckHitKey(KEY_INPUT_S))
	{
		p = Personality::Logic;
	}
	else if (CheckHitKey(KEY_INPUT_D))
	{
		p = Personality::Slayer;
	}
	else if (CheckHitKey(KEY_INPUT_F))
	{
		p = Personality::Haze;
	}
	
	if (p != personality_ && !isCoolDown(p))
	{
		personality_ = p;
		coolTime_[static_cast<int>(p)] = COOL_TIME;
	}
}
