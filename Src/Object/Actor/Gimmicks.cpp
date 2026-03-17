#include "Gimmicks.h"
#include "../../Application.h"

Gimmicks::Gimmicks()
{
}

Gimmicks::~Gimmicks()
{
}

void Gimmicks::Init()
{
	ActorBase::Init();
	type_ = Type::None;
	isPassed_ = false;
	isToppa_ = false;
	x = X_START;
}

void Gimmicks::Load()
{
	// ギミックの種類ごとに画像を読み込む
	imageHandle[static_cast<int>(Type::Goal)] = LoadGraph((Application::PATH_IMAGE + "Game/Gimmicks/goal.png").c_str());
	toppaHandle[static_cast<int>(Type::Goal)] = LoadGraph((Application::PATH_IMAGE + "Game/Gimmicks/goal.png").c_str());

	imageHandle[static_cast<int>(Type::Child)] = LoadGraph((Application::PATH_IMAGE + "Game/Gimmicks/child.png").c_str());
	toppaHandle[static_cast<int>(Type::Child)] = LoadGraph((Application::PATH_IMAGE + "Game/Gimmicks/child_happy.png").c_str());

	imageHandle[static_cast<int>(Type::Box)] = LoadGraph((Application::PATH_IMAGE + "Game/Gimmicks/bomb.png").c_str());
	toppaHandle[static_cast<int>(Type::Box)] = LoadGraph((Application::PATH_IMAGE + "Game/Gimmicks/bomb_solved.png").c_str());

	imageHandle[static_cast<int>(Type::Wall)] = LoadGraph((Application::PATH_IMAGE + "Game/Gimmicks/wall.png").c_str());
	toppaHandle[static_cast<int>(Type::Wall)] = LoadGraph((Application::PATH_IMAGE + "Game/Gimmicks/wall_broken.png").c_str());

	imageHandle[static_cast<int>(Type::Hallucination)] = LoadGraph((Application::PATH_IMAGE + "Game/Gimmicks/hallucination.png").c_str());
	toppaHandle[static_cast<int>(Type::Hallucination)] = LoadGraph((Application::PATH_IMAGE + "Game/Gimmicks/hallucination_.png").c_str());

	imageHandle[static_cast<int>(Type::Grandma)] = LoadGraph((Application::PATH_IMAGE + "Game/Gimmicks/grandma.png").c_str());
	toppaHandle[static_cast<int>(Type::Grandma)] = LoadGraph((Application::PATH_IMAGE + "Game/Gimmicks/grandma_smile.png").c_str());

	imageHandle[static_cast<int>(Type::Box2)] = LoadGraph((Application::PATH_IMAGE + "Game/Gimmicks/Box.png").c_str());
	toppaHandle[static_cast<int>(Type::Box2)] = LoadGraph((Application::PATH_IMAGE + "Game/Gimmicks/Box_open.png").c_str());

	imageHandle[static_cast<int>(Type::Bully)] = LoadGraph((Application::PATH_IMAGE + "Game/Gimmicks/bullying.png").c_str());
	toppaHandle[static_cast<int>(Type::Bully)] = LoadGraph((Application::PATH_IMAGE + "Game/Gimmicks/bullying_toppa.png").c_str());

	imageHandle[static_cast<int>(Type::Women)] = LoadGraph((Application::PATH_IMAGE + "Game/Gimmicks/women_talking.png").c_str());
	toppaHandle[static_cast<int>(Type::Women)] = LoadGraph((Application::PATH_IMAGE + "Game/Gimmicks/women_talking_toppa.png").c_str());

}

void Gimmicks::Update()
{
	// ギミックを左に移動させる
	x -= GameScene::MOVE_SPEED;
}

void Gimmicks::Draw()
{
	if (type_ == Type::None)
	{
		return;	// 種類なしなら描画しない
	}

	// ギミックの種類に応じた画像を描画する
	DrawGraph(x, Y,
		isToppa_ ? toppaHandle[static_cast<int>(type_)] : imageHandle[static_cast<int>(type_)]	// 突破後画像かデフォルト画像か
		,true);
}

void Gimmicks::Delete()
{
	for (int i = 0; i < static_cast<int>(Type::MAX); i++)
	{
		DeleteGraph(imageHandle[i]);
		DeleteGraph(toppaHandle[i]);
	}
}

bool Gimmicks::IsBreak()const
{
	return x < -400;
}

void Gimmicks::SetGimmick(Type type)   //ギミックごとの当たり判定
{
	type_ = type;

	switch (type)
	{
	case Type::Child:
		hitSize_ = { 329, 320 };
		break;
	case  Type::Box:
		hitSize_ = { 329,320 };
		break;
	case Type::Wall:
		hitSize_ = { 181,320 };
		break;
	case Type::Hallucination:
		hitSize_ = { 329,320 };
		break;
	case Type::Goal:
		hitSize_ = { 150,320 };
		break;
	case Type::Grandma:
		hitSize_ = { 329,320 };
		break;
	case Type::Box2:
		hitSize_ = { 329,320 };
		break;
	case Type::Bully:
		hitSize_ = { 329,320 };
		break;
	case Type::Women:
		hitSize_ = { 329,320 };
		break;

	}
}

