#define  _CRT_SECURE_NO_WARNINGS 1
#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <string.h>
#include "8888head.h"
int main() {
    char xz[8];
    while (1) {
        system("cls");
        printf("\n\n\t\t\tStudent Management System");
        printf("\n\n\t===========================================================");
        printf("\n\n\t\t\t\t0----Exit");
        printf("\n\n\t\t-------------------------------------------");
        printf("\n\n\t\t1----Input Data");
        printf("\t\t2----Modify Record");
        printf("\n\n\t\t3----Find Record");
        printf("\t4----Table Show");
        printf("\n\n\t\t5----Statistics Report");
        printf("\t6----Auto Computing");
        printf("\n\n\t\t7----Data Sort");
        printf("\t\t8----Build Index");
        printf("\n\n\t\t-------------------------------------------");
        printf("\n\n\t\t\t9----Initialization of File ");
        printf("\n\n\t===========================================================");
        printf("\n\n\t\t\tPlease choise: (0-9):");
        while (1) {
            gets(xz);
            if (xz[0] >= 48 && xz[0] <= 57) break;
        }
        system("cls");
        switch (xz[0]) {
        case '0': return 0;
        case '1': InputData(); break;
        case '2': ModiFile(); break;
        case '3': FindRec(); break;
        case '4': TabShow(); break;
        case '5': StatRepo(); break;
        case '6': AutoComp(); break;
        case '7': Sort(); break;
        case '8': BuildIdx(); break;
        case '9': InitFile(); break;
        }
    }
}
/*-----------------------------------------------*/
void InitFile() {          // 文件初始化
    FILE* fp1, * fp2, * fp3;
    char ch[10];
    system("cls");
    printf("\n\n\tThe initialization of file will lose all data in data files!\n");
    do {
        printf("\n\n\t\t\tContinue? (y/n)  ");
        gets(ch);
    } while (ch[0] != 'y' && ch[0] != 'Y' && ch[0] != 'n' && ch[0] != 'N');
    if (ch[0] == 'n' || ch[0] == 'N') return;
    if ((fp1 = fopen("8888STUD.dat", "wb")) == 0) {  // 初始化第1个文件。由于\用于转义字符，因此\\才表示\
                printf("\n\nCannot open STUDENT data file!\n");
        system("pause"); exit(0);
    }
    if ((fp2 = fopen("8888COUR.dat", "wb")) == 0) {   // 初始化第3个文件
        printf("\n\nCannot open COURSE data file!\n");
        system("pause"); exit(0);
    }
    if ((fp3 = fopen("8888SCOR.dat", "wb")) == 0) {   // 初始化第2个文件
        printf("\n\nCannot open SCORE data file!\n");
        system("pause"); exit(0);
    }
    printf("\n\nInitialization success!\n");
    fclose(fp1);  fclose(fp2);  fclose(fp3);
    system("pause");   // 停下来，按任意键继续，让用户看屏幕上的提示信息
}


/*-----------------------------------------------*/
void InputData() {    // 向文件中追加记录
    char xz[8];
    system("cls");
    printf("\n\n                    0--return");
    printf("\n\n                    1--student infomation");
    printf("\n\n                    2--course infomation");
    printf("\n\n                    3--student score");
    printf("\n\n\n                    Please choise: (0, 1, 2, 3): ");
    do {
        gets(xz);
    } while (xz[0] != '0' && xz[0] != '1' && xz[0] != '2' && xz[0] != '3');
    switch (xz[0]) {
    case '0': return;
    case '1': {  // 输入学生基本信息
        char ch[30];   int find;    FILE* fp;
        StudentTab t, x;      // 定义学生表的结构体变量t, x
        if ((fp = fopen("8888STUD.dat", "a+b")) == 0) {
            printf("\n\nCannot open STUDENT data file!\n");
            system("pause"); break;
        }
    F1: system("cls");
        printf("\n\t\tInput Student Information ");
        printf("\n==================================================");
        printf("\n num : ");    gets(ch);    // 输入一个学号到字符数组ch
        find = 0;
        rewind(fp);    // 复位到文件头
        fread(&x, sizeof(StudentTab), 1, fp);    // 从学生文件中读取一个学生记录
        while (!feof(fp)) {  // 判断学号ch的学生记录是否已经输入过，输入过则不能再输入
            if (strcmp(x.num, ch) == 0) {    // 如果在学生文件中找到了学号ch的学生记录，则结束查找
                find = 1;    break;    // 结束查找
            }
            fread(&x, sizeof(StudentTab), 1, fp);    // 从学生文件中读取一个学生记录
        }
        if (find) {    // 在学生文件中已经存在该学号的学生记录，选择是否输入下一个学生
            printf("\n\n\n\t The student %s has existed !  Input next? (y/n)  ", ch);
            do {
                gets(ch);
            } while (ch[0] != 'y' && ch[0] != 'Y' && ch[0] != 'n' && ch[0] != 'N');
            if (ch[0] == 'y' || ch[0] == 'Y') goto F1;    // 实际上是构成循环
            else { fclose(fp);  return; }
        }
        //输入学生相关信息
        strcpy(t.num, ch);    // 将学号ch字符串拷贝给学生结构体变量t的学号成员num
        printf(" name : ");    gets(t.name);    // 继续输入该学生的其他成员值
        printf(" sex : ");    gets(ch);    t.sex = ch[0];
        printf(" birthday : year:  ");    gets(ch);    t.birthday.year = atoi(ch);
        printf("         month: ");    gets(ch);    t.birthday.month = atoi(ch);;
        printf("         day:   ");    gets(ch);    t.birthday.day = atoi(ch);
        printf(" phone :");    gets(t.phone);
        t.counts = 0;    t.aver = 0.0;
        fwrite(&t, sizeof(StudentTab), 1, fp);  // 向学生文件中追加一个学生记录
        printf("==================================================");
        printf("\n\n\n\t\t Input next? (y/n)  ");
        do {
            gets(ch);
        } while (!(ch[0] == 'y' || ch[0] == 'n' || ch[0] == 'Y' || ch[0] == 'N'));
        if (ch[0] == 'y' || ch[0] == 'Y') goto F1;    // 实际上是构成循环
        else fclose(fp);
        break;
    }
    case '2': {  // 输入课程基本信息
        char ch[30];   int find;    FILE* fp;
        CourseTab t, x;      // 定义课程表的结构体变量t, x
        if ((fp = fopen("8888COUR.dat", "a+b")) == 0) {
            printf("\n\nCannot open COURSE data file!\n");
            system("pause"); break;
        }
    F2: system("cls");
        printf("\n\t\tInput Course Information ");
        printf("\n==================================================");
        printf("\n course num : ");    gets(ch);    // 输入一个课程代码到字符数组ch
        find = 0;
        rewind(fp);    // 复位到文件头
        fread(&x, sizeof(CourseTab), 1, fp);    // 从课程文件中读取一个课程记录

        while (!feof(fp)) {
            if (strcmp(x.coursenum, ch) == 0) {
                find = 1; break;
            }
            fread(&x, sizeof(CourseTab), 1, fp);
        }
        if (find) {    // 在课程文件中已经存在该课程代码的课程记录，选择是否输入下一个课程
            printf("\n\n\n\t The course %s has existed !  Input next? (y/n)  ", ch);
            do {
                gets(ch);
            } while (ch[0] != 'y' && ch[0] != 'Y' && ch[0] != 'n' && ch[0] != 'N');
            if (ch[0] == 'y' || ch[0] == 'Y') goto F2;    // 实际上是构成循环
            else { fclose(fp);  return; }
        }
        //输入课程相关信息
        strcpy(t.coursenum, ch);
        printf("course name:");  gets(t.coursename);
        printf("credit:");  gets(ch);  t.credit = atoi(ch);
        printf("course hour:");  gets(ch);  t.coursehour = atoi(ch);
        printf("teacher name:");  gets(t.teachername);
        fwrite(&t, sizeof(CourseTab), 1, fp);  // 向课程文件中追加一个课程记录
        printf("==================================================");
        printf("\n\n\n\t\t Input next? (y/n)  ");
        do {
            gets(ch);
        } while (!(ch[0] == 'y' || ch[0] == 'n' || ch[0] == 'Y' || ch[0] == 'N'));
        if (ch[0] == 'y' || ch[0] == 'Y') goto F2;    // 实际上是构成循环
        else fclose(fp);
        break;
    }
    case '3': {
        char ch[30], num[10], coursenum[10];   int find1, find2, find3;
        FILE* fp1, * fp2, * fp3;
        StudentTab bt;      // 定义学生表的结构体变量bt
        CourseTab ct;      // 定义课程表的结构体变量ct
        ScoreTab st;       // 定义成绩表的结构体变量st
        if ((fp1 = fopen("8888STUD.dat", "rb")) == 0) {
            printf("\n\nCannot open STUDENT data file!\n");
            system("pause"); break;
        }
        if ((fp2 = fopen("8888COUR.dat", "rb")) == 0) {
            printf("\n\nCannot open COURSE data file!\n");
            fclose(fp1);
            system("pause"); break;
        }
        if ((fp3 = fopen("8888SCOR.dat", "a+b")) == 0) {
            printf("\n\nCannot open SCORE data file!\n");
            fclose(fp1);    fclose(fp2);
            system("pause"); break;
        }
    F3: system("cls");
        printf("\n\t\tInput Score Information ");
        printf("\n==================================================");
        printf("\n\t student num : ");    gets(ch);    // 输入一个学号到字符数组ch
        if (strlen(num) == 0 || (strlen(ch) > 0 && strcmp(num, ch) != 0))
            strcpy(num, ch);    // 如果输入了一个新的学号，则将它拷贝给学号字符数组num
        printf("\n\t course num : ");    gets(ch);    // 输入一个课程代码到字符数组ch
        if (strlen(coursenum) == 0 || (strlen(ch) > 0 && strcmp(coursenum, ch) != 0))
            strcpy(coursenum, ch);    // 如果输入了一个新的课程代码，则将它拷贝给课程代码字符数组coursenum
        find1 = 0;
        system("pause");         rewind(fp1);    // 复位到学生文件头
        fread(&bt, sizeof(StudentTab), 1, fp1);    // 从学生文件中读取一个学生记录
        while (!feof(fp1)) {  // 判断学号num的学生是否已经存在，不存在则不能输入成绩
            if (strcmp(bt.num, num) == 0) {    // 如果在学生文件中找到了给定学号num的学生记录，则结束查找
                find1 = 1;    break;    // 结束查找
            }
            fread(&bt, sizeof(StudentTab), 1, fp1);    // 从学生文件中读取一个学生记录
        }
        find2 = 0;
        
        system("pause");         rewind(fp2);    // 复位到课程文件头
        fread(&ct, sizeof(CourseTab), 1, fp2);    // 从课程文件中读取一个课程记录
        while (!feof(fp2)) {  // 判断课程代码coursenum的课程是否已经存在，不存在则不能输入成绩
            if (strcmp(ct.coursenum, coursenum) == 0) {    // 如果在课程文件中找到了给定课程代码coursenum的课程记录，则结束查找
                find2 = 1;    break;    // 结束查找
            }
            fread(&ct, sizeof(CourseTab), 1, fp2);    // 从课程文件中读取一个课程记录
        }
        find3 = 0;
        system("pause");         rewind(fp3);    // 复位到成绩文件头
        fread(&st, sizeof(ScoreTab), 1, fp3);    // 从成绩文件中读取一个成绩记录
        while (!feof(fp3)) {  // 判断学号num，课程代码coursenum的成绩记录是否已经存在，不存在则不能输入成绩
            if (strcmp(st.num, num) == 0&& strcmp(st.coursenum, coursenum) == 0) {    // 如果在成绩文件中找到了给定学号num，课程代码coursenum的成绩记录，则结束查找
                find3 = 1;    break;    // 结束查找
            }
            fread(&st, sizeof(ScoreTab), 1, fp3);    // 从成绩文件中读取一个成绩记录
        }



        if (!find1 || !find2 || find3) {   // 不允许输入成绩的情况
            if (!find1)    // 学号num在学生表中不存在，不能输入成绩
                printf("\n\t The student’ num: %s has not existed, can not input score! ", num);
            if (!find2)    // 课程代码coursenum在课程表中不存在，不能输入成绩
                printf("\n\t The course’ num: %s has not existed, can not input score! ", coursenum);
            if (find3)    // 成绩表中已经存在学号num和课程代码coursenum的成绩记录
                printf("\n\t The record of this student and course has existed, can not input score! ");
            printf("\n\n\n\t\t Input next? (y/n)? ");
            do {
                gets(ch);
            } while (ch[0] != 'y' && ch[0] != 'Y' && ch[0] != 'n' && ch[0] != 'N');
            if (ch[0] == 'y' || ch[0] == 'Y') goto F3;    // 实际上是构成循环
            else { fclose(fp1);    fclose(fp2);    fclose(fp3);    return; }
        }
        strcpy(st.num, num);    // 将学号num字符串拷贝给成绩结构体变量st的学号成员
        strcpy(st.coursenum, coursenum);    // 将课程代码coursenum字符串拷贝给成绩结构体变量st的课程代码成员
        printf("\n\t     score : ");    gets(ch);    st.score = atoi(ch);    // 输入该学生、该课程的成绩
        fwrite(&st, sizeof(ScoreTab), 1, fp3);  // 向成绩文件中追加一个成绩记录
        printf("==================================================");
        printf("\n\n\n\t\t Input next? (y/n)  ");
        do {
            gets(ch);
        } while (!(ch[0] == 'y' || ch[0] == 'n' || ch[0] == 'Y' || ch[0] == 'N'));
        if (ch[0] == 'y' || ch[0] == 'Y') goto F3;    // 实际上是构成循环
        else { fclose(fp1);    fclose(fp2);    fclose(fp3); }
        break;
    }
    }
}

