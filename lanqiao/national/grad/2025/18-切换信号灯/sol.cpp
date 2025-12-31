// 蓝桥杯 2025 国赛 研究生组 · R · 切换信号灯（结果填空）
// 题意：2025 盏灯，2026 次操作（第 t 次切换最左 t-1 盏，每次恢复初始态）。
//       统计记录到的亮灯数恰好只有三种不同值的初始排列数，mod 1e9+7。
// 建模：设初始亮灯为 x_i，前缀亮灯数 P_k，记录值 v_k = S + k - 2P_k。
//       令 y_i=1(x_i=0)/-1(x_i=1)，d_k=Σy_i，则 v_k=S+d_k，不同值个数 = d_k 取到的不同层数。
//       恰好三种值即随机游走的层数范围宽度为 2，分三类：[0,2]、[-2,0]、[-1,1]，带状 DP 计数。
// 答案：125793683（小 n=1..10 与全枚举暴力一致；DP 每步取模避免 64 位溢出）。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1000000007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const int n = 2025;

    // 带状 [0,2]，状态 0/1/2，起点在边界 0
    array<ll, 3> dp0 = {1, 0, 0};
    for (int i = 0; i < n; ++i) {
        array<ll, 3> nd = {0, 0, 0};
        nd[0] = dp0[1];
        nd[1] = (dp0[0] + dp0[2]) % MOD;
        nd[2] = dp0[1];
        dp0 = nd;
    }
    ll band02 = (dp0[0] + dp0[1] + dp0[2]) % MOD;
    ll A = (band02 - 1 + MOD) % MOD;  // 减去只在 [0,1] 交替的唯一路径

    // 带状 [-1,1]，状态 -1/0/1，起点在中间 0
    array<ll, 3> dp1 = {0, 1, 0};
    for (int i = 0; i < n; ++i) {
        array<ll, 3> nd = {0, 0, 0};
        nd[0] = dp1[1];
        nd[1] = (dp1[0] + dp1[2]) % MOD;
        nd[2] = dp1[1];
        dp1 = nd;
    }
    ll band = (dp1[0] + dp1[1] + dp1[2]) % MOD;
    ll C = (band - 2 + MOD) % MOD;  // 减去只在 [-1,0] 和 [0,1] 的两条交替路径

    ll ans = (2 * A + C) % MOD;
    cout << ans << "\n";
    return 0;
}
