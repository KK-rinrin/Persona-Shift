#include "Player.h"

Player::Player()
{
	HP = 0;
	personality_ = Personality::Mercy;
	for (int i = 0; i < static_cast<int>(Personality::MAX); i++)
	{
		for (int j = 0; j < 4; j++)
		imageHandle_[i][j] = -1;
	}
	animCounter_ = 0;
	animFrame_ = 0;
	isDamaged_ = false;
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
		for (int j = 0; j < 4; j++)
		imageHandle_[i][j] = -1;
	}
}

void Player::Load()
{
	LoadDivGraph("Data/Image/Game/1_mercy_chara.png", 4, 2, 2, 200, 240, imageHandle_[static_cast<int>(Personality::Mercy)]);
	LoadDivGraph("Data/Image/Game/2_logic_chara.png", 4, 2, 2, 200, 240, imageHandle_[static_cast<int>(Personality::Logic)]);
	LoadDivGraph("Data/Image/Game/3_slayer_chara.png", 4, 2, 2, 200, 240, imageHandle_[static_cast<int>(Personality::Slayer)]);
	LoadDivGraph("Data/Image/Game/4_haze_chara.png", 4, 2, 2, 200, 240, imageHandle_[static_cast<int>(Personality::Haze)]);
}

void Player::Update()
{
	ChangePersonality();

	// アニメーションの更新
	animCounter_++;

	// アニメーション更新
	animCounter_++;

	if (!isDamaged_)
	{
		// ---- 通常アニメ ----

		// ダメージ明けならリセット
		if (animFrame_ >= 2)
		{
			animFrame_ = 0;
			animCounter_ = 0;
		}

		if (animCounter_ >= ANIM_INTERVAL)
		{
			animCounter_ = 0;
			animFrame_ = (animFrame_ + 1) % 2;
		}
	}
	else
	{
		// ---- ダメージアニメ ----

		// ダメージ開始直後
		if (animFrame_ < 2)
		{
			animFrame_ = 2;
			animCounter_ = 0;
		}
		// 2 → 3 をスロー
		else if (animFrame_ == 2)
		{
			if (animCounter_ >= ANIM_INTERVAL * DAMAGE_ANIM_SLOW)
			{
				animFrame_ = 3;
				animCounter_ = 0;
			}
		}
		// 3は固定（何もしない）
	}
}

void Player::Draw()
{
	ActorBase::Draw();
	DrawGraph(CHARA_X, CHARA_Y, imageHandle_[static_cast<int>(personality_)][animFrame_], true);
}

void Player::Delete()
{
	for (int i = 0; i < static_cast<int>(Personality::MAX); i++)
		for (int j = 0; j < 4; j++)
			DeleteGraph(imageHandle_[i][j]);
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

void Player::SetPersonality(Personality p)
{
	//クールダウン中なら切り替え不可
	if (isCoolDown(p))return;

	//既に選択済みならクリックできない
	if (personality_ == p)return;

	personality_ = p;

	//切り替えた人格にクールダウンを付与
    coolTime_[static_cast<int>(p)] = COOL_TIME;

}