/*-----------------------------------------------*/
void ModiFile() {      // 修改文件中的记录
    char xz[8];
    system("cls");
    printf("\n\n                    0--return");
    printf("\n\n                    1--student infomation");
    printf("\n\n                    2--course infomation");
    printf("\n\n                    3--student score");
    printf("\n\n                    Please choise: (0, 1, 2, 3):  ");
    do {
        gets(xz);
    } while (xz[0]!='0' && xz[0]!='1' && xz[0]!='2' && xz[0]!='3');
    switch (xz[0]) {
        case '0': return;
        case '1': {      // 按学号修改学生基本信息
            int find, repeat;    long pos;    char xz[8], ch[30], num[10];    FILE *fp;
            StudentTab t, x;      // 定义学生表的结构体变量t, x
	    if ((fp=fopen("8888STUD.dat", "r+b"))==0) {    // 由于\用于转义字符，因此\\才表示\
                printf("\n\nCannot open STUDENT data file!\n");
                system("pause");break;
            }
         F1: system("cls");
            printf("\n\t\tPlease input Student's num:  ");
            gets(num);    // 输入需修改学生记录的学号到字符数组num
            find=0;
            rewind(fp);    // 复位到学生文件头
            pos=ftell(fp);  // 保留要读取的学生记录在学生文件中的位移量，以便重新定位该记录进行更新
            fread(&t, sizeof(StudentTab), 1, fp);   // 从学生文件中读取一个学生记录
            while (!feof(fp)) {  // 需要在学生文件中找到学号num的学生记录，找到后再进行修改
                if (!feof(fp) && strcmp(t.num, num)==0) {
                    // 如果读取的学生记录是给定学号num的学生记录，即找到了需要修改的学生记录
                    find=1;    break;    // 结束查找
                }
                pos=ftell(fp);  // 保留要读取的学生记录在学生文件中的位移量，以便重新定位该记录进行更新
                fread(&t, sizeof(StudentTab), 1, fp);   // 从学生文件中读取一个学生记录
            }
            if (find) {    // 如果找到了给定学号num的学生记录，则进行修改
            F11: system("cls");
                // 在屏幕上显示该学生记录的原来值
                printf("\n\n==================================================");
                printf("\n num :      %-s", t.num);
                printf("\n name :     %-s", t.name);
                printf("\n sex :      %-c", t.sex);
                printf("\n birthday : %d-%d-%d", t.birthday.year, t.birthday.month, t.birthday.day);
                printf("\n phone :    %-s", t.phone);
                printf("\n==================================================");
                // 输入该学生记录的新值（直接回车表示该属性的值不需要修改）
                printf("\n\n num : ");    gets(ch);   // 输入一个修改后的学号到字符数组ch
                if (strlen(ch)>0 && strcmp(num, ch)!=0) {  // 如果输入了一个新的学号ch
                    repeat=0;
                    rewind(fp);    // 复位到学生文件头
                    fread(&x, sizeof(StudentTab), 1, fp);    // 从学生文件中读取一个学生记录
                    while (!feof(fp)) {  // 判断新输入的学号ch是否在学生文件中已经存在
                        if (strcmp(x.num, ch)==0) {    // 如果在学生文件中找到了给定学号ch的学生记录
                            repeat=1;    break;    // 结束查找
                        }
                        fread(&x, sizeof(StudentTab), 1, fp);    // 从学生文件中读取一个学生记录
                    }
                    if (repeat) {    // 修改后的学号ch在学生文件中已经存在，重复了！
                        printf("\n\n\n\tThe student %s has existed!  Continue modify? (y/n)  ", ch);
                        do{
                            gets(ch);
                            if (ch[0]=='y' || ch[0]=='Y') goto F11;  // 实际上是构成循环
                            else { fclose(fp);  return;}
                        }while (ch[0]!='y' && ch[0]!='Y' && ch[0]!='n' && ch[0]!='N') ;
                    }
                    strcpy(t.num, ch);    // 将学号ch字符串拷贝到学生结构体变量t的学号成员num
                }
                printf(" name : " );    gets(ch);    // 继续修改学生的其他成员
                if (strlen(ch)>0) strcpy(t.name, ch);  // 如果输入了新的值，则更新学生结构体变量t的相应成员值
                printf(" sex : ");    gets(ch);
                if (strlen(ch)>0) t.sex=ch[0];
                printf(" birthday : year:  " );    gets(ch);
                if (strlen(ch)>0) t.birthday.year=atoi(ch);
                printf("           month: " );    gets(ch);
                if (strlen(ch)>0) t.birthday.month=atoi(ch);
                printf("           day:   " );    gets(ch);
                if (strlen(ch)>0) t.birthday.day=atoi(ch);
                printf(" phone :" );    gets(ch);
                if (strlen(ch)>0) strcpy(t.phone, ch);
                printf("==================================================");
                fseek(fp, pos, SEEK_SET);    // 在学生文件中定位正在修改的学生记录
                fwrite(&t, sizeof(StudentTab), 1, fp);  // 用学生结构体变量t更新学生文件中已定位的学生记录内容
            } else printf("\n\n\n\t\tNo find record.\n");
            do {
                printf("\n\n\t\tModify another record? (y/n) ");
                gets(ch);
            } while (!(ch[0]=='y' || ch[0]=='n' || ch[0]=='Y' || ch[0]=='N'));
            if (ch[0]=='y' || ch[0]=='Y') goto F1;    // 实际上是构成循环
            else fclose(fp);
            break;
        }
        case '2': {
			//请在此处补全代码实现修改课程信息功能
			// 按课程代码修改课程基本信息
            int find, repeat;    long pos;    char xz[8], ch[30], coursenum[10];    FILE *fp;
            CourseTab t, x;      // 定义课程表的结构体变量t, x
	    if ((fp=fopen("8888COUR.dat", "r+b"))==0) {    // 由于\用于转义字符，因此\\才表示\
                printf("\n\nCannot open STUDENT data file!\n");
                system("pause");break;
            }
         F2: system("cls");
            printf("\n\t\tPlease input Course's coursenum:  ");
            gets(coursenum);    // 输入需修改课程记录的课程代号到字符数组coursenum
            find=0;
            rewind(fp);    // 复位到课程文件头
            pos=ftell(fp);  // 保留要读取的课程记录在课程文件中的位移量，以便重新定位该记录进行更新
            fread(&t, sizeof(CourseTab), 1, fp);   // 从课程文件中读取一个课程记录
            while (!feof(fp)) {  // 需要在课程文件中找到课程代码coursenum的课程记录，找到后再进行修改
                if (!feof(fp) && strcmp(t.coursenum, coursenum)==0) {
                    // 如果读取的课程记录是给定课程代码coursenum的课程记录，即找到了需要修改的学生记录
                    find=1;    break;    // 结束查找
                }
                pos=ftell(fp);  // 保留要读取的课程记录在课程文件中的位移量，以便重新定位该记录进行更新
                fread(&t, sizeof(CourseTab), 1, fp);   // 从课程文件中读取一个课程记录
            }
            if (find) {    // 如果找到了给定课程代码coursenum的课程记录，则进行修改
            F22: system("cls");
                // 在屏幕上显示该课程记录的原来值
                printf("\n\n==================================================");
                printf("\n coursenum :      %-s", t.coursenum);
                printf("\n coursename :     %-s", t.coursename);
                printf("\n credit : %d", t.credit);
                printf("\n coursehour : %d", t.coursehour);
                printf("\n teachername :    %-s", t.teachername);
                printf("\n==================================================");
                // 输入该课程记录的新值（直接回车表示该属性的值不需要修改）
                printf("\n\n coursenum : ");    gets(ch);   // 输入一个修改后的课程代码到字符数组ch
                if (strlen(ch)>0 && strcmp(coursenum, ch)!=0) {  // 如果输入了一个新的课程代码ch
                    repeat=0;
                    rewind(fp);    // 复位到课程文件头
                    fread(&x, sizeof(CourseTab), 1, fp);    // 从课程文件中读取一个课程记录
                    while (!feof(fp)) {  // 判断新输入的课程代码ch是否在课程文件中已经存在
                        if (strcmp(x.coursenum, ch)==0) {    // 如果在课程文件中找到了给定课程代码ch的学生记录
                            repeat=1;    break;    // 结束查找
                        }
                        fread(&x, sizeof(CourseTab), 1, fp);    // 从课程文件中读取一个课程记录
                    }
                    if (repeat) {    // 修改后的课程代码ch在课程文件中已经存在，重复了！
                        printf("\n\n\n\tThe course %s has existed!  Continue modify? (y/n)  ", ch);
                        do{
                            gets(ch);
                            if (ch[0]=='y' || ch[0]=='Y') goto F22;  // 实际上是构成循环
                            else { fclose(fp);  return;}
                        }while (ch[0]!='y' && ch[0]!='Y' && ch[0]!='n' && ch[0]!='N') ;
                    }
                    strcpy(t.coursenum, ch);    // 将课程代码ch字符串拷贝到课程结构体变量t的课程代码成员coursenum
                }
                printf(" coursename : " );    gets(ch);    // 继续修改课程的其他成员
                if (strlen(ch)>0) strcpy(t.coursename, ch);  // 如果输入了新的值，则更新课程结构体变量t的相应成员值
                printf(" credit:  " );    gets(ch);
                if (strlen(ch) > 0) t.credit = atoi(ch);
                printf("coursehour: " );    gets(ch);
                if (strlen(ch)>0) t.coursehour =atoi(ch);
                printf(" teachername :" );    gets(ch);
                if (strlen(ch)>0) strcpy(t.teachername, ch);
                printf("==================================================");
                fseek(fp, pos, SEEK_SET);    // 在课程文件中定位正在修改的课程记录
                fwrite(&t, sizeof(CourseTab), 1, fp);  // 用课程结构体变量t更新课程文件中已定位的课程记录内容
            } else printf("\n\n\n\t\tNo find record.\n");
            do {
                printf("\n\n\t\tModify another record? (y/n) ");
                gets(ch);
            } while (!(ch[0]=='y' || ch[0]=='n' || ch[0]=='Y' || ch[0]=='N'));
            if (ch[0]=='y' || ch[0]=='Y') goto F2;    // 实际上是构成循环
            else fclose(fp);
            break;
			
			
        }
        case '3': {
            printf("\n\n\t\tBuilding...... ");
			//请在此处补全代码实现修改成绩信息功能
            system("pause");
            int find1, find2, find3, repeat;    long pos1, pos2, pos3;    char ch[30], num[10], coursenum[10];    FILE* fp1, * fp2, * fp3;
            StudentTab bt;      // 定义学生表的结构体变量bt
            CourseTab ct;      // 定义课程表的结构体变量ct
            ScoreTab st;       // 定义成绩表的结构体变量st
            if ((fp1 = fopen("8888STUD.dat", "r+b")) == 0) {
                printf("\n\nCannot open STUDENT data file!\n");
                system("pause");
                break;
            }
            if ((fp2 = fopen("8888COUR.dat", "r+b")) == 0) {
                printf("\n\nCannot open COURSE data file!\n");
                fclose(fp1);
                system("pause");
                break;
            }
            if ((fp3 = fopen("8888SCOR.dat", "r+b")) == 0) {
                printf("\n\nCannot open SCORE data file!\n");
                fclose(fp1);    fclose(fp2);
                system("pause");
                break;
            }
        F3: system("cls");
            printf("\n\t\tPlease input Student's num:  ");
            gets(num);    // 输入需修改学生记录的学号到字符数组num
            printf("\n\t\tPlease input Course's coursenum:  ");
            gets(coursenum);
            find1 = 0;
            rewind(fp1);    // 复位到学生文件头
            pos1 = ftell(fp1);  // 保留要读取的学生记录在学生文件中的位移量，以便重新定位该记录进行更新
            fread(&bt, sizeof(StudentTab), 1, fp1);   // 从学生文件中读取一个学生记录
            while (!feof(fp1)) {  // 需要在学生文件中找到学号num的学生记录，找到后再进行修改
                if ( strcmp(bt.num, num) == 0) {
                    // 如果读取的学生记录是给定学号num的学生记录，即找到了需要修改的学生记录
                    find1 = 1;    break;    // 结束查找
                }
                pos1 = ftell(fp1);  // 保留要读取的学生记录在学生文件中的位移量，以便重新定位该记录进行更新
                fread(&bt, sizeof(StudentTab), 1, fp1);   // 从学生文件中读取一个学生记录
            }
            find2 = 0;
            rewind(fp2);    // 复位到学生文件头
            pos2 = ftell(fp2);  // 保留要读取的学生记录在学生文件中的位移量，以便重新定位该记录进行更新
            fread(&ct, sizeof(CourseTab), 1, fp2);   // 从学生文件中读取一个学生记录
            while (!feof(fp2)) {  // 需要在学生文件中找到学号num的学生记录，找到后再进行修改
                if (strcmp(ct.coursenum, coursenum) == 0 ) {
                    // 如果读取的学生记录是给定学号num的学生记录，即找到了需要修改的学生记录
                    find2 = 1;    break;    // 结束查找
                }
                pos2 = ftell(fp2);  // 保留要读取的学生记录在学生文件中的位移量，以便重新定位该记录进行更新
                fread(&ct, sizeof(CourseTab), 1, fp2);   // 从学生文件中读取一个学生记录
            }
            find3 = 0;
            rewind(fp3);    // 复位到学生文件头
            pos3 = ftell(fp3);  // 保留要读取的学生记录在学生文件中的位移量，以便重新定位该记录进行更新
            fread(&st, sizeof(ScoreTab), 1, fp3);   // 从学生文件中读取一个学生记录
            while (!feof(fp3)) {  // 需要在学生文件中找到学号num的学生记录，找到后再进行修改
                if (strcmp(st.coursenum, coursenum) == 0 && strcmp(st.num, num) == 0)  {
                    // 如果读取的学生记录是给定学号num的学生记录，即找到了需要修改的学生记录
                    find3 = 1;    break;    // 结束查找
                }
                pos3 = ftell(fp3);  // 保留要读取的学生记录在学生文件中的位移量，以便重新定位该记录进行更新
                fread(&st, sizeof(ScoreTab), 1, fp3);   // 从学生文件中读取一个学生记录
            }
            if (find1 && find2 && find3) {    // 如果找到了给定学号num的学生记录，则进行修改
            F33: system("cls");
                // 在屏幕上显示该学生记录的原来值
                printf("\n\n==================================================");
                printf("\nnum:%-10s  ", st.num);
                printf("\nname:%-15s  ", bt.name);
                printf("\ncoursenum:%-10s  ", st.coursenum);
                printf("\ncoursename:%-20s  ", ct.coursename);
                printf("\ncredit:%-6d  ", ct.credit);
                printf("\nscore:%-6d", st.score);
                printf("\n==================================================");
                // 输入该学生记录的新值（直接回车表示该属性的值不需要修改）
                printf("\n\n num : ");    gets(ch);   // 输入一个修改后的学号到字符数组ch
                if (strlen(ch) > 0 && strcmp(num, ch) != 0) {  // 如果输入了一个新的学号ch
                    repeat = 0;
                    rewind(fp1);    // 复位到学生文件头
                    fread(&bt, sizeof(StudentTab), 1, fp1);    // 从学生文件中读取一个学生记录
                    while (!feof(fp1)) {  // 判断新输入的学号ch是否在学生文件中已经存在
                        if (strcmp(bt.num, ch) == 0) {    // 如果在学生文件中找到了给定学号ch的学生记录
                            repeat = 1;    break;    // 结束查找
                        }
                        fread(&bt, sizeof(StudentTab), 1, fp1);    // 从学生文件中读取一个学生记录
                    }
                    if (!repeat) {    // 修改后的学号ch在学生文件中已经存在，重复了！
                        printf("\n\n\n\tThe student %s has not existed!  Continue modify? (y/n)  ", ch);
                        do {
                            gets(ch);
                            if (ch[0] == 'y' || ch[0] == 'Y') goto F33;  // 实际上是构成循环
                            else { fclose(fp1);  return; }
                        } while (ch[0] != 'y' && ch[0] != 'Y' && ch[0] != 'n' && ch[0] != 'N');
                    }
                    strcpy(st.num, ch);    // 将学号ch字符串拷贝到学生结构体变量t的学号成员num
                    rewind(fp1);    // 复位到学生文件头
                    fread(&bt, sizeof(StudentTab), 1, fp1);    // 从学生文件中读取一个学生记录
                    while (!feof(fp1)) {  // 在学生文件中定位学号为st.num的学生记录，以获取该学生的姓名、性别
                        if (strcmp(bt.num, st.num) == 0)    // 如果在学生文件中找到了学号为st.num的学生记录
                            break;    // 跳出循环，结束查找
                        fread(&bt, sizeof(StudentTab), 1, fp1);    // 从学生文件中读取一个学生记录
                    }
                }
                printf("\n\n coursenum : ");    gets(ch);   // 输入一个修改后的学号到字符数组ch
                if (strlen(ch) > 0 && strcmp(coursenum, ch) != 0) {  // 如果输入了一个新的学号ch
                    repeat = 0;
                    rewind(fp3);    // 复位到学生文件头
                    fread(&st, sizeof(ScoreTab), 1, fp3);    // 从学生文件中读取一个学生记录
                    while (!feof(fp3)) {  // 判断新输入的学号ch是否在学生文件中已经存在
                        if (strcmp(st.coursenum, ch) == 0) {    // 如果在学生文件中找到了给定学号ch的学生记录
                            repeat = 1;    break;    // 结束查找
                        }
                        fread(&st, sizeof(ScoreTab), 1, fp3);    // 从学生文件中读取一个学生记录
                    }
                    if (!repeat) {    // 修改后的学号ch在学生文件中已经存在，重复了！
                        printf("\n\n\n\tThe course %s has existed!  Continue modify? (y/n)  ", ch);
                        do {
                            gets(ch);
                            if (ch[0] == 'y' || ch[0] == 'Y') goto F33;  // 实际上是构成循环
                            else { fclose(fp3);  return; }
                        } while (ch[0] != 'y' && ch[0] != 'Y' && ch[0] != 'n' && ch[0] != 'N');
                    }
                    strcpy(st.coursenum, ch);    // 将学号ch字符串拷贝到学生结构体变量t的学号成员num
                    rewind(fp2);    // 复位到学生文件头
                    fread(&ct, sizeof(CourseTab), 1, fp2);    // 从学生文件中读取一个学生记录
                    while (!feof(fp2)) {  // 在学生文件中定位学号为st.num的学生记录，以获取该学生的姓名、性别
                        if (strcmp(ct.coursenum, st.coursenum) == 0)    // 如果在学生文件中找到了学号为st.num的学生记录
                            break;    // 跳出循环，结束查找
                        fread(&ct, sizeof(CourseTab), 1, fp2);    // 从学生文件中读取一个学生记录
                    }
                }
                printf("credit: ");    gets(ch);
                if (strlen(ch) > 0) ct.credit = atoi(ch);
                printf("score: ");    gets(ch);
                if (strlen(ch) > 0) st.score = atoi(ch);
                printf("==================================================");
                fseek(fp1, pos1, SEEK_SET);    // 在课程文件中定位正在修改的课程记录
                fseek(fp2, pos2, SEEK_SET);    // 在课程文件中定位正在修改的课程记录
                fseek(fp3, pos3, SEEK_SET);    // 在课程文件中定位正在修改的课程记录
                fwrite(&st, sizeof(ScoreTab), 1, fp3);  // 用课程结构体变量t更新课程文件中已定位的课程记录内容
            }
            else printf("\n\n\n\t\tNo find record.\n");
            do {
                printf("\n\n\t\tModify another record? (y/n) ");
                gets(ch);
            } while (!(ch[0] == 'y' || ch[0] == 'n' || ch[0] == 'Y' || ch[0] == 'N'));
            if (ch[0] == 'y' || ch[0] == 'Y') goto F3;    // 实际上是构成循环
            else { fclose(fp1); fclose(fp2); fclose(fp3); }
            break;
            system("pause");

            break;
        }
    }
}


