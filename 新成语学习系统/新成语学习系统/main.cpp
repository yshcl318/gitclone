#define _CRT_SECURE_NO_WARNINGS // 禁用安全警告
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

// 开幕显示函数
void show_opening() {
    clear_screen();

    // 显示 ILS 开幕艺术字
    printf("\t          _____                    _____            _____          \n");
    printf("\t         /\\    \\                  /\\    \\          /\\    \\         \n");
    printf("\t        /::\\    \\                /::\\____\\        /::\\    \\        \n");
    printf("\t        \\:::\\    \\              /:::/    /       /::::\\    \\       \n");
    printf("\t         \\:::\\    \\            /:::/    /       /::::::\\    \\      \n");
    printf("\t          \\:::\\    \\          /:::/    /       /:::/\\:::\\    \\     \n");
    printf("\t           \\:::\\    \\        /:::/    /       /:::/__\\:::\\    \\    \n");
    printf("\t           /::::\\    \\      /:::/    /        \\:::\\   \\:::\\    \\   \n");
    printf("\t  ____    /::::::\\    \\    /:::/    /       ___\\:::\\   \\:::\\    \\  \n");
    printf("\t /\\   \\  /:::/\\:::\\    \\  /:::/    /       /\\   \\:::\\   \\:::\\    \\ \n");
    printf("\t/::\\   \\/:::/  \\:::\\____\\/:::/____/       /::\\   \\:::\\   \\:::\\____\\\n");
    printf("\t\\:::\\  /:::/    \\::/    /\\:::\\    \\       \\:::\\   \\:::\\   \\::/    /\n");
    printf("\t \\:::\\/:::/    / \\/____/  \\:::\\    \\       \\:::\\   \\:::\\   \\/____/ \n");
    printf("\t  \\::::::/    /            \\:::\\    \\       \\:::\\   \\:::\\    \\     \n");
    printf("\t   \\::::/____/              \\:::\\    \\       \\:::\\   \\:::\\____\\    \n");
    printf("\t    \\:::\\    \\               \\:::\\    \\       \\:::\\  /:::/    /    \n");
    printf("\t     \\:::\\    \\               \\:::\\    \\       \\:::\\/:::/    /     \n");
    printf("\t      \\:::\\    \\               \\:::\\    \\       \\::::::/    /      \n");
    printf("\t       \\:::\\____\\               \\:::\\____\\       \\::::/    /       \n");
    printf("\t        \\::/    /                \\::/    /        \\::/    /        \n");
    printf("\t         \\/____/                  \\/____/          \\/____/         \n");

    // 显示系统全称
    printf("\t\t=====================================================\n");
    printf("\t\t           成语学习系统 (Idiom Learning System)         \n");
    printf("\t\t=====================================================\n");
    // 显示欢迎信息
    printf("\n\t\t\t欢迎使用成语学习系统，开启您的成语学习之旅！\n");
    printf("\t\t\t系统正在加载中，请稍候...\n");

    // 模拟加载进度条
    printf("\t\t\t[");
    for (int i = 0; i < 40; i++) {
        printf("#");
        fflush(stdout); // 立即刷新输出
        Sleep(30); // 50毫秒延迟
    }
    printf("]\n");

    // 显示版权信息
    time_t now = time(NULL);
    struct tm* t = localtime(&now);
    printf("\t\t\t *WildFire %d-%d 成语学习系统 v1.0\n", t->tm_year + 1900, t->tm_year + 1900 + 1);

    Sleep(2500);
}

