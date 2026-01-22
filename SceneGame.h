//#pragma once
#include"SceneBase.h"

class Shot;
class Item;
class Player;
class Enemy;
class GameBase;

class SceneGame: public SceneBase
{
public:

	enum class GAME_STATE
	{
		NONE,
		PLAYERMOVE,
		DEALERMOVE
	};

	//メンバー関数
	//-----------------------------------------------------------
	//初期化処理(初回の1度のみ実行される)
	SceneGame(void) ;

	~SceneGame(void) override;

	bool Init(void) override;

	//更新処理
	void Update(void) override;

	void ItemUpdate(void);

	//描画処理
	void Draw(void) override;

	//解放処理(終了時の１度のみ実行)
	void Release(void) override;

	bool Start(void) ;

	//シーン切り替え用
	void ChangeGame(GAME_STATE nextID);

	// ダメージを与える
	void Edamage(int damage);
	void Pdamage(int damage);

	bool ItemUse(void);

private:

	GAME_STATE gameID_;                  //現在のしーんID
	GAME_STATE nextGameID_;              //次のシーンID

	GameBase* game_;

	Shot* shot_;
	
	//Player* player_;

	Item* item_;

	Enemy* enemy_;

	void DoChangeGame(void); //シーンを切り替える
	void ReleaseGame(void);

	int ehp_;
	int php_;

	int ecnt_;
	int pcnt_;

	int gameImage_;

	int dealerImage_;

	int lifeImage_;

	bool LoadImages(void);

	int gamebgm_;

};