/*-----------------------------------------------*/
void FindRec() {     /*记录方式查找*/
    char xz[8];
    system("cls");
    printf("\n\n                    0--return");
    printf("\n\n                    1--student infomation");
    printf("\n\n                    2--course infomation");
    printf("\n\n                    3--student score");
    printf("\n\n                    Please choise: (0, 1, 2, 3):  ");
    do {
        gets(xz);
    } while (xz[0]!='0' && xz[0]!='1' && xz[0]!='2' && xz[0]!='3');
    system("cls");
    switch(xz[0]){
        case '0': return;
        case '1': {   // 按学号查找学生基本信息
            int find, flag=0, len=0, start, end, mid;    char ch[30], num[10];    FILE *fp, *fpIdx;
            StudentTab t;      // 定义学生表的结构体变量t
            StudentIdxTab idx[100];     // 定义学生索引表的结构体数组idx[100]
	    if ((fp=fopen("8888STUD.dat", "rb"))==0) {    // 由于\用于转义字符，因此\\才表示\
                printf("\n\nCannot open STUDENT data file!\n");
                system("pause");break;
            }
	    if ((fpIdx=fopen("8888STUD.idx", "rb"))!=0) {
                // 如果存在学生索引文件，则将它读入学生索引结构体数组idx中
                flag=1;
                fread(&idx[len], sizeof(StudentIdxTab), 1, fpIdx);   // 从学生索引文件中读取一个索引项
                while (!feof(fpIdx)) {    // 将学生索引文件中的索引项依次读入学生索引结构体数组idx中
                    len++;    // 学生索引文件中索引项的个数
                    fread(&idx[len], sizeof(StudentIdxTab), 1, fpIdx);   // 从学生索引文件中读取一个索引项
                }
            }
         F1: printf("\n\nPlease input Student's num:  ");
            gets(num);    // 输入需修改学生记录的学号到字符数组num
            find=0;
            if (flag) {   // 存在学生索引文件时，则在学生索引文件中进行折半查找——利用索引文件可加快查找速度
                start=0; end=len-1;  // 在学生索引结构体数组idx中折半查找索引码值为num的索引项
                while (start<=end) {
                    mid=(start+end)/2;
                    if (strcmp(idx[mid].num, num)<0)
                        start=mid+1;    // 往右继续折半查找
                    else if (strcmp(idx[mid].num, num)>0)
                        end=mid-1;    // 往左继续折半查找
                    else break;         // 找到了待查找学生记录的索引项(第m个索引项)，结束查找
                }
                if (start<=end) {  // 折半查找成功，该学生记录在学生文件中的位移量是idx[mid].offset
                    find=1;
                    fseek(fp, idx[mid].offset, SEEK_SET);    // 在学生文件中定位待查找的学生记录
                    fread(&t, sizeof(StudentTab), 1, fp);   // 从学生文件中读取一个学生记录
                }
                // 说明：也可以直接针对学生索引文件进行折半查找
            } else {    // 不存在学生索引文件时，则在学生文件中进行顺序扫描查找
                rewind(fp);    // 复位到学生文件头
                fread(&t, sizeof(StudentTab), 1, fp);   // 从学生文件中读取一个学生记录
                while (!feof(fp)) {    // 在学生文件中顺序查找学号num的学生记录，找到后再显示
                    if (strcmp(t.num, num)==0) {   // 如果在学生文件中找到了给定学号num的学生记录
                        find=1;    break;     // 找到了，则结束顺序查找
                    }
                    fread(&t, sizeof(StudentTab), 1, fp);   // 从学生文件中读取一个学生记录
                }
            }
            system("cls");
            if (find) {    // 如果找到了，则显示该学生信息
                // 在屏幕上显示该学生记录
                printf("\n\n===================================================");
                printf("\n num :     %-s", t.num);
                printf("\n name :    %-s", t.name);
                printf("\n sex :     %-c", t.sex);
                printf("\n birthday: %d-%d-%d", t.birthday.year, t.birthday.month, t.birthday.day);
                printf("\n phone :   %-s", t.phone);
                printf("\n counts :  %d", t.counts);
                printf("\n average : %.2f", t.aver);
                printf("\n==================================================");
            } else { system("cls");    printf("\n\n\t\tNot find record"); }
            do {
                printf("\n\nCountinue?(y/n): ");
                gets(ch);
            } while (!(ch[0]=='y' || ch[0]=='n' || ch[0]=='Y' || ch[0]=='N'));
            if (ch[0]=='y' || ch[0]=='Y') goto F1;    // 实际上是构成循环
            else fclose(fp);
            break;
        }
        case '2': {
            printf("\n\n\t\tBuilding...... ");
            system("pause");
            // 按学号查找学生基本信息
            int find, flag = 0, len = 0, start, end, mid;    char ch[30], coursenum[10];    FILE* fp, * fpIdx;
            CourseTab t;      // 定义学生表的结构体变量t
            CourseIdxTab idx[100];     // 定义学生索引表的结构体数组idx[100]
            if ((fp = fopen("8888COUR.dat", "rb")) == 0) {    // 由于\用于转义字符，因此\\才表示\
                                printf("\n\nCannot open STUDENT data file!\n");
                system("pause"); break;
            }
            if ((fpIdx = fopen("8888COUR.idx", "rb")) != 0) {
                // 如果存在学生索引文件，则将它读入学生索引结构体数组idx中
                flag = 1;
                fread(&idx[len], sizeof(CourseIdxTab), 1, fpIdx);   // 从学生索引文件中读取一个索引项
                while (!feof(fpIdx)) {    // 将学生索引文件中的索引项依次读入学生索引结构体数组idx中
                    len++;    // 学生索引文件中索引项的个数
                    fread(&idx[len], sizeof(CourseIdxTab), 1, fpIdx);   // 从学生索引文件中读取一个索引项
                }
            }
        F2: printf("\n\nPlease input Course's coursenum:  ");
            gets(coursenum);    // 输入需修改学生记录的学号到字符数组num
            find = 0;
            if (flag) {   // 存在学生索引文件时，则在学生索引文件中进行折半查找——利用索引文件可加快查找速度
                start = 0; end = len - 1;  // 在学生索引结构体数组idx中折半查找索引码值为num的索引项
                while (start <= end) {
                    mid = (start + end) / 2;
                    if (strcmp(idx[mid].coursenum, coursenum) < 0)
                        start = mid + 1;    // 往右继续折半查找
                    else if (strcmp(idx[mid].coursenum, coursenum) > 0)
                        end = mid - 1;    // 往左继续折半查找
                    else break;         // 找到了待查找学生记录的索引项(第m个索引项)，结束查找
                }
                if (start <= end) {  // 折半查找成功，该学生记录在学生文件中的位移量是idx[mid].offset
                    find = 1;
                    fseek(fp, idx[mid].offset, SEEK_SET);    // 在学生文件中定位待查找的学生记录
                    fread(&t, sizeof(CourseTab), 1, fp);   // 从学生文件中读取一个学生记录
                }
                // 说明：也可以直接针对学生索引文件进行折半查找
            }
            else {    // 不存在学生索引文件时，则在学生文件中进行顺序扫描查找
                rewind(fp);    // 复位到学生文件头
                fread(&t, sizeof(CourseTab), 1, fp);   // 从学生文件中读取一个学生记录
                while (!feof(fp)) {    // 在学生文件中顺序查找学号num的学生记录，找到后再显示
                    if (strcmp(t.coursenum, coursenum) == 0) {   // 如果在学生文件中找到了给定学号num的学生记录
                        find = 1;    break;     // 找到了，则结束顺序查找
                    }
                    fread(&t, sizeof(CourseTab), 1, fp);   // 从学生文件中读取一个学生记录
                }
            }
            system("cls");
            if (find) {    // 如果找到了，则显示该学生信息
                // 在屏幕上显示该学生记录
                printf("\n\n===================================================");
                printf("\n num :     %-s", t.coursenum);
                printf("\n name :    %-s", t.coursename);
                printf("\n credit: %d", t.credit);
                printf("\n coursehour: %d", t.coursehour);
                printf("\n teachername :   %-s", t.teachername);
                printf("\n==================================================");
            }
            else { system("cls");    printf("\n\n\t\tNot find record"); }
            do {
                printf("\n\nCountinue?(y/n): ");
                gets(ch);
            } while (!(ch[0] == 'y' || ch[0] == 'n' || ch[0] == 'Y' || ch[0] == 'N'));
            if (ch[0] == 'y' || ch[0] == 'Y') goto F2;    // 实际上是构成循环
            else fclose(fp);
            break;
        }
        case '3': {
            printf("\n\n\t\tBuilding...... ");
            system("pause");
            int find1, find2, find3, repeat;    long pos1, pos2, pos3;    char ch[30], num[10], coursenum[10];    FILE* fp1, * fp2, * fp3;
            StudentTab bt;      // 定义学生表的结构体变量bt
            CourseTab ct;      // 定义课程表的结构体变量ct
            ScoreTab st;       // 定义成绩表的结构体变量st
            if ((fp1 = fopen("8888STUD.dat", "rb")) == 0) {
                printf("\n\nCannot open STUDENT data file!\n");
                system("pause");
                break;
            }
            if ((fp2 = fopen("8888COUR.dat", "rb")) == 0) {
                printf("\n\nCannot open COURSE data file!\n");
                fclose(fp1);
                system("pause");
                break;
            }
            if ((fp3 = fopen("8888SCOR.dat", "rb")) == 0) {
                printf("\n\nCannot open SCORE data file!\n");
                fclose(fp1);    fclose(fp2);
                system("pause");
                break;
            }
        F3: system("cls");
            printf("\n\t\tPlease input Student's num:  ");
            gets(num);    // 输入需修改学生记录的学号到字符数组num
            printf("\n\t\tPlease input Course's coursenum:  ");
            gets(coursenum);
            find1 = 0;
            rewind(fp1);    // 复位到学生文件头
            pos1 = ftell(fp1);  // 保留要读取的学生记录在学生文件中的位移量，以便重新定位该记录进行更新
            fread(&bt, sizeof(StudentTab), 1, fp1);   // 从学生文件中读取一个学生记录
            while (!feof(fp1)) {  // 需要在学生文件中找到学号num的学生记录，找到后再进行修改
                if (strcmp(bt.num, num) == 0) {
                    // 如果读取的学生记录是给定学号num的学生记录，即找到了需要修改的学生记录
                    find1 = 1;    break;    // 结束查找
                }
                pos1 = ftell(fp1);  // 保留要读取的学生记录在学生文件中的位移量，以便重新定位该记录进行更新
                fread(&bt, sizeof(StudentTab), 1, fp1);   // 从学生文件中读取一个学生记录
            }
            find2 = 0;
            rewind(fp2);    // 复位到学生文件头
            pos2 = ftell(fp2);  // 保留要读取的学生记录在学生文件中的位移量，以便重新定位该记录进行更新
            fread(&ct, sizeof(CourseTab), 1, fp2);   // 从学生文件中读取一个学生记录
            while (!feof(fp2)) {  // 需要在学生文件中找到学号num的学生记录，找到后再进行修改
                if (strcmp(ct.coursenum, coursenum) == 0) {
                    // 如果读取的学生记录是给定学号num的学生记录，即找到了需要修改的学生记录
                    find2 = 1;    break;    // 结束查找
                }
                pos2 = ftell(fp2);  // 保留要读取的学生记录在学生文件中的位移量，以便重新定位该记录进行更新
                fread(&ct, sizeof(CourseTab), 1, fp2);   // 从学生文件中读取一个学生记录
            }
            find3 = 0;
            rewind(fp3);    // 复位到学生文件头
            pos3 = ftell(fp3);  // 保留要读取的学生记录在学生文件中的位移量，以便重新定位该记录进行更新
            fread(&st, sizeof(ScoreTab), 1, fp3);   // 从学生文件中读取一个学生记录
            while (!feof(fp3)) {  // 需要在学生文件中找到学号num的学生记录，找到后再进行修改
                if (strcmp(st.coursenum, coursenum) == 0 && strcmp(st.num, num) == 0) {
                    // 如果读取的学生记录是给定学号num的学生记录，即找到了需要修改的学生记录
                    find3 = 1;    break;    // 结束查找
                }
                pos3 = ftell(fp3);  // 保留要读取的学生记录在学生文件中的位移量，以便重新定位该记录进行更新
                fread(&st, sizeof(ScoreTab), 1, fp3);   // 从学生文件中读取一个学生记录
            }
            if (find1 && find2 && find3)
            {
                fseek(fp1, pos1, SEEK_SET);    // 在课程文件中定位正在修改的课程记录
                fseek(fp2, pos2, SEEK_SET);    // 在课程文件中定位正在修改的课程记录
                fseek(fp3, pos3, SEEK_SET);    // 在课程文件中定位正在修改的课程记录
                // 在屏幕上显示该学生记录的原来值
                printf("\n\n==================================================");
                printf("\nnum:%-10s  ", st.num);
                printf("\nname:%-15s  ", bt.name);
                printf("\ncoursenum:%-10s  ", st.coursenum);
                printf("\ncoursename:%-20s  ", ct.coursename);
                printf("\ncredit:%-6d  ", ct.credit);
                printf("\nscore:%-6d", st.score);
                printf("\n==================================================");
            }
            else { system("cls");    printf("\n\n\t\tNot find record"); }
            do {
                printf("\n\nCountinue?(y/n): ");
                gets(ch);
            } while (!(ch[0] == 'y' || ch[0] == 'n' || ch[0] == 'Y' || ch[0] == 'N'));
            if (ch[0] == 'y' || ch[0] == 'Y') goto F3;    // 实际上是构成循环
            else {
                fclose(fp1); fclose(fp2); fclose(fp3);
            }
            break;
        }
    }
}