// 主函数
int main() {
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

// 从all.txt文件中查找成语信息
void find_idiom_info(const char* name, Idiom* idiom) {
    FILE* file = fopen(ALL_IDIOMS_FILE, "r");
    if (!file) {
        printf("警告：无法打开文件 %s\n", ALL_IDIOMS_FILE);
        return;
    }

    char line[MAX_LINE_LENGTH];
    int found = 0;
    while (fgets(line, MAX_LINE_LENGTH, file)) {
        line[strcspn(line, "\n\r")] = '\0';
        if (strcmp(line, name) == 0) {
            found = 1;
            strcpy(idiom->name, name);
            fgets(line, MAX_LINE_LENGTH, file);
            extract_field(line, idiom->pinyin);
            fgets(line, MAX_LINE_LENGTH, file);
            extract_field(line, idiom->source);
            fgets(line, MAX_LINE_LENGTH, file);
            extract_field(line, idiom->meaning);
            strcpy(idiom->story, idiom->meaning);
            break;
        }
    }

    fclose(file);
    if (!found) {
        memset(idiom, 0, sizeof(Idiom));
    }
}

//搜索功能
void search_idioms() {
    clear_screen();
    printf("\n===== 搜索成语 =====\n");

    const char* main_category_names[] = {
    "", // 0索引不用
    "动物",
    "数字",
    "寓言",
    "典故",
    "古文"
    };

    // 修改分类菜单
    printf("\n\t请选择搜索分类：");
    printf("\n\t[0] 所有分类");
    printf("\n\t[1] 动物");
    printf("\n\t[2] 数字");
    printf("\n\t[3] 寓言");
    printf("\n\t[4] 典故");
    printf("\n\t[5] 古文");
    printf("\n\t请输入分类编号 (0-5): ");

    int category_choice;
    if (scanf("%d", &category_choice) != 1) {
        category_choice = 0;
    }
    getchar(); // 消耗换行符

    if (category_choice < 0 || category_choice > 5) {
        printf("\n\t分类编号无效，默认选择所有分类\n");
        category_choice = 0;
    }

    printf("\n\t请输入成语名称或关键词(直接回车查看所有): ");

    char keyword[MAX_FIELD_LENGTH] = { 0 };
    if (fgets(keyword, MAX_FIELD_LENGTH, stdin) != NULL) {
        keyword[strcspn(keyword, "\n")] = 0; // 移除换行符
    }

    int found_count = 0;
    int found_indices[MAX_IDIOMS]; // 存储找到的成语索引
    bool already_found[MAX_IDIOMS] = { false }; // 避免重复结果

    // 处理直接回车的情况（列出所有成语）
    bool list_all = (strlen(keyword) == 0);

    if (category_choice == 0) {
        // 所有分类 - 使用 all.idx 索引文件
        const char* index_file = INDEX_FILES[0];  // all.idx
        printf("\n\t正在使用索引文件 %s 搜索所有成语...\n", index_file);

        FILE* file = fopen(index_file, "r");
        if (!file) {
            printf("\n\t警告：无法打开索引文件 %s，使用全量搜索\n", index_file);
            // 回退到全量搜索
            for (int i = 0; i < idiom_count; i++) {
                if (already_found[i]) continue;

                if (list_all ||
                    strstr(idioms[i].name, keyword) != NULL ||
                    strstr(idioms[i].pinyin, keyword) != NULL ||
                    strstr(idioms[i].meaning, keyword) != NULL) {

                    found_indices[found_count++] = i;
                    already_found[i] = true;
                }
            }
        }
        else {
            char idiom_name[MAX_FIELD_LENGTH];
            while (fgets(idiom_name, sizeof(idiom_name), file)) {
                // 移除换行符
                idiom_name[strcspn(idiom_name, "\r\n")] = '\0';

                // 在成语数组中查找这个成语
                for (int i = 0; i < idiom_count; i++) {
                    if (strcmp(idioms[i].name, idiom_name) == 0 && !already_found[i]) {
                        // 关键词过滤
                        if (list_all ||
                            strstr(idioms[i].name, keyword) != NULL ||
                            strstr(idioms[i].pinyin, keyword) != NULL ||
                            strstr(idioms[i].meaning, keyword) != NULL) {

                            found_indices[found_count++] = i;
                            already_found[i] = true;
                        }
                        break; // 找到后跳出循环
                    }
                }
            }
            fclose(file);
        }
    }
    else {
        // 使用索引文件搜索
        const char* index_file = INDEX_FILES[category_choice - 1];
        printf("\n\t正在使用索引文件 %s 搜索...\n", index_file);

        FILE* file = fopen(index_file, "r");
        if (!file) {
            printf("\n\t警告：无法打开索引文件 %s，使用全量搜索\n", index_file);
            // 回退到全量搜索
            for (int i = 0; i < idiom_count; i++) {
                // 分类过滤
                if (category_choice == 1) { // 动物分类
                    if (!idioms[i].contains_animal) continue;
                }
                else if (category_choice == 2) { // 数字分类
                    if (!idioms[i].contains_number) continue;
                }
                else { // 其他分类
                    if (idioms[i].category != category_choice) continue;
                }

                if (already_found[i]) continue;

                if (list_all ||
                    strstr(idioms[i].name, keyword) != NULL ||
                    strstr(idioms[i].pinyin, keyword) != NULL ||
                    strstr(idioms[i].meaning, keyword) != NULL) {

                    found_indices[found_count++] = i;
                    already_found[i] = true;
                }
            }
        }
        else {
            char idiom_name[MAX_FIELD_LENGTH];
            while (fgets(idiom_name, sizeof(idiom_name), file)) {
                // 移除换行符
                idiom_name[strcspn(idiom_name, "\r\n")] = '\0';

                // 在成语数组中查找这个成语
                for (int i = 0; i < idiom_count; i++) {
                    if (strcmp(idioms[i].name, idiom_name) == 0 && !already_found[i]) {
                        // 关键词过滤
                        if (list_all ||
                            strstr(idioms[i].name, keyword) != NULL ||
                            strstr(idioms[i].pinyin, keyword) != NULL ||
                            strstr(idioms[i].meaning, keyword) != NULL) {

                            found_indices[found_count++] = i;
                            already_found[i] = true;
                        }
                        break; // 找到后跳出循环
                    }
                }
            }
            fclose(file);
        }
    }

    if (found_count == 0) {
        printf("\n\t未找到包含 \"%s\" 的成语\n", keyword);
        Sleep(1500);
        return;
    }

    // 当列出所有时显示统计信息
    if (list_all) {
        if (category_choice == 0) {
            printf("\n\t在 所有分类 中找到 %d 个成语:\n", found_count);
        }
        else {
            printf("\n\t在 %s 分类中找到 %d 个成语:\n", main_category_names[category_choice], found_count);
        }
    }
    else {
        printf("\n\t找到 %d 个相关成语:\n", found_count);
    }

    for (int i = 0; i < found_count; i++) {
        int idx = found_indices[i];
        printf("\n\t%d. %s\n", i + 1, idioms[idx].name);
        printf("\t   拼音: %s\n", idioms[idx].pinyin);
        printf("\t   分类: %s\n", get_category_name(&idioms[idx]));
        printf("\t   出处: %.*s...\n", 30, idioms[idx].source);
        // 当列出所有时显示出处
        if (list_all) {
            printf("\t   出处: %.*s...\n", 30, idioms[idx].source);
        }
    }

    printf("\n\t输入编号查看详情 (0-返回): ");
    int detail_choice;
    if (scanf("%d", &detail_choice) == 1 && detail_choice > 0 && detail_choice <= found_count) {
        getchar(); // 消耗换行符
        int selected_idx = found_indices[detail_choice - 1];

        add_to_browse_history(selected_idx);//添加历史记录
        show_idiom_details(selected_idx);//展示界面

        // 提供收藏选项
        printf("\n\t是否收藏此成语? (1-是 / 0-否): ");
        int favorite_choice;
        scanf("%d", &favorite_choice);
        getchar();
        if (favorite_choice == 1) {
            add_to_favorite(selected_idx);
        }
    }
    else {
        getchar(); // 消耗换行符
    }
}

// 设置分类关键词
void set_category(Idiom* idiom) {
    idiom->category = 5; // 默认古文
    idiom->contains_number = 0;
    idiom->contains_animal = 0;
    // 1. 检查是否包含动物
    const char* animals[] = { "龙", "虎", "马", "牛", "羊", "鸡", "狗", "猪", "兔", "蛇",
                           "狼", "狐", "鸟", "鱼", "豹", "鹤", "鹿", "象", "熊", "猿" };
    for (int i = 0; i < sizeof(animals) / sizeof(animals[0]); i++) {
        if (strstr(idiom->name, animals[i]) != NULL) {
            idiom->contains_animal = 1;
        }
    }

    // 2. 检查是否包含数字
    const char* numbers[] = { "一", "二", "三", "四", "五", "六", "七", "八", "九", "十",
                           "百", "千", "万", "亿", "两", "半", "数", "双" };
    for (int i = 0; i < sizeof(numbers) / sizeof(numbers[0]); i++) {
        if (strstr(idiom->name, numbers[i]) != NULL) {
            idiom->contains_number = 1;
        }
    }


    // 检查古文
    const char* classic_keywords[] = { "论语", "孟子", "大学", "中庸", "诗经", "尚书",
                                "礼记", "易经", "春秋", "楚辞", "古文" };
    for (int i = 0; i < sizeof(classic_keywords) / sizeof(classic_keywords[0]); i++) {
        if (strstr(idiom->source, classic_keywords[i]) != NULL ||
            strstr(idiom->meaning, classic_keywords[i]) != NULL) {
            idiom->category = 5; // 古文
            return;
        }
    }


    // 检查典故
    const char* allusion_keywords[] = { "史记", "汉书", "后汉书", "三国志", "晋书", "资治通鉴",
                                     "典故" };
    for (int i = 0; i < sizeof(allusion_keywords) / sizeof(allusion_keywords[0]); i++) {
        if (strstr(idiom->source, allusion_keywords[i]) != NULL) {
            idiom->category = 4; // 典故
            return;
        }
    }

    // 检查寓言
    const char* fable_keywords[] = { "寓言", "韩非子", "庄子", "列子", "战国策", "喻", "比方" };
    for (int i = 0; i < sizeof(fable_keywords) / sizeof(fable_keywords[0]); i++) {
        if (strstr(idiom->source, fable_keywords[i]) != NULL ||
            strstr(idiom->meaning, fable_keywords[i]) != NULL) {
            idiom->category = 3; // 寓言
            return;
        }
    }


    // 5. 检查动物（主分类）
    if (idiom->contains_animal) {
        idiom->category = 1; // 动物
        return;
    }

    // 6. 检查数字（主分类）
    if (idiom->contains_number) {
        idiom->category = 2; // 数字
        return;
    }

    // 7. 默认为古文
    idiom->category = 5; // 古文
}
// 分类名称函数
const char* get_category_name(Idiom* idiom) {
    static char buffer[100]; // 静态缓冲区存储组合分类名

    // 主分类名称
    const char* main_category = "";
    switch (idiom->category) {
    case 1: main_category = "动物"; break;
    case 2: main_category = "数字"; break;
    case 3: main_category = "寓言"; break;
    case 4: main_category = "典故"; break;
    case 5: main_category = "古文"; break;
    default: main_category = "未知";
    }

    // 构建组合分类名
    strcpy(buffer, main_category);

    // 添加数字标记
    if (idiom->contains_number && idiom->category != 2) {
        strcat(buffer, "+数字");
    }

    // 添加动物标记
    if (idiom->contains_animal && idiom->category != 1) {
        strcat(buffer, "+动物");
    }

    return buffer;
}

// 索引
void classify_idioms() {
    FILE* index_files[6];  // 6个分类（包括all）

    // 打开所有索引文件
    for (int i = 0; i < 6; i++) {
        index_files[i] = fopen(INDEX_FILES[i], "w");
        if (!index_files[i]) {
            printf("警告：无法打开索引文件 %s\n", INDEX_FILES[i]);
        }
    }

    // 首先创建 all.idx 文件（包含所有成语）
    for (int i = 0; i < idiom_count; i++) {
        if (index_files[0]) {  // all.idx
            fprintf(index_files[0], "%s\n", idioms[i].name);
        }
    }

    // 然后创建其他分类索引
    for (int i = 0; i < idiom_count; i++) {
        // 主分类索引（索引从1开始）
        int main_category = idioms[i].category - 1;
        if (main_category >= 0 && main_category < 5 && index_files[main_category + 1]) {
            fprintf(index_files[main_category + 1], "%s\n", idioms[i].name);
        }

        // 额外索引（动物和数字可以与其他分类共存）
        if (idioms[i].contains_animal) {
            if (index_files[1]) {  // animal.idx
                fprintf(index_files[1], "%s\n", idioms[i].name);
            }
        }

        if (idioms[i].contains_number) {
            if (index_files[2]) {  // number.idx
                fprintf(index_files[2], "%s\n", idioms[i].name);
            }
        }
    }

    // 关闭所有文件
    for (int i = 0; i < 6; i++) {
        if (index_files[i]) {
            fclose(index_files[i]);
        }
    }
}// 自动分类并且加载所有成语
void load_idioms() {
    idiom_count = 0;
    const char* filename = "all.txt";

    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("警告：无法打开文件 %s\n", filename);
        return;
    }

    char line[MAX_LINE_LENGTH];
    Idiom current_idiom = { 0 };
    int state = 0; // 0:等待名称, 1:等待拼音, 2:等待出处, 3:等待释义
    int line_count = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)) {
        line_count++;
        // 移除换行符
        line[strcspn(line, "\n\r")] = '\0';

        if (strlen(line) == 0) {
            // 空行跳过
            continue;
        }

        // 状态机处理
        switch (state) {
        case 0: // 等待名称
            strncpy(current_idiom.name, line, MAX_FIELD_LENGTH - 1);
            current_idiom.name[MAX_FIELD_LENGTH - 1] = '\0';
            state = 1;
            break;

        case 1: // 等待拼音
            if (strstr(line, "拼音：") != NULL) {
                extract_field(line, current_idiom.pinyin);
                state = 2;
            }
            else {
                // 如果不是拼音行，可能是错误的数据格式
                // 重置状态机，重新开始
                memset(&current_idiom, 0, sizeof(Idiom));
                strncpy(current_idiom.name, line, MAX_FIELD_LENGTH - 1);
                current_idiom.name[MAX_FIELD_LENGTH - 1] = '\0';
                state = 1;
            }
            break;

        case 2: // 等待出处
            if (strstr(line, "出处：") != NULL) {
                extract_field(line, current_idiom.source);
                state = 3;
            }
            else {
                // 处理多行出处
                if (strlen(current_idiom.source) + strlen(line) + 2 < MAX_LINE_LENGTH) {
                    strcat(current_idiom.source, "\n");
                    strcat(current_idiom.source, line);
                }
            }
            break;

        case 3: // 等待释义
            if (strstr(line, "释义：") != NULL) {
                extract_field(line, current_idiom.meaning);
                strcpy(current_idiom.story, current_idiom.meaning);

                // 成语完整，保存并重置
                set_category(&current_idiom); // 设置分类
                strcpy(current_idiom.source_file, filename);

                if (idiom_count < MAX_IDIOMS) {
                    idioms[idiom_count++] = current_idiom;
                }
                else {
                    printf("成语数量达到上限，无法加载更多\n");
                }

                memset(&current_idiom, 0, sizeof(Idiom));
                state = 0;
            }
            else {
                // 处理多行释义
                if (strlen(current_idiom.meaning) + strlen(line) + 2 < MAX_LINE_LENGTH) {
                    strcat(current_idiom.meaning, "\n");
                    strcat(current_idiom.meaning, line);
                    strcpy(current_idiom.story, current_idiom.meaning);
                }
            }
            break;
        }
    }

    // 处理文件结束时的最后一个成语
    if (state == 3 && strlen(current_idiom.meaning) > 0) {
        set_category(&current_idiom); // 设置分类
        strcpy(current_idiom.source_file, filename);

        if (idiom_count < MAX_IDIOMS) {
            idioms[idiom_count++] = current_idiom;
        }
    }

    fclose(file);
    classify_idioms(); // 生成分类索引
    printf("成功加载 %d 条成语信息\n", idiom_count);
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


