#pragma once
#include "ActorBase.h"
#include "../../Scene/GameScene.h"
#include "../../Common/Vector2.h"

class Player;

class Gimmicks : public ActorBase
{
public:
	static constexpr int Y = 150;	// ギミックのY座標
	static constexpr int X_START = 1300;	// ギミックの初期X座標

	// ギミックの種類
	enum class Type
	{
		None,			// なし
		Goal,			// ゴール位置（ステージクリア）
		Child,			// 子供（ユウ突破）
		Box,			// 箱（カシコ突破）
		Wall,			// 壁（クルイ突破）
		Hallucination,	// 幻覚（ソラ突破）

		Grandma,		// おばあちゃん（ユウ突破）
		Box2,			// 箱2（カシコ突破）
		Bully,			// いじめっ子（クルイ突破）
		Women,			// 女性（ソラ突破）

		MAX				// ギミック種類総数
	};

public:
	Gimmicks();	// コンストラクタ
	~Gimmicks();	// デストラクタ

	void Init() override;	// 初期化
	void Load() override;	// ロード
	void Update() override; // 更新
	void Draw() override;   // 描画
	void Delete() override; // 解放

	void SetGimmick(Type type);	// ギミックの種類の設定

	Type GetType() { return type_; }	// ギミックの種類の取得

	bool GetIsPassed() { return isPassed_; }	// ギミック通過フラグの取得
	void Passed() { isPassed_ = true; }	// ギミック通過フラグの設定
	void Toppa() { isToppa_ = true; isPassed_ = true; }	// ギミック突破フラグの設定

	bool IsBreak() const;   //画面外のギミックの破棄の際に使用
	int GetPosX(void) { return x; }   //ギミックのX座標を求める
	int GetPosY(void) { return Y; }   //ギミックのY座標を求める

	Vector2 hitSize_;   //ギミックごとの当たり判定サイズ


private:
	int imageHandle[static_cast<int>(Type::MAX)];	// ギミックデフォルト画像ハンドル
	int toppaHandle[static_cast<int>(Type::MAX)];	// ギミック突破後画像ハンドル


	Type type_;	// ギミックの種類
	int x;	// ギミックの座標
	bool isPassed_;	// ギミック通過フラグ
	bool isToppa_;	// ギミック突破フラグ（失敗時はfalseのまま）
};
