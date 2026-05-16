#pragma once
#include <stack>
#include <vector>
#include <algorithm>
#include <ctime>
#include <cstdlib>
#define BLANK 0
using namespace std;

// 默认地图参数（设置界面未修改前使用）
const int GAME_ROW = 8;
const int GAME_COL = 10;
const int PIC_NUM = 20;

const int PIC_WIDTH = 40;
const int PIC_HEIGHT = 40;

// 地图起点
const int MAP_LEFT = 80;
const int MAP_TOP = 120;

// 定时器
const UINT GAME_TIMER_ID = 1;

// 基本模式默认 300 秒
const int GAME_TOTAL_TIME = 300;

// 关卡模式总时间（秒）
const int LEVEL_EASY_TIME = 300;
const int LEVEL_MED_TIME = 200;
const int LEVEL_HARD_TIME = 100;

// 给设置界面做上限校验
const int MAX_PIC_TYPE_COUNT = 20;
struct Vertex
{
    int row;
    int col;

    Vertex(int r = -1, int c = -1)
        : row(r), col(c) {
    }

    bool operator==(const Vertex& other) const
    {
        return row == other.row && col == other.col;
    }

    bool IsValid() const
    {
        return row >= 0 && col >= 0;
    }
};