// 学习成语函数
void learn_idiom(int category) {
    srand(time(NULL));
    int available_ids[MAX_IDIOMS], available_count = 0;

    // 全部成语
    for (int i = 0; i < idiom_count; i++) {
        if (category == -1) { // 所有分类
            available_ids[available_count++] = i;
        }
    }

    if (available_count == 0) {
        printf("\n\t该分类下暂无成语数据\n");
        Sleep(1500);
        return;
    }

    int random_idx = available_ids[rand() % available_count];
    Idiom* idiom = &idioms[random_idx];

    while (1) {
        clear_screen();
        printf("\n\t===== 学习成语 - %s =====\n", idiom->name);
        printf("\n\t成语: %s\n", idiom->name);
        printf("\n\t拼音: %s\n", idiom->pinyin);
        printf("\n\t出处: %s\n", idiom->source);
        printf("\n\t释义: %s\n", idiom->meaning);

        // 添加到浏览历史
        add_to_browse_history(random_idx);

        // 标记为已学习
        bool is_learned = false;
        for (int i = 0; i < users[current_user].learned_count; i++) {
            if (users[current_user].learned_idioms[i] == random_idx) {
                is_learned = true;
                break;
            }
        }

        if (!is_learned && users[current_user].learned_count < MAX_IDIOMS) {
            users[current_user].learned_idioms[users[current_user].learned_count++] = random_idx;
            save_users();
            printf("\n\t已添加到学习记录\n");
        }
        else {
            printf("\n\t该成语已在学习记录中\n");
        }

        // 提供收藏选项
        printf("\n\t是否收藏此成语? (1-是 / 0-否): ");
        int favorite_choice;
        scanf("%d", &favorite_choice);
        getchar();
        if (favorite_choice == 1) {
            add_to_favorite(random_idx);
        }

        // ========== 新增部分：添加"下一个"功能 ==========
        printf("\n\t=========================");
        printf("\n\t[1] 学习下一个成语");
        printf("\n\t[0] 返回主菜单");
        printf("\n\t请选择: ");

        int next_choice;
        if (scanf("%d", &next_choice) != 1) {
            next_choice = 0;
        }
        getchar();

        if (next_choice != 1) {
            break;
        }

        // 生成新的随机成语
        if (available_count > 1) {
            // 避免重复：从可用列表中移除当前成语
            for (int i = 0; i < available_count; i++) {
                if (available_ids[i] == random_idx) {
                    // 将最后一个元素移到当前位置
                    available_ids[i] = available_ids[available_count - 1];
                    available_count--;
                    break;
                }
            }

            if (available_count > 0) {
                random_idx = available_ids[rand() % available_count];
                idiom = &idioms[random_idx];
                continue;
            }
        }

        printf("\n\t该分类下没有更多成语了\n");
        printf("\n\t按任意键返回...");
        getchar();
        break;
    }
}
// 分类学习成语函数（适配索引系统）
void learn_idiom_by_category() {
    if (idiom_count == 0) {
        printf("\n\t暂无成语数据，请先确保 all.txt 文件已正确加载\n");
        Sleep(1500);
        return;
    }

    clear_screen();
    printf("\n\t===== 选择学习分类 =====\n");
    printf("\n\t[1] 动物");
    printf("\n\t[2] 数字");
    printf("\n\t[3] 寓言");
    printf("\n\t[4] 典故");
    printf("\n\t[5] 古文");
    printf("\n\t[0] 返回主菜单");
    printf("\n\t请选择分类 (0-5): ");

    int category_choice;
    if (scanf("%d", &category_choice) != 1) {
        while (getchar() != '\n');
        printf("\n\t输入无效，返回主菜单\n");
        Sleep(1000);
        return;
    }
    getchar(); // 消耗换行符

    if (category_choice == 0) {
        return;
    }

    // 验证分类选择是否有效
    if (category_choice < 1 || category_choice > 5) {
        printf("\n\t分类编号无效，请重新选择\n");
        Sleep(1000);
        return;
    }

    // 使用索引文件获取该分类的成语
    const char* index_file = INDEX_FILES[category_choice - 1];
    int available_ids[MAX_IDIOMS];
    int available_count = 0;

    FILE* file = fopen(index_file, "r");
    if (!file) {
        printf("\n\t警告：无法打开索引文件 %s，使用全量搜索\n", index_file);
        // 回退到全量搜索
        for (int i = 0; i < idiom_count; i++) {
            // 分类过滤
            if (category_choice == 1) { // 动物分类
                if (!idioms[i].contains_animal) continue;
            }
            else if (category_choice == 2) { // 数字分类
                if (!idioms[i].contains_number) continue;
            }
            else { // 其他分类
                if (idioms[i].category != category_choice) continue;
            }
            available_ids[available_count++] = i;
        }
    }
    else {
        char idiom_name[MAX_FIELD_LENGTH];
        while (fgets(idiom_name, sizeof(idiom_name), file)) {
            // 移除换行符
            idiom_name[strcspn(idiom_name, "\r\n")] = '\0';

            // 在成语数组中查找这个成语
            for (int i = 0; i < idiom_count; i++) {
                if (strcmp(idioms[i].name, idiom_name) == 0) {
                    available_ids[available_count++] = i;
                    break;
                }
            }
        }
        fclose(file);
    }

    if (available_count == 0) {
        printf("\n\t该分类下暂无成语数据\n");
        Sleep(1500);
        return;
    }

    // 开始学习循环
    int random_idx = available_ids[rand() % available_count];
    Idiom* idiom = &idioms[random_idx];

    while (1) {
        clear_screen();
        printf("\n\t===== 学习成语 - %s =====\n", idiom->name);
        printf("\n\t成语: %s\n", idiom->name);
        printf("\n\t拼音: %s\n", idiom->pinyin);
        printf("\n\t出处: %s\n", idiom->source);
        printf("\n\t释义: %s\n", idiom->meaning);

        // 添加到浏览历史
        add_to_browse_history(random_idx);

        // 标记为已学习
        bool is_learned = false;
        for (int i = 0; i < users[current_user].learned_count; i++) {
            if (users[current_user].learned_idioms[i] == random_idx) {
                is_learned = true;
                break;
            }
        }

        if (!is_learned && users[current_user].learned_count < MAX_IDIOMS) {
            users[current_user].learned_idioms[users[current_user].learned_count++] = random_idx;
            save_users();
            printf("\n\t已添加到学习记录\n");
        }
        else {
            printf("\n\t该成语已在学习记录中\n");
        }

        // 提供收藏选项
        printf("\n\t是否收藏此成语? (1-是 / 0-否): ");
        int favorite_choice;
        scanf("%d", &favorite_choice);
        getchar();
        if (favorite_choice == 1) {
            add_to_favorite(random_idx);
        }

        // 提供"下一个"功能
        printf("\n\t=========================");
        printf("\n\t[1] 学习下一个成语");
        printf("\n\t[0] 返回主菜单");
        printf("\n\t请选择: ");

        int next_choice;
        if (scanf("%d", &next_choice) != 1) {
            next_choice = 0;
        }
        getchar();

        if (next_choice != 1) {
            break;
        }

        // 生成新的随机成语（避免重复）
        if (available_count > 1) {
            // 从可用列表中移除当前成语
            for (int i = 0; i < available_count; i++) {
                if (available_ids[i] == random_idx) {
                    // 将最后一个元素移到当前位置
                    available_ids[i] = available_ids[available_count - 1];
                    available_count--;
                    break;
                }
            }

            if (available_count > 0) {
                random_idx = available_ids[rand() % available_count];
                idiom = &idioms[random_idx];
                continue;
            }
        }

        printf("\n\t该分类下没有更多成语了\n");
        printf("\n\t按任意键返回...");
        getchar();
        break;
    }
}
// 显示成语详情
void show_idiom_details(int idx) {
    clear_screen();
    printf("\n\t===== 成语详情 =====\n");
    printf("\n\t成语: %s\n", idioms[idx].name);
    printf("\n\t拼音: %s\n", idioms[idx].pinyin);
    printf("\n\t出处: %s\n", idioms[idx].source);
    printf("\n\t释义: %s\n", idioms[idx].meaning);
    printf("\n\t分类: %s\n", get_category_name(&idioms[idx])); // 修改为传入整个结构体

    printf("\n\t按任意键继续...");
    getchar();
}

