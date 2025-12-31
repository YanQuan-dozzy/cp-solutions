// 蓝桥杯 2022 国赛 C/C++ A 组 · J · 括号序列树
// 题意：合法括号序列对应的前缀树上求最大匹配边数，模 998244353。
// 做法：自下而上贪心匹配，结论等价于统计平衡度为奇数的前缀结点数；
//       把同一路径条数的位置归为一类，结点数即杨辉三角差分 f(i,j)=C(i,j)-C(i,j-1)。
//       对奇数层求和化简得：
//         ans = Σ_{i=0}^{n-1} C(2i+1,i) − Σ_{i=⌈n/2⌉}^{n-1} C(2i+1,2i-n)
// 复杂度：预处理阶乘/逆元 O(n)，求和 O(n)，n≤1e6。
#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;
const int M = 2000005;

int n;
long long fac[M], facinv[M];

long long fpow(long long base, long long t) {
    long long ret = 1;
    while (t) {
        if (t & 1) ret = ret * base % MOD;
        base = base * base % MOD;
        t >>= 1;
    }
    return ret;
}

long long C(int n, int k) {
    if (k < 0 || k > n) return 0;
    return fac[n] * facinv[k] % MOD * facinv[n - k] % MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;

    fac[0] = 1;
    for (int i = 1; i <= 2 * n; ++i) fac[i] = fac[i - 1] * i % MOD;
    facinv[2 * n] = fpow(fac[2 * n], MOD - 2);
    for (int i = 2 * n; i; --i) facinv[i - 1] = facinv[i] * i % MOD;

    long long ans = 0;
    for (int i = 0; i < n; ++i) ans = (ans + C(2 * i + 1, i)) % MOD;
    int lo = (n - 1) / 2 + 1;  // ceil(n/2)
    for (int i = lo; i < n; ++i) ans = (ans - C(2 * i + 1, 2 * i - n) + MOD) % MOD;

    cout << ans << '\n';
    return 0;
}
