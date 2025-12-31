// 蓝桥杯 2020 省赛 第三场 C/C++ B 组 · I · 画中漂流
// 组别：C/C++ A 组 · C/C++ B 组（洛谷 P8725）
//
// 题意：下游 D 米处有峡谷，向下游前进 >= D 米即死。T 秒后被救；每秒可以花 1 点体力
//       向上游划 1 m，否则被水流推向下游 1 m；M 点体力必须在 T 秒内刚好用完。
//       求能活下来的划桨方案数（按秒区分的 01 序列），输出 mod 1e9+7。
// 做法：设 t 秒后离出发点向下游 net = (#不划) - (#划) 米。因为每秒只走 1 m，
//       net = t - 2r（r 为已划次数），所以「时刻 t、位置 net、已划 r 次」三者互相确定。
//       令 dp[net] 表示到达位置 net 的方案数（r 由 net 推出），逐秒转移：
//         不划 -> net+1（要求 net+1 < D，否则已死）；划 -> net-1（要求 r < M）。
//       答案为 t = T 时 net = T - 2M 处的方案数（正好用完 M 点体力且全程活着）。
// 复杂度：O(T*(M+D))，T <= 3000、M <= 1500。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1000000007LL;

int main() {
    int D, T, M;
    if (scanf("%d %d %d", &D, &T, &M) != 3) return 0;
    const int OFF = M;                    // 位置 net ∈ [-M, D-1]，平移 M 后下标从 0 开始
    const int SZ = M + D;
    vector<ll> dp(SZ, 0), nd(SZ, 0);
    dp[0 + OFF] = 1;                      // t = 0，位置 0，已划 0 次
    for (int t = 0; t < T; ++t) {
        fill(nd.begin(), nd.end(), 0);
        for (int idx = 0; idx < SZ; ++idx) {
            ll w = dp[idx];
            if (!w) continue;
            int net = idx - OFF;
            int r = (t - net) / 2;        // 该状态已用的划桨次数
            // 不划：被水流冲向下游 1 m
            if (net + 1 < D) nd[idx + 1] = (nd[idx + 1] + w) % MOD;
            // 划桨：消耗 1 点体力，向上游 1 m
            if (r < M && idx > 0) nd[idx - 1] = (nd[idx - 1] + w) % MOD;
        }
        dp.swap(nd);
    }
    int fin = (T - 2 * M) + OFF;          // 恰好用完 M 点体力时 t = T 的位置
    printf("%lld\n", (fin >= 0 && fin < SZ) ? dp[fin] : 0LL);
    return 0;
}
