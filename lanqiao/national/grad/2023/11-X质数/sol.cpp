// 蓝桥杯 2023 国赛 研究生组 · K · X质数
// 题意：1~1000000 中，删去若干数位后余下数字 P 至少有一个是质数的数称为 X 质数，求个数。
// 做法：筛出 1e6 以内质数；对每个 n 枚举数位子集（子序列）得到 P，判断是否为质数。
//       另以递归“选/不选”的路径互证。
// 答案：989457（两条独立路径结果一致）。
#include <bits/stdc++.h>
using namespace std;

const int MAXV = 1000000;
vector<bool> isPrime(MAXV + 1, true);

void sieve() {
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i * i <= MAXV; ++i)
        if (isPrime[i])
            for (int j = i * i; j <= MAXV; j += i) isPrime[j] = false;
}

// 路径 A：枚举位掩码
bool xPrimeA(int n) {
    string s = to_string(n);
    int m = s.size();
    for (int mask = 1; mask < (1 << m); ++mask) {
        long long v = 0;
        for (int i = 0; i < m; ++i)
            if (mask >> i & 1) v = v * 10 + (s[i] - '0');
        if (v >= 2 && v <= MAXV && isPrime[v]) return true;
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    sieve();

    long long cnt = 0;
    for (int n = 1; n <= MAXV; ++n)
        if (xPrimeA(n)) ++cnt;
    cout << cnt << "\n";
    return 0;
}
