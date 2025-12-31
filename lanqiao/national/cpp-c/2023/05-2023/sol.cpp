// 2023（17116）
// 统计长度为 n、数字 2/0/3 都出现过且互不重叠的「2023」子串个数恰好相关条件的串数（n 位，前导 0 允许）。
// 做法：枚举「2023」出现 i 次，用容斥/插板得到方案数：
//   C(i, m) * C(n-3i, i) * 10^(n-4i)，m 为必须出现的次数，奇偶决定加减。
// 预处理阶乘、逆元与 10 的幂，单次询问 O(n)。
// 复杂度：O(n)（预处理 O(maxn)）
#include <bits/stdc++.h>
using namespace std;

using int64 = long long;
static const int MAXN = 100005;
static const int MOD = 998244353;

int64 fact[MAXN], invFact[MAXN], pow10v[MAXN];

static int64 powerMod(int64 base, int64 exp) {
    int64 r = 1;
    base %= MOD;
    for (; exp; exp >>= 1, base = base * base % MOD)
        if (exp & 1) r = r * base % MOD;
    return r;
}

static inline int64 comb(int a, int b) {
    if (a < 0 || b < 0 || a < b) return 0;
    return fact[a] * invFact[a - b] % MOD * invFact[b] % MOD;
}

static void precompute() {
    pow10v[0] = 1;
    fact[0] = 1;
    for (int i = 1; i < MAXN; ++i) {
        pow10v[i] = pow10v[i - 1] * 10 % MOD;
        fact[i] = fact[i - 1] * i % MOD;
    }
    invFact[MAXN - 1] = powerMod(fact[MAXN - 1], MOD - 2);
    for (int i = MAXN - 1; i >= 1; --i) invFact[i - 1] = invFact[i] * i % MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    precompute();

    int n, m;
    if (!(cin >> n >> m)) return 0;

    int64 ans = 0;
    for (int i = m; 4 * i <= n; ++i) {
        int64 term = comb(i, m) * comb(n - 3 * i, i) % MOD * pow10v[n - 4 * i] % MOD;
        if ((i - m) & 1) ans = (ans - term + MOD) % MOD;   // 容斥：奇数项减
        else ans = (ans + term) % MOD;
    }
    cout << ans << '\n';
    return 0;
}
