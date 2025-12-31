// 蓝桥杯 2025 省赛 C/C++ B 组 · H · 装修报价
// 在每对相邻数间独立填入 +、-、⊕（异或优先级最高），对所有 3^(N-1) 种填法求和。
// 按加减号把式子切成若干"异或块"，非首块的符号在 + / - 间对称出现，贡献正好抵消；
// 只有首块（前缀）留下：首块为 A_1⊕…⊕A_i（i<N）时，第 i 个符号必须是 + 或 -（2 种），
// 之后的符号任意（各 3 种），因此贡献 2·3^(N-i-1) 次；i=N 时贡献 1 次。
// 答案 = Σ_{i<N} 2·3^(N-i-1)·(A_1⊕…⊕A_i) + (A_1⊕…⊕A_N)，对 1e9+7 取模。
// 复杂度 O(N)。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1000000007LL;

int main() {
    int n;
    scanf("%d", &n);
    vector<ll> pw(n + 1);
    pw[0] = 1;
    for (int i = 1; i <= n; ++i) pw[i] = pw[i - 1] * 3 % MOD;

    ll pre = 0, ans = 0, x;
    for (int i = 1; i <= n; ++i) {
        scanf("%lld", &x);
        pre ^= x;
        if (i < n) ans = (ans + (pre % MOD) * (2 * pw[n - i - 1] % MOD)) % MOD;
    }
    ans = (ans + pre % MOD) % MOD;
    printf("%lld\n", ans);
    return 0;
}
