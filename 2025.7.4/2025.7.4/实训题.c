#define  _CRT_SECURE_NO_WARNINGS 1
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 数据规模定义
#define snum 1000   
#define cnum 10   
#define pnum 50    
#define mnum 20    
#define Mlen 50    

// 学生信息结构体
typedef struct {
    char name[Mlen];       
    char province[Mlen];   
    char major[Mlen];      
    float scores[cnum];   
} Student;

// 课程信息结构体
typedef struct {
    char name[Mlen];       
    int student_count;     
} Subject;

// 省份统计结果结构体
typedef struct {
    char province[Mlen];   
    int count;             
    float max;             
    float min;             
    float sum;            
    float scores[snum];   
} ProvinceStats;

// 专业统计结果结构体
typedef struct {
    char major[Mlen];      
    int count;             
    float max;             
    float min;             
    float sum;             
    float scores[snum];    
} MajorStats;

// 成绩段统计结果结构体
typedef struct {
    int zero;              // 0分人数
    int fail;              // (0, 60)分人数
    int pass;              // [60, 75)分人数
    int good;              // [75, 90)分人数
    int excellent;         // [90, 100]分人数
} RangeStats;

// 全局数据存储
Student students[snum];    // 存储所有学生信息
int student_count = 0;     
Subject subjects[cnum];    // 存储所有课程信息
int subject_count = 0;     

// 函数声明
void input_students();            // 输入学生信息
void input_subjects();            // 输入课程信息
void calculate_province_stats(int subject_idx); // 按省份统计成绩
void calculate_major_stats(int subject_idx);    // 按专业统计成绩
void calculate_grade_range(int subject_idx);    // 统计各成绩段分布
float calculate_median(float scores[], int count); // 计算中位数
void sort_scores(float scores[], int count);     // 排序

int main() {
    // 输入课程信息
    input_subjects();

    // 输入学生信息
    input_students();

    // 对每门课程进行统计分析
    for (int i = 0; i < subject_count; i++) {
        printf("\n===== 课程: %s =====\n", subjects[i].name);

        printf("\n--- 按籍贯统计 ---\n");
        calculate_province_stats(i);

        printf("\n--- 按专业统计 ---\n");
        calculate_major_stats(i);

        printf("\n--- 成绩段统计 ---\n");
        calculate_grade_range(i);
    }

    return 0;
}

// 输入课程信息
void input_subjects() {
    printf("请输入课程数量: ");
    scanf("%d", &subject_count);
    getchar(); // 消耗换行符，避免影响后续输入

    // 循环输入每门课程的名称
    for (int i = 0; i < subject_count; i++) {
        printf("请输入第 %d 门课程名称: ", i + 1);
        fgets(subjects[i].name, Mlen, stdin);
        subjects[i].name[strcspn(subjects[i].name, "\n")] = 0; // 移除换行符
        subjects[i].student_count = 0; // 初始化选修该课程的学生数
    }
}

// 输入学生信息
void input_students() {
    printf("\n请输入学生数量: ");
    scanf("%d", &student_count);
    getchar(); // 消耗换行符

    // 循环输入每个学生的详细信息
    for (int i = 0; i < student_count; i++) {
        printf("\n输入第 %d 个学生信息:\n", i + 1);

        printf("姓名: ");
        fgets(students[i].name, Mlen, stdin);
        students[i].name[strcspn(students[i].name, "\n")] = 0; 

        printf("籍贯: ");
        fgets(students[i].province, Mlen, stdin);
        students[i].province[strcspn(students[i].province, "\n")] = 0; 

        printf("专业: ");
        fgets(students[i].major, Mlen, stdin);
        students[i].major[strcspn(students[i].major, "\n")] = 0; 

        // 输入该学生的每门课程成绩
        for (int j = 0; j < subject_count; j++) {
            printf("%s 成绩: ", subjects[j].name);
            scanf("%f", &students[i].scores[j]);
            getchar(); // 消耗换行符

            // 有效成绩（非负数）才计入课程统计
            if (students[i].scores[j] >= 0) {
                subjects[j].student_count++;
            }
        }
    }
}

// 按籍贯统计成绩
void calculate_province_stats(int subject_idx) {
    ProvinceStats provinces[pnum]; // 存储各省份统计结果
    int province_count = 0;        // 实际统计的省份数量

    // 初始化省份统计数组
    for (int i = 0; i < student_count; i++) {
        // 跳过无效成绩的学生
        if (students[i].scores[subject_idx] < 0) continue;

        int found = 0;
        // 查找该学生籍贯是否已在统计数组中
        for (int j = 0; j < province_count; j++) {
            if (strcmp(students[i].province, provinces[j].province) == 0) {
                // 添加成绩到对应省份
                provinces[j].scores[provinces[j].count] = students[i].scores[subject_idx];
                provinces[j].count++;
                // 更新最高分
                if (students[i].scores[subject_idx] > provinces[j].max)
                    provinces[j].max = students[i].scores[subject_idx];
                // 更新最低分
                if (students[i].scores[subject_idx] < provinces[j].min)
                    provinces[j].min = students[i].scores[subject_idx];
                // 累加总分
                provinces[j].sum += students[i].scores[subject_idx];
                found = 1;
                break;
            }
        }

        // 如果该省份未在统计数组中，新增省份统计项
        if (!found && province_count < pnum) {
            strcpy(provinces[province_count].province, students[i].province);
            provinces[province_count].count = 1;
            provinces[province_count].max = students[i].scores[subject_idx];
            provinces[province_count].min = students[i].scores[subject_idx];
            provinces[province_count].sum = students[i].scores[subject_idx];
            provinces[province_count].scores[0] = students[i].scores[subject_idx];
            province_count++;
        }
    }

    // 输出统计结果
    printf("%-10s %-5s %-5s %-8s %-8s %-8s\n",
        "籍贯", "人数", "最高分", "最低分", "平均分", "中位数");
    for (int i = 0; i < province_count; i++) {
        float avg = provinces[i].sum / provinces[i].count;
        float median = calculate_median(provinces[i].scores, provinces[i].count);
        printf("%-10s %-5d %-5.1f %-8.1f %-8.1f %-8.1f\n",
            provinces[i].province, provinces[i].count, provinces[i].max,
            provinces[i].min, avg, median);
    }
}

