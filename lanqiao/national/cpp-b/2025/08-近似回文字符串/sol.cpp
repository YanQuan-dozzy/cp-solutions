// 蓝桥杯 2025 国赛 C/C++ B 组 · H · 近似回文字符串
// 题意：长度 N、小写字母，本身不是回文、但删一个字符后是回文的字符串个数 mod 1e9+7。
// 做法：按 N 奇偶分类计数（容斥掉本身已是回文的串）：
//   奇数 N：(q-1)(N-1) q^{N/2}；偶数 N：(N(q-1)-q) q^{N/2} + q，q=26。
// 复杂度：O(log N) 快速幂。
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;
const long long Q = 26;

long long qpow(long long a, long long b) {
    long long res = 1;
    while (b) {
        if (b & 1) res = res * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long n;
    cin >> n;
    long long ans;
    if (n & 1) {
        ans = (Q - 1) * (n - 1) % MOD * qpow(Q, n / 2) % MOD;
    } else {
        ans = ((n * (Q - 1) - Q) % MOD + MOD) % MOD;
        ans = ans * qpow(Q, n / 2) % MOD;
        ans = (ans + Q) % MOD;
    }
    cout << ans << "\n";
    return 0;
}
