#include<conio.h>
#include<iostream>
#include<time.h>
#include<Windows.h>
#include"controller.h"
#include"toos.h"
#include"food.h"
#include"map.h"
#include"snake.h"
#include"startinterface.h"
void Controller::Start()//游戏的开始界面
{
	SetWindowSize(41, 32);//设计窗口大小
	SetColor(2);//设置开始动画颜色
	StartInterFace* start = new StartInterFace();
	start->Action();
	delete start;
	SetCursorPosition(13, 26);
	std::cout << "press any key to start___";
	SetCursorPosition(13, 27);
	system("pause");

}
void Controller::Select()//游戏的选择界面
{
	SetColor(4);
	SetCursorPosition(13, 26);
	std::cout << "                          ";
	SetColor(4);
	SetCursorPosition(13, 27);
	std::cout << "                          ";
	SetCursorPosition(6, 21);
	std::cout << "请选择游戏难度:";
	SetCursorPosition(6, 22);
	std::cout << "点击上下方向键选择模式,回车确认";
	SetCursorPosition(27, 22);
	SetBackColor();//设置背景色表示选中光标
	std::cout << "简单模式";
	SetCursorPosition(27, 24);
	std::cout << "普通模式";
	SetCursorPosition(27, 26);
	std::cout << "困难模式";
	SetCursorPosition(27, 28);
	std::cout << "炼狱模式";
	//SetCursorPosition 添加灭霸模式
	SetCursorPosition(27, 30);
	std::cout << "灭霸模式";


	SetCursorPosition(0, 31);
	score = 0;
	//上下方向键选择模块
	int choice;
	key = 1;
	bool flag = false;
	while ((choice = _getch()))
	{
		switch (choice)
		{
			case 72://上方向键
				if (key > 1)
				{
					switch (key)
					{
					case 2:
						SetCursorPosition(27, 22);
						SetBackColor();
						std::cout << "简单模式";
						SetCursorPosition(27, 24);
						SetColor(3);
						std::cout << "普通模式";
						--key;
						break;
					case 3:
						SetCursorPosition(27, 24);
						SetBackColor();
						std::cout << "普通模式";
						SetCursorPosition(27, 26);
						SetColor(3);
						std::cout << "困难模式";
						--key;
						break;
		
					case 4:
						SetCursorPosition(27, 26);
						SetBackColor();
						std::cout << "困难模式";
						SetCursorPosition(27, 28);
						SetColor(3);
						std::cout << "炼狱模式";
						--key;
						break;
					case 5:
						SetCursorPosition(27, 28);
						SetBackColor();
						std::cout << "炼狱模式";
						SetCursorPosition(27, 30);
						SetColor(3);
						std::cout << "灭霸模式";
						--key;
						break;
					}
				}
				break;
				case 80://下方向键
					if (key < 5)
					{
						switch (key)
						{
						case 1:
							SetCursorPosition(27, 24);
							SetBackColor();
							std::cout << "普通模式";
							SetCursorPosition(27, 22);
							SetColor(3);
							std::cout << "简单模式";
							++key;
							break;
						case 2:
							SetCursorPosition(27, 26);
							SetBackColor();
							std::cout << "困难模式";
							SetCursorPosition(27, 24);
							SetColor(3);
							std::cout << "普通模式";
							++key;
							break;

						case 3:
							SetCursorPosition(27, 28);
							SetBackColor();
							std::cout << "炼狱模式";
							SetCursorPosition(27, 26);
							SetColor(3);
							std::cout << "困难模式";
							++key;
							break;
						case 4:
							SetCursorPosition(27, 30);
							SetBackColor();
							std::cout << "灭霸模式";
							SetCursorPosition(27, 28);
							SetColor(3);
							std::cout << "炼狱模式";
							++key;
							break;
						}

					}
					break;
				case 13://回车键
					flag = true;
					break;
				default ://无效按键
					break;
		}
		if (flag)
			break;
		SetCursorPosition(0, 0);
	}
	switch (key)
	{
	case 1:
		speed = 135;
		break;
	case 2:
		speed = 100;
		break;
	case 3:
		speed = 60;
		break;
	case 4:
		speed = 30;
		break;
	case 5:
		speed = 10;
		break;
	default:
		break;
	}

}
void Controller::DrawGame()//画游戏界面
{
	system("cls");
	//1.先画地图
	SetColor(3);
	Map* init_map = new Map();
	init_map->PrintInitmap();
	delete init_map;
	//2.再画侧栏
	SetColor(3);
	SetCursorPosition(33, 1);
	std::cout << "Greey Snake";
	SetCursorPosition(34, 2);
	std::cout << "贪吃蛇";
	SetCursorPosition(31, 4);
	std::cout << "难度:";
	SetCursorPosition(36, 5);
	switch (key)
	{
	case 1:
		std::cout << "简单模式";
		break;
	case 2:
		std::cout << "普通模式";
		break;
	case 3:
		std::cout << "困难模式";
		break;
	case 4:
		std::cout << "炼狱模式";
		break;
	case 5:
		std::cout << "灭霸模式";
		break;
	default:
		break;
	}
	SetCursorPosition(31, 7);
	std::cout << "得分: ";
	SetCursorPosition(37, 8);
	std::cout << "  0";
	SetCursorPosition(33, 13);
	std::cout << "方向键移动";
	SetCursorPosition(33, 15);
	std::cout << "ESC暂停";
	if (key == 5)
		DrawThanos();


}
void Controller::DrawThanos()
{
	// 20×14 彩色像素画，每个字符 = 1 个像素：
	// d 紫皮肤  p 暗紫(轮廓/眉/鼻/嘴/下巴竖纹)  w 眼白  b 浅蓝眼
	// y 亮金    g 暗金    u 蓝甲    . 透明
	const char* art[14] = {
		"......dddddddd......",
		"....dddddddddddd....",
		"...dddddddddddddd...",
		"..pddddddddddddddp..",
		"..pdppppddddppppdp..",
		"..pddwbddddddbwddp..",
		"..pddddddppddddddp..",
		"..pddpddpddpddpddp..",
		"..pdddppppppppdddp..",
		"..pddddddddddddddp..",
		"..pddddpdppdpddddp..",
		"....pddddddddddp....",
		"..gyyyyyggggyyyyyg..",
		".pyygggguuuuggggyyp."
	};
	auto color = [](char c) -> int {
		switch (c)
		{
		case 'd': return 13; // 亮紫：皮肤
		case 'p': return 5;  // 暗紫：阴影、轮廓
		case 'w': return 15; // 白：眼白
		case 'b': return 11; // 浅蓝：眼睛
		case 'y': return 14; // 亮金：肩甲
		case 'g': return 6;  // 暗金：肩甲阴影
		case 'u': return 1;  // 深蓝：胸甲
		default:  return 0;  // 透明（黑底）
		}
		};
	for (int r = 0; r < 14; ++r)
	{
		SetCursorPosition(31, 17 + r);
		for (int c = 0; c < 20; c += 2)
		{
			int fg = color(art[r][c]);        // 左半像素
			int bg = color(art[r][c + 1]);    // 右半像素
			SetColor(fg | (bg << 4));
			std::cout << "▌";
		}
	}
	SetColor(3); // 还原侧栏颜色
}
int Controller::PlayGame()
{
	Snake* csnake = new Snake();
	Food* cfood = new Food();
	SetColor(7);
	csnake->InitSnake();//把蛇画出来
	srand((unsigned)time(NULL));
	cfood->DrawFood(*csnake);//把食物画出来并传入蛇判断
	//游戏循环
	while (csnake->OverEdge() && csnake->HitItself())
	{
		if (!csnake->ChangeDirection())
		{
			int tmp = Menu();//画出菜单,并拿到其返回值
			switch (tmp)
			{
			case 1:
				break;
			case 2:
				delete csnake;
				delete cfood;
				return 1;
			case 3:
				delete csnake;
				delete cfood;
				return 3;
			default :
				break;
			}
		}
		if (csnake->GetFood(*cfood))
		{
			csnake->Move();//蛇增长
			UpdateScore(1);//更新分数
			RewriteScore();//重新画分数
			cfood->DrawFood(*csnake);//重新画食物
		}
		else
		{
			csnake->NormalMove();
		}
		if (csnake->GetBigFood(*cfood))
		{
			csnake->Move();
			UpdateScore(cfood->GetProgressBar() / 5);
			RewriteScore();
		
		}
		if (cfood->GetBigFlag())
		{
			cfood->FlashBigFood();
		}
		Sleep(speed);//调用速度来造成蛇的速度
	}
	//蛇死
	delete csnake;
	delete cfood;
	int tmp = GameOver();
	switch (tmp)
	{
	case 1:
		return 1;
	case 2:
		return 2;
	default :
		return 2;
	}


}
void Controller::UpdateScore(const int& tmp)//更新分数函数
{
	score += key * 10 * tmp;
}
void Controller::RewriteScore()//重新画分数函数
{
	SetCursorPosition(37, 8);
	SetColor(11);
	int bit = 0;
	int tmp = score;
	while (tmp != 0)//用于计算分数的位数
	{
		++bit;
		tmp /= 10;
	}
	for (int i = 0;i < (6 - bit);++i)
	{
		std::cout << " ";
	}
	std::cout << score;
}
int Controller::Menu()//制作选择菜单
{
	SetColor(11);
	SetCursorPosition(32, 19);
	std::cout << "菜单: ";
	Sleep(100);
	SetCursorPosition(34, 21);
	SetColor(11);
	std::cout << "继续游戏";
	Sleep(100);
	SetCursorPosition(34, 23);
	SetColor(11);
	std::cout << "重新开始";
	Sleep(100);
	SetCursorPosition(34, 25);
	SetColor(11);
	std::cout << "退出游戏";
	SetCursorPosition(0, 31);
	int choice;
	int tmp_key = 1;
	bool flag = false;
	while ((choice = _getch()))
	{
		switch (choice)
		{
		case 72:
			if (tmp_key > 1)
			{
				switch (tmp_key)
				{
				case 2:
					SetCursorPosition(34, 21);
					SetBackColor();
					std::cout << "继续游戏";
					SetCursorPosition(34, 23);
					SetColor(11);
					std::cout << "重新开始";
					--tmp_key;
					break;
				case 3:
					SetCursorPosition(34, 23);
					SetBackColor();
					std::cout << "重新开始";
					SetCursorPosition(34, 23);
					SetColor(11);
					std::cout << "退出游戏";
					--tmp_key;
					break;
				}
			}
			break;
		case 80:
			if (tmp_key < 3)
			{
				switch (tmp_key)
				{
				case 1:
					SetCursorPosition(34, 23);
					SetBackColor();
					std::cout << "重新开始";
					SetCursorPosition(34, 21);
					SetColor(11);
					std::cout << "继续游戏";
					++tmp_key;
					break;
				case 2:
					SetCursorPosition(34, 25);
					SetBackColor();
					std::cout << "退出游戏";
					SetCursorPosition(34, 23);
					SetColor(11);
					std::cout << "重新开始";
					++tmp_key;
					break;
				}
			}
			break;
		case 13:
			flag = true;
			break;
		default:
			break;
		}
		if (flag)
		{
			break;
		}
		SetCursorPosition(0, 0);
		}
	if (tmp_key == 1)//如果仅需游戏关闭菜单
	{
		SetCursorPosition(32, 19);
		std::cout << "      ";
		SetCursorPosition(34, 21);
		std::cout << "       ";
		SetCursorPosition(34, 23);
		std::cout << "       ";
		SetCursorPosition(34, 25);
		std::cout << "       ";
		
	}
	return tmp_key;

}
void Controller::Game()//游戏的外层循环
{
	Start();//游戏开始
	while (true)
	{
		Select();//选择界面
		DrawGame();//游戏界面
		int tmp = PlayGame();//游戏循环
		if (tmp == 1)
		{
			system("cls");
			continue;
		}
		else if (tmp == 2)
		{
			break;
		}
		else
		{
			break;
		}
	}

}
int Controller::GameOver()
{
	Sleep(500);
	SetColor(11);
	SetCursorPosition(10, 8);
	std::cout << "--------------";
	Sleep(30);
	SetCursorPosition(9, 9);
	std::cout << "┃               Game Over !!!              ┃";
	Sleep(30);
	SetCursorPosition(9, 10);
	std::cout << "┃                                          ┃";
	Sleep(30);
	SetCursorPosition(9, 11);
	std::cout << "┃               臭粑粑!菜完了              ┃";
	Sleep(30);
	SetCursorPosition(9,12);
	std::cout << "┃                                          ┃";
	Sleep(30);
	SetCursorPosition(9, 13);
	std::cout << "┃               你的分数为:                ┃";
	Sleep(30);
	SetCursorPosition(9, 14);
	std::cout << "┃                                          ┃";
	Sleep(30);
	SetCursorPosition(9,15);
	std::cout << "┃               再试亿次                   ┃";
	Sleep(30);
	SetCursorPosition(9, 16);
	std::cout << "┃                                          ┃";
	Sleep(30);
	SetCursorPosition(9, 17);
	std::cout << "┃                                          ┃";
	Sleep(30);
	SetCursorPosition(9, 18);
	std::cout << "┃    再试一次        我服了,韩德煦牛逼     ┃";
	Sleep(30);
	SetCursorPosition(9, 19);
	std::cout << "┃                                          ┃";
	Sleep(30);
	SetCursorPosition(9, 20);
	std::cout << "┃                                          ┃";
	Sleep(30);
	SetCursorPosition(10,21);
	std::cout << "-------------";
	Sleep(100);
	SetCursorPosition(12, 18);
	SetBackColor();
	std::cout << "再试一次";
	SetCursorPosition(0, 31);
	int choice;
	int tmp_key = 1;
	bool flag = false;
	while ((choice = _getch()))
	{
		switch (choice)
		{
		case 75:
			if (tmp_key > 1)
			{
				SetCursorPosition(12, 18);
				SetBackColor();
				std::cout << "再试一次";
				SetCursorPosition(20, 18);
				SetColor(11);
				std::cout << "我服了,韩德煦牛逼";
				--tmp_key;
			}
			break;
		case 77:
			if (tmp_key <2)
			{
				SetCursorPosition(20, 18);
				SetBackColor();
				std::cout << "我服了,韩德煦牛逼";
				SetCursorPosition(12, 18);
				SetColor(11);
				std::cout << "再试一次";
				++tmp_key;
			}
			break;
		case 13:
			flag = true;
			break;
		}
		SetCursorPosition(0, 0);
		if (flag)
		{
			break;
		}
	}
	SetColor(11);
	switch (tmp_key)
	{
	case 1:
		return 1;
	case 2:
		return 2;
	default :
		return 1;
	}
}
