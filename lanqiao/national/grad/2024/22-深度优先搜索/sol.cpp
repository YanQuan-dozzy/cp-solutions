// 蓝桥杯 2024 国赛 研究生组 · V · 深度优先搜索
// 判断序列能否成为某有根树 DFS 先序深度序列：
//   a1=0；i≥2 时 1 ≤ a_i ≤ a_{i-1}+1（可回溯到栈上祖先再访问孩子），深度 0 仅根出现一次。
// 朴素 DP dp[d] = 处理到当前位置结束在深度 d 的方案数，固定值/−1 做后缀和转移，
// 是 O(n²)，n≤1e6 过不去。
//
// 优化：相邻两个固定锚点之间是一段连续 −1，状态在锚点处退化为单点。
// 把 DP 转移投影成格路计数，用反射容斥得到一段（起点深度 dL、终点深度 dR、
// 间隔 h 步，m=h+1）的方案数：
//   C(2m-3-dR+dL, m-2) − C(2m-3-dR+dL, m-dR-2)
// 各段方案数相乘；末尾一段全 −1 时枚举终点深度求和。
// 预处理阶乘/逆阶乘到 2n，组合数 O(1)，整体 O(n)。
#include <bits/stdc++.h>
using namespace std;

static constexpr long long MOD = 1000000007;

long long pow_mod(long long x, long long e, long long mod) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * x % mod;
        x = x * x % mod;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n);
    for (int &x : a) cin >> x;

    if (a[0] != -1 && a[0] != 0) { cout << 0 << "\n"; return 0; }
    a[0] = 0;
    if (n == 1) { cout << 1 << "\n"; return 0; }
    if (a[1] != -1 && a[1] != 1) { cout << 0 << "\n"; return 0; }
    a[1] = 1;

    for (int i = 1; i < n; ++i) {
        if (a[i] != -1) {
            if (a[i] == 0 || a[i] > n) { cout << 0 << "\n"; return 0; }
        }
        if (i >= 2 && a[i - 1] != -1 && a[i] != -1 && a[i] > a[i - 1] + 1) {
            cout << 0 << "\n"; return 0;
        }
    }

    int lim = 2 * n + 5;
    vector<long long> fact(lim + 1), invf(lim + 1);
    fact[0] = 1;
    for (int i = 1; i <= lim; ++i) fact[i] = fact[i - 1] * i % MOD;
    invf[lim] = pow_mod(fact[lim], MOD - 2, MOD);
    for (int i = lim; i >= 1; --i) invf[i - 1] = invf[i] * i % MOD;

    auto C = [&](int N, int K) -> long long {
        if (K < 0 || K > N || N < 0) return 0;
        return fact[N] * invf[K] % MOD * invf[N - K] % MOD;
    };

    auto runFactor = [&](int dL, int dR, int h) -> long long {
        int m = h + 1;
        long long v = (C(2 * m - 3 - dR + dL, m - 2)
                     - C(2 * m - 3 - dR + dL, m - dR - 2)) % MOD;
        if (v < 0) v += MOD;
        return v;
    };

    long long res = 1;
    int l = 1;
    while (l < n) {
        int r = l + 1;
        while (r < n && a[r] == -1) ++r;

        if (r == n) {  // 末尾一段全为 −1，枚举终点深度
            int h = n - 1 - l;
            if (h == 0) break;
            long long s = 0;
            for (int dR = 1; dR <= n; ++dR)
                s = (s + runFactor(a[l], dR, h)) % MOD;
            res = res * s % MOD;
            break;
        }

        int h = r - l;
        res = res * runFactor(a[l], a[r], h) % MOD;
        l = r;
    }

    cout << res << "\n";
    return 0;
}
