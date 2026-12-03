#define  _CRT_SECURE_NO_WARNINGS 1
//#include<stdio.h>
//#include<stdio.h>
//#define Max 10000
//int main()
//{
//	int f[36] = { 0 };
//	char input[Max];
//	printf("请输入字符串（仅统计A-Z和0-9）：");
//	fgets(input, Max, stdin);
//	input[strcspn(input, "\n")] = '\0';
//	for (int i = 0; i < strlen(input); i++)
//	{
//		char c = input[i];
//		if (c >= '0' && c <= '9')
//			f[c - '0']++;
//		else if (c >= 'A' && c <= 'Z')
//			f[c - 'A']++;
//	}
//	FILE* fp = fopen("count.txt", "w");
//	if (fp == NULL) {
//		printf("无法打开文件 %s\n", "count.txt");
//		return 1;
//	}
//	for (int i = 0; i < 10; i++)
//		fprintf(fp, "%c: %d\n", '0' + i, f[i]);
//	for (int i = 0; i < 26; i++)
//		fprintf(fp, "%c: %d\n", 'A' + i, f[10 + i]);
//	fclose(fp);
//	printf("统计完成，结果已保存至 %s\n", "count.txt");
//	return 0;
//}

#include<stdio.h>
#include<stdlib.h>
#include<string.h>

void compare(const char* v, int len_v, int* prefix)
{
	prefix[0] = 0;
	int j = 0;
	for (int i = 1; i < len_v; i++)
	{
		while (j > 0 && v[i] != v[j])
			j = prefix[j - 1];
		if (v[i] == v[j])
			j++;
		prefix[i] = j;
	}
}

int kmp(const char* s, int len_s, const char* v, int len_v, const int* prefix, int start)
{
	int  i = start;
	int j = 0;
	while (i < len_s)
	{
		if (s[i] == v[j])
		{
			i++;
			j++;
			if (j == len_v)
				return i - len_v;
		}
		else
		{
			if (j > 0)
				j = prefix[j - 1];
			else
				i++;
		}
	}
	return -1;
}

char* replace(const char* s, const char* v, const char* t)
{
	int len_s = strlen(s);
	int len_v = strlen(v);
	int len_t = strlen(t);
	if (len_v == 0 || len_v > len_s)
	{
		char* result = (char*)malloc(len_s + 1);
		strcpy(result, s);
		return result;
	}
	int* prefix = (int*)malloc(len_v * sizeof(int));
	if (prefix == NULL) { 
		printf("前缀数组内存分配失败\n");
		exit(1);
	}
	compare(v, len_v, prefix);
	int count = 0; 
	int pos = 0;
	while ((pos = kmp(s, len_s, v, len_v, prefix, pos)) != -1)
	{
		count++;
		pos += len_v;
	}
	int total = len_s + count * (len_t - len_v);
	char* result = (char*)malloc(total + 1);
	if (result == NULL)
	{
		printf("内存分配失败");
		free(prefix);
		exit(0);
	}
	int res_pos = 0;
	int s_pos = 0;
	while (s_pos < len_s)
	{
		pos = kmp(s, len_s, v, len_v, prefix, s_pos);
		if (pos == -1)
		{
			strcpy(result + res_pos, s + s_pos);
			res_pos += len_s - s_pos;
			break;
		}
		else
		{
			int segment_len = pos - s_pos;
			strncpy(result + res_pos, s + s_pos, segment_len);
			result[res_pos + segment_len] = '\0';
			res_pos += segment_len;
			strcpy(result + res_pos, t);
			res_pos += len_t;
			s_pos = pos + len_v;
		}
	}
	result[total] = '\0';
	free(prefix);
	return result;
}
int main()
{
	char s[1000], v[100], t[100];
	printf("请输入原串s：");
	scanf("%s", s);
	printf("请输入待替换子串v：");
	scanf("%s", v);
	printf("请输入替换串t：");
	scanf("%s", t);
	char* result = replace(s, v, t);
	printf("原串: %s\n", s);
	printf("替换后: %s\n", result);
	free(result); 
	return 0;
}