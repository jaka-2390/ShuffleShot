#pragma once

class Shot
{
public:

	//アニメーション数
	static constexpr int NUM_ANIM = 14;

	//メンバー関数
	//-----------------------------------------------------------
	Shot(void);

	~Shot(void);

	//初期化処理
	bool Init(void);

	//更新処理
	void Update(void);

	//描画処理
	void Draw(void);

	//解放処理
	void Release(void);

	void DrawB(void);

//	
//	//void ShotDealer(void);
//
//	//void ShotMe(void);
//
//	//void loadBullet(void);
//
//	//void spinChamber(void);
//
//	//void fireDealer(void);
//	//
//	//void fireMe(void);
//
//	//// ダメージを与える
//	//void Damage(void);
//
//
private:
//
//	Gun* gun_;
//
//	//int gunImages_[NUM_ANIM];
//
//	//int muzzleImages_[NUM_ANIM];
//
//	//int shellImages_[NUM_ANIM];
//
//	//int emptyImages_[NUM_ANIM];
//
//	//int lifeImage_;
//
//	////アニメーション速度
//	//float speedAnim_;
//
//	////アニメーションカウンタ
//	//int cntAnim_;
//	//int cntsAnim_;
//
//	//int dealer_;
//
//	//int fire_;
//
//	//int chamber[6];
//
//	//// 体力
//	//int hp_;
//
//	// 体力最大値
//	//int hpMax_;
//
//	bool LoadImages(void);
	int cntAnim_;
	int speedAnim_;

	int gunImages_[NUM_ANIM];
	int muzzleImages_[NUM_ANIM];
	int shellImages_[NUM_ANIM];

};

