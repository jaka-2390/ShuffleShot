#include<DxLib.h>
#include"SceneManager.h"
#include "SceneGameClear.h"
#include "Application.h"

SceneGameClear::SceneGameClear(void)
{
}

SceneGameClear::~SceneGameClear(void)
{
}

bool SceneGameClear::Init(void)
{
	cr_ = GetColor(0, 0, 0);

	clearImage_ = LoadGraph("img/gameclear.png");
	if (clearImage_ == -1)
	{
		return -1;
	}


	clearbgm_ = LoadSoundMem("sound/06. 70K.mp3");
	ChangeVolumeSoundMem(130, clearbgm_);
	PlaySoundMem(clearbgm_, DX_PLAYTYPE_LOOP, false);

	titleclick_ = LoadSoundMem("sound/titleclick.mp3");

	return false;
}

void SceneGameClear::Update(void)
{
	if (CheckHitKey(KEY_INPUT_SPACE))
	{
		SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::TITLE, true);
	}
	if (GetMouseInput() & MOUSE_INPUT_LEFT)
	{
		// マウス座標
		int MouseX, MouseY;
		GetMousePoint(&MouseX, &MouseY);
		if (MouseX >= Application::SCREEN_SIZE_X / 2.4 && MouseX <= Application::SCREEN_SIZE_X / 1.7 &&
			MouseY >= Application::SCREEN_SIZE_Y / 1.325 && MouseY <= Application::SCREEN_SIZE_Y / 1.225)
		{
			SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::TITLE, true);
			PlaySoundMem(titleclick_, DX_PLAYTYPE_BACK, true);
		}
	}
}

void SceneGameClear::Draw(void)
{
	//DrawString(0, 0, "Scene : GameClear", 0xffffff);

	DrawExtendGraph(0, 0, 800, 600, clearImage_, true);
	//DrawGraph(0, 0, clearImage_, true);

	int MouseX, MouseY;
	GetMousePoint(&MouseX, &MouseY);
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
	DrawString(Application::SCREEN_SIZE_X / 2.125, Application::SCREEN_SIZE_Y / 1.3, "Title", GetColor(255, 255, 255));

}

void SceneGameClear::Release(void)
{
	DeleteSoundMem(clearbgm_);
	DeleteSoundMem(titleclick_);
}
