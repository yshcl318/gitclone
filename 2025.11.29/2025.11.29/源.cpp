#define _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include<stdlib.h>
#define HASH_SIZE 11

int Hash1[HASH_SIZE];
int searchCount1[HASH_SIZE];
int searchCount2[HASH_SIZE];
//
//int Hashfunction(int num)
//{
//	return num % 7;
//}
//
//int Hashinsert(int num,int* count)
//{
//	int h=Hashfunction(num);
//	(*count) = 1;
//	if (Hash[h] == 0)
//		return h;
//	for (int d = 1; d <= HASH_SIZE / 2; d++)
//	{
//			(*count)++;
//			if (Hash[(h + d * d) % HASH_SIZE] == 0)
//				return (h + d * d) % HASH_SIZE;
//			(*count)++;
//			if (Hash[(h - d * d + HASH_SIZE) % HASH_SIZE] == 0)
//				return (h - d * d + HASH_SIZE) % HASH_SIZE;
//	}
//	return -1;
//}
//
//double calculateASL(int searchCount[], int n) {
//	int sum = 0;
//	for (int i = 0; i < n; i++) {
//		sum += searchCount[i];
//	}
//	return (double)sum / n;
//}
//
//int main()
//{
//	int data[] = { 9,1,23,14,55,20,84,27 };
//	int n = sizeof(data) / sizeof(data[0]);
//	for (int i = 0; i < HASH_SIZE; i++) {
//		Hash[i] = 0;
//		searchCount[i] = 0;
//	}
//	for (int i = 0; i < n; i++)
//	{
//		int count = 0;
//		int key=Hashinsert(data[i],&count);
//		if (key == -1) {
//			printf("数据%d插入失败：哈希表已满！\n", data[i]);
//			continue;
//		}
//		Hash[key] = data[i];
//		searchCount[i] = count;  // 保存当前关键字的查找次数
//		printf("数据%d：初始地址%d，查找次数%d次，插入地址%d\n",
//			data[i], Hashfunction(data[i]), count, key);
//	}
//	for (int i = 0; i < HASH_SIZE; i++)
//	{
//		if (Hash[i] == 0)
//			printf("空 ");
//		else
//			printf("%d ", Hash[i]);
//	}
//	double asl = calculateASL(searchCount, n);
//	printf("\n\n查找成功的平均查找长度（ASL）：%.3f\n", asl);
//	return 0;
//}


int Hashfunc(int num)
{
	return num * 3 % 11;
}

void initLinearHash() {
	for (int i = 0; i < HASH_SIZE; i++) {
		Hash1[i] = 0;
	}
}

int Hashinsert1(int num,int* count)
{
	int h=Hashfunc(num);
	(*count) = 1;
	if (Hash1[h] == 0)
		return h;
	for (int d = 1; d <= HASH_SIZE; d++)
	{
			(*count)++;
			if (Hash1[(h + d) % HASH_SIZE] == 0)
				return (h + d) % HASH_SIZE;
	}
	return -1;
}

void calculateLinearASL(int keys[], int n) {
	// 查找成功ASL
	int sumSucc = 0;
	for (int i = 0; i < n; i++) {
		sumSucc += searchCount1[i];
	}
	double aslSucc = (double)sumSucc / n;

	// 查找失败ASL
	int sumUnsucc = 0;
	for (int addr = 0; addr < HASH_SIZE; addr++) {
		int count = 0;
		int currAddr = addr;
		while (Hash1[currAddr] != 0 && count < HASH_SIZE) {
			currAddr = (currAddr + 1) % HASH_SIZE;
			count++;
		}
		sumUnsucc += (count + 1);  // 空地址本身算1次
	}
	double aslUnsucc = (double)sumUnsucc / HASH_SIZE;

	printf("\n线性探测法：\n");
	printf("查找成功ASL：%.3f\n", aslSucc);
	printf("查找失败ASL：%.3f\n", aslUnsucc);
}

typedef struct HashNode
{
	int data;
	struct HashNode* next;
}HashNode;

