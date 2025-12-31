// 蓝桥杯 2026 省赛 研究生组 · V · 购电优化
//
// 题意：n 个时段，第 i 段需 w_i 单位电，电价 c_i；电池容量 k，初始 0。求满足所有需求的最小花费。
// 做法：把「买电」看成货架：第 i 时段最多可买 w_i + k 单位（当场用 w_i，其余最多存 k）。
//       按时间推进，每段把 (c_i, w_i+k) 加入货架，然后取走 w_i 个最便宜的（累加花费），
//       再把货架上总量压到 k（丢掉最贵的，因为它们永远用不上）。
//       用按价格排序的 map 维护「剩余量」，取最小值从 begin()、丢最贵从 rbegin()。
// 复杂度：O(n log n)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef __int128 lll;

int main() {
    int n;
    ll k;
    if (scanf("%d %lld", &n, &k) != 2) return 0;
    vector<ll> w(n), c(n);
    for (auto& x : w) scanf("%lld", &x);
    for (auto& x : c) scanf("%lld", &x);

    map<ll, ll> shelf;          // 价格 -> 数量
    ll vol = 0;
    lll cost = 0;

    for (int i = 0; i < n; ++i) {
        shelf[c[i]] += w[i] + k;
        vol += w[i] + k;
        // 取走本时段需要的 w_i 个，优先最便宜
        ll need = w[i];
        while (need > 0) {
            auto it = shelf.begin();
            ll take = min(need, it->second);
            cost += (lll)take * it->first;
            it->second -= take;
            need -= take;
            vol -= take;
            if (it->second == 0) shelf.erase(it);
        }
        // 存不下的部分丢掉（丢最贵的）
        while (vol > k) {
            auto it = prev(shelf.end());
            ll drop = min(vol - k, it->second);
            it->second -= drop;
            vol -= drop;
            if (it->second == 0) shelf.erase(it);
        }
    }

    if (cost == 0) { puts("0"); return 0; }
    string out;
    while (cost > 0) { out.push_back(char('0' + (int)(cost % 10))); cost /= 10; }
    reverse(out.begin(), out.end());
    puts(out.c_str());
    return 0;
}
