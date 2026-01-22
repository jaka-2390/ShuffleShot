#pragma once

#include<string>
#include<vector>
#include"Vector2.h"
#include"Vector2F.h"

class AsoUtility
{
public:
	//—ñ‹“Œ^
	//•ûŒü
	enum class DIR
	{
		UP
		,RIGHT
		,DOWN
		,LEFT
		,MAX
	};

	//•¶Žš—ñ‚Ì•ªŠ„
	static std::vector <std::string> Sprit(std::string& line, char delimiter);

	//ŽlŽÌŒÜ“ü(float)
	static int Round(float value);

	static Vector2 Round(Vector2F value);
};