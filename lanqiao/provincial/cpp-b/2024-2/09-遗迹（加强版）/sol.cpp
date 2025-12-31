// 蓝桥杯 2024 省赛 第二场 C/C++ B 组 · I · 遗迹（加强版）
//
// 题意：同 E 题（遗迹），但去掉了"数据保证随机"，n<=10^3, m<=10^5, L<=10^9。
// 做法：DP。dist[p] = 已输入 t 的当前前缀、指针停在位置 p 的最小累计距离。
//   每次转移 dist'[p] = min_q (dist[q] + |p-q|) 只对 s[p]==t[i] 的位置有意义，
//   因此不必扫整个键盘：只在"上一个字符出现位置表"与"当前字符出现位置表"之间做归并——
//   对上一张表预处理前缀 min(dist[q]-q) 与后缀 min(dist[q]+q)，当前表的 p 用双指针线性归并定位后 O(1) 求出。
//   转移代价 O(|prev| + |cur|)，最坏仍为 O(nm)（n<=1e3, m<=1e5）。
//   最短距离关于前缀长度单调不减，故第一次出现 min dist > L 时的位数即为答案。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int n, m;
    ll L;
    if (scanf("%d %d %lld", &n, &m, &L) != 3) return 0;
    vector<char> a(n + 2), b(m + 2);
    if (scanf("%s", a.data()) != 1) return 0;
    if (scanf("%s", b.data()) != 1) return 0;
    string s(a.data()), t(b.data());

    vector<int> pos[26];
    for (int i = 0; i < n; ++i) pos[s[i] - 'a'].push_back(i);

    const ll INF = (ll)4e17;                  // 不可达标记（不能取 L+1：这里要做减法）
    const ll CAP = L + 1;                     // 超过 L 的距离统一压成 L+1
    int c0 = t[0] - 'a';
    if (pos[c0].empty()) { printf("0\n"); return 0; }
    vector<int> curPos = pos[c0];
    vector<ll> curCost(curPos.size(), 0);     // 起点自由，第一位 0 代价
    int ans = 1;

    for (int i = 1; i < m; ++i) {
        int ch = t[i] - 'a';
        if (pos[ch].empty()) break;           // 理论上不会发生（题面保证 s 含所有字符）
        int sz = (int)curPos.size();
        vector<ll> pre(sz), suf(sz + 1, INF);
        for (int j = 0; j < sz; ++j) {
            pre[j] = curCost[j] - curPos[j];
            if (j) pre[j] = min(pre[j], pre[j - 1]);
        }
        for (int j = sz - 1; j >= 0; --j)
            suf[j] = min(curCost[j] + curPos[j], suf[j + 1]);

        const vector<int>& np = pos[ch];
        vector<ll> nc(np.size());
        ll mn = INF;
        size_t k = 0;                       // curPos[0..k-1] 都 <= p
        for (size_t j = 0; j < np.size(); ++j) {
            int p = np[j];
            while (k < (size_t)sz && curPos[k] <= p) ++k;
            ll best = INF;
            if (k > 0) best = min(best, pre[k - 1] + p);   // 来自左侧的点
            if (k < (size_t)sz) best = min(best, suf[k] - p);  // 来自右侧的点
            nc[j] = min(best, CAP);
            mn = min(mn, nc[j]);
        }
        if (mn > L) break;
        curPos = np;
        curCost.swap(nc);
        ans = i + 1;
    }
    printf("%d\n", ans);
    return 0;
}
