#pragma once
#include "../Object/Actor/Gimmicks.h"

struct StageData
{
	Gimmicks::Type gimmickType;	// ギミックの種類
	int spawnFrame;		// 出現フレーム
};

StageData data[] =
{
	{ Gimmicks::Type::Child, 100 },
	{ Gimmicks::Type::Box, 200 },
	{ Gimmicks::Type::Box, 500 },
	{ Gimmicks::Type::Hallucination, 600 },
	{ Gimmicks::Type::Hallucination, 900 },
	{ Gimmicks::Type::Wall, 1200 },
	{ Gimmicks::Type::Wall, 1400 },
	{ Gimmicks::Type::Child, 1700 },
	{ Gimmicks::Type::Box, 2000 },
	{ Gimmicks::Type::Hallucination, 2300 },
	{ Gimmicks::Type::Child, 2600 },
	{ Gimmicks::Type::Child, 2800 },
	{ Gimmicks::Type::Goal, 3000 }
};

