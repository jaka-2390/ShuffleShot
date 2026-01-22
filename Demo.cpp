#include <DxLib.h>
#include"SceneManager.h"
#include "Demo.h"
#include "Application.h"

Demo::Demo(void)
{
}

Demo::~Demo(void)
{
}

bool Demo::Init(void)
{
	setumeiImage_ = LoadGraph("img/setumei.png");
	if (setumeiImage_ == -1)
	{
		return -1;
	}
	modoruImage_ = LoadGraph("img/modoru.png");
	if (modoruImage_ == -1)
	{
		return -1;
	}
	modoru2Image_ = LoadGraph("img/modoru2.png");
	if (modoru2Image_ == -1)
	{
		return -1;
	}

	titleclick_ = LoadSoundMem("sound/titleclick.mp3");

	return false;
}

void Demo::Update(void)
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
		if (MouseX >= 0 && MouseX <= 55 &&
			MouseY >= 0 && MouseY <= 55)
		{
			SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::TITLE, true);
			PlaySoundMem(titleclick_, DX_PLAYTYPE_BACK, true);
		}
	}

}

void Demo::Draw(void)
{
	//DrawExtendGraph(0, 0, 800, 600, setumeiImage_, true);
	DrawGraph(0,0,setumeiImage_, true);
	//DrawGraph(0, 0, modoruImage_, true);

	int MouseX, MouseY;
	// マウス座標を取得して円の座標とします
	GetMousePoint(&MouseX, &MouseY);
	// マウス座標が敵画像の中に入っているか
	if (MouseX >= 0 && MouseX <= 55 &&
		MouseY >= 0 && MouseY <= 55) {
		DrawRotaGraph(30, 30, 1.0f, 0.0f, modoru2Image_, true, false);
	}
	else
	{
		DrawRotaGraph(30, 30, 1.0f, 0.0f, modoruImage_, true, false);
	}
}

void Demo::Release(void)
{
	DeleteGraph(setumeiImage_);
	DeleteGraph(modoruImage_);
	DeleteGraph(modoru2Image_);

	DeleteSoundMem(titleclick_);
}

bool Demo::LoadImages(void)
{
	return false;
}
