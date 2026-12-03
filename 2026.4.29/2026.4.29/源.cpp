#define _CRT_SECURE_NO_WARNINGS 1
////#include <stdio.h>
////#include <stdlib.h>
////
////#define MAX_SIZE 100  // 集合最大元素数量
////
////// 并查集数组：parent[i] 表示元素 i 的父节点
////int parent[MAX_SIZE];
////// 记录每个元素是否属于当前集合
////int inSet[MAX_SIZE];
////
////// 初始化并查集
////void init(int n) {
////    for (int i = 0; i < n; i++) {
////        parent[i] = i;   // 初始时每个元素自己是根节点
////        inSet[i] = 1;    // 标记在集合中
////    }
////}
////
////// 查找元素的根节点（带路径压缩）
////int find(int x) {
////    if (parent[x] != x) {
////        parent[x] = find(parent[x]);  // 路径压缩，直接指向根节点
////    }
////    return parent[x];
////}
////
////// 合并两个等价元素（满足等价关系）
////void unite(int x, int y) {
////    int rootX = find(x);
////    int rootY = find(y);
////    if (rootX != rootY) {
////        parent[rootY] = rootX;
////    }
////}
////
////// 输出划分结果：等价类
////void printPartition(int n) {
////    printf("\n===== 集合划分结果（等价类）=====\n");
////    
////    // 标记某个根节点是否已经输出过
////    int visited[MAX_SIZE] = {0};
////    
////    for (int i = 0; i < n; i++) {
////        if (!inSet[i]) continue;
////        
////        int root = find(i);
////        if (!visited[root]) {
////            printf("{ ");
////            // 输出所有和 i 属于同一等价类的元素
////            for (int j = 0; j < n; j++) {
////                if (inSet[j] && find(j) == root) {
////                    printf("%d ", j);
////                }
////            }
////            printf("}\n");
////            visited[root] = 1;
////        }
////    }
////}
////
////int main() {
////    int n;
////    printf("请输入集合大小（元素为 0 ~ n-1）：");
////    scanf("%d", &n);
////    
////    if (n <= 0 || n > MAX_SIZE) {
////        printf("输入大小非法！\n");
////        return 1;
////    }
////    
////    // 初始化集合
////    init(n);
////    
////    int choice;
////    while (1) {
////        printf("\n===== 集合划分器菜单 =====\n");
////        printf("1. 添加等价关系 (a, b)  a和b等价\n");
////        printf("2. 查看当前集合划分\n");
////        printf("0. 退出\n");
////        printf("请输入操作：");
////        scanf("%d", &choice);
////        
////        if (choice == 0) {
////            printf("程序退出！\n");
////            break;
////        }
////        else if (choice == 1) {
////            int a, b;
////            printf("请输入两个等价元素 a b：");
////            scanf("%d %d", &a, &b);
////            
////            if (a < 0 || a >= n || b < 0 || b >= n) {
////                printf("元素超出范围！\n");
////                continue;
////            }
////            
////            unite(a, b);
////            printf("成功添加等价关系：%d ≡ %d\n", a, b);
////        }
////        else if (choice == 2) {
////            printPartition(n);
////        }
////        else {
////            printf("输入错误！\n");
////        }
////    }
////    
////    return 0;
////}
//#include <stdio.h>
//#include <stdbool.h>
//
//// 全集 A
//int A[] = { 1,2,3,4,6,12 };
//int n = 6;
//
//// 子集 B
//int B[] = { 2,3,4,6 };
//int m = 4;
//
//// 整除关系矩阵 rel[i][j]=1 表示 A[i] | A[j]
//int rel[6][6] = {
//    {1,1,1,1,1,1},
//    {0,1,0,1,1,1},
//    {0,0,1,0,1,1},
//    {0,0,0,1,0,1},
//    {0,0,0,0,1,1},
//    {0,0,0,0,0,1}
//};
//
//// 查元素在A中的下标
//int getIdx(int x) {
//    for (int i = 0; i < n; i++)
//        if (A[i] == x) return i;
//    return -1;
//}
//
//// 判断元素x是否属于B
//bool inB(int x) {
//    for (int i = 0; i < m; i++)
//        if (B[i] == x) return true;
//    return false;
//}
//
//// 1. B的极小元
//void getMinimal() {
//    printf("1. B的极小元：");
//    for (int i = 0; i < n; i++) {
//        int x = A[i];
//        if (!inB(x)) continue;
//        bool flag = true;
//        for (int j = 0; j < n; j++) {
//            int y = A[j];
//            if (!inB(y)) continue;
//            if (i != j && rel[j][i] == 1) {
//                flag = false;
//                break;
//            }
//        }
//        if (flag) printf("%d ", x);
//    }
//    printf("\n");
//}
//
//// 2. B的极大元
//void getMaximal() {
//    printf("2. B的极大元：");
//    for (int i = 0; i < n; i++) {
//        int x = A[i];
//        if (!inB(x)) continue;
//        bool flag = true;
//        for (int j = 0; j < n; j++) {
//            int y = A[j];
//            if (!inB(y)) continue;
//            if (i != j && rel[i][j] == 1) {
//                flag = false;
//                break;
//            }
//        }
//        if (flag) printf("%d ", x);
//    }
//    printf("\n");
//}
//
//// 3. B的最小元
//void getLeast() {
//    printf("3. B的最小元：");
//    bool have;
//    for (int i = 0; i < n; i++) {
//        int x = A[i];
//        if (!inB(x)) continue;
//        have = true;
//        for (int j = 0; j < n; j++) {
//            int y = A[j];
//            if (!inB(y)) continue;
//            if (rel[i][j] != 1) {
//                have = false;
//                break;
//            }
//        }
//        if (have) {
//            printf("%d\n", x);
//            return;
//        }
//    }
//    printf("无\n");
//}
//
//// 4. B的最大元
//void getGreatest() {
//    printf("4. B的最大元：");
//    bool have;
//    for (int i = 0; i < n; i++) {
//        int x = A[i];
//        if (!inB(x)) continue;
//        have = true;
//        for (int j = 0; j < n; j++) {
//            int y = A[j];
//            if (!inB(y)) continue;
//            if (rel[j][i] != 1) {
//                have = false;
//                break;
//            }
//        }
//        if (have) {
//            printf("%d\n", x);
//            return;
//        }
//    }
//    printf("无\n");
//}
//
//// 5. B的下界
//void getLowerBound() {
//    printf("5. B的下界：");
//    for (int i = 0; i < n; i++) {
//        bool ok = true;
//        for (int j = 0; j < n; j++) {
//            int y = A[j];
//            if (!inB(y)) continue;
//            if (rel[i][j] != 1) {
//                ok = false;
//                break;
//            }
//        }
//        if (ok) printf("%d ", A[i]);
//    }
//    printf("\n");
//}
//
//// 6. B的上界
//void getUpperBound() {
//    printf("6. B的上界：");
//    for (int i = 0; i < n; i++) {
//        bool ok = true;
//        for (int j = 0; j < n; j++) {
//            int y = A[j];
//            if (!inB(y)) continue;
//            if (rel[j][i] != 1) {
//                ok = false;
//                break;
//            }
//        }
//        if (ok) printf("%d ", A[i]);
//    }
//    printf("\n");
//}
//
//// 7. 下确界（最大下界）
//void getInf() {
//    printf("7. B的下确界：");
//    int lb[20], cnt = 0;
//    for (int i = 0; i < n; i++) {
//        bool ok = 1;
//        for (int j = 0; j < n; j++) {
//            int y = A[j];
//            if (!inB(y))continue;
//            if (rel[i][j] != 1) { ok = 0; break; }
//        }
//        if (ok) lb[cnt++] = i;
//    }
//    for (int i = 0; i < cnt; i++) {
//        bool isMax = 1;
//        for (int j = 0; j < cnt; j++) {
//            if (rel[lb[i]][lb[j]] != 1) {
//                isMax = 0;
//                break;
//            }
//        }
//        if (isMax) {
//            printf("%d\n", A[lb[i]]);
//            return;
//        }
//    }
//    printf("无\n");
//}
//
//// 8. 上确界（最小上界）
//void getSup() {
//    printf("8. B的上确界：");
//    int ub[20], cnt = 0;
//    for (int i = 0; i < n; i++) {
//        bool ok = 1;
//        for (int j = 0; j < n; j++) {
//            int y = A[j];
//            if (!inB(y))continue;
//            if (rel[j][i] != 1) { ok = 0; break; }
//        }
//        if (ok) ub[cnt++] = i;
//    }
//    for (int i = 0; i < cnt; i++) {
//        bool isMin = 1;
//        for (int j = 0; j < cnt; j++) {
//            if (rel[ub[i]][ub[j]] != 1) {
//                isMin = 0;
//                break;
//            }
//        }
//        if (isMin) {
//            printf("%d\n", A[ub[i]]);
//            return;
//        }
//    }
//    printf("无\n");
//}
//
//int main() {
//    printf("==== A={1,2,3,4,6,12}  B={2,3,4,6} 整除偏序 ====\n");
//    getMinimal();
//    getMaximal();
//    getLeast();
//    getGreatest();
//    getLowerBound();
//    getUpperBound();
//    getInf();
//    getSup();
//    return 0;
//}

#include <stdio.h>

int mod_inverse(int a, int m) {
    int m0 = m, x0 = 0, x1 = 1, t, q;
    while (a > 1) { q = a / m; t = m; m = a % m; a = t; t = x0; x0 = x1 - q * x0; x1 = t; }
    return x1 < 0 ? x1 + m0 : x1;
}

int main() {
    int x1 = 'H' - 'A', y1 = 'B' - 'A', x2 = 'E' - 'A', y2 = 'U' - 'A';
    int dx = (x1 - x2 + 26) % 26, dy = (y1 - y2 + 26) % 26;
    int a = (dy * mod_inverse(dx, 26)) % 26;
    int b = (y2 - a * x2 + 26) % 26;
    printf("恢复的密钥：a=%d, b=%d\n", a, b);

    // 解密验证
    char cipher[] = "JQXXKZ";
    int a_inv = mod_inverse(a, 26);
    printf("解密结果：");
    for (int i = 0; cipher[i]; i++) {
        int y = cipher[i] - 'A';
        int x = (a_inv * (y - b + 26)) % 26; 
        cipher[i] = x + 'A';
        printf("%c", cipher[i]);
    }
    printf("\nFlag: flag{%s}\n", cipher); 
    return 0;
}