// 添加成语到收藏
// 添加成语到浏览历史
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

// 查看学习记录（带详情）
void view_learning_records() {
    clear_screen();
    printf("\n\t===== 学习记录 =====\n");

    if (users[current_user].learned_count == 0) {
        printf("\n\t暂无学习记录\n");
        Sleep(1500);
        return;
    }

    // 修改为与主分类一致的分类选项
    printf("\n\t按分类筛选：");
    printf("\n\t[0] 全部");
    printf("\n\t[1] 动物");
    printf("\n\t[2] 数字");
    printf("\n\t[3] 寓言");
    printf("\n\t[4] 典故");
    printf("\n\t[5] 古文");
    printf("\n\t请选择分类 (0-5): ");

    int filter_choice;
    if (scanf("%d", &filter_choice) != 1) {
        filter_choice = 0;
    }
    getchar();

    if (filter_choice < 0 || filter_choice > 5) {
        filter_choice = 0;
    }

    // 显示筛选后的学习记录
    int displayed = 0;
    int record_indices[MAX_IDIOMS]; // 存储筛选后的记录索引

    for (int i = 0; i < users[current_user].learned_count; i++) {
        int idx = users[current_user].learned_idioms[i];

        // 分类过滤
        if (filter_choice == 0) {
            // 全部显示
        }
        else if (filter_choice == 1) { // 动物
            if (!idioms[idx].contains_animal) continue;
        }
        else if (filter_choice == 2) { // 数字
            if (!idioms[idx].contains_number) continue;
        }
        else { // 其他分类
            if (idioms[idx].category != filter_choice) continue;
        }

        record_indices[displayed] = i; // 存储原始索引
        printf("\n\t%d. %s [%s]",
            displayed + 1, // 使用连续序号
            idioms[idx].name,
            get_category_name(&idioms[idx])); // 修改为传入整个结构体
        displayed++;
    }

    if (displayed == 0) {
        printf("\n\t该分类下没有学习记录\n");
        printf("\n\t按任意键返回...");
        getchar();
        return;
    }

    printf("\n\n\t输入编号查看详情 (0-返回): ");
    int detail_choice;
    if (scanf("%d", &detail_choice) == 1 && detail_choice > 0 && detail_choice <= displayed) {
        getchar(); // 消耗换行符

        // 获取实际成语索引
        int user_record_index = record_indices[detail_choice - 1]; // 用户选择的记录索引
        int idiom_idx = users[current_user].learned_idioms[user_record_index]; // 成语索引

        // 显示详情
        show_idiom_details(idiom_idx);

        // 提供收藏选项
        printf("\n\t是否收藏此成语? (1-是 / 0-否): ");
        int favorite_choice;
        scanf("%d", &favorite_choice);
        getchar();
        if (favorite_choice == 1) {
            add_to_favorite(idiom_idx);
        }

        // 提供删除选项
        printf("\n\t是否从学习记录中删除? (1-是 / 0-否): ");
        int delete_choice;
        scanf("%d", &delete_choice);
        getchar();
        if (delete_choice == 1) {
            // 删除学习记录
            for (int j = user_record_index; j < users[current_user].learned_count - 1; j++) {
                users[current_user].learned_idioms[j] = users[current_user].learned_idioms[j + 1];
            }
            users[current_user].learned_count--;
            save_users();
            printf("\n\t已删除学习记录\n");
            Sleep(1000);

            // 刷新列表
            view_learning_records();
        }
    }
    else {
        getchar(); // 消耗换行符
    }
}
// 查看收藏
void view_favorites() {
    clear_screen();
    printf("\n\t===== 收藏的成语 =====\n");

    if (users[current_user].favorite_count == 0) {
        printf("\n\t暂无收藏\n");
        Sleep(1500);
        return;
    }

    // 显示收藏列表（按时间正序 - 最新在底部）
    for (int i = 0; i < users[current_user].favorite_count; i++) {
        int idx = users[current_user].favorite_idioms[i];
        printf("\n\t%d. %s [%s]",
            i + 1,
            idioms[idx].name,
            get_category_name(&idioms[idx]));  // 修改为传入整个结构体
    }

    printf("\n\n\t输入编号查看详情 (0-返回): ");
    int detail_choice;
    if (scanf("%d", &detail_choice) == 1 && detail_choice > 0 &&
        detail_choice <= users[current_user].favorite_count) {
        getchar(); // 消耗换行符
        int actual_index = detail_choice - 1; // 直接使用正序索引
        int selected_idx = users[current_user].favorite_idioms[actual_index];
        show_idiom_details(selected_idx);

        // 提供删除收藏选项
        printf("\n\t是否删除此收藏? (1-是 / 0-否): ");
        int delete_choice;
        scanf("%d", &delete_choice);
        getchar();
        if (delete_choice == 1) {
            // 删除收藏
            for (int j = actual_index; j < users[current_user].favorite_count - 1; j++) {
                users[current_user].favorite_idioms[j] = users[current_user].favorite_idioms[j + 1];
            }
            users[current_user].favorite_count--;
            save_userdata();
            printf("\n\t已删除收藏\n");
            Sleep(1000);
            // 返回列表
            view_favorites();
        }
    }
    else {
        getchar(); // 消耗换行符
    }
}
// 查看历史记录
void view_browse_history() {
    clear_screen();
    printf("\n\t===== 浏览历史 =====\n");

    if (users[current_user].browse_history_count == 0) {
        printf("\n\t暂无浏览历史\n");
        Sleep(1500);
        return;
    }

    // 显示浏览历史（按时间倒序）
    for (int i = users[current_user].browse_history_count - 1; i >= 0; i--) {
        int idx = users[current_user].browse_history[i];
        printf("\n\t%d. %s [%s]",
            users[current_user].browse_history_count - i, // 倒序编号（1表示最新）
            idioms[idx].name,
            get_category_name(&idioms[idx])); // 修改为传入整个结构体
    }

    printf("\n\n\t输入编号查看详情 (0-返回): ");
    int detail_choice;
    if (scanf("%d", &detail_choice) == 1 && detail_choice > 0 &&
        detail_choice <= users[current_user].browse_history_count) {
        getchar(); // 消耗换行符
        int actual_index = users[current_user].browse_history_count - detail_choice;
        int selected_idx = users[current_user].browse_history[actual_index];
        show_idiom_details(selected_idx);

        // 提供收藏选项
        printf("\n\t是否收藏此成语? (1-是 / 0-否): ");
        int favorite_choice;
        scanf("%d", &favorite_choice);
        getchar();
        if (favorite_choice == 1) {
            add_to_favorite(selected_idx);
        }

        // 提供删除历史选项
        printf("\n\t是否删除此历史记录? (1-是 / 0-否): ");
        int delete_choice;
        scanf("%d", &delete_choice);
        getchar();
        if (delete_choice == 1) {
            // 删除历史记录
            for (int j = actual_index; j < users[current_user].browse_history_count - 1; j++) {
                users[current_user].browse_history[j] = users[current_user].browse_history[j + 1];
            }
            users[current_user].browse_history_count--;
            save_userdata();
            printf("\n\t已删除历史记录\n");
            Sleep(1000);
            return; // 返回列表
        }
    }
    else {
        getchar(); // 消耗换行符
    }
}
// 学习统计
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

    // 分类统计
    int category_count[6] = { 0 }; // 0-5 索引对应分类
    const char* category_names[6] = {
        "", "动物", "数字", "寓言", "典故", "古文"
    };

    // 统计各分类数量
    for (int i = 0; i < total; i++) {
        int idiom_id = users[current_user].learned_idioms[i];
        int category = idioms[idiom_id].category;
        if (category >= 1 && category <= 5) {
            category_count[category]++;
        }
    }

    // 计算并显示比例
    printf("2. 分类学习比例：\n");
    for (int c = 1; c <= 5; c++) {
        float ratio = (float)category_count[c] / total * 100;
        printf("- %s：%d 个（%.1f%%）\n",
            category_names[c],
            category_count[c],
            ratio);
    }

    // 难度统计
    int difficulty_count[4] = { 0 }; // 0-3 索引对应难度
    const char* difficulty_names[4] = { "", "简单", "中等", "困难" };

    // 根据成语名称长度确定难度
    for (int i = 0; i < total; i++) {
        int idiom_id = users[current_user].learned_idioms[i];
        int word_count = strlen(idioms[idiom_id].name) / 2; // 汉字数量
        int difficulty = 1; // 默认简单

        if (word_count >= 6) difficulty = 3; // 6字以上为困难
        else if (word_count >= 5) difficulty = 2; // 5字为中等

        if (difficulty >= 1 && difficulty <= 3) {
            difficulty_count[difficulty]++;
        }
    }

    printf("\n3. 难度分布：\n");
    for (int d = 1; d <= 3; d++) {
        float ratio = (float)difficulty_count[d] / total * 100;
        printf("- %s：%d 个（%.1f%%）\n",
            difficulty_names[d],
            difficulty_count[d],
            ratio);
    }

    printf("\n按任意键继续...");
    getchar();
}


