#define _CRT_SECURE_NO_WARNINGS 1// 禁用安全警告
#include "idiom_learning_system.h"

// 全局变量定义
User users[MAX_USERS];          // 用户数据数组，存储所有用户信息
int user_count = 0;             // 用户数量计数器
Idiom idioms[MAX_IDIOMS];       // 成语数据数组，存储所有成语信息
int idiom_count = 0;             // 成语数量计数器
int current_user = -1;           // 当前登录用户索引，-1表示未登录

// 定义数据文件
const char* USER_FILE = "users.dat";
const char* USERDATA_FILE = "userdata.dat";

// 主函数
int main() {
    srand((unsigned int)time(NULL));
    // 从文件加载用户数据
    load_users();
    // 加载用户个人数据
    load_userdata();

    // 显示系统登录菜单，进入主交互循环
    login_menu();

    return 0;
}

// 清屏
void clear_screen() {
    system("cls");
}

// 加载成语数据（从六个文档中读取）
void load_idioms() {
    idiom_count = 0; // 重置计数
    const char* filenames[] = { "max.txt", "mid.txt", "low.txt", "history.txt", "animal.txt", "number.txt" };
    int file_count = sizeof(filenames) / sizeof(filenames[0]);

    for (int f = 0; f < file_count; f++) {
        FILE* file = fopen(filenames[f], "r");
        if (!file) {
            printf("警告：无法打开文件 %s\n", filenames[f]);
            continue;
        }

        char line[MAX_LINE_LENGTH];
        Idiom temp_idiom = { 0 }; // 临时存储当前成语
        int has_name = 0, has_pinyin = 0, has_meaning = 0; // 标记字段是否完整

        while (fgets(line, MAX_LINE_LENGTH, file)) {
            // 去除换行符和空格
            line[strcspn(line, "\n\r")] = '\0';
            if (strlen(line) == 0) continue; // 跳过空行（无论是否存在）

            // 1. 解析成语名称（非字段行，且名称未设置时）
            if (strstr(line, "拼音：") == NULL && strstr(line, "出处：") == NULL && strstr(line, "释义：") == NULL) {
                // 若已有完整成语（名称+拼音+释义），先保存上一个
                if (has_name && has_pinyin && has_meaning) {
                    if (idiom_count < MAX_IDIOMS) {
                        strcpy(temp_idiom.source_file, filenames[f]);
                        idioms[idiom_count++] = temp_idiom;
                        memset(&temp_idiom, 0, sizeof(Idiom)); // 重置
                        has_name = has_pinyin = has_meaning = 0; // 重置标记
                    }
                }
                // 设置当前成语名称
                strncpy(temp_idiom.name, line, MAX_FIELD_LENGTH - 1);
                has_name = 1;
                continue;
            }

            // 2. 解析拼音（触发时检查上一个成语是否完整）
            if (strstr(line, "拼音：") != NULL) {
                // 若上一个成语字段完整，先保存
                if (has_name && has_pinyin && has_meaning) {
                    if (idiom_count < MAX_IDIOMS) {
                        strcpy(temp_idiom.source_file, filenames[f]);
                        idioms[idiom_count++] = temp_idiom;
                        memset(&temp_idiom, 0, sizeof(Idiom));
                        has_name = has_pinyin = has_meaning = 0;
                    }
                }
                extract_field(line, temp_idiom.pinyin);
                has_pinyin = 1;
                continue;
            }

            // 3. 解析出处
            if (strstr(line, "出处：") != NULL) {
                extract_field(line, temp_idiom.source);
                continue;
            }

            // 4. 解析释义（最后一个字段，标记当前成语完整）
            if (strstr(line, "释义：") != NULL) {
                extract_field(line, temp_idiom.meaning);
                strcpy(temp_idiom.story, temp_idiom.meaning); // 典故复用释义
                has_meaning = 1;
                continue;
            }
        }

        // 保存文件末尾的最后一个成语
        if (has_name && has_pinyin && has_meaning && idiom_count < MAX_IDIOMS) {
            strcpy(temp_idiom.source_file, filenames[f]);
            idioms[idiom_count++] = temp_idiom;
        }

        fclose(file);
    }


    // 设置分类和难度（示例逻辑，可根据实际需求调整）
    for (int i = 0; i < idiom_count; i++) {
        // 分类：根据来源文件简单划分
        if (strcmp(idioms[i].source_file, "history.txt") == 0) {
            idioms[i].category = 3; // 古代文章
        }
        else if (strstr(idioms[i].source, "《诗经》") || strstr(idioms[i].source, "《楚辞》")) {
            idioms[i].category = 2; // 诗经
        }
        else if (strstr(idioms[i].meaning, "喻") && strstr(idioms[i].source, "《韩非子》")) {
            idioms[i].category = 1; // 寓言
        }
        else {
            idioms[i].category = 4; // 其他
        }

        // 难度：根据文件来源划分
        if (strcmp(idioms[i].source_file, "history.txt") == 0 || strcmp(idioms[i].source_file, "max.txt") == 0) {
            idioms[i].difficulty = 3; // 困难（history.txt 和 max.txt）
        }
        else if (strcmp(idioms[i].source_file, "animal.txt") == 0 || strcmp(idioms[i].source_file, "mid.txt") == 0) {
            idioms[i].difficulty = 2; // 中等（animal.txt 和 mid.txt）
        }
        else if (strcmp(idioms[i].source_file, "number.txt") == 0 || strcmp(idioms[i].source_file, "low.txt") == 0) {
            idioms[i].difficulty = 1; // 简单（number.txt 和 low.txt）
        }

        // 检查成语是否包含中文数字
        const char* chinese_numbers = "一二三四五六七八九十百千万";
        idioms[i].contains_number = 0;

        for (int j = 0; idioms[i].name[j] != '\0'; j++) {

            // 检查当前字符是否为中文数字
            for (int k = 0; chinese_numbers[k] != '\0'; k += 2) {
                if (idioms[i].name[j] == chinese_numbers[k] &&
                    idioms[i].name[j + 1] == chinese_numbers[k + 1]) {
                    idioms[i].contains_number = 1;
                    break;
                }
            }

            if (idioms[i].contains_number) break;
        }

        // 是否包含动物（简单匹配常见动物字）
        const char* animals[] = { "龙", "虎", "马", "牛", "羊", "鸡", "狗", "猪", "兔", "蛇", "狼", "狐", "鸟", "鱼", "豹", "鹤", NULL };
        idioms[i].contains_animal = 0;
        for (int j = 0; animals[j]; j++) {
            if (strstr(idioms[i].name, animals[j])) {
                idioms[i].contains_animal = 1;
                break;
            }
        }
    }

    printf("成功加载 %d 个成语数据\n", idiom_count);
}

