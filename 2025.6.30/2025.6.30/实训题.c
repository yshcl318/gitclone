#define  _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include<stdlib.h>
#include <string.h>
typedef struct
{
	int num;
	char name[10];
	int yuwen;
	int math;
	int english;
	int wuli;
	int huaxue;
	float aver;
}Student;//结构体

//声明函数
int intput();//输入函数
void sort();//总成绩排序函数
int And();//求和函数
void swap();//交换函数
void initFile();//初始化文件
void Aver();//平均成绩排序函数
void rec();//读取并输入函数

int main()
{
	// 提供初始化选项
	/*char ch[10];
	printf("是否初始化学生数据文件? (y/n): ");
	fgets(ch, sizeof(ch), stdin);
	if (ch[0] == 'y' || ch[0] == 'Y') {
		initFile();
		printf("文件已初始化!\n");
	}*/
	Student t[100];
	rec(t);
	/*int n = 0;
	n = intput(t);*/
	//sort(n, t);
	/*for (int i = 0; i < n; i++) {
		printf("%d %s %d %d %d %d %d %f\n",
			t[i].num,
			t[i].name,
			t[i].yuwen,
			t[i].math,
			t[i].english,
			t[i].wuli,
			t[i].huaxue,
			t[i].aver);
	}*/
	return 0;
}
int intput(Student t[100])
{
	char ch[30];
	int c = 0, n = 0;
	int find = 0;
	FILE* fp;
	if ((fp = fopen("studentGrade.txt", "a+")) == 0) {//打开文件，a+可以读取和修改文件
		printf("\n\nCannot open STUDENT txt file!\n");
		system("pause"); return 0;
	}
	// 检查文件是否为空，若为空则写入表头
	/*fseek(fp, 0, SEEK_END);
	if (ftell(fp) == 0) {
		fprintf(fp, "学号;姓名;语文;数学;英语;物理;化学;平均成绩\n");
	}*/
	bool: printf("num:");
	find = 0;
	gets(ch);
	c = atoi(ch);
	// 文本模式下检查学号重复
	rewind(fp);
	char line[100];
	//fgets(line, sizeof(line), fp);  // 跳过表头行

	while (fgets(line, sizeof(line), fp)) {
		int num;
		char name[10];
		int yw, sx, yy, wl, hx;
		float av;

		// 按文本格式解析学生数据
		if (sscanf(line, "%d;%[^;];%d;%d;%d;%d;%d;%f",
			&num, name, &yw, &sx, &yy, &wl, &hx, &av) == 8) {
			if (num == c) {
				find = 1;
				break;
			}
		}
	}
	if (find)//find=1时该学号已经输入过，则选择是否继续输入
	{
		printf("该学生%s已经输入过，是否选择继续输入下一个（y/n）", &ch);
		do {
			gets(ch);
		} while (ch[0] != 'y' && ch[0] != 'Y' && ch[0] != 'n' && ch[0] != 'N');
		if (ch[0] == 'y' || ch[0] == 'Y') goto bool;    // 实际上是构成循环
		else { fclose(fp);  return n; }
	}
	if (c)//判断学号是否为0，0则结束循环
	{
		t[n].num = c;
		printf("name:");
		gets(t[n].name);
		printf("yuwen:");
		gets(ch);
		t[n].yuwen = atoi(ch);
		printf("math:");
		gets(ch);
		t[n].math = atoi(ch);
		printf("english:");
		gets(ch);
		t[n].english = atoi(ch);
		printf("wuli:");
		gets(ch);
		t[n].wuli = atoi(ch);
		printf("huaxue:");
		gets(ch);
		t[n].huaxue = atoi(ch);
		t[n].aver = And(t[n].yuwen, t[n].math, t[n].english, t[n].wuli, t[n].huaxue) / 5.00;
		fprintf(fp, "%d;%s;%d;%d;%d;%d;%d;%.2f\n",
			t[n].num, 
			t[n].name,
			t[n].yuwen,
			t[n].math,
			t[n].english,
			t[n].wuli,
			t[n].huaxue, 
			t[n].aver);
		n++;
		goto bool;//构成循环
	}
	fclose(fp);
	return n;
}
void sort(int n, Student t[100])
{
	int i = 0;
	int sum[100];
	for (i = 0; i < n; i++)
	{
		sum[i] = And(t[i].yuwen, t[i].math, t[i].english, t[i].wuli, t[i].huaxue);
	}
	for (i = 0; i < n - 1; i++)
	{
		for (int j = 0; j < n - i - 1; j++)
		{
			int temp = 0;
			if (sum[j] < sum[j + 1])
			{
				temp = sum[j];
				sum[j] = sum[j + 1];
				sum[j + 1] = temp;
				swap(&t[j], &t[j + 1]);
			}
		}
	}
}
int And(int a, int b, int c, int d, int e)
{
	return a + b + c + d + e;
}
void swap(Student* a, Student* b)
{
	Student temp = *a;
	*a = *b;
	*b = temp;
}
void initFile() {
	FILE* fp;

	// 以只写模式打开文件，如果文件存在则清空，不存在则创建
	if ((fp = fopen("studentGrade.txt", "w")) == NULL) {
		printf("无法初始化文件!\n");
		return;
	}
	fclose(fp);
	printf("学生数据文件已初始化!\n");
}
void rec(Student t[100])
{
	FILE* fp;
	if ((fp = fopen("studentGrade.txt", "a+")) == 0) {//打开文件，a+可以读取和修改文件
		printf("\n\nCannot open STUDENT txt file!\n");
		system("pause"); return ;
	}
	rewind(fp);
	char line[100];
	//fgets(line, sizeof(line), fp);  // 跳过表头行
	int count = 0;
	while (fgets(line, sizeof(line), fp)) 
	{
		// 按文本格式解析学生数据
		if (sscanf(line, "%d;%[^;];%d;%d;%d;%d;%d;%f",
			&t[count].num,
			t[count].name,
			&t[count].yuwen,
			&t[count].math,
			&t[count].english,
			&t[count].wuli,
			&t[count].huaxue,
			&t[count].aver) == 8) {
			count++;
			}
	}
	fclose(fp);
	Aver(t, count);
	if ((fp = fopen("SortedGrade.txt", "a+")) == 0) {//打开文件，a+可以读取和修改文件
		printf("\n\nCannot open SORTENT txt file!\n");
		system("pause"); return ;
	}
	int n = 0;
	while (n < count)
	{
		fprintf(fp, "%d;%s;%d;%d;%d;%d;%d;%.2f\n",
			t[n].num,
			t[n].name,
			t[n].yuwen,
			t[n].math,
			t[n].english,
			t[n].wuli,
			t[n].huaxue,
			t[n].aver);
		n++;
	}
	fclose(fp);
}
void Aver(Student t[100],int n)
{
	for (int i = 0; i < n - 1; i++)
	{
		for (int j = 0; j < n - i - 1; j++)
		{
			if (t[j].aver < t[j + 1].aver)
			{
				swap(&t[j], &t[j + 1]);
			}
		}
	}
}
