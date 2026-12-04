#include <bits/stdc++.h>
using namespace std;

// 约数个数：1200000 = 2^7 * 3 * 5^5，约数个数 = (7+1)(1+1)(5+1) = 96
// 程序里直接用试除法再算一遍，避免手推错
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long x = 1200000, cnt = 1;
    for (long long p = 2; p * p <= x; ++p) {
        if (x % p) continue;
        int e = 0;
        while (x % p == 0) { x /= p; ++e; }
        cnt *= (e + 1);
    }
    if (x > 1) cnt *= 2;   // 剩下一个大于 1 的质因子
    cout << cnt << '\n';
    return 0;
}
