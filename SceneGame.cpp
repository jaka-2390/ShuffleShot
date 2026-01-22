#include<DxLib.h>
#include"Application.h"
#include"SceneManager.h"
#include"GameBase.h"
#include"Shot.h"
#include"Demo.h"
#include"Item.h"
#include"Player.h"
#include"Enemy.h"
#include"SceneGame.h"

//SceneGame* SceneGame::instance_ = nullptr;

SceneGame::SceneGame(void)
{
	gameID_ = GAME_STATE::NONE;
	nextGameID_ = GAME_STATE::NONE;
}

SceneGame::~SceneGame(void)
{

}


//初期化処理(初回の1度のみ実行される)
bool SceneGame::Init(void)
{

	gameID_ = GAME_STATE::NONE;
	nextGameID_ = GAME_STATE::PLAYERMOVE;
	DoChangeGame();

	ehp_ = 4;
	php_ = 4;

	ecnt_ = 0;
	pcnt_ = 0;

	LoadImages();

	shot_ = new Shot();
	shot_->Init();
	
	item_ = new Item();
	item_->Init();


	ChangeVolumeSoundMem(100, gamebgm_);
	PlaySoundMem(gamebgm_, DX_PLAYTYPE_LOOP, true);
	
	/*player_ = new Player();
	player_->Init();*/

	return true;
}

//更新処理
void SceneGame::Update(void)
{
	if (CheckHitKey(KEY_INPUT_SPACE))
	{
		SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::GAMEOVER, true);
	}

	game_->Update();
	
	shot_->Update();
	
	//player_->Update();

	ecnt_--;
	if (ecnt_ < 0) {
		ecnt_ = 0;
	}
	
	pcnt_--;
	if (pcnt_ < 0) {
		pcnt_ = 0;
	}

}

void SceneGame::ItemUpdate(void)
{
	item_->Update();
}

//描画処理
void SceneGame::Draw(void)
{
	DrawGraph(0, 0, gameImage_, true);
	if ((ecnt_ / 10) % 2 == 0)
	{
		//DrawRotaGraph(400, 220, 0.5f, 0.0f, dealerImage_, true);
		DrawRotaGraph(400, 290, 1.0f, 0.0f, dealerImage_, true);
	}
	
	if ((pcnt_ / 10) % 2 != 0)
	{
		DrawBox(0, 0, Application::SCREEN_SIZE_X, Application::SCREEN_SIZE_Y, 0xff0000, true);
	}
	
	for (int i = 0; i < ehp_; i++)
	{
		DrawRotaGraph(Application::SCREEN_SIZE_X - 160 + i * 35, 25, 0.2f, 0.0f, lifeImage_, true, false);
	}
	
	for (int i = 0; i < php_; i++)
	{
		DrawRotaGraph(60 + i * 35, Application::SCREEN_SIZE_Y - 50, 0.2f, 0.0f, lifeImage_, true, false);
	}
	
	//DrawString(0, 16, "Scene : Game", 0xffffff);

	shot_->Draw();
	
	item_->Draw();

	game_->Draw();

}

//解放処理(終了時の１度のみ実行)
void SceneGame::Release(void)
{
	ReleaseGame();

	DeleteGraph(gameImage_);
	DeleteGraph(dealerImage_);

	shot_->Release();
	
	item_->Release();

	DeleteSoundMem(gamebgm_);

	//player_->Release();

}

void SceneGame::ChangeGame(GAME_STATE nextID)
{
	nextGameID_ = nextID;
	DoChangeGame();
}

void SceneGame::Edamage(int damage)
{
	ehp_ -= damage;
	
	ecnt_ = 60;
	
	if (ehp_ <= 0)
	{
		ehp_ = 0;
		DeleteGraph(dealerImage_);
		SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::GAMECLEAR, true);
	}
}

void SceneGame::Pdamage(int damage)
{
	php_ -= damage;

	pcnt_ = 20;

	if (php_ <= 0)
	{
		php_ = 0;
		SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::GAMEOVER, true);
	}
}

bool SceneGame::ItemUse(void)
{
	if (item_->IsUse1() == true)
	{
		return true;
	}
}

void SceneGame::DoChangeGame(void)
{
	//現在のシーンの解放
	ReleaseGame();

	gameID_ = nextGameID_;

	switch (gameID_)
	{
	case GAME_STATE::PLAYERMOVE:
		game_ = new Player();
		break;
	case GAME_STATE::DEALERMOVE:
		game_ = new Enemy();
		break;
	}
	////nextGameID_ = GAME_STATE::NONE;
	game_->Init(this);
}

void SceneGame::ReleaseGame(void)
{
	if (game_ != nullptr)
	{
		game_->Release();
		delete game_;
		game_ = nullptr;
	}
}

bool SceneGame::LoadImages(void)
{

	gameImage_ = LoadGraph("img/haikei(kari).png");
	if (gameImage_ == -1)
	{
		return -1;
	}
	/*gameImage_ = LoadGraph("img/BuckGround1.png");
	if (gameImage_ == -1)
	{
		return -1;
	}*/

	/*dealerImage_ = LoadGraph("img/ks.png");
	if (dealerImage_ == -1)
	{
		return -1;
	}*/
	dealerImage_ = LoadGraph("img/dealer_man.png");
	if (dealerImage_ == -1)
	{
		return -1;
	}
	
	lifeImage_ = LoadGraph("img/life.png");
	if (lifeImage_ == -1)
	{
		return -1;
	}

	gamebgm_ = LoadSoundMem("sound/02. General Release.mp3");

	return false;
}
