#pragma once
#include "ActorBase.h"
class Player;

class Gimmicks : public ActorBase
{
public:
	Gimmicks(Player* player);	// コンストラクタ
	~Gimmicks();	// デストラクタ

	void Init() override;	// 初期化
	void Load() override;	// ロード
	void Update() override; // 更新
	void Draw() override;   // 描画
	void Delete() override; // 解放

private:


};
