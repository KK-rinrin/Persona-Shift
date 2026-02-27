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
	static constexpr int PROGRESS_MAX = 5000;	// ステージの長さ（フレーム）
	static constexpr int GIMMICK_INTERVAL = 300;	// ギミックの出現間隔（フレーム）
	static constexpr int MOVE_SPEED = 6;	// 移動速度（px/frame）
	static constexpr int SLOW_DISP_TIME = 60;   //スロー表示する時間(フレーム数)
	static constexpr int BLINK_DISP_TIME = 180;   //キャラクターを点滅させる時間(フレーム)
	static constexpr int BLINK_INTERVAL = 15;   //点滅のON/OFFを切り替える間隔(フレーム)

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
	void CheckGimmicks(Gimmicks* gimmick);	// ギミックの判定
	void SetGimmick(Gimmicks* gimmick);	// ギミックの設置
	void CollisionCheck(Gimmicks* gimmick);
	bool CollisionCheckRectCenter(Gimmicks*gimmick);   //ギミックとプレイヤーの当たり判定
	void SpawnGimmick(void);   //ギミックの生成


	int progress_;	// 進行度
	int slowCounter;   //スロー表示用のカウンター
	int tempScreen;   //画面振動用の一時的な描画領域
	int blinkCounter; //キャラクター点滅用

	Player* player_;	// プレイヤー
	std::vector<Gimmicks*> gimmicks_;	// ギミックのリスト
	BG bg_;	// 背景
	UI* ui_;	// UI
};
