#define _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include<stdlib.h>
#include "game.h"

void menu()
{
    printf("欢迎来到扫雷游戏!\n");
    printf("1. 开始\n");
    printf("2. 退出\n");
    printf("请开始你的选择: ");
}

void game()
{
    int w, h, mines, radius;// 宽度、高度、雷的数量、爆炸半径
    int x = 0, y = 0, i = 0;// 临时变量
    int lose = 0;
    int unopened = 0;         //未翻开的格子数            

    read_settings(&w, &h, &mines, &radius);

    char* map = (char*)malloc(w * h * sizeof(char));
    char* show = (char*)malloc(w * h * sizeof(char));

    if (!map || !show) {
        printf("失败!\n");
        return;
    }

    InitBoard(map, w, h, mines, radius);// 根据玩家输入的雷的数量和爆炸半径
    InitBoard2(show, w, h, '*');//显示*
    unopened = w * h - mines;        // 需要翻开的所有格子数
    printf("地图:\n");
    DisplayBoard(map, w, h);//显示游戏答案

    while (!lose && unopened > 0)
    {
        // 显示玩家界面（show数组，全是*）
        printf("\n当前棋盘:\n");
        DisplayBoard(show, w, h);

        // 玩家输入坐标揭开格子
        printf("输入坐标 (x,y): ");
        scanf("%d,%d", &x, &y);

        // 检查坐标是否越界
        if (x < 0 || x >= w || y < 0 || y >= h)
        {
            printf("坐标超出范围!\n");
            continue;
        }
        if (show[IDX(x, y, w)] != '*')//检查是否已经翻开过
        {
            printf("已经翻开过了!\n");
            continue;
        }

        // 点到雷 → 游戏结束
        if (map[IDX(x, y, w)] == '9')
        {
            lose = 1;
            printf("\n===== 游戏结束！你踩雷了！=====\n");
            // 显示所有雷
            for (i = 0; i < w * h; i++)
            {
                if (map[i] == '9') show[i] = '9';
            }
            DisplayBoard(show, w, h);
        }
        // 点到数字 → 显示数字
        else
        {
            show[IDX(x, y, w)] = map[IDX(x, y, w)];
            unopened--;

            if (unopened == 0)//如果所有格子都翻开 则 游戏胜利
            {
                printf("\n===== 恭喜你，胜利了！=====\n");
                DisplayBoard(show, w, h);
            }
        }
    }

    free(map);
    free(show);
}

int main()
{
    int input = 0;
    do
    {
        menu();
        scanf_s("%d", &input);
        switch (input)
        {
        case 1:
            game();
            break;
        case 2:
            printf("游戏退出!\n");
            break;
        default:
            printf("输入错误，请重试!\n");
            break;
        }
    } while (input);
    return 0;
}