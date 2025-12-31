// 蓝桥杯 2020 国赛 C/C++ A 组 · A · 合数个数
// 做法：埃氏筛求出 1..2020 中的素数个数，合数个数 = 2020 - 素数个数 - 1（数字 1 既非素数也非合数）
// 复杂度：O(N log log N)，N=2020
// 答案：1713
#include <bits/stdc++.h>
using namespace std;

int main() {
    const int N = 2020;
    vector<bool> isPrime(N + 1, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i * i <= N; ++i) {
        if (isPrime[i]) {
            for (int j = i * i; j <= N; j += i) isPrime[j] = false;
        }
    }
    int primes = 0;
    for (int i = 2; i <= N; ++i) if (isPrime[i]) ++primes;
    // 1 单独剔除，不计入合数
    cout << N - primes - 1 << "\n";
    return 0;
}
