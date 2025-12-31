// 蓝桥杯 2021 国赛 C/C++ C 组 · I · 巧克力
// 题意：买够 x 天吃的巧克力，每种有单价 a_i、保质期 b_i 天、数量 c_i，求最小花费；不可行输出 -1。
// 做法：时间逆流。从第 x 天往前安排，把保质期 ≥ 当前天的巧克力加入小根堆（按单价），
//       每天取当前最便宜的一块；堆空则无法满足。复杂度 O((x+n) log n)。
#include <bits/stdc++.h>
using namespace std;

struct Ch { long long a, b, c; };

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int x, n;
    cin >> x >> n;
    vector<Ch> v(n);
    for (auto &q : v) cin >> q.a >> q.b >> q.c;

    // 按保质期升序，逆流时从后往前加入
    sort(v.begin(), v.end(), [](const Ch &p, const Ch &q) { return p.b < q.b; });
    priority_queue<pair<long long, long long>,
                   vector<pair<long long, long long>>, greater<>> pq;
    long long cost = 0;
    int idx = n - 1;

    for (int day = x; day >= 1; --day) {
        while (idx >= 0 && v[idx].b >= day) {
            pq.push({v[idx].a, v[idx].c});
            --idx;
        }
        if (pq.empty()) { cout << -1 << "\n"; return 0; }
        auto [price, cnt] = pq.top(); pq.pop();
        cost += price;
        --cnt;
        if (cnt > 0) pq.push({price, cnt});
    }
    cout << cost << "\n";
    return 0;
}