/*-----------------------------------------------*/
void TabShow() {     /* 表格方式列示*/
    char xz[8];
    system("cls");
    printf("\n\n                    0--return");
    printf("\n\n                    1--student infomation");
    printf("\n\n                    2--course infomation");
    printf("\n\n                    3--student score");
    printf("\n\n                    please choise: (0, 1, 2, 3): ");
    do {
        gets(xz);
    } while (xz[0] != '0' && xz[0] != '1' && xz[0] != '2' && xz[0] != '3');
    switch (xz[0]) {
    case '0': return;
    case '1': {   // 按表格方式列示学生基本信息
        int n = 0, flag;    char ch[30];    FILE* fp, * fpIdx;
        StudentTab t;      // 定义学生表的结构体变量t
        StudentIdxTab tIdx;      // 定义学生索引表的结构体变量tIdx
        if ((fp = fopen("8888STUD.dat", "rb")) == 0) {    // 由于\用于转义字符，因此\\才表示\
                          printf("\n\nCannot open STUDENT data file!\n");
            system("pause");
            break;
        }
        if ((fpIdx = fopen("8888STUD.idx", "rb")) == 0) flag = 0;    // 判断学生文件是否存在索引文件
        else flag = 1;
        if (flag) {  // 选择是否利用索引文件进行逻辑排序显示
            do {
                printf("\n\n\n\t\t Logic sort using index file?(y/n): ");
                gets(ch);
            } while (!(ch[0] == 'y' || ch[0] == 'n' || ch[0] == 'Y' || ch[0] == 'N'));
            if (ch[0] == 'n' || ch[0] == 'N') flag = 0;
        }
        system("cls");
        // 在屏幕上列表显示学生信息，首先显示表头信息
        printf("\nnum         name          sex birthday    phone           counts  aver\n");
        printf("\n===============================================================================\n\n");
        if (flag) {  // 存在学生索引文件时，则按学生索引文件中索引项的顺序进行显示——索引可实现逻辑排序
            fread(&tIdx, sizeof(StudentIdxTab), 1, fpIdx);   // 从学生索引文件中读取一个学生索引项
            while (!feof(fpIdx)) {    // 列表方式按学生索引文件中索引项的顺序逐行显示学生记录
                fseek(fp, tIdx.offset, SEEK_SET);    // 根据索引项中的位移量在学生文件中定位学生记录
                fread(&t, sizeof(StudentTab), 1, fp);   // 从学生文件中读取一个学生记录
                printf("%-10s  ", t.num);
                printf("%-12s  ", t.name);
                printf("%-2c  ", t.sex);
                printf("%4d-%2d-%2d  ", t.birthday.year, t.birthday.month, t.birthday.day);
                printf("%-15s ", t.phone);
                printf("%3d   ", t.counts);
                printf("%6.2f\n", t.aver);
                n++;
                fread(&tIdx, sizeof(StudentIdxTab), 1, fpIdx);   // 从学生索引文件中读取一个学生索引项
                if (n % 20 == 0 || feof(fpIdx)) {    // 换页或列表显示完毕的处理，每页显示20个学生记录
                    // 如果一页已显示了20个学生记录，或学生索引文件中的所有索引项已全部处理完毕
                    printf("\n===============================================================================\n\n");
                    printf("\t\t Press any key to continue. ");
                    _getch();    // 停下来，按任意键继续，让用户看清屏幕上的显示内容
                    system("cls");    // 清屏后重新显示表头信息
                    printf("\nnum         name          sex birthday    phone           counts  aver\n");
                    printf("\n===============================================================================\n\n");
                }
            }
        }
        else {    // 不存在学生索引文件时，则按学生文件中学生记录的顺序进行显示
            fread(&t, sizeof(StudentTab), 1, fp);   // 从学生文件中读取一个学生记录
            while (!feof(fp)) {    // 列表方式逐行显示从学生文件中读取的每一个学生记录
                printf("%-10s  ", t.num);
                printf("%-12s  ", t.name);
                printf("%-2c  ", t.sex);
                printf("%4d-%2d-%2d  ", t.birthday.year, t.birthday.month, t.birthday.day);
                printf("%-15s ", t.phone);
                printf("%3d   ", t.counts);
                printf("%6.2f\n", t.aver);
                n++;
                fread(&t, sizeof(StudentTab), 1, fp);   // 从学生文件中读取下一个学生记录
                if (n % 20 == 0 || feof(fp)) {    // 换页或列表显示完毕的处理，每页显示20个学生记录
                    // 如果一页已显示了20个学生记录，或学生文件中的所有学生记录已全部处理完毕
                    printf("\n===============================================================================\n\n");
                    printf("\t\t Press any key to continue. ");
                    _getch();    // 停下来，按任意键继续，让用户看清屏幕上的显示内容
                    system("cls");    // 清屏后重新显示表头信息
                    printf("\nnum         name          sex birthday    phone           counts  aver\n");
                    printf("\n===============================================================================\n\n");
                }
            }
        }
        if (n == 0) { printf("\n\n\t\t Not find record");   _getch(); }
        fclose(fp);
        break;
    }
    case '2': {

        
        // 按表格方式列示学生基本信息
        int n = 0, flag;    char ch[30];    FILE* fp, * fpIdx;
        CourseTab t;      // 定义学生表的结构体变量t
        CourseIdxTab tIdx;      // 定义学生索引表的结构体变量tIdx
        if ((fp = fopen("8888COUR.dat", "rb")) == 0) {    // 由于\用于转义字符，因此\\才表示\
                                      printf("\n\nCannot open STUDENT data file!\n");
            system("pause");
            break;
        }
        if ((fpIdx = fopen("8888COUR.idx", "rb")) == 0) flag = 0;    // 判断学生文件是否存在索引文件
        else flag = 1;
        if (flag) {  // 选择是否利用索引文件进行逻辑排序显示
            do {
                printf("\n\n\n\t\t Logic sort using index file?(y/n): ");
                gets(ch);
            } while (!(ch[0] == 'y' || ch[0] == 'n' || ch[0] == 'Y' || ch[0] == 'N'));
            if (ch[0] == 'n' || ch[0] == 'N') flag = 0;
        }
        system("cls");
        // 在屏幕上列表显示学生信息，首先显示表头信息
        printf("\ncoursenum       coursename             credit    coursehour    teachername           \n");
        printf("\n===============================================================================\n\n");
        if (flag) {  // 存在学生索引文件时，则按学生索引文件中索引项的顺序进行显示——索引可实现逻辑排序
            fread(&tIdx, sizeof(CourseIdxTab), 1, fpIdx);   // 从学生索引文件中读取一个学生索引项
            while (!feof(fpIdx)) {    // 列表方式按学生索引文件中索引项的顺序逐行显示学生记录
                fseek(fp, tIdx.offset, SEEK_SET);    // 根据索引项中的位移量在学生文件中定位学生记录
                fread(&t, sizeof(CourseTab), 1, fp);   // 从学生文件中读取一个学生记录
                printf("%-10s\t", t.coursenum);
                printf("%-20s\t", t.coursename);
                printf("%d\t   ", t.credit);
                printf("%d\t\t", t.coursehour);
                printf("%-12s\n", t.teachername);
                n++;
                fread(&tIdx, sizeof(CourseIdxTab), 1, fpIdx);   // 从学生索引文件中读取一个学生索引项
                if (n % 20 == 0 || feof(fpIdx)) {    // 换页或列表显示完毕的处理，每页显示20个学生记录
                    // 如果一页已显示了20个学生记录，或学生索引文件中的所有索引项已全部处理完毕
                    printf("\n===============================================================================\n\n");
                    printf("\t\t Press any key to continue. ");
                    _getch();    // 停下来，按任意键继续，让用户看清屏幕上的显示内容
                    system("cls");    // 清屏后重新显示表头信息
                    printf("\ncoursenum       coursename             credit    coursehour    teachername           \n");
                    printf("\n===============================================================================\n\n");
                }
            }
        }
        else {    // 不存在学生索引文件时，则按学生文件中学生记录的顺序进行显示
            fread(&t, sizeof(CourseTab), 1, fp);   // 从学生文件中读取一个学生记录
            while (!feof(fp)) {    // 列表方式逐行显示从学生文件中读取的每一个学生记录
                printf("%-10s\t", t.coursenum);
                printf("%-20s\t", t.coursename);
                printf("%d\t   ", t.credit);
                printf("%d\t\t", t.coursehour);
                printf("%-12s\n", t.teachername);
                n++;
                fread(&t, sizeof(CourseTab), 1, fp);   // 从学生文件中读取下一个学生记录
                if (n % 20 == 0 || feof(fp)) {    // 换页或列表显示完毕的处理，每页显示20个学生记录
                    // 如果一页已显示了20个学生记录，或学生文件中的所有学生记录已全部处理完毕
                    printf("\n===============================================================================\n\n");
                    printf("\t\t Press any key to continue. ");
                    _getch();    // 停下来，按任意键继续，让用户看清屏幕上的显示内容
                    system("cls");    // 清屏后重新显示表头信息
                    printf("\ncoursenum       coursename             credit    coursehour    teachername           \n");
                    printf("\n===============================================================================\n\n");
                }
            }
        }
        if (n == 0) { printf("\n\n\t\t Not find record");   _getch(); }
        fclose(fp);
        break;
    }
    case '3': {
        int n = 0;    char ch[30];    FILE* fp1, * fp2, * fp3;
        StudentTab bt;      // 定义学生表的结构体变量bt
        CourseTab ct;      // 定义课程表的结构体变量ct
        ScoreTab st;       // 定义成绩表的结构体变量st
        if ((fp1 = fopen("8888STUD.dat", "rb")) == 0) {
            printf("\n\nCannot open STUDENT data file!\n");
            system("pause");
            break;
        }
        if ((fp2 = fopen("8888COUR.dat", "rb")) == 0) {
            printf("\n\nCannot open COURSE data file!\n");
            fclose(fp1);
            system("pause");
            break;
        }
        if ((fp3 = fopen("8888SCOR.dat", "rb")) == 0) {
            printf("\n\nCannot open SCORE data file!\n");
            fclose(fp1);    fclose(fp2);
            system("pause");
            break;
        }
        system("cls");
        // 在屏幕上列表显示成绩信息，首先显示表头信息
        printf("\nnum         name          courseNum   courseName            credit    score\n");
        printf("\n===============================================================================\n\n");

        
        fread(&st, sizeof(ScoreTab), 1, fp3);   // 从成绩文件中读取一个成绩记录
        while (!feof(fp3)) {    // 列表方式逐行显示从成绩文件中读取的每一个成绩记录
            printf("%-10s  ", st.num);
            rewind(fp1);    // 复位到学生文件头
            fread(&bt, sizeof(StudentTab), 1, fp1);    // 从学生文件中读取一个学生记录
            while (!feof(fp1)) {  // 在学生文件中定位学号为st.num的学生记录，以获取该学生的姓名、性别
                if (strcmp(bt.num, st.num) == 0)    // 如果在学生文件中找到了学号为st.num的学生记录
                    break;    // 跳出循环，结束查找
                fread(&bt, sizeof(StudentTab), 1, fp1);    // 从学生文件中读取一个学生记录
            }
            printf("%-12s  ", bt.name);
            printf("%-10s  ", st.coursenum);
            rewind(fp2);    // 复位到课程文件头
            fread(&ct, sizeof(CourseTab), 1, fp2);    // 从课程文件中读取一个课程记录
            while (!feof(fp2)) {  // 在课程文件中定位课程代码为st.coursenum的记录，以获取该课程的名称、学分
                if (strcmp(ct.coursenum, st.coursenum) == 0)  //如果在课程文件中找到了课程代码为st.coursenum的记录
                    break;    // 跳出循环，结束查找
                fread(&ct, sizeof(CourseTab), 1, fp2);    // 从课程文件中读取一个课程记录
            }
            printf("%-20s  ", ct.coursename);
            printf("%3d     ", ct.credit);
            printf("%3d\n", st.score);
            n++;
            fread(&st, sizeof(ScoreTab), 1, fp3);   // 从成绩文件中读取一个成绩记录
            if (n % 20 == 0 || feof(fp3)) {    // 换页或列表显示完毕的处理，每页显示20个成绩记录
                printf("\n===============================================================================\n\n");
                printf("\n\n\t\t Press any key to continue. ");
                _getch();    // 停下来，按任意键继续，让用户看屏幕上的显示内容
                system("cls");    // 清屏后重新显示表头信息
                printf("\nnum         name          courseNum   courseName            credit  score\n");
                printf("\n===============================================================================\n\n");
            }
        }
        if (n == 0) {
            printf("\n\n\t\t Not find record\n");
            system("pause");
        }
        fclose(fp1);    fclose(fp2);    fclose(fp3);
        break;
    }
    }
}


