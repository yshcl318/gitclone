#define _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#define HASH_SIZE 101

typedef struct
{
	char name[20];
	char pinyin[20];
}Province;

typedef struct HashNode
{
	Province data;
	struct HashNode* next;
}HashNode;

typedef struct
{
    HashNode* table[HASH_SIZE];
}HashTable;

Province provinces[] = {
    {"北京市", "beijing"},
    {"天津市", "tianjin"},
    {"上海市", "shanghai"},
    {"重庆市", "chongqing"},
    {"河北省", "hebei"},
    {"山西省", "shanxi"},
    {"辽宁省", "liaoning"},
    {"吉林省", "jilin"},
    {"黑龙江省", "heilongjiang"},
    {"江苏省", "jiangsu"},
    {"浙江省", "zhejiang"},
    {"安徽省", "anhui"},
    {"福建省", "fujian"},
    {"江西省", "jiangxi"},
    {"山东省", "shandong"},
    {"河南省", "henan"},
    {"湖北省", "hubei"},
    {"湖南省", "hunan"},
    {"广东省", "guangdong"},
    {"海南省", "hainan"},
    {"四川省", "sichuan"},
    {"贵州省", "guizhou"},
    {"云南省", "yunnan"},
    {"陕西省", "shaanxi"},
    {"甘肃省", "gansu"},
    {"青海省", "qinghai"},
    {"台湾省", "taiwan"},
    {"内蒙古自治区", "neimenggu"},
    {"广西壮族自治区", "guangxi"},
    {"西藏自治区", "xizang"},
    {"宁夏回族自治区", "ningxia"},
    {"新疆维吾尔自治区", "xinjiang"},
    {"香港特别行政区", "xianggang"},
    {"澳门特别行政区", "aomen"}
};

#define PROVINCE_COUNT (sizeof(provinces) / sizeof(Province))

int Hashfunction(char pinyin[])
{
    int hash = 0;
    int len = strlen(pinyin);
    for (int i = 0; i < len; i++)
        hash += (tolower(pinyin[i]) - 'a') * (i + 1);
    return hash % HASH_SIZE;
}

void initHashTable(HashTable* t)
{
    for (int i = 0; i < HASH_SIZE; i++)
        t->table[i] = NULL;
}

void insertHashTable(HashTable* t, Province* prov)
{
    int index = Hashfunction(prov->pinyin);
    HashNode* newnode = (HashNode*)malloc(sizeof(HashNode));
    if (newnode == NULL)
    {
        printf("error!");
        exit(1);
    }
    strcpy(newnode->data.name, prov->name);
    strcpy(newnode->data.pinyin, prov->pinyin);
    newnode->next = NULL;
    if (t->table[index] == NULL)
        t->table[index] = newnode;
    else
    {
        newnode->next = t->table[index];
        t->table[index] = newnode;
    }
}

int strcasecmp(const char* s1, const char* s2) {
    while (*s1 && *s2) {
        char c1 = tolower((unsigned char)*s1);
        char c2 = tolower((unsigned char)*s2);
        if (c1 != c2) {
            return c1 - c2;
        }
        s1++;
        s2++;
    }
    return tolower((unsigned char)*s1) - tolower((unsigned char)*s2);
}

Province* searchHashTable(HashTable* t, char pinyin[])
{
    int index = Hashfunction(pinyin);
    HashNode* p = t->table[index];

    while (p != NULL) {
        if (strcasecmp(p->data.pinyin, pinyin) == 0) {
            return &(p->data);
        }
        p = p->next;
    }
    return NULL;
}

void buildHashTable(HashTable* t)
{
    initHashTable(t);
    for (int i = 0; i < PROVINCE_COUNT; i++)
    {
        if (searchHashTable(t,provinces[i].pinyin))
        {
            printf("已存在!");
            continue;
        }
        insertHashTable(t, &provinces[i]);
    }
    printf("哈希表构建完成！共插入%d个省级行政区\n", PROVINCE_COUNT);
}

void destroyHashTable(HashTable* t) {
    for (int i = 0; i < HASH_SIZE; i++) {
        HashNode* p = t->table[i];
        while (p != NULL) {
            HashNode* temp = p;
            p = p->next;
            free(temp);
        }
        t->table[i] = NULL;
    }
    printf("哈希表已销毁！\n");
}

void printConflictStatus(HashTable* t) {
    printf("\n=== 哈希表冲突状态 ===\n");
    int conflictBucket = 0;  // 有冲突的桶数
    int maxNode = 0;         // 单个桶最大节点数
    for (int i = 0; i < HASH_SIZE; i++) {
        int count = 0;
        HashNode* p = t->table[i];
        // 统计桶内节点数
        while (p != NULL) {
            count++;
            p = p->next;
        }
        // 打印冲突桶详情
        if (count > 1) {
            conflictBucket++;
            maxNode = (count > maxNode) ? count : maxNode;
            printf("桶[%3d]（冲突）：%d个节点 - ", i, count);
            p = t->table[i];
            while (p != NULL) {
                printf("%s(%s) ", p->data.pinyin, p->data.name);
                p = p->next;
            }
            printf("\n");
        }
    }
    printf("冲突桶数：%d，单个桶最大节点数：%d\n", conflictBucket, maxNode);
    printf("======================\n");
}

int main() {
    HashTable t;
    buildHashTable(&t);

    printConflictStatus(&t);

    // 查找测试（覆盖关键场景）
    char testPinyins[][20] = {
        "shaanxi",    // 陕西（区分山西）
        "shanxi",     // 山西（区分陕西）
        "jiangxi",    // 江西（冲突节点）
        "qinghai",    // 青海（冲突节点）
        "beijing",    // 北京（无冲突）
        "aomen",      // 澳门（无冲突）
        "invalid",    // 不存在
        "GUANGDONG"   // 大写测试
    };

    printf("\n=== 查找测试结果 ===\n");
    int testCount = sizeof(testPinyins) / sizeof(testPinyins[0]);
    for (int i = 0; i < testCount; i++) {
        Province* res = searchHashTable(&t, testPinyins[i]);
        if (res) {
            printf("输入「%s」-> 找到：%s\n", testPinyins[i], res->name);
        }
        else {
            printf("输入「%s」-> 未找到\n", testPinyins[i]);
        }
    }

    destroyHashTable(&t);
    return 0;
}