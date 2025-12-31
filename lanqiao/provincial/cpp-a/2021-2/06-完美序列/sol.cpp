// 蓝桥杯 2021 省赛第二场 C/C++ A 组 · F · 完美序列
//
// 题意：完美序列 = 严格递减且后一项整除前一项的序列；L(n)（n 阶最大完美长度）=
//       1..n 内这种链的最大长度；求 1..n 的所有排列中，长度恰为 L(n) 的全部完美子序列的
//       价值（元素和）之和，对 1e9+7 取模，多组询问（n ≤ 10⁶）。
// 做法：任一固定的长 L 链 C，在 n! 个排列中按同一相对顺序出现的次数是 n!/L!，
//       故答案 = n!/L! × Σ_{链长 L} sum(C)；又 L(n) = ⌊log2 n⌋+1。
//       预处理 f[x]（x→1 的最长链长）、cnt[x]（最长链条数）、g[x]（最长链元素和之和），
//       再按层（2^{L-1} ≤ x）累加得到 S(n)，每组询问 O(1)。
// 复杂度：O(N log log N) 预处理 + O(1)/询问，N = max n ≤ 10⁶。
#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;
const int MAXN = 1000000;

int spf[MAXN + 1];      // 最小质因子
int f[MAXN + 1];        // 从 x 到 1 的最长链长度
int cntv[MAXN + 1];     // 从 x 到 1 的最长链条数（mod）
int g[MAXN + 1];        // 从 x 到 1 的所有最长链的元素和之和（mod）
int ansv[MAXN + 1];     // 每个 n 的答案
int fact[MAXN + 1], invfact[MAXN + 1];

long long pw(long long b, long long e, long long m) {
    long long r = 1;
    b %= m;
    while (e) {
        if (e & 1) r = r * b % m;
        b = b * b % m;
        e >>= 1;
    }
    return r;
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    vector<int> q(T);
    int mx = 1;
    for (int i = 0; i < T; ++i) {
        scanf("%d", &q[i]);
        if (q[i] > mx) mx = q[i];
    }

    // 最小质因子筛
    for (int i = 2; i <= mx; ++i)
        if (!spf[i])
            for (long long j = i; j <= mx; j += i)
                if (!spf[j]) spf[j] = (int)i;

    // 最长链 DP：从 x 出发第一步只会走到 x/p（p 为 x 的某个不同质因子）
    f[1] = 1;
    cntv[1] = 1;
    g[1] = 1;
    for (int x = 2; x <= mx; ++x) {
        int best = 0, y = x;
        while (y > 1) {                     // 先求出最优子状态
            int p = spf[y];
            while (y % p == 0) y /= p;
            if (f[x / p] > best) best = f[x / p];
        }
        f[x] = best + 1;
        int c = 0, s = 0;
        y = x;
        while (y > 1) {                     // 再累加能达到最优的那些 x/p
            int p = spf[y];
            while (y % p == 0) y /= p;
            int s2 = x / p;
            if (f[s2] == best) {
                c = (c + cntv[s2]) % MOD;
                s = (s + g[s2] + (long long)x * cntv[s2]) % MOD;
            }
        }
        cntv[x] = c;
        g[x] = s;
    }

    // 阶乘与逆元
    fact[0] = 1;
    for (int i = 1; i <= mx; ++i) fact[i] = (long long)fact[i - 1] * i % MOD;
    invfact[mx] = (int)pw(fact[mx], MOD - 2, MOD);
    for (int i = mx; i >= 1; --i) invfact[i - 1] = (long long)invfact[i] * i % MOD;

    // 按层累加：第 L 层是 x ∈ [2^{L-1}, 2^L)，只有 f[x] == L 的 x 才能贡献长 L 的链
    int acc = 0;
    for (int n = 1; n <= mx; ++n) {
        int L = 32 - __builtin_clz((unsigned)n);      // ⌊log2 n⌋ + 1
        if ((n & (n - 1)) == 0) acc = 0;              // n 是 2 的幂，进入新的一层
        if (f[n] == L) acc = (acc + g[n]) % MOD;
        ansv[n] = (long long)fact[n] * invfact[L] % MOD * acc % MOD;
    }

    for (int i = 0; i < T; ++i) printf("%d\n", ansv[q[i]]);
    return 0;
}
