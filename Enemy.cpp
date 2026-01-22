#include <DxLib.h>
#include "Enemy.h"
#include "Application.h"
#include "Item.h"
#include "SceneGame.h"
#include <random>

Enemy::Enemy(void)
{
	cntAnim_ = 0;
	cnt1Anim_ = 0;

	speedAnim_ = 0.0f;

	cnt2Anim_ = 0;
	cntsAnim_ = 0;
}

Enemy::~Enemy(void)
{
}

bool Enemy::Init(SceneGame* parent)
{
	item_ = new Item();
	item_->Init();

	sceneGame_ = parent;
	//画像の読み込み
	LoadImages();

	cntAnim_ = 0;
	cnt1Anim_ = 0;

	speedAnim_ = 0.3f;

	select_ = 0;
	select1_ = 0;

	cnt2Anim_ = 0;
	cntsAnim_ = 0;

	speedAnim_ = 0.3f;

	dealer_ = 0;

	fire_ = 0;

	for (int i = 0; i < 6; ++i)
	{
		chamber[i] = 0;
	}

	shot_ = GetRand(2);

	loadBullet();

	spinChamber();


	ChangeVolumeSoundMem(100, gunshot_);
	ChangeVolumeSoundMem(100, gunempty_);

	return false;
}

void Enemy::Update(void)
{
	item_->Update();

	if (cntAnim_ <= 60) {
		// アニメーションを停止
		cntAnim_++;
	}
	if (select_ == 1) 
	{
		if (cnt1Anim_ <= 60) {
			// アニメーションを停止
			cnt1Anim_++;
		}
	}
	select1_ = 1;

	if (select1_ == 1 && cntAnim_>=60)
	{
		//Sleep(1000);
		DrawBox(250, Application::SCREEN_SIZE_Y / 2, 302, Application::SCREEN_SIZE_Y / 2 + 32, 0xffffff, true);
		Select();

	}

	if (dealer_ == 1)
	{
		if (cnt2Anim_ <= 48) {
			// アニメーションを停止
			cnt2Anim_++;
		}
	}
	if (fire_ == 1)
	{
		if (cntsAnim_ <= 48) {
			// アニメーションを停止
			cntsAnim_++;
		}
	}

}

void Enemy::Draw(void)
{
	//item_->Draw();
	DrawString(0, 16, "Dealerのターン", 0xff0000);

	Select1();

	if (select_ == 1)
	{
		DrawGraph(355, 370, dealerImage_, true);
		DrawGraph(355, 460, playerImage_, true);
		if (GetMouseInput() & MOUSE_INPUT_LEFT) {
			// マウス座標
			int MouseX, MouseY;
			// マウス座標を取得して円の座標とします
			GetMousePoint(&MouseX, &MouseY);
			// マウス座標が敵画像の中に入っているか
			if (MouseX >= 550 && MouseX <= 550 + 100 &&
				MouseY >= 150 && MouseY <= 150 + 100) {
				select_ = 0;
			}
			if (MouseX >= 550 && MouseX <= 550 + 100 &&
				MouseY >= 450 && MouseY <= 450 + 100) {
				select_ = 0;
			}
		}

		if (shot_ / 2 == 0)
		{
			DrawRotaGraph(390, 370, 0.25f, 4.7f, yazirusiImage_, true, false);
			DrawGraph(355, 370, dealerImage_, true);
		}
		else
		{
			DrawRotaGraph(405, 500, 0.25f, 1.55f, yazirusiImage_, true, false);
			DrawGraph(355, 460, playerImage_, true);
		}

		if (cnt1Anim_ >= 60)
		{
			select_ = 0;
			Release();
			//shot_;
			if (shot_ / 2 == 0)
			{
				DeleteGraph(yazirusiImage_);
				dealer_ = 1;
				//fireMe();
			}
			else
			{
				DeleteGraph(yazirusiImage_);
				fire_ = 1;
				//fireDealer();
			}
		}
	}

	if (dealer_ == 1)
	{
		fireDealer();
	}

	if (fire_ == 1)
	{
		fireMe();
	}

}

void Enemy::Release(void)
{
	for (int x = 0; x < NUM_ANIM; x++)
	{
		DeleteGraph(gunImages_[x]);
	}

	if (select1_ == 0)
	{
		DeleteGraph(gun1Image_);
		DeleteGraph(itemImage_);
	}

	if (select_ == 0)
	{
		DeleteGraph(dealerImage_);
		DeleteGraph(playerImage_);
	}

}

void Enemy::Select(void)
{
	/*if (item_->IsAlive() == false) 
	{*/
		select_ = 1;
		select1_ = 0;
		Release();
	//}
}

void Enemy::Select1(void)
{
	/*DrawGraph(250, Application::SCREEN_SIZE_Y / 2, gun1Image_, true);
	DrawGraph(550, Application::SCREEN_SIZE_Y / 2, itemImage_, true);*/
}

void Enemy::GetSelect(void)
{
	select_ = 0;
}

void Enemy::ShotDealer(void)
{
	dealer_ = 1;
}

void Enemy::ShotMe(void)
{
	fire_ = 1;
}

void Enemy::loadBullet(void)
{
	// 弾を3つセットする
	for (int i = 0; i < 4; ++i) {
		int bullet_position = GetRand(5); // 0から5までの乱数を取得
		while (chamber[bullet_position] == 1) {
			bullet_position = GetRand(5); // すでに弾がある場所なら再度乱数を取得
		}
		chamber[bullet_position] = 1; // 対応する位置に弾をセット
	}
}

