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
		LoadGraph("Resources/Image/Game/mercy_chara.png");
	imageHandle_[static_cast<int>(Personality::Logic)] =
		LoadGraph("Resources/Image/Game/logic_chara.png");
	imageHandle_[static_cast<int>(Personality::Slayer)] =
		LoadGraph("Resources/Image/Game/slayer_chara.png");
	imageHandle_[static_cast<int>(Personality::Haze)] =
		LoadGraph("Resources/Image/Game/haze_chara.png");
}

void Player::Update()
{
	ActorBase::Update();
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
