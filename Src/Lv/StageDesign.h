#pragma once
#include "../Object/Actor/Gimmicks.h"

struct StageData
{
	Gimmicks::Type gimmickType;	// ギミックの種類
	int spawnFrame;		// 出現フレーム
};

// 絶対座標のデータ配列(旧式)
// ※こっちのデータを使う場合は相対座標のデータ配列をコメントアウトすること

//StageData data[] =
//{
//	// --- 基本4人格紹介 ---
//	{ Gimmicks::Type::Child, 100 },          // ユウ
//	{ Gimmicks::Type::Box, 350 },            // カシコ
//	{ Gimmicks::Type::Wall, 600 },           // クルイ
//	{ Gimmicks::Type::Hallucination, 850 },  // ソラ
//
//	// --- もう一周 ---
//	{ Gimmicks::Type::Child, 1200 },
//	{ Gimmicks::Type::Box, 1450 },
//	{ Gimmicks::Type::Wall, 1700 },
//	{ Gimmicks::Type::Hallucination, 1950 },
//
//	// --- 順番崩し ---
//	{ Gimmicks::Type::Box, 2200 },
//	{ Gimmicks::Type::Hallucination, 2400 },
//	{ Gimmicks::Type::Wall, 2600 },
//	{ Gimmicks::Type::Child, 2800 },
//
//	{ Gimmicks::Type::Goal, 3000 }
//};
//
//StageData data1[] =
//{
//	// --- 紹介 ---
//	{ Gimmicks::Type::Child, 200 },
//	{ Gimmicks::Type::Grandma, 450 },
//
//	{ Gimmicks::Type::Box, 700 },
//	{ Gimmicks::Type::Box2, 950 },
//
//	{ Gimmicks::Type::Hallucination, 1200 },
//	{ Gimmicks::Type::Women, 1450 },
//
//	{ Gimmicks::Type::Wall, 1700 },
//	{ Gimmicks::Type::Bully, 1950 },
//
//
//	// --- ここから完全ミックス ---
//
//	{ Gimmicks::Type::Women, 2400 },
//	{ Gimmicks::Type::Child, 2650 },
//	{ Gimmicks::Type::Box2, 2900 },
//	{ Gimmicks::Type::Hallucination, 3150 },
//	{ Gimmicks::Type::Bully, 3400 },
//	{ Gimmicks::Type::Box, 3650 },
//	{ Gimmicks::Type::Grandma, 3900 },
//	{ Gimmicks::Type::Wall, 4150 },
//
//	// 終盤
//	{ Gimmicks::Type::Hallucination, 4500 },
//	{ Gimmicks::Type::Box2, 4750 },
//
//	// ユウ系で締め
//	{ Gimmicks::Type::Child, 5200 },
//
//	{ Gimmicks::Type::Goal, 5600 }
//};
//
//StageData data2[] =
//{
//	{ Gimmicks::Type::Child, 50 },
//	{ Gimmicks::Type::Box2, 200 },
//	{ Gimmicks::Type::Box, 300 },
//	{ Gimmicks::Type::Hallucination, 500 },
//	{ Gimmicks::Type::Hallucination, 700 },
//	{ Gimmicks::Type::Wall, 800 },
//	{ Gimmicks::Type::Bully, 900 },
//	{ Gimmicks::Type::Child, 1100 },
//	{ Gimmicks::Type::Box2, 1500 },
//	{ Gimmicks::Type::Hallucination, 1600 },
//	{ Gimmicks::Type::Women, 1700 },
//	{ Gimmicks::Type::Child, 1900 },
//	{ Gimmicks::Type::Child, 2000 },
//	{ Gimmicks::Type::Grandma, 2100 },
//	{ Gimmicks::Type::Box, 2400 },
//	{ Gimmicks::Type::Wall, 2600 },
//	{ Gimmicks::Type::Bully, 2700 },
//	{ Gimmicks::Type::Grandma, 2800 },
//	{ Gimmicks::Type::Goal, 3000 }
//};

// 相対座標のデータ配列

