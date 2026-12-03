#define  _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include<stdlib.h>

typedef struct treenode
{
	int data;
	struct treenode* lch;
	struct treenode* rch;
}treenode;

treenode* createnode(int t)
{
	treenode* node = (treenode*)malloc(sizeof(treenode));
	if (node == NULL) exit(1);
	node->data = t;
	node->lch = NULL;
	node->rch = NULL;
	return node;
}

treenode* buildtree(char** input)
{
	while (**input == ' ' || **input == '\n')
		(*input)++;
	if (**input == '#')
	{
		(*input)++;
		return NULL;
	}
	int num = 0;
	int  sign = 1;
	if (**input == '-')
	{
		sign = -1;
		(*input)++;
	}
	while (**input >= '0' && **input <= '9')
	{
		num = num * 10 + (**input - '0');
		(*input)++;
	}
	num *= sign;
	treenode* root = createnode(num);
	root->lch = buildtree(input);
	root->rch = buildtree(input);
	return root;	
}

void qianxu(treenode* tree)
{
	if (tree == NULL)
		return;
	printf("%d ", tree->data);
	qianxu(tree->lch);
	qianxu(tree->rch);
}

void zhongxu(treenode* tree)
{
	if (tree == NULL)
		return;
	zhongxu(tree->lch);
	printf("%d ", tree->data);
	zhongxu(tree->rch);
}

void houxu(treenode* tree)
{
	if (tree == NULL)
		return;
	houxu(tree->lch);
	houxu(tree->rch);
	printf("%d ", tree->data);
}

void des(treenode* tree)
{
	if (tree == NULL)
		return;
	des(tree->lch);
	des(tree->rch);
	free(tree);
	tree = NULL;
}

int high(treenode* tree)
{
	if (tree == NULL)
		return 0;
	int a=high(tree->lch);
	int b=high(tree->rch);
	return (a > b ? a : b) + 1;
}

int main() {
	char input[100]; // 存储键盘输入的前序序列（支持最多100个字符）
	printf("请输入二叉树的前序序列（空节点用 # 表示，元素用空格分隔）：\n");
	printf("示例：1 2 4 # # 5 # # 3 # 6 # #\n");
	fgets(input, sizeof(input), stdin); // 读取整行输入
	input[strcspn(input, "\n")] = '\0';
	char* ptr = input; // 指针指向输入字符串的起始位置
	treenode* root = buildtree(&ptr); // 构建二叉树

	// 验证构建结果

	qianxu(root);
	printf("\n中序遍历结果（验证树结构）：");
	zhongxu(root);
	printf("\n");
	houxu(root);
	int h = high(root);
	printf("\n%d", h);
	des(root);
	return 0;
}

