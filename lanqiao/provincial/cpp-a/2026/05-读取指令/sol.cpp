// 蓝桥杯 2026 省赛 C/C++ A 组 · E · 读取指令
// 组别：C/C++ A 组
// 洛谷 P16228  https://www.luogu.com.cn/problem/P16228
// 题意：第 i 个扇区有 C*i 字节，每次指令读一个互不重叠的连续区间，恰好读 W 字节，求最少指令数，无解 -1。
// 做法：全部数据都是 C 的倍数。W % C != 0 或无解；令 K = W/C（K = 0 时输出 0）。
//       K > N(N+1)/2 时无解。剩下只需判断「1..N 里是否存在和为 K 的连续子段」：
//       存在则 1 次；否则一定 2 次——取最小的 r 使 T_r = r(r+1)/2 >= K，D = T_r - K ∈ [1, r)，
//       从 [1, r] 中去掉元素 D 就得到 [1,D-1] 与 [D+1,r] 两段，和恰为 K。
// 复杂度：O(N) / 组（双指针）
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

        // 双指针：在 1..N 中找和为 K 的连续子段
        bool one = false;
        ll sum = 0;
        ll l = 1;
        for (ll r = 1; r <= N; ++r) {
            sum += r;
            while (sum > K && l <= r) { sum -= l; ++l; }
            if (sum == K) { one = true; break; }
        }
        puts(one ? "1" : "2");
    }
    return 0;
}
