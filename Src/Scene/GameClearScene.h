#pragma once
#include "SceneBase.h"
#include "../Manager/SceneManager.h"
#include "../Manager/InputManager.h"

class GameClearScene : public SceneBase
{
public:
	static constexpr int Y_MOVE_MAX = 20; // 上下の移動量の最大値
	static constexpr int INIT_Y = 450; // 初期のY座標

	// コンストラクタ
	GameClearScene(void);
	// デストラクタ
	~GameClearScene(void) override;
	void Init(void) override;
	void Load(void) override;
	void Update(void) override;
	void Draw(void) override;
	void Delete(void) override;

private:
	void DrawScore();

	int bg_; // 背景
	int logo_; // ロゴ
	int startimg_; // クリアの文字
	int scoreChar_; // スコアの文字
	int prevAllKey, nowAllKey;

	int jingleHandle_; // ジングルのハンドル
	bool jinglePlayed_; // ジングルが再生されたかどうかのフラグ

	// 上下に移動
	int moveY_;
	bool isMovingUp_;
};

