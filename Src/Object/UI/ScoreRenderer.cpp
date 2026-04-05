#include "ScoreRenderer.h"
#include <DxLib.h>
#include <string>

ScoreRenderer& ScoreRenderer::GetInstance()
{
	static ScoreRenderer inst;
	return inst;
}

ScoreRenderer::ScoreRenderer()
	: loaded_(false)
	, numberGray_(-1)
{
	for (int i = 0; i < 10; ++i) number_[i] = -1;
}

ScoreRenderer::~ScoreRenderer()
{
	Delete();
}

void ScoreRenderer::Load()
{
	if (loaded_) return;
	for (int i = 0; i < 10; ++i) {
		number_[i] = LoadGraph(("Data/Image/Game/UI/numbers/" + std::to_string(i) + ".png").c_str());
	}
	numberGray_ = LoadGraph("Data/Image/Game/UI/numbers/0_gray.png");
	loaded_ = true;
}

void ScoreRenderer::Delete()
{
	if (!loaded_) return;
	for (int i = 0; i < 10; ++i) {
		if (number_[i] != -1) {
			DeleteGraph(number_[i]);
			number_[i] = -1;
		}
	}
	if (numberGray_ != -1) {
		DeleteGraph(numberGray_);
		numberGray_ = -1;
	}
	loaded_ = false;
}

void ScoreRenderer::DrawNumberFixed(int x, int y, int num, int digits, float scale)
{
	// 右寄せ (左をゼロ埋め)、先頭のゼロはグレー描画
	std::string s = std::to_string(num);
	while ((int)s.size() < digits) s = "0" + s;

	bool leadingZero = true;
	for (int i = 0; i < digits; ++i) {
		int n = s[i] - '0';
		int handle;
		if (leadingZero && n == 0) {
			handle = numberGray_;
		}
		else {
			handle = number_[n];
			leadingZero = false;
		}
		int w = int(40 * scale);
		int h = int(60 * scale);
		DrawExtendGraph(x, y, x + w, y + h, handle, true);
		x += w;
	}
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

void ScoreRenderer::DrawNumberFixed2(int x, int y, int num, int digits, float scale)
{
	// 小サイズ版：ゼロ埋め＋先頭ゼロはグレー
	std::string s = std::to_string(num);
	while ((int)s.size() < digits) s = "0" + s;

	bool leadingZero = true;
	for (int i = 0; i < digits; ++i) {
		int n = s[i] - '0';
		int handle;
		if (leadingZero && n == 0) {
			handle = numberGray_;
		}
		else {
			handle = number_[n];
			leadingZero = false;
		}
		int w = int(25 * scale);
		int h = int(45 * scale);
		DrawExtendGraph(x, y, x + w, y + h, handle, true);
		x += w;
	}
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

void ScoreRenderer::DrawNumberFixed3(int x, int y, int num, int digits, float scale)
{
	// 右寄せ：上位桁（先頭のゼロ）は描かない（空白）
	// ただし num == 0 の場合は最下位に '0' を表示する
	std::string s = std::to_string(num);

	// clamp to digits (表示桁数を超える場合は下位桁を表示)
	if ((int)s.size() > digits) {
		// 表示桁より大きい場合は末尾の digits 桁を表示
		s = s.substr((int)s.size() - digits);
	}

	int w = int(40 * scale);
	int h = int(60 * scale);

	// 開始 X を右寄せする（左側は空白）
	int startX = x + (digits - (int)s.size()) * w;

	// 特別ケース: num == 0 -> 表示は1桁の '0' を最後の位置に描画
	if (num == 0) {
		int drawX = x + (digits - 1) * w;
		DrawExtendGraph(drawX, y, drawX + w, y + h, number_[0], true);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
		return;
	}

	// 通常は先頭のゼロは描画しない（s はゼロ埋めしない）
	// s はそのまま右寄せで描画
	for (size_t i = 0; i < s.size(); ++i) {
		int n = s[i] - '0';
		int handle = number_[n];
		int drawX = startX + int(i) * w;
		DrawExtendGraph(drawX, y, drawX + w, y + h, handle, true);
	}

	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}