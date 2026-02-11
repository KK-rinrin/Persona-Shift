#pragma once
#include <string>
#include <DxLib.h>
class AnimationController;

class ActorBase
{
public:
	ActorBase();
	~ActorBase();

	virtual void Init();
	virtual void Load();
	virtual void LoadEnd();
	virtual void Update();
	virtual void Draw();
	virtual void Delete();

protected:

};