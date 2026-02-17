#pragma once
#include "SceneBase.h"
#include "../Manager/SceneManager.h"
#include "../Manager/InputManager.h"

class TitleScene : public SceneBase
{
	public:

		static constexpr int TITLE_SIZE_WID = 637;   //タイトル画面の縦サイズ
		static constexpr int TITLE_SIZE_HIG = 161;   //タイトル画面の横サイズ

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
	int img;   //タイトル画像のハンドル番号
	int prevAllKey, nowAllKey;
};