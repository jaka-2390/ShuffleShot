#include <DxLib.h>
#include <string>
#include "SceneGame.h"
#include "Player.h"
#include "Shot.h"
#include "Item.h"
#include "Application.h"
#include <random>


Player::Player(void)
{
    cntAnim_ = 0;

    speedAnim_ = 0.0f;


	cnt2Anim_ = 0;
	cntsAnim_ = 0;
}

Player::~Player(void)
{
}

bool Player::Init(SceneGame* parent)
{

	sceneGame_ = parent;
	//画像の読み込み
	LoadImages();

	//アニメーションの状態
	//gunState_ = GUN_STATE::NONE;

	cntAnim_ = 0;

	speedAnim_ = 0.3f;

	bullets_ = GetRand(6) + 2;
	zitudan_ = bullets_ / 2;
	kuudan_ = bullets_ - zitudan_;

	reload_ = false;

	select1_ = false;
	select2_ = false;

	cnt2Anim_ = 0;
	cntsAnim_ = 0;

	speedAnim_ = 0.3f;

	dealer_ = false;

	fire_ = false;

	for (int i = 0; i < 6; ++i)
	{
		chamber[i] = 0;
	}

	//srand(GetTickCount64());

	loadBullet();

	spinChamber();

	// HPの設定
	hp_ = 3;

	item1_ = false;

	/*item_ = new Item();
	item_->Init();*/


	ChangeVolumeSoundMem(100, gunshot_);
	ChangeVolumeSoundMem(150, gunempty_);

	return false;
}

void Player::Update(void)
{
	if (CheckHitKey(KEY_INPUT_K))
	{
		sceneGame_->ChangeGame(SceneGame::GAME_STATE::DEALERMOVE);
	}

	reload_ = true;
	if (reload_ == true)
	{
		if (cntAnim_ <= 60) {
			// アニメーションを停止
			cntAnim_++;
		}
		else
		{
			reload_ = false;
		}
	}
	if (reload_ == false && item1_ == false)
	{
		select1_ = true;
	}

	if (dealer_ == true)
	{
		if (cnt2Anim_ <= 48) {
			// アニメーションを停止
			cnt2Anim_++;
		}
	}
	if (fire_ == true)
	{
		if (cntsAnim_ <= 48) {
			// アニメーションを停止
			cntsAnim_++;
		}
	}

	if (CheckHitKey(KEY_INPUT_S)) {
		spinChamber();
	}

	if (item1_ == true)
	{
		sceneGame_->ItemUpdate();
	}
}

void Player::Draw(void)
{

	DrawString(0, 16, "Playerのターン", 0x00ff00);
	//DrawRotaGraph(400, 220, 0.5f, 0.0f, dealer1Image_, true);	

	if (reload_ == true)
	{
		Reload();
	}
	if (select1_ == true)
	{
		Select1();
	}

	if (item1_ == true)
	{
		//sceneGame_->ItemUse();
		ItemUsed();
	}

	if (select2_ == true)
	{
		Select2();
	}
	
	if (dealer_ == true)
	{
		fireDealer();
	}

	if (fire_ == true)
	{
		fireMe();
	}

}

void Player::Release(void)
{
	for (int x = 0; x < NUM_ANIM; x++)
	{
		DeleteGraph(gunImages_[x]);
	}

	if (select1_ == false)
	{
		DeleteGraph(gunImage_);
		DeleteGraph(gun1Image_);
		DeleteGraph(itemImage_);
	}

	if (select2_ == false)
	{
		DeleteGraph(dealerImage_);
		DeleteGraph(meImage_);
	}


}

void Player::ReleaseSound(void)
{
	DeleteSoundMem(gameclick_);
	DeleteSoundMem(gunshot_);
	DeleteSoundMem(gunempty_);
	DeleteSoundMem(miss_);
}

void Player::Reload(void)
{
	/*int i;
		for (i = 0; i < zitudan_; i++)
		{
			DrawGraph(0 + i * 25, 25, zitudanImage_, true);
		}
		int j;
		for (j = 0; j < kuudan_; j++)
		{
			DrawGraph(100 + j * 25, 25, kuudanImage_, true);
		}*/

	//int animNum = static_cast<int>(cntAnim_ * speedAnim_) % NUM_ANIM;

	//DrawRotaGraph(Application::SCREEN_SIZE_X / 2, Application::SCREEN_SIZE_Y / 2, 2.5f, 0.0f, gunImages_[animNum], true, false);
}

