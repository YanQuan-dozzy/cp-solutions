// 蓝桥杯 2023 国赛 研究生组 · P · 等腰三角形
// 题意：每次操作可把任意一个数 +1/-1，使序列中任取三个数都能组成等腰三角形，求最少操作次数。
//
// 思路：
//   第一步：目标序列最多两种数。若出现三种不同的数，取这三个数三边互不相等，不可能等腰。
//   第二步：设较小数 x 出现 p 次、较大数 y 出现 n-p 次：
//     · p ≤ 1：任取三个数至少有两个 y，(x,y,y) 天然等腰；
//     · p ≥ 2：会取到 (x,x,y)，除等腰外还要满足三角形不等式 2x > y。
//   第三步：排序后“前 p 个改成 x、后 n-p 个改成 y”最优（交换论证），枚举分界点 p。
//     固定 p 时前缀代价、后缀代价关于取值都是凸的分段线性函数，最优解只可能落在三类点：
//       1. x 取前缀中位数、y 取后缀中位数，并把 y 夹到 [x+1, 2x-1]；
//       2. y 取后缀中位数，x 抬到刚好满足 2x > y，即 x = ceil((y+1)/2)；
//       3. 约束取等 y = 2x-1：F(x) = 前缀代价(x) + 后缀代价(2x-1) 仍是凸函数，二分求最低点。
//     再与“全部改成同一个数（中位数）”取最小。
// 复杂度：O(n log n + n log A)；答案最大约 n·1e9 = 2e14，用 long long。
#include <bits/stdc++.h>
using namespace std;

using int64 = long long;

static int n;
static vector<int64> a;
static vector<int64> pre;      // 前缀和

// a[lo, hi) 中严格小于 x 的元素个数（二分定位）
static int lowerCount(int64 x, int lo, int hi) {
    int l = lo, r = hi;
    while (l < r) {
        int mid = (l + r) >> 1;
        if (a[mid] < x) l = mid + 1; else r = mid;
    }
    return l;
}

// Σ_{i<p} |a_i - x|
static int64 prefCost(int p, int64 x) {
    int idx = min(p, lowerCount(x, 0, p));
    return x * idx - pre[idx] + (pre[p] - pre[idx]) - x * (p - idx);
}

// Σ_{i>=p} |a_i - y|
static int64 sufCost(int p, int64 y) {
    int idx = max(p, min(n, lowerCount(y, 0, n)));
    return y * (idx - p) - (pre[idx] - pre[p]) + (pre[n] - pre[idx]) - y * (n - idx);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    a.resize(n);
    for (auto& x : a) cin >> x;

    if (n < 3) { cout << 0 << '\n'; return 0; }   // 凑不出三个数，条件恒真

    sort(a.begin(), a.end());
    pre.assign(n + 1, 0);
    for (int i = 0; i < n; ++i) pre[i + 1] = pre[i] + a[i];

    // 方案一：全部改成中位数
    int64 best = prefCost(n, a[n / 2]);

    for (int p = 1; p < n; ++p) {
        int64 medP = a[(p - 1) / 2];                 // 前缀中位数
        int64 medS = a[p + (n - p - 1) / 2];         // 后缀中位数

        // 候选 1：x = 前缀中位数，y 夹到 [x+1, 2x-1]
        int64 loY = medP + 1;
        int64 hiY = (p >= 2) ? 2 * medP - 1 : LLONG_MAX / 4;
        int64 y = max(medS, loY);
        if (y > hiY) y = hiY;
        if (y >= loY) best = min(best, prefCost(p, medP) + sufCost(p, y));

        // 候选 2：y = 后缀中位数，x 抬到刚好满足 2x > y
        if (p >= 2) {
            int64 yy = medS;
            int64 xx = max(medP, (yy + 2) / 2);      // ceil((yy+1)/2)
            if (xx < yy) best = min(best, prefCost(p, xx) + sufCost(p, yy));
        }

        // 候选 3：约束取等 y = 2x-1，F(x) 凸，二分找最低点
        if (p >= 2) {
            int64 lo = 2, hi = max<int64>(2, a[n - 1]);
            while (lo < hi) {
                int64 mid = (lo + hi) >> 1;
                int64 f1 = prefCost(p, mid) + sufCost(p, 2 * mid - 1);
                int64 f2 = prefCost(p, mid + 1) + sufCost(p, 2 * (mid + 1) - 1);
                if (f1 <= f2) hi = mid; else lo = mid + 1;
            }
            best = min(best, prefCost(p, lo) + sufCost(p, 2 * lo - 1));
        }
    }

    cout << best << '\n';
    return 0;
}
