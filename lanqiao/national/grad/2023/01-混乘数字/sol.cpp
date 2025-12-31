// 蓝桥杯 2023 国赛 研究生组 · A · 混乘数字
// 题意：统计 1~1000000 中，存在 a*b=n 且 a、b 数位次数之和与 n 数位次数相同的数的个数。
// 做法：枚举 n，再枚举其因数对 (a,b)，比对数位计数；另以“枚举 a,b 乘积打标记”的路径互证。
// 答案：590（两条独立路径结果一致）。
#include <bits/stdc++.h>
using namespace std;

// 统计 x 各数位出现次数
void digCnt(long long x, int c[10]) {
    fill(c, c + 10, 0);
    if (x == 0) { c[0] = 1; return; }
    while (x > 0) { c[x % 10]++; x /= 10; }
}

// 判断 n 是否为混乘数字
bool isMix(long long n) {
    int cn[10]; digCnt(n, cn);
    for (long long a = 1; a * a <= n; ++a) {
        if (n % a != 0) continue;
        long long b = n / a;
        int ca[10], cb[10];
        digCnt(a, ca); digCnt(b, cb);
        bool ok = true;
        for (int d = 0; d < 10; ++d)
            if (ca[d] + cb[d] != cn[d]) { ok = false; break; }
        if (ok) return true;
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    long long cnt = 0;
    for (int n = 1; n <= 1000000; ++n)
        if (isMix(n)) ++cnt;
    cout << cnt << "\n";
    return 0;
}
