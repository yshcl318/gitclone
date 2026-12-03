#define  _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include<graphics.h>
#include<time.h>
#include<conio.h>
#define BLOCKTYPE 28
int g_block[BLOCKTYPE][4][4] = 
{
	//一字型
	{
		0,1,0,0,
		0,1,0,0,
		0,1,0,0,
		0,1,0,0
	},
	{
		0,0,0,0,
		1,1,1,1,
		0,0,0,0,
		0,0,0,0
	},
	{
		0,1,0,0,
		0,1,0,0,
		0,1,0,0,
		0,1,0,0
	},
	{
		0,0,0,0,
		1,1,1,1,
		0,0,0,0,
		0,0,0,0
	},
	//L型
	{
		0,1,0,0,
		0,1,0,0,
		0,1,1,0,
		0,0,0,0
	},
	{
		0,1,1,1,
		0,1,0,0,
		0,0,0,0,
		0,0,0,0
	},
	{
		0,1,1,0,
		0,0,1,0,
		0,0,1,0,
		0,0,0,0
	},
	{
		0,0,0,1,
		0,1,1,1,
		0,0,0,0,
		0,0,0,0
	},
	//Z型
	{
		1,0,0,0,
		1,1,0,0,
		0,1,0,0,
		0,0,0,0,
	},
	{
		0,1,1,0,
		1,1,0,0,
		0,0,0,0,
		0,0,0,0,
	},
	{
		1,0,0,0,
		1,1,0,0,
		0,1,0,0,
		0,0,0,0,
	},
	{
		0,1,1,0,
		1,1,0,0,
		0,0,0,0,
		0,0,0,0,
	},
	//T型
	{
		1,1,1,0,
		0,1,0,0,
		0,0,0,0,
		0,0,0,0,
	},
	{
		0,0,1,0,
		0,1,1,0,
		0,0,1,0,
		0,0,0,0,
	},
	{
		0,0,0,0,
		0,1,0,0,
		1,1,1,0,
		0,0,0,0,
	},
	{
		1,0,0,0,
		1,1,0,0,
		1,0,0,0,
		0,0,0,0,
	},
	//田字型
	{
		0,0,0,0,
		0,1,1,0,
		0,1,1,0,
		0,0,0,0,
	},
	{
		0,0,0,0,
		0,1,1,0,
		0,1,1,0,
		0,0,0,0,
	},
	{
		0,0,0,0,
		0,1,1,0,
		0,1,1,0,
		0,0,0,0,
	},
	{
		0,0,0,0,
		0,1,1,0,
		0,1,1,0,
		0,0,0,0,
	},
	//十字型
	{
		0,1,0,0,
		1,1,1,0,
		0,1,0,0,
		0,0,0,0,
	},
	{
		0,1,0,0,
		1,1,1,0,
		0,1,0,0,
		0,0,0,0,
	},
	{
		0,1,0,0,
		1,1,1,0,
		0,1,0,0,
		0,0,0,0,
	},
	{
		0,1,0,0,
		1,1,1,0,
		0,1,0,0,
		0,0,0,0,
	},
	//凹字型
	{
		0,1,1,0,
		0,1,0,0,
		0,1,1,0,
		0,0,0,0
	},
	{
		0,1,1,1,
		0,1,0,1,
		0,0,0,0,
		0,0,0,0
	},
	{
		0,1,1,0,
		0,0,1,0,
		0,1,1,0,
		0,0,0,0
	},
	{
		0,1,0,1,
		0,1,1,1,
		0,0,0,0,
		0,0,0,0
	},
};
int score = 0;
int blockNow = 0;
int blockNext = 0;
int startx = 220, starty = 0;
IMAGE startbgimage;
IMAGE gamebgimage;
//游戏开始界面
void UI_startview()
{
	TCHAR str[4];
	int num;
	for (num = 3; num > 0; num--)
	{
		settextstyle(20, 0, _T("宋体"));
		settextcolor(RGB(255, 128, 0));   // 橙色文字
		setbkmode(TRANSPARENT);           // 透明背景
		outtextxy(190, 20, _T("俄罗斯方块游戏开始倒计时"));
		setcolor(RED);
		circle(291, 80, 30);
		_stprintf_s(str,_T("%d"),num);
		outtextxy(285, 70, str);
		Sleep(1000);
		cleardevice();

	}
}
//加载图片
//void UI_Loadimage()
//{
//	loadimage(&startbgimage, _T("D:\\新建文件夹\\OIP-C.jpg"));
//	loadimage(&gamebgimage, _T("D:\\新建文件夹\\OIP-C.jpg"));
//}
//游戏主界面
void UI_gameview()
{
	setcolor(BLACK);
	rectangle(2, 2, 580, 620);
	rectangle(10, 10, 450, 610);
	rectangle(470, 10, 570, 610);
	line(470, 40, 570, 40);
	line(470, 191, 570, 191);
	line(470, 211, 570, 211);
	line(470, 301, 570, 301);
	line(470, 321, 570, 321);
	settextstyle(20, 0, _T("宋体"));
	settextcolor(RGB(255, 128, 0));   // 橙色文字
	setbkmode(TRANSPARENT);           // 透明背景
	outtextxy(470, 15, _T("下一个方块"));
	outtextxy(500, 192, _T("分数"));
	outtextxy(480, 302, _T("操作说明"));
	outtextxy(485, 362, _T("UP:旋转"));
	outtextxy(475, 422, _T("DOWN:下降"));
	outtextxy(475, 482, _T("LEFT:左移"));
	outtextxy(471, 542, _T("RIGHT:右移"));
}
//显示方块
void APP_showblock(int blockID,int x,int y)
{
	int i, j;
	setcolor(RED);
	settextstyle(20, 0, _T("楷体"));
	for (i = 0; i < 4; i++)
	{
		for (j = 0; j < 4; j++)
		{
			if (g_block[blockID][i][j])
			{
				outtextxy(12 + x + 20 * j, 12 + y + 20 * i, _T("■"));
			}
		}
	}
}
//清除方块
void APP_clearblock(int blockID,int x,int y)
{
	int i, j;
	setcolor(WHITE);
	settextstyle(20, 0, _T("楷体"));
	for (i = 0; i < 4; i++)
	{
		for (j = 0; j < 4; j++)
		{
			if (g_block[blockID][i][j])
			{
				outtextxy(12 + x + 20 * j, 12 + y + 20 * i, _T("■"));
			}
		}
	}
}
//地图
int g_map[30][22] = { 0 };//初始化为0
//标记地图
void APP_markmap()
{
	int i, j;
	int m = 0, n = 0;
	for (i = 0; i < 4; i++)
	{
		for (j = 0; j < 4; j++)
		{
			if (g_block[blockNow][i][j])
			{
				m = starty / 20 + i;
				n = startx / 20 + j;
				g_map[m][n] = 1;
			}
		}
	}
}
//显示地图
void APP_showmap()
{
	int i, j;
	for (i = 0; i < 30; i++)
	{
		for (j = 0; j < 22; j++)
		{
			printf("%d ", g_map[i][j]);
		}
		printf("\n");
	}
}
//判断方块是否触底
//1--触底，0--没触底
int APP_Istodown(int blockID)
{
	int i, j;
	int y = 0;
	int m = 0, n = 0;
	for (i = 0; i < 4; i++)
	{
		for (j = 0; j < 4; j++)
		{
			if (g_block[blockID][i][j])
			{
				y = starty + 20 * i;//y是每个小方块的y坐标
				m = starty / 20 + i;
				n = startx / 20 + j;
				if (y == 580 || g_map[m + 1][n] == 1)
					return 1;

			}
		}
	}
	return 0;
}
//判断左边界
//1--触边界 0--没触边界
int APP_leftcheck(int blockID)
{
	int i, j;
	int x = 0;
	int m = 0, n = 0;
	for (i = 0; i < 4; i++)
	{
		for (j = 0; j < 4; j++)
		{
			if (g_block[blockID][i][j])
			{
				x = startx + 20 * j;//x是每个小方块的x坐标
				m = starty / 20 + i;
				n = startx / 20 + j;
				if (x == 0 || g_map[m][n - 1] == 1)
					return 1;

			}
		}
	}
	return 0;
}
//判断右边界
//1--触边界 0--没触边界
int APP_rightcheck(int blockID)
{
	int i, j;
	int x = 0;
	int m = 0, n = 0;
	for (i = 0; i < 4; i++)
	{
		for (j = 0; j < 4; j++)
		{
			if (g_block[blockID][i][j])
			{
				x = startx + 20 * j;//x是每个小方块的x坐标
				m = starty / 20 + i;
				n = startx / 20 + j;
				if (x == 420 || g_map[m][n + 1] == 1)
					return 1;

			}
		}
	}
	return 0;
}
//键盘监听并处理函数
void APP_keyhandle()
{
	if (_kbhit())
	{
		_getch();
		if (GetAsyncKeyState(VK_LEFT))
		{
			printf("按下左键\n");
			if (!APP_leftcheck(blockNow))
			{
				startx -= 20;
			}
		}
		else if (GetAsyncKeyState(VK_RIGHT))
		{
			printf("按下右键\n");
			if (!APP_rightcheck(blockNow))
			{
				startx += 20;
			}
		}
		else if (GetAsyncKeyState(VK_UP))
		{
			printf("按下上键\n");
			int blockid = 0;
			if (blockNow%4==3)
			{
				blockid = blockNow - 3;
			}
			else
			{
				blockid = blockNow + 1;
			}
			if (!APP_leftcheck(blockid)&&!APP_rightcheck(blockid)&&!APP_Istodown(blockid))
			{
				blockNow = blockid;
			}
		}
		else if (GetAsyncKeyState(VK_DOWN))
		{
			printf("按下下键\n");
			if (!APP_Istodown(blockNow))//先判断是否触底，没有触底的情况下才变y
				starty += 20;
		}
	}
}
//检测游戏结束
//1-游戏结束 0-没结束
int APP_endcheck()
{
	int j = 0;
	for (j = 0; j < 22; j++)
	{
		if (g_map[0][j] == 1)
			return 1;
	}
	return 0;
}
//分数函数
void sumscore()
{
	static int lastScore = -1;  // 保存上一次分数
	TCHAR str[16];

	// 清除旧分数
	if (lastScore != -1) {
		setcolor(WHITE);
		_stprintf_s(str, _T("%d"), lastScore);
		outtextxy(520, 250, str);
	}

	// 绘制新分数
	setcolor(RED);
	_stprintf_s(str, _T("%d"), score);
	outtextxy(520, 250, str);

	lastScore = score;  // 更新记录
}
//消行函数
void APP_clearline()
{
	int flag = 0;
	int i = 0, j = 0;
	for (i = 29; i >= 0; i--)
	{
		for (j = 0; j < 22; j++)
		{
			if (g_map[i][j] == 0)
				break;
		}
		if (j == 22)
		{
			flag = 1;
			score += 10;
			sumscore();
			int m = 0, n = 0;
			for (m = i; m > 0; m--)
			{
				for (n = 0; n < 22; n++)
				{
					g_map[m][n] = g_map[m - 1][n];
				}
			}
			i++;
		}
	}
	//重新绘制游戏区
	if (flag == 1)
	{
		for (i = 0; i < 30; i++)
		{
			for (j = 0; j < 22; j++)
			{
				if (g_map[i][j] == 1)
					setcolor(RED);
				else
					setcolor(WHITE);
				outtextxy(12 + 20 * j, 12 + 20 * i, _T("■"));
			}
		}
	}
}
//游戏运行函数
void APP_gamerun()
{
	sumscore();
	//清除地图
	memset(g_map, 0, sizeof(g_map));
	//随机数
	srand((unsigned)time(NULL));
	blockNow = rand() % BLOCKTYPE;
	blockNext = rand() % BLOCKTYPE;
	//显示下一个方块
	APP_showblock(blockNext,475 ,60 );
	while (1)
	{
		if (APP_Istodown(blockNow))//触底
		{
			APP_markmap();
			//APP_showmap();
			APP_clearline();
			if (APP_endcheck())
			{
				settextstyle(60, 0, _T("楷体"));
				outtextxy(190, 350, _T("GAME OVER"));
				Sleep(3000);
				cleardevice();
				break;
			}
			//回到开头的起始坐标
			starty = 0;
			startx = 220;
			//更新当前方块
			blockNow = blockNext;
			APP_showblock(blockNow, startx, starty);
			//更新下一个方块
			APP_clearblock(blockNext, 475, 60);
			blockNext = rand() % BLOCKTYPE;
			APP_showblock(blockNext, 475, 60);
		}
		else//没触底
		{
			APP_clearblock(blockNow, startx, starty);
			starty += 5;
			//APP_showblock(blockNow, startx, starty);
		}
		APP_keyhandle();
		APP_showblock(blockNow, startx, starty);
		Sleep(150);
	}
}
int main()
{
	int winWidth = 582;
	int winHeight = 622;
	initgraph(winWidth, winHeight);//创建游戏窗口
	setbkmode(TRANSPARENT);
	setbkcolor(WHITE);
	cleardevice();
	UI_startview();
	while (1)
	{
		UI_gameview();
		APP_gamerun();
	}
	return 0;
}
