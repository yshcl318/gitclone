#define  _CRT_SECURE_NO_WARNINGS 1
/*#include<stdio.h>
#include<conio.h>
int main()
{
	int ch;
	while ((ch = _getch()) != 0x1B)
	{
		switch (ch)
		{
		case 0xE0:
			switch (ch = _getch())
			{
			case 72:printf("UP\n"); break;
			case 80:printf("DOWN\n"); break;
			case 75:printf("LEFT\n"); break;
			case 77:printf("RIGTH\n"); break;
			default:break;
			}
			break;
		default:
			break;
		}
	}
	return 0;
}
*/
/*#include<graphics.h>
#include<stdlib.h>
#include<conio.h>
#include<time.h>
int main()
{
	srand((unsigned)time(NULL));
	initgraph(640, 480);
	int x, y, c;
	setbkcolor(WHITE);
	cleardevice();
	while (!_kbhit())
	{
		x = rand() % 640;
		y = rand() % 480;
		c = RGB(rand() % 256, rand() % 256, rand() % 256);
		putpixel(x, y, c);
		Sleep(60);
	}
	closegraph();
}*/
#include <graphics.h>
#include <conio.h>
#include <time.h>
#include <math.h>
int main()
{
	initgraph(640, 480);
	setbkcolor(WHITE);
	cleardevice();
	srand((unsigned)time(NULL));
	const int left = 20;
	const int right = 620;
	const int top = 20;
	const int bottom = 460;
	float x = rand() % 600 + 20;
	float y = rand() % 440 + 20;
	float speed = (rand() % 5 + 3) / 2.0f;
	float angle = (rand() % 360) * 3.14159f / 180.0f;
	float vx = cos(angle) * speed;
	float vy = sin(angle) * speed;
	while (1)
	{
		if (_kbhit() && _getch() == 0x1B)
			break;
		cleardevice();
		x += vx;
		y += vy;
		if (x < left || x > right)
		{
			vx = -vx * (0.8f + (rand() % 40) / 100.0f);
			x = (x < left) ? left : right;
		}
		if (y < top || y > bottom)
		{
			vy = -vy * (0.8f + (rand() % 40) / 100.0f);
			y = (y < top) ? top : bottom;
		}
		setfillcolor(BLACK);
		solidcircle((int)x, (int)y, 20);
		Sleep(16);
	}
	closegraph();
	return 0;
}