// 按专业统计成绩
void calculate_major_stats(int subject_idx) {
    MajorStats majors[mnum]; // 存储各专业统计结果
    int major_count = 0;     // 实际统计的专业数量

    // 初始化专业统计数组
    for (int i = 0; i < student_count; i++) {
        // 跳过无效成绩的学生
        if (students[i].scores[subject_idx] < 0) continue;

        int found = 0;
        // 查找该学生专业是否已在统计数组中
        for (int j = 0; j < major_count; j++) {
            if (strcmp(students[i].major, majors[j].major) == 0) {
                // 添加成绩到对应专业
                majors[j].scores[majors[j].count] = students[i].scores[subject_idx];
                majors[j].count++;
                // 更新最高分
                if (students[i].scores[subject_idx] > majors[j].max)
                    majors[j].max = students[i].scores[subject_idx];
                // 更新最低分
                if (students[i].scores[subject_idx] < majors[j].min)
                    majors[j].min = students[i].scores[subject_idx];
                // 累加总分
                majors[j].sum += students[i].scores[subject_idx];
                found = 1;
                break;
            }
        }

        // 如果该专业未在统计数组中，新增专业统计项
        if (!found && major_count < mnum) {
            strcpy(majors[major_count].major, students[i].major);
            majors[major_count].count = 1;
            majors[major_count].max = students[i].scores[subject_idx];
            majors[major_count].min = students[i].scores[subject_idx];
            majors[major_count].sum = students[i].scores[subject_idx];
            majors[major_count].scores[0] = students[i].scores[subject_idx];
            major_count++;
        }
    }

    // 输出统计结果
    printf("%-15s %-5s %-5s %-8s %-8s %-8s\n",
        "专业", "人数", "最高分", "最低分", "平均分", "中位数");
    for (int i = 0; i < major_count; i++) {
        float avg = majors[i].sum / majors[i].count;
        float median = calculate_median(majors[i].scores, majors[i].count);
        printf("%-15s %-5d %-5.1f %-8.1f %-8.1f %-8.1f\n",
            majors[i].major, majors[i].count, majors[i].max,
            majors[i].min, avg, median);
    }
}

// 计算成绩段统计
void calculate_grade_range(int subject_idx) {
    RangeStats stats = { 0 }; // 初始化成绩段统计结果
    int total = 0;         // 有效成绩总数

    // 统计各成绩段人数
    for (int i = 0; i < student_count; i++) {
        float score = students[i].scores[subject_idx];
        if (score < 0) continue; // 跳过无效成绩

        total++;
        if (score == 0) {
            stats.zero++;
        }
        else if (score < 60) {
            stats.fail++;
        }
        else if (score < 75) {
            stats.pass++;
        }
        else if (score < 90) {
            stats.good++;
        }
        else {
            stats.excellent++;
        }
    }

    // 输出统计结果（百分比格式）
    printf("%-15s %-8s %-8s\n", "成绩段", "人数", "百分比");
    printf("%-15s %-8d %-8.1f%%\n", "0分", stats.zero, (float)stats.zero / total * 100);
    printf("%-15s %-8d %-8.1f%%\n", "(0, 60)", stats.fail, (float)stats.fail / total * 100);
    printf("%-15s %-8d %-8.1f%%\n", "[60, 75)", stats.pass, (float)stats.pass / total * 100);
    printf("%-15s %-8d %-8.1f%%\n", "[75, 90)", stats.good, (float)stats.good / total * 100);
    printf("%-15s %-8d %-8.1f%%\n", "[90, 100]", stats.excellent, (float)stats.excellent / total * 100);
    printf("%-15s %-8d %-8.1f%%\n", "总人数", total, 100.0);
}

// 计算中位数
float calculate_median(float scores[], int count) {
    
    float sorted[snum];
    memcpy(sorted, scores, count * sizeof(float));
    // 对成绩进行排序
    sort_scores(sorted, count);

    // 没有成绩
    if (count == 0) return 0;

    // 计算中位数
    if (count % 2 == 0) {
        // 偶数个元素，取中间两个的平均值
        return (sorted[count / 2 - 1] + sorted[count / 2]) / 2;
    }
    else {
        // 奇数个元素，取中间值
        return sorted[count / 2];
    }
}

// 排序（升序）
void sort_scores(float scores[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (scores[j] > scores[j + 1]) {
                // 交换元素
                float temp = scores[j];
                scores[j] = scores[j + 1];
                scores[j + 1] = temp;
            }
        }
    }
}