#include<DxLib.h>
#include<sstream>
#include"Vector2.h"
#include"Vector2F.h"
#include"AsoUtility.h"

//文字列の分割
std::vector<std::string> AsoUtility::Sprit(std::string& line, char delimiter)
{
	//動的配列の返り値を準備
	std::vector<std::string> result;

	//文字列操作用のクラスに置き換える
	std::istringstream lineStream(line);

	//1データの格納領域
	std::string field;

	//streamを順に読み込む
	//getlineを使って第3引数で指定したデリミタ記号までのデータを第２引数の変数に格納する
	while (getline(lineStream, field, delimiter))
	{
		//動的配列に取得したデータを追加する
		result.push_back(field);
	}

	return result;

}

//四捨五入(float)→(int)
int AsoUtility::Round(float value)
{
	return  static_cast<int>(roundf(value));
}

//オーバーロード(Vector2F)→(Vector2)
Vector2 AsoUtility::Round(Vector2F value)
{
	Vector2 ret;
	ret.x = static_cast<int>(roundf(value.x));
	ret.y = static_cast<int>(roundf(value.y));
	return ret;
}