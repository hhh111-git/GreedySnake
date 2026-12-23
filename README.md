# GreedySnake（贪吃蛇 C++ 控制台版）

用 C++ 和 Windows 控制台 API 写的终端贪吃蛇。


## 功能

- 控制台贪吃蛇：方向键移动，ESC 暂停/菜单，回车确认
- 5 档难度：简单 / 普通 / 困难 / 炼狱 / 灭霸（改变移动速度）
- 计分、蛇身增长、撞墙/撞自己结束
- 闪烁的“大食物”机制
- 开场 SNAKE 动画

## 运行

- **直接玩**：到本仓库的 [Releases](../../releases) 页面下载 `GreedySnake.exe`（Windows x64，静态链接，无需安装运行库），双击运行。
- **自己编译**：用 Visual Studio 2026 打开 `GreedySnake.slnx`，配置选 `x64 / Debug` 或 `x64 / Release`，按 F5。

构建环境：Visual Studio 2026（v145 工具集）、C++20、Windows 10/11 x64。

## 源码说明

| 文件 | 作用 |
| --- | --- |
| `main.cpp` | 入口，创建 `Controller` 并调用 `Game()` |
| `controller.*` | 游戏流程：开始界面、难度选择、主循环、计分、菜单、结束画面 |
| `snake.*` | 蛇：移动、增长、边界与自撞判定、方向控制 |
| `food.*` | 食物与大食物生成 |
| `map.*` | 地图（围墙）绘制 |
| `startinterface.*` | 开场动画 |
| `point.*` | 坐标点：打印/清除方块、移动 |
| `toos.*` | 控制台工具：窗口大小、光标、颜色 |

## 已知问题

- 在 Windows Terminal 中 `mode con` 可能无法调整窗口大小，导致文字显示不全；可在 Windows Terminal 设置 → 启动 → 默认终端应用程序 里改为“Windows 控制台主机”。
- 所有源码为 UTF-8 with BOM 编码。
