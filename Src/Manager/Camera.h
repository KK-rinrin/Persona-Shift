#pragma once
#include <DxLib.h>

class Player;

class Camera
{
public:
	// 定数
	// カメラの初期位置
	static constexpr VECTOR DEFAULT_POS = { 0.0f,200.0f,-500.0f };

	// カメラの初期角度
	static constexpr VECTOR DEFAULT_ANGLE = { 0.0f,0.0f,0.0f };

	// 追従対象からカメラへの相対座標
	static constexpr VECTOR FOLLOW_CAMERA_LOCAL_POS = { 0.0f,300.0f,-400.0f };

	// 追従対象から注視点への相対座標
	static constexpr VECTOR FOLLOW_TARGET_LOCAL_POS = { 0.0f,0.0f,150.0f };

	// カメラのクリップ範囲
	static constexpr float VIEW_NEAR = 1.0f;
	static constexpr float VIEW_FAR = 30000.0f;

	// カメラモード
	enum class MODE
	{
		NONE,
		FIXED_POINT,	// 定点カメラ
		FREE,			// フリーカメラ
		FOLLOW,			// 追従カメラ
	};

public:

	// コンストラクタ
	Camera(void);

	// デストラクタ
	~Camera(void);

	// 初期化
	void Init(void);

	// 更新
	void Update(void);

	// 描画前のカメラ設定
	void SetBeforeDraw(void);
	void SetBeforeDrawFixedPoint();
	void SetBeforeDrawFree();
	void SetBeforeDrawFollow();

	// デバッグ用描画
	void DrawDebug(void);

	// 解放
	void Release(void);

	// 座標の取得
	const VECTOR& GetPos(void) const;

	// 角度の取得
	const VECTOR& GetAngle(void) const;

	// 注視点の取得
	const VECTOR& GetTargetPos() const { return targetPos_; }

	// カメラモード変更
	void ChangeMode(MODE mode);

	// 追従対象の設定
	void SetFollow(Player* follow) { follow_ = follow; }

private:

	// 追従対象
	Player* follow_;

	// 注視点
	VECTOR targetPos_;

	// カメラモード
	MODE mode_;

	// カメラの位置
	VECTOR pos_;

	// カメラの角度
	VECTOR angle_;

	// XYZのZX固定移動
	void MoveXZFixed();

	// 角度によるXZ平面の移動
	void MoveXZAngle();

	// 方向回転によるXYZの移動
	void MoveXYZDirection();

	// 方向回転によるXYZの移動（ゲームパッド）
	void MoveXYZDirectionPad();
};
