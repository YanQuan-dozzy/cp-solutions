// 蓝桥杯 2023 国赛 研究生组 · M · 质数排序
// 题意：对 1..n 的每个排列，把质数位置上的数升序排序，求所有排列逆序对数量之和（mod 998244353）。
// 做法：按位置类型分类统计逆序对（线性性）。
//   - 两个非质数位置：随机排列中成逆序的概率 1/2；
//   - 两个质数位置：排序后升序，不产生逆序对；
//   - 质数位置 p（在质数中第 k 小）与非质数位置：由该质数在 r 个质数值中的排名计算概率。
// 复杂度：线性筛 O(n)，组合计数 O(n)，n ≤ 1e6。
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

long long modPow(long long a, long long e) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> primes;
    vector<bool> isPrime(n + 1, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i <= n; ++i) {
        if (isPrime[i]) {
            primes.push_back(i);
            for (long long j = 1LL * i * i; j <= n; j += i) isPrime[j] = false;
        }
    }

    int r = primes.size();      // 质数位置个数
    int q = n - r;              // 非质数位置个数

    long long fact = 1;
    for (int i = 2; i <= n; ++i) fact = fact * i % MOD;

    long long inv2 = modPow(2, MOD - 2);
    long long invR1 = modPow(r + 1, MOD - 2);

    // 非质数位置内部：C(q,2) * n! / 2
    long long ans = 1LL * q * (q - 1) / 2 % MOD;
    ans = ans * fact % MOD * inv2 % MOD;

    // 跨类型贡献：n! / (r+1) * Σ [ greaterQ*k + lessQ*(r+1-k) ]
    long long coef = 0;
    for (int k = 1; k <= r; ++k) {
        int p = primes[k - 1];
        int lessQ = (p - 1) - (k - 1);          // 小于 p 的非质数位置数
        int greaterQ = (n - p) - (r - k);       // 大于 p 的非质数位置数
        coef = (coef + 1LL * greaterQ * k + 1LL * lessQ * (r + 1 - k)) % MOD;
    }
    ans = (ans + fact * invR1 % MOD * coef) % MOD;

    cout << ans << "\n";
    return 0;
}
