#define  _CRT_SECURE_NO_WARNINGS 1
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100  // 定义顺序表的最大容量

// 定义顺序表结构体
typedef struct {
    int data[MAX_SIZE];
    int length;
} SqList;

// 初始化顺序表
void InitList(SqList* L) {
    L->length = 0;
}

// 在顺序表中插入元素
void Insert(SqList* L, int X) {
    if (L->length == MAX_SIZE) {
        printf("顺序表已满，无法插入\n");
        return;
    }
    int i;
    for (i = L->length - 1; i >= 0 && L->data[i] > X; i--) {
        L->data[i + 1] = L->data[i];
    }
    L->data[i + 1] = X;
    L->length++;
}

// 打印顺序表
void PrintList(SqList L) {
    for (int i = 0; i < L.length; i++) {
        printf("%d ", L.data[i]);
    }
    printf("\n");
}

int main() {
    SqList L;
    InitList(&L);

    // 向顺序表中插入一些初始数据
    int arr[] = { 1, 3, 5, 7, 9 };
    for (int i = 0; i < sizeof(arr) / sizeof(arr[0]); i++) {
        Insert(&L, arr[i]);
    }

    int X = 4;  // 要插入的元素
    Insert(&L, X);

    PrintList(L);

    return 0;
}