HashNode* Hash2[HASH_SIZE];

void initLinkHash() {
	for (int i = 0; i < HASH_SIZE; i++) {
		Hash2[i] = NULL;
	}
}

void Hashinsert2(int data, int* searchCount)
{
	int key = Hashfunc(data);
	HashNode* newNode = (HashNode*)malloc(sizeof(HashNode));
	newNode->data = data;
	newNode->next = NULL;
	int count = 1;
	if (Hash2[key] == NULL)
	{
		Hash2[key] = newNode;
	}
	else
	{
		count++;
		HashNode* p = Hash2[key];
		while (p->next != NULL)
		{
			p = p->next;
			count++;
		}
		p->next = newNode;
	}
	*searchCount = count;
}

void calculateLinkASL(int keys[], int n)
{
	// 查找成功ASL：所有关键字的查找次数之和 / 关键字个数
	int sumSucc = 0;
	int searchCount;
	for (int i = 0; i < n; i++) {
		Hashinsert2(keys[i], &searchCount);
		sumSucc += searchCount;
	}
	double aslSucc = (double)sumSucc / n;

	// 查找失败ASL：每个链表的探测次数之和 / 地址空间大小
	int sumUnsucc = 0;
	for (int addr = 0; addr < HASH_SIZE; addr++) {
		if (Hash2[addr] == NULL) {
			sumUnsucc += 1;  // 空链表：失败查找次数=1
		}
		else {
			// 非空链表：失败查找次数=链表长度
			HashNode* p = Hash2[addr];
			int len = 0;
			while (p != NULL) {
				len++;
				p = p->next;
			}
			sumUnsucc += len;
		}
	}
	double aslUnsucc = (double)sumUnsucc / HASH_SIZE;

	// 输出结果
	printf("\n=== 链地址法 ASL 计算 ===");
	printf("\n查找成功ASL：%.3f", aslSucc);
	printf("\n查找失败ASL：%.3f", aslUnsucc);
}

void printLinkHash() {
	printf("\n链地址法散列表（地址0~10）：");
	for (int i = 0; i < HASH_SIZE; i++) {
		printf("\n地址%d：", i);
		if (Hash2[i] == NULL) {
			printf("空");
			continue;
		}
		HashNode* p = Hash2[i];
		while (p != NULL) {
			printf("%d → ", p->data);
			p = p->next;
		}
		printf("NULL");
	}
}

void freeLinkHash() {
	for (int i = 0; i < HASH_SIZE; i++) {
		HashNode* p = Hash2[i];
		while (p != NULL) {
			HashNode* q = p;
			p = p->next;
			free(q);
		}
	}
}

int main()
{
	int data[] = {32,13,49,24,38,21,4,12};
	int n = sizeof(data) / sizeof(data[0]);
	printf("===== 线性探测法 构造散列表 =====");
	initLinearHash();
	for (int i = 0; i < n; i++) {
		int count = 0;
		int addr = Hashinsert1(data[i], &count);
		if (addr == -1) {
			printf("数据%d插入失败：哈希表已满！\n", data[i]);
			continue;
		}
		Hash1[addr] = data[i];
		searchCount1[i] = count;  // 记录查找次数
		printf("\n数据%d：初始地址%d，查找次数%d次，插入地址%d",
			data[i], Hashfunc(data[i]), count, addr);
	}

	// 输出线性探测法散列表
	printf("\n线性探测法散列表（地址0~10）：");
	for (int i = 0; i < HASH_SIZE; i++) {
		if (Hash1[i] == 0) {
			printf(" 空");
		}
		else {
			printf(" %d", Hash1[i]);
		}
	}

	// 计算线性探测法ASL
	calculateLinearASL(data, n);

	printf("\n===== 链地址法 构造散列表 =====");
	initLinkHash();          // 初始化链地址法散列表
	calculateLinkASL(data, n);  // 插入关键字+计算ASL
	printLinkHash();         // 输出链地址法散列表结构
	freeLinkHash();          // 释放内存
	return 0;
}