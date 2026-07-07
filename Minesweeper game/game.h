#pragma once
#define SET 1

#define IDX(x,y,w) ((y)*(w) + (x))

void read_settings(int* w, int* h, int* mines, int* radius);
void InitBoard(char* map, int w, int h, int mines, int radius);
void InitBoard2(char* board, int w, int h, char set);
void DisplayBoard(char* board, int w, int h);