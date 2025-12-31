// 蓝桥杯 2024 省赛 研究生组 · F · 智力测试
//
// 题意：n×m 棋盘，格子 (r,c) 权重为 (R_r, C_c)。从格子出发可以跳到「R 值恰为下一个更大
//       不同值」的另一行，或「C 值恰为下一个更大不同值」的另一列。T 次询问
//       (sr,sc)→(tr,tc) 的走法数，模 1e9+7。
// 做法：把 R、C 分别按不同值压缩成「层」。行只能一层一层往上走，列同理，且行列跳可以任意
//       交错。设 u、v 为行列要跨越的层数，则：
//         走法 = C(u+v, u) × Π(中间各行层的行数) × Π(中间各列层的列数)
//       （跳到最后一层时必须落在目标行/列，没有选择；中间层可落在该层任意一行/列。）
// 复杂度：O((n+m) log + T)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1000000007;

int main() {
    int n, m, T;
    if (scanf("%d %d %d", &n, &m, &T) != 3) return 0;
    vector<ll> R(n + 1), C(m + 1);
    for (int i = 1; i <= n; ++i) scanf("%lld", &R[i]);
    for (int j = 1; j <= m; ++j) scanf("%lld", &C[j]);

    // 压缩层：level[x] = 比 x 小的不同值个数 + 1（从 0 开始）
    auto build = [](vector<ll>& a, int len, vector<int>& lv, vector<ll>& pre) {
        vector<ll> v(a.begin() + 1, a.end());
        sort(v.begin(), v.end());
        v.erase(unique(v.begin(), v.end()), v.end());
        lv.assign(len + 1, 0);
        vector<ll> cnt(v.size(), 0);
        for (int i = 1; i <= len; ++i) {
            lv[i] = int(lower_bound(v.begin(), v.end(), a[i]) - v.begin());
            ++cnt[lv[i]];
        }
        pre.assign(v.size() + 1, 1);
        for (size_t i = 0; i < v.size(); ++i) pre[i + 1] = pre[i] * cnt[i] % MOD;
    };
    vector<int> lvR, lvC;
    vector<ll> preR, preC;
    build(R, n, lvR, preR);
    build(C, m, lvC, preC);

    int LIMF = n + m + 5;
    vector<ll> fac(LIMF + 1), ifac(LIMF + 1);
    fac[0] = 1;
    for (int i = 1; i <= LIMF; ++i) fac[i] = fac[i - 1] * i % MOD;
    auto qpow = [&](ll b, ll e) {
        ll r = 1;
        b %= MOD;
        while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
        return r;
    };
    ifac[LIMF] = qpow(fac[LIMF], MOD - 2);
    for (int i = LIMF; i > 0; --i) ifac[i - 1] = ifac[i] * i % MOD;
    auto comb = [&](int a, int b) -> ll {
        if (b < 0 || b > a) return 0;
        return fac[a] * ifac[b] % MOD * ifac[a - b] % MOD;
    };

    while (T--) {
        int sr, sc, tr, tc;
        scanf("%d %d %d %d", &sr, &sc, &tr, &tc);
        int u = lvR[tr] - lvR[sr], v = lvC[tc] - lvC[sc];
        if (u < 0 || v < 0) { puts("0"); continue; }
        // 层数不增加就无法换行/换列，此时必须已经站在目标行/列上
        if (u == 0 && sr != tr) { puts("0"); continue; }
        if (v == 0 && sc != tc) { puts("0"); continue; }
        ll ans = comb(u + v, u);
        // 中间层（不含最后一层）可任选该层的一行 / 一列
        if (u > 0) ans = ans * preR[lvR[tr]] % MOD * qpow(preR[lvR[sr] + 1], MOD - 2) % MOD;
        if (v > 0) ans = ans * preC[lvC[tc]] % MOD * qpow(preC[lvC[sc] + 1], MOD - 2) % MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
