#define  _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_TREE_HT 100
#define MAX_CHAR 128
#define MAX_CODE_LEN 50
#define MAX_FILENAME_LEN 100

// 节点结构
typedef struct MinHeapNode
{
    char data;          // 字符（叶子节点）
    unsigned freq;      // 频率
    struct MinHeapNode* left, * right;
}MinHeapNode;

// 最小堆结构
typedef struct MinHeap
{
    unsigned size;      // 当前大小
    unsigned capacity;  // 容量
    MinHeapNode** array;// 节点数组
}MinHeap;

// 编码表结构
typedef struct
{
    char data;
    char code[MAX_CODE_LEN];
}CodeTable;

// 位写入结构体（核心优化：按位存储）
typedef struct {
    FILE* fp;
    unsigned char buf;  // 8位缓存区
    int bitCount;       // 已缓存的位数（0-7）
} BitWriter;

// 位读取结构体（核心优化：按位读取）
typedef struct {
    FILE* fp;
    unsigned char buf;  // 8位缓存区
    int bitCount;       // 已读取的位数（0-7）
} BitReader;

// 全局变量
CodeTable codeTable[MAX_CHAR];// 编码表
int tableSize = 0;// 编码表实际大小
MinHeapNode* root = NULL;// 哈夫曼树根节点

// 创建哈夫曼树节点
MinHeapNode* newNode(char data, unsigned freq)
{
    MinHeapNode* node = (MinHeapNode*)malloc(sizeof(MinHeapNode));
    node->left = node->right = NULL;
    node->data = data;
    node->freq = freq;
    return node;
}

// 创建最小堆
MinHeap* creatMinHeap(unsigned capacity)
{
    MinHeap* minHeap = (MinHeap*)malloc(sizeof(MinHeap));
    minHeap->size = 0;
    minHeap->capacity = capacity;
    minHeap->array = (MinHeapNode**)malloc(minHeap->capacity * sizeof(MinHeapNode*));
    return minHeap;
}

// 交换两个最小堆节点
void swapMinHeapNode(MinHeapNode** a, MinHeapNode** b)
{
    MinHeapNode* temp = *a;
    *a = *b;
    *b = temp;
}

// 最小堆化（从上到下）
void minHeapify(MinHeap* minHeap, int idx)
{
    int smallest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < minHeap->size && minHeap->array[left]->freq < minHeap->array[smallest]->freq)
        smallest = left;
    if (right < minHeap->size && minHeap->array[right]->freq < minHeap->array[smallest]->freq)
        smallest = right;

    if (smallest != idx)
    {
        swapMinHeapNode(&minHeap->array[smallest], &minHeap->array[idx]);
        minHeapify(minHeap, smallest);
    }
}

// 检查堆是否只有一个节点
int isSizeOne(MinHeap* minHeap)
{
    return (minHeap->size == 1);
}

// 提取最小堆的根节点（最小频率节点）
MinHeapNode* extracMin(MinHeap* minHeap)
{
    MinHeapNode* temp = minHeap->array[0];
    minHeap->array[0] = minHeap->array[minHeap->size - 1];
    --minHeap->size;
    minHeapify(minHeap, 0);
    return temp;
}

