#define  _CRT_SECURE_NO_WARNINGS 1
//#include <stdio.h>
//#include <stdlib.h>
//#include <string.h>
//
//#define MAX_SIZE 100
//
//// 栈结构定义
//typedef struct {
//    char data[MAX_SIZE];
//    int top;
//} Stack;
//
//// 栈初始化
//void InitStack(Stack* s) {
//    s->top = -1;
//}
//
//// 进栈
//int Push(Stack* s, char c) {
//    if (s->top == MAX_SIZE - 1) {
//        printf("栈满\n");
//        return 0;
//    }
//    s->data[++(s->top)] = c;
//    return 1;
//}
//
//// 出栈
//int Pop(Stack* s, char* c) {
//    if (s->top == -1) {
//        printf("栈空\n");
//        return 0;
//    }
//    *c = s->data[(s->top)--];
//    return 1;
//}
//
//// 判断是否为回文
//int IsPalindrome(char* str) {
//    Stack s;
//    InitStack(&s);
//    int len = strlen(str);
//    int i;
//    char c;
//    // 将前半部分字符入栈
//    for (i = 0; i < len / 2; i++) {
//        Push(&s, str[i]);
//    }
//    // 若字符个数为奇数，跳过中间字符
//    if (len % 2 != 0) {
//        i++;
//    }
//    // 比较后半部分字符与栈中弹出的字符
//    for (; i < len; i++) {
//        Pop(&s, &c);
//        if (c != str[i]) {
//            return 0; // 不是回文
//        }
//    }
//    return 1; // 是回文
//}
//
//int main() {
//    char str[MAX_SIZE];
//    printf("请输入字符序列：");
//    scanf("%s", str);
//    if (IsPalindrome(str)) {
//        printf("是回文\n");
//    }
//    else {
//        printf("不是回文\n");
//    }
//    return 0;
//}
//#include <stdio.h>
//#include <stdlib.h>
//
//// 定义栈中元素的类型，这里假设为 int
//typedef int SElemType;
//
//// 双栈数据结构定义
//typedef struct {
//    int top[2], bot[2];   // 两个栈的栈顶和栈底指针
//    SElemType* V;         // 栈数组
//    int m;                // 栈最大可容纳的元素个数
//} DblStack;
//
//// 双栈初始化函数
//void InitDblStack(DblStack* s, int size) {
//    s->m = size;
//    // 为栈数组分配内存
//    s->V = (SElemType*)malloc(size * sizeof(SElemType));
//    if (!s->V) {
//        printf("内存分配失败\n");
//        exit(1);
//    }
//    // 0号栈栈底在数组起始位置，栈顶初始为 -1（表示空栈）
//    s->bot[0] = 0;
//    s->top[0] = -1;
//    // 1号栈栈底在数组末尾位置，栈顶初始为 size（表示空栈）
//    s->bot[1] = size - 1;
//    s->top[1] = size;
//}
//
//// 判断栈空函数，stackNum 为 0 或 1，分别对应两个栈
//int IsEmpty(DblStack* s, int stackNum) {
//    if (stackNum == 0) {
//        // 0号栈栈顶指针为 -1 时为空
//        return s->top[0] == -1;
//    }
//    else {
//        // 1号栈栈顶指针为 m 时为空
//        return s->top[1] == s->m;
//    }
//}
//
//// 判断栈满函数
//int IsFull(DblStack* s) {
//    // 当两个栈顶指针相邻时，栈满
//    return s->top[0] + 1 == s->top[1];
//}
//
//// 进栈函数，stackNum 为 0 或 1，e 为要进栈的元素
//int Push(DblStack* s, int stackNum, SElemType e) {
//    // 先判断栈是否已满
//    if (IsFull(s)) {
//        printf("栈满，无法进栈\n");
//        return 0;
//    }
//    if (stackNum == 0) {
//        // 0号栈从左向右进栈，栈顶指针加 1
//        s->V[++(s->top[0])] = e;
//    }
//    else {
//        // 1号栈从右向左进栈，栈顶指针减 1
//        s->V[--(s->top[1])] = e;
//    }
//    return 1;
//}
//
//// 出栈函数，stackNum 为 0 或 1，e 用来存储出栈的元素
//int Pop(DblStack* s, int stackNum, SElemType* e) {
//    // 先判断栈是否为空
//    if (IsEmpty(s, stackNum)) {
//        printf("栈空，无法出栈\n");
//        return 0;
//    }
//    if (stackNum == 0) {
//        // 0号栈出栈，栈顶指针减 1
//        *e = s->V[(s->top[0])--];
//    }
//    else {
//        // 1号栈出栈，栈顶指针加 1
//        *e = s->V[(s->top[1])++];
//    }
//    return 1;
//}
//
//// 测试函数
//int main() {
//    DblStack s;
//    // 初始化双栈，数组大小为 10
//    InitDblStack(&s, 10);
//
//    // 测试进栈
//    Push(&s, 0, 1);
//    Push(&s, 0, 2);
//    Push(&s, 1, 3);
//    Push(&s, 1, 4);
//
//    // 测试出栈
//    SElemType e;
//    Pop(&s, 0, &e);
//    printf("0号栈出栈元素：%d\n", e);
//    Pop(&s, 1, &e);
//    printf("1号栈出栈元素：%d\n", e);
//
//    // 释放内存
//    free(s.V);
//    return 0;
//}
//#include <stdio.h>
//#include <stdlib.h>
//
//// 队列节点结构
//typedef struct Node {
//    int data;
//    struct Node* next;
//} Node;
//
//// 队列结构（仅含队尾指针）
//typedef struct {
//    Node* rear;
//} Queue;
//
//// 置空队列
//void InitQueue(Queue* q) {
//    // 创建头结点
//    Node* head = (Node*)malloc(sizeof(Node));
//    if (!head) {
//        printf("内存分配失败\n");
//        exit(1);
//    }
//    head->next = head; // 头结点指向自身，形成循环
//    q->rear = head;    // 队尾指针指向头结点
//}
//
//// 判断队列是否为空
//int IsEmpty(Queue* q) {
//    // 队尾指针指向头结点，且头结点的 next 指向自身，说明队列为空
//    return q->rear->next == q->rear;
//}
//
//// 入队
//int EnQueue(Queue* q, int x) {
//    Node* newNode = (Node*)malloc(sizeof(Node));
//    if (!newNode) {
//        printf("内存分配失败\n");
//        return 0;
//    }
//    newNode->data = x;
//    // 新节点的 next 指向头结点
//    newNode->next = q->rear->next;
//    // 原队尾节点的 next 指向新节点
//    q->rear->next = newNode;
//    // 队尾指针指向新节点
//    q->rear = newNode;
//    return 1;
//}
//
//// 出队
//int DeQueue(Queue* q, int* x) {
//    if (IsEmpty(q)) {
//        printf("队列为空，无法出队\n");
//        return 0;
//    }
//    Node* head = q->rear->next; // 头结点
//    Node* front = head->next;   // 队头节点
//    if (front == q->rear) {     // 队列中只有一个元素（非头结点）
//        q->rear = head;         // 队尾指针指向头结点
//    }
//    *x = front->data;
//    head->next = front->next;   // 头结点的 next 指向队头节点的下一个节点
//    free(front);
//    return 1;
//}
//
//// 测试函数
//int main() {
//    Queue q;
//    InitQueue(&q);
//
//    // 入队测试
//    EnQueue(&q, 1);
//    EnQueue(&q, 2);
//    EnQueue(&q, 3);
//
//    // 出队测试
//    int val;
//    while (DeQueue(&q, &val)) {
//        printf("出队元素：%d\n", val);
//    }
//
//    return 0;
//}
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

