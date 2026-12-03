#define _CRT_SECURE_NO_WARNINGS 1
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 4096
#define MAX_PATH 256

// 哈夫曼树节点结构体
typedef struct HuffmanNode {
    unsigned char byte;
    unsigned int weight;
    struct HuffmanNode* left;
    struct HuffmanNode* right;
} HuffmanNode;

// 哈夫曼编码映射表项
typedef struct {
    char code[256];
    int len;
} HuffmanCode;

// 全局变量
unsigned int freq[256] = { 0 };
HuffmanCode code_table[256];

// 函数声明
int compress_file(const char* input_path, const char* output_path);
int decompress_file(const char* input_path, const char* output_path);
int read_file_block(FILE* fp, unsigned char* buffer, int buffer_size);
void count_frequency_block(unsigned char* buffer, int bytes_read);
int count_frequency(const char* file_path);
HuffmanNode* create_node(unsigned char byte, unsigned int weight, HuffmanNode* left, HuffmanNode* right);
HuffmanNode* build_huffman_tree();
void generate_codes(HuffmanNode* node, char* current_code, int depth);
int write_compressed_file(const char* input_path, const char* output_path);
int read_compressed_header(const char* file_path, unsigned char* padding);
HuffmanNode* rebuild_huffman_tree();
int decode_and_write(const char* input_path, const char* output_path, unsigned char padding, HuffmanNode* root);
void free_huffman_tree(HuffmanNode* node);
void generate_output_path(const char* input_path, char* output_path, const char* new_ext);
int file_exists(const char* path);
void handle_file_conflict(char* output_path);

int main() {
    int choice;
    char input_path[MAX_PATH], output_path[MAX_PATH];

    while (1) {
        printf("========================================\n");
        printf("        文本解压缩软件\n");
        printf("========================================\n");
        printf("请选择操作模式：\n");
        printf("1. 压缩文本文件 (.txt -> .cod)\n");
        printf("2. 解压缩文件 (.cod -> .txt)\n");
        printf("3. 退出程序\n");
        printf("========================================\n");
        printf("请输入选项编号（1/2/3）：");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("\n输入无效，请重新输入！\n\n");
            continue;
        }
        getchar();

        switch (choice) {
        case 1:
            printf("\n请输入待压缩的.txt文件完整路径：");
            fgets(input_path, sizeof(input_path), stdin);
            input_path[strcspn(input_path, "\n")] = '\0';

            if (strstr(input_path, ".txt") == NULL) {
                printf("错误：仅支持压缩.txt格式的文本文件！\n\n");
                break;
            }

            generate_output_path(input_path, output_path, ".cod");
            handle_file_conflict(output_path);
            if (output_path[0] == '\0') {
                printf("本次操作已取消。\n\n");
                break;
            }

            printf("正在压缩文件，请稍候...\n");
            if (compress_file(input_path, output_path) == 0) {
                printf("压缩成功！压缩文件已生成：%s\n\n", output_path);
            }
            else {
                printf("压缩失败！\n\n");
            }
            break;

        case 2:
            printf("\n请输入待解压缩的.cod文件完整路径：");
            fgets(input_path, sizeof(input_path), stdin);
            input_path[strcspn(input_path, "\n")] = '\0';

            if (strstr(input_path, ".cod") == NULL) {
                printf("错误：仅支持解压缩.cod格式的文件！\n\n");
                break;
            }

            generate_output_path(input_path, output_path, ".txt");
            handle_file_conflict(output_path);
            if (output_path[0] == '\0') {
                printf("本次操作已取消。\n\n");
                break;
            }

            printf("正在解压缩文件，请稍候...\n");
            if (decompress_file(input_path, output_path) == 0) {
                printf("解压缩成功！原始文件已还原：%s\n\n", output_path);
            }
            else {
                printf("解压缩失败！\n\n");
            }
            break;

        case 3:
            printf("感谢使用，再见！\n");
            return 0;

        default:
            printf("\n输入无效，请重新输入！\n\n");
            break;
        }
    }
}

