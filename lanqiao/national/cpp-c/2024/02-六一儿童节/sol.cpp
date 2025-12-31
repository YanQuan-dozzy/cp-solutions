// 蓝桥杯 2024 国赛 C/C++ C 组 · B · 六一儿童节（结果填空）
// 题意：1 ≤ x < y ≤ 20240601，求 x^x + y^y 能被 6421 整除的数对 (x,y) 数量。
// 做法：统计每个数 x 的 x^x mod 6421 余数频率；互补余数 r 与 6421-r 配对计数。
// 答案：51349141107。
#include <bits/stdc++.h>
using namespace std;

const int MOD = 6421;
const int N = 20240601;

long long modPow(long long a, long long e, long long mod) {
    long long r = 1 % mod;
    while (e > 0) {
        if (e & 1) r = r * a % mod;
        a = a * a % mod;
        e >>= 1;
    }
    return r;
}

int main() {
    vector<long long> freq(MOD, 0);
    for (int x = 1; x <= N; ++x) {
        ++freq[modPow(x, x, MOD)];
    }

    long long ans = 0;
    for (int r = 0; r < MOD; ++r) {
        int s = (MOD - r) % MOD;
        if (s == r) {
            ans += freq[r] * (freq[r] - 1) / 2;
        } else if (s > r) {
            ans += freq[r] * freq[s];
        }
    }
    cout << ans << "\n";
    return 0;
}
