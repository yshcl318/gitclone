#define _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>

typedef int KeyType;
typedef struct {
    KeyType key;
} RedType;
typedef struct {
    RedType* r;  // 动态堆内存数组
    int length;
} SqList;

// 初始化顺序表
void initSqList(SqList& L, int n) {
    L.r = (RedType*)malloc((n + 1) * sizeof(RedType));
    if (L.r == NULL) {
        perror("initSqList malloc failed");
        exit(EXIT_FAILURE);
    }
    L.length = 0;
}

// 释放顺序表内存
void freeSqList(SqList& L) {
    if (L.r != NULL) {
        free(L.r);
        L.r = NULL;
    }
    L.length = 0;
}

// 1. 直接插入排序
void InsertSort(SqList& L) {
    int i, j;
    for (i = 2; i <= L.length; ++i) {
        if (L.r[i].key < L.r[i - 1].key) {
            L.r[0] = L.r[i];
            L.r[i] = L.r[i - 1];
            for (j = i - 2; j >= 0 && L.r[0].key < L.r[j].key; --j)
                L.r[j + 1] = L.r[j];
            L.r[j + 1] = L.r[0];
        }
    }
}

// 2. 折半插入排序
void BInsertSort(SqList& L) {
    int i, j, low, high, m;
    for (i = 2; i <= L.length; ++i) {
        L.r[0] = L.r[i];
        low = 1;
        high = i - 1;
        while (low <= high) {
            m = (low + high) / 2;
            if (L.r[0].key < L.r[m].key)
                high = m - 1;
            else
                low = m + 1;
        }
        for (j = i - 1; j >= high + 1; --j)
            L.r[j + 1] = L.r[j];
        L.r[high + 1] = L.r[0];
    }
}

// 3. 希尔排序
void ShellInsert(SqList& L, int dk) {
    int i, j;
    for (i = dk + 1; i <= L.length; ++i) {
        if (L.r[i].key < L.r[i - dk].key) {
            L.r[0] = L.r[i];
            for (j = i - dk; j > 0 && L.r[0].key < L.r[j].key; j -= dk)
                L.r[j + dk] = L.r[j];
            L.r[j + dk] = L.r[0];
        }
    }
}
void ShellSort(SqList& L) {
    int dk = L.length / 2;  // 优化增量序列
    while (dk >= 1) {
        ShellInsert(L, dk);
        dk /= 2;
    }
}

// 4. 冒泡排序
void BubbleSort(SqList& L) {
    int m = L.length - 1;
    int flag = 1;
    while (m > 0 && flag == 1) {
        flag = 0;
        for (int j = 1; j <= m; ++j) {
            if (L.r[j].key > L.r[j + 1].key) {
                flag = 1;
                RedType temp = L.r[j];
                L.r[j] = L.r[j + 1];
                L.r[j + 1] = temp;
            }
        }
        m--;
    }
}

// 5. 快速排序
int Partition(SqList& L, int low, int high) {
    // 三数取中：选low、mid、high的中间值作为基准
    int mid = low + (high - low) / 2;
    if (L.r[low].key > L.r[high].key) {
        RedType temp = L.r[low];
        L.r[low] = L.r[high];
        L.r[high] = temp;
    }
    if (L.r[mid].key > L.r[high].key) {
        RedType temp = L.r[mid];
        L.r[mid] = L.r[high];
        L.r[high] = temp;
    }
    if (L.r[low].key > L.r[mid].key) {
        RedType temp = L.r[low];
        L.r[low] = L.r[mid];
        L.r[mid] = temp;
    }

    L.r[0] = L.r[low];
    KeyType pivotkey = L.r[low].key;
    while (low < high) {
        while (low < high && L.r[high].key >= pivotkey) --high;
        L.r[low] = L.r[high];
        while (low < high && L.r[low].key <= pivotkey) ++low;
        L.r[high] = L.r[low];
    }
    L.r[low] = L.r[0];
    return low;
}
void QuickSort(SqList& L) {
    int low = 1, high = L.length;
    int* stack = (int*)malloc(10000 * sizeof(int));
    if (stack == NULL) {
        perror("QuickSort malloc failed");
        exit(EXIT_FAILURE);
    }
    int top = -1;
    stack[++top] = low;
    stack[++top] = high;

    while (top >= 0) {
        high = stack[top--];
        low = stack[top--];
        if (low < high) {
            int pivotloc = Partition(L, low, high);
            // 小区间先入栈，减少栈深度
            if (pivotloc - low > high - pivotloc) {
                stack[++top] = low;
                stack[++top] = pivotloc - 1;
                stack[++top] = pivotloc + 1;
                stack[++top] = high;
            }
            else {
                stack[++top] = pivotloc + 1;
                stack[++top] = high;
                stack[++top] = low;
                stack[++top] = pivotloc - 1;
            }
        }
    }
    free(stack);
}

