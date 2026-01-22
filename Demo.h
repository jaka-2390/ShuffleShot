#pragma once
#include "SceneBase.h"

class Demo : public SceneBase
{
public:
	//定数

	//メンバー関数
	//-----------------------------------------------------------
	Demo(void);
	~Demo(void) override;

	//初期化処理
	bool Init(void) override;

	//更新処理
	void Update(void) override;

	//描画処理
	void Draw(void) override;

	//解放処理
	void Release(void) override;

private:

	bool LoadImages(void);

	int setumeiImage_;
	int modoruImage_;
	int modoru2Image_;

	int titleclick_;

};