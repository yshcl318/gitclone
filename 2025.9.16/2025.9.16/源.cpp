#define  _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include<stdlib.h>

//typedef struct
//{
//	int *password;
//	int *number;
//	int length;
//	int capacity;
//}SqeList;
//
//SqeList* initSeqList(int capacity)
//{
//	SqeList* list = (SqeList*)malloc(sizeof(SqeList));
//	list->password= (int*)malloc(sizeof(int) * capacity);
//	list->number = (int*)malloc(sizeof(int) * capacity);
//	list->length = 0;
//	list->capacity = capacity;
//	return list;
//}
//
//void addElem(SqeList* list, int number, int password)
//{
//	if (list->length < list->capacity)
//	{
//		list->number[list->length] = number;
//		list->password[list->length] = password;
//		list->length++;
//	}
//}
//
//int removeElem(SqeList* list, int index)
//{
//	if (index < 0 || index >= list->length)
//		return -1;
//	int password = list->password[index];
//	for (int i = index; i < list->length - 1; i++)
//	{
//		list->number[i] = list->number[i + 1];
//		list->password[i] = list->password[i + 1];
//	}
//	list->length--;
//	return password;
//}
//
//void josephus(SqeList* list, int m)
//{
//	int curr = 0;
//	while (list->length > 0)
//	{
//		curr = (curr + m - 1) % list->length;
//		printf("%d ", list->number[curr]);
//		m = removeElem(list, curr);
//	}
//	printf("\n");
//}

typedef struct Node
{
	int password;
	int number;
	Node* next;
}Node;

Node* createList(int n) {
	Node* head = NULL, * prev = NULL, * curr;
	int i, password;
	for (i = 1; i <= n; i++) {
		curr = (Node*)malloc(sizeof(Node));
		printf("请输入第 %d 个人的密码: ", i);
		scanf("%d", &password);
		printf("\n");
		curr->number = i;
		curr->password = password;
		curr->next = NULL;
		if (head == NULL) {
			head = curr;
		}
		else {
			prev->next = curr;
		}
		prev = curr;
	}
	prev->next = head;
	return head;
}

void josephus(Node* head, int m)
{
	Node* curr = head;
	Node* prev = NULL;
	while (prev == NULL || prev->next != head)
		prev = prev == NULL ? head : prev->next;
	while (curr->next != curr)
	{
		int count = 1;
		while (count < m)
		{
			prev = curr;
			curr = curr->next;
			count++;
		}
		printf("%d ", curr->number);
		m = curr->password;
		prev->next = curr->next;
		Node* temp = curr;
		curr = curr->next;
		free(temp);
	}
	printf("%d\n", curr->number);
	free(curr);
}

int main()
{
	int n=0,m = 0;
	printf("请输入人数：");
	scanf("%d", &n);
	printf("\n请输入初始报数上限值：");
	scanf("%d", &m);
	printf("\n");
	/*SqeList* list = initSeqList(n);
	for (int i = 1; i <= n; i++)
	{
		int password = 0;
		printf("输入第%d位密码：", i);
		scanf("%d", &password);
		printf("\n");
		addElem(list, i, password);
	}
	printf("输出顺序：");
	josephus(list, m);
	free(list->password);
	free(list->number);
	free(list);*/
	Node* List = createList(n);
	printf("出列顺序：");
	josephus(List, m);
	return 0;
}