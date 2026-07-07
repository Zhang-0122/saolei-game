#define _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include "game.h"

#define IDX(x,y,w) ((y)*(w) + (x))

void read_settings(int* w, int* h, int* mines, int* radius) {
    int v, r;
    printf("\n========== 游戏设置 ==========\n");
    do {
        printf("提示：输入图幅宽度 (范围 1-100): ");
        r = scanf("%d", &v);
        while (getchar() != '\n');
        if (r != 1 || v < 1 || v > 100) {
            printf("提示：[错误] 宽度在 1 到 100 之间，请重新输入！\n");
        }
    } while (r != 1 || v < 1 || v > 100);
    *w = v;

    do {
        printf("提示:输入图幅高度 (范围 1-100): ");
        r = scanf("%d", &v);
        while (getchar() != '\n');
        if (r != 1 || v < 1 || v > 100) {
            printf("提示[错误] 高度在 1 到 100 之间，请重新输入！\n");
        }
    } while (r != 1 || v < 1 || v > 100);
    *h = v;

    int maxM = (*w) * (*h) - 1;//最大雷数为总格子数减1
    if (maxM < 1) maxM = 1;//确保最少雷数为1
    do {
        printf("提示：雷数量范围 1-%d: ", maxM);
        r = scanf("%d", &v);
        while (getchar() != '\n');
        if (r != 1 || v < 1 || v > maxM) {
            printf("提示：[错误] 雷数量必须在 1 到 %d 之间，请重新输入！\n", maxM);
        }
    } while (r != 1 || v < 1 || v > maxM);
    *mines = v;

    do {
        printf("提示：爆炸半径范围 0-24: ");
        r = scanf("%d", &v);
        while (getchar() != '\n');
        if (r != 1 || v < 0 || v > 24) {
            printf("提示：[错误] 半径必须在 0 到 24 之间，请重新输入！\n");
        }
    } while (r != 1 || v < 0 || v > 24);
    *radius = v;

    printf("===== 半径说明 =====\n");
    printf("  半径 1 = 周围 8 格\n");
    printf("  半径 max = 5x5 范围 (周围 24 格)\n");
    printf("  半径 0 = 不显示数字\n");
    printf("==============================\n\n");
}

void InitBoard(char* map, int w, int h, int mines, int radius) //radius是爆炸半径 mines是雷的数量
{
    int i;
    for (i = 0; i < w * h; i++) map[i] = '0';
    srand((unsigned int)time(NULL));
    int count = 0;
    while (count < mines)
    {
        int x = rand() % w;
        int y = rand() % h;
        if (map[IDX(x, y, w)] != '9') {
            map[IDX(x, y, w)] = '9';
            count++;
        }
    }
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            if (map[IDX(x, y, w)] == '9') continue;
            int mineCount = 0;
            for (int dy = -radius; dy <= radius; dy++) {
                for (int dx = -radius; dx <= radius; dx++) {
                    if (dx == 0 && dy == 0) continue;
                    int nx = x + dx;
                    int ny = y + dy;
                    if (nx >= 0 && nx < w && ny >= 0 && ny < h) {
                        if (map[IDX(nx, ny, w)] == '9') mineCount++;
                    }
                }
            }
            map[IDX(x, y, w)] = '0' + mineCount;//将数字转换为字符来表示周围雷的数量
        }
    }
}

void InitBoard2(char* board, int w, int h, char set) {
    int i;
    for (i = 0; i < w * h; i++) {
        board[i] = set;
    }
}

void DisplayBoard(char* board, int w, int h) {
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            printf("%c ", board[IDX(x, y, w)]);
        }
        printf("\n");
    }
}