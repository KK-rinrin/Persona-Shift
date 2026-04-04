#pragma once
#include "SceneBase.h"
#include"../Manager/SceneManager.h"
#include"../Manager/InputManager.h"

class SelectScene : public SceneBase
{
public:
	SelectScene(void);
	~SelectScene(void);
	void Init(void) override;
	void Load(void) override;
	void Update(void) override;
	void Draw(void) override;
	void Delete(void) override;
	bool IsTrigger(int key);

private:
	int bgHandle_;	// ”wŒi‚Ì‰æ‘œƒnƒ“ƒhƒ‹
	int Stage1;
	int Stage2;
	int Stage3;
	int Stage4;
	int Select;
	int back;
	int selectIndex;
	int prevAllKey[256];
	int nowAllKey[256];

};