/*-----------------------------------------------*/
void StatRepo(void) {
    char xz[8];
    system("cls");
    printf("\n\n                    0--return");
    printf("\n\n                    1--report by student");
    printf("\n\n                    2--report by course");
    printf("\n\n                    please choise: (0, 1, 2): ");
    do {
        gets(xz);
    } while (xz[0]!='0' && xz[0]!='1' && xz[0]!='2');
    system("cls");
    switch (xz[0]) {
        case '0': return;    // 返回主菜单
        case '1': {   // 按学生产生所选课程情况报表
            int n=0, count, creditSum;    float scoreSum,aver;    char ch[30];    FILE *fp1, *fp2, *fp3;
            StudentTab bt;      // 定义学生表的结构体变量bt
            CourseTab ct;      // 定义课程表的结构体变量ct
            ScoreTab st;       // 定义成绩表的结构体变量st
	    if ((fp1=fopen("8888STUD.dat", "rb"))==0) {    // 由于\用于转义字符，因此\\才表示\
                printf("\n\nCannot open STUDENT data file!\n");
                system("pause");
                break;
            }
	    if ((fp2=fopen("8888COUR.dat", "rb"))==0) {
                printf("\n\nCannot open COURSE data file!\n");
                fclose(fp1);    break;
            }
	    if ((fp3=fopen("8888SCOR.dat", "rb"))==0) {
                printf("\n\nCannot open SCORE data file!\n");

                fclose(fp1);    fclose(fp2);
                system("pause");break;
            }
            // 在屏幕上显示列表显示学生成绩表
            fread(&bt, sizeof(StudentTab), 1, fp1);   // 从学生文件中读取一个学生记录
            if (feof(fp1)) { printf("\n\n\t\t Not find student record");   _getch(); }
            while (!feof(fp1)) {  // 依次处理学生文件中的每一个学生记录
                system("cls");    // 清屏后显示报表表头信息
                printf("\nStudent's Num: %-10s    Name: %-12s    sex: %c\n", bt.num, bt.name, bt.sex);
                printf("\n===============================================================================\n");
                printf("\n               courseNum   courseName            credit  score\n");
                printf("\n          ---------------------------------------------------------\n\n");
                count=0;    creditSum=0;    scoreSum=0;
                rewind(fp3);    // 复位到成绩文件头
                fread(&st, sizeof(ScoreTab), 1, fp3);    // 从成绩文件中读取一个成绩记录
                while (!feof(fp3)) {  // 在成绩文件中依次查找bt.num学生的所有选课记录
                    if (strcmp(bt.num, st.num)==0) {  // 如果在成绩文件中找到了bt.num学生的一个选课记录，则输出
                        printf("               %-10s  ", st.coursenum);
                        rewind(fp2);    // 复位到课程文件头
                        fread(&ct, sizeof(CourseTab), 1, fp2);    // 在课程文件中读取一个课程记录
                        while (!feof(fp2)) {  // 在课程表中查找st.coursenum课程的课程名和学分
                            if (strcmp(ct.coursenum, st.coursenum)==0)
                                break;   // 只要找到了st.coursenum课程的记录，则结束查找。这是因为课程代码唯一
                            fread(&ct, sizeof(CourseTab), 1, fp2);    // 在课程文件中读取一个课程记录
                        }
                        printf("%-20s  ", ct.coursename);
                        printf("%3d     ", ct.credit);
                        printf("%3d\n", st.score);
                        count++;    // 课程门数记数
                        if (st.score>=60) {    // 对于及格了的课程，统计获得的学分，并计算加权成绩和
                            creditSum+=ct.credit;  scoreSum+=st.score*ct.credit;  // 统计汇总
                        }
                        n++;
                        if (n%20==0) {    //  换页处理。假设一页显示20个成绩记录
                            printf("\n          ---------------------------------------------------------\n\n");
                            do {
                                printf("\n\t\t Countinue?(y/n): ");
                                gets(ch);
                            } while (!(ch[0]=='y'||ch[0]=='n'||ch[0]=='Y'||ch[0]=='N'||strlen(ch)==0));
                            if (ch[0]=='n' || ch[0]=='N') {
                                fclose(fp1);    fclose(fp2);    fclose(fp3);
                                return;
                            }
                            system("cls");    // 清屏后重新显示报表的表头信息
                            printf("\nStudent's Num: %-10s    Name: %-12s\n", bt.num, bt.name);
                            printf("\n===============================================================================\n");
                            printf("\n               courseNum   courseName            credit  score\n");
                            printf("\n          ---------------------------------------------------------\n\n");
                        }
                    }
                    fread(&st, sizeof(ScoreTab), 1, fp3);   // 从成绩文件中读取下一个成绩记录
                    if (feof(fp3)) {    // 如果bt.num学生的所有选课记录处理完毕，则显示该学生相关的统计信息
                        printf("\n          ---------------------------------------------------------\n\n");
                        printf("               %-10s  ", "Total");
                        printf("Numbers: %-2d           %3d    ", count, creditSum);
                        if (creditSum!=0) aver=scoreSum/creditSum;    // 注意：分母不能为0
                        else aver=0.0;
                        printf("%6.2f\n", aver);
                        printf("\n          ---------------------------------------------------------\n\n");
                        do {
                            printf("\n\t\t Countinue?(y/n): ");
                            gets(ch);
                        } while (!(ch[0]=='y' || ch[0]=='n' || ch[0]=='Y' || ch[0]=='N' || strlen(ch)==0));
                        if (ch[0]=='n' || ch[0]=='N') {
                            fclose(fp1);    fclose(fp2);    fclose(fp3);
                            return;
                        }
                    }
                }
                fread(&bt, sizeof(StudentTab), 1, fp1);   // 从学生文件中读取下一个学生记录
                n=0;
            }
            fclose(fp1);    fclose(fp2);    fclose(fp3);
            break;
        }
        case '2': {   // 按课程产生学生修读情况报表
            printf("\n\nBuilding......");
            system("pause");
            system("cls");
            int n = 0, count, creditSum;    float scoreSum, aver;    char ch[30];    FILE* fp1, * fp2, * fp3;
            StudentTab bt;      // 定义学生表的结构体变量bt
            CourseTab ct;      // 定义课程表的结构体变量ct
            ScoreTab st;       // 定义成绩表的结构体变量st
            if ((fp1 = fopen("8888STUD.dat", "rb")) == 0) {    // 由于\用于转义字符，因此\\才表示\
                                printf("\n\nCannot open STUDENT data file!\n");
                system("pause");
                break;
            }
            if ((fp2 = fopen("8888COUR.dat", "rb")) == 0) {
                printf("\n\nCannot open COURSE data file!\n");
                fclose(fp1);    break;
            }
            if ((fp3 = fopen("8888SCOR.dat", "rb")) == 0) {
                printf("\n\nCannot open SCORE data file!\n");

                fclose(fp1);    fclose(fp2);
                system("pause"); break;
            }
            // 在屏幕上显示列表显示学生成绩表
            fread(&ct, sizeof(CourseTab), 1, fp2);   // 从学生文件中读取一个学生记录
            if (feof(fp2)) { printf("\n\n\t\t Not find course record");   _getch(); }
            while (!feof(fp2)) {  // 依次处理学生文件中的每一个学生记录
                system("cls");    // 清屏后显示报表表头信息
                printf("\nCourse's courseNum: %-10s    courseName: %-20s    credit: %d\n", ct.coursenum, ct.coursename, ct.credit);
                printf("\n===============================================================================\n");
                printf("\n           Num         Name             sex    score\n");
                printf("\n          ---------------------------------------------------------\n\n");
                count = 0;    creditSum = 0;    scoreSum = 0;
                rewind(fp3);    // 复位到成绩文件头
                fread(&st, sizeof(ScoreTab), 1, fp3);    // 从成绩文件中读取一个成绩记录
                while (!feof(fp3)) {  // 在成绩文件中依次查找bt.num学生的所有选课记录
                    if (strcmp(ct.coursenum, st.coursenum) == 0) {  // 如果在成绩文件中找到了bt.num学生的一个选课记录，则输出
                        printf("            %-10s  ", st.num);
                        rewind(fp1);    // 复位到课程文件头
                        fread(&bt, sizeof(StudentTab), 1, fp1);    // 在课程文件中读取一个课程记录
                        while (!feof(fp1)) {  // 在课程表中查找st.coursenum课程的课程名和学分
                            if (strcmp(bt.num, st.num) == 0)
                                break;   // 只要找到了st.coursenum课程的记录，则结束查找。这是因为课程代码唯一
                            fread(&bt, sizeof(StudentTab), 1, fp1);    // 在课程文件中读取一个课程记录
                        }
                        printf("%-15s  ", bt.name);
                        printf("%c     ", bt.sex);
                        printf("%3d\n", st.score);
                        count++;    // 课程门数记数
                        if (st.score >= 60) {    // 对于及格了的课程，统计获得的学分，并计算加权成绩和
                            creditSum += ct.credit;  scoreSum += st.score * ct.credit;  // 统计汇总
                        }
                        n++;
                        if (n % 20 == 0) {    //  换页处理。假设一页显示20个成绩记录
                            printf("\n          ---------------------------------------------------------\n\n");
                            do {
                                printf("\n\t\t Countinue?(y/n): ");
                                gets(ch);
                            } while (!(ch[0] == 'y' || ch[0] == 'n' || ch[0] == 'Y' || ch[0] == 'N' || strlen(ch) == 0));
                            if (ch[0] == 'n' || ch[0] == 'N') {
                                fclose(fp1);    fclose(fp2);    fclose(fp3);
                                return;
                            }
                            system("cls");    // 清屏后重新显示报表的表头信息
                            printf("\nCourse's courseNum: %-10s    courseName: %-20s    credit: %d\n", ct.coursenum, ct.coursename, ct.credit);
                            printf("\n===============================================================================\n");
                            printf("\n           Num         Name             sex    score\n");
                            printf("\n          ---------------------------------------------------------\n\n");
                        }
                    }
                    fread(&st, sizeof(ScoreTab), 1, fp3);   // 从成绩文件中读取下一个成绩记录
                    if (feof(fp3)) {    // 如果bt.num学生的所有选课记录处理完毕，则显示该学生相关的统计信息
                        printf("\n          ---------------------------------------------------------\n\n");
                        printf("               %-10s  ", "Total");
                        printf("Numbers: %-2d              ", count);
                        if (count != 0) aver = scoreSum / count;    // 注意：分母不能为0
                        else aver = 0.0;
                        printf("Average Score:%6.2f\n", aver);
                        printf("\n          ---------------------------------------------------------\n\n");
                        do {
                            printf("\n\t\t Countinue?(y/n): ");
                            gets(ch);
                        } while (!(ch[0] == 'y' || ch[0] == 'n' || ch[0] == 'Y' || ch[0] == 'N' || strlen(ch) == 0));
                        if (ch[0] == 'n' || ch[0] == 'N') {
                            fclose(fp1);    fclose(fp2);    fclose(fp3);
                            return;
                        }
                    }
                }
                fread(&ct, sizeof(CourseTab), 1, fp2);   // 从学生文件中读取下一个学生记录
                n = 0;
            }
            fclose(fp1);    fclose(fp2);    fclose(fp3);
            break;
        }
    }
}


