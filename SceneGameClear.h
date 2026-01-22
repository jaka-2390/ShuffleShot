//#pragma once
#include"SceneBase.h"

class SceneGameClear : public SceneBase
{
public:

	//メンバー関数
	//-----------------------------------------------------------
	SceneGameClear(void);

	~SceneGameClear(void) override;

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

	int clearImage_;

	int clearbgm_;
	int titleclick_;

};