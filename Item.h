#pragma once
//#include "GameBase.h"

class Item
{
public:
	//定数
	static constexpr int ITEM1_POS_X = 200;
	static constexpr int ITEM1_POS_Y = 500;
	
	static constexpr int ITEM2_POS_X = 500;
	static constexpr int ITEM2_POS_Y = 500;


	//メンバー関数
	//-----------------------------------------------------------
	Item(void);

	~Item(void);

	//初期化処理
	bool Init(void);

	//更新処理
	void Update(void);

	//描画処理
	void Draw(void);

	//解放処理
	void Release(void);

	// 生存判定
	bool IsAlive(void);

	// 生存判定
	void SetAlive(bool alive);
	
	// 生存判定
	bool IsUse1(void);

	// 生存判定
	void SetUse1(bool use);
	
	bool IsUse2(void);

	void SetUse2(bool use);

private:

	bool isAlive_;
	
	bool isUse1_;
	bool isUse2_;

	int item1Image_;

	bool item1_;

	bool use_;

	bool use1_;
	
	int item2Image_;

	bool item2_;

	bool use2_;

	bool LoadImages(void);

};