/*-----------------------------------------------*/
void AutoComp(void) {    // 自动计算每一个学生所选修课程的门数和加权平均成绩
    char ch[10];   long pos;    int count, creditSum;    float scoreSum;
    FILE* fp1, * fp2, * fp3;
    StudentTab bt;      // 定义学生表的结构体变量bt
    CourseTab ct;      // 定义课程表的结构体变量ct
    ScoreTab st;       // 定义成绩表的结构体变量st
    if ((fp1 = fopen("8888STUD.dat", "r+b")) == 0) {    // 由于\用于转义字符，因此\\才表示\
                printf("\n\nCannot open STUDENT data file!\n");
        system("pause");
        return;
    }
    if ((fp2 = fopen("8888COUR.dat", "rb")) == 0) {
        printf("\n\nCannot open COURSE data file!\n");
        fclose(fp1);
        system("pause");
        return;
    }
    if ((fp3 = fopen("8888SCOR.dat", "rb")) == 0) {
        printf("\n\nCannot open SCORE data file!\n");
        fclose(fp1);    fclose(fp2);
        system("pause");
        return;
    }
    system("cls");
    printf("\n\n\t\tAuto computing, Please waiting......");
    pos = ftell(fp1);  // 保留要读取的学生记录在学生文件中的位移量，以便重新定位该记录进行更新
    fread(&bt, sizeof(StudentTab), 1, fp1);    // 从学生文件中读取一个学生记录
    while (!feof(fp1)) 
    {  // 依次计算学生文件中每一个学生记录的已选修课程门数、加权平均成绩
        count = 0;    creditSum = 0;    scoreSum = 0;
        rewind(fp3);    // 复位到成绩文件头
        fread(&st, sizeof(ScoreTab), 1, fp3);    // 从成绩文件中读取一个成绩记录
        while (!feof(fp3)) {  // 在成绩文件中查找bt.num学生选修的所有课程的成绩记录
            // 请在此处补充代码计算每个学生的已修学分以及已获学分课程加权平均分2023.7.6
            if (strcmp(bt.num, st.num) == 0)
            {
                count++;
                if (st.score > 60)
                {
                    rewind(fp2);
                    fread(&ct, sizeof(CourseTab), 1, fp2);
                    while (!feof(fp2))
                    {
                        if (strcmp(ct.coursenum, st.coursenum) == 0)
                        {
                            creditSum += ct.credit;
                            scoreSum += st.score * ct.credit;
                            break;
                        }
                        fread(&ct, sizeof(CourseTab), 1, fp2);
                    }
                }
            }
            fread(&st, sizeof(ScoreTab), 1, fp3);    // 从成绩文件中读取一个成绩记录
        }
    bt.counts = count;    // 用计算得到的汇总值更新学生结构体变量bt的对应成员值
    if (creditSum != 0) bt.aver = scoreSum / creditSum;    // 注意：分母不能为0
    else bt.aver = 0.0;
    fseek(fp1, pos, SEEK_SET);    // 在学生文件中定位正在进行汇总计算的学生记录
    fwrite(&bt, sizeof(StudentTab), 1, fp1);     // 用学生结构体变量bt更新学生文件中已定位的学生记录内容
    pos = pos + sizeof(StudentTab);  // 计算下一个待处理学生记录的位移量(即当前记录的下一个记录的位移量)
    fseek(fp1, pos, SEEK_SET);    // 在学生文件中定位下一个待处理的学生记录
    fread(&bt, sizeof(StudentTab), 1, fp1);    // 从学生文件中读取一个学生记录
    }
    fclose(fp1);    fclose(fp2);    fclose(fp3);
    system("cls");
    printf("\n\n\t\tAuto computation is over. ");
    _getch();
}


