#pragma once
#include "SceneBase.h"
#include <vector>

class Grid;
class Stage;
class ActorBase;

class GameScene : public SceneBase
{

public:

	// コンストラクタ
	GameScene(void);

	// デストラクタ
	~GameScene(void) override;

	void Init(void) override;
	void Load(void) override;
	void Update(void) override;
	void Draw(void) override;
	void Delete(void) override;

private:
	// すべてのあくたー
	std::vector<ActorBase*> allActor_;
};
