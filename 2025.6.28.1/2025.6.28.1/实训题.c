#define  _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include<stdlib.h>
#include <string.h>
typedef struct
{
	int num;
	int yuwen;
	int math;
	int english;
	int wuli;
	int huaxue;
}Student;//结构体

//声明函数
int intput();
void sort();
int And();//求和函数
void swap();//交换函数
void initFile();//初始化文件

int main()
{
	// 提供初始化选项
	char ch[10];
	printf("是否初始化学生数据文件? (y/n): ");
	fgets(ch, sizeof(ch), stdin);
	if (ch[0] == 'y' || ch[0] == 'Y') {
		initFile();
		printf("文件已初始化!\n");
	}
	Student t[100];
	int n = 0;
	n = intput(t);
	sort(n,t);
	for (int i = 0; i < n; i++) {
		printf("%d %d %d %d %d %d\n",
			t[i].num,
			t[i].yuwen,
			t[i].math,
			t[i].english,
			t[i].wuli,
			t[i].huaxue);
	}
	return 0;
}
int intput(Student t[100])
{
	char ch[30];
	int c = 0, n = 0;
	int find = 0;
	FILE* fp;
	if ((fp = fopen("studentGrade.dat", "ab+")) == 0) {//打开文件，ab+可以读取和修改文件
		printf("\n\nCannot open STUDENT data file!\n");
		system("pause"); return 0;
	}
	bool: printf("num:");
		  find = 0;
		  gets(ch);
		  c = atoi(ch);
		  rewind(fp);    // 复位到文件头
		  fread(&t[n], sizeof(Student), 1, fp);//读取文件
		  while(!feof(fp))//判断是否输入过该学号
		  {
			  if (t[n].num == c)
			  {
				  find = 1;
				  break;
			  }
			  fread(&t[n], sizeof(Student), 1, fp);
		  }
		  if (find)//find=1时该学号已经输入过，则选择是否继续输入
		  {
			  printf("该学生%s已经输入过，是否选择继续输入下一个（y/n）",&ch);
			  do {
				  gets(ch);
			  } while (ch[0] != 'y' && ch[0] != 'Y' && ch[0] != 'n' && ch[0] != 'N');
			  if (ch[0] == 'y' || ch[0] == 'Y') goto bool;    // 实际上是构成循环
			  else { fclose(fp);  return n; }
		  }
		  if (c)//判断学号是否为0，0则结束循环
		  {
			  t[n].num = c;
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
			  fwrite(&t[n], sizeof(Student), 1, fp);//写入文件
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
	for (i = 0; i < n-1; i++)
	{
		for (int j = 0; j < n-i-1; j++)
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
int And(int a,int b,int c,int d,int e)
{
	return a + b + c + d + e;
}
void swap(Student *a, Student *b)
{
	Student temp = *a;
	*a = *b;
	*b = temp;
}
void initFile() {
	FILE* fp;

	// 以只写模式打开文件，如果文件存在则清空，不存在则创建
	if ((fp = fopen("studentGrade.dat", "wb")) == NULL) {
		printf("无法初始化文件!\n");
		return;
	}
	fclose(fp);
	printf("学生数据文件已初始化!\n");
}
