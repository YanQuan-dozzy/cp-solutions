// 蓝桥杯 2022 省赛 C/C++ B 组 · D · 修剪灌木
//
// 题意：N 棵灌木排成一排，每天傍晚按「最左→最右→最左」的往复顺序剪一棵（剪后高度归零），
//   灌木每天长 1 厘米，求每棵灌木历史最大高度。
// 做法：第 i 棵两次被剪的间隔是 2(i-1) 与 2(N-i) 天，取较大者即最大高度：ans_i = 2*max(i-1, N-i)。
// 复杂度：O(N)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; ++i)
        printf("%d\n", 2 * max(i - 1, n - i));
    return 0;
}
