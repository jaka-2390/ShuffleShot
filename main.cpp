#include<DxLib.h>     //DXライブラリの使用する
#include"Application.h"


//定数

//WinMain関数
//----------------
int WINAPI WinMain(HINSTANCE hinstance, HINSTANCE hPrevInstance, LPSTR iPCmdLine, int nCmdShow)
{
    Application::CreateInstance();

    Application::GetInstance()->Run();

    Application::GetInstance()->Release();
    return 0;
}