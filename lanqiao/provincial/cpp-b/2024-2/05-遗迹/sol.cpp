// 蓝桥杯 2024 省赛 第二场 C/C++ B 组 · E · 遗迹
//
// 题意：键盘串 s（长 n）、目标串 t（长 m），指针初始位置任选（不耗距离），每次移动 1 格耗 1 距离，
//   总移动距离不能超过 L，问最多能按顺序输入 t 的多少位前缀。
// 做法：DP。cost[p] = 已输入当前前缀且指针停在 p 的最小累计移动距离（不匹配 t 当前位置的 p 记为不可达）。
//   每输入一个字符，先做一次"距离变换" nd[p] = min_q (cost[q] + |p-q|)（左右各扫一遍，O(n)），
//   再只保留 s[p] == t[i] 的位置。初始 cost[p]=0（起点自由），所以第一位总能 0 代价输入。
//   由于最短距离关于前缀长度单调不减，第一次出现 min cost > L 时即得到答案。
// 复杂度：O(n·m)（n<=10^3, m<=10^5，实测 < 0.1s）。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    long long L;
    if (scanf("%d %d %lld", &n, &m, &L) != 3) return 0;
    vector<char> s(n + 1), t(m + 1);
    if (scanf("%s", s.data() + 1) != 1) return 0;
    if (scanf("%s", t.data() + 1) != 1) return 0;

    const long long INF = L + 1;                  // 超过 L 的距离全部压成 L+1，防止溢出
    vector<long long> cost(n), nd(n);
    for (int p = 0; p < n; ++p) cost[p] = 0;      // 初始位置自由
    int ans = 0;
    for (int i = 1; i <= m; ++i) {
        nd = cost;
        for (int p = 1; p < n; ++p) nd[p] = min(nd[p], nd[p - 1] + 1);
        for (int p = n - 2; p >= 0; --p) nd[p] = min(nd[p], nd[p + 1] + 1);
        long long best = INF;
        for (int p = 0; p < n; ++p) {
            if (s[p + 1] == t[i]) {
                cost[p] = min(nd[p], INF);
                best = min(best, cost[p]);
            } else {
                cost[p] = INF;
            }
        }
        if (best > L) break;                      // 这一位已经按不出来
        ans = i;
    }
    printf("%d\n", ans);
    return 0;
}