// 6. 简单选择排序
void SelectSort(SqList& L) {
    int i, j, k;
    for (i = 1; i < L.length; ++i) {
        k = i;
        for (j = i + 1; j <= L.length; ++j) {
            if (L.r[j].key < L.r[k].key)
                k = j;
        }
        if (k != i) {
            RedType temp = L.r[i];
            L.r[i] = L.r[k];
            L.r[k] = temp;
        }
    }
}

// 7. 堆排序
void HeapAdjust(SqList& L, int s, int m) {
    RedType rc = L.r[s];
    for (int j = 2 * s; j <= m; j *= 2) {
        if (j < m&& L.r[j].key < L.r[j + 1].key)
            ++j;
        if (rc.key >= L.r[j].key)
            break;
        L.r[s] = L.r[j];
        s = j;
    }
    L.r[s] = rc;
}
void HeapSort(SqList& L) {
    int i;
    for (i = L.length / 2; i > 0; --i)
        HeapAdjust(L, i, L.length);
    for (i = L.length; i > 1; --i) {
        RedType temp = L.r[1];
        L.r[1] = L.r[i];
        L.r[i] = temp;
        HeapAdjust(L, 1, i - 1);
    }
}

// 8. 归并排序
void MergeInPlace(RedType r[], int low, int mid, int high) {
    int i = low, j = mid + 1;
    while (i <= mid && j <= high) {
        if (r[i].key <= r[j].key) {
            i++;
        }
        else {
            RedType temp = r[j];
            int k = j;
            while (k > i) {
                r[k] = r[k - 1];
                k--;
            }
            r[i] = temp;
            i++; mid++; j++;
        }
    }
}
void MergeSort(SqList& L) {
    int k = 1;
    while (k < L.length) {
        int i = 1;
        while (i <= L.length - 2 * k + 1) {
            MergeInPlace(L.r, i, i + k - 1, i + 2 * k - 1);
            i += 2 * k;
        }
        if (i + k - 1 < L.length) {
            MergeInPlace(L.r, i, i + k - 1, L.length);
        }
        k *= 2;
    }
}

// 生成测试数据
void generateData(SqList& L, int n, int type) {
    initSqList(L, n);
    L.length = n;
    for (int i = 1; i <= n; ++i) {
        if (type == 1)  // 正序
            L.r[i].key = i;
        else if (type == 2)  // 逆序
            L.r[i].key = n - i + 1;
        else if (type == 3)  // 随机序
            L.r[i].key = rand() % 1000000;
    }
}

// 数组拷贝
void copyList(SqList& src, SqList& dest) {
    initSqList(dest, src.length);
    dest.length = src.length;
    memcpy(dest.r, src.r, (src.length + 1) * sizeof(RedType));
}

// 统计排序时间（移除超时检测）
double getSortTime(void (*sortFunc)(SqList&), SqList& L) {
    SqList temp;
    copyList(L, temp);

    clock_t start = clock();
    sortFunc(temp);
    clock_t end = clock();

    freeSqList(temp);

    return (double)(end - start) / CLOCKS_PER_SEC * 1000.0;
}

// 主函数
int main() {
    srand((unsigned int)time(NULL));

    int sizes[] = { 100, 10000, 1000000 };
    const char* sizeStr[] = { "100", "10000", "1000000" };
    const char* typeStr[] = { "正序", "逆序", "随机序" };
    void (*sortFuncs[])(SqList&) = { InsertSort, BInsertSort, ShellSort, BubbleSort, QuickSort, SelectSort, HeapSort, MergeSort };
    const char* sortNames[] = { "直接插入排序", "折半插入排序", "希尔排序", "冒泡排序", "快速排序", "简单选择排序", "堆排序", "归并排序" };

    // 遍历测试场景
    for (int s = 0; s < 3; ++s) {
        int n = sizes[s];
        printf("=== 数据规模：%s ===\n", sizeStr[s]);
        for (int t = 0; t < 3; ++t) {
            printf("  %s：\n", typeStr[t]);
            SqList L;
            generateData(L, n, t + 1);

            for (int i = 0; i < 8; ++i) {
                double time = getSortTime(sortFuncs[i], L);
                printf("    %s：%.2f ms\n", sortNames[i], time);
            }

            freeSqList(L);
            printf("\n");
        }
    }

    // 防止窗口闪退
    system("pause");
    return 0;
}