#include "ScoreManager.h"

ScoreManager& ScoreManager::GetInstance()
{
	static ScoreManager instance;
	return instance;
}

ScoreManager::ScoreManager()
	: score_(0)
	, combo_(0)
	, addScore_(0)
	, showCombo_(false)
{
}

ScoreManager::~ScoreManager()
{
}

void ScoreManager::Init()
{
	Reset();
}

void ScoreManager::Reset()
{
	score_ = 0;
	ClearCombo();
}

void ScoreManager::AddScore(int v)
{
	score_ += v;
	if (score_ < 0) score_ = 0;
}

void ScoreManager::SetScore(int v)
{
	score_ = v;
	if (score_ < 0) score_ = 0;
}

int ScoreManager::GetScore() const
{
	return score_;
}

void ScoreManager::StartCombo(int combo, int addScore)
{
	// 外部から視覚用に直接値を設定したい場合に使用
	if (combo <= 0) {
		ClearCombo();
		return;
	}
	combo_ = combo;
	addScore_ = addScore;
	showCombo_ = true;
	// StartCombo はスコア加算を行わない（ゲームロジック側で加算する想定）
}

void ScoreManager::IncrementCombo()
{
	// コンボを1増やし、加点を計算してスコアに反映する
	combo_++;
	addScore_ = 100 * combo_; // ベース加点が100のまま維持
	AddScore(addScore_);
	showCombo_ = true;
}

void ScoreManager::ClearCombo()
{
	combo_ = 0;
	addScore_ = 0;
	showCombo_ = false;
}

bool ScoreManager::IsComboActive() const
{
	return showCombo_;
}

int ScoreManager::GetCombo() const
{
	return combo_;
}

int ScoreManager::GetAddScore() const
{
	return addScore_;
}