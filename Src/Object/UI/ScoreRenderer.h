#pragma once
#include <string>

class ScoreRenderer
{
public:
	static ScoreRenderer& GetInstance();

	void Load();   // 画像読み込み（複数回呼ばれても安全）
	void Delete(); // 画像破棄（複数回呼ばれても安全）

	// UI とシーン両方が使える描画ヘルパ
	void DrawNumberFixed(int x, int y, int num, int digits, float scale);
	void DrawNumberFixed2(int x, int y, int num, int digits, float scale);

	// 互換名：上位桁（先頭のゼロ）を表示しない（UI のコンボ/追加スコア用）
	void DrawNumberFixed3(int x, int y, int num, int digits, float scale);

private:
	ScoreRenderer();
	~ScoreRenderer();

	bool loaded_ = false;
	int number_[10];
	int numberGray_ = -1;
};