// 蓝桥杯 2026 国赛 C/C++ A 组 · I · 神秘排列
// 题意：1..n 排列中，位置 i 平衡当且仅当“左侧小于 a_i 的个数 = 右侧大于 a_i 的个数”；
//       统计平衡位置数 ≥ ceil(n/2) 的好排列个数，模 1e9+7。
// 关键推导：设左小 L、右大 R。由左右元素个数可推出 L=R 当且仅当 a_i=n+1-i（反序位置固定）。
// 做法：令 σ(i)=n+1-i，作置换 q=σ∘a，则平衡位置恰为 q 的不动点。问题化为：
//       恰有 f 个不动点的置换数 = C(n,f)·D_{n-f}（D 为错排数）。
//       答案 Σ_{f≥ceil(n/2)} C(n,f)D_{n-f} = Σ_{r=0}^{n-ceil(n/2)} C(n,r)D_r。
// 复杂度：O(n)，错排递推 + 组合数递推，线性逆元。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    const long long MOD = 1000000007LL;
    int k = (n + 1) / 2;          // ceil(n/2)
    int R = n - k;

    vector<int> inv(R + 1, 0);
    if (R >= 1) inv[1] = 1;
    for (int i = 2; i <= R; ++i) {
        inv[i] = (int)(MOD - (MOD / i) * inv[MOD % i] % MOD);
    }

    long long ans = 1;            // r = 0: C(n,0)·D_0 = 1
    if (R >= 1) {
        // r = 1: D_1 = 0，贡献为 0；组合数递推从 C(n,1)=n 开始。
    }
    long long comb = n % MOD;     // C(n, 1)
    long long prev2 = 1, prev1 = 0; // D_0, D_1
    for (int r = 2; r <= R; ++r) {
        comb = comb * (n - r + 1) % MOD * inv[r] % MOD;
        long long dr = (long long)(r - 1) * (prev1 + prev2) % MOD;
        ans = (ans + comb * dr) % MOD;
        prev2 = prev1;
        prev1 = dr;
    }

    cout << ans << '\n';
    return 0;
}
