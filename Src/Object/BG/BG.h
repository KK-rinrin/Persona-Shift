#pragma once
#include <DxLib.h>

class BG
{
public:
	static constexpr int GROUND_SPEED = 2;	// 地面の移動速度

	static constexpr int GROUND_WIDTH = 850;	// 地面の幅
	static constexpr int GROUND_Y = 400;	// 地面のY座標

public:
	BG();
	~BG();
	void Init();
	void Load();
	void Update();
	void Draw();
	void Delete();

private:
	// 画像ハンドル
	int BGHandle_;
	int skyHandle_;
	int groundHandle_;

	// 地面の移動に必要な変数
	int ground1X_;	// 地面1のX座標
	int ground2X_;	// 地面2のX座標
	int count_;	// カウンタ
	bool isGround1_;	// 地面1が表示されているか
};