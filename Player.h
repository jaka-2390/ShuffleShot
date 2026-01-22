#pragma once
#include "GameBase.h"

class SceneGame;
//class Item;

class Player : public GameBase
{
public:
	//定数
	static constexpr int GUN_SIZE_X = 96;
	static constexpr int GUN_SIZE_Y = 32;

	//アニメーション数
	static constexpr int NUM_ANIM = 14;

	//メンバー関数
	//-----------------------------------------------------------
	Player(void);

	~Player(void);

	//初期化処理
	bool Init(SceneGame* parent)override;

	//更新処理
	void Update(void);

	//描画処理
	void Draw(void);

	//解放処理
	void Release(void);
	void ReleaseSound(void);

	void Reload(void);

	void Select1(void);
	void Select2(void);
	void ItemUsed(void);

	void ShotDealer(void);

	void ShotMe(void);

	void loadBullet(void);

	void spinChamber(void);

	void fireDealer(void);

	void fireMe(void);

private:

	Shot* shot_;

	//Item* item_;

	SceneGame* sceneGame_;

	int gunImage_;
	int yazirusiImage_;
	
	int tyouseiImage_;

	int gunImages_[NUM_ANIM];

	//GUN_STATE gunState_;

	//アニメーション速度
	float speedAnim_;

	//アニメーションカウンタ
	int cntAnim_;

	int dealer1Image_;

	int gun1Image_;
	int itemImage_;

	int dealerImage_;
	int meImage_;

	int bullets_;
	int zitudan_;
	int kuudan_;

	bool reload_;

	bool select1_;
	bool select2_;

	int gun1Images_[NUM_ANIM];

	int muzzleImages_[NUM_ANIM];

	int shellImages_[NUM_ANIM];

	int emptyImages_[NUM_ANIM];


	int gameclick_;
	int gunshot_;
	int gunempty_;
	int miss_;

	//アニメーションカウンタ
	int cnt2Anim_;
	int cntsAnim_;

	bool dealer_;

	bool fire_;

	int chamber[6];

	int bullet_position;

	// 体力
	int hp_;

	bool item1_;
	bool item2_;

	bool LoadImages(void);


	
};

