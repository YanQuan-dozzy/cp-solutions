// 蓝桥杯 2025 省赛 C/C++ C 组 · G · 拼好数
//
// 题意：一个数含 >=6 个数字 6 即为「好数」。把 n 个数分组拼接（每组至多 3 个数），
//       问最多得到多少个好数。
// 做法：拼接不改变 6 的个数，所以每个数只需记 c_i = min(6, 6 的个数)。
//       c_i >= 6 的数各自成一组最优；其余数按 c_i ∈ [0,5] 计数 n1..n5。
//       设 A = 被「大数 + 若干小数」组占用的大数个数，C = 222 三元组个数，
//       总组数 = C + ⌊(B + A)/2⌋（剩余大数两两配对，任意两大数之和都 >= 6）。
//       枚举 C，再枚举 3 参与的三元组数 x3（每组必须含一个 2），剩余用
//       「1 个小数的组」优先消耗、其次「2 个小数的组」贪心求最多可配对的大数个数 A。
// 复杂度：O(n1·n2/3) 量级，n <= 1000 时约几十万次
#include <bits/stdc++.h>
using namespace std;

// 在给定小数与大数（4/5）个数下，最多能有多少个大数带上小数
static int hostsAfter(int n1, int n2, int n4, int n5) {
    int H = 0, t;
    t = min(n5, n1); H += t; n5 -= t; n1 -= t;      // 5+1
    t = min(n4, n2); H += t; n4 -= t; n2 -= t;      // 4+2
    t = min(n5, n2); H += t; n5 -= t; n2 -= t;      // 5+2
    int big = n4 + n5;
    t = min(n1 / 2, big); H += t; n1 -= 2 * t; big -= t;   // 大数+1+1
    t = min(min(n1, n2), big); H += t; n1 -= t; n2 -= t; big -= t;  // 大数+1+2
    t = min(n2 / 2, big); H += t; n2 -= 2 * t;      // 大数+2+2
    return H;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    int cnt[7] = {0};
    for (int i = 0; i < n; ++i) {
        long long x;
        scanf("%lld", &x);
        int c = 0;
        if (x == 0) c = 0;
        while (x > 0) { if (x % 10 == 6) ++c; x /= 10; }
        if (c > 6) c = 6;
        ++cnt[c];
    }

    int res = cnt[6];                                // 已含 6 个 6 的数各自成组
    int n1 = cnt[1], n2 = cnt[2], n3 = cnt[3], n4 = cnt[4], n5 = cnt[5];
    int B = n3 + n4 + n5;
    int best = 0;
    for (int c222 = 0; 3 * c222 <= n2; ++c222) {
        int r2 = n2 - 3 * c222;
        int lim = min(n3, r2);
        for (int x3 = 0; x3 <= lim; ++x3) {
            int po = min(x3, n1);            // 3 的搭档优先用 1
            int pt = x3 - po;
            if (x3 + pt > r2) continue;
            int A = x3 + hostsAfter(n1 - po, r2 - x3 - pt, n4, n5);
            best = max(best, c222 + (B + A) / 2);
        }
    }
    printf("%d\n", res + best);
    return 0;
}
