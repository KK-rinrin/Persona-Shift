#pragma once
#include "SceneBase.h"
#include <vector>
#include "../Object/BG/BG.h"

class Stage;
class Player;
class Gimmicks;
class UI;

class GameScene : public SceneBase
{
public:
	static constexpr int PROGRESS_MAX = 3000;	// ステージの長さ（フレーム）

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
	int progress_;	// 進行度

	Player* player_;	// プレイヤー
	std::vector<Gimmicks*> gimmicks_;	// ギミックのリスト
	BG bg_;	// 背景
	UI* ui_;	// UI
};
