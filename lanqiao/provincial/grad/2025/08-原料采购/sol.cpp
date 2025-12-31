// 蓝桥杯 2025 省赛 研究生组 · H · 原料采购
//
// 题意：n 个采购点（距离 c_i 递增），第 i 个价格 a_i、库存 b_i。卡车容量 m，行驶每单位花 o
//       （往返合并计）。求装满一车的最小花费，装不满输出 -1。
// 做法：行驶费只取决于最远的采购点，所以枚举「最远点」f：此时可买的只有前缀 1..f，
//       花费 = o*c_f + 前缀内最便宜的 m 个单位的价格和。
//       用大根堆（按价格）维护「已选的最便宜的单位」，加入当前点后把体积压回 m。
// 复杂度：O(n log n)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int n;
    ll m, o;
    if (scanf("%d %lld %lld", &n, &m, &o) != 3) return 0;
    vector<ll> a(n), b(n), c(n);
    for (int i = 0; i < n; ++i) scanf("%lld %lld %lld", &a[i], &b[i], &c[i]);

    priority_queue<pair<ll, ll>> pq;   // (价格, 数量) 大根堆：随时丢掉最贵的
    ll vol = 0, cost = 0;
    ll ans = LLONG_MAX;
    for (int i = 0; i < n; ++i) {
        pq.push({a[i], b[i]});
        vol += b[i];
        cost += a[i] * b[i];
        while (vol > m) {
            auto [p, q] = pq.top();
            pq.pop();
            ll take = min(vol - m, q);
            vol -= take;
            cost -= take * p;
            if (q > take) pq.push({p, q - take});
        }
        if (vol == m) ans = min(ans, cost + o * c[i]);
    }
    if (ans == LLONG_MAX) puts("-1");
    else printf("%lld\n", ans);
    return 0;
}