StageData data_rel[] =
{
	// --- 基本4人格紹介 ---
	{ Gimmicks::Type::Child, 100 },
	{ Gimmicks::Type::Box, 250 },
	{ Gimmicks::Type::Wall, 250 },
	{ Gimmicks::Type::Hallucination, 250 },

	// --- もう一周 ---
	{ Gimmicks::Type::Child, 350 },
	{ Gimmicks::Type::Box, 250 },
	{ Gimmicks::Type::Wall, 250 },
	{ Gimmicks::Type::Hallucination, 250 },

	// --- 順番崩し ---
	{ Gimmicks::Type::Box, 250 },
	{ Gimmicks::Type::Hallucination, 200 },
	{ Gimmicks::Type::Wall, 200 },
	{ Gimmicks::Type::Child, 200 },

	{ Gimmicks::Type::Goal, 200 }
};

StageData data1_rel[] =
{
	// --- 紹介 ---
	{ Gimmicks::Type::Child, 200 },
	{ Gimmicks::Type::Grandma, 250 },

	{ Gimmicks::Type::Box, 250 },
	{ Gimmicks::Type::Box2, 250 },

	{ Gimmicks::Type::Hallucination, 250 },
	{ Gimmicks::Type::Women, 250 },

	{ Gimmicks::Type::Wall, 250 },
	{ Gimmicks::Type::Bully, 250 },

	// --- ここから完全ミックス ---
	{ Gimmicks::Type::Women, 350 },
	{ Gimmicks::Type::Child, 200 },
	{ Gimmicks::Type::Box2, 200 },
	{ Gimmicks::Type::Hallucination, 200 },
	{ Gimmicks::Type::Bully, 200 },
	{ Gimmicks::Type::Box, 200 },
	{ Gimmicks::Type::Grandma, 200 },
	{ Gimmicks::Type::Wall, 200 },

	{ Gimmicks::Type::Hallucination, 250 },
	{ Gimmicks::Type::Box2, 200 },
	{ Gimmicks::Type::Child, 200 },

	{ Gimmicks::Type::Goal, 400 }
};

StageData data2_rel[] =
{
	{ Gimmicks::Type::Child, 50 },
	{ Gimmicks::Type::Box2, 150 },
	{ Gimmicks::Type::Box, 100 },
	{ Gimmicks::Type::Hallucination, 200 },
	{ Gimmicks::Type::Hallucination, 200 },
	{ Gimmicks::Type::Wall, 100 },
	{ Gimmicks::Type::Bully, 100 },
	{ Gimmicks::Type::Child, 200 },
	{ Gimmicks::Type::Box2, 400 },
	{ Gimmicks::Type::Hallucination, 100 },
	{ Gimmicks::Type::Women, 100 },
	{ Gimmicks::Type::Child, 200 },
	{ Gimmicks::Type::Child, 100 },
	{ Gimmicks::Type::Grandma, 100 },
	{ Gimmicks::Type::Box, 300 },
	{ Gimmicks::Type::Wall, 200 },
	{ Gimmicks::Type::Bully, 100 },
	{ Gimmicks::Type::Grandma, 100 },
	{ Gimmicks::Type::Goal, 400 }
};

StageData data3_rel[] =
{
	{ Gimmicks::Type::Wall, 200 },
	{ Gimmicks::Type::Box, 100 },
	{ Gimmicks::Type::Bully, 50 },
	{ Gimmicks::Type::Grandma, 50 },
	{ Gimmicks::Type::Women, 80 },
	{ Gimmicks::Type::Box2, 100 },
	{ Gimmicks::Type::Box, 50 },
	{ Gimmicks::Type::Wall, 70 },
	{ Gimmicks::Type::Child, 50 },
	{ Gimmicks::Type::Grandma, 70 },
	{ Gimmicks::Type::Women, 50 },
	{ Gimmicks::Type::Hallucination, 150 },
	{ Gimmicks::Type::Box2, 50 },
	{ Gimmicks::Type::Wall, 50 },
	{ Gimmicks::Type::Wall, 70 },
	{ Gimmicks::Type::Child, 50 },
	{ Gimmicks::Type::Hallucination, 50 },
	{ Gimmicks::Type::Box2, 50 },
	{ Gimmicks::Type::Child, 150 },
	{ Gimmicks::Type::Hallucination, 70 },
	{ Gimmicks::Type::Child, 200 },
	{ Gimmicks::Type::Wall, 50 },
	{ Gimmicks::Type::Bully, 70 },
	{ Gimmicks::Type::Box, 70 },
	{ Gimmicks::Type::Bully, 150 },
	{ Gimmicks::Type::Women, 100 },
	{ Gimmicks::Type::Hallucination, 50 },
	{ Gimmicks::Type::Bully, 90 },
	{ Gimmicks::Type::Grandma, 80 },
	{ Gimmicks::Type::Goal, 300 }

};

