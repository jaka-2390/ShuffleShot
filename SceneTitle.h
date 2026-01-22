//#pragma once
#include "SceneBase.h"

class SceneTitle: public SceneBase
{
public:
	static constexpr int IMAGE_SIZE_X = 218;
	static constexpr int IMAGE_SIZE_Y = 232;

	//メンバー関数
	//-----------------------------------------------------------
	SceneTitle(void);

	~SceneTitle(void) override;


	//初期化処理(初回の1度のみ実行される)
	bool Init(void)override;

	//更新処理
	void Update(void) override;

	//描画処理
	void Draw(void) override;

	//解放処理(終了時の１度のみ実行)
	void Release(void)override;

private:
	//メンバー変数
	//シーンマネージャのポインタ格納領域
	//SceneManager* sceneManager_;

	int cr_;
	int cr2_;

	int titleImage_;

	int titlebgm_;
	int titlehit_;
	int titleclick_;
};