// 文件流式读取单元
int read_file_block(FILE* fp, unsigned char* buffer, int buffer_size) {
    if (fp == NULL || buffer == NULL || buffer_size <= 0) {
        return -1;
    }
    return (int)fread(buffer, 1, buffer_size, fp);
}

// 字节频率统计单元
void count_frequency_block(unsigned char* buffer, int bytes_read) {
    if (buffer == NULL || bytes_read <= 0) {
        return;
    }
    for (int i = 0; i < bytes_read; i++) {
        freq[buffer[i]]++;
    }
}

// 频率统计主函数
int count_frequency(const char* file_path) {
    FILE* fp = fopen(file_path, "rb");
    if (fp == NULL) {
        printf("错误：无法打开文件 %s\n", file_path);
        return -1;
    }

    unsigned char buffer[BUFFER_SIZE];
    int bytes_read;
    while ((bytes_read = read_file_block(fp, buffer, BUFFER_SIZE)) > 0) {
        count_frequency_block(buffer, bytes_read);
    }

    fclose(fp);
    return bytes_read < 0 ? -1 : 0;
}

// 哈夫曼节点创建单元
HuffmanNode* create_node(unsigned char byte, unsigned int weight, HuffmanNode* left, HuffmanNode* right) {
    HuffmanNode* node = (HuffmanNode*)malloc(sizeof(HuffmanNode));
    if (node == NULL) {
        printf("错误：内存分配失败！\n");
        return NULL; // 返回空指针，由上层函数处理错误
    }
    node->byte = byte;
    node->weight = weight;
    node->left = left;
    node->right = right;
    return node;
}

// 哈夫曼树构建单元
HuffmanNode* build_huffman_tree() {
    HuffmanNode* nodes[512];
    int node_count = 0;

    // 初始化叶子节点
    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            nodes[node_count] = create_node((unsigned char)i, freq[i], NULL, NULL);
            if (nodes[node_count] == NULL) {
                // 释放已分配的节点内存
                for (int j = 0; j < node_count; j++) {
                    free(nodes[j]);
                }
                return NULL;
            }
            node_count++;
        }
    }

    if (node_count == 0) {
        return NULL; // 空文件
    }

    // 合并节点
    while (node_count > 1) {
        // 查找两个权重最小的节点
        int min1 = 0, min2 = 1;
        if (nodes[min1]->weight > nodes[min2]->weight ||
            (nodes[min1]->weight == nodes[min2]->weight && nodes[min1]->byte > nodes[min2]->byte)) {
            int temp = min1;
            min1 = min2;
            min2 = temp;
        }

        for (int i = 2; i < node_count; i++) {
            if (nodes[i]->weight < nodes[min1]->weight ||
                (nodes[i]->weight == nodes[min1]->weight && nodes[i]->byte < nodes[min1]->byte)) {
                min2 = min1;
                min1 = i;
            }
            else if (nodes[i]->weight < nodes[min2]->weight ||
                (nodes[i]->weight == nodes[min2]->weight && nodes[i]->byte < nodes[min2]->byte)) {
                min2 = i;
            }
        }

        // 创建新的父节点
        HuffmanNode* parent = create_node(0, nodes[min1]->weight + nodes[min2]->weight, nodes[min1], nodes[min2]);
        if (parent == NULL) {
            // 释放所有已分配的节点内存
            for (int i = 0; i < node_count; i++) {
                free(nodes[i]);
            }
            return NULL;
        }

        // 替换数组中的节点
        nodes[min1] = parent;
        nodes[min2] = nodes[node_count - 1];
        node_count--;
    }

    return nodes[0];
}

// 哈夫曼编码生成单元
void generate_codes(HuffmanNode* node, char* current_code, int depth) {
    if (node->left == NULL && node->right == NULL) {
        current_code[depth] = '\0';
        strcpy(code_table[node->byte].code, current_code);
        code_table[node->byte].len = depth;
        return;
    }

    current_code[depth] = '0';
    generate_codes(node->left, current_code, depth + 1);

    current_code[depth] = '1';
    generate_codes(node->right, current_code, depth + 1);
}

