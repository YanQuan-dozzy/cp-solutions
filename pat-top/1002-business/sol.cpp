#include <bits/stdc++.h>
using namespace std;

struct Proj { long long P, L, D; };

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<Proj> a(n);
    for (int i = 0; i < n; ++i)
        scanf("%lld %lld %lld", &a[i].P, &a[i].L, &a[i].D);

    sort(a.begin(), a.end(), [](const Proj& x, const Proj& y) { return x.D < y.D; });

    map<long long, long long> dp;   // dp[t] = 用掉恰好 t 天时的最大利润
    dp[0] = 0;

    for (const auto& p : a) {
        map<long long, long long> ndp = dp;              // 不接
        for (auto& [t, val] : dp)
            if (t + p.L <= p.D)                          // 接，且不超截止期
                ndp[t + p.L] = max(ndp[t + p.L], val + p.P);

        long long best = LLONG_MIN;                      // 剪掉劣状态
        for (auto it = ndp.begin(); it != ndp.end(); ) {
            if (it->second <= best) it = ndp.erase(it);
            else { best = it->second; ++it; }
        }
        dp.swap(ndp);
    }

    long long ans = 0;
    for (auto& [t, val] : dp) ans = max(ans, val);
    printf("%lld\n", ans);
    return 0;
}
