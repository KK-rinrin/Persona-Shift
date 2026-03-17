#pragma once
#include "../Object/Actor/Gimmicks.h"
#include "../Object/Actor/Player.h"

struct GimmickData
{
	Gimmicks::Type type;	// ギミックの種類
	Player::Personality personality;	// 対応する人格
};

GimmickData gimmickData[static_cast<int>(Gimmicks::Type::MAX)] =
{
	{ Gimmicks::Type::Child, Player::Personality::Mercy },
	{ Gimmicks::Type::Box, Player::Personality::Logic },
	{ Gimmicks::Type::Wall, Player::Personality::Slayer },
	{ Gimmicks::Type::Hallucination, Player::Personality::Haze },
	{ Gimmicks::Type::Grandma, Player::Personality::Mercy },
	{ Gimmicks::Type::Box2, Player::Personality::Logic },
	{ Gimmicks::Type::Bully, Player::Personality::Slayer },
	{ Gimmicks::Type::Women, Player::Personality::Haze }
};

class StageRandomizer
{
public:
	static constexpr int GOAL = 4700;	// ゴールの出現フレーム

public:
	// ギミックの出現準ランダムだけどちょっとややこしいのでクラス化してまとめたい
	StageRandomizer();
	~StageRandomizer();


};