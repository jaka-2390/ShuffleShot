#include <DxLib.h>
#include <random>
#include "Shot.h"
#include "Application.h"

Shot::Shot(void)
{
	/*cntAnim_ = 0;
	cntsAnim_ = 0;

	speedAnim_ = 0.0f;*/
	cntAnim_ = 0;
	speedAnim_ = 0.0f;
}

Shot::~Shot(void)
{
}

bool Shot::Init(void)
{
	cntAnim_ = 0;
	speedAnim_ = 0.3f;

	LoadDivGraph("img/[SHOOTING_CHAMBER_OPEN] Shotgun_V1.02.png", NUM_ANIM, NUM_ANIM, 1, 160, 32, &gunImages_[0]);

	/*LoadImages();

	cntAnim_ = 0;
	cntsAnim_ = 0;

	speedAnim_ = 0.3f;

	dealer_ = 0;

	fire_ = 0;

	for (int i = 0; i < 6; ++i)
	{
		chamber[i] = 0;
	}

	//srand(GetTickCount64());

	loadBullet();

	spinChamber();

	// HPの設定
	hp_ = 3;*/

	return false;
}

void Shot::Update(void)
{
	if (cntAnim_ <= 48) {
		// アニメーションを停止
		cntAnim_++;
	}
	/*if (dealer_ == 1)
	{
		if (cntAnim_ <= 48) {
			// アニメーションを停止
			cntAnim_++;
		}
	}
	if (fire_ == 1)
	{
		if (cntsAnim_ <= 48) {
			// アニメーションを停止
			cntsAnim_++;
		}
	}

	//マウス左ボタンを押しているとき
	if (GetMouseInput() & MOUSE_INPUT_LEFT) {
		// マウス座標
		int MouseX, MouseY;
		// マウス座標を取得して円の座標とします
		GetMousePoint(&MouseX, &MouseY);
		// マウス座標が敵画像の中に入っているか
		if (MouseX >= 550 && MouseX <= 550 +  100&&
			MouseY >= 150 && MouseY <= 150 + 100) {
			// クリックしたら
			ShotDealer();
		}
		else if (MouseX >= 550 && MouseX <= 550 + 100 &&
			MouseY >= 450 && MouseY <= 450 + 100) {
			ShotMe();
		}
		//gun_->GetSelect();
	}

	if (CheckHitKey(KEY_INPUT_S)) {
		spinChamber();
	}
	if (CheckHitKey(KEY_INPUT_F)) {
		Sleep(2000); // 2秒待つ
		//exit(0);
	}*/

}

void Shot::Draw(void)
{
	

	/*if (hp_ == 3)
	{
		DrawRotaGraph(Application::SCREEN_SIZE_X - 160, 25, 0.2f, 0.0f, lifeImage_, true, false);
	}
	DrawRotaGraph(Application::SCREEN_SIZE_X - 130, 25, 0.2f, 0.0f, lifeImage_, true, false);
	DrawRotaGraph(Application::SCREEN_SIZE_X - 100, 25, 0.2f, 0.0f, lifeImage_, true, false);

	if (dealer_ == 1)
	{
		//int animNum = static_cast<int>(cntsAnim_ * speedAnim_) % NUM_ANIM;

		//DrawRotaGraph(150, 250, 2.0f, 0.0f, gunImages_[animNum], true, false);
		fireDealer();
	}
	
	if (fire_ == 1)
	{
		fireMe();
	}

	/*if (fire_ == 1)
	{
		fire();
	}*/
	
}

void Shot::Release(void)
{
	/*for (int x = 0; x < NUM_ANIM; x++)
	{
		DeleteGraph(gunImages_[x]);

		DeleteGraph(emptyImages_[x]);
	}
	*/
}

void Shot::DrawB(void)
{
	/*int animNum = static_cast<int>(cntAnim_ * speedAnim_) % NUM_ANIM;

	DrawRotaGraph(Application::SCREEN_SIZE_X / 2, 250, 2.0f, 5.0f, gunImages_[animNum], true, false);

	DrawRotaGraph(Application::SCREEN_SIZE_X / 2, 250, 2.0f, 5.0f, muzzleImages_[animNum], true, false);

	DrawRotaGraph(Application::SCREEN_SIZE_X / 2, 250, 2.0f, 5.0f, shellImages_[animNum], true, false);*/
}

