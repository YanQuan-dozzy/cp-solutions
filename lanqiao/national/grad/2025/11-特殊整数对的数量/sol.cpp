// 蓝桥杯 2025 国赛 研究生组 · K · 特殊整数对的数量（结果填空）
// 题意：1<=a<b<=1e6，gcd(a,b)=1，且 a+b 是 2025 的倍数，求对数。
// 做法：莫比乌斯反演。对 d|gcd(a,b) 用 mu(d) 容斥；固定 d 后令 a=d*x,b=d*y，
//       统计 1<=x<y<=M 且 x+y 被 q=2025/gcd(2025,d) 整除的对数（按余数计数）。
// 答案：93816892（小范围 N 与暴力枚举逐值核对一致）。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int N = 1000000;
int mu[N + 1];

void sieve() {
    vector<int> primes;
    vector<bool> comp(N + 1, false);
    mu[1] = 1;
    for (int i = 2; i <= N; ++i) {
        if (!comp[i]) { primes.push_back(i); mu[i] = -1; }
        for (int p : primes) {
            if ((ll)i * p > N) break;
            comp[i * p] = true;
            if (i % p == 0) { mu[i * p] = 0; break; }
            else mu[i * p] = -mu[i];
        }
    }
}

// 1<=x<y<=M，x+y ≡ 0 (mod q) 的对数
ll countPairs(ll M, int q) {
    if (M < 2) return 0;
    ll k = M / q, rem = M % q;
    auto cnt = [&](int r) -> ll {
        if (r == 0) return k;
        return k + (r <= rem ? 1 : 0);
    };
    ll ans = cnt(0) * (cnt(0) - 1) / 2;
    for (int r = 1; r < q - r; ++r) ans += cnt(r) * cnt(q - r);
    if (q % 2 == 0) ans += cnt(q / 2) * (cnt(q / 2) - 1) / 2;
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    sieve();

    ll total = 0;
    for (int d = 1; d <= N; ++d) {
        if (mu[d] == 0) continue;
        ll M = N / d;
        int q = 2025 / gcd(d, 2025);
        total += mu[d] * countPairs(M, q);
    }
    cout << total << "\n";
    return 0;
}
