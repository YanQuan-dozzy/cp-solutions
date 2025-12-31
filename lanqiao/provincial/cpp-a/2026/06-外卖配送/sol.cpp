// 蓝桥杯 2026 省赛 C/C++ A 组 · F · 外卖配送
// 组别：C/C++ A 组
// 洛谷 P16229  https://www.luogu.com.cn/problem/P16229
// 题意：N 个订单按顺序分成若干连续批次。一批 L 单选工具 i 的耗时为 L*A_i + L(L-1)/2*B_i，
//       第二批起每批额外 X。求送完 N 单的最小总耗时。
// 做法：先预处理 cost[L] = min_i (L*A_i + L(L-1)/2*B_i)，O(NM)。
//       dp[i] = 前 i 单的最小耗时，dp[0] = 0：
//         dp[i] = min(cost[i], min_{j>=1} dp[j] + X + cost[i-j])。
//       转移 O(N^2)，总 O(N^2 + NM)，N, M <= 5000 约 5e7 次运算。
// 复杂度：O(N^2 + NM)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const ll INF = (1LL << 62);

int main() {
    int N, M;
    ll X;
    if (scanf("%d %d %lld", &N, &M, &X) != 3) return 0;
    vector<ll> A(M + 1), B(M + 1);
    for (int i = 1; i <= M; ++i) scanf("%lld %lld", &A[i], &B[i]);

    // cost[L]：一个长度 L 的批次的最小耗时（不含折返）
    vector<ll> cost(N + 1, INF);
    for (int L = 1; L <= N; ++L) {
        ll pairs = (ll)L * (L - 1) / 2;
        ll best = INF;
        for (int i = 1; i <= M; ++i) {
            ll cur = (ll)L * A[i] + pairs * B[i];
            if (cur < best) best = cur;
        }
        cost[L] = best;
    }

    vector<ll> dp(N + 1, INF);
    dp[0] = 0;
    for (int i = 1; i <= N; ++i) {
        // 只送一批：[1, i]
        dp[i] = cost[i];
        // 最后一批是 [j+1, i]，前面已经送了 j 单，需要一次折返
        for (int j = 1; j < i; ++j)
            if (dp[j] + X + cost[i - j] < dp[i])
                dp[i] = dp[j] + X + cost[i - j];
    }
    printf("%lld\n", dp[N]);
    return 0;
}
