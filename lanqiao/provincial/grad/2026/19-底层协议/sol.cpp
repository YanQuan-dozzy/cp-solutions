// 蓝桥杯 2026 省赛 研究生组 · S · 底层协议
//
// 题意：从 1..N 中选尽量多的数，使任意两个不同数之和都不是 2026 的倍数。
// 做法：余数 r 与 2026-r 互补，不能同时取；r = 0 和 r = 1013 这两类内部两两相加就是 2026 的
//       倍数，所以各自最多取 1 个。其余配对取数量较多的一侧。
//       N 很大，直接按「完整周期 2026 个 + 余数」算每类个数。
// 复杂度：O(2026)
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ll N;
    if (scanf("%lld", &N) != 1) return 0;
    const int M = 2026;
    ll q = N / M, rem = N % M;
    auto cnt = [&](int r) -> ll {              // 余数 r 在 1..N 中的个数
        if (r == 0) return q;
        return q + (r <= rem ? 1 : 0);
    };
    ll ans = (cnt(0) > 0 ? 1 : 0) + (cnt(M / 2) > 0 ? 1 : 0);
    for (int r = 1; r < M / 2; ++r) ans += max(cnt(r), cnt(M - r));
    printf("%lld\n", ans);
    return 0;
}