// 插入节点到最小堆
void insertMinHeap(MinHeap* minHeap, MinHeapNode* minHeapNode)
{
    ++minHeap->size;
    int i = minHeap->size - 1;

    // 向上调整堆
    while (i && minHeapNode->freq < minHeap->array[(i - 1) / 2]->freq)
    {
        minHeap->array[i] = minHeap->array[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    minHeap->array[i] = minHeapNode;
}

// 构建最小堆
void buildMinHeap(MinHeap* minHeap)
{
    int n = minHeap->size - 1;
    for (int i = (n - 1) / 2; i >= 0; --i)
        minHeapify(minHeap, i);
}

// 创建并初始化最小堆
MinHeap* createAndBuildMinHeap(char data[], int freq[], int size)
{
    MinHeap* minHeap = creatMinHeap(size);
    for (int i = 0; i < size; i++)
        minHeap->array[i] = newNode(data[i], freq[i]);
    minHeap->size = size;
    buildMinHeap(minHeap);
    return minHeap;
}

// 构建哈夫曼树主函数
MinHeapNode* buildHuffmanTree(char data[], int freq[], int size)
{
    if (size <= 0) {
        printf("字符集大小无效！\n");
        return NULL;
    }

    MinHeapNode* left, * right, * top;
    MinHeap* minHeap = createAndBuildMinHeap(data, freq, size);

    // 合并节点直到堆中只剩一个节点（根节点）
    while (!isSizeOne(minHeap))
    {
        left = extracMin(minHeap);
        right = extracMin(minHeap);

        // 创建内部节点（用$标记），频率为左右子节点之和
        top = newNode('$', left->freq + right->freq);
        top->left = left;
        top->right = right;

        insertMinHeap(minHeap, top);
    }

    // 释放堆内存，返回根节点
    root = extracMin(minHeap);
    free(minHeap->array);
    free(minHeap);
    return root;
}

// 生成编码表（递归遍历哈夫曼树）
void generateCodes(MinHeapNode* root, char arr[], int top)
{
    // 左子树编码为0
    if (root->left)
    {
        arr[top] = '0';
        generateCodes(root->left, arr, top + 1);
    }

    // 右子树编码为1
    if (root->right)
    {
        arr[top] = '1';
        generateCodes(root->right, arr, top + 1);
    }

    // 叶子节点：保存编码到编码表
    if (!root->left && !root->right)
    {
        codeTable[tableSize].data = root->data;
        arr[top] = '\0';
        strcpy(codeTable[tableSize].code, arr);
        tableSize++;
    }
}
// 释放哈夫曼树内存（避免内存泄漏）
void freeHuffmanTree(MinHeapNode* node) {
    if (node) {
        freeHuffmanTree(node->left);
        freeHuffmanTree(node->right);
        free(node);
    }
}

// 初始化位写入器
BitWriter* createBitWriter(const char* filename) {
    BitWriter* writer = (BitWriter*)malloc(sizeof(BitWriter));
    if (!writer) return NULL;

    writer->fp = fopen(filename, "wb");
    if (!writer->fp) {
        free(writer);
        return NULL;
    }

    writer->buf = 0;     // 初始化缓存为0
    writer->bitCount = 0;// 初始化已缓存位数为0
    return writer;
}

// 写入1位到文件（0或1）
void writeBit(BitWriter* writer, int bit) {
    if (!writer || writer->bitCount < 0 || writer->bitCount >= 8)
        return;

    // 将位写入缓存的对应位置（高位在前）
    writer->buf |= (bit << (7 - writer->bitCount));
    writer->bitCount++;

    // 缓存满8位，写入文件并重置
    if (writer->bitCount == 8) {
        fputc(writer->buf, writer->fp);
        writer->buf = 0;
        writer->bitCount = 0;
    }
}

// 刷新位写入器（处理最后不足8位的数据）
void flushBitWriter(BitWriter* writer) {
    if (!writer) return;

    // 剩余位写入文件
    if (writer->bitCount > 0) {
        fputc(writer->buf, writer->fp);
    }

    fclose(writer->fp);
    free(writer);
}

// 初始化位读取器
BitReader* createBitReader(const char* filename) {
    BitReader* reader = (BitReader*)malloc(sizeof(BitReader));
    if (!reader) return NULL;

    reader->fp = fopen(filename, "rb");
    if (!reader->fp) {
        free(reader);
        return NULL;
    }

    reader->buf = 0;     // 初始化缓存为0
    reader->bitCount = 8;// 初始化为8，触发首次读取
    return reader;
}

// 读取1位从文件（返回0、1或-1（文件结束））
int readBit(BitReader* reader) {
    if (!reader) return -1;

    // 缓存已读完，读取新字节
    if (reader->bitCount == 8) {
        reader->buf = fgetc(reader->fp);
        if (feof(reader->fp)) return -1;
        reader->bitCount = 0;
    }

    // 提取当前位（高位在前）
    int bit = (reader->buf >> (7 - reader->bitCount++)) & 1;
    return bit;
}

// 释放位读取器
void freeBitReader(BitReader* reader) {
    if (reader) {
        fclose(reader->fp);
        free(reader);
    }
}

// 编码函数（文本→哈夫曼码，按位存储）
void encodeText(char* inputFile, char* outputFile)
{
    FILE* fin = fopen(inputFile, "r");
    if (!fin) {
        printf("输入文件 %s 打开失败！\n", inputFile);
        return;
    }

    BitWriter* writer = createBitWriter(outputFile);
    if (!writer) {
        printf("输出文件 %s 打开失败！\n", outputFile);
        fclose(fin);
        return;
    }

    char ch;
    // 遍历输入文件字符，逐位写入编码
    while ((ch = fgetc(fin)) != EOF)
    {
        for (int i = 0; i < tableSize; ++i)
        {
            if (codeTable[i].data == ch)
            {
                // 逐个编码位写入
                for (int j = 0; codeTable[i].code[j] != '\0'; j++)
                {
                    writeBit(writer, codeTable[i].code[j] - '0');
                }
                break;
            }
        }
    }

    flushBitWriter(writer);
    fclose(fin);
}

// 译码函数（哈夫曼码→文本，按位读取）
void decodeText(char* inputFile, char* outputFile)
{
    FILE* fout = fopen(outputFile, "w");
    if (!fout) {
        printf("输出文件 %s 打开失败！\n", outputFile);
        return;
    }

    BitReader* reader = createBitReader(inputFile);
    if (!reader) {
        printf("输入文件 %s 打开失败！\n", inputFile);
        fclose(fout);
        return;
    }

    MinHeapNode* curr = root;
    int bit;
    // 逐位读取编码，遍历哈夫曼树
    while ((bit = readBit(reader)) != -1)
    {
        if (bit == 0)
            curr = curr->left;
        else if (bit == 1)
            curr = curr->right;

        // 到达叶子节点，输出字符并重置当前节点
        if (!curr->left && !curr->right)
        {
            fprintf(fout, "%c", curr->data);
            curr = root;
        }
    }

    freeBitReader(reader);
    fclose(fout);
}

// 打印编码文件（按位解析并以字符形式展示）
void printCodeFile(char* codeFile, char* printFile)
{
    FILE* fout = fopen(printFile, "w");
    if (!fout) {
        printf("输出文件 %s 打开失败！\n", printFile);
        return;
    }

    BitReader* reader = createBitReader(codeFile);
    if (!reader) {
        printf("输入文件 %s 打开失败！\n", codeFile);
        fclose(fout);
        return;
    }

    int bit, count = 0;
    // 逐位读取并打印
    while ((bit = readBit(reader)) != -1)
    {
        fprintf(fout, "%d", bit);
        fprintf(stdout, "%d", bit);
        count++;
        if (count % 50 == 0)  // 每50位换行，便于查看
        {
            fprintf(fout, "\n");
            fprintf(stdout, "\n");
        }
    }

    freeBitReader(reader);
    fclose(fout);
}

// 打印哈夫曼树（中序遍历，右根左顺序打印，便于可视化）
void printHuffmanTree(MinHeapNode* root, int level, char* treeFile)
{
    FILE* fout = fopen(treeFile, "a");
    if (!fout)
        return;

    if (root)
    {
        // 先打印右子树（右→根→左，实现树的横向显示）
        printHuffmanTree(root->right, level + 1, treeFile);

        // 打印层级缩进
        for (int i = 0; i < level; ++i)
        {
            fprintf(fout, "        ");
            fprintf(stdout, "        ");
        }

        // 打印节点信息（内部节点显示频率，叶子节点显示字符+频率）
        if (root->data == '$')
            fprintf(fout, "%u\n", root->freq);
        else
            fprintf(fout, "%c:%u\n", root->data, root->freq);

        fprintf(stdout, root->data == '$' ? "%u\n" : "%c:%u\n",
            root->data == '$' ? root->freq : root->data, root->freq);

        // 打印左子树
        printHuffmanTree(root->left, level + 1, treeFile);
    }

    fclose(fout);
}

int main()
{
    char data[MAX_CHAR];
    int freq[MAX_CHAR];
    int n;
    char choice;
    char inFile[MAX_FILENAME_LEN], outFile[MAX_FILENAME_LEN];

    do
    {
        printf("\n===== 哈夫曼编码/译码器 =====\n");
        printf("I: 初始化（建立哈夫曼树）\n");
        printf("E: 编码（文本→哈夫曼码，按位存储）\n");
        printf("D: 译码（哈夫曼码→文本，按位解析）\n");
        printf("P: 打印编码文件（二进制位转字符显示）\n");
        printf("T: 打印哈夫曼树\n");
        printf("Q: 退出\n");
        printf("请选择功能: ");
        scanf(" %c", &choice);

        switch (choice)
        {
        case 'I':
        case 'i':
        {
            // 重置编码表（避免重复初始化导致冲突）
            tableSize = 0;
            root = NULL;

            printf("请输入字符集大小 N: ");
            while (scanf("%d", &n) != 1 || n <= 0 || n > MAX_CHAR) {
                printf("输入无效！请输入1-%d之间的整数: ", MAX_CHAR);
                while (getchar() != '\n');
            }

            // 输入字符和频率
            for (int i = 0; i < n; ++i) {
                printf("请输入第 %d 个字符和频率（用空格分隔）: ", i + 1);
                while (scanf(" %c %d", &data[i], &freq[i]) != 2 || freq[i] <= 0) {
                    printf("输入格式错误！请重新输入（如 'A 64'，频率为正整数）: ");
                    while (getchar() != '\n');
                }
            }

            // 构建哈夫曼树和编码表
            root = buildHuffmanTree(data, freq, n);
            if (root) {
                char arr[MAX_CODE_LEN] = { 0 };
                generateCodes(root, arr, 0);
                FILE* f = fopen("HFMTREE", "w");
                if (f) fclose(f);
                printf("哈夫曼树已建立并保存到 HFMTREE\n");

                // 可选：打印编码表（方便查看）
                printf("当前编码表：\n");
                for (int i = 0; i < tableSize; i++) {
                    printf("字符 '%c' → 编码：%s\n", codeTable[i].data, codeTable[i].code);
                }
            }
            break;
        }
        case 'E':
        case 'e': {
            if (!root) {
                printf("请先执行初始化（I功能）建立哈夫曼树！\n");
                break;
            }
            printf("请输入源文件（待编码文本）: ");
            scanf("%s", inFile);
            printf("请输入目标文件（编码结果，二进制位存储）: ");
            scanf("%s", outFile);
            encodeText(inFile, outFile);
            printf("编码完成，结果保存到 %s（空间优化：8位编码占1字节）\n", outFile);
            break;
        }
        case 'D':
        case 'd': {
            if (!root) {
                printf("请先执行初始化（I功能）建立哈夫曼树！\n");
                break;
            }
            printf("请输入源文件（待译码的哈夫曼码文件）: ");
            scanf("%s", inFile);
            printf("请输入目标文件（译码结果文本）: ");
            scanf("%s", outFile);
            decodeText(inFile, outFile);
            printf("译码完成，结果保存到 %s\n", outFile);
            break;
        }
        case 'P':
        case 'p': {
            printf("请输入源文件（待打印的编码文件）: ");
            scanf("%s", inFile);
            printf("请输入目标文件（打印结果，字符形式展示0/1）: ");
            scanf("%s", outFile);
            printCodeFile(inFile, outFile);
            printf("\n编码文件已打印到屏幕和 %s（每50位换行）\n", outFile);
            break;
        }
        case 'T':
        case 't': {
            if (!root) {
                printf("请先执行初始化（I功能）建立哈夫曼树！\n");
                break;
            }
            printf("请输入目标文件（哈夫曼树打印结果）: ");
            scanf("%s", outFile);
            FILE* f = fopen(outFile, "w");
            if (f) fclose(f);
            printf("哈夫曼树结构（横向显示，右→根→左）：\n");
            printHuffmanTree(root, 0, outFile);
            printf("\n哈夫曼树已打印到屏幕和 %s\n", outFile);
            break;
        }
        case 'Q':
        case 'q':
            printf("感谢使用，再见！\n");
            break;
        default:
            printf("无效选择，请重新输入！\n");
            while (getchar() != '\n');  // 清空输入缓冲区
            break;
        }
    } while (choice != 'Q' && choice != 'q');

    
    freeHuffmanTree(root);

    return 0;
}