#define  _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include<stdlib.h>
#define MAXSIZE 100
typedef int ElemType;
typedef struct node
{
	ElemType data;
	struct node* next;
}Node;

typedef struct
{
	ElemType* data;
	int length;
}SeqList;

SeqList* initSeqList()
{
	SeqList* L = (SeqList*)malloc(sizeof(SeqList));
	L->data = (ElemType*)malloc(sizeof(ElemType) * MAXSIZE);
	if (!L->data)
		exit(1);
	L->length = 0;
	return L;
}

Node* initList()
{
	Node* head = (Node*)malloc(sizeof(Node));
	head->data = 0;
	head->next = NULL;
	return head;
}

void listNode(Node* L)
{
	Node* p = L->next;
	while (p != NULL)
	{
		printf("%d\n", p->data);
		p = p->next;
	}
	printf("\n");
}

Node* get_tail(Node* L)
{
	Node* p = L;
	while (p->next != NULL)
		p = p->next;
	return p;
}

Node* inserttail(Node* tail, ElemType e)
{
	Node* p = (Node*)malloc(sizeof(Node));
	p->data = e;
	tail->next = p;
	p->next = NULL;
	return p;
}

Node* mergeAndReverse(Node*la,Node*lb)
{
	Node lc;
	lc.next = NULL;
	Node* p = &lc;
	while (la && lb)
	{
		if (la->data <= lb->data)
		{
			p->next = la;
			la = la->next;
		}
		else
		{
			p->next = lb;
			lb = lb->next;
		}
		p = p->next;
	}
	p->next = la ? la : lb;
	Node* prev = NULL;
	Node* curr = lc.next;
	Node* next = NULL;
	while (curr)
	{
		next = curr->next;
		curr->next = prev;
		prev = curr;
		curr = next;
	}
	Node* head = initList();
	head->next = prev;
	return head;
}

void getIntersection(Node* a, Node* b)
{
	Node* m = a->next;
	Node* n = b->next;
	Node* p = a;
	Node* temp;
	while (m != NULL && n != NULL)
	{
		if (m->data == n->data)
		{
			p->next = m;
			p = m;
			m = m->next;
			n = n->next;
		}
		else if (m->data < n->data)
		{
			temp = m;
			m = m->next;
			free(temp);
		}
		else
			n = n->next;
	}
	while (m != NULL) {
		temp = m;
		m = m->next;
		free(temp);
	}
	p->next = NULL;
}

Node* reverseLinkedList(Node* p)
{
	Node* next = NULL;
	Node* curr=p->next;
	Node* prev = NULL;
	while (curr)
	{
		next = curr->next;
		curr->next = prev;
		prev = curr;
		curr = next;
	}
	p->next = prev;
	return p;
}

void deleteRange(Node* head, ElemType mink, ElemType maxk)
{
	Node* p = head;
	Node* temp = NULL;
	while (p->next != NULL)
	{
		if (p->next->data >= mink && p->next->data <= maxk)
		{
			temp = p->next;
			p->next = p->next->next;
			free(temp);
		}
		else
			p = p->next;
	}
}

void freeList( Node* head) {
	Node* temp;
	while (head) {
		temp = head;
		head = head->next;
		free(temp);
	}
}

void destroyList(SeqList* L) 
{
	free(L->data);
	L->data = NULL;
	L->length = 0;
}

int append(SeqList* L, ElemType e)
{
	if (L->length >= MAXSIZE)
	{
		printf("ÄÚ´æÒÑÂú\n");
		return 0;
	}
	L->data[L->length] = e;
	L->length++;
	return 1;
}

void listElem(SeqList* L)
{
	for (int i = 0; i < L->length; i++)
		printf("%d ", L->data[i]);
	printf("\n");
}

void deleteAllItem(SeqList* L, int item)
{
	int j = 0;
	for (int i = 0; i < L->length; i++) 
	{
		if (L->data[i] != item) {
			L->data[j++] = L->data[i];
		}
	}
	L->length = j;
}

int main(int argc, char const* agrc[])
{
	/*Node* Lista = initList();
	Node* taila = get_tail(Lista);
	taila = inserttail(taila, 10);
	taila = inserttail(taila, 20);
	taila = inserttail(taila, 30);
	listNode(Lista);
	Node* Listb = initList();
	Node* tailb = get_tail(Listb);
	tailb = inserttail(tailb, 20);
	tailb = inserttail(tailb, 25);
	tailb = inserttail(tailb, 30);
	listNode(Listb);*/
	//Node* result = mergeAndReverse(Lista->next, Listb->next);
	//listNode(result);
	//freeList(result);
	/*getIntersection(Lista, Listb);
	listNode(Lista);*/
	/*Lista=reverseLinkedList(Lista);
	listNode(Lista);*/
	/*ElemType mink = 0;
	ElemType maxk = 0;
	printf("input:mink,maxk:");
	scanf("%d,%d", &mink, &maxk);
	printf("\n");
	deleteRange(Lista, mink, maxk);
	listNode(Lista);*/
	/*free(Lista);
	free(Listb);*/
	SeqList* list = initSeqList();
	append(list, 45);
	append(list, 43);
	append(list, 12);
	append(list, 4);
	append(list, 5);
	append(list, 84);
	append(list, 4);
	append(list, 75);
	append(list, 4);
	listElem(list);
	int item = 0;
	printf("item:");
	scanf("%d", &item);
	printf("\n");
	deleteAllItem(list, item);
	listElem(list);
	destroyList(list);
	return 0;
}