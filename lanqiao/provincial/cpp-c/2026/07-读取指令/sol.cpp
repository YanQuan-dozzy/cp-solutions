// 蓝桥杯 2026 省赛 C/C++ C 组 · G · 读取指令
//
// 题意：第 i 个扇区存 C·i 字节，每次指令读互不重叠的连续区间，恰好读 W 字节，
//       求最少指令数，无解输出 -1。（与 2026 省 A 组 E 题同题）
// 做法：令 K = W/C。W 不是 C 的倍数、或 K 超过总容量 N(N+1)/2 → -1；K = 0 → 0；
//       若 1..N 中存在和为 K 的连续子段 → 1（双指针判定）；否则一定 2：
//       取最小 r 使 T_r = r(r+1)/2 >= K，D = T_r - K ∈ [1,r)，从 [1,r] 里去掉元素 D
//       即得两段，和恰为 K。
// 复杂度：O(N) / 组
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        ll N, C, W;
        scanf("%lld %lld %lld", &N, &C, &W);
        if (W % C != 0) { puts("-1"); continue; }
        ll K = W / C;
        if (K == 0) { puts("0"); continue; }
        if (K > N * (N + 1) / 2) { puts("-1"); continue; }

        bool one = false;
        ll sum = 0, l = 1;
        for (ll r = 1; r <= N; ++r) {
            sum += r;
            while (sum > K && l <= r) { sum -= l; ++l; }
            if (sum == K) { one = true; break; }
        }
        puts(one ? "1" : "2");
    }
    return 0;
}
