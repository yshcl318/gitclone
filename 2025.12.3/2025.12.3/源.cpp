#define _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include<stdlib.h>
#include<limits.h>

typedef struct treenode
{
	int data;
	struct treenode* lch;
	struct treenode* rch;
}treenode, * bitree;

treenode* createnode(int data)
{
	treenode* newnode = (treenode*)malloc(sizeof(treenode));
	newnode->data = data;
	newnode->lch = newnode->rch = NULL;
	return newnode;
}

char val[] = { '5','3','2','1','#','#','#','#','8','7','6','#','#','#' };
int n = sizeof(val) / sizeof(val[0]);

treenode* createtree(int*i)
{
	(*i)++;
	if ((*i) >= n || val[*i] == '#')
		return NULL;
	treenode* root = createnode((val[*i] - '0'));
	root->lch = createtree(i);
	root->rch = createtree(i);
	return root;
}

void Free(treenode* root)
{
	if (root == NULL)
		return;
	Free(root->lch);
	Free(root->rch);
	free(root);
}


int isBST_Recur_Helper(treenode* root, int min, int max)
{
	if (root == NULL)
		return 1;
	if (root->data <= min || root->data >= max)
		return 0;
	return isBST_Recur_Helper(root->lch, min, root->data) && isBST_Recur_Helper(root->rch, root->data, max);
}

int isBST_Recur(treenode* root) {
	// 初始上下界：负无穷~正无穷
	return isBST_Recur_Helper(root, INT_MIN, INT_MAX);
}

int main()
{
	int i = -1;
	treenode* root;
	root = createtree(&i);
	if (isBST_Recur(root)) {
		printf("该二叉树是二叉排序树（BST）\n");
	}
	else {
		printf("该二叉树不是二叉排序树（BST）\n");
	}
	Free(root);
	root = NULL;
	return 0;
}