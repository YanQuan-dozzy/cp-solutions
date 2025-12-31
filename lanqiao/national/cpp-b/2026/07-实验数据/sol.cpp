// 蓝桥杯 2026 国赛 C/C++ B 组 · G · 实验数据
// 组别：C/C++ B 组
// 洛谷 P16799  https://www.luogu.com.cn/problem/P16799
// 题意：单点修改 + 区间查询平均值与方差（方差定义为 Σ(a_i - ā)²，非除以长度），
//       结果在模 998244353 意义下以有理数逆元输出。
// 做法：两棵树状数组分别维护区间和 S 与区间平方和 Q。
//       平均值 = S/len；方差 = Q - S²/len（由 Σ(a_i-ā)² = Σa_i² - (Σa_i)²/len 展开）。
//       模意义下除以 len 改为乘 len 的乘法逆元（费马小定理）。
// 复杂度：O((n+q) log n)。
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll MOD = 998244353;

struct Fenwick {
    int n;
    vector<ll> t;
    Fenwick(int n) : n(n), t(n + 1, 0) {}
    void add(int i, ll v) {
        v %= MOD;
        if (v < 0) v += MOD;
        for (; i <= n; i += i & -i) t[i] = (t[i] + v) % MOD;
    }
    ll sum(int i) {
        ll r = 0;
        for (; i > 0; i -= i & -i) r = (r + t[i]) % MOD;
        return r;
    }
    ll range(int l, int r) { return (sum(r) - sum(l - 1) + MOD) % MOD; }
};

ll qpow(ll a, ll b) {
    ll r = 1;
    a %= MOD;
    while (b) {
        if (b & 1) r = r * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<ll> a(n + 1);
    Fenwick bitSum(n), bitSq(n);

    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        ll v = a[i] % MOD;
        bitSum.add(i, v);
        bitSq.add(i, v * v % MOD);
    }

    while (m--) {
        int op;
        cin >> op;
        if (op == 1) {
            int l, r;
            cin >> l >> r;
            ll len = r - l + 1;
            ll S = bitSum.range(l, r);
            ll Q = bitSq.range(l, r);
            ll inv = qpow(len, MOD - 2);
            ll mean = S * inv % MOD;
            ll var = (Q - S * S % MOD * inv % MOD + MOD) % MOD;
            cout << mean << ' ' << var << '\n';
        } else {
            int k;
            ll x;
            cin >> k >> x;
            x %= MOD;
            bitSum.add(k, (x - a[k] % MOD + MOD) % MOD);
            bitSq.add(k, (x * x % MOD - (a[k] % MOD) * (a[k] % MOD) % MOD + MOD) % MOD);
            a[k] = x;
        }
    }
    return 0;
}
