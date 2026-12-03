#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define MAX_USERS 100
#define MAX_IDIOMS 1000
#define MAX_LENGTH 50
#define MAX_FIELD_LENGTH 256  // 新增：字段最大长度
#define MAX_LINE_LENGTH 512   // 新增：行最大长度

// 用户结构体（确保包含所有字段）
typedef struct {
    char username[MAX_LENGTH];
    char password[MAX_LENGTH];
    int learned_idioms[MAX_IDIOMS]; // 已学习的成语ID
    int learned_count;             // 已学习的成语数量
    int favorite_count;            // 收藏成语数量
    int browse_history_count;      // 浏览历史数量
    int favorite_idioms[MAX_IDIOMS];// 收藏的成语ID列表
    int browse_history[MAX_IDIOMS]; // 浏览历史ID列表
} User;

// 用户个人数据结构体
typedef struct {
    char username[MAX_LENGTH];       // 用户名
    int favorite_count;              // 收藏成语数量
    int browse_history_count;        // 浏览历史数量
    int favorite_idioms[MAX_IDIOMS]; // 收藏的成语ID列表
    int browse_history[MAX_IDIOMS];  // 浏览历史ID列表
} UserData;

// 成语结构体（包含完整字段）
typedef struct {
    char name[MAX_FIELD_LENGTH];      // 成语名称
    char source[MAX_FIELD_LENGTH];    // 出处
    char story[MAX_LINE_LENGTH];      // 典故
    char meaning[MAX_LINE_LENGTH];    // 释义
    char pinyin[MAX_LENGTH];          // 拼音
    int category;                     // 分类（1-寓言，2-诗经，3-古代文章，4-其他）
    int difficulty;                   // 难度（1-简单，2-中等，3-困难）
    int contains_number;              // 是否包含数字
    int contains_animal;              // 是否包含动物
    char source_file[MAX_FIELD_LENGTH];// 来源文件
} Idiom;

// 全局变量声明
extern User users[MAX_USERS];
extern int user_count;
extern Idiom idioms[MAX_IDIOMS];
extern int idiom_count;
extern int current_user;

// 函数声明
// 登录模块
void login_menu();
int login();
void register_user();
void save_users();
void load_users();
void create_user_data_space(const char* username);
void debug_print_user_file();
void load_userdata();
void save_userdata();
void add_to_favorite(int idiom_id);
void add_to_browse_history(int idiom_id);
// 删除用户个人数据（收藏和浏览历史）
void delete_user_data(const char* username);
// 从用户数组中删除指定索引的用户账户
void delete_user_account(int user_index);

// 浏览模块
void browse_menu();
void learn_idiom();
void query_idiom();
void analyze_learning();

// 工具函数

void load_idioms();
void clear_screen();
void extract_field(const char* line, char* field); // 新增：提取字段函数声明