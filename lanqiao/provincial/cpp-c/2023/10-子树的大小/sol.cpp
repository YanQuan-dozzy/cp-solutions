// 蓝桥杯 2023 省赛 C/C++ C 组 · J · 子树的大小
//
// 题意：n 个结点的完全 m 叉树按层序编号，多组询问 (n, m, k)，求结点 k 的子树大小。
// 做法：逐层累加。第 d 层上属于该子树的结点编号是连续区间 [lo, hi]，
//       lo 从 k 开始，每层更新 lo = (lo-1)*m + 2，hi = (hi-1)*m + m + 1，
//       该层贡献 min(hi, n) - lo + 1（只需 lo <= n）。用 __int128 防溢出。
// 复杂度：O(log_m n) / 组
#include <bits/stdc++.h>
using namespace std;

typedef __int128 lll;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        long long n, m, k;
        scanf("%lld %lld %lld", &n, &m, &k);
        lll lo = k, hi = k;
        long long total = 0;
        while (lo <= n) {
            long long up = (long long)min<lll>(hi, n);
            total += up - (long long)lo + 1;
            lo = (lo - 1) * m + 2;
            hi = (hi - 1) * m + m + 1;
        }
        printf("%lld\n", total);
    }
    return 0;
}