/*-----------------------------------------------*/
void Sort(void) {
    char xz[8];
    system("cls");
    printf("\n\n      0--return");
    printf("\n\n      1--student table on student' num");
    printf("\n\n      2--course table on course' num");
    printf("\n\n      3--score table on first student' num and next course' num");
    printf("\n\n      4--score table on first course' num and next student' num");
    printf("\n\n      please choise: (0, 1, 2, 3, 4): ");
    do {
        gets(xz);
    } while (xz[0]!='0' && xz[0]!='1' && xz[0]!='2' && xz[0]!='3' && xz[0]!='4');
    system("cls");
    switch(xz[0]){
        case '0': return;
        case '1': {   // 学生表按学号升序排序
            int count=0, i, j, post;    FILE *fp;
            // 定义学生表的结构体数组stud[100], 结构体指针变量p和结构体指针数组pst[100]
            StudentTab *p, stud[100], *pst[100];
	    if ((fp=fopen("8888STUD.dat", "rb"))==0) {    // 由于\用于转义字符，因此\\才表示\
                printf("\n\nCannot open STUDENT data file!\n");
                system("pause");
                break;
            }
            // 将学生文件中的记录逐一读入数组stud[100]中，并统计学生记录数count
            fread(&stud[count], sizeof(StudentTab), 1, fp);   // 从学生文件中读取一个学生记录
            pst[count]=stud;    // 使指针数组元素pst[count]指向学生结构体数组元素stud[count]
            while (!feof(fp)) {    // 依次处理学生文件中的每一个学生记录
                count++;
                fread(&stud[count], sizeof(StudentTab), 1, fp);   // 从学生文件中读取下一个学生记录
                // 将学生文件中的记录逐一读入数组stud[100]中，并统计学生记录数count
                pst[count]=stud+count;    // 使指针数组元素pst[count]指向学生结构体数组元素stud[count]
            }
            for (i=0; i<count-1; i++) {      // 用选择法通过指针数组对结构体数组按学号进行升序排序
                post=i;
                for (j=i+1; j<count; j++)
                    if (strcmp(pst[j]->num, pst[post]->num)<0) post=j;
                if (post!=i) {        // 交换指针数组元素的指向
                    p=pst[i]; pst[i]=pst[post]; pst[post]=p;
                }
            }
            fclose(fp);
	    if ((fp=fopen("8888STUD.dat", "w+b"))==0) {
                printf("\n\nCannot open STUDENT data file!\n");
                system("pause");
                break;
            }
            for (i=0; i<count; i++)       // 将排序后的学生记录逐条写回文件中
                fwrite(pst[i], sizeof(StudentTab), 1, fp);
            fclose(fp);
            system("cls");
            printf("\n\n\t\tThe sort of student table is over. ");
            system("pause");
            break;
        }
        case '2': {   // 课程表按课程代码升序排序
            printf("\n\nBuilding......");
            system("pause");
            system("cls");
            int count = 0, i, j, post;    FILE* fp;
            // 定义学生表的结构体数组stud[100], 结构体指针变量p和结构体指针数组pst[100]
            CourseTab* p, cour[100], * pst[100];
            if ((fp = fopen("8888COUR.dat", "rb")) == 0) {    // 由于\用于转义字符，因此\\才表示\
                                printf("\n\nCannot open STUDENT data file!\n");
                system("pause");
                break;
            }
            // 将学生文件中的记录逐一读入数组stud[100]中，并统计学生记录数count
            fread(&cour[count], sizeof(CourseTab), 1, fp);   // 从学生文件中读取一个学生记录
            pst[count] = cour;    // 使指针数组元素pst[count]指向学生结构体数组元素stud[count]
            while (!feof(fp)) {    // 依次处理学生文件中的每一个学生记录
                count++;
                fread(&cour[count], sizeof(CourseTab), 1, fp);   // 从学生文件中读取下一个学生记录
                // 将学生文件中的记录逐一读入数组stud[100]中，并统计学生记录数count
                pst[count] = cour + count;    // 使指针数组元素pst[count]指向学生结构体数组元素stud[count]
            }
            for (i = 0; i < count - 1; i++) {      // 用选择法通过指针数组对结构体数组按学号进行升序排序
                post = i;
                for (j = i + 1; j < count; j++)
                    if (strcmp(pst[j]->coursenum, pst[post]->coursenum) < 0) post = j;
                if (post != i) {        // 交换指针数组元素的指向
                    p = pst[i]; pst[i] = pst[post]; pst[post] = p;
                }
            }
            fclose(fp);
            if ((fp = fopen("8888COUR.dat", "w+b")) == 0) {
                printf("\n\nCannot open COURENT data file!\n");
                system("pause");
                break;
            }
            for (i = 0; i < count; i++)       // 将排序后的学生记录逐条写回文件中
                fwrite(pst[i], sizeof(CourseTab), 1, fp);
            fclose(fp);
            system("cls");
            printf("\n\n\t\tThe sort of student table is over. ");
            system("pause");
            break;
        }
        case '3': {   // 成绩表按先学号、后课程代码升序排序
            printf("\n\nBuilding......");
            system("pause");
            system("cls");
            int count = 0, i, j, post;    FILE* fp;
            // 定义学生表的结构体数组stud[100], 结构体指针变量p和结构体指针数组pst[100]
            ScoreTab* p, stud[100], * pst[100];
            if ((fp = fopen("8888SCOR.dat", "rb")) == 0) {    // 由于\用于转义字符，因此\\才表示\
                                printf("\n\nCannot open STUDENT data file!\n");
                system("pause");
                break;
            }
            // 将学生文件中的记录逐一读入数组stud[100]中，并统计学生记录数count
            fread(&stud[count], sizeof(ScoreTab), 1, fp);   // 从学生文件中读取一个学生记录
            pst[count] = stud;    // 使指针数组元素pst[count]指向学生结构体数组元素stud[count]
            while (!feof(fp)) {    // 依次处理学生文件中的每一个学生记录
                count++;
                fread(&stud[count], sizeof(ScoreTab), 1, fp);   // 从学生文件中读取下一个学生记录
                // 将学生文件中的记录逐一读入数组stud[100]中，并统计学生记录数count
                pst[count] = stud + count;    // 使指针数组元素pst[count]指向学生结构体数组元素stud[count]
            }
            for (i = 0; i < count - 1; i++) {      // 用选择法通过指针数组对结构体数组按学号进行升序排序
                post = i;
                for (j = i + 1; j < count; j++) 
                {
                    int cmp = strcmp(pst[j]->num, pst[post]->num);
                    if (cmp < 0 || (cmp == 0 && strcmp(pst[j]->coursenum, pst[post]->coursenum) < 0))
                        post = j;
                }
                if (post != i) {        // 交换指针数组元素的指向
                    p = pst[i]; pst[i] = pst[post]; pst[post] = p;
                }
            }
            fclose(fp);
            if ((fp = fopen("8888SCOR.dat", "w+b")) == 0) {
                printf("\n\nCannot open SCORENT data file!\n");
                system("pause");
                break;
            }
            for (i = 0; i < count; i++)       // 将排序后的学生记录逐条写回文件中
                fwrite(pst[i], sizeof(ScoreTab), 1, fp);
            fclose(fp);
            system("cls");
            printf("\n\n\t\tThe sort of student table is over. ");
            system("pause");
            break;
        }
        case '4': {   // 成绩表按先课程代码、后学号升序排序
            printf("\n\nBuilding......");
            system("pause");
            system("cls");
            int count = 0, i, j, post;    FILE* fp;
            // 定义学生表的结构体数组stud[100], 结构体指针变量p和结构体指针数组pst[100]
            ScoreTab* p, stud[100], * pst[100];
            if ((fp = fopen("8888SCOR.dat", "rb")) == 0) {    // 由于\用于转义字符，因此\\才表示\
                                                printf("\n\nCannot open STUDENT data file!\n");
                system("pause");
                break;
            }
            // 将学生文件中的记录逐一读入数组stud[100]中，并统计学生记录数count
            fread(&stud[count], sizeof(ScoreTab), 1, fp);   // 从学生文件中读取一个学生记录
            pst[count] = stud;    // 使指针数组元素pst[count]指向学生结构体数组元素stud[count]
            while (!feof(fp)) {    // 依次处理学生文件中的每一个学生记录
                count++;
                fread(&stud[count], sizeof(ScoreTab), 1, fp);   // 从学生文件中读取下一个学生记录
                // 将学生文件中的记录逐一读入数组stud[100]中，并统计学生记录数count
                pst[count] = stud + count;    // 使指针数组元素pst[count]指向学生结构体数组元素stud[count]
            }
            for (i = 0; i < count - 1; i++) {      // 用选择法通过指针数组对结构体数组按学号进行升序排序
                post = i;
                for (j = i + 1; j < count; j++)
                {
                    int cmp = strcmp(pst[j]->coursenum, pst[post]->coursenum);
                    if (cmp < 0 || (cmp == 0 && strcmp(pst[j]->num, pst[post]->num) < 0))
                        post = j;
                }
                if (post != i) {        // 交换指针数组元素的指向
                    p = pst[i]; pst[i] = pst[post]; pst[post] = p;
                }
            }
            fclose(fp);
            if ((fp = fopen("8888SCOR.dat", "w+b")) == 0) {
                printf("\n\nCannot open SCORENT data file!\n");
                system("pause");
                break;
            }
            for (i = 0; i < count; i++)       // 将排序后的学生记录逐条写回文件中
                fwrite(pst[i], sizeof(ScoreTab), 1, fp);
            fclose(fp);
            system("cls");
            printf("\n\n\t\tThe sort of student table is over. ");
            system("pause");
            break;
        }
    }
}