// 从行中提取冒号后内容
void extract_field(const char* line, char* field) {
    const char* colon = strchr(line, '：');  // 优先处理中文冒号
    if (!colon) colon = strchr(line, ':');   // 兼容英文冒号
    if (colon) {
        strncpy(field, colon + 1, MAX_FIELD_LENGTH - 1);
        field[MAX_FIELD_LENGTH - 1] = '\0';
        // 去除换行符和回车符
        char* newline = strchr(field, '\n');
        if (newline) *newline = '\0';
        char* carriage = strchr(field, '\r');
        if (carriage) *carriage = '\0';
    }
    else {
        strncpy(field, line, MAX_FIELD_LENGTH - 1);  // 无冒号时直接复制
        field[MAX_FIELD_LENGTH - 1] = '\0';
    }
}

// 加载用户数据
void load_users() {
    FILE* file = fopen(USER_FILE, "rb");
    if (file) {
        fread(&user_count, sizeof(int), 1, file);
        if (user_count > MAX_USERS) {
            user_count = MAX_USERS;
            printf("警告：用户数量超过最大值，只加载前 %d 个用户\n", MAX_USERS);
        }
        fread(users, sizeof(User), user_count, file);
        fclose(file);
        printf("成功加载 %d 个用户数据\n", user_count);
    }
    else {
        user_count = 0;
        printf("用户数据文件不存在，初始化用户数量为0\n");
    }
}

// 保存用户数据
void save_users() {
    FILE* file = fopen(USER_FILE, "wb");
    if (file) {
        fwrite(&user_count, sizeof(int), 1, file);
        fwrite(users, sizeof(User), user_count, file);
        fclose(file);
        printf("用户数据已保存到 %s\n", USER_FILE);
    }
    else {
        printf("无法保存用户数据！\n");
    }
}

