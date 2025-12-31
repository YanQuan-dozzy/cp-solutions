// 蓝桥杯 2026 省赛 C/C++ B 组 · D · 蓝桥竞技
//
// 题意：N 种位置，第 i 种有 A_i 人，问能否把所有选手分成若干支 5 人战队，每人恰好用一次，
//       且每支战队 5 人来自 5 种不同位置。
// 做法：设总人数 S = sum A_i。必要条件：① 5 | S（每队 5 人）；② max A_i <= S/5
//       （人最多的位置只能每队出 1 人）。这两条同时也是充分条件（Hall 定理 / Gale-Ryser），
//       于是逐组判 S % 5 == 0 && max A_i <= S/5，成立输出 T，否则 F。
// 复杂度：O(sum N)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        scanf("%d", &n);
        long long sum = 0, mx = 0;
        for (int i = 0; i < n; ++i) {
            long long x;
            scanf("%lld", &x);
            sum += x;
            if (x > mx) mx = x;
        }
        bool ok = (sum % 5 == 0) && (mx * 5 <= sum);
        puts(ok ? "T" : "F");
    }
    return 0;
}
