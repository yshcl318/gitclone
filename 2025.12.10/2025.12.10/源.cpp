//#define _CRT_SECURE_NO_WARNINGS 1
//#include<stdio.h>
//#include<stdlib.h>
//
//typedef struct Node
//{
//	int data;
//	struct Node* next;
//}Node;
//
//Node* initList()
//{
//	Node* head = (Node*)malloc(sizeof(Node));
//	if (head == NULL) {
//		perror("malloc failed");
//		exit(EXIT_FAILURE);
//	}
//	head->data = 0;
//	head->next = NULL;
//	return head;
//}
//
//void insert(Node* L, int num)
//{
//	Node* p = (Node*)malloc(sizeof(Node));
//	if (p == NULL) {
//		perror("malloc failed");
//		exit(EXIT_FAILURE);
//	}
//	p->data = num;
//	p->next = L->next;
//	L->next = p;
//	L->data++;
//}
//
//Node* seek(Node* L, int num)
//{
//	if (L == NULL) return NULL;
//	Node* p = L->next;
//	while (p != NULL)
//	{
//		if (p->data == num)
//			return p;
//		p = p->next;
//	}
//	return NULL;
//}
//
//void listNode(Node* L)
//{
//	Node* p = L->next;
//	while (p != NULL)
//	{
//		printf("%d ", p->data);
//		p = p->next;
//	}
//	printf("\n");
//}
//
//void desstroy(Node** L)
//{
//	if (L == NULL || *L == NULL)return;
//	Node* p = NULL;
//	while (*L != NULL)
//	{
//		p = (*L)->next;
//		free(*L);
//		(*L) = p;
//	}
//	(*L) = NULL;
//}
//
//void sort(Node* L)
//{
//	if (L == NULL || L->next == NULL) {
//		return;
//	}
//	Node* p = L->next;
//	Node* q = p;
//	int num = 0;
//	while (p != NULL)
//	{
//		if (p->data < q->data)
//			q = p;
//		p = p->next;
//	}
//	num = q->data;
//	q->data = L->next->data;
//	L->next->data = num;
//	sort(L->next);
//}
//
//int main()
//{
//	Node* list = initList();
//	insert(list, 54);
//	insert(list, 87);
//	insert(list, 51);
//	insert(list, 34);
//	insert(list, 47);
//	insert(list, 5);
//	insert(list, 4);
//	insert(list, 32);
//	listNode(list);
//	sort(list);
//	printf("≈≈–Ú∫Û£∫\n");
//	listNode(list);
//	desstroy(&list);
//	return 0;
//}
//
//
//#define _CRT_SECURE_NO_WARNINGS 1
//#include<stdio.h>
//#include<stdlib.h>
//
//typedef struct Node
//{
//	int data;
//	struct Node* next;
//	struct Node* prev;
//}Node;
//
//Node* initList()
//{
//	Node* head = (Node*)malloc(sizeof(Node));
//	if (head == NULL) {
//		perror("malloc failed");
//		exit(EXIT_FAILURE);
//	}
//	head->data = 0;
//	head->next = NULL;
//	head->prev = NULL;
//	return head;
//}
//
//void insert(Node* L, int num)
//{
//	Node* p = (Node*)malloc(sizeof(Node));
//	if (p == NULL) {
//		perror("malloc failed");
//		exit(EXIT_FAILURE);
//	}
//	p->data = num;
//	p->next = L->next;
//	p->prev = L;
//	if (L->next != NULL) {
//		L->next->prev = p;
//	}
//	L->next = p;
//	L->data++;
//}
//
//Node* seek(Node* L, int num)
//{
//	if (L == NULL) return NULL;
//	Node* p = L->next;
//	while (p != NULL)
//	{
//		if (p->data == num)
//			return p;
//		p = p->next;
//	}
//	return NULL;
//}
//
//void listNode(Node* L)
//{
//	Node* p = L->next;
//	while (p != NULL)
//	{
//		printf("%d ", p->data);
//		p = p->next;
//	}
//	printf("\n");
//}
//
//void desstroy(Node** L)
//{
//	if (L == NULL || *L == NULL)return;
//	Node* p = NULL;
//	while (*L != NULL)
//	{
//		p = (*L)->next;
//		free(*L);
//		(*L) = p;
//	}
//	(*L) = NULL;
//}
//
//void sort(Node* L)
//{
//	if (L == NULL || L->next == NULL || L->next->next == NULL) {
//		return;
//	}
//	Node* left = L->next;
//	Node* right = L;
//	while (right->next != NULL) { 
//		right = right->next;
//	}
//	int swapped = 1;
//	while (left != right && swapped)
//	{
//		swapped = 0;
//		Node* p = L->next;
//		while (p != right)
//		{
//			if (p->data > p->next->data)
//			{
//				int temp = p->data;
//				p->data = p->next->data;
//				p->next->data = temp;
//				swapped = 1;
//			}
//			p = p->next;
//		}
//		right = right->prev;
//		if (!swapped)break;
//		swapped = 0;
//		p = right;
//		while (p != left)
//		{
//			if (p->data < p->prev->data)
//			{
//				int temp = p->data;
//				p->data = p->prev->data;
//				p->prev->data = temp;
//				swapped = 1;
//			}
//			p = p->prev;
//		}
//		left = left->next;
//	}
//}
//
//int main()
//{
//	Node* list = initList();
//	int nums[] = { 54, 87, 51, 34, 47, 5, 4, 32, 48, 2, 78, 65, 87 };
//	int n = sizeof(nums) / sizeof(nums[0]);
//	for (int i = 0; i < n; i++) {
//		insert(list, nums[i]);
//	}
//	listNode(list);
//	sort(list);
//	printf("≈≈–Ú∫Û£∫\n");
//	listNode(list);
//	desstroy(&list);
//	return 0;
//}

#define _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include<stdlib.h>

void sort(int num[],int n)
{
	int left = 0;
	int right = n - 1;
	while (left < right)
	{
		while (left < right && num[left] < 0)
			left++;
		while (left < right && num[right] >= 0)
			right--;
		if (left < right) {
			int temp = num[left];
			num[left] = num[right];
			num[right] = temp;
		}
	}
}

int main()
{
	int num[] = { 3, -2, 5, -8, -1, 0, 7, -4 };
	int n = sizeof(num) / sizeof(num[0]);
	for (int i = 0; i < n; i++) {
		printf("%d ", num[i]);
	}
	printf("\n");
	sort(num,n);
	printf("≈≈–Ú∫Û\n");
	for (int i = 0; i < n; i++) {
		printf("%d ", num[i]);
	}
	printf("\n");
	return 0;
}