// 加载用户个人数据（收藏和浏览历史）
void load_userdata() {
    if (current_user == -1) return;

    FILE* file = fopen(USERDATA_FILE, "rb");
    if (file) {
        UserData temp_data;
        // 遍历文件，找到当前用户的数据
        while (fread(&temp_data, sizeof(UserData), 1, file)) {
            if (strcmp(temp_data.username, users[current_user].username) == 0) {
                // 复制收藏和浏览历史
                users[current_user].favorite_count = temp_data.favorite_count;
                users[current_user].browse_history_count = temp_data.browse_history_count;
                memcpy(users[current_user].favorite_idioms, temp_data.favorite_idioms, sizeof(int) * MAX_IDIOMS);
                memcpy(users[current_user].browse_history, temp_data.browse_history, sizeof(int) * MAX_IDIOMS);
                break;
            }
        }
        fclose(file);
        printf("成功加载用户个人数据\n");
    }
    else {
        // 文件不存在时创建新文件
        file = fopen(USERDATA_FILE, "wb");
        if (file) {
            fclose(file);
            printf("已创建用户个人数据文件 %s\n", USERDATA_FILE);
        }
        else {
            printf("无法创建用户个人数据文件！\n");
        }
    }
}

// 保存用户个人数据（收藏和浏览历史）
void save_userdata()

{
    if (current_user == -1) return;

    FILE* file = fopen(USERDATA_FILE, "rb+");
    if (!file) {
        // 文件不存在时创建新文件
        file = fopen(USERDATA_FILE, "wb");
        if (!file) {
            printf("无法创建用户个人数据文件！\n");
            return;
        }
    }

    if (file) {
        UserData temp_data;
        int found = 0;

        // 尝试找到当前用户的数据进行更新
        while (fread(&temp_data, sizeof(UserData), 1, file) && !found) {
            if (strcmp(temp_data.username, users[current_user].username) == 0) {
                found = 1;
                // 更新数据
                temp_data.favorite_count = users[current_user].favorite_count;
                temp_data.browse_history_count = users[current_user].browse_history_count;
                memcpy(temp_data.favorite_idioms, users[current_user].favorite_idioms, sizeof(int) * MAX_IDIOMS);
                memcpy(temp_data.browse_history, users[current_user].browse_history, sizeof(int) * MAX_IDIOMS);

                // 回写更新后的数据
                long offset = -((long)sizeof(UserData));
                fseek(file, offset, SEEK_CUR);
                fwrite(&temp_data, sizeof(UserData), 1, file);
            }
        }

        // 如果未找到当前用户数据，则添加新记录
        if (!found) {
            UserData new_data;
            strcpy(new_data.username, users[current_user].username);
            new_data.favorite_count = users[current_user].favorite_count;
            new_data.browse_history_count = users[current_user].browse_history_count;
            memcpy(new_data.favorite_idioms, users[current_user].favorite_idioms, sizeof(int) * MAX_IDIOMS);
            memcpy(new_data.browse_history, users[current_user].browse_history, sizeof(int) * MAX_IDIOMS);

            fseek(file, 0, SEEK_END);
            fwrite(&new_data, sizeof(UserData), 1, file);
        }

        fclose(file);
        printf("用户个人数据已保存到 %s\n", USERDATA_FILE);
    }
    else {
        printf("无法保存用户个人数据！\n");
    }
}

// 添加成语到收藏
void add_to_favorite(int idiom_id) {
    if (current_user == -1) return;

    // 检查是否已收藏
    for (int i = 0; i < users[current_user].favorite_count; i++) {
        if (users[current_user].favorite_idioms[i] == idiom_id) {
            printf("该成语已在收藏中\n");
            return;
        }
    }

    // 检查收藏数量是否达到上限
    if (users[current_user].favorite_count >= 100) {
        printf("收藏数量已达上限(100个)\n");
        return;
    }

    // 添加到收藏
    users[current_user].favorite_idioms[users[current_user].favorite_count++] = idiom_id;
    save_userdata();
    printf("已添加到收藏\n");
}

