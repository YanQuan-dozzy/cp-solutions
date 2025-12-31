// 蓝桥杯 2025 省赛 第二场 C/C++ B 组 · A · 密密摆放
//
// 题意：大箱子 200×250×240，小盒子 30×40×50（可任意旋转平放倒放），求最多能放多少个。
// 做法：枚举小盒子 6 种朝向（长宽高的一种排列），每种朝向下整齐码放能放
//       floor(200/a) * floor(250/b) * floor(240/c) 个，取最大值。
// 答案：200。体积上界 200*250*240 / (30*40*50) = 200，而 40×50×30 朝向正好码满
//       5*5*8 = 200，上下界相等，故最优值就是 200。
// 复杂度：O(6)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    const long long box[3] = {200, 250, 240};
    long long cell[3] = {30, 40, 50};
    sort(cell, cell + 3);                 // 30, 40, 50，用 next_permutation 枚举 6 种朝向
    long long best = 0;
    do {
        long long cur = 1;
        for (int i = 0; i < 3; ++i) cur *= box[i] / cell[i];
        best = max(best, cur);
    } while (next_permutation(cell, cell + 3));
    printf("%lld\n", best);
    return 0;
}
