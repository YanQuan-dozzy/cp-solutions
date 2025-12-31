// 完全暴力：枚举全部 m^n 个结果数组，set 去重数本质不同子串。只用于 n 小、m 小的对拍。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 998244353;
int n, m;
vector<ll> x;
ll ans;
void rec(int i, vector<ll>& y) {
    if (i == n) {
        set<vector<ll>> s;
        for (int a = 0; a < n; a++) {
            vector<ll> cur;
            for (int b = a; b < n; b++) { cur.push_back(y[b]); s.insert(cur); }
        }
        ans = (ans + (ll)s.size()) % MOD;
        return;
    }
    for (int v = 1; v <= m; v++) { y[i] = m * x[i] + v; rec(i + 1, y); }
}
int main() {
    int T; scanf("%d", &T);
    while (T--) {
        scanf("%d %d", &n, &m);
        x.assign(n, 0);
        for (auto& v : x) scanf("%lld", &v);
        vector<ll> y(n);
        ans = 0;
        rec(0, y);
        printf("%lld\n", ans);
    }
    return 0;
}
