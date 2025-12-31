// 蓝桥杯 2022 省赛 C/C++ B 组 · J · 砍竹子
//
// 题意：n 棵竹子的高度 h_i，一次魔法把「连续且等高的那段 H」变成 f(H)=floor(sqrt(floor(H/2)+1))，
//   求全部变成 1 的最少魔法次数。
// 做法：贪心 + 区间维护。每次挑当前高度最大的一段砍（这样砍完更可能与邻居等高而合并），
//   用 map<左端点,(右端点,高度)> 维护等高的极大段，优先队列取最大段，砍完与左右同高段合并；
//   高度降到 1 的段直接删除（它成了永久分隔）。队列里的旧记录靠「高度是否还对得上」惰性丢弃。
//   每次砍高度至少减半再开方，单棵竹子约 6 次，总段数 O(n loglog h)。
// 复杂度：O(n log n loglog h)。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// f(H) = floor(sqrt(floor(H/2) + 1))，H <= 1e18
static ll nxt(ll h) {
    ll t = h / 2 + 1;
    ll r = (ll)sqrtl((long double)t);
    while ((r + 1) * (r + 1) <= t) ++r;
    while (r * r > t) --r;
    return r;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<ll> h(n);
    for (int i = 0; i < n; ++i) scanf("%lld", &h[i]);

    // 初始按极大等高段切分：左端点 -> (右端点, 高度)
    map<int, pair<int, ll>> seg;
    priority_queue<pair<ll, int>> pq;  // (高度, 左端点)
    for (int i = 0; i < n;) {
        int j = i;
        while (j + 1 < n && h[j + 1] == h[i]) ++j;
        seg[i] = {j, h[i]};
        if (h[i] > 1) pq.push({h[i], i});
        i = j + 1;
    }

    long long ans = 0;
    while (!pq.empty()) {
        auto [H, l] = pq.top();
        pq.pop();
        auto it = seg.find(l);
        if (it == seg.end() || it->second.second != H) continue;  // 已失效的记录
        int r = it->second.first;
        seg.erase(it);
        ++ans;
        ll nh = nxt(H);
        if (nh <= 1) continue;  // 变成 1，永久分隔

        int nl = l, nr = r;
        auto jt = seg.find(nr + 1);  // 与右邻段等高则合并
        if (jt != seg.end() && jt->second.second == nh) {
            nr = jt->second.first;
            seg.erase(jt);
        }
        auto kt = seg.lower_bound(nl);  // 与左邻段等高则合并
        if (kt != seg.begin()) {
            --kt;
            if (kt->second.second == nh) {
                nl = kt->first;
                seg.erase(kt);
            }
        }
        seg[nl] = {nr, nh};
        pq.push({nh, nl});
    }
    printf("%lld\n", ans);
    return 0;
}
