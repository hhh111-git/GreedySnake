#include "map.h"
#include<Windows.h>
void Map::PrintInitmap()//画出初始地图
{
	for (auto& point : initmap)
	{
		point.Print();
		Sleep(10);//调用Sleep函数演示动画
	}
}