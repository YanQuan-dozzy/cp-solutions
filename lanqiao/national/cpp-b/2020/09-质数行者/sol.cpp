#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;
const int MAX_S = 1000;       // 最大增量
const int MAX_I = 500;        // 最大步数 (1000/2)
const int MAX_T = 1500;       // 总步数上限

vector<int> primes;
vector<vector<int>> g;        // g[i][s] : i个质数之和为s的有序分解数
vector<long long> fact, invfact;

// 筛出 <= 1000 的质数
void sieve() {
    vector<bool> is_prime(MAX_S + 1, true);
    for (int i = 2; i <= MAX_S; ++i) {
        if (is_prime[i]) primes.push_back(i);
        for (int p : primes) {
            if (i * p > MAX_S) break;
            is_prime[i * p] = false;
            if (i % p == 0) break;
        }
    }
}

// 预计算 g[i][s]
void precompute_g() {
    g.assign(MAX_I + 1, vector<int>(MAX_S + 1, 0));
    g[0][0] = 1;
    for (int i = 1; i <= MAX_I; ++i) {
        for (int p : primes) {
            for (int s = p; s <= MAX_S; ++s) {
                g[i][s] = (g[i][s] + g[i-1][s-p]) % MOD;
            }
        }
    }
}

// 快速幂
long long modpow(long long a, long long b) {
    long long res = 1;
    while (b) {
        if (b & 1) res = res * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return res;
}

// 预计算阶乘和逆元
void precompute_fact() {
    fact.resize(MAX_T + 1);
    invfact.resize(MAX_T + 1);
    fact[0] = 1;
    for (int i = 1; i <= MAX_T; ++i) fact[i] = fact[i-1] * i % MOD;
    invfact[MAX_T] = modpow(fact[MAX_T], MOD-2);
    for (int i = MAX_T-1; i >= 0; --i)
        invfact[i] = invfact[i+1] * (i+1) % MOD;
}

// 多项式卷积 (长度很小，直接 O(n*m))
vector<int> conv(const vector<int>& a, const vector<int>& b) {
    int n = a.size(), m = b.size();
    vector<int> res(n + m - 1, 0);
    for (int i = 0; i < n; ++i) {
        if (a[i] == 0) continue;
        for (int j = 0; j < m; ++j) {
            if (b[j] == 0) continue;
            res[i+j] = (res[i+j] + (long long)a[i] * b[j]) % MOD;
        }
    }
    return res;
}

// 计算从 (0,0,0) 到 (dx,dy,dz) 的路径数
int F(int dx, int dy, int dz) {
    if (dx < 0 || dy < 0 || dz < 0) return 0;
    int max_i = dx / 2;
    int max_j = dy / 2;
    int max_k = dz / 2;

    vector<int> A(max_i + 1), B(max_j + 1), C(max_k + 1);
    for (int i = 0; i <= max_i; ++i)
        A[i] = (long long)g[i][dx] * invfact[i] % MOD;
    for (int j = 0; j <= max_j; ++j)
        B[j] = (long long)g[j][dy] * invfact[j] % MOD;
    for (int k = 0; k <= max_k; ++k)
        C[k] = (long long)g[k][dz] * invfact[k] % MOD;

    vector<int> E = conv(A, B);
    vector<int> D = conv(E, C);
    long long ans = 0;
    for (size_t t = 0; t < D.size(); ++t)
        ans = (ans + (long long)D[t] * fact[t]) % MOD;
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    sieve();
    precompute_g();
    precompute_fact();

    int n, m, w;
    cin >> n >> m >> w;
    int r1, c1, h1, r2, c2, h2;
    cin >> r1 >> c1 >> h1 >> r2 >> c2 >> h2;

    // 总路径数
    int total = F(n-1, m-1, w-1);

    // 经过陷阱1的路径数
    int p1 = (long long)F(r1-1, c1-1, h1-1) * F(n-r1, m-c1, w-h1) % MOD;
    // 经过陷阱2的路径数
    int p2 = (long long)F(r2-1, c2-1, h2-1) * F(n-r2, m-c2, w-h2) % MOD;

    // 同时经过两个陷阱的路径数（仅当坐标可比较时）
    int p12 = 0;
    if (r1 < r2 && c1 < c2 && h1 < h2) {
        p12 = (long long)F(r1-1, c1-1, h1-1) * F(r2-r1, c2-c1, h2-h1) % MOD;
        p12 = (long long)p12 * F(n-r2, m-c2, w-h2) % MOD;
    } else if (r1 > r2 && c1 > c2 && h1 > h2) {
        p12 = (long long)F(r2-1, c2-1, h2-1) * F(r1-r2, c1-c2, h1-h2) % MOD;
        p12 = (long long)p12 * F(n-r1, m-c1, w-h1) % MOD;
    }

    int ans = (total - p1 - p2 + p12) % MOD;
    if (ans < 0) ans += MOD;
    cout << ans << endl;

    return 0;
}
