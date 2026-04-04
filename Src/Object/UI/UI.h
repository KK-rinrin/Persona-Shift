#pragma once
#include <DxLib.h>
#include "../Actor/Player.h"

class UI
{
public:
	// ここから下はなるべくいじらないでください
	static constexpr int HPX = 130;	// HPのX座標
	static constexpr int HPY = 540;	// HPのY座標
	static constexpr int HP_SPACING = 40;	// HPの間隔

	static constexpr int CHARX = 10;	// 文字のX座標
	static constexpr int CHARY = 470;	// 文字のY座標

	static constexpr int PERX = 417;	// 人格UIのX座標
	static constexpr int PERY = 465;	// 人格UIのY座標

	static constexpr int PER_SPACING = 120;	// 人格UIの間隔

	static constexpr int PER_WIDTH = 112;	// 人格UIの幅
	static constexpr int PER_HEIGHT = 118;	// 人格UIの高さ
	// ここから上はなるべくいじらないでください

public:
	UI(Player* player);
	~UI();
	void Init();
	void Load();
	void Update();
	void Draw();
	void Delete();

	void SetProgress(int progress, int maxProgress);
	int progress_ = 0;
	int maxProgress_ = 1;
	void StartCombo(int combo, int addScore);
	bool showCombo_;
	int addScore_ = 0;
	int combo_=0; // コンボ数
	int score_=0; //スコア
	float comboScale_ = 1.0f;
	float comboScalevel_ = 0.0f;
	void DrawNumberFixed(int x, int y, int num, int digits, float scale);
	void DrawNumberFixed2(int x, int y, int num, int digits, float scale);
	void DrawScore();

private:
	void DrawPersonalityUI();
	void DrawProgressBar(Player::Personality per);

	Player* player_;	// プレイヤーのポインタ
	int charHandle_;	// 文字の画像ハンドル
	int HPHandle_[2];	// HPハートの画像ハンドル（0:ない、1:ある）

	int perHandle_[static_cast<int>(Player::Personality::MAX)];	// 人格UI画像ハンドル
	int perSelectedHandle_[static_cast<int>(Player::Personality::MAX)];	// 選択中の人格UI画像ハンドル
	int selectedHandle_;	// 選択中を示すチェックアイコン
	int futoHandle_; // 選択中を示す太枠
	int sinchokuHandle_;   //進捗バーの画像ハンドル
	int perSinchokuHandle_[static_cast<int>(Player::Personality::MAX)];//進捗バーに表示する人格UI画像ハンドル
	int comboText_;
	int number_[10];
	int numberGray_;
};