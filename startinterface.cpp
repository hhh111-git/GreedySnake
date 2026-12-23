#include "startinterface.h"
#include<Windows.h>
void StartInterFace::PrintFirst()
{
	for (auto& point : startsnake)
	{
		point.Print();
		Sleep(speed);

	}
}
void StartInterFace::PrintSecond()
{
	for (int i = 10;i != 40;++i)
	{
		int j = (((i - 2) & 8) < 4) ? (15 + (i - 2) % 8) : (21 - (i - 2) % 8);
		startsnake.emplace_back(i, j);
		startsnake.back().Print();
		startsnake.front().Clear();
		startsnake.pop_front();
		Sleep(speed);
	}
}
void  StartInterFace::PrintThird()
{
	while (!startsnake.empty() || textsnake.back().GetX() < 33)
	{
		if (!startsnake.empty())
		{
			startsnake.front().Clear();
			startsnake.pop_front();
		}
		ClearText();//清除已经存在的文字
		PrintText();//刷新文字
		Sleep(speed);
	}
}
void StartInterFace::PrintText()//打印文字
{
	for (auto& point : textsnake)
	{
		if (point.GetX() >= 0)
		{
			point.Print();
		}
	}

}
void StartInterFace::ClearText()
{
	for (auto& point : textsnake)
	{
		if (point.GetX() >= 0)
		{
			point.Clear();
		}
			point.ChangePosition(point.GetX() + 1, point.GetY());
		
	}
}
void StartInterFace::Action()
{
	PrintFirst();
	PrintSecond();
	PrintThird();
}