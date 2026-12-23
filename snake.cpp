#include "snake.h"
#include<conio.h>
#include"toos.h"
#include<iostream>
void Snake::InitSnake()//把蛇画出来
{
	for (auto& point : snake) {
		point.PrintCircular();
	}
}
void Snake::Move()//蛇增长
{
	switch (direction)
	{
	case Direction::UP:
		snake.emplace_back(snake.back().GetX(), snake.back().GetY() - 1);
		break;
	case Direction::DOWN:
		snake.emplace_back(snake.back().GetX(), snake.back().GetY() +1);
		break;
	case Direction::LEFT:
		snake.emplace_back(snake.back().GetX()-1, snake.back().GetY() );
		break;
	case Direction::RIGHT:
		snake.emplace_back(snake.back().GetX()+1, snake.back().GetY() );
		break;
	default :
		break;
	}
	SetColor(14);
	snake.back().PrintCircular();
}
void Snake::NormalMove()//蛇正常移动,头增尾缩
{
	Move();
	snake.front().Clear();
	snake.pop_front();
}
bool Snake::OverEdge()//判断蛇是否超出边界
{
	return snake.back().GetX() < 30 &&
		snake.back().GetY() < 30 &&
		snake.back().GetX()>1 &&
		snake.back().GetY()>1;
}
bool Snake::HitItself()//判断蛇是否撞到自身
{
	std::deque<Point>::size_type count = 1;
	Point* head = new Point(snake.back().GetX(), snake.back().GetY());//获取头部坐标
	for (auto& point : snake)
	{
		if (!(point ==*head))
			++count;
		else
			break;
	}
	delete head;
	if(count==snake.size())
	{
		return true;

	}
	else {
		return false;
	}

}
bool Snake::ChangeDirection()//改变方向
{
	char choice;
	if (_kbhit())
	{
		choice = _getch();
		switch (choice) {
		case -32:
			choice = _getch();
			switch (choice) {
			case 72:
				if (direction != Direction::DOWN)
					direction = Direction::UP;
				break;
			case 80:
				if (direction != Direction::UP)
					direction = Direction::DOWN;
				break;
			case 75:
				if (direction != Direction::RIGHT)
					direction = Direction::LEFT;
				break;
			case 77:
				if ((direction != Direction::LEFT))
					direction = Direction::RIGHT;
				break;
			}
			return true;
		case 27://这是esc
			return false;
		default:
			return true;

		}
	}
	return true;
}
bool Snake::GetFood(const Food& cfood)
{
	if (snake.back().GetX() == cfood.x && snake.back().GetY() == cfood.y)
		return true;
	else
		return false;
}
bool Snake::GetBigFood(Food& cfood)
{
	if (snake.back().GetX() == cfood.big_x && snake.back().GetY() == cfood.big_y)
	{
		cfood.big_flag = false;
		cfood.big_x = 0;
		cfood.big_y = 0;
		SetCursorPosition(1, 0);
		std::cout << "                                                            ";
		return true;
	}
	else
		return false;
}