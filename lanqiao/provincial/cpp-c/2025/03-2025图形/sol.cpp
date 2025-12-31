// 蓝桥杯 2025 省赛 C/C++ C 组 · C · 2025 图形
//
// 题意：输出 h 行 w 列的图形。第 0 行是 2025 循环，之后每行整体左移一位（用 2025 循环填充）。
// 做法：第 i 行第 j 列输出 "2025"[(i + j) % 4]。
// 复杂度：O(hw)
#include <bits/stdc++.h>
using namespace std;

int main() {
    int h, w;
    if (scanf("%d %d", &h, &w) != 2) return 0;
    const char* pat = "2025";
    string row;
    for (int i = 0; i < h; ++i) {
        row.resize(w);
        for (int j = 0; j < w; ++j) row[j] = pat[(i + j) & 3];
        puts(row.c_str());
    }
    return 0;
}