void Player::Select1(void)
{
	int MouseX, MouseY;
	GetMousePoint(&MouseX, &MouseY);
	if (select1_ && !select2_)
	{
		if (MouseX >= 240 && MouseX <= 320 &&
			MouseY >= 290 && MouseY <= 350)
		{
			//大きく描画
			DrawRotaGraph(282, 291, 2.5f, 5.0f, gunImage_, true, false);
		}
		else
		{
			//通常描画
			DrawRotaGraph(280, 300, 2.0f, 5.0f, gunImage_, true, false);
		}

		DrawGraph(250, Application::SCREEN_SIZE_Y / 2, gun1Image_, true);
		DrawGraph(550, Application::SCREEN_SIZE_Y / 2, itemImage_, true);
	}

	/*int MouseX, MouseY;
	GetMousePoint(&MouseX, &MouseY);
	if (!select2_)
	{
		if (MouseX >= 240 && MouseX <= 320 &&
			MouseY >= 290 && MouseY <= 350) {
			DrawRotaGraph(282, 291, 2.5f, 5.0f, gunImage_, true, false);
			DrawGraph(250, Application::SCREEN_SIZE_Y / 2, gun1Image_, true);
		}
	}*/
	//マウス左ボタンを押しているとき
	if (GetMouseInput() & MOUSE_INPUT_LEFT) {
		// マウス座標
		int MouseX, MouseY;
		GetMousePoint(&MouseX, &MouseY);
		if (!select2_)
		{
			if (MouseX >= 240 && MouseX <= 320 &&
				MouseY >= 290 && MouseY <= 350) {
				PlaySoundMem(gameclick_, DX_PLAYTYPE_BACK, true);
				select2_ = true;
				select1_ = false;
				Release();
			}
		}
		if (!select2_)
		{
			if (MouseX >= 550 && MouseX <= 550 + 50 &&
				MouseY >= Application::SCREEN_SIZE_Y / 2 && MouseY <= Application::SCREEN_SIZE_Y / 2 + 100) {
				/*select1_ = false;
				item1_ = true;*/
				DrawRotaGraph(580, 320, 0.4f, 0.0f, tyouseiImage_, true, false);
			}
		}
	}
}

void Player::ItemUsed(void)
{
	int MouseX, MouseY;
	GetMousePoint(&MouseX, &MouseY);
	if (sceneGame_->ItemUse() == true)
	{
		if (chamber[0] == 1)
		{
			DrawString(0, 0, "実弾", GetColor(255, 0, 0));
			//select2_ = true;
			select1_ = true;
			if (GetMouseInput() & MOUSE_INPUT_LEFT) {
				if (MouseX >= 240 && MouseX <= 320 &&
					MouseY >= 290 && MouseY <= 350) {
					select2_ = true;
					select1_ = false;
					Release();
				}
			}
		}
		else if (chamber[0] == 0)
		{
			DrawString(0, 0, "空弾", GetColor(255, 0, 0));
			//select2_ = true;
			select1_ = true;
			if (GetMouseInput() & MOUSE_INPUT_LEFT) {
				if (MouseX >= 240 && MouseX <= 320 &&
					MouseY >= 290 && MouseY <= 350) {
					select2_ = true;
					select1_ = false;
					Release();
				}
			}
		}
	}
}