// 添加成语到浏览历史
void add_to_browse_history(int idiom_id) {
    if (current_user == -1) return;

    // 检查是否已在历史中（保留最新的100条）
    // 移除旧的历史记录（如果已存在）
    for (int i = 0; i < users[current_user].browse_history_count; i++) {
        if (users[current_user].browse_history[i] == idiom_id) {
            // 将后面的记录前移
            for (int j = i; j < users[current_user].browse_history_count - 1; j++) {
                users[current_user].browse_history[j] = users[current_user].browse_history[j + 1];
            }
            users[current_user].browse_history_count--;
            break;
        }
    }

    // 添加到历史开头
    if (users[current_user].browse_history_count < 100) {
        // 从后往前移动记录，保留最新的100条
        for (int i = users[current_user].browse_history_count; i > 0; i--) {
            users[current_user].browse_history[i] = users[current_user].browse_history[i - 1];
        }
        users[current_user].browse_history[0] = idiom_id;
        if (users[current_user].browse_history_count < 100) {
            users[current_user].browse_history_count++;
        }
        save_userdata();
    }
}

// 登录函数
int login() {
    char username[MAX_FIELD_LENGTH] = { 0 };
    char password[MAX_FIELD_LENGTH] = { 0 };

    clear_screen();
    printf("\n\n\t\t===== 用户登录 ====\n");

    // 输入用户名
    printf("\n\t用户名: ");
    if (fgets(username, MAX_FIELD_LENGTH, stdin) != NULL) {
        username[strcspn(username, "\n")] = 0; // 移除换行符
    }
    else {
        printf("输入错误，请重试\n");
        return 0;
    }

    // 输入密码
    printf("\n\t密码: ");
    if (fgets(password, MAX_FIELD_LENGTH, stdin) != NULL) {
        password[strcspn(password, "\n")] = 0; // 移除换行符
    }
    else {
        printf("\n\t输入错误，请重试\n");
        return 0;
    }

    // 验证用户名和密码
    for (int i = 0; i < user_count; i++) {
        if (strcmp(users[i].username, username) == 0 &&
            strcmp(users[i].password, password) == 0) {
            current_user = i;
            // 加载当前用户的个人数据
            load_userdata();
            printf("\n\t登录成功！欢迎 %s\n", username);
            Sleep(1000);
            return 1;
        }
    }

    printf("\n\t用户名或密码错误！\n");
    Sleep(1000);
    return 0;
}

// 注册函数
void register_user() {
    char username[MAX_FIELD_LENGTH] = { 0 };
    char password[MAX_FIELD_LENGTH] = { 0 };
    char confirm_password[MAX_FIELD_LENGTH] = { 0 };

    clear_screen();
    printf("\n\n\t\t\t===== 用户注册 ====\n");

    // 循环直到输入唯一用户名
    while (1) {
        printf("\n\n\t用户名: ");
        if (fgets(username, MAX_FIELD_LENGTH, stdin) != NULL) {
            username[strcspn(username, "\n")] = 0; // 移除换行符
        }
        else {
            printf("输入错误，请重试\n");
            continue;
        }

        // 检查用户名是否已存在
        int exists = 0;
        for (int i = 0; i < user_count; i++) {
            if (strcmp(users[i].username, username) == 0) {
                exists = 1;
                break;
            }
        }

        if (exists) {
            printf("该用户名已存在，请重新输入！\n");
        }
        else {
            break;
        }
    }

    // 循环直到密码一致
    while (1) {
        printf("\n\n\t密码: ");
        if (fgets(password, MAX_FIELD_LENGTH, stdin) != NULL) {
            password[strcspn(password, "\n")] = 0; // 移除换行符
        }
        else {
            printf("输入错误，请重试\n");
            continue;
        }

        printf("\n\n\t确认密码: ");
        if (fgets(confirm_password, MAX_FIELD_LENGTH, stdin) != NULL) {
            confirm_password[strcspn(confirm_password, "\n")] = 0; // 移除换行符
        }
        else {
            printf("输入错误，请重试\n");
            continue;
        }

        if (strcmp(password, confirm_password) == 0) {
            break;
        }
        else {
            printf("两次输入的密码不一致，请重新输入！\n");
        }
    }

    // 添加新用户
    if (user_count < MAX_USERS) {
        strcpy_s(users[user_count].username, MAX_FIELD_LENGTH, username);
        strcpy_s(users[user_count].password, MAX_FIELD_LENGTH, password);
        users[user_count].learned_count = 0;
        users[user_count].favorite_count = 0;
        users[user_count].browse_history_count = 0;
        user_count++;

        // 保存用户数据
        save_users();
        // 为新用户创建个人数据
        save_userdata();

        printf("\n\n\t注册成功！\n");
    }
    else {
        printf("\n\n\t用户数量已达到最大值，无法注册！\n");
    }
    Sleep(1000);
}

