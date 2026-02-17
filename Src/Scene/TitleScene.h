#pragma once
#include "SceneBase.h"
#include "../Manager/SceneManager.h"
#include "../Manager/InputManager.h"

class TitleScene : public SceneBase
{
public:
	static constexpr int BLINK_INTERVAL = 30; // 点滅の間隔

		static constexpr int TITLE_SIZE_WID = 600;   //タイトル画面の縦サイズ
		static constexpr int TITLE_SIZE_HIG = 250;   //タイトル画面の横サイズ

	// コンストラクタ
	TitleScene(void);
	// デストラクタ
	~TitleScene(void) override;
    void Init(void) override;
	void Load(void) override;
	void Update(void) override;
	void Draw(void) override;
	void Delete(void) override;

private:
	// 何か必要ならここにメンバ変数を追加
	int bg_; // 背景
	int logo_; // ロゴ
	int startimg_; // スタートの文字
	int prevAllKey, nowAllKey;

	// 点滅処理用
	int blinkCount_;		// 点滅のカウンタ
	bool isStartVisible_;	// スタートの文字が表示されているか
};