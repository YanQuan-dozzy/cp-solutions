// 蓝桥杯 2023 国赛 C/C++ A 组 · A · 圆上的连线
// 圆上 n=2023 个点，连若干条互不相交的弦（可有点不连），方案数即非交叉部分匹配数，
// 等于 Motzkin 数 M_n。递推：f[0]=f[1]=1，
// f[k]=f[k-1]+Σ_{i=0}^{k-2} f[i]·f[k-2-i]（第 1 点不连，或与第 i+2 点配对）。
// 对 2023 取模，O(n²)。答案 104（闭式 Σ C(n,2k)·Cat_k 独立互证一致）。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int n = 2023, MOD = 2023;
    vector<long long> f(n + 1, 0);
    f[0] = 1;
    f[1] = 1;
    for (int k = 2; k <= n; ++k) {
        long long s = f[k - 1];
        for (int i = 0; i <= k - 2; ++i) {
            s = (s + f[i] * f[k - 2 - i]) % MOD;
        }
        f[k] = s;
    }
    cout << f[n] << "\n";
    return 0;
}
