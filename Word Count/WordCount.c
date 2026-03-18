#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

int count_c(FILE* f)
{
    int n = 0;
    while (fgetc(f) != EOF) n++;
    rewind(f);
    return n;
}

int count_w(FILE* f)
{
    int n = 0, flag = 0;
    char c;
    while ((c = fgetc(f)) != EOF)
    {
        if (c == ' ' || c == ',' || c == '\t' || c == '\n')
            flag = 0;
        else if (!flag)
        {
            flag = 1;
            n++;
        }
    }
    return n;
}

int main(int argc, char* argv[])
{
    if (argc != 3)
    {
        printf("格式：WordCount.exe [-c/-w] 文件名\n");
        return 1;
    }

    FILE* f = fopen(argv[2], "r");
    if (!f)
    {
        printf("文件打开失败\n");
        return 1;
    }

    if (!strcmp(argv[1], "-c"))
        printf("字符数：%d\n", count_c(f));
    else if (!strcmp(argv[1], "-w"))
        printf("单词数：%d\n", count_w(f));

    fclose(f);
    return 0;
}