#pragma once

class Vector2F
{
public:
	//メンバー関数

	//デフォルトコンストラクタ
	Vector2F(void);

	//コンストラクタ
	Vector2F(float ix, float iy);

	//デストラクタ
	~Vector2F(void);

	//メンバー変数
	float x;
	float y;

private:
};