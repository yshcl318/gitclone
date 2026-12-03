#define  _CRT_SECURE_NO_WARNINGS 1
#include<graphics.h>
#include<conio.h>
#include<math.h>
void qizi(int x,int y,int c, const TCHAR* str)
{
	setcolor(c);
	circle(x, y, 25);
	fillcircle(x, y, 25);
	circle(x, y, 20);
	settextstyle(30, 0, _T("宋体"));
	settextcolor(c);
	setbkmode(TRANSPARENT);
	int textWidth = textwidth(str);
	int textHeight = textheight(str);
	int textX = x - textWidth / 2;
	int textY = y - textHeight / 2;
	outtextxy(textX, textY, str);
}
int main()
{
	initgraph(640, 510);
	setbkcolor(WHITE);
	cleardevice();
	int x,y;
	setcolor(BLACK);
	line(80, 30, 80, 480);
	line(560, 30, 560, 480);
	for (x = 140; x < 560; x += 60)
	{
		setcolor(BLACK);
		line(x, 30, x, 230);
		line(x, 280, x, 480);
	}
	for (y = 30; y < 510; y += 50)
	{
		setcolor(BLACK);
		line(80, y,560 , y);
	}
	setcolor(BLACK);
	line(260, 30, 380, 130);
	line(260, 130, 380, 30);
	line(260, 380, 380, 480);
	line(260, 480, 380, 380);
	settextstyle(36, 0, _T("宋体"));
	settextcolor(RGB(255, 128, 0));   // 橙色文字
	setbkmode(TRANSPARENT);           // 透明背景
	outtextxy(230,236 , _T("楚河  汉界"));
	qizi(320, 30, BLACK, _T("将"));
	qizi(380, 30, BLACK, _T("士"));
	qizi(320, 80, BLACK, _T("士"));
	qizi(440, 30, BLACK, _T("象"));
	qizi(560, 30, BLACK, _T("車"));
	qizi(560, 130, BLACK, _T("炮"));
	qizi(80, 130, BLACK, _T("象"));
	qizi(200, 130, BLACK, _T("馬"));
	qizi(260, 430, BLACK, _T("炮"));
	qizi(200, 430, BLACK, _T("卒"));
	qizi(380, 430, BLACK, _T("卒"));
	qizi(80, 30, RED, _T("炮"));
	qizi(200, 80, RED, _T("炮"));
	qizi(140, 180, RED, _T("馬"));
	qizi(320, 480, RED, _T("帥"));
	_getch();
	closegraph();
	return 0;
}