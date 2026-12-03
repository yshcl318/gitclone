/*#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define STUDENT_COUNT 15
struct student
{
    char id[9];
    int math;
    int english;
    int c;
    int sum;
    int rank;
};
int main()
{
    struct student stud[100];
    struct student s[100];
    FILE*fp;
    if((fp=fopen("D:\\score.txt","w"))==NULL)
    {
        printf("文件无法打开！\n");
        exit(0);
    }
    int i=0,j=0;
    char sum[STUDENT_COUNT];
    do
    {
        printf("请输入学号：");
        scanf("%s",&stud[i].id);
        printf("请输入数学分数：");
        scanf("%d",&stud[i].math);
        printf("请输入英语分数：");

        scanf("%d",&stud[i].english);
        printf("请输入c语言分数：");
        scanf("%d",&stud[i].c);
        stud[i].sum=stud[i].math+stud[i].english+stud[i].c;
    }while(i++<STUDENT_COUNT-1);
    fprintf(fp,"学号\t数学\t英语\tC语言\t总分\n");
    for(i=0;i<STUDENT_COUNT;i++)
    {
        fprintf(fp,"%s\t%d\t%d\t%d\t%d\n",stud[i].id,stud[i].math,stud[i].english,stud[i].c,stud[i].sum);
    }
    fclose(fp);
    for(i=0;i<STUDENT_COUNT;i++)
    {
        strcpy(s[i].id,stud[i].id);
        s[i].sum=stud[i].sum;
    }
    for(j=0;j<STUDENT_COUNT;j++)
    {
        for(i=0;i<STUDENT_COUNT-j;i++)
        {
            if(stud[i].sum<stud[i+1].sum)
            {
                int temp=stud[i].sum;
                stud[i].sum=stud[i+1].sum;
                stud[i+1].sum=temp;
                temp=stud[i].math;
                stud[i].math=stud[i+1].math;
                stud[i+1].math=temp;
                temp=stud[i].english;
                stud[i].english=stud[i+1].english;
                stud[i+1].english=temp;
                temp=stud[i].c;
                stud[i].c=stud[i+1].c;
                stud[i+1].c=temp;
                char temp1[9];
                strcpy(temp1,stud[i].id);
                strcpy(stud[i].id,stud[i+1].id);
                strcpy(stud[i+1].id,temp1);
            }
        }
    }
    printf("学号\t数学\t英语\tC语言\t总分\n");
    for(i=0;i<STUDENT_COUNT;i++)
    {
        printf("%s\t%d\t%d\t%d\t%d\n",stud[i].id,stud[i].math,stud[i].english,stud[i].c,stud[i].sum);
    }
    FILE*fop;
    if((fop=fopen("D:\\newscore.txt","w"))==NULL)
    {
        printf("文件无法打开！\n");
        exit(0);
    }
    for(i=0;i<STUDENT_COUNT;i++)
    {
        stud[i].rank=i+1;
    }
    for(j=0;j<STUDENT_COUNT;j++)
    {
        for(i=0;i<STUDENT_COUNT-j;i++)
        {
            if(stud[i+1].sum==stud[i].sum)
            {
                stud[i+1].rank=stud[i].rank;
            }
        }
    }
    for(j=0;j<STUDENT_COUNT;j++)
    {
        for(i=0;i<STUDENT_COUNT;i++)
        {
            if(strcmp(s[j].id,stud[i].id)==0)
            {
                s[j].rank=stud[i].rank;
            }
        }
    }
    printf("学号\t排名\n");
    for(i=0;i<STUDENT_COUNT;i++)
    {
        printf("%s\t%d\n",s[i].id,s[i].rank);
    }
    fprintf(fop,"学号\t排名\n");
    for(i=0;i<STUDENT_COUNT;i++)
    {
        fprintf(fop,"%s\t%d\n",s[i].id,s[i].rank);
    }
    fclose(fop);
    return 0;
}*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define STUDENT_COUNT 15
struct student
{
    char id[9];
    int math;
    int english;
    int c;
    int sum;
    int rank;
};
int main()
{
    struct student stud[100];
    struct student s[100];
    FILE*fp;
    if((fp=fopen("D:\\score0.rec","wb"))==NULL)
    {
        printf("文件无法打开！\n");
        exit(0);
    }
    int i=0,j=0;
    char sum[STUDENT_COUNT];
    do
    {
        printf("请输入学号：");
        scanf("%s",&stud[i].id);
        printf("请输入数学分数：");
        scanf("%d",&stud[i].math);
        printf("请输入英语分数：");

        scanf("%d",&stud[i].english);
        printf("请输入c语言分数：");
        scanf("%d",&stud[i].c);
        stud[i].sum=stud[i].math+stud[i].english+stud[i].c;
    }while(i++<STUDENT_COUNT-1);
    fprintf(fp,"学号\t数学\t英语\tC语言\t总分\n");
    for(i=0;i<STUDENT_COUNT;i++)
    {
        fwrite(&stud[i],sizeof(stud[i]),1,fp);
    }
    fclose(fp);
    for(i=0;i<STUDENT_COUNT;i++)
    {
        strcpy(s[i].id,stud[i].id);
        s[i].sum=stud[i].sum;
    }
    for(j=0;j<STUDENT_COUNT;j++)
    {
        for(i=0;i<STUDENT_COUNT-j;i++)
        {
            if(stud[i].sum<stud[i+1].sum)
            {
                int temp=stud[i].sum;
                stud[i].sum=stud[i+1].sum;
                stud[i+1].sum=temp;
                temp=stud[i].math;
                stud[i].math=stud[i+1].math;
                stud[i+1].math=temp;
                temp=stud[i].english;
                stud[i].english=stud[i+1].english;
                stud[i+1].english=temp;
                temp=stud[i].c;
                stud[i].c=stud[i+1].c;
                stud[i+1].c=temp;
                char temp1[9];
                strcpy(temp1,stud[i].id);
                strcpy(stud[i].id,stud[i+1].id);
                strcpy(stud[i+1].id,temp1);
            }
        }
    }
    printf("学号\t数学\t英语\tC语言\t总分\n");
    for(i=0;i<STUDENT_COUNT;i++)
    {
        printf("%s\t%d\t%d\t%d\t%d\n",stud[i].id,stud[i].math,stud[i].english,stud[i].c,stud[i].sum);
    }
    FILE*fop;
    if((fop=fopen("D:\\newscore0.rec","wb"))==NULL)
    {
        printf("文件无法打开！\n");
        exit(0);
    }
    for(i=0;i<STUDENT_COUNT;i++)
    {
        stud[i].rank=i+1;
    }
    for(j=0;j<STUDENT_COUNT;j++)
    {
        for(i=0;i<STUDENT_COUNT-j;i++)
        {
            if(stud[i+1].sum==stud[i].sum)
            {
                stud[i+1].rank=stud[i].rank;
            }
        }
    }
    for(j=0;j<STUDENT_COUNT;j++)
    {
        for(i=0;i<STUDENT_COUNT;i++)
        {
            if(strcmp(s[j].id,stud[i].id)==0)
            {
                s[j].rank=stud[i].rank;
                s[j].math=stud[i].math;
                s[j].english=stud[i].english;
                s[j].c=stud[i].c;
                s[j].sum=stud[i].sum;
            }
        }
    }
    printf("学号\t排名\n");
    for(i=0;i<STUDENT_COUNT;i++)
    {
        printf("%s\t%d\n",s[i].id,s[i].rank);
    }
    fprintf(fop,"学号\t数学\t英语\tC语言\t总分\t排名\n");
    for(i=0;i<STUDENT_COUNT;i++)
    {
        fwrite(&s[i],sizeof(s[i]),1,fop);
    }
    fclose(fop);
    return 0;
}

