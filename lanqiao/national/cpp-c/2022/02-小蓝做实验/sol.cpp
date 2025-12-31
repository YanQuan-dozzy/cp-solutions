// 蓝桥杯 2022 国赛 C/C++ C 组 · B · 小蓝做实验
// 题意：统计附件 primes.txt 两百万个正整数中的质数个数（数据范围 10^3..10^12）。
// 做法：先筛出 10^6 以内的质数，对读入的每个整数用这些质数试除判素；
//       若试除到 sqrt(x) 仍未整除则为质数。答案以官方附件实跑为准（公开题解为 342693）。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const int LIM = 1000000;
    vector<char> notPrime(LIM + 1, 0);
    vector<int> primes;
    for (int i = 2; i <= LIM; ++i) {
        if (!notPrime[i]) {
            primes.push_back(i);
            for (long long j = 1LL * i * i; j <= LIM; j += i) notPrime[j] = 1;
        }
    }

    long long ans = 0, x;
    while (cin >> x) {
        if (x < 2) continue;
        bool ok = true;
        for (int p : primes) {
            if (1LL * p * p > x) break;
            if (x % p == 0) { ok = false; break; }
        }
        if (ok) ++ans;
    }
    cout << ans << "\n";
    return 0;
}
