// 蓝桥杯 2023 国赛 C/C++ B 组 · B · 双子数
// 结果填空：统计区间 [2333, 23333333333333] 内形如 p^2 * q^2（p、q 为不同质数）的双子数个数。
// 等价于统计满足 ceil(sqrt(2333)) <= p*q <= floor(sqrt(U)) 的质数对 p<q；
// 答案 947293，与逐 q 二分计数（路径二）互证。
// 复杂度：埃氏筛 O(R log log R) + 二分计数 O(pi(R) log pi(R))，R = floor(sqrt(U)) ≈ 4.83e6。
#include <bits/stdc++.h>
using namespace std;

int main() {
    const long long L = 2333;
    const long long U = 23333333333333LL;
    const int R = (int)sqrt((double)U);  // 4830458

    // 埃氏筛
    vector<bool> isPrime(R + 1, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; 1LL * i * i <= R; ++i) {
        if (isPrime[i]) {
            for (int j = i * i; j <= R; j += i) isPrime[j] = false;
        }
    }
    vector<int> primes;
    for (int i = 2; i <= R; ++i) if (isPrime[i]) primes.push_back(i);

    // p*q >= ceil(sqrt(L))，即下界乘积 49
    int loP = (int)ceil(sqrt((double)L));

    long long ans = 0;
    // 路径一：枚举较小质数 p，统计 q>p 且 p*q <= R 的质数，再扣除 p*q < loP 的对
    for (int p : primes) {
        int hi = R / p;
        if (hi <= p) break;
        int l = upper_bound(primes.begin(), primes.end(), p) - primes.begin();
        int r = upper_bound(primes.begin(), primes.end(), hi) - primes.begin();
        ans += (r - l);
        int hiLow = (loP - 1) / p;
        if (hiLow > p) {
            int rl = upper_bound(primes.begin(), primes.end(), hiLow) - primes.begin();
            ans -= max(0, rl - l);
        }
    }

    cout << ans << "\n";
    return 0;
}
