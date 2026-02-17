#include "Gimmicks.h"
#include "../../Application.h"

Gimmicks::Gimmicks(Player* player)
{
}

Gimmicks::~Gimmicks()
{
}

void Gimmicks::Init()
{
	ActorBase::Init();
}

void Gimmicks::Load()
{
	imageHandle[static_cast<int>(Type::Child)] = LoadGraph((Application::PATH_IMAGE + "Game/Gimmicks/child.png").c_str());
	toppaHandle[static_cast<int>(Type::Child)] = LoadGraph((Application::PATH_IMAGE + "Game/Gimmicks/child_happy.png").c_str());

	imageHandle[static_cast<int>(Type::Box)] = LoadGraph((Application::PATH_IMAGE + "Game/Gimmicks/Box.png").c_str());
	toppaHandle[static_cast<int>(Type::Box)] = LoadGraph((Application::PATH_IMAGE + "Game/Gimmicks/Box_open.png").c_str());

	imageHandle[static_cast<int>(Type::Wall)] = LoadGraph((Application::PATH_IMAGE + "Game/Gimmicks/wall.png").c_str());
	toppaHandle[static_cast<int>(Type::Wall)] = LoadGraph((Application::PATH_IMAGE + "Game/Gimmicks/wall_broken.png").c_str());

	imageHandle[static_cast<int>(Type::Hallucination)] = LoadGraph((Application::PATH_IMAGE + "Game/Gimmicks/hallucination.png").c_str());
	toppaHandle[static_cast<int>(Type::Hallucination)] = LoadGraph((Application::PATH_IMAGE + "Game/Gimmicks/hallucination_.png").c_str());
}

void Gimmicks::Update()
{
	ActorBase::Update();
}

void Gimmicks::Draw()
{
	ActorBase::Draw();
}

void Gimmicks::Delete()
{
	for (int i = 0; i < static_cast<int>(Type::MAX); i++)
	{
		DeleteGraph(imageHandle[i]);
		DeleteGraph(toppaHandle[i]);
	}
}