//void Shot::ShotDealer(void)
//{
//	dealer_ = 1;
//}
//
//void Shot::ShotMe(void)
//{
//	fire_ = 1;
//}
//
//void Shot::loadBullet(void)
//{
//	// 弾を3つセットする
//	for (int i = 0; i < 3; ++i) {
//		int bullet_position = GetRand(5); // 0から5までの乱数を取得
//		while (chamber[bullet_position] == 1) {
//			bullet_position = GetRand(5); // すでに弾がある場所なら再度乱数を取得
//		}
//		chamber[bullet_position] = 1; // 対応する位置に弾をセット
//	}
//}
//
//void Shot::spinChamber(void)
//{
//	std::random_shuffle(std::begin(chamber), std::end(chamber));
//}
//
//void Shot::fireDealer(void)
//{
//	if (chamber[0] == 1) {
//		//DrawString(0, 0, "Dealer dead!", GetColor(255, 0, 0));
//		Damage();
//		int animNum = static_cast<int>(cntAnim_ * speedAnim_) % NUM_ANIM;
//
//		DrawRotaGraph(Application::SCREEN_SIZE_X / 2, 250, 2.0f, 5.0f, gunImages_[animNum], true, false);
//
//		DrawRotaGraph(Application::SCREEN_SIZE_X / 2, 250, 2.0f, 5.0f, muzzleImages_[animNum], true, false);
//
//		DrawRotaGraph(Application::SCREEN_SIZE_X / 2, 250, 2.0f, 5.0f, shellImages_[animNum], true, false);
//	}
//	else {
//		DrawString(0, 0, "Click... Dealer survived!", GetColor(0, 255, 0));
//		int animNum = static_cast<int>(cntAnim_ * speedAnim_) % NUM_ANIM;
//
//		DrawRotaGraph(Application::SCREEN_SIZE_X / 2, 250, 2.0f, 5.0f, gunImages_[animNum], true, false);
//	}
//	if (cntAnim_ >= 48)
//	{
//		//Sleep(1000);
//		dealer_ = 0;
//	}
//}
//
//void Shot::fireMe(void)
//{
//	if (chamber[0] == 1) {
//		//DrawString(0, 0, "You are dead!", GetColor(255, 0, 0));
//		int animNum = static_cast<int>(cntsAnim_ * speedAnim_) % NUM_ANIM;
//
//		DrawRotaGraph(Application::SCREEN_SIZE_X / 2, 400, 2.0f, 1.5f, gunImages_[animNum], true, false);
//
//		DrawRotaGraph(Application::SCREEN_SIZE_X / 2, 400, 2.0f, 1.5f, muzzleImages_[animNum], true, false);
//
//		DrawRotaGraph(Application::SCREEN_SIZE_X / 2, 400, 2.0f, 1.5f, shellImages_[animNum], true, false);
//	}
//	else {
//		DrawString(0, 0, "Click... You survived!", GetColor(0, 255, 0));
//		if (fire_ == 1) {
//			int animNum = static_cast<int>(cntsAnim_ * speedAnim_) % NUM_ANIM;
//
//			DrawRotaGraph(Application::SCREEN_SIZE_X / 2, 400, 2.0f, 1.5f, gunImages_[animNum], true, false);
//		}
//	}
//	if (cntsAnim_ >= 50)
//	{
//		fire_ = 0;
//	}
//}
//
//void Shot::Damage(void)
//{
//	hp_ -= 1;
//	if (hp_ <= 0)
//	{
//		hp_ = 0;
//		//DrawString(100, 100, "You win", GetColor(255, 0, 0));
//	}
//}
//
//bool Shot::LoadImages(void)
//{
//	LoadDivGraph("img/[SHOOTING_CHAMBER_OPEN] Shotgun_V1.02.png", NUM_ANIM, NUM_ANIM, 1, 160, 32, &gunImages_[0]);
//
//	LoadDivGraph("img/[FULL_MUZZLE_FLASH] Shotgun_V1.02.png", NUM_ANIM, NUM_ANIM, 1, 160, 32, &muzzleImages_[0]);
//
//	LoadDivGraph("img/[SHOOTING_SHELL_02] Shotgun_V1.02.png", NUM_ANIM, NUM_ANIM, 1, 160, 32, &shellImages_[0]);
//
//	LoadDivGraph("img/[EMPTYING] Shotgun_V1.02.png", NUM_ANIM, NUM_ANIM, 1, 160, 32, &emptyImages_[0]);
//
//	lifeImage_ = LoadGraph("img/life.png");
//	if (lifeImage_ == -1)
//	{
//		return -1;
//	}
//
//	return false;
//}
