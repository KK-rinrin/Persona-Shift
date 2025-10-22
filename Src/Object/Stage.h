#pragma once
#include <DxLib.h>

class Stage
{
public:
	Stage();
	~Stage();

	void Init();	// 初期化
	void Update();	// 更新
	void Draw();	// 描画
	void Delete();	// 解放

	int GetModelId() { return modelId_; }

private:
	// ステージのモデルID
	int modelId_;

	// ステージモデルの位置
	VECTOR pos_;


};

