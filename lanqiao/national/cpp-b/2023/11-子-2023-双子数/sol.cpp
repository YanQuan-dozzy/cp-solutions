// 蓝桥杯 2023 国赛 C/C++ B 组 · K · 子 2023 / 双子数（洛谷 P9420）
// 编程：输入大写字母 A 或 B，分别输出两道填空题的答案。
//   A：1..2023 拼接串中子序列 "2023" 的个数，滚动 DP，答案 5484660609。
//   B：[2333, 23333333333333] 内 p^2*q^2（p、q 不同质数）的个数，筛法 + 计数，答案 947293。
#include <bits/stdc++.h>
using namespace std;

// A 题：四状态子序列 DP
long long solveA() {
    const string target = "2023";
    vector<long long> dp(5, 0);
    dp[0] = 1;
    for (int x = 1; x <= 2023; ++x) {
        for (char c : to_string(x)) {
            for (int k = 4; k >= 1; --k) {
                if (c == target[k - 1]) dp[k] += dp[k - 1];
            }
        }
    }
    return dp[4];
}

// B 题：筛质数后统计不同质数对 p<q 且 49 <= p*q <= floor(sqrt(U))
long long solveB() {
    const long long U = 23333333333333LL;
    const int R = (int)sqrt((double)U);
    vector<bool> isPrime(R + 1, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; 1LL * i * i <= R; ++i) {
        if (isPrime[i]) {
            for (int j = i * i; j <= R; j += i) isPrime[j] = false;
        }
    }
    vector<int> primes;
    for (int i = 2; i <= R; ++i) if (isPrime[i]) primes.push_back(i);

    const int loP = 49;  // ceil(sqrt(2333))
    long long ans = 0;
    for (int p : primes) {
        int hi = R / p;
        if (hi <= p) break;
        int l = upper_bound(primes.begin(), primes.end(), p) - primes.begin();
        int r = upper_bound(primes.begin(), primes.end(), hi) - primes.begin();
        ans += r - l;
        int hiLow = (loP - 1) / p;
        if (hiLow > p) {
            int rl = upper_bound(primes.begin(), primes.end(), hiLow) - primes.begin();
            ans -= max(0, rl - l);
        }
    }
    return ans;
}

int main() {
    char T;
    cin >> T;
    if (T == 'A') cout << solveA() << "\n";
    else if (T == 'B') cout << solveB() << "\n";
    return 0;
}
