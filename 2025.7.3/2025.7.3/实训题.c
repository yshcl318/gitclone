#define  _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include<time.h>
#include <stdlib.h>
#include <string.h>

int read();//读取函数
void selectstud();//随机选择函数
void input();//输入函数

int main()
{
    srand((unsigned int)time(NULL));
    char Student[100][100];
    int count = read(Student);
    if (count <= 0) {
        printf("没有学生名单或读取失败！\n");
        return 1;
    }
    selectstud(Student, count);
    input(Student, count - 1);
    return 0;
}

int read(char Student [][100])
{
	FILE* fp = fopen("students.txt", "r");
	if (fp == NULL)
	{
		printf("文件打开失败！");
		return 0;
	}
    int count = 0;
    char line[100];

    while (fgets(line, 100, fp) != NULL && count < 100) {
        // 去除换行符
        size_t len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[len - 1] = '\0';
        }
        // 跳过空行
        if (strlen(line) > 0) {
            strcpy(Student[count], line);
            count++;
        }
    }
    fclose(fp);
    return count;
}
void selectstud(char Student[][100],int count)
{
    int random = rand() % count;
    printf("恭喜%s被选中\n", Student[random]);
    // 删除选中的学生：将后续学生依次前移
    for (int i = random; i < count - 1; i++) {
        strcpy(Student[i], Student[i + 1]);
    }

}
void input(char Student[][100],int count)
{
    FILE* fp = fopen("students.txt", "w");
    if (fp == NULL)
    {
        printf("文件打开失败！");
        return ;
    }
    // 将学生名单写入文件，每行一个名字
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s\n", Student[i]);
    }

    fclose(fp);
}