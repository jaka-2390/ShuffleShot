#include<DxLib.h>
#include"Application.h"
#include"SceneManager.h"

Application* Application::instance_ = nullptr;

Application::Application(void)
{
   
}

Application::~Application(void)
{

}


//初期化処理(初回の1度のみ実行される)
bool Application::Init(void)
{
    // システム処理
    //-------------------
    SetWindowText("SuffleShot");                                // ゲームウィンドウのタイトル
    SetGraphMode(SCREEN_SIZE_X, SCREEN_SIZE_Y, 32);           // ゲームウィンドウのサイズと色モードを設定
    ChangeWindowMode(true);                                   // ゲームウィンドウの表示方法(false : フルスクリーン)
    if (DxLib_Init() == -1)                                   // DXライブラリの初期化処理
    {
        //      TRACE("DxLib の初期化失敗");
        return false;                       // DXライブラリの初期化失敗の為システム終了
    }
    //動的確保
    //}
    SceneManager::CreateInstance();

    return true;
}
//ゲームループ処理
void Application::Run(void)
{
    //ゲームループ
    //-----------------------
    while (ProcessMessage() == 0 && CheckHitKey(KEY_INPUT_ESCAPE) == 0)
    {
        //      _dbgStartDrow();

        // ゲームのメイン処理
        //-------------------
        SceneManager::GetInstance().Update();
               
        //描画処理
        //------------------
        SetDrawScreen(DX_SCREEN_BACK);// 描画する画面を裏の画面に設定
        ClearDrawScreen();            // 描画する画面の内容を消去

        SceneManager::GetInstance().Draw();
//      _dbgAbbDraw();

        ScreenFlip();
    }
}

//解放処理(終了時の１度のみ実行)
void Application::Release(void)
{
    //管理マネージャの解放
    SceneManager::GetInstance().Release();


    // システム終了処理
    //-----------------------------
    DxLib_End();
    delete instance_;               //インスタンスを削除
    instance_ = nullptr;            //インスタンス格納領域を初期化
}

void Application::CreateInstance(void)
{
    if (instance_ == nullptr)
    {
        instance_ = new Application();
    }
    instance_->Init();
}

Application* Application::GetInstance(void)
{
    return instance_;
}
