#include<DxLib.h>
#include"Application.h"
#include"SceneManager.h"
#include"SceneTitle.h"


SceneTitle::SceneTitle(void)
{
	titleImage_ = 0;
	
}

SceneTitle::~SceneTitle(void)
{

}

//初期化処理(初回の1度のみ実行される)
bool SceneTitle::Init(void)
{
	cr_ = GetColor(0, 0, 0);
	cr2_ = GetColor(0, 0, 0);

	titleImage_ = LoadGraph("img/title.png");
	if (titleImage_ == -1)
	{
		return -1;
	}

	titlebgm_ = LoadSoundMem("sound/01. Blank Shell.mp3");
	ChangeVolumeSoundMem(130, titlebgm_);
	PlaySoundMem(titlebgm_, DX_PLAYTYPE_LOOP, false);

	titlehit_ = LoadSoundMem("sound/titlehit.mp3");
	titleclick_ = LoadSoundMem("sound/titleclick.mp3");

	return true;
}

//更新処理
void SceneTitle::Update(void)
{
	if (CheckHitKey(KEY_INPUT_SPACE))
	{
		SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::GAME,true);
	}
	//マウス左ボタンを押しているとき
	if (GetMouseInput() & MOUSE_INPUT_LEFT) 
	{
		// マウス座標
		int MouseX, MouseY;
		GetMousePoint(&MouseX, &MouseY);
		if (MouseX >= Application::SCREEN_SIZE_X / 2.4 && MouseX <= Application::SCREEN_SIZE_X / 1.7 &&
			MouseY >= Application::SCREEN_SIZE_Y / 1.635 && MouseY <= Application::SCREEN_SIZE_Y / 1.475)
		{
			SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::DEMO, true);
			PlaySoundMem(titleclick_, DX_PLAYTYPE_BACK, true);
		}

		if (MouseX >= Application::SCREEN_SIZE_X / 2.4 && MouseX <= Application::SCREEN_SIZE_X / 1.7 &&
			MouseY >= Application::SCREEN_SIZE_Y / 1.325 && MouseY <= Application::SCREEN_SIZE_Y / 1.225)
		{
			SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::GAME, true);
			PlaySoundMem(titleclick_, DX_PLAYTYPE_BACK, true);
			StopSoundMem(titlebgm_);
		}
	}
}

//描画処理
void SceneTitle::Draw(void)
{
	//DrawString(0, 0, "Scene : Title", 0xffffff);
	DrawRotaGraph(Application::SCREEN_SIZE_X / 2, Application::SCREEN_SIZE_Y / 3, 1.0f, 0.0f, titleImage_, true, false);

	int MouseX, MouseY;
	GetMousePoint(&MouseX, &MouseY);
	//DrawBox(Application::SCREEN_SIZE_X / 2.4, Application::SCREEN_SIZE_Y / 1.635, Application::SCREEN_SIZE_X / 1.7, Application::SCREEN_SIZE_Y / 1.475, 0xffffff, true);
	if (MouseX >= Application::SCREEN_SIZE_X / 2.4 && MouseX <= Application::SCREEN_SIZE_X / 1.7 &&
		MouseY >= Application::SCREEN_SIZE_Y / 1.635 && MouseY <= Application::SCREEN_SIZE_Y / 1.475)
	{
		cr2_ = GetColor(255, 90, 0);
	}
	else
	{
		cr2_ = GetColor(255, 0, 0);
	}

	DrawOvalAA(Application::SCREEN_SIZE_X / 2, 385, 80, 20, 32, cr2_, true); 
	DrawString(Application::SCREEN_SIZE_X / 2.1, Application::SCREEN_SIZE_Y / 1.6, "HowTo", GetColor(255, 255, 255));


	//DrawBox(Application::SCREEN_SIZE_X / 2.4, Application::SCREEN_SIZE_Y / 1.325, Application::SCREEN_SIZE_X / 1.7, Application::SCREEN_SIZE_Y / 1.225, 0xffffff, true);
	if (MouseX >= Application::SCREEN_SIZE_X / 2.4 && MouseX <= Application::SCREEN_SIZE_X / 1.7 &&
		MouseY >= Application::SCREEN_SIZE_Y / 1.325 && MouseY <= Application::SCREEN_SIZE_Y / 1.225)
	{
		cr_ = GetColor(0, 90, 255);
	}
	else
	{
		cr_ = GetColor(0, 0, 255);
	}

	DrawOvalAA(Application::SCREEN_SIZE_X / 2, 470, 80, 20, 32, cr_, true);
	DrawString(Application::SCREEN_SIZE_X / 2.2, Application::SCREEN_SIZE_Y / 1.3, "GameStart", GetColor(255, 255, 255));

}

//解放処理(終了時の１度のみ実行)
void SceneTitle::Release(void)
{
	DeleteGraph(titleImage_);

	DeleteSoundMem(titlebgm_);
	DeleteSoundMem(titlehit_);
	DeleteSoundMem(titleclick_);
}