void Player::Select2(void)
{
	if (select2_)
	{
		DrawRotaGraph(390, 370, 0.5f, 3.15f, yazirusiImage_, true, false);
		DrawGraph(355, 370, dealerImage_, true);
		DrawRotaGraph(405, 500, 0.5f, 0.0f, yazirusiImage_, true, false);
		DrawGraph(375, 470, meImage_, true);
	}

	int MouseX, MouseY;
	GetMousePoint(&MouseX, &MouseY);
	if (select2_)
	{
		if (MouseX >= 350 && MouseX <= 445 &&
			MouseY >= 345 && MouseY <= 410) {
			DrawRotaGraph(390, 370, 0.55f, 3.15f, yazirusiImage_, true, false);
			DrawGraph(355, 370, dealerImage_, true);
		}
		if (MouseX >= 360 && MouseX <= 435 &&
			MouseY >= 460 && MouseY <= 530) {
			DrawRotaGraph(405, 500, 0.55f, 0.0f, yazirusiImage_, true, false);
			DrawGraph(375, 470, meImage_, true);
		}
	}
	if (GetMouseInput() & MOUSE_INPUT_LEFT) {
		// マウス座標
		int MouseX, MouseY;
		// マウス座標を取得して円の座標とします
		GetMousePoint(&MouseX, &MouseY);
		// マウス座標が敵画像の中に入っているか
		if (MouseX >= 350 && MouseX <= 445 &&
			MouseY >= 345 && MouseY <= 410) {
			PlaySoundMem(gameclick_, DX_PLAYTYPE_BACK, true);
			select2_ = false;
			ShotDealer();
		}
		if (MouseX >= 360 && MouseX <= 435 &&
			MouseY >= 460 && MouseY <= 530) {
			PlaySoundMem(gameclick_, DX_PLAYTYPE_BACK, true);
			select2_ = false;
			ShotMe();
		}
	}
}

void Player::ShotDealer(void)
{
	dealer_ = true;
}

void Player::ShotMe(void)
{
	fire_ = true;
}

void Player::loadBullet(void)
{
	// 弾を3つセットする
	for (int i = 0; i < 3; ++i) {
		bullet_position = GetRand(5); // 0から5までの乱数を取得
		while (chamber[bullet_position] == 1) {
			bullet_position = GetRand(5); // すでに弾がある場所なら再度乱数を取得
		}
		chamber[bullet_position] = 1; // 対応する位置に弾をセット
	}
}

void Player::spinChamber(void)
{
	std::random_shuffle(std::begin(chamber), std::end(chamber));
}

void Player::fireDealer(void)
{
	if (chamber[0] == 1) {
		PlaySoundMem(gunshot_, DX_PLAYTYPE_BACK, false);
		//DrawString(0, 0, "Dealer dead!", GetColor(255, 0, 0));
		int animNum = static_cast<int>(cnt2Anim_ * speedAnim_) % NUM_ANIM;

		DrawRotaGraph(Application::SCREEN_SIZE_X / 2, 250, 2.0f, 5.0f, gun1Images_[animNum], true, false);

		DrawRotaGraph(Application::SCREEN_SIZE_X / 2, 250, 2.0f, 5.0f, muzzleImages_[animNum], true, false);

		DrawRotaGraph(Application::SCREEN_SIZE_X / 2, 250, 2.0f, 5.0f, shellImages_[animNum], true, false);

	}
	else {
		PlaySoundMem(gunempty_, DX_PLAYTYPE_BACK, false);
		//DrawString(0, 0, "Click... Dealer survived!", GetColor(0, 255, 0));
		int animNum = static_cast<int>(cnt2Anim_ * speedAnim_) % NUM_ANIM;

		DrawRotaGraph(Application::SCREEN_SIZE_X / 2, 250, 2.0f, 5.0f, gun1Images_[animNum], true, false);

	}
	if (cnt2Anim_ >= 48)
	{
		if (chamber[0] == 1)
		{
			sceneGame_->Edamage(1);
		}
		//Sleep(1000);
		//dealer_ = false;
		sceneGame_->ChangeGame(SceneGame::GAME_STATE::DEALERMOVE);
		ReleaseSound();
	}
	
}

