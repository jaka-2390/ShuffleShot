#include <DxLib.h>
#include "Item.h"

Item::Item(void)
{
	isAlive_ = false;
}

Item::~Item(void)
{
}

bool Item::Init(void)
{
	isAlive_ = false;
	
	isUse1_ = false;
	isUse2_ = false;

	item1_ = false;

	use1_ = false;
	
	item2_ = false;

	use2_ = false;

	LoadImages();

	return false;
}

void Item::Update(void)
{
	isUse1_ = false;

	if (!use1_)
	{
		item1_ = true;
	}
	
	if (!use2_)
	{
		item2_ = true;
	}

	isAlive_ = true;

	//マウス左ボタンを押しているとき
	if (GetMouseInput() & MOUSE_INPUT_LEFT) 
	{
		// マウス座標
		int MouseX, MouseY;
		GetMousePoint(&MouseX, &MouseY);
		if (MouseX >= 150 && MouseX <= 250 &&
			MouseY >= 400 && MouseY <= 600) 
		{
			/*if (item1_)
			{*/
				use1_ = true;
			//}
		}
		else if (MouseX >= 390 && MouseX <= 610 &&
			MouseY >= 400 && MouseY <= 600)
		{
			if (item2_)
			{
				use2_ = true;
			}
		}
	}
	if (use1_)
	{
		item1_ = false;
		isAlive_ = false;
		isUse1_ = true;
	}
	if (use2_)
	{
		item2_ = false;
		isUse2_ = true;
	}
}

void Item::Draw(void)
{
	if (isAlive_ && item1_)
	{
		DrawRotaGraph(ITEM1_POS_X, ITEM1_POS_Y, 0.5f, 0.0f, item1Image_, true, false);
	}
	
	if (isAlive_ && item2_)
	{
		DrawRotaGraph(ITEM2_POS_X, ITEM2_POS_Y, 0.5f, 0.0f, item2Image_, true, false);
	}
}

void Item::Release(void)
{
	DeleteGraph(item1Image_);
	DeleteGraph(item2Image_);
}

bool Item::IsAlive(void)
{
	return isAlive_;
}

void Item::SetAlive(bool alive)
{
	isAlive_ = alive;
}

bool Item::IsUse1(void)
{
	return isUse1_;
}

void Item::SetUse1(bool use)
{
	isUse1_ = use;
}

bool Item::IsUse2(void)
{
	return isUse2_;
}

void Item::SetUse2(bool use)
{
	isUse2_ = use;
}

bool Item::LoadImages(void)
{
	item1Image_ = LoadGraph("img/item1.png");
	if (item1Image_ == -1)
	{
		return -1;
	}
	
	item2Image_ = LoadGraph("img/item2.png");
	if (item2Image_ == -1)
	{
		return -1;
	}

	return false;
}
