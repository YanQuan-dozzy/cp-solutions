// 蓝桥杯 2025 国赛 C/C++ A 组 · A · OCR 校正
// 答案：750044309（模 1e9+7）
// 推导：字符串长 2025，首尾为正确的 0，中间 2023 个 O。
// 首次任选一个 O 翻转，把剩余 O 分成左右两段；每段只能从两端剥离（段内顺序 2^(L-1) 种），
// 两段剥离顺序可交错。设首次翻转后左右段长 a、b（a+b=2022），方案数
//   h(a)·h(b)·C(2022,a)，h(0)=1，h(L)=2^(L-1)，对 a 求和。
// 两独立路径（组合求和 / 递推卷积）互证一致。
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;
const int M = 2023; // 中间 O 的个数

long long qpow(long long a, long long e) {
    long long r = 1;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    int m = M;
    vector<long long> fac(m + 1), ifac(m + 1);
    fac[0] = 1;
    for (int i = 1; i <= m; ++i) fac[i] = fac[i - 1] * i % MOD;
    ifac[m] = qpow(fac[m], MOD - 2);
    for (int i = m; i >= 1; --i) ifac[i - 1] = ifac[i] * i % MOD;
    auto C = [&](int n, int k) {
        return fac[n] * ifac[k] % MOD * ifac[n - k] % MOD;
    };
    auto h = [&](int L) -> long long {
        if (L == 0) return 1;
        return qpow(2, L - 1);
    };
    long long ans = 0;
    for (int a = 0; a <= m - 1; ++a) {
        int b = m - 1 - a;
        long long cur = h(a) * h(b) % MOD * C(m - 1, a) % MOD;
        ans = (ans + cur) % MOD;
    }
    cout << ans << '\n';
    return 0;
}
