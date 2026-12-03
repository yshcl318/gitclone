#define  _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include<stdlib.h>

typedef struct BiNode
{
	int data;
	BiNode* lchild;
	BiNode* rchild;
}BiNode, * BiTree;

//int Equal(BiTree a, BiTree b)
//{
//	if (a == NULL && b == NULL)
//		return 1;
//	if (a == NULL || b == NULL)
//		return 0;
//	return (a->data == b->data) && Equal(a->lchild, b->lchild) && Equal(a->rchild, b->rchild);
//}

BiNode* createNode(int data)
{
	BiNode* node = (BiNode*)malloc(sizeof(BiNode));
	node->data = data;
	node->lchild = node->rchild = NULL;
	return node;
}

void freeBiTree(BiTree* tree) {
	if (*tree == NULL) return;
	freeBiTree(&((*tree)->lchild));
	freeBiTree(&((*tree)->rchild));
	free(*tree);
	*tree = NULL;
}

//void swapChildren(BiTree t)
//{
//    if (t == NULL)
//        return;
//    BiNode* temp = t->lchild;
//    t->lchild = t->rchild;
//    t->rchild = temp;
//    swapChildren(t->lchild);
//    swapChildren(t->rchild);
//}

//void inOrder(BiTree tree) {
//    if (tree == NULL) return;
//    inOrder(tree->lchild);
//    printf("%d ", tree->data);
//    inOrder(tree->rchild);
//}

int getmaxwid(BiTree tree)
{
    if (tree == NULL)
        return 0;
    BiNode** queue = (BiNode**)malloc(10 * sizeof(BiNode*));
    if (!queue)
    {
        printf("内存分配错误!\n");
        exit(0);
    }
    int front = 0;
    int rear = 0;
    int maxwid = 0;
    int capacity = 10;
    queue[rear++] = tree;
    while (front < rear)
    {
        int levelcount = rear - front;
        maxwid = levelcount > maxwid ? levelcount : maxwid;
        for (int i = 0; i < levelcount; i++)
        {
            BiNode* curr = queue[front++];
            if (curr->lchild)
            {
                // 队列满时扩容（翻倍）
                if (rear >= capacity) {
                    capacity *= 2;
                    queue = (BiNode**)realloc(queue, capacity * sizeof(BiNode*));
                    if (!queue) {
                        printf("内存分配失败\n");
                        exit(1);
                    }
                }
                queue[rear++] = curr->lchild;
            }
            if (curr->rchild)
            {
                // 队列满时扩容（翻倍）
                if (rear >= capacity) {
                    capacity *= 2;
                    queue = (BiNode**)realloc(queue, capacity * sizeof(BiNode*));
                    if (!queue) {
                        printf("内存分配失败\n");
                        exit(1);
                    }
                }
                queue[rear++] = curr->rchild;
            }
        }
    }
    free(queue);
    return maxwid;
}


int main() {
    //// 构建第一棵树：
    ////       1
    ////      / \
    ////     2   3
    //BiTree T1 = createNode(1);
    //T1->lchild = createNode(2);
    //T1->rchild = createNode(3);

    //// 构建第二棵树（与T1相同）
    //BiTree T2 = createNode(1);
    //T2->lchild = createNode(2);
    //T2->rchild = createNode(3);

    //// 构建第三棵树（值不同）
    //BiTree T3 = createNode(1);
    //T3->lchild = createNode(2);
    //T3->rchild = createNode(4);

    //// 构建第四棵树（结构不同）
    //BiTree T4 = createNode(1);
    //T4->lchild = createNode(2);

    //// 测试判断结果
    //printf("T1与T2是否相等？%s\n", Equal(T1, T2) ? "是" : "否");
    //printf("T1与T3是否相等？%s\n", Equal(T1, T3) ? "是" : "否");
    //printf("T1与T4是否相等？%s\n", Equal(T1, T4) ? "是" : "否");

    //freeBiTree(&T1);
    //freeBiTree(&T2);
    //freeBiTree(&T3);
    //freeBiTree(&T4);


    //// 构建一棵二叉树：
    ////       1
    ////      / \
    ////     2   3
    ////    / \
    ////   4   5
    //BiTree tree = createNode(1);
    //tree->lchild = createNode(2);
    //tree->rchild = createNode(3);
    //tree->lchild->lchild = createNode(4);
    //tree->lchild->rchild = createNode(5);

    //printf("交换前中序遍历：");
    //inOrder(tree);

    //// 交换每个节点的左右孩子
    //swapChildren(tree);

    //printf("\n交换后中序遍历：");
    //inOrder(tree);

    //// 释放内存
    //freeBiTree(&tree);
    // 测试用例：非完全二叉树（最大宽度在第3层）
    //        1
    //      /   \
    //     2     3
    //    / \   /
    //   4   5 6
    //  / \
    // 7   8
    BiTree tree = createNode(1);
    tree->lchild = createNode(2);
    tree->rchild = createNode(3);
    tree->lchild->lchild = createNode(4);
    tree->lchild->rchild = createNode(5);
    tree->rchild->lchild = createNode(6);
    tree->lchild->lchild->lchild = createNode(7);
    tree->lchild->rchild->rchild = createNode(8);

    printf("最大宽度：%d\n", getmaxwid(tree));

    freeBiTree(&tree);
    return 0;
}
