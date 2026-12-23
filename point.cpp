#include "point.h"
#include"toos.h"
#include<iostream>
void Point::Print()//在各个光标位置上输出方块 
{
	SetCursorPosition(x, y);
	std::cout << "■";
}
void Point::PrintCircular()//在光标各个位置上输出圆形
{
	SetCursorPosition(x, y);
	std::cout << "●";
}
void Point::Clear()//清除输出来演示移动
{
	SetCursorPosition(x, y);
	std::cout << " ";//将输出替换为空白
}
void Point::ChangePosition(const int x, const int y)//改变坐标
{
	this->x = x;
	this->y = y;
}