// 加载用户数据
// 保存用户数据
// 加载用户个人数据（收藏和浏览历史）
// 保存用户个人数据（收藏和浏览历史）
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
void save_users() {
    FILE* file = fopen(USER_FILE, "wb");
    if (file) {
        fwrite(&user_count, sizeof(int), 1, file);
        fwrite(users, sizeof(User), user_count, file);
        fclose(file);
        //printf("用户数据已保存到 %s\n", USER_FILE);
    }
    else {
        printf("无法保存用户数据！\n");
    }
}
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
void save_userdata() {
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
        //printf("用户个人数据已保存到 %s\n", USERDATA_FILE);
    }
    else {
        printf("无法保存用户个人数据！\n");
    }
}


// 登录函数
// 注册函数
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

            // 添加开幕显示
            show_opening();

            return 1;
        }
    }

    printf("\n\t用户名或密码错误！\n");
    Sleep(1000);
    return 0;
}
void register_user() {
    char username[MAX_FIELD_LENGTH] = { 0 };
    char password[MAX_FIELD_LENGTH] = { 0 };
    char confirm_password[MAX_FIELD_LENGTH] = { 0 };

    clear_screen();
    printf("\n\n\t\t\t===== 用户注册 ====\n");

    // 循环直到输入唯一且非空用户名
    while (1) {
        printf("\n\n\t用户名: ");
        if (fgets(username, MAX_FIELD_LENGTH, stdin) != NULL) {
            username[strcspn(username, "\n")] = 0; // 移除换行符

            // 检查用户名是否为空
            if (strlen(username) == 0) {
                printf("用户名不能为空，请重新输入！\n");//新增用户名为空检测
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
        else {
            printf("输入错误，请重试\n");
            continue;
        }
    }

    // 循环直到密码一致且非空
    while (1) {
        printf("\n\n\t密码: ");
        if (fgets(password, MAX_FIELD_LENGTH, stdin) != NULL) {
            password[strcspn(password, "\n")] = 0; // 移除换行符

            // 检查密码是否为空
            if (strlen(password) == 0) {
                printf("密码不能为空，请重新输入！\n");
                continue;
            }

            printf("\n\n\t确认密码: ");
            if (fgets(confirm_password, MAX_FIELD_LENGTH, stdin) != NULL) {
                confirm_password[strcspn(confirm_password, "\n")] = 0; // 移除换行符

                // 检查确认密码是否为空
                if (strlen(confirm_password) == 0) {
                    printf("确认密码不能为空，请重新输入！\n");
                    continue;
                }

                if (strcmp(password, confirm_password) == 0) {
                    break;
                }
                else {
                    printf("两次输入的密码不一致，请重新输入！\n");
                }
            }
            else {
                printf("输入错误，请重试\n");
                continue;
            }
        }
        else {
            printf("输入错误，请重试\n");
            continue;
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
// 注销账户
void logout_account() {
    clear_screen();
    printf("\n\t警告：注销将删除您的账户及所有学习数据，此操作不可恢复！\n");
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
        Sleep(2000);
    }
    else {
        printf("\n\t已取消注销\n");
        Sleep(1500);
    }
}

// 退出系统
void exit_system() {
    clear_screen();
    printf("\n\t感谢使用成语学习系统，再见！\n");
    Sleep(1500);
}

// 浏览菜单函数
void browse_menu() {
    int choice;
    load_idioms();

    while (1) {
        clear_screen();
        printf("\n\n\t\t\t欢迎 %s\n", users[current_user].username);
        printf("\n\n\t===========================================================");
        printf("\n\n\t\t1. 学习成语");
        printf("\n\n\t\t2. 按分类学习成语"); // 修改选项名称
        printf("\n\n\t\t3. 查看学习记录");
        printf("\n\n\t\t4. 查看收藏");
        printf("\n\n\t\t5. 查看浏览历史");
        printf("\n\n\t\t6. 查找成语");
        printf("\n\n\t\t7. 学习统计");
        printf("\n\n\t\t8. 注销");
        printf("\n\n\t\t0. 退出");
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
            // 随机学习所有分类
            learn_idiom(-1);
            break;

        case 2:  // 新增：按分类学习
            learn_idiom_by_category();
            break;

        case 3:
            view_learning_records();
            break;

        case 4:
            view_favorites(); // 查看收藏
            break;

        case 5:
            view_browse_history(); // 查看浏览历史
            break;
        case 6:
            search_idioms(); // 搜索成语
            break;
        case 7:
            analyze_learning();;
            break;
        case 8:
            logout_account(); // 注销账户
            if (current_user == -1) {
                return;
            }
            else {
                break;
            }

        case 0:
            exit_system(); // 退出系统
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