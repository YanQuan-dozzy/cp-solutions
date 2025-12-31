// 蓝桥杯 2020 省赛 B 组（第二场）E · 七段码
//
// 题意：七段数码管的 a~g 七段选一部分点亮（至少一段），要求点亮的段在几何上连成一片，
//   问有多少种不同的字符（即多少个合法的点亮方案）。
//
//      aaaa
//     f    b
//     f    b
//      gggg
//     e    c
//     e    c
//      dddd
//
// 做法：7 段只有 2^7 - 1 = 127 种非空子集，直接枚举 + 并查集判连通。
//   相邻关系共 10 条边：
//     a-b  a-f  b-c  b-g  c-d  c-g  d-e  e-f  e-g  f-g
// 复杂度 O(2^7 * 7)。答案：80
#include <bits/stdc++.h>
using namespace std;

int main() {
    // 段编号：0=a 1=b 2=c 3=d 4=e 5=f 6=g
    const int E[10][2] = {{0, 1}, {0, 5}, {1, 2}, {1, 6}, {2, 3},
                          {2, 6}, {3, 4}, {4, 5}, {4, 6}, {5, 6}};
    int ans = 0;
    for (int mask = 1; mask < (1 << 7); ++mask) {
        int par[7];
        for (int i = 0; i < 7; ++i) par[i] = i;
        function<int(int)> find = [&](int x) {
            return par[x] == x ? x : par[x] = find(par[x]);
        };
        for (auto &e : E)
            if ((mask >> e[0] & 1) && (mask >> e[1] & 1))
                par[find(e[0])] = find(e[1]);

        int comp = 0;
        for (int i = 0; i < 7; ++i)
            if ((mask >> i & 1) && find(i) == i) ++comp;
        if (comp == 1) ++ans;                 // 点亮的段恰好构成一个连通块
    }
    cout << ans << '\n';
    return 0;
}
