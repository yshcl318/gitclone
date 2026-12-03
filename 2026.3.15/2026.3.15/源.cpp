#define _CRT_SECURE_NO_WARNINGS 1
//#include<stdio.h>
//int main()
//{
//    char A, B, C;
//    char a[8] , b[8];
//    int x = 0, y = 0;
//    while ((C = getchar()) == ' ');
//    A = C;
//    while ((C = getchar()) == ' ' || (C = getchar()) == ':');
//    if (C  == 'k' || C == 'K')x = 1;
//    else if (C == 'p' || C == 'P')x = 2;
//    else if (C == 's' || C == 'S')x = 3;
//    while ((C = getchar()) != ',')
//    {
//        if (C == 'k' || C == 'K')x = 1;
//        else if (C == 'p' || C == 'P')x = 2;
//        else if (C == 's' || C == 'S')x = 3;
//    }
//    while ((C = getchar()) == ' ');
//    B = getchar();
//    getchar();
//    while ((C = getchar()) == ' ');
//    while ((C = getchar())!=EOF)
//    {
//        if (C == 'k' || C == 'K')y = 1;
//        else if (C == 'p' || C == 'P')y = 2;
//        else if (C == 's' || C == 'S')y = 3;
//    }
//    if (x == y)printf("tie");
//    else if (x == 1)
//    {
//        if (y == 2)printf("%c wins", B);
//        else if (y == 3)printf("%c wins", A);
//    }
//    else if (x == 2)
//    {
//        if (y == 1)printf("%c wins", A);
//        else if (y == 3)printf("%c wins", B);
//    }
//    else if (x == 3)
//    {
//        if (y == 1)printf("%c wins", B);
//        else if (y == 2)printf("%c wins", A);
//    }
//    return 0;
//}
//#include<stdio.h>
//#include<math.h>
//int main()
//{
//    int r, i, num;
//    scanf("%d", &r);
//    for (i = r - 1; i >= 0; i--)
//    {
//        long s = (1 + 2 * i) * (1 + 2 * i) + 1;
//        if (s <= 4 * r * r)break;
//    }
//    num = 1 + 4 * i;
//    for (i = r / sqrt(r); i >= 0; i--)
//    {
//        long s = (1 + 2 * i) * (1 + 2 * i);
//        if (s <= 2 * r * r)break;
//    }
//    num += 4 * i;
//    printf("%d", num);
//    return 0;
//}
#include<stdio.h>
#include<stdlib.h>
int main()
{
    char* c = (char*)malloc(5000001 * sizeof(char));
    if (c == NULL) { // 内存分配失败处理
        printf("内存分配失败\n");
        return 1;
    }
    scanf("%s", &c);
    int k;
    scanf("%d", &k);
    long* num=(long*)malloc(4*k*sizeof(long));
    int i = 0, max = 0, m = 0;
    while (c[i] != '0')
    {
        int s = 0;
        for (i; i <= i + k; i++)
        {
            if (c[i] == 'A')s += 1;
            if (c[i] == 'T')s += 2;
            if (c[i] == 'G')s += 3;
            if (c[i] == 'C')s += 4;
        }
        if (s > m)m = s;
        num[s]++;
    }
    for (i = 0; i <= m; i++)if (num[i] > max)max = num[i];
    printf("%d", max);
    return 0;
}