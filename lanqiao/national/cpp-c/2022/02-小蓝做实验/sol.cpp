// 蓝桥杯 2022 国赛 C/C++ C 组 · B · 小蓝做实验
// 题意：统计附件 primes.txt 两百万个正整数中的质数个数（数据范围 10^3..10^12）。
// 做法：确定性 Miller-Rabin 素性测试（底数组对 < 2^64 全部成立），
//       先试除小质数快速排除合数；输入读到 EOF，逐个计数。
// 说明：本题为结果填空题，程序是复核工具；公开答案 342693，本机实跑附件一致（见 README 验证节）。
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using u128 = __int128_t;

// 模乘法：避免 long long 乘法溢出（x,y < 1e12 时乘积可达 1e24）
ll mul_mod(ll a, ll b, ll mod) {
    return (ll)((u128)a * b % mod);
}

ll pow_mod(ll a, ll d, ll mod) {
    ll r = 1 % mod;
    a %= mod;
    while (d) {
        if (d & 1) r = mul_mod(r, a, mod);
        a = mul_mod(a, a, mod);
        d >>= 1;
    }
    return r;
}

// 确定性 Miller-Rabin：底数组覆盖 n < 2^64
bool is_prime(ll n) {
    if (n < 2) return false;
    // 小质数试除，快速排除
    static const int small[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    for (int p : small) {
        if (n % p == 0) return n == p;
    }
    ll d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }
    static const ll bases[] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022};
    for (ll a : bases) {
        if (a % n == 0) continue;
        ll x = pow_mod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int r = 1; r < s; ++r) {
            x = mul_mod(x, x, n);
            if (x == n - 1) { composite = false; break; }
        }
        if (composite) return false;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long ans = 0, x;
    while (cin >> x) {
        if (is_prime(x)) ++ans;
    }
    cout << ans << "\n";
    return 0;
}