void Player::fireMe(void)
{
	if (chamber[0] == 1) {
		PlaySoundMem(gunshot_, DX_PLAYTYPE_BACK, false);
		//DrawString(0, 0, "You are dead!", GetColor(255, 0, 0));
		int animNum = static_cast<int>(cntsAnim_ * speedAnim_) % NUM_ANIM;

		DrawRotaGraph(Application::SCREEN_SIZE_X / 2, 400, 2.0f, 1.5f, gun1Images_[animNum], true, false);

		DrawRotaGraph(Application::SCREEN_SIZE_X / 2, 400, 2.0f, 1.5f, muzzleImages_[animNum], true, false);

		DrawRotaGraph(Application::SCREEN_SIZE_X / 2, 400, 2.0f, 1.5f, shellImages_[animNum], true, false);

	}
	else 
	{
		PlaySoundMem(gunempty_, DX_PLAYTYPE_BACK, false);
		//DrawString(0, 0, "Click... You survived!", GetColor(0, 255, 0));
		
			int animNum = static_cast<int>(cntsAnim_ * speedAnim_) % NUM_ANIM;

			DrawRotaGraph(Application::SCREEN_SIZE_X / 2, 400, 2.0f, 1.5f, gun1Images_[animNum], true, false);


			/*if (item1_)
			{*/
				/*if (select2_ == true)
				{
					if (cntsAnim_ >= 48)
					{
						fire_ = false;
						cntsAnim_ = 0;
						select2_ = true;
						spinChamber();
					}
				}*/
			/*}
			else if(!item1_)
			{*/
				if (select2_ == false)
				{
					if (cntsAnim_ >= 48)
					{
						fire_ = false;
						cntsAnim_ = 0;
						select2_ = true;
						spinChamber();
					}
				}
			//}
		
	}

	if (cntsAnim_ >= 48)
	{
		if (item1_)
		{
			if (chamber[0] == 1)
			{
				sceneGame_->Pdamage(1);
				Sleep(1000);
				fire_ = false;
				sceneGame_->ChangeGame(SceneGame::GAME_STATE::DEALERMOVE);
			}
		}
		else if(!item1_)
		{
			if (chamber[0] == 1)
			{
				sceneGame_->Pdamage(1);
				Sleep(1000);
				fire_ = false;
				sceneGame_->ChangeGame(SceneGame::GAME_STATE::DEALERMOVE);
			}
		}
		ReleaseSound();
	}
}

bool Player::LoadImages(void)
{
	/*for (int x = 0; x < NUM_ANIM; x++)
	{
		gunImages_[x] = -1;
	}*/

	LoadDivGraph("img/[RELOAD_SHELL_02] Shotgun_V1.02 - Rreloading_01.png", NUM_ANIM, NUM_ANIM, 1, 128, 32, &gunImages_[0]);


	tyouseiImage_ = LoadGraph("img/tyousei.png");
	if (tyouseiImage_ == -1)
	{
		return -1;
	}

	gunImage_ = LoadGraph("img/[32x96]Shotgun.png");
	if (gunImage_ == -1)
	{
		return -1;
	}
	yazirusiImage_ = LoadGraph("img/yazirusi.png");
	if (yazirusiImage_ == -1)
	{
		return -1;
	}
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

	dealerImage_ = LoadGraph("img/dealer.png");
	if (dealerImage_ == -1)
	{
		return -1;
	}
	meImage_ = LoadGraph("img/me.png");
	if (meImage_ == -1)
	{
		return -1;
	}

	dealer1Image_ = LoadGraph("img/ks.png");
	if (dealer1Image_ == -1)
	{
		return -1;
	}

	LoadDivGraph("img/[SHOOTING_CHAMBER_OPEN] Shotgun_V1.02.png", NUM_ANIM, NUM_ANIM, 1, 160, 32, &gun1Images_[0]);

	LoadDivGraph("img/[FULL_MUZZLE_FLASH] Shotgun_V1.02.png", NUM_ANIM, NUM_ANIM, 1, 160, 32, &muzzleImages_[0]);

	LoadDivGraph("img/[SHOOTING_SHELL_02] Shotgun_V1.02.png", NUM_ANIM, NUM_ANIM, 1, 160, 32, &shellImages_[0]);

	LoadDivGraph("img/[EMPTYING] Shotgun_V1.02.png", NUM_ANIM, NUM_ANIM, 1, 160, 32, &emptyImages_[0]);

	
	gameclick_ = LoadSoundMem("sound/gameclick.mp3");
	gunshot_ = LoadSoundMem("sound/gunshot.mp3");
	gunempty_ = LoadSoundMem("sound/gunempty.mp3");
	miss_ = LoadSoundMem("sound/miss.mp3");

	return false;
}
