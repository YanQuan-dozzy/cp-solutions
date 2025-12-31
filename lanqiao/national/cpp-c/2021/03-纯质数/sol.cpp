// 蓝桥杯 2021 国赛 C/C++ C 组 · C · 纯质数
// 题意：统计 1..20210605 中，本身是质数、且每一位十进制数字都属于 {2,3,5,7} 的纯质数个数。
// 做法：埃氏筛打出素数表，再对每个素数检查数位；筛法 O(N log log N)，数位检查 O(log N)。
// 答案：1903。
#include <bits/stdc++.h>
using namespace std;

const int N = 20210605;
char notPrime[N + 1];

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
    notPrime[0] = notPrime[1] = 1;
    for (int i = 2; i * i <= N; ++i) {
        if (!notPrime[i]) {
            for (int j = i * i; j <= N; j += i) notPrime[j] = 1;
        }
    }
    int ans = 0;
    for (int x = 2; x <= N; ++x)
        if (!notPrime[x] && pure(x)) ++ans;
    cout << ans << "\n";
    return 0;
}
