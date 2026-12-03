#define _CRT_SECURE_NO_WARNINGS 1
#include <stdio.h>

#define MAX_SIZE 100
#define UNIVERSE_SIZE 100 

// 判断元素是否在集合中
int isInSet(int element, int set[], int size) {
    for (int i = 0; i < size; i++) {
        if (set[i] == element) {
            return 1;
        }
    }
    return 0; 
}

// 打印集合
void printSet(int set[], int size) {
    printf("{ ");
    for (int i = 0; i < size; i++) {
        printf("%d", set[i]);
        if (i < size - 1) {
            printf(", ");
        }
    }
    printf(" }\n");
}

// 输入集合（自动去重）
void inputSet(int set[], int* size, const char* prompt) {
    int element;
    *size = 0;

    printf("%s（元素范围0~%d，输入-1结束）：\n", prompt, UNIVERSE_SIZE - 1);
    while (1) {
        printf("请输入元素：");
        scanf("%d", &element);

        if (element == -1) {
            break;
        }

        if (element < 0 || element >= UNIVERSE_SIZE) {
            printf("元素超出范围（0~%d），请重新输入！\n", UNIVERSE_SIZE - 1);
            continue;
        }

        // 去重
        if (isInSet(element, set, *size) == 0) {
            set[*size] = element;
            (*size)++;

            if (*size >= MAX_SIZE) {
                printf("集合已达最大容量，停止输入！\n");
                break;
            }
        }
        else {
            printf("元素%d已存在，自动去重！\n", element);
        }
    }
}

// 求并集：A ∪ B
void unionSet(int A[], int sizeA, int B[], int sizeB, int result[], int* sizeResult) {
    *sizeResult = 0;

    // 先把A的所有元素加入结果集
    for (int i = 0; i < sizeA; i++) {
        result[*sizeResult] = A[i];
        (*sizeResult)++;
    }

    // 把B中不在A里的元素加入结果集（0表示不在）
    for (int i = 0; i < sizeB; i++) {
        if (isInSet(B[i], A, sizeA) == 0) {
            result[*sizeResult] = B[i];
            (*sizeResult)++;
        }
    }
}

// 求交集：A ∩ B
void intersectSet(int A[], int sizeA, int B[], int sizeB, int result[], int* sizeResult) {
    *sizeResult = 0;

    for (int i = 0; i < sizeA; i++) {
        if (isInSet(A[i], B, sizeB) == 1) {  // 1表示存在
            result[*sizeResult] = A[i];
            (*sizeResult)++;
        }
    }
}

// 求差集：A - B（属于A但不属于B的元素）
void differenceSet(int A[], int sizeA, int B[], int sizeB, int result[], int* sizeResult) {
    *sizeResult = 0;

    for (int i = 0; i < sizeA; i++) {
        if (isInSet(A[i], B, sizeB) == 0) {  // 0表示不在
            result[*sizeResult] = A[i];
            (*sizeResult)++;
        }
    }
}

// 求补集：CUA（全集U中不属于A的元素）
void complementSet(int A[], int sizeA, int result[], int* sizeResult) {
    *sizeResult = 0;

    // 遍历全集
    for (int i = 0; i < UNIVERSE_SIZE; i++) {
        if (isInSet(i, A, sizeA) == 0) {  // 0表示不在
            result[*sizeResult] = i;
            (*sizeResult)++;
        }
    }
}

// 求对称差：A * B = (A - B) ∪ (B - A)
void symmetricDifferenceSet(int A[], int sizeA, int B[], int sizeB, int result[], int* sizeResult) {
    int diffAB[MAX_SIZE], diffBA[MAX_SIZE];
    int sizeAB, sizeBA;

    // 先求A-B和B-A
    differenceSet(A, sizeA, B, sizeB, diffAB, &sizeAB);
    differenceSet(B, sizeB, A, sizeA, diffBA, &sizeBA);

    // 再求两者的并集
    unionSet(diffAB, sizeAB, diffBA, sizeBA, result, sizeResult);
}

// 主菜单
void showMenu() {
    printf("\n==================== 集合计算器 ====================\n");
    printf("1. 求并集 (A ∪ B)\n");
    printf("2. 求交集 (A ∩ B)\n");
    printf("3. 求差集 (A - B)\n");
    printf("4. 求补集 (CUA)\n");
    printf("5. 求对称差 (A * B)\n");
    printf("0. 退出程序\n");
    printf("====================================================\n");
    printf("请选择操作（0-5）：");
}

int main() {
    int setA[MAX_SIZE], setB[MAX_SIZE], result[MAX_SIZE];
    int sizeA, sizeB, sizeResult;
    int choice;

    printf("欢迎使用集合计算器！\n");
    printf("说明：全集U = {0,1,2,..., %d}\n", UNIVERSE_SIZE - 1);

    while (1) {
        showMenu();
        scanf("%d", &choice);

        switch (choice) {
        case 0:
            printf("程序已退出，感谢使用！\n");
            return 0;

        case 1:  // 并集
            inputSet(setA, &sizeA, "请输入集合A");
            inputSet(setB, &sizeB, "请输入集合B");
            unionSet(setA, sizeA, setB, sizeB, result, &sizeResult);
            printf("A ∪ B = ");
            printSet(result, sizeResult);
            break;

        case 2:  // 交集
            inputSet(setA, &sizeA, "请输入集合A");
            inputSet(setB, &sizeB, "请输入集合B");
            intersectSet(setA, sizeA, setB, sizeB, result, &sizeResult);
            printf("A ∩ B = ");
            printSet(result, sizeResult);
            break;

        case 3:  // 差集
            inputSet(setA, &sizeA, "请输入集合A");
            inputSet(setB, &sizeB, "请输入集合B");
            differenceSet(setA, sizeA, setB, sizeB, result, &sizeResult);
            printf("A - B = ");
            printSet(result, sizeResult);
            break;

        case 4:  // 补集
            inputSet(setA, &sizeA, "请输入集合A");
            complementSet(setA, sizeA, result, &sizeResult);
            printf("CUA = ");
            printSet(result, sizeResult);
            break;

        case 5:  // 对称差
            inputSet(setA, &sizeA, "请输入集合A");
            inputSet(setB, &sizeB, "请输入集合B");
            symmetricDifferenceSet(setA, sizeA, setB, sizeB, result, &sizeResult);
            printf("A * B = ");
            printSet(result, sizeResult);
            break;

        default:
            printf("输入错误！请选择0-5之间的数字。\n");
            break;
        }

        printf("\n按回车键继续...");
        getchar();
        getchar();
    }

    return 0;
}