// 压缩文件写入单元
int write_compressed_file(const char* input_path, const char* output_path) {
    FILE* in_fp = fopen(input_path, "rb");
    FILE* out_fp = fopen(output_path, "wb");
    if (in_fp == NULL || out_fp == NULL) {
        printf("错误：无法打开文件！\n");
        if (in_fp != NULL) fclose(in_fp);
        if (out_fp != NULL) fclose(out_fp);
        return -1;
    }

    // 写入频率表元数据
    fwrite(freq, sizeof(unsigned int), 256, out_fp);
    long padding_pos = ftell(out_fp);
    unsigned char padding = 0;
    fwrite(&padding, sizeof(unsigned char), 1, out_fp);

    unsigned char buffer[BUFFER_SIZE];
    int bytes_read;
    unsigned char bit_buffer = 0;
    int bit_count = 0;

    // 流式读取原始文件并编码
    while ((bytes_read = read_file_block(in_fp, buffer, BUFFER_SIZE)) > 0) {
        for (int i = 0; i < bytes_read; i++) {
            HuffmanCode* code = &code_table[buffer[i]];
            for (int j = 0; j < code->len; j++) {
                bit_buffer <<= 1;
                if (code->code[j] == '1') {
                    bit_buffer |= 1;
                }
                bit_count++;

                if (bit_count == 8) {
                    fwrite(&bit_buffer, 1, 1, out_fp);
                    bit_buffer = 0;
                    bit_count = 0;
                }
            }
        }
    }

    // 处理剩余比特位
    if (bit_count > 0) {
        padding = 8 - bit_count;
        bit_buffer <<= padding;
        fwrite(&bit_buffer, 1, 1, out_fp);
    }

    // 回写补零个数
    fseek(out_fp, padding_pos, SEEK_SET);
    fwrite(&padding, sizeof(unsigned char), 1, out_fp);

    fclose(in_fp);
    fclose(out_fp);
    return bytes_read < 0 ? -1 : 0;
}

// 压缩文件读取与元数据解析单元
int read_compressed_header(const char* file_path, unsigned char* padding) {
    FILE* fp = fopen(file_path, "rb");
    if (fp == NULL) {
        printf("错误：无法打开文件 %s\n", file_path);
        return -1;
    }

    // 读取1024字节频率表 + 1字节补零个数
    fread(freq, sizeof(unsigned int), 256, fp);
    fread(padding, sizeof(unsigned char), 1, fp);

    fclose(fp);
    return 0;
}

// 哈夫曼树重建单元
HuffmanNode* rebuild_huffman_tree() {
    return build_huffman_tree();
}

// 二进制数据解码+原始字节写入单元
int decode_and_write(const char* input_path, const char* output_path, unsigned char padding, HuffmanNode* root) {
    FILE* in_fp = fopen(input_path, "rb");
    FILE* out_fp = fopen(output_path, "wb");
    if (in_fp == NULL || out_fp == NULL) {
        printf("错误：无法打开文件！\n");
        if (in_fp != NULL) fclose(in_fp);
        if (out_fp != NULL) fclose(out_fp);
        return -1;
    }

    // 跳过头部1025字节元数据
    fseek(in_fp, 1025, SEEK_SET);
    fseek(in_fp, 0, SEEK_END);
    long file_size = ftell(in_fp);
    long data_size = file_size - 1025;
    fseek(in_fp, 1025, SEEK_SET);

    if (data_size <= 0) {
        fclose(in_fp);
        fclose(out_fp);
        return 0;
    }

    unsigned char* data = (unsigned char*)malloc(data_size);
    if (data == NULL) {
        printf("错误：内存分配失败！\n");
        fclose(in_fp);
        fclose(out_fp);
        return -1;
    }
    fread(data, 1, data_size, in_fp);

    HuffmanNode* current = root;

    // 逐位解码并立即写入文件
    for (long i = 0; i < data_size; i++) {
        unsigned char byte = data[i];
        int bits_to_process = 8;

        // 最后一个字节跳过补零位
        if (i == data_size - 1) {
            bits_to_process = 8 - padding;
        }

        for (int j = 7; j >= 8 - bits_to_process; j--) {
            int bit = (byte >> j) & 1;
            current = (bit == 0) ? current->left : current->right;

            if (current->left == NULL && current->right == NULL) {
                fwrite(&current->byte, 1, 1, out_fp);
                current = root;
            }
        }
    }

    free(data);
    fclose(in_fp);
    fclose(out_fp);
    return 0;
}

