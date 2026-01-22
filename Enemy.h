#pragma once
#include "GameBase.h"

class Item;
class SceneGame;

class Enemy : public GameBase
{
public:
	//定数
	static constexpr int GUN_SIZE_X = 96;
	static constexpr int GUN_SIZE_Y = 32;

	//アニメーション数
	static constexpr int NUM_ANIM = 14;


	//メンバー関数
	//-----------------------------------------------------------
	Enemy(void);

	~Enemy(void);

	//初期化処理
	bool Init(SceneGame* parent);

	//更新処理
	void Update(void);

	//描画処理
	void Draw(void);

	//解放処理
	void Release(void);

	void Select(void);
	void Select1(void);

	void GetSelect(void);

	void ShotDealer(void);

	void ShotMe(void);

	void loadBullet(void);

	void spinChamber(void);

	void fireDealer(void);

	void fireMe(void);

private:

	Item* item_;
	SceneGame* sceneGame_;

	int gunImage_;

	int gunImages_[NUM_ANIM];

	//アニメーション速度
	float speedAnim_;

	//アニメーションカウンタ
	int cntAnim_;
	int cnt1Anim_;

	int dealer1Image_;

	int gun1Image_;
	int itemImage_;

	int dealerImage_;
	int playerImage_;

	int select_;
	int select1_;

	int gun1Images_[NUM_ANIM];

	int muzzleImages_[NUM_ANIM];

	int shellImages_[NUM_ANIM];

	int emptyImages_[NUM_ANIM];
	
	int yazirusiImage_;


	int gunshot_;
	int gunempty_;

	//アニメーションカウンタ
	int cnt2Anim_;
	int cntsAnim_;

	int dealer_;

	int fire_;

	int chamber[6];

	// 体力
	int hp_;

	int shot_;

	bool LoadImages(void);




};