std::vector<StageData>ConvertToAbsolute(const std::vector<StageData>& relData)
{
	std::vector<StageData>result;
	result.reserve(relData.size());

	int sum = 0;
	for (const auto& d : relData)
	{
		sum += d.spawnFrame;
		result.push_back({ d.gimmickType,sum });
	}
	return result;
}

std::vector<StageData> data0 = ConvertToAbsolute(std::vector<StageData>(std::begin(data_rel), std::end(data_rel)));
std::vector<StageData> data1 = ConvertToAbsolute(std::vector<StageData>(std::begin(data1_rel), std::end(data1_rel)));
std::vector<StageData> data2 = ConvertToAbsolute(std::vector<StageData>(std::begin(data2_rel), std::end(data2_rel)));
std::vector<StageData> data3 = ConvertToAbsolute(std::vector<StageData>(std::begin(data3_rel), std::end(data3_rel)));


// ステージ３の没データ

//{ Gimmicks::Type::Child, 100 },
//{ Gimmicks::Type::Grandma, 50 },
//{ Gimmicks::Type::Grandma, 50 },
//{ Gimmicks::Type::Box, 120 },
//{ Gimmicks::Type::Box2, 200 },
//{ Gimmicks::Type::Bully, 200 },
//{ Gimmicks::Type::Child, 250 },
//{ Gimmicks::Type::Women, 150 },
//{ Gimmicks::Type::Wall, 150 },
//{ Gimmicks::Type::Grandma, 150 },
//{ Gimmicks::Type::Bully, 50 },
//{ Gimmicks::Type::Box2, 150 },
//{ Gimmicks::Type::Wall, 200 },
//{ Gimmicks::Type::Hallucination, 130 },
//{ Gimmicks::Type::Women, 50 },
//{ Gimmicks::Type::Hallucination, 50 },
//{ Gimmicks::Type::Hallucination, 50 },
//{ Gimmicks::Type::Child, 200 },
//{ Gimmicks::Type::Child, 50 },
//{ Gimmicks::Type::Grandma, 50 },
//{ Gimmicks::Type::Box, 350 },
//{ Gimmicks::Type::Box, 100 },
//{ Gimmicks::Type::Box2, 200 },
//{ Gimmicks::Type::Box, 50 },
//{ Gimmicks::Type::Hallucination, 150 },
//{ Gimmicks::Type::Wall, 150 },
//{ Gimmicks::Type::Box, 250 },
//{ Gimmicks::Type::Box2, 50 },
//{ Gimmicks::Type::Box2, 50 },
//{ Gimmicks::Type::Box, 50 },
//{ Gimmicks::Type::Wall, 200 },
//{ Gimmicks::Type::Bully, 50 },
//{ Gimmicks::Type::Wall, 50 },
//{ Gimmicks::Type::Hallucination, 50 },
//{ Gimmicks::Type::Grandma, 50 },
//{ Gimmicks::Type::Bully, 100 },
//{ Gimmicks::Type::Grandma, 150 },
//{ Gimmicks::Type::Bully, 50 },
//{ Gimmicks::Type::Child, 100 },
//{ Gimmicks::Type::Wall, 200 },
//{ Gimmicks::Type::Hallucination, 150 },
//{ Gimmicks::Type::Women, 150 },
//{ Gimmicks::Type::Women, 50 },
//{ Gimmicks::Type::Child, 50 },
//{ Gimmicks::Type::Grandma, 200 },
//{ Gimmicks::Type::Box, 80 },
//{ Gimmicks::Type::Child, 150 },