// 注销功能
// 从用户数组中删除指定索引的用户
void delete_user_account(int user_index) {
    FILE* in_file = fopen(USERDATA_FILE, "rb");
    if (!in_file) {
        printf("用户个人数据文件不存在，无需删除\n");
        return;
    }
    if (user_index < 0 || user_index >= user_count) {
        return;
    }

    // 将后面的用户前移
    for (int i = user_index; i < user_count - 1; i++) {
        users[i] = users[i + 1];
    }
    user_count--;

    // 保存更新后的用户数据
    save_users();
}

// 删除用户个人数据
void delete_user_data(const char* username) {
    FILE* in_file = fopen(USERDATA_FILE, "rb");
    if (!in_file) {
        printf("用户个人数据文件不存在\n");
        return;
    }

    FILE* temp_file = fopen("temp_userdata.dat", "wb");
    if (!temp_file) {
        fclose(in_file);
        printf("无法创建临时文件\n");
        return;
    }

    UserData temp_data;
    int deleted = 0;

    // 读取原文件并过滤掉要删除的用户
    while (fread(&temp_data, sizeof(UserData), 1, in_file)) {
        if (strcmp(temp_data.username, username) != 0) {
            // 写入其他用户数据到临时文件
            fwrite(&temp_data, sizeof(UserData), 1, temp_file);
        }
        else {
            deleted = 1;
        }
    }

    fclose(in_file);
    fclose(temp_file);

    // 删除原文件并重命名临时文件
    remove(USERDATA_FILE);
    rename("temp_userdata.dat", USERDATA_FILE);

    if (deleted) {
        printf("已删除用户 %s 的个人数据\n", username);
    }
    else {
        printf("未找到用户 %s 的个人数据\n", username);
    }
}

