#include <bits/stdc++.h>
using namespace std;
int main(){
    int n, m, x;
    if (scanf("%d %d %d", &n, &m, &x) != 3) return 0;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
    vector<vector<pair<int,int>>> rec(n + 1);       // 每种书的 (l, r)
    for (int i = 0; i < m; i++) {
        int b, l, r; scanf("%d %d %d", &b, &l, &r);
        rec[b].push_back({l, r});
    }
    long long ans = 0;
    vector<int> pool;                                // 各书超出现有册数、需要额外购买才能满足的“组”
    for (int i = 1; i <= n; i++) {
        auto &v = rec[i];
        sort(v.begin(), v.end());
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;  // (结束日, 组内条数)
        for (auto &p : v) {
            int l = p.first, r = p.second;
            if (!pq.empty() && pq.top().first < l) {          // 可接在同一本（组）后面
                auto t = pq.top(); pq.pop();
                pq.push({r, t.second + 1});
            } else {
                pq.push({r, 1});                              // 必须新开一本（组）
            }
        }
        vector<int> res;
        while (!pq.empty()) { res.push_back(pq.top().second); pq.pop(); }
        sort(res.rbegin(), res.rend());
        int have = a[i];
        for (size_t k = 0; k < res.size(); k++) {
            if ((int)k < have) ans += res[k];
            else pool.push_back(res[k]);
        }
    }
    sort(pool.rbegin(), pool.rend());
    for (int i = 0; i < (int)pool.size() && i < x; i++) ans += pool[i];
    printf("%lld\n", ans);
    return 0;
}
