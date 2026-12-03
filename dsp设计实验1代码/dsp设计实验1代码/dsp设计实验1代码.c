#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

Node* newNode(int v) {
    Node* p = (Node*)malloc(sizeof(Node));
    p->data = v;
    p->next = NULL;
    return p;
}

void freeList(Node* h) {
    Node* t;
    while (h) {
        t = h;
        h = h->next;
        free(t);
    }
}

// 读取一个超长整数，返回低位在前的链表
Node* readNum(FILE* f) {
    Node* h = NULL;
    int c;
    while ((c = fgetc(f)) != EOF && isspace(c));
    if (c == EOF) return NULL;

    Node* cur = NULL;
    while (isdigit(c)) {
        if (!h) {
            h = newNode(c - '0');
            cur = h;
        }
        else {
            cur->next = newNode(c - '0');
            cur = cur->next;
        }
        c = fgetc(f);
    }
    ungetc(c, f);

    // 反转成低位在前
    Node* prev = NULL, * temp;
    cur = h;
    while (cur) {
        temp = cur->next;
        cur->next = prev;
        prev = cur;
        cur = temp;
    }
    return prev;
}

// 计算链表长度
int listLen(Node* h) {
    int len = 0;
    while (h) {
        len++;
        h = h->next;
    }
    return len;
}

// 比较两个正数的大小（低位在前的链表）
// 返回值：1表示a>b, -1表示a<b, 0表示相等
int comp(Node* a, Node* b) {
    // 先计算长度
    int la = listLen(a);
    int lb = listLen(b);

    if (la != lb) return la > lb ? 1 : -1;

    // 长度相同，从高位比较
    // 将链表数据存入数组
    int* arrA = (int*)malloc(la * sizeof(int));
    int* arrB = (int*)malloc(lb * sizeof(int));

    Node* p = a;
    for (int i = 0; i < la; i++) {
        arrA[i] = p->data;
        p = p->next;
    }

    p = b;
    for (int i = 0; i < lb; i++) {
        arrB[i] = p->data;
        p = p->next;
    }

    // 从高位（数组末尾）开始比较
    for (int i = la - 1; i >= 0; i--) {
        if (arrA[i] != arrB[i]) {
            int result = arrA[i] > arrB[i] ? 1 : -1;
            free(arrA);
            free(arrB);
            return result;
        }
    }

    free(arrA);
    free(arrB);
    return 0;
}

// 加法：返回低位在前的链表
Node* add(Node* a, Node* b) {
    Node* res = NULL;
    Node* tail = NULL;
    int carry = 0;

    while (a || b || carry) {
        int s = carry;
        if (a) { s += a->data; a = a->next; }
        if (b) { s += b->data; b = b->next; }
        carry = s / 10;

        Node* p = newNode(s % 10);
        if (!res) {
            res = tail = p;
        }
        else {
            tail->next = p;
            tail = p;
        }
    }
    return res;
}

// 减法：a - b, a >= b, 返回低位在前的链表
Node* sub(Node* a, Node* b) {
    Node* res = NULL;
    Node* tail = NULL;
    int borrow = 0;

    while (a || b) {
        int v = (a ? a->data : 0) - borrow;
        if (b) { v -= b->data; b = b->next; }

        borrow = 0;
        if (v < 0) {
            v += 10;
            borrow = 1;
        }

        Node* p = newNode(v);
        if (!res) {
            res = tail = p;
        }
        else {
            tail->next = p;
            tail = p;
        }

        if (a) a = a->next;
    }
    return res;
}

// 乘法：返回低位在前的链表
Node* multiply(Node* a, Node* b) {
    int lenA = listLen(a);
    int lenB = listLen(b);

    // 结果最多有 lenA + lenB 位
    int* result = (int*)calloc(lenA + lenB, sizeof(int));

    int i = 0;
    Node* pa = a;
    while (pa) {
        int j = 0;
        Node* pb = b;
        while (pb) {
            result[i + j] += pa->data * pb->data;
            result[i + j + 1] += result[i + j] / 10;
            result[i + j] %= 10;
            pb = pb->next;
            j++;
        }
        pa = pa->next;
        i++;
    }

    // 处理进位
    for (int k = 0; k < lenA + lenB - 1; k++) {
        result[k + 1] += result[k] / 10;
        result[k] %= 10;
    }

    // 构建链表（低位在前）
    Node* res = NULL;
    Node* tail = NULL;

    // 找到最后一个非零位
    int lastNonZero = lenA + lenB - 1;
    while (lastNonZero > 0 && result[lastNonZero] == 0) {
        lastNonZero--;
    }

    for (int k = 0; k <= lastNonZero; k++) {
        Node* p = newNode(result[k]);
        if (!res) {
            res = tail = p;
        }
        else {
            tail->next = p;
            tail = p;
        }
    }

    free(result);
    return res;
}

// 输出结果（低位在前的链表）
void printToFile(FILE* f, Node* h, int neg) {
    if (!h) {
        fprintf(f, "0\n");
        return;
    }

    if (neg) fprintf(f, "-");

    // 将链表转换为字符串（反转后为高位在前）
    int len = listLen(h);
    char* str = (char*)malloc((len + 1) * sizeof(char));
    Node* p = h;
    for (int i = len - 1; i >= 0; i--) {
        str[i] = p->data + '0';
        p = p->next;
    }
    str[len] = '\0';

    // 去掉前导零
    int start = 0;
    while (start < len - 1 && str[start] == '0') {
        start++;
    }

    fprintf(f, "%s\n", str + start);

    free(str);
}

int main() {
    FILE* fin = fopen("in.txt", "r");
    FILE* fout = fopen("out.txt", "w");
    if (!fin || !fout) {
        printf("文件打开失败\n");
        return 1;
    }

    int n = 0;
    fscanf(fin, "%d", &n);

    for (int i = 0; i < n; i++) {
        Node* A = readNum(fin);
        Node* B = readNum(fin);

        char op;
        fscanf(fin, " %c", &op);

        Node* res = NULL;
        int neg = 0;

        if (op == '+') {
            res = add(A, B);
        }
        else if (op == '-') {
            int cmp = comp(A, B);
            if (cmp == 0) {
                res = newNode(0);
            }
            else if (cmp > 0) {
                res = sub(A, B);
            }
            else {
                res = sub(B, A);
                neg = 1;
            }
        }
        else if (op == '*') {
            res = multiply(A, B);
        }

        printToFile(fout, res, neg);

        freeList(A);
        freeList(B);
        freeList(res);
    }

    fclose(fin);
    fclose(fout);
    return 0;
}
