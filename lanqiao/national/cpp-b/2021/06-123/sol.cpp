// 蓝桥杯 2021 国赛 C/C++ B 组 · F · 123
// 题意：数列按 1 | 1,2 | 1,2,3 | … 分块，回答第 l 项到第 r 项的和。
// 做法：前缀和 F(p)。二分定位 p 所在块号 k，整块前缀 B(k-1) 再加块内前 q 项。
// 复杂度：每次询问 O(log p)；答案用 __int128，避免 1e12 规模下累加溢出。
#include <bits/stdc++.h>
using namespace std;

using i128 = __int128_t;

// 前 s 个完整块（块 1..s）的总和，块 i 的和为 i(i+1)/2
i128 blockSum(long long s) {
    if (s <= 0) return 0;
    i128 sumI = (i128)s * (s + 1) / 2;                  // Σi
    i128 sumI2 = (i128)s * (s + 1) * (2 * s + 1) / 6;  // Σi²
    return (sumI2 + sumI) / 2;
}

// 数列前 p 项之和
i128 prefix(long long p) {
    if (p <= 0) return 0;
    long long lo = 1, hi = 2000000, k = hi;
    while (lo <= hi) {  // 找最小 k 使 T(k)=k(k+1)/2 ≥ p
        long long mid = (lo + hi) / 2;
        if ((i128)mid * (mid + 1) / 2 >= p) { k = mid; hi = mid - 1; }
        else lo = mid + 1;
    }
    long long before = (k - 1) * k / 2;  // 前 k-1 块的项数
    long long q = p - before;            // 第 k 块内的位置
    return blockSum(k - 1) + (i128)q * (q + 1) / 2;
}

void printInt(i128 x) {
    if (x == 0) { cout << 0; return; }
    string s;
    while (x) { s += char('0' + x % 10); x /= 10; }
    reverse(s.begin(), s.end());
    cout << s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        long long l, r;
        cin >> l >> r;
        i128 ans = prefix(r) - prefix(l - 1);
        printInt(ans);
        cout << "\n";
    }
    return 0;
}
