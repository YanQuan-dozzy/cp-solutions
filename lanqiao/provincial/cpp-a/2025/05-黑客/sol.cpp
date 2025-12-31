// 蓝桥杯 2025 省赛 C/C++ A 组 · E · 黑客
// 题意：n*m+2 个正整数被打乱（其中前两个数原本是 n 和 m）。问最多可能有多少个不同的原矩阵。
//       矩阵由 (n,m) 与该 n*m 个数的摆放唯一确定，答案对 1e9+7 取模。
// 做法：设 K = n*m = N-2，其中 N 为读入个数。枚举 K 的每个因数对 (n,m)：
//       若 n != m，需要剩余数里同时有值 n 和值 m；若 n == m，需要至少两个值 n。
//       抠掉这两个数后，剩下 K 个数构成的可重排列数为 K! / Π cnt_v!。
//       记全串（K 个数）的可重排列 base = K! / Π cnt_v!，则
//         n != m 时贡献 base * cnt_n * cnt_m；n == m 时贡献 base * cnt_n * (cnt_n-1)。
//       不同 (n,m) 构造出的矩阵行/列数不同，互不重复，直接累加。
// 复杂度：O((N + sqrt(N)) log MOD)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 1000000007;
const int MAXA = 500005;

ll pw(ll b, ll e, ll m) {
    ll r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = r * b % m;
        b = b * b % m;
        e >>= 1;
    }
    return r;
}

int cnt[MAXA];
ll fact[MAXA];

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<int> a(N);
    int mx = 0;
    for (int i = 0; i < N; ++i) {
        scanf("%d", &a[i]);
        if (a[i] < MAXA) cnt[a[i]]++;
        mx = max(mx, a[i]);
    }
    int K = N - 2;                       // 矩阵元素个数
    if (K < 1) { printf("0\n"); return 0; }

    // 阶乘要算到 N：某个数的出现次数可能大于 K（例如所有数都相等）
    fact[0] = 1;
    for (int i = 1; i <= N; ++i) fact[i] = fact[i - 1] * i % MOD;

    ll fullProd = 1;
    for (int v = 1; v <= min(mx, MAXA - 1); ++v)
        if (cnt[v] > 1) fullProd = fullProd * fact[cnt[v]] % MOD;

    ll base = fact[K] * pw(fullProd, MOD - 2, MOD) % MOD;   // 全部 K 个数的可重排列数

    ll ans = 0;
    for (int d = 1; 1LL * d * d <= K; ++d) {
        if (K % d) continue;
        int e = K / d;
        int cd = cnt[d];
        int ce = cnt[e];
        if (d != e) {
            if (cd >= 1 && ce >= 1) {
                // (n,m) = (d,e) 与 (e,d) 是两种不同矩阵，各计一次
                ll add = base * cd % MOD * ce % MOD;
                ans = (ans + add) % MOD;
                ans = (ans + add) % MOD;
            }
        } else {
            if (cd >= 2)
                ans = (ans + base % MOD * cd % MOD * (cd - 1)) % MOD;
        }
    }
    printf("%lld\n", ans % MOD);
    return 0;
}