// 哈夫曼树内存释放单元
void free_huffman_tree(HuffmanNode* node) {
    if (node == NULL) {
        return;
    }
    free_huffman_tree(node->left);
    free_huffman_tree(node->right);
    free(node);
}

// 输出文件路径生成单元
void generate_output_path(const char* input_path, char* output_path, const char* new_ext) {
    strcpy(output_path, input_path);
    char* dot = strrchr(output_path, '.');
    if (dot != NULL) {
        strcpy(dot, new_ext);
    }
    else {
        strcat(output_path, new_ext);
    }
}

// 文件存在检测单元
int file_exists(const char* path) {
    FILE* fp = fopen(path, "rb");
    if (fp != NULL) {
        fclose(fp);
        return 1;
    }
    return 0;
}

// 文件冲突处理单元
void handle_file_conflict(char* output_path) {
    while (file_exists(output_path)) {
        int choice;
        printf("\n警告：输出文件 %s 已存在！\n", output_path);
        printf("请选择操作：\n");
        printf("1. 覆盖原有文件\n");
        printf("2. 输入新的文件名\n");
        printf("3. 取消本次操作\n");
        printf("请输入选项（1/2/3）：");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("输入无效，请重新输入！\n");
            continue;
        }
        getchar();

        switch (choice) {
        case 1:
            return;
        case 2:
            printf("请输入新的文件名（含后缀）：");
            fgets(output_path, MAX_PATH, stdin);
            output_path[strcspn(output_path, "\n")] = '\0';
            break;
        case 3:
            output_path[0] = '\0';
            return;
        default:
            printf("输入无效，请重新输入！\n");
            break;
        }
    }
}

// 压缩主调度单元
int compress_file(const char* input_path, const char* output_path) {
    memset(freq, 0, sizeof(freq));

    if (count_frequency(input_path) != 0) {
        return -1;
    }

    HuffmanNode* root = build_huffman_tree();
    if (root == NULL) {
        // 空文件处理
        FILE* fp = fopen(output_path, "wb");
        if (fp == NULL) {
            printf("错误：无法创建输出文件！\n");
            return -1;
        }
        fwrite(freq, sizeof(unsigned int), 256, fp);
        unsigned char padding = 0;
        fwrite(&padding, sizeof(unsigned char), 1, fp);
        fclose(fp);
        return 0;
    }

    char current_code[256] = { 0 };
    memset(code_table, 0, sizeof(code_table));
    generate_codes(root, current_code, 0);

    int ret = write_compressed_file(input_path, output_path);

    free_huffman_tree(root);
    return ret;
}

// 解压缩主调度单元
int decompress_file(const char* input_path, const char* output_path) {
    unsigned char padding;

    if (read_compressed_header(input_path, &padding) != 0) {
        return -1;
    }

    HuffmanNode* root = rebuild_huffman_tree();
    if (root == NULL) {
        // 空文件处理
        FILE* fp = fopen(output_path, "wb");
        if (fp == NULL) {
            printf("错误：无法创建输出文件！\n");
            return -1;
        }
        fclose(fp);
        return 0;
    }

    // 直接传递根节点，避免重复构建
    int ret = decode_and_write(input_path, output_path, padding, root);

    free_huffman_tree(root);
    return ret;
}