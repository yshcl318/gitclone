#define  _CRT_SECURE_NO_WARNINGS 1
/*#include<graphics.h>
#include<stdio.h>
#include<conio.h>
int main()
{
	char c = 0;
	while (c != 27)
	{
		if (_kbhit())
			c = _getch();
		else
			c = '.';
		printf("%c", &c);
		Sleep(100);
	}
}*/
/*#include<graphics.h>
#include<conio.h>
int main()
{
    initgraph(640, 480);

    for (int y = 0; y < 480; y++)
    {
        // 绘制绿色直线
        setcolor(GREEN);
        line(0, y, 639, y);

        // 延时
        Sleep(100);

        // 绘制黑色直线（即擦掉之前画的绿线）
        setcolor(BLACK);
        line(0, y, 639, y);
    }

    closegraph();
}
*/
/*#include <graphics.h>
#include <conio.h>

int main()
{
    initgraph(640, 480);

    for (int x = 100; x < 540; x += 20)
    {
        // 绘制黄线、绿色填充的圆
        setcolor(YELLOW);
        setfillcolor(GREEN);
        fillcircle(x, 100, 20);

        // 延时
        Sleep(500);

        // 绘制黑线、黑色填充的圆
        setcolor(BLACK);
        setfillcolor(BLACK);
        fillcircle(x, 100, 20);
    }

    closegraph();
}*/
/*#include <graphics.h>
#include <conio.h>

int main()
{
    initgraph(640, 480);

    int x = 320;

    // 画初始图形
    setcolor(YELLOW);
    setfillcolor(GREEN);
    fillcircle(x, 240, 20);

    int c;
    while ((c = _getch()) != 27)
    {	// 先擦掉上次显示的旧图形
        setcolor(BLACK);
        setfillcolor(BLACK);
        fillcircle(x, 240, 20);

        // 根据输入，计算新的坐标
        switch (c)
        {
            //设置任意热键 
                case 'w': (x>0?--x:x);break;
                case 's': x++;break;
            //    case 'a': (y>0 ? --y:y);break;
            //    case 'd': ++y;break;
            //////////设置任意热键 
            case 0xE0:
                switch (c = _getch())
                {
                     case 75:
                     (x > 0 ? --x : x); break;
                     case 77:
                     x++; break;
                     //case 72:
                     (y>0 ? --y:y);break;
                     case 80:
                     ++y;break;//
                     default:break;
                 }
            default:break;
        }
        // 绘制新的图形
        setcolor(YELLOW);
        setfillcolor(GREEN);
        fillcircle(x, 240, 20);

        // 延时
        Sleep(10);
    }

    closegraph();
}*/
#include<stdio.h>
#include<conio.h>
int main()
{

    int ch;
    while ((ch = _getch()) != 0x1B) /* Press ESC to quit... */
    {
        switch (ch)
        {
        case 0xE0:
            switch (ch = _getch())
            {
            case 72:  printf("UP\n"); break;
            case 80:  printf("DOWN\n"); break;
            case 75:  printf("LEFT\n"); break;
            case 77:  printf("RIGHT\n"); break;
            default:
                break;
            }
            break;
        default:
            break;
        }
    }
}