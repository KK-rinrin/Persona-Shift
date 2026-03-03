#pragma once
#include "../Object/Actor/Gimmicks.h"

struct StageData
{
	Gimmicks::Type gimmickType;	// ギミックの種類
	int spawnFrame;		// 出現フレーム
};

StageData data[] =
{
	{ Gimmicks::Type::Child, 300 },
	{ Gimmicks::Type::Box, 400 },
	{ Gimmicks::Type::Box, 600 },
	{ Gimmicks::Type::Hallucination, 900 },
	{ Gimmicks::Type::Hallucination, 1200 },
	{ Gimmicks::Type::Wall, 1500 },
	{ Gimmicks::Type::Wall, 1800 },
	{ Gimmicks::Type::Child, 2100 },
	{ Gimmicks::Type::Box, 2400 },
	{ Gimmicks::Type::Hallucination, 2700 },
	{ Gimmicks::Type::Child, 3000 },
};