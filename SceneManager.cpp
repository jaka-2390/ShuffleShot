#include<DxLib.h>
#include"SceneManager.h"
#include"SceneBase.h"
#include"Fader.h"
#include"SceneTitle.h"
#include"Demo.h"
#include"SceneGame.h"
#include"SceneGameClear.h"
#include"SceneGameOver.h"

SceneManager* SceneManager::instance_ = nullptr;


//初期化処理(初回の1度のみ実行される)
SceneManager::SceneManager(void)
{
	sceneID_ = SCENE_ID::NONE;
	nextSceneID_ = SCENE_ID::NONE;
	nowPushSpace = 0;
	oldPushSpace = 0;
	isSceneChanging_ = false;
	fader_ = nullptr;
	scene_ = nullptr;
}

SceneManager::~SceneManager(void)
{

}

bool SceneManager::Init(void)
{
	sceneID_ = SCENE_ID::NONE;
	nextSceneID_ = SCENE_ID::TITLE;
	oldPushSpace = nowPushSpace;
	nowPushSpace = CheckHitKey(KEY_INPUT_SPACE);
	fader_ = new Fader();
	fader_->Init();
	fader_->SetFade(Fader::STATE::FADE_IN);
	isSceneChanging_ = true;
	//インスタンス生成
	DoChangeScene();

	return true;
}

//更新処理
void SceneManager::Update(void)
{

	oldPushSpace = nowPushSpace;
	nowPushSpace = CheckHitKey(KEY_INPUT_SPACE);


	fader_->Update();
	//フェードの状態確認
	if (isSceneChanging_ == true)
	{
		//フェード中
		Fade();
	}
	//フェード終了
	else
	{
		scene_->Update();
	}

}

//描画処理
void SceneManager::Draw(void)
{
	scene_->Draw();
	fader_->Draw();

}

//解放処理(終了時の１度のみ実行)
void SceneManager::Release(void)
{
	ReleaseScene();
	delete fader_;
	fader_ = nullptr;

	delete instance_;               //インスタンスを削除
	instance_ = nullptr;            //インスタンス格納領域を初期化
}

//シーン切り替えを依頼する関数
void SceneManager::ChangeScene(SCENE_ID nextID, bool isToFade)
{
	nextSceneID_ = nextID;


	if (isToFade)
	{
		fader_->SetFade(Fader::STATE::FADE_OUT);
		isSceneChanging_ = true; 
	}
	else
	{
		DoChangeScene();
	}
}

//シーンを切り替える
void SceneManager::DoChangeScene(void)
{
	//現在のシーンの解放
	ReleaseScene();

	sceneID_ = nextSceneID_;

	switch (sceneID_)
	{
	case SCENE_ID::TITLE:
		scene_ = new SceneTitle();
		break;
	case SCENE_ID::DEMO:
		scene_ = new Demo();
		break;
	case SCENE_ID::GAME:
		scene_ = new SceneGame();
		break;
	case SCENE_ID::GAMEOVER:
		scene_ = new SceneGameOver();
		break;
	case SCENE_ID::GAMECLEAR:
		scene_ = new SceneGameClear();
		break;
	}
	//nextSceneID_ = SCENE_ID::NONE;
	scene_->Init();
}

void SceneManager::Fade(void)
{
	//現在のフェード設定を取得
	Fader::STATE fState = fader_->GetState();

	switch (fState)
	{
	case Fader::STATE::FADE_OUT:
		if (fader_->IsEnd() == true)
		{
			//シーン切り替え
			DoChangeScene();

			//フェードで明るくしていく
			fader_->SetFade(Fader::STATE::FADE_IN);
		}
		
		break;

	case Fader::STATE::FADE_IN:
		if (fader_->IsEnd() == true)
		{
			//フェード終了
			fader_->SetFade(Fader::STATE::NONE);

			//シーン切り替えの終了
			isSceneChanging_ = false;
		}


		break;
	}
}
//指定したシーンの解放
void SceneManager::ReleaseScene(void)
{
	if (scene_ != nullptr)
	{
		scene_->Release();
		delete scene_;
		scene_ = nullptr;
	}
}

void SceneManager::CreateInstance(void)
{
	if (instance_ == nullptr)
	{
		instance_ = new SceneManager();
	}
	instance_->Init();
}

SceneManager& SceneManager::GetInstance(void)
{
	return *instance_;
}
