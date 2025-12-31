// 蓝桥杯 2021 国赛 C/C++ B 组 · B · 纯质数
// 题意：统计 1..20210605 中，本身是质数、且每一位十进制数字都属于 {2,3,5,7} 的纯质数个数。
// 做法：埃氏筛打出质数表，再对每个质数逐位检查；筛法 O(N log log N)，数位检查 O(log N)。
// 答案：1903（与“枚举 2/3/5/7 组成的候选数 + 试除法判素数”第二条路径互证一致）。
#include <bits/stdc++.h>
using namespace std;

const int N = 20210605;
bool notPrime[N + 1];

// 判断十进制每一位是否都是 2/3/5/7
bool pure(int x) {
    while (x) {
        int d = x % 10;
        if (d != 2 && d != 3 && d != 5 && d != 7) return false;
        x /= 10;
    }
    return true;
}

int main() {
    notPrime[0] = notPrime[1] = true;
    for (int i = 2; i * i <= N; ++i) {
        if (!notPrime[i]) {
            for (int j = i * i; j <= N; j += i) notPrime[j] = true;
        }
    }
    int ans = 0;
    for (int x = 2; x <= N; ++x) {
        if (!notPrime[x] && pure(x)) ++ans;
    }
    cout << ans << "\n";
    return 0;
}
