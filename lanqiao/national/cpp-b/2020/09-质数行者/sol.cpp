// 蓝桥杯 2020 国赛 C/C++ B 组 · I · 质数行者
// 做法：把一条走法拆成三个方向上的质数步序列，再考虑三个方向步序的交错。
//   b[i][k]：把距离 i 拆成恰好 k 个质数之和的有序拆分数；
//   两点间走法数 = Σ b[dr][k1]·b[dc][k2]·b[dh][k3] · 多项式系数 K!/(k1!k2!k3!)。
// 两个陷阱用容斥：总走法 − 经过陷阱1 − 经过陷阱2 + 同时经过两个陷阱。
// 复杂度：质数拆分 DP O(V·π(V)·K)；容斥只做常数次三点走法查询；模 1e9+7。
#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;
const int MAXV = 1000;
const int MAXK = 500;
const int MAXF = 1505;

vector<int> primes;
bool isComp[MAXV + 1];
int b[MAXV + 1][MAXK + 1];
long long fact[MAXF], invFact[MAXF];

long long powMod(long long a, long long e) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

// 两点之间（位移 dr,dc,dh）的走法数
long long ways(int dr, int dc, int dh) {
    long long res = 0;
    int k1max = dr / 2, k2max = dc / 2, k3max = dh / 2;
    for (int k1 = 0; k1 <= k1max; ++k1) {
        if (!b[dr][k1]) continue;
        for (int k2 = 0; k2 <= k2max; ++k2) {
            if (!b[dc][k2]) continue;
            for (int k3 = 0; k3 <= k3max; ++k3) {
                if (!b[dh][k3]) continue;
                int K = k1 + k2 + k3;
                long long term = 1LL * b[dr][k1] * b[dc][k2] % MOD;
                term = term * b[dh][k3] % MOD;
                term = term * fact[K] % MOD;
                term = term * invFact[k1] % MOD;
                term = term * invFact[k2] % MOD;
                term = term * invFact[k3] % MOD;
                res += term;
                if (res >= MOD) res -= MOD;
            }
        }
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, w;
    cin >> n >> m >> w;
    int r1, c1, h1, r2, c2, h2;
    cin >> r1 >> c1 >> h1 >> r2 >> c2 >> h2;

    // 筛出不超过 1000 的质数
    for (int i = 2; i <= MAXV; ++i) {
        if (!isComp[i]) primes.push_back(i);
        for (int p : primes) {
            if (i * p > MAXV) break;
            isComp[i * p] = true;
            if (i % p == 0) break;
        }
    }

    // b[0][0] = 1；b[i][k] = Σ_{p 质数 ≤ i} b[i-p][k-1]
    b[0][0] = 1;
    for (int i = 1; i <= MAXV; ++i) {
        for (int p : primes) {
            if (p > i) break;
            for (int k = 1; k <= MAXK; ++k) {
                b[i][k] += b[i - p][k - 1];
                if (b[i][k] >= MOD) b[i][k] -= MOD;
            }
        }
    }

    // 阶乘与逆阶乘
    fact[0] = 1;
    for (int i = 1; i < MAXF; ++i) fact[i] = fact[i - 1] * i % MOD;
    invFact[MAXF - 1] = powMod(fact[MAXF - 1], MOD - 2);
    for (int i = MAXF - 1; i >= 1; --i) invFact[i - 1] = invFact[i] * i % MOD;

    long long total = ways(n - 1, m - 1, w - 1);

    // 经过陷阱 1 / 陷阱 2 的走法数
    long long a1 = ways(r1 - 1, c1 - 1, h1 - 1) *
                   ways(n - r1, m - c1, w - h1) % MOD;
    long long a2 = ways(r2 - 1, c2 - 1, h2 - 1) *
                   ways(n - r2, m - c2, w - h2) % MOD;

    // 同时经过两个陷阱：坐标只能单调增加，故只有偏序成立的顺序可行
    long long both = 0;
    if (r1 <= r2 && c1 <= c2 && h1 <= h2) {
        both += ways(r1 - 1, c1 - 1, h1 - 1) *
                ways(r2 - r1, c2 - c1, h2 - h1) % MOD *
                ways(n - r2, m - c2, w - h2) % MOD;
    }
    if (r2 <= r1 && c2 <= c1 && h2 <= h1) {
        both += ways(r2 - 1, c2 - 1, h2 - 1) *
                ways(r1 - r2, c1 - c2, h1 - h2) % MOD *
                ways(n - r1, m - c1, w - h1) % MOD;
    }
    both %= MOD;

    long long ans = (total - a1 - a2 + both) % MOD;
    ans = (ans % MOD + MOD) % MOD;
    cout << ans << "\n";
    return 0;
}
