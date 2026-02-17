#pragma once
#include "ActorBase.h"
class Player;

class Gimmicks : public ActorBase
{
public:
	// ギミックの種類
	enum class Type
	{
		Child,			// 子供（ユウ突破）
		Box,			// 箱（カシコ突破）
		Wall,			// 壁（クルイ突破）
		Hallucination,	// 幻覚（ソラ突破）
		MAX		// ギミック種類総数
	};

public:
	Gimmicks(Player* player);	// コンストラクタ
	~Gimmicks();	// デストラクタ

	void Init() override;	// 初期化
	void Load() override;	// ロード
	void Update() override; // 更新
	void Draw() override;   // 描画
	void Delete() override; // 解放

private:
	int imageHandle[static_cast<int>(Type::MAX)];	// ギミックデフォルト画像ハンドル
	int toppaHandle[static_cast<int>(Type::MAX)];	// ギミック突破後画像ハンドル

};
