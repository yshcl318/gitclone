#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define MAX_USERS 100
#define MAX_IDIOMS 1000
#define MAX_LENGTH 50
#define MAX_FIELD_LENGTH 512  // 增加字段最大长度
#define MAX_LINE_LENGTH 1024  // 增加行最大长度


const char* ALL_IDIOMS_FILE = "all.txt";

// 修改索引文件对应新分类
const char* INDEX_FILES[] = {
    "all.idx",        // qvanbu
    "animal.idx",       // 动物
    "number.idx",       // 数字
    "fable.idx",        // 寓言
    "allusion.idx",     // 典故
    "classic.idx"       // 古文
};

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
    int category;                     // 主分类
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
void login_menu();
int login();
void register_user();
void save_users();
void load_users();
void load_userdata();
void save_userdata();
void add_to_favorite(int idiom_id);
void add_to_browse_history(int idiom_id);
void delete_user_data(const char* username);
void delete_user_account(int user_index);
void show_idiom_details(int idx);
const char* get_category_name(Idiom* idiom);
void browse_menu();
void learn_idiom(int category);
void load_idioms();
void clear_screen();
void extract_field(const char* line, char* field);
void show_opening();
void view_favorites();
void view_browse_history();
void analyze_learning();

void load_idioms();
void clear_screen();
void extract_field(const char* line, char* field); // 新增：提取字段函数声明