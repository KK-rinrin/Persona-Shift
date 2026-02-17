#pragma once
#include <DxLib.h>
#include "../Actor/Player.h"

class UI
{
public:
	static constexpr int HPX = 84;	// HPのX座標
	static constexpr int HPY = 546;	// HPのY座標
	static constexpr int HP_SPACING = 43;	// HPの間隔

	static constexpr int CHARX = 10;	// キャラのX座標
	static constexpr int CHARY = 470;	// キャラのY座標

public:
	UI();
	~UI();
	void Init(Player* player);
	void Load();
	void Update();
	void Draw();
	void Delete();

private:
	Player* player_;	// プレイヤーのポインタ
	int charHandle_;	// 文字の画像ハンドル
	int HPHandle_[2];	// HPハートの画像ハンドル（0:ない、1:ある）

};