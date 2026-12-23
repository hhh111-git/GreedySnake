#include "food.h"
#include "toos.h"
#include<cstdlib>
#include<iostream>
void Food::DrawFood(Snake& csnake)//画出食物
{
	while (true)
	{
		int tmp_x = rand() % 27+2;
		int tmp_y = rand() % 27+2;
		bool flag = false;
		for (auto& point : csnake.snake)
		{
			if ((point.GetX() == tmp_x && point.GetY() == tmp_y) || (tmp_x == big_x && tmp_y == big_y))
			{
				flag = true;
				break;
			}
		}
		if (flag)
			continue;//相当于撞上了,跳出本次循环
		x = tmp_x;
		y = tmp_y;
		SetCursorPosition(x, y);
		SetColor(15);
		std::cout << "★";
		++count;
		count %= 5;
		if (count == 0)
		{
			DrawBigFood(csnake);
		}
		break;

	}

}
void  Food::DrawBigFood(Snake& csnake)//画出限时食物
{
	SetCursorPosition(5, 0);
	std::cout << "******************************************";
	progress_bar = 42;
	while (true)
	{
		int tmp_x = rand() % (28 + 2);
		int tmp_y = rand() % (28 + 2);
		bool flag = false;
		for (auto& point : csnake.snake)
		{
			if ((point.GetX() == tmp_x && point.GetY() == tmp_y) || (tmp_x == x && tmp_y == y))//和小食物重合也跳出
			{
				flag = true;
				break;
			}
		}
		if (flag)
			continue;//相当于撞上了,跳出本次循环
		big_x = tmp_x;
		big_y = tmp_y;
		SetCursorPosition(big_x,big_y);
		SetColor(15);
		std::cout << "▲";
		flash_flag = true;
		big_flag = true;
		break;

	}
}
int Food::GetCount()
{
	return count;
}
void Food::FlashBigFood()//闪烁限时食物
{
	SetCursorPosition(big_x, big_y);
	SetColor(15);
	if (flash_flag) {
		std::cout << " ";
		flash_flag = false;
	}
	else
	{
		std::cout << "▲";
		flash_flag = true;
	}
	SetCursorPosition(26, 0);
	SetColor(11);
	for (int i = 42;i >= progress_bar;--i) {
		std::cout << "\b \b";
	}
		--progress_bar;
	
		if (progress_bar == 0)
		{
			SetCursorPosition(big_x, big_y);
			std::cout << " ";
			big_flag = false;
			big_x = 0;
			big_y = 0;
		}
}
	bool Food::GetBigFlag ()
	{
		return big_flag;
	}
	int Food::GetProgressBar() {
		return progress_bar;
	}
