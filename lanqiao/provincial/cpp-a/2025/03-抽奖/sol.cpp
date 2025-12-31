// 蓝桥杯 2025 省赛 C/C++ A 组 · C · 抽奖
// 题意：三个转轮各有 n 个图案，初始都在第 1 格，每轮按 x1,x2,x3 各自向后拨若干格并累加位置
//       （对 n 取模，跨轮继承），取停下的三个图案按规则算分：三同 200；两同 100；
//       三个数字从左到右连续 200；三个数字重排后可连续 100；一次抽奖只取最大分。求 m 轮总分。
// 做法：纯模拟。位置用 0-indexed，(pos + x) % n 递推，再查三个转轮的图案数组打分。
// 复杂度：O(n + m)，n, m <= 1e3。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> a(n), b(n), c(n);
    for (int i = 0; i < n; ++i) scanf("%d", &a[i]);
    for (int i = 0; i < n; ++i) scanf("%d", &b[i]);
    for (int i = 0; i < n; ++i) scanf("%d", &c[i]);
    int m;
    scanf("%d", &m);
    int pa = 0, pb = 0, pc = 0;   // 0-indexed 的当前位置
    long long total = 0;
    for (int q = 0; q < m; ++q) {
        int x, y, z;
        scanf("%d %d %d", &x, &y, &z);
        pa = (pa + x) % n;
        pb = (pb + y) % n;
        pc = (pc + z) % n;
        int v1 = a[pa], v2 = b[pb], v3 = c[pc];
        int score = 0;
        if (v1 == v2 && v2 == v3) {
            score = 200;                       // 三个相同的图案
        } else if (v1 == v2 || v2 == v3 || v1 == v3) {
            score = 100;                       // 两个相同的图案
        } else {
            int t[3] = {v1, v2, v3};
            sort(t, t + 3);
            if (t[0] + 1 == t[1] && t[1] + 1 == t[2]) {
                // 三个互不相同的数字且能排成连续段
                score = (v1 + 1 == v2 && v2 + 1 == v3) ? 200 : 100;
            }
        }
        total += score;
    }
    printf("%lld\n", total);
    return 0;
}
