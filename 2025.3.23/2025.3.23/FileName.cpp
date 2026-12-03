/*#include <graphics.h>		// 引用图形库头文件
#include <conio.h>
int main()
{
	initgraph(640, 480);	// 创建绘图窗口，大小为 640x480 像素
	circle(200, 200, 100);	// 画圆，圆心(200, 200)，半径 100
	_getch();				// 按任意键继续
	closegraph();			// 关闭绘图窗口
	return 0;
}*/
/*#include <graphics.h>
#include <conio.h>
int main()
{
	initgraph(640, 480);
	int c;
	for (int y = 0; y < 480; y++)
	{
		c = y * 255 / 479;
		setcolor(RGB(0,0,c));
		line(0, y, 639, y);
	}
	_getch();
	closegraph();
	return 0;
}*/
/*#include <graphics.h>
#include <conio.h>
#include <math.h>
#define PI 3.1415926535
int main()
{
	initgraph(640, 480);
	int c;
	double a;
	int x, y, r = 200;
	for (a = 0; a < PI * 2; a +=0.0001)
	{
		x = (int)(r * cos(a) + 320 + 0.5);
		y = (int)(r * sin(a) + 240 + 0.5);
		c = (int)(a * 255 / (2 * PI) + 0.5);
		setcolor(RGB(c, 0, 0));
		line(320, 240, x, y);
	}
	_getch();
	closegraph();
	return 0;
}*/
/*#include <graphics.h>
#include <conio.h>
#include <math.h>
#define PI 3.1415926535
int main()
{
	initgraph(640, 480);
	setbkcolor(WHITE);
	cleardevice();
	int c;
	double a;
	int x, y, r = 200;
	for (a = 0; a < PI * 2; a += 0.01)
	{
		x = (int)(r * cos(a) + 320 + 0.5);
		y = (int)(r * sin(a) + 240 + 0.5);
		c = (int)(a * 255 / (2 * PI) + 0.5);
		setcolor(RGB(c, 0, 0));
		line(320, 240, x, y);
	}
	_getch();
	closegraph();
	return 0;
}*/
#include <graphics.h>
#include <conio.h>
void sanjiaoxing(int x, int y, int c)
{
	setcolor(c);
	line(x, y, x + 50, y);
	line(x, y, x, y + 50);
	line(x + 50, y, x, y + 50);
}
int main()
{
	initgraph(640, 480);
	setbkcolor(WHITE);
	cleardevice();
	sanjiaoxing(100, 100, RED);
	sanjiaoxing(120, 160, BLUE);
	sanjiaoxing(140, 220, GREEN);
	sanjiaoxing(160, 120, BLUE);
	sanjiaoxing(160, 160, GREEN);
	sanjiaoxing(220, 140, GREEN);
	_getch();
	closegraph();
	return 0;
}