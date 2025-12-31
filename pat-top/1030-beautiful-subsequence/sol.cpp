#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1000000007LL;
const int MAXV = 100000;

ll pw(ll b, ll e) { ll r = 1; b %= MOD; while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; } return r; }

// 树状数组：值域前缀和（统计「坏」子序列数）
struct BIT {
    int n; vector<ll> t;
    explicit BIT(int n) : n(n), t(n + 1, 0) {}
    void add(int i, ll v) { for (; i <= n; i += i & -i) t[i] = (t[i] + v) % MOD; }
    ll sum(int i) { ll r = 0; for (; i > 0; i -= i & -i) r = (r + t[i]) % MOD; return r; }
    ll range(int l, int r) {
        if (l > r) return 0;
        l = max(l, 1); r = min(r, n);
        if (l > r) return 0;
        ll res = (sum(r) - sum(l - 1)) % MOD;
        if (res < 0) res += MOD;
        return res;
    }
};

// 「坏」子序列：任意相邻两元素之差都 > m。答案 = 全部非空子序列 - 坏的
int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<int> a(n);
    int maxv = 0;
    for (auto& x : a) { scanf("%d", &x); maxv = max(maxv, x); }

    BIT bit(max(maxv, 1));
    ll bad = 0, totalSum = 0;      // totalSum = 所有「坏」子序列（含单元素）数
    for (int x : a) {
        // 以 x 结尾的坏子序列：单独一个 + 前面结尾值与 x 之差 > m 的都接上
        ll cnt = 1;
        if (maxv >= 1) {
            cnt = (cnt + bit.range(1, x - m - 1)) % MOD;
            cnt = (cnt + bit.range(x + m + 1, maxv)) % MOD;
        }
        bit.add(x, cnt);
        totalSum = (totalSum + cnt) % MOD;
    }
    bad = totalSum;

    ll all = (pw(2, n) - 1 + MOD) % MOD;    // 非空子序列总数
    printf("%lld\n", (all - bad + MOD) % MOD);
    return 0;
}