// 浏览菜单函数
void browse_menu() {
    int choice;
    load_idioms();

    while (1) {
        clear_screen();
        printf("\n\n\t\t\t欢迎 %s\n", users[current_user].username);
        printf("\n\n\t===========================================================");
        printf("\n\n\t\t1. 学习成语\n");
        printf("\n\n\t\t2. 查看学习记录\n");
        printf("\n\n\t\t3. 查看收藏\n");
        printf("\n\n\t\t4. 查看浏览历史\n");
        printf("\n\n\t\t5. 查找成语\n");
        printf("\n\n\t\t6. 学习统计\n");
        printf("\n\n\t\t7. 注销\n");
        printf("\n\n\t\t0. 退出\n");
        printf("\n\n\t===========================================================");
        printf("\n\n\t\t请选择: ");

        // 处理数字输入
        if (scanf("%d", &choice) != 1) {
            // 输入非数字时清空缓冲区
            while (getchar() != '\n');
            printf("无效选择，请输入数字\n");
            Sleep(1000);
            continue;
        }
        getchar(); // 消耗换行符

        switch (choice) {
        case 1:
            // 学习成语功能
            if (idiom_count > 0) {
                int index = rand() % idiom_count;
                printf("\n===== 学习成语 =====\n");
                printf("成语: %s\n", idioms[index].name);
                printf("拼音: %s\n", idioms[index].pinyin);
                printf("出处: %s\n", idioms[index].source);
                printf("释义: %s\n", idioms[index].meaning);

                // 添加到浏览历史
                add_to_browse_history(index);

                // 标记为已学习
                int is_learned = 0;
                for (int i = 0; i < users[current_user].learned_count; i++) {
                    if (users[current_user].learned_idioms[i] == index) {
                        is_learned = 1;
                        break;
                    }
                }
                if (!is_learned && users[current_user].learned_count < MAX_IDIOMS) {
                    users[current_user].learned_idioms[users[current_user].learned_count++] = index;
                    save_users();
                    printf("\n已添加到学习记录\n");
                }
                else {
                    printf("\n已在学习记录中\n");
                }

                // 提供收藏选项
                printf("\n是否收藏此成语? (1-是 0-否): ");
                int favorite_choice;
                scanf("%d", &favorite_choice);
                getchar();
                if (favorite_choice == 1) {
                    add_to_favorite(index);
                }

                printf("\n按任意键继续...");
                getchar();
            }
            else {
                printf("暂无成语数据\n");
                Sleep(1000);
            }
            break;

        case 2:
            // 查看学习记录
            printf("\n===== 学习记录 ====\n");
            if (users[current_user].learned_count == 0) {
                printf("暂无学习记录\n");
            }
            else {
                for (int i = 0; i < users[current_user].learned_count; i++) {
                    int idx = users[current_user].learned_idioms[i];
                    printf("%d. %s\n", i + 1, idioms[idx].name);
                }
            }
            printf("\n按任意键继续...");
            getchar();
            break;

        case 3:
            // 查看收藏
            printf("\n===== 收藏的成语 ====\n");
            if (users[current_user].favorite_count == 0) {
                printf("暂无收藏\n");
            }
            else {
                for (int i = 0; i < users[current_user].favorite_count; i++) {
                    int idx = users[current_user].favorite_idioms[i];
                    printf("%d. %s\n", i + 1, idioms[idx].name);
                }
            }
            printf("\n按任意键继续...");
            getchar();
            break;

        case 4:
            // 查看浏览历史
            printf("\n===== 浏览历史 ====\n");
            if (users[current_user].browse_history_count == 0) {
                printf("暂无浏览历史\n");
            }
            else {
                for (int i = 0; i < users[current_user].browse_history_count; i++) {
                    int idx = users[current_user].browse_history[i];
                    printf("%d. %s\n", i + 1, idioms[idx].name);
                }
            }
            printf("\n按任意键继续...");
            getchar();
            break;
        case 5:
            Find_idioms();
            break;

        case 6:
            analyze_learning();
            break;

        case 7:
            // 注销账户功能（关键修改部分）
            printf("\n\n\t警告：注销将删除您的账户及所有数据，此操作不可恢复！\n");
            printf("\n\t确认注销账户? (y/n): ");
            char confirm;
            scanf(" %c", &confirm); // 注意%c前的空格，吸收前导空白
            getchar(); // 消耗换行符

            if (confirm == 'y' || confirm == 'Y') {
                // 删除用户个人数据
                delete_user_data(users[current_user].username);

                // 从用户数组中删除当前用户
                delete_user_account(current_user);

                printf("\n\t账户已注销，所有数据已删除\n");
                current_user = -1;
                Sleep(3000);
                return; // 返回登录菜单
            }
            else {
                printf("\n\t已取消注销\n");
            }
            Sleep(3000);
            break;

        case 0:
            return;


        default:
            printf("无效选择，请重新输入！\n");
            Sleep(3000);
        }
    }
}

// 登陆菜单
void login_menu() {
    int choice;

    while (1) {
        clear_screen();
        printf("\n\n\t\t\t成语学习系统 \n");
        printf("\n\n\t===========================================================");
        printf("\n\n\t\t1. 登录\n");
        printf("\n\n\t\t2. 注册\n");
        printf("\n\n\t\t0. 退出\n");
        printf("\n\n\t===========================================================");
        printf("\n\n\t\t\t请选择: ");

        // 处理数字输入
        if (scanf("%d", &choice) != 1) {
            // 输入非数字时清空缓冲区
            while (getchar() != '\n');
            printf("无效选择，请输入数字\n");
            Sleep(1000);
            continue;
        }
        getchar(); // 消耗换行符

        switch (choice) {
        case 1:
            if (login()) {
                browse_menu();
            }
            break;
        case 2:
            register_user();
            break;
        case 0:
            return;
        default:
            printf("无效选择，请重新输入！\n");
            Sleep(1000);
        }
    }
}

