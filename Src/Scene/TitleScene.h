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
	void Release(void) override;

private:

	// グリッド線
	Grid* grid_;

	// ステージ
	Stage* stage_;

	// すべてのあくたー
	std::vector<ActorBase*> allActor_;

	// 衝突判定(床)
	void FieldCollision(ActorBase* actor);

	// 衝突判定（壁）
	void WallCollision(ActorBase* actor);
};
