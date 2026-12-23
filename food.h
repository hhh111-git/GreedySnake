#pragma once
#include"snake.h"
class Snake;
class Food
{
public:
	Food() :count(0), flash_flag(false), big_flag(false), x(0), y(0), big_x(0), big_y(0), progress_bar(0) {

	} 
	void DrawFood(Snake&);
	void DrawBigFood(Snake&);
	int GetCount();
	void FlashBigFood();
	bool GetBigFlag();
	int GetProgressBar();
private:
	int count;//计数用的(每五次常规食物获得一次限时食物)
	friend class Snake;
	bool flash_flag;//闪烁标记
	bool big_flag;//判断限时食物标记是否存在
	int x, y;
	int big_x, big_y;
	int progress_bar;//限时食物进度条
	friend class Snake;
};