// 成语搜索功能
int Find_idioms()
{
    clear_screen();
    printf("\n===== 成语搜索 =====\n");
    printf("请输入成语名称或关键词: ");

    char keyword[MAX_FIELD_LENGTH];
    if (fgets(keyword, MAX_FIELD_LENGTH, stdin) != NULL) {
        keyword[strcspn(keyword, "\n")] = 0; // 移除换行符
    }

    int found_count = 0;
    int found_indices[MAX_IDIOMS]; // 存储找到的成语索引

    // 搜索所有成语
    for (int i = 0; i < idiom_count; i++) {
        if (strstr(idioms[i].name, keyword) != NULL) {
            found_indices[found_count++] = i;
        }
    }

    if (found_count == 0) {
        printf("\n未找到包含\"%s\"的成语\n", keyword);
    }
    else {
        printf("\n找到 %d 个包含\"%s\"的成语:\n", found_count, keyword);
        for (int i = 0; i < found_count; i++) {
            int idx = found_indices[i];
            printf("\n%d. %s\n", i + 1, idioms[idx].name);
            printf("   拼音: %s\n", idioms[idx].pinyin);

            // 添加到浏览历史
            add_to_browse_history(idx);
        }

        // 提供查看详情选项
        printf("\n输入编号查看详情(0返回): ");
        int detail_choice;
        if (scanf("%d", &detail_choice) == 1 && detail_choice > 0 && detail_choice <= found_count) {
            getchar(); // 消耗换行符
            int selected_idx = found_indices[detail_choice - 1];

            clear_screen();
            printf("\n===== 成语详情 =====\n");
            printf("成语: %s\n", idioms[selected_idx].name);
            printf("拼音: %s\n", idioms[selected_idx].pinyin);
            printf("出处: %s\n", idioms[selected_idx].source);
            printf("释义: %s\n", idioms[selected_idx].meaning);
            printf("分类: %s\n",
                idioms[selected_idx].category == 1 ? "寓言" :
                idioms[selected_idx].category == 2 ? "诗经" :
                idioms[selected_idx].category == 3 ? "古代文章" : "其他");
            printf("难度: %s\n",
                idioms[selected_idx].difficulty == 1 ? "简单" :
                idioms[selected_idx].difficulty == 2 ? "中等" : "困难");
            printf("包含数字: %s\n", idioms[selected_idx].contains_number ? "是" : "否");
            printf("包含动物: %s\n", idioms[selected_idx].contains_animal ? "是" : "否");

            // 提供收藏选项
            printf("\n是否收藏此成语? (1-是 0-否): ");
            int favorite_choice;
            scanf("%d", &favorite_choice);
            getchar();
            if (favorite_choice == 1) {
                add_to_favorite(selected_idx);
            }
        }
    }

    printf("\n按任意键继续...");
    getchar();
}

// 统计学习数量和各分类比例
void analyze_learning() {
    clear_screen();
    printf("\n===== 学习统计 =====\n");

    // 总学习数量
    int total = users[current_user].learned_count;
    if (total == 0) {
        printf("您尚未学习任何成语\n");
        printf("\n按任意键继续...");
        getchar();
        return;
    }
    printf("1. 总学习数量：%d 个\n\n", total);

    // 分类统计（1 - 古代文章，2 - 其他）
    int cate_count[3] = { 0 }; // 索引 0 unused
    const char* cate_names[3] = { ""," 古代文章 "," 其他 " };

    // 统计各分类数量
    for (int i = 0; i < total; i++) {
        int idiom_id = users[current_user].learned_idioms[i];
        int cate = idioms[idiom_id].category;
        if (cate == 3) {
            cate_count[1]++;
        }
        else if (cate == 4) {
            cate_count[2]++;
        }
    }

    // 计算并显示比例
    printf("2. 分类学习比例：\n");
    for (int c = 1; c <= 2; c++) {
        float ratio = (total > 0) ? (float)cate_count[c] / total * 100 : 0;
        printf("- % s：% d 个（%.1f%%）\n",
            cate_names[c],
            cate_count[c],
            ratio);
    }


    // 难度统计（1-简单，2-中等，3-困难）
    int diff_count[4] = { 0 }; // 索引0 unused
    const char* diff_names[4] = { "", "简单", "中等", "困难" };

    for (int i = 0; i < total; i++) {
        int idiom_id = users[current_user].learned_idioms[i];
        int diff = idioms[idiom_id].difficulty;
        if (diff >= 1 && diff <= 3) {
            diff_count[diff]++;
        }
    }

    printf("\n3. 难度分布：\n");
    for (int d = 1; d <= 3; d++) {
        float ratio = (total > 0) ? (float)diff_count[d] / total * 100 : 0;
        printf("   - %s：%d个（%.1f%%）\n",
            diff_names[d],
            diff_count[d],
            ratio);
    }

    printf("\n按任意键继续...");
    getchar();
}