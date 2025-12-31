// 蓝桥杯 2024 省赛 C/C++ B 组 · G · 拔河
//
// 题意：在 n ≤ 1000 的数组 a（a_i ≤ 1e9）中选两段不重叠且前者在前的连续子段
//       [l1,r1]、[l2,r2]（r1 < l2），使两段和之差的绝对值最小，输出该最小值。
// 做法：枚举第一段的右端点 r1（从 n-1 递减），维护一个有序集合，里面装"左端点 ≥ r1+1
//       的所有区间和"（每轮把左端点恰为 r1+1 的 n-r1 个区间插入，共 O(n^2) 次插入）。
//       再枚举第一段的左端点 l1，用 lower_bound 在集合里找离 S1 最近的区间和。
//       任何合法方案都被 r1 = 第一段右端点这一刻枚举到。
// 复杂度：O(n^2 log n)，n = 1000 时约 5×10^5 次插入 + 5×10^5 次查询。
#include <bits/stdc++.h>
using namespace std;

int n;
long long a[1005], pre[1005];

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; i++) {
        scanf("%lld", &a[i]);
        pre[i] = pre[i - 1] + a[i];
    }
    if (n < 2) { puts("0"); return 0; }

    set<long long> suf;                 // 左端点 ≥ r1+1 的所有区间和
    long long best = LLONG_MAX;
    for (int r1 = n - 1; r1 >= 1; r1--) {
        for (int r2 = r1 + 1; r2 <= n; r2++)    // 把左端点 = r1+1 的区间插入
            suf.insert(pre[r2] - pre[r1]);
        for (int l1 = r1; l1 >= 1; l1--) {      // 枚举第一段 [l1, r1]
            long long s1 = pre[r1] - pre[l1 - 1];
            auto it = suf.lower_bound(s1);
            if (it != suf.end()) best = min(best, *it - s1);
            if (it != suf.begin()) {
                --it;
                best = min(best, s1 - *it);
            }
        }
    }
    printf("%lld\n", best);
    return 0;
}
