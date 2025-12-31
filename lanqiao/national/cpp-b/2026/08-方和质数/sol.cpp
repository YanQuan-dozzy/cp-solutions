// 蓝桥杯 2026 国赛 C/C++ B 组 · H · 方和质数
// 组别：C/C++ B 组
// 洛谷 P16800  https://www.luogu.com.cn/problem/P16800
// 题意：在 [L, R] 中从小到大找第 K 个“既是质数、数位和又是完全平方数”的数；不足 K 个输出 -1。
// 做法：R 可达 10^12 但区间长度 R-L+1 ≤ 10^6，采用分段筛（segmented sieve）：
//       先筛出 ≤ sqrt(R) 的小质数，再用它们在区间 [L, R] 上标记合数；
//       随后按从小到大扫描，判断数位和是否为完全平方数，数到第 K 个输出。
// 复杂度：O((R-L+1) log log R + sqrt(R))。
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int digitSum(ll x) {
    int s = 0;
    while (x > 0) {
        s += int(x % 10);
        x /= 10;
    }
    return s;
}

bool isSquare(int s) {
    int r = int(round(sqrt((double)s)));
    for (int d = -1; d <= 1; ++d) {
        int t = r + d;
        if (t >= 0 && t * t == s) return true;
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll L, R;
    int K;
    cin >> L >> R >> K;

    ll len = R - L + 1;
    vector<char> isPrime(len, 1);
    if (L == 1) isPrime[0] = 0;

    ll limit = (ll)sqrtl((long double)R);
    while ((limit + 1) * (limit + 1) <= R) ++limit;
    while (limit * limit > R) --limit;

    // 筛出 ≤ limit 的小质数。
    vector<char> small(limit + 1, 1);
    vector<ll> primes;
    for (ll i = 2; i <= limit; ++i) {
        if (small[i]) {
            primes.push_back(i);
            for (ll j = i * i; j <= limit; j += i) small[j] = 0;
        }
    }

    // 分段标记区间合数。
    for (ll p : primes) {
        ll start = max(p * p, ((L + p - 1) / p) * p);
        for (ll j = start; j <= R; j += p) {
            isPrime[j - L] = 0;
        }
    }

    for (ll x = L; x <= R; ++x) {
        if (isPrime[x - L] && isSquare(digitSum(x))) {
            if (--K == 0) {
                cout << x << '\n';
                return 0;
            }
        }
    }

    cout << -1 << '\n';
    return 0;
}
