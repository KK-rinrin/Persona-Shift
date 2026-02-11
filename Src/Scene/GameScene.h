#pragma once
#include "SceneBase.h"
#include <vector>

class Grid;
class Stage;
class ActorBase;

class TitleScene : public SceneBase
{

public:

	// コンストラクタ
	TitleScene(void);

	// デストラクタ
	~TitleScene(void) override;

	void Init(void) override;
	void Update(void) override;
	void Draw(void) override;
	void Delete(void) override;

private:
	// すべてのあくたー
	std::vector<ActorBase*> allActor_;
};
