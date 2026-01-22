//#pragma once
class SceneManager;


class Application
{
public:
	//定数
	static constexpr int SCREEN_SIZE_X = 800;
	static constexpr int SCREEN_SIZE_Y = 600;

	//メンバー関数
	//-----------------------------------------------------------

	
	//初期化処理(初回の1度のみ実行される)
	bool Init(void);

	//ゲームループ処理
	void Run(void);

	//解放処理(終了時の１度のみ実行)
	void Release(void);

	static void CreateInstance(void);

	static Application* GetInstance(void);
private:
	//メンバー変数
	Application(void);

	~Application(void);//コピーコンストラクタを利用できなくする
	Application(const Application &ins);


	//静的インスタンス
	static Application* instance_;
};