void Enemy::spinChamber(void)
{
	std::random_shuffle(std::begin(chamber), std::end(chamber));
}

void Enemy::fireDealer(void)
{
	if (chamber[0] == 1)
	{
		PlaySoundMem(gunshot_, DX_PLAYTYPE_BACK, false);
		//DrawString(0, 0, "Dealer dead!", GetColor(255, 0, 0));
		
		int animNum = static_cast<int>(cnt2Anim_ * speedAnim_) % NUM_ANIM;

		DrawRotaGraph(Application::SCREEN_SIZE_X / 2, 250, 2.0f, 5.0f, gun1Images_[animNum], true, false);

		DrawRotaGraph(Application::SCREEN_SIZE_X / 2, 250, 2.0f, 5.0f, muzzleImages_[animNum], true, false);

		DrawRotaGraph(Application::SCREEN_SIZE_X / 2, 250, 2.0f, 5.0f, shellImages_[animNum], true, false);
	}
	else
	{
		PlaySoundMem(gunempty_, DX_PLAYTYPE_BACK, false);
		//DrawString(0, 0, "Click... Dealer survived!", GetColor(0, 255, 0));
		int animNum = static_cast<int>(cnt2Anim_ * speedAnim_) % NUM_ANIM;

		DrawRotaGraph(Application::SCREEN_SIZE_X / 2, 250, 2.0f, 5.0f, gun1Images_[animNum], true, false);
		if (select_ != 1)
		{
			if (cnt2Anim_ >= 48)
			{
				Sleep(500);
				dealer_ = 0;
				cnt2Anim_ = 0;
				select_ = 1;
				spinChamber();
				shot_ = GetRand(2);
			}
		}
	}
	if (select_ != 1)
	{
		if (cnt2Anim_ >= 48)
		{
			if (chamber[0] == 1)
			{
				sceneGame_->Edamage(1);
			}

			//Sleep(1000);
			//dealer_ = 0;
			sceneGame_->ChangeGame(SceneGame::GAME_STATE::PLAYERMOVE);
		}
	}
}

void Enemy::fireMe(void)
{
	if (chamber[0] == 1) {
		PlaySoundMem(gunshot_, DX_PLAYTYPE_BACK, false);
		//DrawString(0, 0, "You are dead!", GetColor(255, 0, 0));
		int animNum = static_cast<int>(cntsAnim_ * speedAnim_) % NUM_ANIM;

		DrawRotaGraph(Application::SCREEN_SIZE_X / 2, 400, 2.0f, 1.5f, gun1Images_[animNum], true, false);

		DrawRotaGraph(Application::SCREEN_SIZE_X / 2, 400, 2.0f, 1.5f, muzzleImages_[animNum], true, false);

		DrawRotaGraph(Application::SCREEN_SIZE_X / 2, 400, 2.0f, 1.5f, shellImages_[animNum], true, false);
	}
	else {
		PlaySoundMem(gunempty_, DX_PLAYTYPE_BACK, false);
		//DrawString(0, 0, "Click... You survived!", GetColor(0, 255, 0));
		if (fire_ == 1) {
			int animNum = static_cast<int>(cntsAnim_ * speedAnim_) % NUM_ANIM;

			DrawRotaGraph(Application::SCREEN_SIZE_X / 2, 400, 2.0f, 1.5f, gun1Images_[animNum], true, false);
		}
	}
	if (cntsAnim_ >= 48)
	{
		if (chamber[0] == 1)
		{
			sceneGame_->Pdamage(1);
		}
		Sleep(1000);
		//fire_ = 0;
		sceneGame_->ChangeGame(SceneGame::GAME_STATE::PLAYERMOVE);
	}

}

bool Enemy::LoadImages(void)
{
	LoadDivGraph("img/[RELOAD_SHELL_02] Shotgun_V1.02 - Rreloading_01.png", NUM_ANIM, NUM_ANIM, 1, 128, 32, &gunImages_[0]);

	gun1Image_ = LoadGraph("img/gun1.png");
	if (gun1Image_ == -1)
	{
		return -1;
	}
	itemImage_ = LoadGraph("img/item.png");
	if (itemImage_ == -1)
	{
		return -1;
	}

	yazirusiImage_ = LoadGraph("img/eyazirusi.png");
	if (yazirusiImage_ == -1)
	{
		return -1;
	}

	dealerImage_ = LoadGraph("img/dealer.png");
	if (dealerImage_ == -1)
	{
		return -1;
	}
	playerImage_ = LoadGraph("img/player.png");
	if (playerImage_ == -1)
	{
		return -1;
	}

	LoadDivGraph("img/[SHOOTING_CHAMBER_OPEN] Shotgun_V1.02.png", NUM_ANIM, NUM_ANIM, 1, 160, 32, &gun1Images_[0]);

	LoadDivGraph("img/[FULL_MUZZLE_FLASH] Shotgun_V1.02.png", NUM_ANIM, NUM_ANIM, 1, 160, 32, &muzzleImages_[0]);

	LoadDivGraph("img/[SHOOTING_SHELL_02] Shotgun_V1.02.png", NUM_ANIM, NUM_ANIM, 1, 160, 32, &shellImages_[0]);

	LoadDivGraph("img/[EMPTYING] Shotgun_V1.02.png", NUM_ANIM, NUM_ANIM, 1, 160, 32, &emptyImages_[0]);


	gunshot_ = LoadSoundMem("sound/gunshot.mp3");
	gunempty_ = LoadSoundMem("sound/gunempty.mp3");

	return false;
}
