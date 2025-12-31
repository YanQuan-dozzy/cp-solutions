// 蓝桥杯 2021 省赛 B 组 H · 杨辉三角形
//
// 题意：把杨辉三角形按从上到下、从左到右排成一列，给定 N，问 N 第一次出现在第几个位置。
//
// 关键性质：
//   1. 杨辉三角关于中轴对称，C(n,k) = C(n,n-k)；
//   2. 除了边缘的 1，每个数在越靠「中间列」的位置出现得越早（行号更小）；
//   3. 位置编号：C(n,k) 位于第 n+1 行第 k+1 列，前面共有 n(n+1)/2 个数，故位置 = n(n+1)/2 + k + 1。
//
// 做法：N 至少出现在 C(N,1) 处（位置 N(N+1)/2 + 2）。再枚举列 k = 2..17，
//   对每个 k 二分查找 n 使 C(n,k) == N；C(n,k) 随 n 单调递增。
//   取所有命中位置的最小值。
//
//   k 上界取 17：C(2e4, 17) 已远超 1e9，再大的 k 不可能命中（n 会很小，位置更靠后）。
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// 计算 C(n, k)，超过 cap 时返回 false（用 __int128 防中间溢出）
static bool comb(ll n, ll k, ll cap, ll &out) {
    __int128 r = 1;
    for (ll i = 1; i <= k; ++i) {
        r = r * (n - k + i) / i;
        if (r > cap) return false;
    }
    out = (ll)r;
    return true;
}

int main() {
    ll N;
    if (scanf("%lld", &N) != 1) return 0;
    if (N == 1) { printf("1\n"); return 0; }

    ll ans = N * (N + 1) / 2 + 2;          // 出现在 C(N, 1) 位置

    for (ll k = 2; k <= 17; ++k) {
        ll lo = k, hi = N, best = -1;
        while (lo <= hi) {
            ll mid = (lo + hi) / 2, val;
            bool ok = comb(mid, k, N, val);
            if (ok && val == N) { best = mid; break; }
            if (!ok || val > N) hi = mid - 1;
            else lo = mid + 1;
        }
        if (best != -1) {
            ll pos = best * (best + 1) / 2 + k + 1;
            ans = min(ans, pos);
        }
    }
    printf("%lld\n", ans);
    return 0;
}
