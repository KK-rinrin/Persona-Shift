#pragma once

class ScoreManager
{
public:
	static ScoreManager& GetInstance();

	void Init();
	void Reset();

	// スコア操作
	void AddScore(int v);
	void SetScore(int v);
	int GetScore() const;

	// コンボ（数値管理）
	// 既存の StartCombo は外部通知向けに残すが、
	// ゲーム処理側は IncrementCombo / ClearCombo を使って下さい。
	void StartCombo(int combo, int addScore);
	void IncrementCombo(); // コンボを1増やし、加点を計算してスコアに反映
	void ClearCombo();
	bool IsComboActive() const;
	int GetCombo() const;
	int GetAddScore() const;

private:
	ScoreManager();
	~ScoreManager();

	int score_ = 0;
	int combo_ = 0;
	int addScore_ = 0;
	bool showCombo_ = false;
};