// 循环队列结构
typedef struct {
    int Q[MAX_SIZE];
    int front, rear;
    int tag; // tag=0 表示空，tag=1 表示满
} CQueue;

// 初始化队列
void InitCQueue(CQueue* q) {
    q->front = q->rear = 0;
    q->tag = 0;
}

// 插入（入队）算法
int EnQueue(CQueue* q, int x) {
    if (q->front == q->rear && q->tag == 1) { // 队列满
        printf("队列已满，无法入队\n");
        return 0;
    }
    q->Q[q->rear] = x;
    q->rear = (q->rear + 1) % MAX_SIZE;
    q->tag = 1; // 入队后可能满，置 tag 为 1
    return 1;
}

// 删除（出队）算法
int DeQueue(CQueue* q, int* x) {
    if (q->front == q->rear && q->tag == 0) { // 队列空
        printf("队列为空，无法出队\n");
        return 0;
    }
    *x = q->Q[q->front];
    q->front = (q->front + 1) % MAX_SIZE;
    q->tag = 0; // 出队后可能空，置 tag 为 0
    return 1;
}

// 测试函数
int main() {
    CQueue q;
    InitCQueue(&q);

    // 入队测试
    EnQueue(&q, 10);
    EnQueue(&q, 20);
    EnQueue(&q, 30);

    // 出队测试
    int val;
    while (DeQueue(&q, &val)) {
        printf("出队元素：%d\n", val);
    }

    return 0;
}