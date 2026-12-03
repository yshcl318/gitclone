#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 300007
#define PHONE_LEN 12

typedef struct Node {
    char phone[PHONE_LEN];
    int count;
    struct Node* next;
} Node;

Node* hashTable[HASH_SIZE];

unsigned int hash(char* str) {
    unsigned int seed = 151;
    unsigned int h = 0;
    while (*str) {
        h = h * seed + (*str++);
    }
    return h % HASH_SIZE;
}

Node* findOrInsert(char* phone) {
    unsigned int idx = hash(phone);
    Node* p = hashTable[idx];

    while (p) {
        if (strcmp(p->phone, phone) == 0) {
            return p;
        }
        p = p->next;
    }

    p = (Node*)malloc(sizeof(Node));
    strcpy(p->phone, phone);
    p->count = 0;
    p->next = hashTable[idx];
    hashTable[idx] = p;

    return p;
}

void freeHash() {
    for (int i = 0; i < HASH_SIZE; i++) {
        Node* p = hashTable[i];
        while (p) {
            Node* temp = p;
            p = p->next;
            free(temp);
        }
    }
}

int main() {
    FILE* fp;
    int n;
    char caller[PHONE_LEN], callee[PHONE_LEN];

    // 打开文件
    fp = fopen("telephone6.txt", "r");
    if (fp == NULL) {
        printf("无法打开文件\n");
        return 1;
    }

    // 读取记录数
    fscanf(fp, "%d", &n);

    // 处理每条通话记录
    for (int i = 0; i < n; i++) {
        fscanf(fp, "%s %s", caller, callee);

        // 记录主叫
        Node* node = findOrInsert(caller);
        node->count++;

        // 记录被叫
        node = findOrInsert(callee);
        node->count++;
    }

    fclose(fp);

    // 查找通话次数最多的狂人
    int maxCount = 0;
    int crazyCount = 0;  // 并列狂人人数
    char minPhone[PHONE_LEN] = "";

    for (int i = 0; i < HASH_SIZE; i++) {
        Node* p = hashTable[i];
        while (p) {
            if (p->count > maxCount) {
                maxCount = p->count;
                strcpy(minPhone, p->phone);
                crazyCount = 1;
            }
            else if (p->count == maxCount) {
                crazyCount++;
                if (strcmp(p->phone, minPhone) < 0) {
                    strcpy(minPhone, p->phone);
                }
            }
            p = p->next;
        }
    }

    // 输出结果
    if (crazyCount == 1) {
        printf("%s %d\n", minPhone, maxCount);
    }
    else {
        printf("%s %d %d\n", minPhone, maxCount, crazyCount);
    }

    freeHash();
    return 0;
}
