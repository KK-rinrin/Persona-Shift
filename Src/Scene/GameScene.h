#pragma once
#include "SceneBase.h"
#include <vector>
#include "../Object/BG/BG.h"
#include "../Object/Actor/Player.h"

class Stage;
class Gimmicks;
class UI;
class StageData;

class GameScene : public SceneBase
{
public:
	static constexpr int MOVE_SPEED = 6;	// 移動速度（px/frame）
	static constexpr int SLOW_DISP_TIME = 60;   //スロー表示する時間(フレーム数)
	static constexpr int BLINK_DISP_TIME = 180;   //キャラクターを点滅させる時間(フレーム)
	static constexpr int BLINK_INTERVAL = 15;   //点滅のON/OFFを切り替える間隔(フレーム)
	static constexpr int TOPPA_DISP_TIME = 30;   //スロー表示する時間(フレーム数)
	
	static constexpr int COMBO_PER_RECOVERY = 10;

public:

	// コンストラクタ
	GameScene(int stageNo);

	// デストラクタ
	~GameScene(void) override;

	void Init(void) override;
	void Load(void) override;
	void Update(void) override;
	void Draw(void) override;
	void Delete(void) override;

private:
	void CheckGimmicks(Gimmicks* gimmick);	// ギミックの判定
	void GimmickToppa(Gimmicks* gimmick);
	void GimmickFail(int subHP);

	void ComboHPGainCheck();

	void SetGimmick(Gimmicks* gimmick);	// ギミックの設置
	void CollisionCheck(Gimmicks* gimmick);
	bool CollisionCheckRectCenter(Gimmicks*gimmick);   //ギミックとプレイヤーの当たり判定
	void SetEffect(void);   //ギミック突破時のエフェクト再生

	void UpdatePauseMenu();
	void DrawPauseMenu();

	int stageIndex_;	// 次に出すギミックのインデックス

	int progress_;	// 進行度
	int slowCounter;   //スロー表示用のカウンター
	int tempScreen;   //画面振動用の一時的な描画領域
	int blinkCounter; //キャラクター点滅用
	int childtoppaCounter;   //子供ギミック突破時のカウンター
	int bombtoppaCounter;    //爆弾ギミック突破用のカウンター
	int walltoppaCounter;    //壁ギミック突破用のカウンター
	int hallucinationtoppaCounter;    //幻覚ギミック突破用のカウンター
	int toppaCounter;

	int combo_; // コンボ数

	Player* player_;	// プレイヤー
	std::vector<Gimmicks*> gimmicks_;	// ギミックのリスト
	std::vector<StageData> currentData_;	// 現在のステージのデータ
	BG bg_;	// 背景
	UI* ui_;	// UI

	// 直前フレームの人格（BGM切替判定用）
	Player::Personality currentPersonality_;

	bool isPause_;
};
