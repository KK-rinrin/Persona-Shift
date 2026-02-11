#pragma once
#include "SceneBase.h"

class TitleScene : public SceneBase
{
	public:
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
};