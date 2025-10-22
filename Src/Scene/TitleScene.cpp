#include <cmath>
#include <DxLib.h>
#include "../Manager/InputManager.h"
#include "../Manager/SceneManager.h"
#include "../Manager/Camera.h"
#include "../Object/Grid.h"
#include "../Object/Stage.h"
#include "../Object/Actor/Player.h"
#include "TitleScene.h"
#include "../Object/Actor/Enemy.h"

TitleScene::TitleScene(void) : SceneBase()
{
	grid_ = nullptr;
	stage_ = nullptr;
	allActor_.clear();
}

TitleScene::~TitleScene(void)
{
}

void TitleScene::Init(void)
{
	// グリッド初期化
	grid_ = new Grid();
	grid_->Init();

	// ステージ初期化
	stage_ = new Stage();
	stage_->Init();

	Player* player = new Player();
	Enemy* enemy = new Enemy(player);

	allActor_.push_back(player);
	allActor_.push_back(enemy);

	for (auto actor : allActor_)
	{
		actor->Init();
	}
	
	// カメラモードの変更
	Camera* camera = SceneManager::GetInstance().GetCamera();
	camera->SetFollow(player);
	camera->ChangeMode(Camera::MODE::FOLLOW);

}

void TitleScene::Update(void)
{
	// グリッド更新
	grid_->Update();

	// ステージ更新
	stage_->Update();

	for (auto actor : allActor_)
	{
		actor->Update();
		if (actor->GetColl())
		{
			FieldCollision(actor);
			WallCollision(actor);
		}
	}
}

void TitleScene::Draw(void)
{
	// グリッド描画
	grid_->Draw();

	// ステージ描画
	stage_->Draw();

	for (auto actor : allActor_)
	{
		actor->Draw();
	}
}

void TitleScene::Release(void)
{
	// グリッド解放
	grid_->Release();
	delete grid_;

	// ステージ解放
	stage_->Delete();
	delete stage_;

	for (auto actor : allActor_)
	{
		actor->Delete();
		delete actor;
	}
}

void TitleScene::FieldCollision(ActorBase* actor)
{
	// ステージとアクターの衝突
	VECTOR actorPos = actor->GetPos();

	// 線分の上座標
	VECTOR topPos = actorPos;
	topPos.y = actorPos.y + 20.0f;
	
	//線分の下座標
	VECTOR downPos = actorPos;
	downPos.y = actorPos.y - 10.0f;

	// ステージのモデルID
	int modelId = stage_->GetModelId();

	// 線分とモデルの衝突判定
	MV1_COLL_RESULT_POLY res =
		MV1CollCheck_Line(modelId, -1, topPos, downPos);

	//  モデルと衝突しているか？
	if (res.HitFlag)
	{
		actor->CollisionStage(res.HitPosition);
	}
}

void TitleScene::WallCollision(ActorBase* actor)
{
	// 移動方向の蓄積用
	VECTOR movePos = { 0.0f,0.0f,0.0f };

	// 座標を取得
	VECTOR pos = actor->GetPos();

	VECTOR startCapsulePos = VAdd(pos, { 0.0f,100.0f,0.0f });
	VECTOR endCapsulePos = VAdd(pos, { 0.0f,-100.0f,0.0f });
	

	// カプセルとステージの当たり判定
	auto hits = MV1CollCheck_Capsule(
		stage_->GetModelId(), -1,
		startCapsulePos,	// カプセル上部
		endCapsulePos,		// カプセル下部
		20.0f				// 半径
	);

	// 衝突したポリゴンすべてを検索
	for (int i = 0; i < hits.HitNum; i++)
	{
		// ポリゴンを一枚に分割
		auto hit = hits.Dim[i];

		// ポリゴン検索を制限(すべて検索すると重いので)
		for (int tryCnt = 0; tryCnt < 10; tryCnt++)
		{
			// 最初の衝突判定で検出した衝突ポリゴン1枚と衝突判定をとる
			int pHit = HitCheck_Capsule_Triangle(
				pos,
				pos,
				20.0f,
				hit.Position[0],
				hit.Position[1],
				hit.Position[2]
			);

			// カプセルとポリゴンが当たっているか？
			if (pHit)
			{
				// 当たっていたので座標をポリゴンの法線方向に移動させる
				movePos = VAdd(movePos, VScale(hit.Normal, 1.0f));

				// カプセル座標も移動させる
				pos = VAdd(pos, VScale(hit.Normal, 1.0f));

				// 複数当たっている可能性があるので再検索
				continue;
			}
		}
	}

	// 検出したポリゴン情報の後始末
	MV1CollResultPolyDimTerminate(hits);

	// 計算した場所にアクターを戻す
	actor->CollisionStage(pos);
}