/*-----------------------------------------------*/
void BuildIdx(void) {
    char xz[8];
    system("cls");
    printf("\n\n      0--return");
    printf("\n\n      1--Build index on student table by student' num");
    printf("\n\n      2--Build index on course table by course' num");
    printf("\n\n      3--Build index on score table by student' num and course' num");
    printf("\n\n      4--Build index on score table by course' num and student' num");
    printf("\n\n      please choise: (0, 1, 2, 3, 4): ");
    do {
        gets(xz);
    } while (xz[0]!='0' && xz[0]!='1' && xz[0]!='2' && xz[0]!='3' && xz[0]!='4');
    system("cls");
    switch (xz[0]) {
        case '0': return;
        case '1': {   // 学生表按学号建立索引
            int count=0, i, j, post;    FILE *fp, *fpIdx;
            StudentTab t;   // 定义学生表的结构体变量t
            StudentIdxTab p, idx[100];   // 定义学生索引表的结构体变量p和数组idx[100]
	    if ((fp=fopen("8888STUD.dat", "rb"))==0) {    // 由于\用于转义字符，因此\\才表示\
                printf("\n\n\t Cannot open STUDENT data file!\n");
                system("pause");
                break;
            }
	    if ((fpIdx=fopen("8888STUD.idx", "w+b"))==0) {
                printf("\n\n\t Cannot open STUDENT index file!\n");
                fclose(fp);
                system("pause");
                break;
            }
            // 将学生文件中的学生记录的学号(索引项)、位移量逐一读入学生索引表结构体数组idx[100]中
            idx[count].offset=ftell(fp);    // 获取学生文件中当前学生记录的位移量
            fread(&t, sizeof(StudentTab), 1, fp);   // 从学生文件中读取一个学生记录
            strcpy(idx[count].num, t.num);       // 获取学生文件中刚读取学生记录的学号(即索引码)
            while (!feof(fp)) {    // 依次处理学生文件中的每一个学生记录
                count++;
                idx[count].offset=ftell(fp);    // 获取学生文件中当前学生记录的位移量
                fread(&t, sizeof(StudentTab), 1, fp);   // 从学生文件中读取下一个学生记录
                strcpy(idx[count].num, t.num);       // 获取学生文件中刚读取学生记录的学号(即索引码)
            }
            for (i=0; i<count-1; i++) { //用选择法对结构体数组idx按学号进行升序排序, 并将结果写入学生索引文件
                post=i;
                for (j=i+1; j<count; j++)
                    if (strcmp(idx[j].num, idx[post].num)<0) post=j;
                // 目前最小学号的索引项是结构体数组idx中的第post个元素，将它写入学生索引文件中
                fwrite(&idx[post], sizeof(StudentIdxTab), 1, fpIdx);
                if (post!=i) {        // 将结构体数组idx中的第i个元素赋给第post个元素
                    strcpy(idx[post].num, idx[i].num);
                    idx[post].offset=idx[i].offset;
                }
            }
            fwrite(&idx[count-1], sizeof(StudentIdxTab), 1, fpIdx);    // 将最后一个索引项写入学生索引文件
            fclose(fp);    fclose(fpIdx);
            system("cls");
            printf("\n\n\t\tBuilding indext of student table is over. ");
            system("pause");
            break;
        }
        case '2': {   // 课程表按课程代码建立索引
            int count = 0, i, j, post;    FILE* fp, * fpIdx;
            CourseTab t;   // 定义学生表的结构体变量t
            CourseIdxTab p, idx[100];   // 定义学生索引表的结构体变量p和数组idx[100]
            if ((fp = fopen("8888COUR.dat", "rb")) == 0) {    // 由于\用于转义字符，因此\\才表示\
                                printf("\n\n\t Cannot open STUDENT data file!\n");
                system("pause");
                break;
            }
            if ((fpIdx = fopen("8888COUR.idx", "w+b")) == 0) {
                printf("\n\n\t Cannot open COURENT index file!\n");
                fclose(fp);
                system("pause");
                break;
            }
            // 将学生文件中的学生记录的学号(索引项)、位移量逐一读入学生索引表结构体数组idx[100]中
            idx[count].offset = ftell(fp);    // 获取学生文件中当前学生记录的位移量
            fread(&t, sizeof(CourseTab), 1, fp);   // 从学生文件中读取一个学生记录
            strcpy(idx[count].coursenum, t.coursenum);       // 获取学生文件中刚读取学生记录的学号(即索引码)
            while (!feof(fp)) {    // 依次处理学生文件中的每一个学生记录
                count++;
                idx[count].offset = ftell(fp);    // 获取学生文件中当前学生记录的位移量
                fread(&t, sizeof(CourseTab), 1, fp);   // 从学生文件中读取下一个学生记录
                strcpy(idx[count].coursenum, t.coursenum);       // 获取学生文件中刚读取学生记录的学号(即索引码)
            }
            for (i = 0; i < count - 1; i++) { //用选择法对结构体数组idx按学号进行升序排序, 并将结果写入学生索引文件
                post = i;
                for (j = i + 1; j < count; j++)
                    if (strcmp(idx[j].coursenum, idx[post].coursenum) < 0) post = j;
                // 目前最小学号的索引项是结构体数组idx中的第post个元素，将它写入学生索引文件中
                fwrite(&idx[post], sizeof(CourseIdxTab), 1, fpIdx);
                if (post != i) {        // 将结构体数组idx中的第i个元素赋给第post个元素
                    strcpy(idx[post].coursenum, idx[i].coursenum);
                    idx[post].offset = idx[i].offset;
                }
            }
            fwrite(&idx[count - 1], sizeof(CourseIdxTab), 1, fpIdx);    // 将最后一个索引项写入学生索引文件
            fclose(fp);    fclose(fpIdx);
            system("cls");
            printf("\n\n\t\tBuilding indext of student table is over. ");
            system("pause");
            break;
        }
        case '3': {   // 成绩表按先学号、后课程代码建立索引
            int count = 0, i, j, post;    FILE* fp, * fpIdx;
            ScoreTab t;   // 定义学生表的结构体变量t
            ScoreIdxTab p, idx[100];   // 定义学生索引表的结构体变量p和数组idx[100]
            if ((fp = fopen("8888SCOR.dat", "rb")) == 0) {    // 由于\用于转义字符，因此\\才表示\
                                printf("\n\n\t Cannot open STUDENT data file!\n");
                system("pause");
                break;
            }
            if ((fpIdx = fopen("8888SCOR.idx", "w+b")) == 0) {
                printf("\n\n\t Cannot open SCORENT index file!\n");
                fclose(fp);
                system("pause");
                break;
            }
            // 将学生文件中的学生记录的学号(索引项)、位移量逐一读入学生索引表结构体数组idx[100]中
            idx[count].offset = ftell(fp);    // 获取学生文件中当前学生记录的位移量
            fread(&t, sizeof(ScoreTab), 1, fp);   // 从学生文件中读取一个学生记录
            strcpy(idx[count].num1, t.num);       // 获取学生文件中刚读取学生记录的学号(即索引码)
            strcpy(idx[count].num2, t.coursenum);
            while (!feof(fp)) {    // 依次处理学生文件中的每一个学生记录
                count++;
                idx[count].offset = ftell(fp);    // 获取学生文件中当前学生记录的位移量
                fread(&t, sizeof(StudentTab), 1, fp);   // 从学生文件中读取下一个学生记录
                strcpy(idx[count].num1, t.num);       // 获取学生文件中刚读取学生记录的学号(即索引码)
                strcpy(idx[count].num2, t.coursenum);
            }
            for (i = 0; i < count - 1; i++) { //用选择法对结构体数组idx按学号进行升序排序, 并将结果写入学生索引文件
                post = i;
                for (j = i + 1; j < count; j++)
                {
                    int cmp = strcmp(idx[j].num1, idx[post].num1);
                    if (cmp < 0 || (cmp == 0 && strcmp(idx[j].num2, idx[post].num2) < 0)) {
                        post = j;
                    }
                }
                // 目前最小学号的索引项是结构体数组idx中的第post个元素，将它写入学生索引文件中
                fwrite(&idx[post], sizeof(ScoreIdxTab), 1, fpIdx);
                if (post != i) {        // 将结构体数组idx中的第i个元素赋给第post个元素
                    strcpy(idx[post].num1, idx[i].num1);
                    strcpy(idx[post].num2, idx[i].num2);
                    idx[post].offset = idx[i].offset;
                }
            }
            fwrite(&idx[count - 1], sizeof(ScoreIdxTab), 1, fpIdx);    // 将最后一个索引项写入学生索引文件
            fclose(fp);    fclose(fpIdx);
            system("cls");
            printf("\n\n\t\tBuilding indext of student table is over. ");
            system("pause");
            break;
        }
        case '4': {   // 成绩表按先课程代码、后学号建立索引
            int count = 0, i, j, post;    FILE* fp, * fpIdx;
            ScoreTab t;   // 定义学生表的结构体变量t
            ScoreIdxTab p, idx[100];   // 定义学生索引表的结构体变量p和数组idx[100]
            if ((fp = fopen("8888SCOR.dat", "rb")) == 0) {    // 由于\用于转义字符，因此\\才表示\
                                                printf("\n\n\t Cannot open STUDENT data file!\n");
                system("pause");
                break;
            }
            if ((fpIdx = fopen("8888SCOR.idx", "w+b")) == 0) {
                printf("\n\n\t Cannot open SCORENT index file!\n");
                fclose(fp);
                system("pause");
                break;
            }
            // 将学生文件中的学生记录的学号(索引项)、位移量逐一读入学生索引表结构体数组idx[100]中
            idx[count].offset = ftell(fp);    // 获取学生文件中当前学生记录的位移量
            fread(&t, sizeof(ScoreTab), 1, fp);   // 从学生文件中读取一个学生记录
            strcpy(idx[count].num1, t.num);       // 获取学生文件中刚读取学生记录的学号(即索引码)
            strcpy(idx[count].num2, t.coursenum);
            while (!feof(fp)) {    // 依次处理学生文件中的每一个学生记录
                count++;
                idx[count].offset = ftell(fp);    // 获取学生文件中当前学生记录的位移量
                fread(&t, sizeof(StudentTab), 1, fp);   // 从学生文件中读取下一个学生记录
                strcpy(idx[count].num1, t.num);       // 获取学生文件中刚读取学生记录的学号(即索引码)
                strcpy(idx[count].num2, t.coursenum);
            }
            for (i = 0; i < count - 1; i++) { //用选择法对结构体数组idx按学号进行升序排序, 并将结果写入学生索引文件
                post = i;
                for (j = i + 1; j < count; j++)
                {
                    int cmp = strcmp(idx[j].num2, idx[post].num2);
                    if (cmp < 0 || (cmp == 0 && strcmp(idx[j].num1, idx[post].num1) < 0)) {
                        post = j;
                    }
                }
                // 目前最小学号的索引项是结构体数组idx中的第post个元素，将它写入学生索引文件中
                fwrite(&idx[post], sizeof(ScoreIdxTab), 1, fpIdx);
                if (post != i) {        // 将结构体数组idx中的第i个元素赋给第post个元素
                    strcpy(idx[post].num1, idx[i].num1);
                    strcpy(idx[post].num2, idx[i].num2);
                    idx[post].offset = idx[i].offset;
                }
            }
            fwrite(&idx[count - 1], sizeof(ScoreIdxTab), 1, fpIdx);    // 将最后一个索引项写入学生索引文件
            fclose(fp);    fclose(fpIdx);
            system("cls");
            printf("\n\n\t\tBuilding indext of student table is over. ");
            system("pause");
            break;
        }
    }
}

